#pragma once
#include <juce_core/juce_core.h>
#include <functional>
#include <memory>

namespace Vis
{
// A film of your own, played on a loop with no sound, for the tv's video channel: it goes through the tape and the
// tube like any other channel. It is opened and closed on the message thread; the drawing thread asks for the newest
// frame each time it draws, and sets the speed and the jumps that hits make. On the Mac AVFoundation plays it (any
// film QuickTime can play); elsewhere ffmpeg does, when it is installed.
class VideoLoop
{
public:
    // One frame, BGRA, rows from the top. Small: the longer side is at most 720 pixels, as the tv works far coarser.
    struct Frame { const std::uint8_t* data = nullptr; int width = 0, height = 0, stride = 0; };

    static std::shared_ptr<VideoLoop> open (const juce::File&, juce::String& error);
    static bool isVideoFile (const juce::String& path);
    virtual ~VideoLoop() = default;

    // Drawing thread: hands over the newest frame if it is one not handed over before
    virtual bool newest (const std::function<void (const Frame&)>&) = 0;
    virtual void setRate (float speed) = 0;         // 1 = as filmed
    virtual void jump (float where) = 0;            // to this far through (0 to 1)
    virtual float aspect() const = 0;               // width over height, as it is shown

    juce::File file;
};

std::shared_ptr<VideoLoop> openNativeVideo (const juce::File&, juce::String& error);      // VisualiserVideoMac.mm, or ffmpeg elsewhere
}
