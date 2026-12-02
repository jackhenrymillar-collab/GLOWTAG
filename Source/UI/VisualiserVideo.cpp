#include "VisualiserVideo.h"
#include <atomic>
#include <mutex>
#include <vector>

namespace Vis
{
bool VideoLoop::isVideoFile (const juce::String& path)
{
    return juce::File (path).hasFileExtension ("mp4;m4v;mov;avi;mkv;webm;mpg;mpeg;wmv;flv;3gp");
}

std::shared_ptr<VideoLoop> VideoLoop::open (const juce::File& file, juce::String& error)
{
    if (! file.existsAsFile()) { error = "that video is not there any more"; return nullptr; }
    auto v = openNativeVideo (file, error);
    if (v != nullptr) v->file = file;
    return v;
}

#if ! JUCE_MAC
//==============================================================================
// Off the Mac the film is read by ffmpeg, run as a separate program that pours out raw frames, small. A thread reads
// them at the film's own pace (times the speed), so the newest one is always ready for the drawing thread. The film
// loops inside ffmpeg; a jump starts it again from the new place.
namespace
{
juce::String runForText (const juce::StringArray& args)
{
    juce::ChildProcess p;
    if (! p.start (args, juce::ChildProcess::wantStdOut)) return {};
    auto out = p.readAllProcessOutput();
    p.waitForProcessToFinish (2000);
    return out;
}

class FfmpegLoop final : public VideoLoop, private juce::Thread
{
public:
    FfmpegLoop (const juce::File& f, int w, int h, double fps, double length)
        : juce::Thread ("video loop"), path (f.getFullPathName()), width (w), height (h), frameSeconds (1.0 / juce::jlimit (1.0, 120.0, fps)), seconds (length)
    {
        latest.resize ((size_t) (w * h * 4));
        incoming.resize (latest.size());
        startThread();
    }
    ~FfmpegLoop() override
    {
        signalThreadShouldExit();
        {
            const std::lock_guard<std::mutex> l (processLock);
            if (process != nullptr) process->kill();
        }
        stopThread (3000);
    }

    bool newest (const std::function<void (const Frame&)>& use) override
    {
        const std::lock_guard<std::mutex> l (frameLock);
        if (serial == handedOver) return false;
        handedOver = serial;
        use ({ latest.data(), width, height, width * 4 });
        return true;
    }
    void setRate (float r) override { rate.store (juce::jlimit (0.05f, 8.0f, r)); }
    void jump (float where) override
    {
        jumpTo.store (juce::jlimit (0.0f, 1.0f, where));
        const std::lock_guard<std::mutex> l (processLock);
        if (process != nullptr) process->kill();         // the reader sees the end and starts again from there
    }
    float aspect() const override { return (float) width / (float) height; }

private:
    void run() override
    {
        double from = 0.0;
        while (! threadShouldExit())
        {
            if (const float j = jumpTo.exchange (-1.0f); j >= 0.0f) from = (double) j * seconds;
            juce::StringArray args { "ffmpeg", "-v", "error", "-nostdin", "-stream_loop", "-1" };
            if (from > 0.01) args.addArray ({ "-ss", juce::String (from, 3) });
            args.addArray ({ "-i", path, "-an", "-vf", "scale=" + juce::String (width) + ":" + juce::String (height), "-f", "rawvideo", "-pix_fmt", "bgra", "-" });
            auto p = std::make_unique<juce::ChildProcess>();
            if (! p->start (args, juce::ChildProcess::wantStdOut)) return;
            {
                const std::lock_guard<std::mutex> l (processLock);
                process = std::move (p);
            }
            // The film's own clock: a frame is due every frameSeconds of film, and film time runs at the speed
            double filmTime = from, shown = from, last = juce::Time::getMillisecondCounterHiRes();
            while (! threadShouldExit() && jumpTo.load() < 0.0f)
            {
                if (! readFrame()) break;
                shown += frameSeconds;
                for (;;)
                {
                    const double now = juce::Time::getMillisecondCounterHiRes();
                    filmTime += (now - last) * 0.001 * (double) rate.load();
                    last = now;
                    if (filmTime + 0.002 >= shown || threadShouldExit() || jumpTo.load() >= 0.0f) break;
                    juce::Thread::sleep (juce::jlimit (1, 40, (int) ((shown - filmTime) * 1000.0 / (double) juce::jmax (0.05f, rate.load()))));
                }
                {
                    const std::lock_guard<std::mutex> l (frameLock);
                    std::swap (latest, incoming);
                    ++serial;
                }
                if (filmTime - shown > 0.5) shown = filmTime;     // fallen far behind (a slow machine, or sped up): do not race to catch up
            }
            {
                const std::lock_guard<std::mutex> l (processLock);
                if (process != nullptr) process->kill();
                process.reset();
            }
            if (jumpTo.load() < 0.0f) from = 0.0;           // ended without a jump: ffmpeg failed, start from the top after a pause
            if (jumpTo.load() < 0.0f) juce::Thread::sleep (500);
        }
    }
    bool readFrame()
    {
        auto* d = reinterpret_cast<char*> (incoming.data());
        int need = (int) incoming.size();
        while (need > 0 && ! threadShouldExit())
        {
            juce::ChildProcess* p = nullptr;
            {
                const std::lock_guard<std::mutex> l (processLock);
                p = process.get();
            }
            if (p == nullptr) return false;
            const int got = p->readProcessOutput (d, need);
            if (got <= 0) return false;
            d += got;
            need -= got;
        }
        return need == 0;
    }

    const juce::String path;
    const int width, height;
    const double frameSeconds, seconds;
    std::atomic<float> rate { 1.0f }, jumpTo { -1.0f };
    std::mutex frameLock, processLock;
    std::unique_ptr<juce::ChildProcess> process;
    std::vector<std::uint8_t> latest, incoming;
    std::uint64_t serial = 0, handedOver = 0;
};
}

std::shared_ptr<VideoLoop> openNativeVideo (const juce::File& file, juce::String& error)
{
    // Its size, frame rate and length, from ffprobe
    const auto info = runForText ({ "ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries", "stream=width,height,r_frame_rate:format=duration",
                                    "-of", "default=noprint_wrappers=1", file.getFullPathName() });
    if (info.isEmpty()) { error = "that video could not be read (is ffmpeg installed?)"; return nullptr; }
    int w = 0, h = 0;
    double fps = 30.0, length = 0.0;
    for (auto& line : juce::StringArray::fromLines (info))
    {
        const auto key = line.upToFirstOccurrenceOf ("=", false, false), value = line.fromFirstOccurrenceOf ("=", false, false);
        if (key == "width") w = value.getIntValue();
        else if (key == "height") h = value.getIntValue();
        else if (key == "duration") length = value.getDoubleValue();
        else if (key == "r_frame_rate")
        {
            const double a = value.upToFirstOccurrenceOf ("/", false, false).getDoubleValue(), b = value.fromFirstOccurrenceOf ("/", false, false).getDoubleValue();
            if (a > 0.0 && b > 0.0) fps = a / b;
        }
    }
    if (w <= 0 || h <= 0) { error = "that file has no picture in it"; return nullptr; }
    // Small is plenty: the tv's own picture is at most 280 lines
    const double scale = juce::jmin (1.0, 720.0 / (double) juce::jmax (w, h));
    const int sw = juce::jmax (2, 2 * juce::roundToInt ((double) w * scale / 2.0)), sh = juce::jmax (2, 2 * juce::roundToInt ((double) h * scale / 2.0));
    return std::make_shared<FfmpegLoop> (file, sw, sh, fps, length);
}
#endif
}
