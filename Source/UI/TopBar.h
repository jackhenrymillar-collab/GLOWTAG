#pragma once

#include "AppContext.h"
#include "Widgets.h"

// Top bar, all neon: the logo, the arrange / mix / edit words, play stop rec as words,
// the LCD (tempo, signature, position, time), the cpu and gpu meters, theme swatches and the command button.
class TopBar : public juce::Component
{
public:
    explicit TopBar (AppContext&);

    std::function<void (int)> onModeChange;   // 0 Arrange, 1 Mix, 2 Edit
    std::function<void()> onCommandPalette;
    std::function<void()> onPlayStop;
    std::function<void()> onVisual;           // the visualiser's menu
    std::function<void()> onAutoLanes;        // "auto": show or hide the automation lanes
    std::function<void()> onSettings;
    void setVisualOn (bool on) { visualButton.setToggleState (on, juce::dontSendNotification); }
    juce::Component& visualAnchor() { return visualButton; }

    void setMode (int mode);
    void tick();                               // called ~30 times a second

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;

private:
    AppContext& ctx;
    juce::TextButton modeButtons[3];
    IconButton playButton { "play", Icon::Play, Pal::Green };
    IconButton stopButton { "stop", Icon::Stop, Pal::Green };
    IconButton recButton  { "rec", Icon::Record, Pal::Rose };
    IconButton loopButton { "loop", Icon::Loop, Pal::Green };
    IconButton metroButton { "click", Icon::Metronome, Pal::Green };
    Neon::GlowLayer glowLayer;
    juce::TextButton rainbowButton { "Rainbow" };
    juce::TextButton commandButton { "Cmd K" };
    juce::TextButton visualButton { "Visual" };
    juce::TextButton autoButton { "Auto" };
    juce::TextButton settingsButton { "Settings" };
    juce::TextButton backButton { "Back to auto" };     // shows while lanes rest because a control was moved by hand

    juce::Rectangle<int> logoArea, lcdArea, tempoArea, swatchArea, meterArea;
    int loadTicks = 0, cpuShown = 0, gpuShown = -1;      // the cpu and gpu meters, in percent (gpu below 0: not known)
    juce::int64 shownReadout = -1;
    double dragStartBpm = 0.0;

    juce::Rectangle<float> swatchBounds (int index) const;
};
