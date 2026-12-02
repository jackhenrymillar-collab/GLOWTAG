#include "VisualiserVideo.h"
#import <AVFoundation/AVFoundation.h>
#import <CoreVideo/CoreVideo.h>
#import <QuartzCore/QuartzCore.h>

// The tv's video channel on the Mac: AVFoundation plays the film with no sound, on a loop, and hands over small
// BGRA frames through a video output. The drawing thread takes the newest frame each time it draws.
namespace Vis
{
namespace
{
class MacLoop final : public VideoLoop
{
public:
    MacLoop (AVPlayer* p, AVPlayerItem* i, AVPlayerItemVideoOutput* o, id endWatcher, float shownAspect, double length)
        : player (p), item (i), output (o), watcher (endWatcher), shape (shownAspect), seconds (length) {}

    ~MacLoop() override
    {
        [[NSNotificationCenter defaultCenter] removeObserver: watcher];
        AVPlayer* p = player;
        AVPlayerItem* i = item;
        AVPlayerItemVideoOutput* o = output;
        id w = watcher;
        // Let go of it on the main thread, where it was made
        dispatch_async (dispatch_get_main_queue(), ^{
            [p pause];
            [i removeOutput: o];
            [w release];
            [o release];
            [i release];
            [p release];
        });
    }

    bool newest (const std::function<void (const Frame&)>& use) override
    {
        const CMTime t = [output itemTimeForHostTime: CACurrentMediaTime()];
        if (! [output hasNewPixelBufferForItemTime: t]) return false;
        CVPixelBufferRef pb = [output copyPixelBufferForItemTime: t itemTimeForDisplay: nil];
        if (pb == nullptr) return false;
        CVPixelBufferLockBaseAddress (pb, kCVPixelBufferLock_ReadOnly);
        Frame f;
        f.data = static_cast<const std::uint8_t*> (CVPixelBufferGetBaseAddress (pb));
        f.width = (int) CVPixelBufferGetWidth (pb);
        f.height = (int) CVPixelBufferGetHeight (pb);
        f.stride = (int) CVPixelBufferGetBytesPerRow (pb);
        if (f.data != nullptr) use (f);
        CVPixelBufferUnlockBaseAddress (pb, kCVPixelBufferLock_ReadOnly);
        CVPixelBufferRelease (pb);
        return f.data != nullptr;
    }

    void setRate (float r) override
    {
        r = juce::jlimit (0.05f, 8.0f, r);
        if (std::abs (r - rate) < 0.005f) return;
        rate = r;
        AVPlayer* p = player;
        dispatch_async (dispatch_get_main_queue(), ^{ p.rate = r; });
    }

    void jump (float where) override
    {
        if (seconds <= 0.0) return;
        AVPlayer* p = player;
        const CMTime to = CMTimeMakeWithSeconds ((double) juce::jlimit (0.0f, 1.0f, where) * seconds, 600);
        dispatch_async (dispatch_get_main_queue(), ^{ [p seekToTime: to]; });
    }

    float aspect() const override { return shape; }

private:
    AVPlayer* player;
    AVPlayerItem* item;
    AVPlayerItemVideoOutput* output;
    id watcher;
    const float shape;
    const double seconds;
    float rate = 1.0f;
};
}

std::shared_ptr<VideoLoop> openNativeVideo (const juce::File& file, juce::String& error)
{
    @autoreleasepool
    {
        NSURL* url = [NSURL fileURLWithPath: [NSString stringWithUTF8String: file.getFullPathName().toRawUTF8()]];
        AVURLAsset* asset = [AVURLAsset URLAssetWithURL: url options: nil];
       #pragma clang diagnostic push
       #pragma clang diagnostic ignored "-Wdeprecated-declarations"
        // The asset is a file on this Mac, so asking for its tracks and length straight away is quick
        NSArray* tracks = [asset tracksWithMediaType: AVMediaTypeVideo];
        const CMTime length = asset.duration;
        const CGSize size = tracks.count > 0 ? [(AVAssetTrack*) tracks[0] naturalSize] : CGSizeZero;
       #pragma clang diagnostic pop
        if (tracks.count == 0 || size.width < 1.0 || size.height < 1.0)
        {
            error = "that video could not be played (no picture in it, or a kind the Mac cannot read)";
            return nullptr;
        }

        // Small is plenty: the tv's own picture is at most 280 lines
        const double scale = juce::jmin (1.0, 720.0 / juce::jmax ((double) size.width, (double) size.height));
        const int w = juce::jmax (2, 2 * juce::roundToInt (size.width * scale / 2.0)), h = juce::jmax (2, 2 * juce::roundToInt (size.height * scale / 2.0));
        NSDictionary* attributes = @{ (id) kCVPixelBufferPixelFormatTypeKey: @(kCVPixelFormatType_32BGRA),
                                      (id) kCVPixelBufferWidthKey: @(w),
                                      (id) kCVPixelBufferHeightKey: @(h) };
        AVPlayerItemVideoOutput* output = [[AVPlayerItemVideoOutput alloc] initWithPixelBufferAttributes: attributes];
        AVPlayerItem* item = [[AVPlayerItem alloc] initWithAsset: asset];
        [item addOutput: output];
        AVPlayer* player = [[AVPlayer alloc] initWithPlayerItem: item];
        player.muted = YES;
        player.actionAtItemEnd = AVPlayerActionAtItemEndNone;
        player.automaticallyWaitsToMinimizeStalling = NO;

        // At the end it starts again from the top, at the speed it was playing
        id watcher = [[[NSNotificationCenter defaultCenter] addObserverForName: AVPlayerItemDidPlayToEndTimeNotification
                                                                        object: item
                                                                         queue: [NSOperationQueue mainQueue]
                                                                    usingBlock: ^(NSNotification* note) {
                                                                        (void) note;
                                                                        const float r = player.rate;
                                                                        [player seekToTime: kCMTimeZero];
                                                                        player.rate = r > 0.0f ? r : 1.0f;
                                                                    }] retain];
        [player play];
        const double seconds = CMTIME_IS_NUMERIC (length) ? CMTimeGetSeconds (length) : 0.0;
        return std::make_shared<MacLoop> (player, item, output, watcher, (float) size.width / (float) size.height, seconds);
    }
}
}
