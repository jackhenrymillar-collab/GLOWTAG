#include "Visualiser.h"
#include "VisualiserRender.h"
#include "../Theme.h"

using namespace Vis;
using Neon::Line;

namespace VisIcons
{
   #include "VisualiserIcons.inc"
   #include "VisualiserInkwell.inc"
}
using VisIcons::InkGlyph; using VisIcons::inkGlyphs; using VisIcons::inkGlyphData; using VisIcons::inkGlyphSteps; using VisIcons::inkPictures; using VisIcons::inkPictureData;

namespace
{
    constexpr float panelWidth = 392.0f;
    const juce::StringArray sourceNames { "kick", "snare", "hats", "loudest lows", "transients", "low", "mid", "high", "loudness" };
    const juce::StringArray destNames { "pulse", "flash", "spin", "stir", "burst", "colour", "light", "m1", "m2", "m3", "m4", "m5", "m6" };

    // A cable's automation lane. The first six reactions keep the numbers they had before light and the macros
    // came, so lanes saved then still drive the same cable; the newer ones are numbered after all of those.
    constexpr int oldDests = 6, newDests = Vis::numDests - oldDests;
    int routeParam (int s, int d) { return d < oldDests ? s * oldDests + d : Vis::numSources * oldDests + s * newDests + (d - oldDests); }
    bool routeCell (int p, int& s, int& d)
    {
        if (p < 0) return false;
        if (p < Vis::numSources * oldDests) { s = p / oldDests; d = p % oldDests; return true; }
        p -= Vis::numSources * oldDests;
        if (p >= Vis::numSources * newDests) return false;
        s = p / newDests; d = oldDests + p % newDests;
        return true;
    }
}

#if JUCE_MAC
namespace VisNative
{
    void placeBehind (juce::Component& picture, juce::Component& appWindow);   // VisualiserMac.mm
    void hide (juce::Component& picture);
    void letGo (juce::Component& picture);
    void watch (juce::Component& appWindow, std::function<void (int)> changed);
    void unwatch();
}
#endif

Visualiser::Visualiser (AppContext& c, juce::Component& w) : ctx (c), window (w)
{
    setInterceptsMouseClicks (true, false);
    setWantsKeyboardFocus (false);
    renderer = std::make_unique<Renderer>();
    shared = settings;
    seen = settings;
    pic = sharedPic = Picture::builtIn (0);
    picVar = pic->toVar();
    ctx.visParams = [this] { return automatableParams(); };
    ctx.visValue = [this] (const AutoTarget& t, float& out) { return readSetting (settings, t, out); };
}

Visualiser::~Visualiser()
{
    gl.detach();
   #if JUCE_MAC
    VisNative::unwatch();
    if (picture != nullptr) VisNative::letGo (*picture);
   #endif
    picture.reset();
}

//==============================================================================

// The picture's own window. Behind the app the picture is drawn here, under the app's window,
// which turns to glass. The two are then drawn separately: the picture keeps its full frame rate
// on the graphics card however long the app's own interface takes to draw.
namespace
{
    struct PictureWindow : juce::Component
    {
        PictureWindow() { setOpaque (true); setInterceptsMouseClicks (false, false); }
        void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xff0b0b0d)); }
    };

    // Makes a window again, so it picks up whether it can be seen through
    void remake (juce::Component& top)
    {
        if (auto* peer = top.getPeer())
            top.addToDesktop (peer->getStyleFlags() & ~juce::ComponentPeer::windowIsSemiTransparent);
    }

    bool wantsOwnWindow()
    {
       #if JUCE_MAC
        return ! juce::SystemStats::getEnvironmentVariable ("GLOWTAG_VIS_ONE_WINDOW", {}).getIntValue();
       #else
        return false;
       #endif
    }
}

void Visualiser::release()
{
    gl.detach();
    if (picture != nullptr)
    {
       #if JUCE_MAC
        VisNative::unwatch();
        VisNative::letGo (*picture);
       #endif
        picture.reset();
        resizing = false;
        // The app's window is solid again
        if (auto* top = dynamic_cast<juce::ResizableWindow*> (window.getTopLevelComponent()))
        {
            top->setBackgroundColour (windowColour);
            remake (*top);
            top->toFront (true);
        }
    }
}

void Visualiser::attach (bool ownWindow)
{
    gl.setRenderer (this);
    gl.setOpenGLVersionRequired (juce::OpenGLContext::openGL3_2);
    gl.setContinuousRepainting (true);
    gl.setSwapInterval (1);
    // The panel keeps one picture and one glow per card. The usual allowance (8 million pixels) is less
    // than those come to on a large or Retina window, and a picture pushed out is sent to the card again.
    gl.setImageCacheSize ((size_t) 96 * 1024 * 1024);
    auto* top = dynamic_cast<juce::ResizableWindow*> (window.getTopLevelComponent());
    if (ownWindow && top != nullptr && top->isOnDesktop())
    {
        // A window can only be seen through if it was made that way, so the app's window is made again
        windowColour = top->getBackgroundColour();
        top->setBackgroundColour (juce::Colours::transparentBlack);
        remake (*top);
        picture = std::make_unique<PictureWindow>();
        picture->addToDesktop (juce::ComponentPeer::windowIgnoresMouseClicks);
        picture->setBounds (window.getScreenBounds());
        picture->setVisible (true);
       #if JUCE_MAC
        VisNative::placeBehind (*picture, *top);
        VisNative::watch (*top, [this] (int what) { windowChanging (what); });
       #endif
        top->toFront (true);
        gl.setComponentPaintingEnabled (false);
        gl.attachTo (*picture);
    }
    else
    {
        gl.setComponentPaintingEnabled (true);
        gl.attachTo (window);
    }
}

// While the app's window is changing size the picture cannot keep up with it edge for edge, so it
// steps aside: the app turns solid, the picture's window is put away, and both come back at the new size.
void Visualiser::windowChanging (int what)
{
    if (picture == nullptr) return;
    if (what == 0 && ! resizing)
    {
        resizing = true;
        Theme::get().setGlass (0.0f);
       #if JUCE_MAC
        VisNative::hide (*picture);
       #endif
    }
    else if (what == 1 && resizing)
    {
        resizing = false;
        picture->setBounds (window.getScreenBounds());
       #if JUCE_MAC
        if (auto* top = window.getTopLevelComponent()) VisNative::placeBehind (*picture, *top);
       #endif
        if (view == behind) Theme::get().setGlass (0.3f + 0.55f * settings.v[F::back]);
    }
    else if (what == 2 && ! resizing)
        picture->setBounds (window.getScreenBounds());      // a new size in one go (zoom, tiling): follow at once
}

void Visualiser::setView (View v)
{
    if (v == view)
    {
        // Asked for the full view while the picture has the window: the controls come back
        if (v == full && maximised && ! keepMaximised) toggleMaximised();
        return;
    }
    if (! keepMaximised) { maximised = false; cameFrom = full; }
    view = v;
    ctx.engine.visListener.enabled = v != off;
    const bool ownWindow = v == behind && wantsOwnWindow();
    if (v == off || (gl.isAttached() && ownWindow != (picture != nullptr)))
        release();
    Theme::get().setGlass (v == behind ? 0.3f + 0.55f * settings.v[F::back] : 0.0f);
    if (v != off && ! gl.isAttached())
        attach (ownWindow);
    setVisible (v == full);
    changed();
    if (onViewChanged) onViewChanged();
}

// V: the picture alone takes the whole window, from wherever you are; again (or Esc) goes back there
void Visualiser::toggleMaximised()
{
    setMouseCursor (juce::MouseCursor::NormalCursor);
    lastPointerMove = juce::Time::getMillisecondCounter();
    chromeShown = true;
    if (isMaximised())
    {
        const auto back = cameFrom;
        maximised = false;
        cameFrom = full;
        if (back != full) { setView (back); return; }
    }
    else
    {
        cameFrom = view;
        maximised = true;
        if (view != full)
        {
            keepMaximised = true;
            setView (full);
            keepMaximised = false;
            return;
        }
    }
    relayout();
    if (onViewChanged) onViewChanged();
}

void Visualiser::setup (const juce::String& words)
{
    const auto w = juce::StringArray::fromTokens (words, " ,", {});
    static const char* const styles[] = { "ink", "liquid", "sand", "bloom", "kaleido", "lotus", "picture", "tv", "inkwell", "forest" };
    for (int i = 0; i < numStyles; ++i) if (w.contains (styles[i])) settings.style = i;
    page = w.contains ("routing") ? 1 : 0;
    for (auto& word : w)
        if (word.containsChar ('='))        // look=2, form=1, mirror=4, or any fader by name: marble=0.8
        {
            const auto key = word.upToFirstOccurrenceOf ("=", false, false);
            const auto text = word.fromFirstOccurrenceOf ("=", false, false);
            if (key == "look") settings.w[(size_t) settings.surfaceKey()] = text.getIntValue();
            else if (key == "form") settings.w[(size_t) settings.formKey()] = text.getIntValue();
            else if (key == "mirror") settings.w[(size_t) settings.mirrorKey()] = juce::jlimit (0, 4, text.getIntValue());
            else if (key == "rainbow") Theme::get().setRainbow (true);      // a test word: the many-coloured theme
            else if (key == "fpage") forestPage = juce::jlimit (0, 8, text.getIntValue());           // which half of the forest's faders
            else if (key == "fstart" && renderer != nullptr) renderer->forestStart = text.getFloatValue();   // fstart=z, where on the path the forest walk begins
            else if (key == "fcam" && renderer != nullptr)                                           // fcam=x:eye:z:tx:dy:tz, a forest camera off the path
            {
                const auto parts = juce::StringArray::fromTokens (text, ":", {});
                for (int i = 0; i < 6 && i < parts.size(); ++i) renderer->forestCam[i] = parts[i].getFloatValue();
                renderer->forestCamOn = parts.size() >= 6;
            }
            else if (key == "sample") setPicture (Picture::builtIn (text.getIntValue()), false);       // one of the built-in pictures
            else if (key.startsWith ("map") && key.length() == 4)      // map1=wcurl:0.2:0.9: inkwell's macro 1 moves Curl from 20% to 90%
            {
                const auto parts = juce::StringArray::fromTokens (text, ":", {});
                const int m = juce::jlimit (1, numMacros, key.getLastCharacters (1).getIntValue()) - 1;
                if (const int k = faderByName (parts[0]); k >= 0 && settings.mapOf (k) == nullptr)
                    settings.mac[(size_t) m].maps.push_back ({ k, parts.size() > 1 ? parts[1].getFloatValue() : 0.0f, parts.size() > 2 ? parts[2].getFloatValue() : 1.0f });
            }
            else if (key.startsWith ("macro") && key.length() == 6) settings.mac[(size_t) (juce::jlimit (1, numMacros, key.getLastCharacters (1).getIntValue()) - 1)].v = text.getFloatValue();
            else if (key == "learn") macLearn = text.getIntValue() - 1;           // learn=2: mapping macro 2
            else if (key == "wire")                                                // wire=big:m1:0.8, wire=level:light:1
            {
                const auto parts = juce::StringArray::fromTokens (text, ":", {});
                const int src = sourceNames.indexOf (parts[0] == "big" ? "loudest lows" : parts[0] == "level" ? "loudness" : parts[0]), dst = destNames.indexOf (parts[1]);
                if (src >= 0 && dst >= 0) settings.route[(size_t) src][(size_t) dst] = parts.size() > 2 ? parts[2].getFloatValue() : 1.0f;
            }
            else if (key == "video") loadVideo (juce::File (text), false);       // video=/path/to/film.mp4: the tv's video channel plays it
            else if (key == "file") { const int style = settings.style; loadPicture (juce::File (text)); settings.style = style; }
            else
            {
                auto all = settings.toVar();
                if (all["faders"].hasProperty (key)) { all["faders"].getDynamicObject()->setProperty (key, text.getFloatValue()); settings.fromVar (all); }
                else if (all["choices"].hasProperty (key)) { all["choices"].getDynamicObject()->setProperty (key, text.getIntValue()); settings.fromVar (all); }      // any word choice: vaspect=1
            }
        }
    if (w.contains ("scenes")) { scenes[0] = settings; scenes[2] = settings; scene = 2; }
    setView (w.contains ("behind") ? behind : full);
    if (w.contains ("max") && ! isMaximised()) toggleMaximised();
    relayout();
}

void Visualiser::setBackdrop (float amount)
{
    settings.v[F::back] = juce::jlimit (0.0f, 1.0f, amount);
    edited = true;
    if (view == behind && ! resizing) Theme::get().setGlass (0.3f + 0.55f * settings.v[F::back]);
    changed();
}

void Visualiser::setFeed (int slot)
{
    ctx.engine.visFeed = slot;
}

void Visualiser::projectReplaced()
{
    for (auto& s : scenes) s.reset();
    scene = -1;
    storing = false;
    macLearn = -1;
    if (ctx.project.visualiser.isObject())
    {
        settings.fromVar (ctx.project.visualiser);
        if (auto* list = ctx.project.visualiser["scenes"].getArray())
            for (int i = 0; i < list->size() && i < (int) scenes.size(); ++i)
                if (list->getReference (i).isObject())
                {
                    Settings look;
                    look.fromVar (list->getReference (i));
                    scenes[(size_t) i] = look;
                }
    }
    ctx.engine.visFeed = -1;
    seen = settings;
    for (int k = 0; k < 3; ++k) ctx.engine.visListener.setBand (k, settings.bandHz[(size_t) k][0], settings.bandHz[(size_t) k][1]);
    // The song's picture, or the first built-in one
    auto kept = Picture::fromVar (ctx.project.visualiser["picture"]);
    if (kept != nullptr) setPicture (kept, false);
    else if (pic == nullptr || pic->sample != 0) setPicture (Picture::builtIn (0), false);
    // The song's film for the tv's video channel, if it has one and it is still where it was
    if (const auto path = ctx.project.visualiser["video"].toString(); path.isEmpty()) clearVideo();
    else if (video == nullptr || video->file != juce::File (path))
    {
        const auto was = settings;
        loadVideo (juce::File (path), false);
        settings = was;                     // opening the song does not change the mode it was left in
    }
    markAll();
    const juce::SpinLock::ScopedLockType lock (sharedLock);
    shared = settings;
}

//==============================================================================
// The picture the Picture mode works on

void Visualiser::setPicture (std::shared_ptr<const Picture> p, bool byHand)
{
    if (p == nullptr) return;
    pic = std::move (p);
    picVar = pic->toVar();
    {
        const juce::SpinLock::ScopedLockType lock (sharedLock);
        sharedPic = pic;
    }
    if (byHand) { edited = true; saveDue = true; }
    markAll();
    repaint();
}

void Visualiser::loadPicture (const juce::File& file)
{
    auto read = Picture::from (juce::ImageFileFormat::loadFrom (file));
    if (read == nullptr)
    {
        last = "that picture could not be read (it takes PNG, JPEG and GIF)";
        relayout();
        return;
    }
    setPicture (read);
    // Inkwell keeps a dropped picture and goes to its picture look; any other mode goes to Picture
    if (settings.style == inkwell) settings.w[C::wsurface] = 5;
    else settings.style = pictureStyle;
    last = "picture: " + file.getFileName();
    edited = true;
    relayout();
}

void Visualiser::choosePicture()
{
    chooser = std::make_unique<juce::FileChooser> ("Choose a picture", juce::File::getSpecialLocation (juce::File::userPicturesDirectory), "*.png;*.jpg;*.jpeg;*.gif");
    juce::Component::SafePointer<Visualiser> safe (this);
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [safe] (const juce::FileChooser& fc)
    {
        if (safe != nullptr && fc.getResult().existsAsFile()) safe->loadPicture (fc.getResult());
    });
}

bool Visualiser::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (auto& f : files) if (Picture::isPictureFile (f) || VideoLoop::isVideoFile (f)) return true;
    return false;
}

void Visualiser::filesDropped (const juce::StringArray& files, int, int)
{
    for (auto& f : files)
    {
        if (VideoLoop::isVideoFile (f)) { loadVideo (juce::File (f)); return; }
        if (Picture::isPictureFile (f)) { loadPicture (juce::File (f)); return; }
    }
}

//==============================================================================
// The film the tv's video channel plays: on a loop, with no sound, through the tape and the tube

void Visualiser::loadVideo (const juce::File& file, bool byHand)
{
    juce::String error;
    auto film = VideoLoop::open (file, error);
    if (film == nullptr)
    {
        last = error.isNotEmpty() ? error : juce::String ("that video could not be played");
        relayout();
        return;
    }
    video = film;
    {
        const juce::SpinLock::ScopedLockType lock (sharedLock);
        sharedVideo = film;
    }
    settings.style = tvStyle;
    settings.w[C::vform] = 6;
    last = "video: " + file.getFileName();
    if (byHand) { edited = true; saveDue = true; }
    relayout();
}

void Visualiser::clearVideo()
{
    video.reset();
    const juce::SpinLock::ScopedLockType lock (sharedLock);
    sharedVideo.reset();
}

void Visualiser::chooseVideo()
{
    chooser = std::make_unique<juce::FileChooser> ("Choose a video", juce::File::getSpecialLocation (juce::File::userMoviesDirectory), "*.mp4;*.mov;*.m4v;*.avi;*.mkv;*.webm");
    juce::Component::SafePointer<Visualiser> safe (this);
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [safe] (const juce::FileChooser& fc)
    {
        if (safe != nullptr && fc.getResult().existsAsFile()) safe->loadVideo (fc.getResult());
    });
}

void Visualiser::changed()
{
    if (probing) return;
    reportTouches();
    for (int k = 0; k < 3; ++k) ctx.engine.visListener.setBand (k, settings.bandHz[(size_t) k][0], settings.bandHz[(size_t) k][1]);
    screenBox = layout().screen;
    {
        const juce::SpinLock::ScopedLockType lock (sharedLock);
        shared = settings;
        // Behind the app the picture fills the window; in the full view it has its screen among the controls
        sharedBehind = view == behind;
        sharedArea = sharedBehind ? window.getLocalBounds() : screenBox.toNearestInt() + getPosition();
        sharedOwnWindow = picture != nullptr;
    }
    saveDue = true;
    // A control being dragged only changes its own card; anything else may change them all
    if (activeDrag != nullptr && activeCard >= 0 && activeCard < cChrome && ! wholePanel)
    {
        pieces[(size_t) activeCard].dirty = true;
        repaint (pieces[(size_t) activeCard].area);
    }
    else
    {
        markAll();
        repaint();
    }
}

void Visualiser::tick()
{
    if (seenGeneration != ctx.generation)
    {
        const bool first = seenGeneration < 0;
        seenGeneration = ctx.generation;
        if (! first || ctx.project.visualiser.isObject()) projectReplaced();
    }
    applyAutomation();
    if (view == off) return;
    if (picture != nullptr && ! resizing && picture->getBounds() != window.getScreenBounds())
        picture->setBounds (window.getScreenBounds());     // the picture's window follows the app's
    // The song remembers the look: written back a moment after the last change, not on every drag
    if (saveDue && activeDrag == nullptr)
    {
        saveDue = false;
        auto now = settings.toVar();
        bool anyScene = false;
        for (auto& s : scenes) anyScene = anyScene || s.has_value();
        if (anyScene) now.getDynamicObject()->setProperty ("scenes", scenesVar());
        if (pic != nullptr && pic->sample != 0) now.getDynamicObject()->setProperty ("picture", picVar);     // the first built-in picture needs no keeping
        if (video != nullptr) now.getDynamicObject()->setProperty ("video", video->file.getFullPathName());      // the film stays where it is: the song keeps its place
        if (juce::JSON::toString (now, true) != juce::JSON::toString (ctx.project.visualiser, true))
        {
            const bool had = ctx.project.visualiser.isObject();
            ctx.project.visualiser = now;
            if (had || edited) ctx.touched();
        }
    }
    if (view != full) return;
    if ((++frameCount & 1) == 0)
        for (auto& p : pieces)
            if (p.shown)
                for (auto& part : p.live) repaint (part.box);        // the lamps and meters, 30 times a second, and no more than they cover

    // With the picture filling the window, the "show controls" word and the pointer step aside when the pointer rests
    const bool want = ! maximised || juce::Time::getMillisecondCounter() - lastPointerMove < 2500;
    if (want != chromeShown)
    {
        chromeShown = want;
        repaint (pieces[cChrome].area);
        if (maximised && ! want) setMouseCursor (juce::MouseCursor::NoCursor);
    }
}

//==============================================================================
// Drawing thread

void Visualiser::newOpenGLContextCreated()
{
    juce::String error;
    renderer->create (error);
    const juce::SpinLock::ScopedLockType lock (readout.lock);
    readout.error = error;
    if (error.isNotEmpty()) std::fprintf (stderr, "visualiser shaders: %s\n", error.toRawUTF8());
}

void Visualiser::openGLContextClosing()
{
    renderer->destroy();
}

void Visualiser::renderOpenGL()
{
    using namespace juce::gl;
    Settings s;
    std::shared_ptr<const Picture> image;
    std::shared_ptr<VideoLoop> film;
    juce::Rectangle<int> area;
    bool ownWindow = false, isBehind = false;
    {
        const juce::SpinLock::ScopedLockType lock (sharedLock);
        s = shared;
        image = sharedPic;
        film = sharedVideo;
        area = sharedArea;
        ownWindow = sharedOwnWindow;
        isBehind = sharedBehind;
    }

    // GLOWTAG_VIS_STATS=1 prints how fast the picture is really being drawn, and on what
    static const bool stats = juce::SystemStats::getEnvironmentVariable ("GLOWTAG_VIS_STATS", {}).getIntValue() != 0;
    const double frameStart = juce::Time::getMillisecondCounterHiRes();
    if (stats)
    {
        if (statFrames == 0 && statSince == 0.0)
            std::fprintf (stderr, "visualiser: drawn by %s (%s)\n", (const char*) glGetString (GL_RENDERER), (const char*) glGetString (GL_VERSION));
        if (statSince == 0.0) statSince = frameStart;
        if (statLast > 0.0) statWorst = juce::jmax (statWorst, frameStart - statLast);
        statLast = frameStart;
        ++statFrames;
        if (frameStart - statSince >= 2000.0)
        {
            const int panels = statPanels.exchange (0);
            std::fprintf (stderr, "visualiser: %s, %.1f frames a second, longest gap %.0f ms, picture takes %.2f ms a frame, %d x %d, panel redrawn %d times at %.2f ms each (slowest %.1f)\n",
                          isBehind ? (ownWindow ? "behind (own window)" : "behind (one window)") : "full window",
                          statFrames * 1000.0 / (frameStart - statSince), statWorst, statWork / statFrames,
                          juce::roundToInt ((float) area.getWidth() * (float) gl.getRenderingScale()), juce::roundToInt ((float) area.getHeight() * (float) gl.getRenderingScale()),
                          panels, statPanel.exchange (0.0) / juce::jmax (1, panels), statPanelWorst.exchange (0.0));
            statSince = frameStart; statFrames = 0; statWorst = 0.0; statWork = 0.0;
        }
    }
    juce::OpenGLHelpers::clear (juce::Colour (0xff0b0b0d));
    GLint framebuffer = 0, viewport[4] = {};
    glGetIntegerv (GL_FRAMEBUFFER_BINDING, &framebuffer);
    glGetIntegerv (GL_VIEWPORT, viewport);
    const float scale = (float) gl.getRenderingScale();
    const int windowHeight = viewport[3];
    Renderer::Out out { (unsigned int) framebuffer,
                        juce::roundToInt ((float) area.getX() * scale),
                        windowHeight - juce::roundToInt ((float) area.getBottom() * scale),
                        juce::roundToInt ((float) area.getWidth() * scale),
                        juce::roundToInt ((float) area.getHeight() * scale),
                        isBehind ? 1.0f - 0.5f * s.v[F::back] : 1.0f };
    const float dx = dragX.load(), dy = dragY.load();
    renderer->video = film;
    renderer->frame (s, ctx.engine.visListener, latency.load(), out, { dx, dx < 0.0f ? -1.0f : 1.0f - dy }, readout, image);
    glBindFramebuffer (GL_FRAMEBUFFER, (GLuint) framebuffer);
    glViewport (viewport[0], viewport[1], viewport[2], viewport[3]);
    if (stats) { glFlush(); statWork += juce::Time::getMillisecondCounterHiRes() - frameStart; }
}

//==============================================================================
// The controls: the Monitor layout settled in the mockup. A bar along the top holds the modes, the looks and
// the scenes; under it the shape card stands beside the picture's screen; the other sections are a row beneath.
// On the routing page the music follow card takes the shape card's place.

namespace
{
    // Each card's own height when it is 392 wide, and the widest its contents are allowed to spread
    //                              top     follow  shape   colour  motion  signal  hits    trails  special bands   gates   route
    constexpr float cardHeight[] = { 118.0f, 306.0f, 306.0f, 306.0f, 306.0f, 306.0f, 306.0f, 306.0f, 306.0f, 452.0f, 452.0f, 452.0f };
    constexpr float cardSpread[] = { 4000.0f, 560.0f, 560.0f, 560.0f, 560.0f, 560.0f, 560.0f, 560.0f, 560.0f, 560.0f, 560.0f, 840.0f };
    constexpr float designWidth = 1700.0f, designHeight = 894.0f;       // smaller windows shrink the whole panel to fit

    float cardScale (juce::Rectangle<float> box, float drawnWide, float drawnTall) { return juce::jmin (box.getWidth() / drawnWide, box.getHeight() / drawnTall); }

    // Where a frequency sits along the listening bands' scale, and back
    float hzToT (float hz) { return std::log (hz / Settings::lowestHz) / std::log (Settings::highestHz / Settings::lowestHz); }
    float tToHz (float t)  { return Settings::lowestHz * std::pow (Settings::highestHz / Settings::lowestHz, juce::jlimit (0.0f, 1.0f, t)); }
    juce::String hzText (float hz)
    {
        if (hz < 1000.0f) return juce::String (juce::roundToInt (hz)) + " Hz";
        const int tenths = juce::roundToInt (hz / 100.0f);
        return (tenths % 10 == 0 ? juce::String (tenths / 10) : juce::String ((float) tenths / 10.0f, 1)) + " kHz";
    }
}

Visualiser::Layout Visualiser::layout() const
{
    Layout l;
    l.designWidth.fill (panelWidth);
    for (size_t n = 0; n < l.designHeight.size(); ++n) l.designHeight[n] = n < (size_t) cChrome ? cardHeight[n] : 306.0f;
    const float w = (float) getWidth(), h = (float) getHeight();
    const float size = 19.0f;
    if (maximised || w < 80.0f || h < 80.0f)
    {
        l.screen = getLocalBounds().toFloat();
        const float tw = Neon::textWidth ("show controls", size);
        l.box[cChrome] = { w - 26.0f - tw, 10.0f, tw + 12.0f, 34.0f };
        l.shown[cChrome] = true;
        return l;
    }
    l.Z = juce::jmin (1.0f, w / designWidth, h / designHeight);
    const float W = w / l.Z, H = h / l.Z, g = 12.0f, X0 = 12.0f, Y0 = 12.0f, AW = W - 24.0f, AH = H - 24.0f;
    auto put = [&l] (int n, float x, float y, float cw, float ch) { l.box[(size_t) n] = juce::Rectangle<float> (x, y, cw, ch) * l.Z; l.shown[(size_t) n] = true; };

    // The row of sections is only as tall as its cards need, so the screen gets the rest
    const bool routing = page == 1;
    const bool inkwellRow = (settings.style == inkwell || settings.style == forest) && ! routing;      // inkwell's and forest's six cards are taller
    const float rowHeight = routing ? AH * 0.45f : inkwellRow ? juce::jmin (AH * 0.46f, (AW - 5.0f * g) / 6.0f / panelWidth * 345.0f + 6.0f)
                                                              : juce::jmin (AH * 0.44f, (AW - 4.0f * g) / 5.0f / panelWidth * 306.0f + 6.0f);
    const float sh = std::round (AH - g - rowHeight), th = juce::jlimit (84.0f, 104.0f, AH * 0.105f), y1 = Y0 + th + g, ssh = sh - th - g;
    const float rw = juce::jlimit (320.0f, 520.0f, AW * 0.27f);
    put (cTop, X0, Y0, AW, th);
    l.screen = (juce::Rectangle<float> (X0 + rw + g, y1, AW - rw - g, ssh) * l.Z).toNearestInt().toFloat();
    // The card beside the screen is as tall as the screen: its contents are told how much room they have
    const int side = routing ? cFollow : cShape;
    put (side, X0, y1, rw, ssh);
    l.designHeight[(size_t) side] = juce::jmax (inkwellRow ? 452.0f : 306.0f, ssh / (rw / panelWidth));

    const float ry = Y0 + sh + g;
    if (routing)
    {
        const float w1 = std::round (AW * 0.23f), w2 = std::round (AW * 0.25f);
        put (cBands, X0, ry, w1, rowHeight);
        put (cGates, X0 + w1 + g, ry, w2, rowHeight);
        put (cRoute, X0 + w1 + w2 + 2.0f * g, ry, AW - w1 - w2 - 2.0f * g, rowHeight);
    }
    else
    {
        // The bottom row: shape has moved up beside the screen, so these cards are wider; tv adds its signal card
        struct Row { int count; int cards[6]; float weight[6]; };
        static const Row plainRow   { 4, { cColour, cMotion, cTrails, cSpecial, 0 }, { 1.2f, 1.2f, 0.6f, 1.0f, 0.0f } },
                         kaleidoRow { 4, { cColour, cMotion, cTrails, cSpecial, 0 }, { 1.45f, 0.9f, 0.42f, 0.88f, 0.0f } },
                         lotusRow   { 4, { cColour, cMotion, cTrails, cSpecial, 0 }, { 1.45f, 1.0f, 0.42f, 1.05f, 0.0f } },
                         pictureRow { 4, { cColour, cMotion, cTrails, cSpecial, 0 }, { 1.4f, 1.1f, 0.42f, 1.03f, 0.0f } },
                         tvRow      { 5, { cColour, cMotion, cSignal, cTrails, cSpecial }, { 1.36f, 1.04f, 1.04f, 0.42f, 1.14f } },
                         hitsRow    { 5, { cColour, cMotion, cHits, cTrails, cSpecial }, { 1.42f, 1.0f, 0.7f, 0.5f, 1.08f } },    // ink, liquid and bloom
                         // inkwell: colour, pattern, light and dark, mirrors, picture, trails
                         inkwellRow6 { 6, { cColour, cMotion, cSignal, cHits, cSpecial, cTrails }, { 1.0f, 1.1f, 1.04f, 1.16f, 1.12f, 0.62f } },
                         forestRow6 { 6, { cColour, cMotion, cSignal, cHits, cSpecial, cTrails }, { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f } };
        const bool withHits = settings.style == ink || settings.style == liquid || settings.style == bloom;
        const auto& row = settings.style == forest ? forestRow6 : settings.style == inkwell ? inkwellRow6 : withHits ? hitsRow : settings.style == tvStyle ? tvRow : settings.style == pictureStyle ? pictureRow : settings.style == lotus ? lotusRow : settings.style == kaleido ? kaleidoRow : plainRow;
        float total = 0.0f;
        for (int i = 0; i < row.count; ++i) total += row.weight[i];
        const float unit = (AW - (float) (row.count - 1) * g) / total;
        float x = X0;
        for (int i = 0; i < row.count; ++i)
        {
            put (row.cards[i], x, ry, unit * row.weight[i], rowHeight);
            l.designWidth[(size_t) row.cards[i]] = panelWidth * row.weight[i] * (inkwellRow ? 5.6f : 5.0f) / total;
            if (inkwellRow) l.designHeight[(size_t) row.cards[i]] = 372.0f;
            x += unit * row.weight[i] + g;
        }
    }
    const float fs = 15.0f * l.Z, tw = Neon::textWidth ("fill window", fs);
    l.box[cChrome] = { l.screen.getRight() - 20.0f * l.Z - tw, l.screen.getBottom() - 34.0f * l.Z, tw + 12.0f * l.Z, 28.0f * l.Z };
    l.shown[cChrome] = true;
    return l;
}

// Everything the panel is made of. One of these lives for the drawing of one card.
struct Visualiser::Draw
{
    Visualiser& v;
    juce::Graphics& g;
    Piece& piece;
    int card;
    int ci = 0, fixCi = -1;
    juce::AffineTransform place {};
    const juce::Colour grey { 0xff8d8f96 }, dim { 0xff6d7078 };

    Settings& S() { return v.settings; }
    juce::Colour nc()
    {
        auto& th = Theme::get();
        if (fixCi >= 0) return fixCi == 8 && th.isRainbow() ? juce::Colour (0xffd8dae0) : th.isRainbow() ? th.pal (fixCi) : th.themeColour();      // one colour for a whole section
        return th.isRainbow() ? th.pal (ci++) : th.themeColour();
    }
    static juce::Colour hsl (float degrees, float s, float l)
    {
        float h = std::fmod (degrees / 360.0f, 1.0f);
        if (h < 0.0f) h += 1.0f;
        return juce::Colour::fromHSL (h, s, l, 1.0f);
    }
    // Hits and moving parts are kept in the component's own coordinates; the glow in the card's picture's
    void setPlace (const juce::AffineTransform& t)
    {
        place = t;
        Neon::glow().base = Neon::glow().current = t.translated ((float) -piece.area.getX(), (float) -piece.area.getY());
    }

    void hit (juce::Rectangle<float> box, std::function<void (float, float)> drag, std::function<void()> click = {}, std::function<void()> reset = {}, std::function<void()> up = {})
    {
        Hit h;
        h.box = box.transformedBy (place);
        if (drag != nullptr)
            h.drag = [drag, inv = place.inverted()] (float x, float y) { const auto p = juce::Point<float> (x, y).transformedBy (inv); drag (p.x, p.y); };
        h.click = std::move (click);
        h.reset = std::move (reset);
        h.up = std::move (up);
        h.card = card;
        piece.hits.push_back (std::move (h));
    }
    // A control of the panel itself (a page, a scene): not something a lane can drive
    void ui (juce::Rectangle<float> box, std::function<void()> click)
    {
        hit (box, {}, std::move (click));
        piece.hits.back().setting = false;
    }
    void block (juce::Rectangle<float> box) { hit (box, {}); }          // takes the pointer and does nothing
    // A part that moves with the music: `box` is all it ever covers, so only that is drawn again
    void dyn (juce::Rectangle<float> box, std::function<void (juce::Graphics&)> f)
    {
        piece.live.push_back ({ place, box.transformedBy (place).getSmallestIntegerContainer().expanded (2), std::move (f) });
    }

    void tube (const Line& l, juce::Colour c, float w = 1.0f, bool off = false)
    {
        Neon::TubeOptions o;
        o.w = w; o.off = off; o.style = 0;
        Neon::tube (g, l, c, o);
    }
    static void tubeOn (juce::Graphics& gg, const Line& l, juce::Colour c, float w)
    {
        Neon::TubeOptions o;
        o.w = w; o.style = 0;
        Neon::tube (gg, l, c, o);
    }
    float word (const juce::String& t, float x, float y, float size, juce::Colour c, bool on, Neon::Align al = Neon::Align::left)
    {
        return Neon::text (g, t, x, y, size, c, on ? 1.0f : 0.0f, al);
    }
    void small (const juce::String& t, float x, float y, juce::Colour c, Neon::Align al = Neon::Align::left, float size = 11.0f)
    {
        Neon::label (g, t, x, y, al, c, size);
    }
    // A card's title: quiet letter-spaced serif capitals, with an optional note beside it
    void heading (const juce::String& t, float x, float y, const juce::String& note = {})
    {
        juce::GlyphArrangement ga;
        ga.addLineOfText (Theme::get().heading (12.5f), t.toUpperCase(), x, y);
        for (int i = 0; i < ga.getNumGlyphs(); ++i) ga.getGlyph (i).moveBy (3.2f * (float) i, 0.0f);
        g.setColour (juce::Colour (0xffa3a5ac));
        ga.draw (g);
        if (note.isNotEmpty()) small (note, ga.getBoundingBox (0, -1, true).getRight() + 14.0f, y - 1.0f, dim);
    }
    void glassBox (juce::Rectangle<float> r, float radius, juce::Colour fill)
    {
        g.setColour (fill);
        g.fillRoundedRectangle (r, radius);
        g.setColour (juce::Colour (0xff3a3c42));
        g.drawRoundedRectangle (r, radius, 1.0f);
    }

    std::function<void()> resetOf (int key)
    {
        return [this_ = &v, key]
        {
            Settings defaults;
            this_->settings.v[(size_t) key] = defaults.v[(size_t) key];
            this_->last = juce::String (faderLabel (key)) + "  " + faderText (key, defaults.v[(size_t) key]);
            this_->edited = true;
            this_->changed();
        };
    }
    // The closures outlive this object, so they reach the visualiser through a plain pointer
    std::function<void (float)> setter (int key)
    {
        return [this_ = &v, key] (float value)
        {
            auto& s = this_->settings;
            s.v[(size_t) key] = juce::jlimit (0.0f, 1.0f, value);
            this_->last = juce::String (faderLabel (key)) + "  " + faderText (key, s.v[(size_t) key]);
            this_->edited = true;
            this_->changed();
        };
    }
    juce::String name (int key) { return juce::String (faderLabel (key)).toLowerCase(); }
    // A control's value (left out while it follows a macro: the macro's mark under it shows where it really is)
    void valTxt (int key, float x, float y, Neon::Align al = Neon::Align::right) { if (S().mapOf (key) == nullptr) small (faderText (key, S().v[(size_t) key]), x, y, grey, al); }

    // A row of sign words, one lit
    float words (const juce::StringArray& list, float x, float y, float size, juce::Colour c, int selected, float gap, std::function<void (int)> pick, bool setting = true)
    {
        float cx = x;
        for (int i = 0; i < list.size(); ++i)
        {
            const float w = word (list[i], cx, y, size, c, i == selected);
            hit ({ cx - 4.0f, y - size, w + 8.0f, size * 1.3f }, {}, [pick, i] { pick (i); });
            piece.hits.back().setting = setting;
            cx += w + gap;
        }
        return cx;
    }

    // Tall tube you drag up and down; a small bead beside it bounces with the music
    void vtube (int key, float x, float y, float h, juce::Colour c, std::function<float()> signal, const juce::String& label = {})
    {
        const float val = S().v[(size_t) key];
        tube ({ { x, y + h }, { x, y } }, c, 1.0f, true);
        if (val > 0.01f) tube ({ { x, y + h }, { x, y + h - h * val } }, c);
        Neon::bulb (g, x, y + h - h * val, c, 1.0f, 5.5f);
        word (label.isEmpty() ? name (key) : label, x, y + h + 22.0f, 14.0f, c, true, Neon::Align::centre);
        keyHit (key, { x - 24.0f, y - 10.0f, 48.0f, h + 38.0f }, [y, h] (float, float py) { return (y + h - py) / h; });
        macroMark (key, x - 20.0f, y + h + 28.0f, 40.0f, c, true);
        dyn ({ x + 8.0f, y - 4.0f, 8.0f, h + 8.0f }, [=] (juce::Graphics& gg) { const float lv = juce::jlimit (0.0f, 1.0f, signal()); Neon::bulb (gg, x + 12.0f, y + h - h * val * lv, c, 0.3f + lv * 0.7f, 3.0f); });
    }

    // Dial: drag round the ring; the spokes keep turning to show what it does
    void wheel (int key, float cx, float cy, float R, juce::Colour c, std::function<float()> angle, const juce::String& label = {})
    {
        const float val = S().v[(size_t) key], a0 = juce::MathConstants<float>::pi * 0.75f, a1 = juce::MathConstants<float>::pi * 2.25f;
        auto arc = [&] (float t0, float t1)
        {
            Line p;
            for (int i = 0; i <= 28; ++i) { const float a = a0 + (a1 - a0) * (t0 + (t1 - t0) * (float) i / 28.0f); p.push_back ({ cx + std::cos (a) * R, cy + std::sin (a) * R }); }
            return p;
        };
        tube (arc (0.0f, 1.0f), c, 1.0f, true);
        if (val > 0.01f) tube (arc (0.0f, val), c);
        const float a = a0 + (a1 - a0) * val;
        Neon::bulb (g, cx + std::cos (a) * R, cy + std::sin (a) * R, c, 1.0f, 5.5f);
        word (label.isEmpty() ? name (key) : label, cx, cy + R + 20.0f, 14.0f, c, true, Neon::Align::centre);
        valTxt (key, cx, cy + R + 34.0f, Neon::Align::centre);
        keyHit (key, { cx - R - 12.0f, cy - R - 12.0f, R * 2.0f + 24.0f, R * 2.0f + 50.0f }, [cx, cy, a0, a1] (float px, float py)
        {
            float t = std::atan2 (py - cy, px - cx);
            if (t < juce::MathConstants<float>::halfPi) t += juce::MathConstants<float>::twoPi;
            return (t - a0) / (a1 - a0);
        });
        macroMark (key, cx - R, cy + R + 22.0f, R * 2.0f, c, true);
        const float inner = R - 9.0f;
        dyn ({ cx - inner, cy - inner, inner * 2.0f, inner * 2.0f }, [=] (juce::Graphics& gg)
        {
            const float th = angle();
            for (int i = 0; i < 3; ++i)
            {
                const float b = th + (float) i * 2.0944f;
                tubeOn (gg, { { cx + std::cos (b) * 5.0f, cy + std::sin (b) * 5.0f }, { cx + std::cos (b) * (R - 10.0f), cy + std::sin (b) * (R - 10.0f) } }, c, 0.6f);
            }
        });
    }

    // Shaped tube fader: the tube itself shows what the control does
    enum Shape { plain, wave, jag, comet, rings, rainbow };
    void sfader (int key, float x, float y, float w, juce::Colour c, Shape kind, const juce::String& label = {}, bool showValue = true)
    {
        if (macroFader (key, x, y, w, c, kind, label)) return;
        const float val = S().v[(size_t) key];
        const int N = 44;
        auto f = [&] (float t) { return kind == wave ? std::sin (t * 20.0f) * 9.0f * t : kind == jag ? ((juce::roundToInt (t * (float) N) % 2) != 0 ? 1.0f : -1.0f) * 7.0f * t : 0.0f; };
        auto pts = [&] (float a, float b)
        {
            Line p;
            const int n = juce::jmax (2, juce::roundToInt ((float) N * (b - a)));
            for (int i = 0; i <= n; ++i) { const float t = a + (b - a) * (float) i / (float) n; p.push_back ({ x + w * t, y + f (t) }); }
            return p;
        };
        if (kind == rainbow) c = hsl (val * 330.0f, 0.9f, 0.6f);
        word (label.isEmpty() ? name (key) : label, x, y - 16.0f, 16.0f, c, true);
        if (showValue) valTxt (key, x + w, y - 17.0f);
        if (kind == rainbow)
        {
            const int n = 14;
            for (int i = 0; i < n; ++i)
            {
                const float t0 = (float) i / (float) n, t1 = (float) (i + 1) / (float) n;
                tube ({ { x + w * t0 + 1.5f, y }, { x + w * t1 - 1.5f, y } }, hsl (t0 * 330.0f, 0.9f, 0.6f), 1.0f, t0 >= val);
            }
        }
        else
        {
            tube (pts (0.0f, 1.0f), c, 1.0f, true);
            if (val > 0.02f) tube (pts (0.0f, val), c);
        }
        if (kind == comet)
            for (int j = 1; j <= 4; ++j) { const float t = val - (float) j * 0.065f; if (t > 0.0f) Neon::bulb (g, x + w * t, y, c, 0.75f - (float) j * 0.15f, 4.6f - (float) j * 0.6f); }
        if (kind == rings)
        {
            const float gap = 10.0f + val * 34.0f;
            int j = 0;
            for (float px = x + w - 6.0f; px > x + w * val + 12.0f; px -= gap, ++j)
            {
                const float R = 7.0f - (float) j * 0.5f;
                if (R < 2.0f) break;
                Line q;
                for (int i = 0; i <= 16; ++i) q.push_back ({ px + std::cos ((float) i * 0.3927f) * R * 0.5f, y + std::sin ((float) i * 0.3927f) * R });
                tube (q, c, 0.6f);
            }
        }
        Neon::bulb (g, x + w * val, y + f (val), c, 1.0f, 5.5f);
        macroRange (key, x, y, w, c);
        faderHit (key, x, y, w);
    }

    //==========================================================================
    // The macros, in every mode. A fader that follows a macro is drawn plain, with its moving part on the live
    // layer (the macro can move it with the music without the card being drawn again), and a mark under it for
    // its range.
    void faderHit (int key, float x, float y, float w)
    {
        keyHit (key, { x - 10.0f, y - 30.0f, w + 20.0f, 46.0f }, [x, w] (float px, float) { return (px - x) / w; });
    }
    // Any control that sets one fader: `at` turns a pointer position into its value. While a macro is being mapped
    // a tap adds it to the macro, and a control that follows a macro stays where the macro puts it.
    void keyHit (int key, juce::Rectangle<float> box, std::function<float (float, float)> at)
    {
        auto* self = &v;
        // A double-click leaves a control alone while it follows a macro or while one is being mapped
        hit (box, [self, set = setter (key), key, at] (float px, float py) { self->macroFaderDrag (key, at (px, py), px, py, set); },
             [self] { self->macPress = {}; self->macPress.pending = true; },
             [self, key, reset = resetOf (key)] { if (self->macLearn < 0 && self->settings.mapOf (key) == nullptr) reset(); },
             [self] { self->macroFaderUp(); });
    }
    // Under one of the drawn controls (a dial, a tray, a thermometer...): its macro range, with a lamp on it
    // that shows where the macro has it right now. `centred` is for the narrow ones: the line takes the place
    // of the value, with the macro's number after it.
    void macroMark (int key, float x, float y, float w, juce::Colour c, bool centred = false)
    {
        macroRange (key, x, y, w, c, centred);
        int which = -1;
        const auto* m = S().mapOf (key, &which);
        if (m == nullptr) return;
        const float lo = m->lo, hi = m->hi;
        auto* r = &v.readout;
        dyn ({ x - 8.0f, y + 2.0f, w + 16.0f, 12.0f }, [=] (juce::Graphics& gg)
        {
            const float val = juce::jlimit (0.0f, 1.0f, lo + (hi - lo) * r->macro[(size_t) which].load());
            Neon::bulb (gg, x + w * val, y + 8.0f, c, 1.0f, 4.0f);
        });
    }
    bool macroFader (int key, float x, float y, float w, juce::Colour c, Shape kind, const juce::String& label)
    {
        int which = -1;
        const auto* m = S().mapOf (key, &which);
        if (m == nullptr) return false;
        if (kind == rainbow) c = hsl (S().v[(size_t) key] * 330.0f, 0.9f, 0.6f);
        word (label.isEmpty() ? name (key) : label, x, y - 16.0f, 16.0f, c, true);
        tube ({ { x, y }, { x + w, y } }, c, 1.0f, true);
        macroRange (key, x, y, w, c);
        const float lo = m->lo, hi = m->hi;
        auto* r = &v.readout;
        dyn ({ x - 8.0f, y - 28.0f, w + 16.0f, 36.0f }, [=] (juce::Graphics& gg)
        {
            const float val = juce::jlimit (0.0f, 1.0f, lo + (hi - lo) * r->macro[(size_t) which].load());
            if (val > 0.02f) tubeOn (gg, { { x, y }, { x + w * val, y } }, c, 1.0f);
            Neon::bulb (gg, x + w * val, y, c, 1.0f, 5.5f);
            Neon::label (gg, faderText (key, val), x + w, y - 17.0f, Neon::Align::right, juce::Colour (0xff8d8f96), 11.0f);
        });
        faderHit (key, x, y, w);
        return true;
    }
    // Under a mapped fader, its range: the macro's 0 lands on one end, its max on the other. While a macro is
    // being mapped, every fader shows a faint line there to say it can be tapped.
    void macroRange (int key, float x, float y, float w, juce::Colour c, bool centred = false)
    {
        int which = -1;
        const auto* m = S().mapOf (key, &which);
        if (m == nullptr) { if (v.macLearn >= 0) tube ({ { x, y + 8.0f }, { x + w, y + 8.0f } }, c, 0.3f, true); return; }
        const float a = x + w * m->lo, b = x + w * m->hi, lw = v.macLearn == which ? 0.75f : 0.45f;
        tube ({ { a, y + 8.0f }, { b, y + 8.0f } }, c, lw);
        for (float e : { a, b }) tube ({ { e, y + 3.0f }, { e, y + 13.0f } }, c, lw);
        if (v.macLearn == which) { Neon::bulb (g, a, y + 8.0f, c, 0.6f, 3.0f); Neon::bulb (g, b, y + 8.0f, c, 1.0f, 3.4f); }
        if (centred) small ("m" + juce::String (which + 1), x + w + 7.0f, y + 11.5f, c.withAlpha (0.85f), Neon::Align::left, 10.5f);
        else         small ("macro " + juce::String (which + 1), x + w - 36.0f, y - 17.0f, c.withAlpha (0.85f), Neon::Align::right, 10.5f);
    }
    // The six knobs in the top bar, with map (done) under each
    void macros (float x, float yb, float w)
    {
        if (w < 150.0f) return;
        auto* self = &v;
        auto* r = &v.readout;
        heading ("macros", x, yb + 28.0f);
        const float sp = juce::jmin (76.0f, w / 6.0f), R = juce::jmin (14.0f, sp * 0.26f), A0 = juce::MathConstants<float>::pi * 0.75f, AR = juce::MathConstants<float>::pi * 1.5f;
        for (int i = 0; i < numMacros; ++i)
        {
            const float cx = x + sp * ((float) i + 0.5f), cy = yb + 60.0f;
            const auto col = nc();
            const bool on = v.macLearn == i;
            const auto& mc = S().mac[(size_t) i];
            auto arc = [&] (float a, float b)
            {
                Line p;
                for (int j = 0; j <= 24; ++j) { const float t = A0 + AR * (a + (b - a) * (float) j / 24.0f); p.push_back ({ cx + std::cos (t) * R, cy + std::sin (t) * R }); }
                return p;
            };
            tube (arc (0.0f, 1.0f), col, 0.5f, true);
            if (mc.v > 0.01f) tube (arc (0.0f, mc.v), col, 0.6f);
            if (on) tube (Neon::roundRect (cx - sp * 0.5f + 3.0f, yb + 36.0f, sp - 6.0f, 72.0f, 8.0f), col, 0.45f);
            word (juce::String (i + 1), cx, cy + 5.0f, 13.0f, col, ! mc.maps.empty() || on, Neon::Align::centre);
            dyn ({ cx - R - 5.0f, cy - R - 5.0f, R * 2.0f + 10.0f, R * 2.0f + 10.0f }, [=] (juce::Graphics& gg)
            {
                const float t = A0 + AR * r->macro[(size_t) i].load();
                Neon::bulb (gg, cx + std::cos (t) * R, cy + std::sin (t) * R, col, 1.0f, 3.6f);
            });
            const int nm = juce::jmin (5, (int) mc.maps.size());
            for (int j = 0; j < nm; ++j) Neon::bulb (g, cx - (float) (nm - 1) * 2.5f + (float) j * 5.0f, cy + R + 5.0f, col, 0.8f, 1.1f);
            hit ({ cx - sp * 0.5f, cy - R - 8.0f, sp, 2.0f * R + 12.0f }, [self, i] (float px, float py) { self->macroKnobDrag (i, px, py); },
                 [self] { self->macPress = {}; self->macPress.pending = true; },
                 [self, i] { self->settings.mac[(size_t) i].v = 0.0f; self->last = "macro " + juce::String (i + 1) + "  0%"; self->edited = true; self->changed(); });
            word (on ? "done" : "map", cx, yb + 97.0f, 12.5f, col, on, Neon::Align::centre);
            ui ({ cx - sp * 0.5f, yb + 84.0f, sp, 18.0f }, [self, i] { self->toggleMacLearn (i); });
        }
    }

    // A row of lamps you click to pick a count
    void bulbCount (int key, int n, float x, float y, float w, juce::Colour c, bool fromZero)
    {
        const int idx = juce::roundToInt (S().v[(size_t) key] * (float) (n - 1));
        const float gap = (w - 16.0f) / (float) (n - 1);
        word (name (key), x, y - 16.0f, 16.0f, c, true);
        valTxt (key, x + w, y - 17.0f);
        for (int i = 0; i < n; ++i)
        {
            const bool on = fromZero ? (i > 0 && i <= idx) : i <= idx;
            Neon::bulb (g, x + 8.0f + (float) i * gap, y, c, on ? 1.0f : 0.0f, i == 0 && fromZero ? 3.0f : 5.0f);
        }
        keyHit (key, { x - 6.0f, y - 30.0f, w + 12.0f, 46.0f }, [x, gap, n] (float px, float)
        {
            return std::round (juce::jlimit (0.0f, (float) (n - 1), (px - x - 8.0f) / gap)) / (float) (n - 1);
        });
        macroMark (key, x, y + 2.0f, w, c);
    }

    // Colour ring: the lamp's angle is the hue, its distance from the middle is the tint
    void hueWheel (float cx, float cy, float R)
    {
        const int n = 30, hueKey = S().hueKey(), tintKey = S().tintKey();
        const float twoPi = juce::MathConstants<float>::twoPi;
        for (int i = 0; i < n; ++i)
        {
            const float a0 = (float) i / (float) n * twoPi + 0.03f, a1 = (float) (i + 1) / (float) n * twoPi - 0.03f;
            Line p;
            for (int j = 0; j <= 3; ++j) { const float a = a0 + (a1 - a0) * (float) j / 3.0f; p.push_back ({ cx + std::cos (a) * R, cy + std::sin (a) * R }); }
            tube (p, hsl (((float) i + 0.5f) / (float) n * 360.0f, 0.9f, 0.58f), 0.8f);
        }
        const auto pal = S().palette();
        const float hue = S().v[(size_t) hueKey], tint = S().v[(size_t) tintKey], h = hue * 360.0f;
        const int tones = S().w[(size_t) S().tonesKey()];
        const float others[2] = { tones == 0 ? h - 60.0f * tint : tones == 2 ? h + 150.0f : tones == 3 ? h + 120.0f : h + 180.0f,
                                  tones == 0 ? h + 22.0f * tint : tones == 2 ? h + 210.0f : tones == 3 ? h + 240.0f : h - 30.0f * tint };
        for (int i = 0; i < 2; ++i)
        {
            const float b = others[i] / 180.0f * juce::MathConstants<float>::pi;
            Neon::bulb (g, cx + std::cos (b) * (R - 11.0f), cy + std::sin (b) * (R - 11.0f), pal[(size_t) i + 1], 0.9f, 3.5f);
        }
        const float rr = R * (0.25f + 0.55f * tint), a = hue * twoPi, lx = cx + std::cos (a) * rr, ly = cy + std::sin (a) * rr;
        tube ({ { cx, cy }, { lx, ly } }, pal[0], 0.6f);
        Neon::bulb (g, cx, cy, pal[0], 0.5f, 3.0f);
        Neon::bulb (g, lx, ly, pal[0], 1.0f, 7.0f);
        hit ({ cx - R - 10.0f, cy - R - 10.0f, R * 2.0f + 20.0f, R * 2.0f + 20.0f }, [this_ = &v, hueKey, tintKey, cx, cy, R] (float px, float py)
        {
            const float dx = px - cx, dy = py - cy;
            auto& s = this_->settings;
            float hh = std::fmod (std::atan2 (dy, dx) / juce::MathConstants<float>::twoPi, 1.0f);
            if (hh < 0.0f) hh += 1.0f;
            s.v[(size_t) hueKey] = hh;
            s.v[(size_t) tintKey] = juce::jlimit (0.0f, 1.0f, (std::hypot (dx, dy) / R - 0.25f) / 0.55f);
            this_->last = "Hue  " + faderText (hueKey, hh) + "   Tint  " + faderText (tintKey, s.v[(size_t) tintKey]);
            this_->edited = true;
            this_->changed();
        });
    }

    // Pad: drag the lamp, the lines inside show the flow you get
    void xyPad (int kx, int ky, float x, float y, float w, float h, juce::Colour c)
    {
        const float vx = S().v[(size_t) kx], vy = S().v[(size_t) ky];
        glassBox ({ x, y, w, h }, 10.0f, juce::Colour (0x80080a0a));
        for (int j = 0; j < 3; ++j)
        {
            Line p;
            for (float px = x + 10.0f; px <= x + w - 10.0f; px += 4.0f)
                p.push_back ({ px, y + h * (0.26f + 0.24f * (float) j) + std::sin ((px - x) * (0.045f + vx * 0.22f) + (float) j * 1.3f) * (1.5f + vy * 8.0f) });
            tube (p, c, 0.6f, j != 1);
        }
        Neon::bulb (g, x + 10.0f + (w - 20.0f) * vx, y + h - 10.0f - (h - 20.0f) * vy, c, 1.0f, 6.5f);
        word (name (ky) + " up", x, y + h + 18.0f, 13.0f, c, true);
        word (name (kx) + " across", x + w, y + h + 18.0f, 13.0f, c, true, Neon::Align::right);
        hit ({ x, y, w, h }, [this_ = &v, kx, ky, x, y, w, h] (float px, float py)
        {
            auto& s = this_->settings;
            s.v[(size_t) kx] = juce::jlimit (0.0f, 1.0f, (px - x - 10.0f) / (w - 20.0f));
            s.v[(size_t) ky] = juce::jlimit (0.0f, 1.0f, (y + h - 10.0f - py) / (h - 20.0f));
            this_->last = juce::String (faderLabel (ky)) + "  " + faderText (ky, s.v[(size_t) ky]) + "   " + faderLabel (kx) + "  " + faderText (kx, s.v[(size_t) kx]);
            this_->edited = true;
            this_->changed();
        });
    }

    void layersPic (float x, float y, juce::Colour c, int key)
    {
        const float d = S().v[(size_t) key] * 11.0f;
        for (int j = 2; j >= 0; --j)
            tube (Neon::roundRect (x + (float) j * d, y - (float) j * d * 0.7f, 46.0f, 28.0f, 6.0f), c, 0.6f, j > 0 && S().v[(size_t) key] < 0.02f);
    }

    // Picture buttons: the look (row 0) and the form (row 1) of the mode
    static int iconCount (int style, int row)
    {
        static const int counts[numStyles][2] = { { 3, 4 }, { 3, 4 }, { 3, 3 }, { 3, 3 }, { 3, 3 }, { 3, 3 }, { 3, 4 }, { 3, 7 }, { 6, 5 }, { 5, 6 } };
        return counts[style][row];
    }
    void iconRow (int row, float x, float y, float bw, juce::Colour c)
    {
        static const char* const names[numStyles][2][7] = { { { "smoke", "oil", "neon" }, { "blot", "petals", "rays", "tiles" } },
                                                            { { "lamp", "glass", "neon" }, { "drift", "lava", "orbit", "mirror" } },
                                                            { { "grains", "dust", "bulbs" }, { "square", "round", "ripple" } },
                                                            { { "glow", "lines", "relief" }, { "coral", "cells", "maze" } },
                                                            { { "glass", "jewels", "neon" }, { "wheel", "tiles", "facets" } },
                                                            { { "soft", "glass", "neon" }, { "petals", "scales", "spikes" } },
                                                            { { "smoke", "oil", "neon" }, { "pours", "beats", "parts", "melts" } },
                                                            { { "tube", "grille", "mono" }, { "scope", "glitch", "synth", "feedback", "scan", "vhs", "video" } },
                                                            { { "velvet", "tank", "noir", "silk", "ember", "picture" }, { "drops", "plumes", "veils", "rings", "tendrils" } },
                                                            { { "night", "fairy", "dusk", "blacklight", "neon" }, { "grove", "woods", "meadow", "giants", "marsh", "enchanted" } } };
        const int style = S().style, key = row == 0 ? S().surfaceKey() : S().formKey();
        const float wordSize = style == inkwell || style == forest ? juce::jlimit (11.0f, 14.0f, bw * 0.22f) : style == tvStyle && row == 1 ? 14.0f : 16.0f;       // six channels (or five of each): their names are set a little smaller
        for (int i = 0; i < iconCount (style, row); ++i)
        {
            if (Theme::get().isRainbow()) c = Theme::get().pal (i + (row == 1 ? 3 : 0));
            const bool on = S().w[(size_t) key] == i;
            const float bx = x + (float) i * bw, sc = juce::jmin (1.15f, (bw - 8.0f) / 38.0f), fw = bw - 8.0f, fh = 74.0f, fy = y - 24.0f;
            if (on) tube (Neon::roundRect (bx, fy, fw, fh, 10.0f), c, 0.7f);
            else    glassBox ({ bx, fy, fw, fh }, 10.0f, juce::Colour (0x730a0a0c));
            const float cx = bx + fw * 0.5f, cy = y;
            for (const auto& line : style == forest ? forestIcon (row, i) : VisIcons::icons[style][row][i])
            {
                Line p;
                for (auto pt : line) p.push_back ({ cx + pt.x * sc, cy + pt.y * sc });
                tube (p, c, 0.85f, ! on);
            }
            word (names[style][row][i], cx, cy + 40.0f, wordSize, c, on, Neon::Align::centre);
            hit ({ bx, fy, fw, fh }, {}, [this_ = &v, key, i, style, row]
            {
                this_->settings.w[(size_t) key] = i;
                // a forest look is a whole setting of its faders (as in its mockup)
                if (style == forest && row == 0) for (int k = 0; k < Forest::K::count; ++k) if (F::f_gill + k < F::f_capw0) this_->settings.v[(size_t) (F::f_gill + k)] = Forest::lookValue (i, k);
                this_->edited = true; this_->changed();
            });
        }
    }

    // A named row of words for one of the mode's choices
    void wrow (const juce::String& title, int key, const juce::StringArray& options, float x, float y, juce::Colour c, bool showPalette = false)
    {
        const float kw = word (title, x, y, 15.0f, c, false);
        const float end = words (options, x + kw + 14.0f, y, 17.0f, c, S().w[(size_t) key], 12.0f,
                                 [this_ = &v, key] (int i) { this_->settings.w[(size_t) key] = i; this_->edited = true; this_->changed(); });
        if (showPalette)
        {
            const auto pal = S().palette();
            for (int i = 0; i < 3; ++i) Neon::bulb (g, end + 4.0f + (float) i * 16.0f, y - 6.0f, pal[(size_t) i], 1.0f, 5.0f);
        }
    }
    void mirrorRow (float x, float y) { wrow ("mirror", S().mirrorKey(), { "off", "2-way", "4-way", "6-way", "8-way" }, x, y, nc()); }
    // The same, set a little tighter, for the wider cards of kaleidoscope, lotus and picture
    void row (const juce::String& title, int key, const juce::StringArray& options, float x, float y)
    {
        const auto c = nc();
        const float kw = word (title, x, y, 15.0f, c, false);
        words (options, x + kw + 12.0f, y, 17.0f, c, S().w[(size_t) key], 11.0f,
               [this_ = &v, key] (int i) { this_->settings.w[(size_t) key] = i; this_->edited = true; this_->changed(); });
    }
    void cap (const juce::String& t, float x, float y) { small (t, x, y, dim); }

    //==========================================================================
    // The one-of-a-kind controls of each mode

    // Breathe: a ring that swells and shrinks; drag up for more
    void breatheRing (int key, float cx, float cy, float R, juce::Colour c)
    {
        const float val = S().v[(size_t) key], rest = R * (0.28f + 0.5f * val);
        tube (Neon::circle (cx, cy, R), c, 1.0f, true);
        tube (Neon::circle (cx, cy, rest), c, 0.8f, val < 0.02f);
        word (name (key), cx, cy + R + 20.0f, 14.0f, c, true, Neon::Align::centre);
        valTxt (key, cx, cy + R + 34.0f, Neon::Align::centre);
        keyHit (key, { cx - R - 12.0f, cy - R - 12.0f, R * 2.0f + 24.0f, R * 2.0f + 50.0f }, [cy, R] (float, float py) { return (cy + R - py) / (2.0f * R); });
        macroMark (key, cx - R, cy + R + 22.0f, R * 2.0f, c, true);
        if (val >= 0.02f)
            dyn ({ cx - R, cy - R, R * 2.0f, R * 2.0f }, [=, r = &v.readout] (juce::Graphics& gg)
            {
                const float rr = rest * (1.0f + 0.24f * val * std::sin (r->flow.load() * 0.9f));
                gg.setColour (c.withAlpha (0.5f));
                gg.drawEllipse (cx - rr, cy - rr, rr * 2.0f, rr * 2.0f, 1.2f);
            });
    }

    // Heat: a thermometer; the bubbles beside it rise faster as it warms
    void thermometer (int key, float x, float y, float h, juce::Colour c)
    {
        const float val = S().v[(size_t) key];
        tube ({ { x, y + h }, { x, y } }, c, 1.0f, true);
        if (val > 0.01f) tube ({ { x, y + h }, { x, y + h - h * val } }, c);
        Neon::bulb (g, x, y + h + 9.0f, c, 0.35f + val * 0.65f, 9.0f);
        Neon::bulb (g, x, y + h - h * val, c, 1.0f, 5.0f);
        g.setColour (juce::Colour (0xff4a4d55));
        for (int i = 1; i < 5; ++i) g.drawLine (x + 9.0f, y + h * (float) i / 5.0f, x + 15.0f, y + h * (float) i / 5.0f, 1.0f);
        word (name (key), x, y + h + 40.0f, 14.0f, c, true, Neon::Align::centre);
        valTxt (key, x, y + h + 54.0f, Neon::Align::centre);
        keyHit (key, { x - 24.0f, y - 10.0f, 52.0f, h + 70.0f }, [y, h] (float, float py) { return (y + h - py) / h; });
        macroMark (key, x - 22.0f, y + h + 42.0f, 44.0f, c, true);
        if (val > 0.01f)
            dyn ({ x - 15.0f, y - 4.0f, 10.0f, h + 8.0f }, [=, r = &v.readout] (juce::Graphics& gg)
            {
                const double T = r->clock.load();
                for (int i = 0; i < 3; ++i)
                {
                    const float t = (float) std::fmod (T * (0.15 + val * 0.9) + (double) i / 3.0, 1.0);
                    Neon::bulb (gg, x - 11.0f + (float) (i % 2) * 3.0f, y + h - h * t, c, val * (1.0f - t) * 0.9f, 2.2f);
                }
            });
    }

    // Merge: two blobs that pull together as you drag right
    void mergeBlobs (int key, float x, float y, float w, juce::Colour c)
    {
        const float val = S().v[(size_t) key], cx = x + w * 0.5f, d = 6.0f + 30.0f * (1.0f - val), R = 15.0f;
        word (name (key), x, y - 28.0f, 16.0f, c, true);
        valTxt (key, x + w, y - 29.0f);
        tube ({ { x, y + 30.0f }, { x + w, y + 30.0f } }, c, 0.6f, true);
        if (val > 0.01f) tube ({ { x, y + 30.0f }, { x + w * val, y + 30.0f } }, c, 0.6f);
        Neon::bulb (g, x + w * val, y + 30.0f, c, 1.0f, 5.0f);
        if (d > R * 0.95f)
        {
            tube (Neon::circle (cx - d, y, R), c, 0.8f);
            tube (Neon::circle (cx + d, y, R), c, 0.8f);
        }
        else
        {
            Line p;
            for (int i = 0; i <= 48; ++i)
            {
                const float a = (float) i / 48.0f * juce::MathConstants<float>::twoPi, ca = std::cos (a), sa = std::sin (a);
                const float rad = d * std::abs (ca) + std::sqrt (juce::jmax (0.0f, R * R - d * d * sa * sa)) * (0.86f + 0.14f * std::abs (ca));
                p.push_back ({ cx + ca * rad, y + sa * rad });
            }
            tube (p, c, 0.8f);
        }
        keyHit (key, { x - 10.0f, y - 24.0f, w + 20.0f, 66.0f }, [x, w] (float px, float) { return (px - x) / w; });
        macroMark (key, x, y + 30.0f, w, c);
    }

    // Density: a tray of grains; drag across to pour more in
    void grainTray (int key, float x, float y, float w, float h, juce::Colour c)
    {
        const float val = S().v[(size_t) key];
        const int n = 44;
        word (name (key), x, y - 10.0f, 16.0f, c, true);
        valTxt (key, x + w, y - 11.0f);
        glassBox ({ x, y, w, h }, 10.0f, juce::Colour (0x8008080a));
        auto rnd = [] (int i) { const double q = std::sin ((double) i * 127.1 + 311.7) * 43758.5453; return (float) (q - std::floor (q)); };
        for (int i = 0; i < n; ++i)
            Neon::bulb (g, x + 10.0f + rnd (i) * (w - 20.0f), y + 9.0f + rnd (i + 70) * (h - 18.0f), c, (float) i < val * (float) n ? 0.95f : 0.0f, 2.3f);
        keyHit (key, { x, y - 4.0f, w, h + 8.0f }, [x, w] (float px, float) { return (px - x - 8.0f) / (w - 16.0f); });
        macroMark (key, x, y + h, w, c);
    }

    // Branching: a stem that sprouts more side shoots
    void branchStem (int key, float x, float y, float w, juce::Colour c)
    {
        const float val = S().v[(size_t) key];
        const int n = 9;
        word (name (key), x, y - 26.0f, 16.0f, c, true);
        valTxt (key, x + w, y - 27.0f);
        tube ({ { x, y }, { x + w, y } }, c, 1.0f, true);
        if (val > 0.02f) tube ({ { x, y }, { x + w * val, y } }, c);
        for (int i = 0; i < n; ++i)
        {
            const float t = ((float) i + 0.6f) / (float) n, px = x + w * t, up = i % 2 ? 1.0f : -1.0f, len = 7.0f + 10.0f * (float) ((i * 7) % 4) / 3.0f;
            const bool on = t < val;
            tube ({ { px, y }, { px + len * 0.7f, y + up * len }, { px + len * 1.25f, y + up * len * (on ? 1.5f : 1.0f) } }, c, 0.6f, ! on);
        }
        Neon::bulb (g, x + w * val, y, c, 1.0f, 5.5f);
        keyHit (key, { x - 10.0f, y - 24.0f, w + 20.0f, 50.0f }, [x, w] (float px, float) { return (px - x) / w; });
        macroMark (key, x, y, w, c);
    }

    //==========================================================================
    // The sections

    void colourSection (float x, float y, float w)
    {
        wrow ("tones", S().tonesKey(), { "one", "complement", "split", "triad" }, x, y, nc(), true);
        hueWheel (x + 74.0f, y + 98.0f, 62.0f);
        const float rx = x + 172.0f, rw = w - 172.0f;
        gfader (S().psyKey(), rx, y + 70.0f, rw, {}, rainbow);
        const char* const help[] = { "Drag the lamp in the ring:", "round for hue,", "in and out for tint." };
        for (int i = 0; i < 3; ++i) small (help[i], rx, y + 108.0f + (float) i * 15.0f, dim);
    }
    // Kaleidoscope, lotus and picture: the ring, then psychedelic with its slow LFO, then what sways it.
    // Returns where the last column starts; each mode puts its own colour controls under it (218 wide).
    float wideColour (float x, float y, float w, int lfoKey, int rateKey, int swayKey, int swayWithKey, float from = 140.0f, float cw = 218.0f, float gap = 26.0f)
    {
        wrow ("tones", S().tonesKey(), { "one", "complement", "split", "triad" }, x, y, nc(), true);
        hueWheel (x + 56.0f, y + 98.0f, 48.0f);
        cap ("round for hue,", x + 12.0f, y + 172.0f);
        cap ("in and out for tint", x + 12.0f, y + 186.0f);
        const float bx = x + from, cx = x + w - cw, bw = cx - gap - bx;
        const int psyKey = S().psyKey();
        gfader (psyKey, bx, y + 56.0f, bw, {}, rainbow);
        gfader (lfoKey, bx, y + 110.0f, bw, nc(), wave);
        gfader (rateKey, bx, y + 164.0f, bw, nc(), plain);
        cap ("a triangle, round the fader", bx, y + 186.0f);
        // A small ring rides the psychedelic fader to show where the LFO and sway have it right now
        dyn ({ bx - 8.0f, y + 48.0f, bw + 16.0f, 16.0f }, [r = &v.readout, set = S().v[(size_t) psyKey], bx, bw, y] (juce::Graphics& gg)
        {
            const float now = r->psyNow.load();
            if (std::abs (now - set) < 0.004f) return;
            gg.setColour (juce::Colours::white.withAlpha (0.8f));
            gg.drawEllipse (bx + juce::jmin (1.0f, std::abs (now)) * bw - 6.0f, y + 50.0f, 12.0f, 12.0f, 1.3f);
        });
        gfader (swayKey, cx, y + 56.0f, cw, nc(), wave);
        row ("with", swayWithKey, { "lows", "mids", "highs", "hits" }, cx, y + 84.0f);
        return cx;
    }
    // Ink, liquid and bloom: the same fuller colour card
    void moreColour (float x, float y, float w, int lfoKey, int rateKey, int swayKey, int swayWithKey, int colourKey, int washKey)
    {
        static const char* const says[4][2] = { { "each hit sends a ring of new", "colour out across the screen" }, { "each hit, patches of the picture", "trade to their next colour" },
                                                { "colours drift round, faster", "when the music is louder" }, { "lows, mids and highs each", "shift their own patches" } };
        const float cx = wideColour (x, y, w, lfoKey, rateKey, swayKey, swayWithKey, 132.0f, 222.0f, 20.0f);
        row ("colours", colourKey, { "ring", "swap", "flow", "bands" }, cx, y + 122.0f);
        gfader (washKey, cx, y + 164.0f, 222.0f, nc(), rings);
        for (int i = 0; i < 2; ++i) cap (says[juce::jlimit (0, 3, S().w[(size_t) colourKey])][i], cx, y + 186.0f + (float) i * 14.0f);
    }
    // The hits card: what a hit does to the picture, and how hard
    void hitsCard (float x, float y0, float w)
    {
        static const char* const says[3][3][2] = {
            { { "a hit drops a splash of new ink", "where the ink comes in" }, { "a hit sends a ripple out through", "the ink that is already there" }, { "a hit drags a quick stroke", "of ink across the picture" } },
            { { "a hit spits a droplet out", "from the middle" }, { "a hit knocks the blobs apart;", "they drift back together" }, { "a hit makes every blob", "swell, then settle" } },
            { { "a hit plants new seeds", "where growth starts" }, { "a hit plants a ring of seeds", "that grow toward each other" }, { "a hit burns a hole in the growth", "and leaves one seed in it" } } };
        const int style = S().style, mode = style == ink ? 0 : style == liquid ? 1 : 2;
        const int key = mode == 0 ? (int) C::ihit : mode == 1 ? (int) C::lhit : (int) C::bhit, force = mode == 0 ? (int) F::ihitk : mode == 1 ? (int) F::lhitk : (int) F::bhitk;
        static const juce::StringArray options[] = { { "splash", "ripple", "streak" }, { "droplet", "split", "throb" }, { "seeds", "ring", "burn" } };
        heading ("hits", x, y0 + 28.0f);
        const float y = y0 + 62.0f;
        picRow (key, x, y + 14.0f, (w + 6.0f) / 3.0f, options[mode]);
        for (int i = 0; i < 2; ++i) cap (says[mode][juce::jlimit (0, 2, S().w[(size_t) key])][i], x, y + 76.0f + (float) i * 14.0f);
        gfader (force, x, y + 138.0f, w, nc(), rings);
        cap ("how hard each hit lands", x, y + 160.0f);
        cap ("Which sounds count as a hit is", x, y + 192.0f);
        cap ("set on the routing page (burst).", x, y + 206.0f);
    }
    void trailWords (float x, float y)
    {
        const int key = S().trailModeKey();
        words ({ "smooth", "echo" }, x, y, 17.0f, nc(), S().w[(size_t) key], 12.0f,
               [this_ = &v, key] (int i) { this_->settings.w[(size_t) key] = i; this_->edited = true; this_->changed(); });
    }

    void kaleidoSection (int which, float x, float y, float w)
    {
        const float hw = (w - 28.0f) / 2.0f, rx = x + 172.0f, rw = w - 172.0f;
        if (which == 0)
        {
            // The cut is picture buttons, and the faders go two across so each has room for its drawing
            static const int keys[3][2] = { { F::ksize, F::kjag }, { F::klead, F::ktwist }, { F::kbulge, F::klayer } };
            static const Shape kinds[3][2] = { { plain, jag }, { plain, wave }, { rings, plain } };
            const float x2 = x + hw + 28.0f, room = juce::jmax (244.0f, piece.designHeight - 84.0f), sp = juce::jmin (62.0f, (room - 176.0f) / 2.4f);
            bulbCount (F::kseg, 10, x, y + 22.0f, w, nc(), false);
            picRow (C::kcut, x, y + 88.0f, (w - 36.0f) / 4.0f, { "shards", "diamonds", "scales", "rose" }, "cut");
            for (int n = 0; n < 3; ++n)
            {
                const float yy = y + 160.0f + (float) n * sp;
                gfader (keys[n][0], x, yy, hw, nc(), kinds[n][0]);
                gfader (keys[n][1], x2, yy, hw, nc(), kinds[n][1]);
            }
            if (sp >= 50.0f)
            {
                cap ("the mirrors wind into a spiral", x2, y + 182.0f + sp);
                cap ("a lens over the middle", x, y + 182.0f + 2.0f * sp);
                cap ("a second sheet of glass", x2, y + 182.0f + 2.0f * sp);
            }
        }
        else if (which == 1)
        {
            static const char* const says[4][2] = { { "each hit sends a ring of new", "colour out through the glass" }, { "each hit, pieces trade", "to their next colour" },
                                                    { "colours drift round, faster", "when the music is louder" }, { "lows, mids and highs each", "shift their own pieces" } };
            const float cx = wideColour (x, y, w, F::kplfo, F::kprate, F::kpsway, C::kpsyon);
            row ("colours", C::kcolour, { "ring", "swap", "flow", "bands" }, cx, y + 122.0f);
            gfader (F::kwash, cx, y + 164.0f, 218.0f, nc(), rings);
            for (int i = 0; i < 2; ++i) cap (says[juce::jlimit (0, 3, S().w[C::kcolour])][i], cx, y + 186.0f + (float) i * 14.0f);
        }
        else if (which == 2)
        {
            idleWheel (x, y);
            gfader (F::kspin, rx, y + 24.0f, rw, nc(), plain);
            gfader (F::ktumble, rx, y + 80.0f, rw, nc(), wave);
            gfader (F::kswell, x, y + 164.0f, hw, nc(), plain);
            gfader (F::kripple, x + hw + 28.0f, y + 164.0f, hw, nc(), rings);
            cap ("lows swell the shards", x, y + 186.0f);
            cap ("each hit bends the glass", x + hw + 28.0f, y + 186.0f);
        }
        else { trailWords (x, y); gfader (F::ktrails, x, y + 52.0f, w, nc(), comet); }
    }

    void lotusSection (int which, float x, float y, float w)
    {
        const float hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f, rx = x + 172.0f, rw = w - 172.0f;
        if (which == 0)
        {
            bulbCount (F::zpetals, 9, x, y + 22.0f, w, nc(), false);
            gfader (F::ztwist, x, y + 84.0f, hw, nc(), wave);   cap ("winds the rings into a spiral", x, y + 106.0f);
            gfader (F::zpoint, x2, y + 84.0f, hw, nc(), jag);   cap ("from round to pointed", x2, y + 106.0f);
            gfader (F::zopen, x, y + 158.0f, w, nc(), rings);   cap ("how far each ring of petals opens; lows open them wider", x, y + 180.0f);
        }
        else if (which == 1)
        {
            static const char* const says[4][2] = { { "each hit sends a ring of new", "colour out through the petals" }, { "each hit, petals trade", "to their next colour" },
                                                    { "colours drift round, faster", "when the music is louder" }, { "lows, mids and highs each", "shift their own petals" } };
            const float cx = wideColour (x, y, w, F::zplfo, F::zprate, F::zpsway, C::zpsyon);
            row ("colours", C::zcolour, { "ring", "swap", "flow", "bands" }, cx, y + 122.0f);
            gfader (F::zwash, cx, y + 164.0f, 218.0f, nc(), rings);
            for (int i = 0; i < 2; ++i) cap (says[juce::jlimit (0, 3, S().w[C::zcolour])][i], cx, y + 186.0f + (float) i * 14.0f);
        }
        else if (which == 2)
        {
            idleWheel (x, y);
            gfader (F::zspin, rx, y + 24.0f, rw, nc(), plain);
            gfader (F::zspeed, rx, y + 80.0f, rw, nc(), plain);   cap ("how fast you fall inward", rx, y + 102.0f);
            gfader (F::zlunge, x, y + 164.0f, w, nc(), rings);    cap ("each hit pushes you deeper for a moment", x, y + 186.0f);
        }
        else { trailWords (x, y); gfader (F::ztrails, x, y + 52.0f, w, nc(), comet); }
    }

    //==========================================================================
    // TV: pictures on the controls. A small drawing beside a fader shows what it does and changes with its value;
    // the choices that shape the picture are picture buttons.
    static float gR (int i) { const double q = std::sin ((double) i * 127.1 + 311.7) * 43758.5453; return (float) (q - std::floor (q)); }
    static int rnd (float f) { return (int) std::floor (f + 0.5f); }
    static Line seg (float x0, float y0, float x1, float y1) { return { { x0, y0 }, { x1, y1 } }; }
    static Line oval (float x, float y, float rx, float ry, float a = 0.0f)
    {
        Line p;
        for (int i = 0; i <= 32; ++i)
        {
            const float t = (float) i / 32.0f * 6.2832f, px = std::cos (t) * rx, py = std::sin (t) * ry;
            p.push_back ({ x + px * std::cos (a) - py * std::sin (a), y + px * std::sin (a) + py * std::cos (a) });
        }
        return p;
    }

    // Drawings shared by controls that do the same job in different modes
    enum Glyph { gNone = -1, gSpin, gTrip, gDetail, gChaos, gDrops, gHold, gSize, gWob, gFlow, gSwell, gSpark, gGrain, gSharp, gScatter, gChange, gShiver, gGrow, gCover, gSeeds, gRings, gShatter, gLead, gTwist,
                 gBulge, gLayer, gTumble, gLight, gFrost, gLfo, gSway, gPoint, gOpen, gZoom, gOffset, gVis, gHaze, gSmoke, gAsh, gRise, gWisp, gReach, gMarble, gBleed,
                 gForce, gLows, gDry, gStretch, gThick, gWither, gLean };
    static int glyphKind (int k)
    {
        struct Use { int key, kind; };
        static const Use uses[] = {
            { F::spin, gSpin }, { F::lspin, gSpin }, { F::sspin, gSpin }, { F::bspin, gSpin }, { F::kspin, gSpin }, { F::zspin, gSpin }, { F::pspin, gSpin }, { F::pidle, gSpin },
            { F::trip, gTrip }, { F::idetail, gDetail }, { F::scomp, gDetail }, { F::kprate, gDetail }, { F::zprate, gDetail }, { F::pprate, gDetail }, { F::chaos, gChaos },
            { F::drops, gDrops }, { F::ldrops, gDrops }, { F::fade, gHold }, { F::bfresh, gHold }, { F::phang, gHold }, { F::lsize, gSize }, { F::psize, gSize }, { F::ksize, gSize },
            { F::lwob, gWob }, { F::lflow, gFlow }, { F::pwind, gFlow }, { F::lswell, gSwell }, { F::kswell, gSwell }, { F::kbreathe, gSwell }, { F::lshim, gSpark }, { F::kspark, gSpark },
            { F::sgrain, gGrain }, { F::ssharp, gSharp }, { F::sscatter, gScatter }, { F::schange, gChange }, { F::sres, gShiver }, { F::bspeed, gGrow }, { F::bcover, gCover }, { F::bseeds, gSeeds },
            { F::brings, gRings }, { F::kripple, gRings }, { F::zlunge, gRings }, { F::ppuff, gRings }, { F::kwash, gRings }, { F::zwash, gRings }, { F::vwash, gRings },
            { F::kjag, gShatter }, { F::klead, gLead }, { F::zlead, gLead }, { F::ktwist, gTwist }, { F::ztwist, gTwist }, { F::pswirl, gTwist }, { F::kbulge, gBulge }, { F::klayer, gLayer }, { F::pdent, gLayer },
            { F::ktumble, gTumble }, { F::klight, gLight }, { F::zlight, gLight }, { F::kfrost, gFrost }, { F::zfrost, gFrost }, { F::kplfo, gLfo }, { F::zplfo, gLfo }, { F::pplfo, gLfo },
            { F::kpsway, gSway }, { F::zpsway, gSway }, { F::ppsway, gSway }, { F::zpoint, gPoint }, { F::zopen, gOpen }, { F::zspeed, gZoom }, { F::poff, gOffset }, { F::pvis, gVis }, { F::phaze, gHaze },
            { F::pamt, gSmoke }, { F::psmoke, gSmoke }, { F::pfeed, gSmoke }, { F::pash, gAsh }, { F::prise, gRise }, { F::pwisp, gWisp }, { F::preach, gReach }, { F::marble, gMarble }, { F::bleed, gBleed },
            { F::iplfo, gLfo }, { F::lplfo, gLfo }, { F::bplfo, gLfo }, { F::iprate, gDetail }, { F::lprate, gDetail }, { F::bprate, gDetail }, { F::ipsway, gSway }, { F::lpsway, gSway }, { F::bpsway, gSway },
            { F::iwash, gRings }, { F::lwash, gRings }, { F::bwash, gRings }, { F::iwhirl, gTwist }, { F::imorph, gWob }, { F::ipig, gGrain }, { F::bage, gHold }, { F::bsap, gRise }, { F::depth, gLayer },
            { F::ihitk, gForce }, { F::lhitk, gForce }, { F::bhitk, gForce }, { F::ilows, gLows }, { F::idry, gDry }, { F::lstr, gStretch }, { F::lthick, gThick }, { F::bwither, gWither }, { F::blean, gLean },
            { F::vvspeed, gFlow }, { F::vvbright, gLight }, { F::vvtint, gRings }, { F::vvpump, gSwell }, { F::vvjump, gScatter } };
        for (const auto& u : uses) if (u.key == k) return u.kind;
        return gNone;
    }
    void sharedGlyph (int kind, float x, float y, float val, juce::Colour col)
    {
        const juce::Colour pale (0xffd8dae0);
        auto T = [this] (const Line& p, juce::Colour c, bool off = false, float w = 0.55f) { tube (p, c, w, off); };
        auto fr = [&] { T (Neon::roundRect (x - 17.0f, y - 12.0f, 34.0f, 24.0f, 4.0f), col, true); };
        auto fn = [] (int n, auto f) { Line p; for (int i = 0; i < n; ++i) p.push_back (f (i)); return p; };
        using P = juce::Point<float>;
        const bool none = val < 0.02f;
        const float pi = 3.1416f, tau = 6.2832f;
        switch (kind)
        {
            case gSpin:
            {
                const float a1 = -1.5708f + 0.7f + val * 5.2f, ex = x + std::cos (a1) * 9.0f, ey = y + std::sin (a1) * 9.0f, tx = -std::sin (a1), ty = std::cos (a1), nx = std::cos (a1), ny = std::sin (a1);
                T (oval (x, y, 9.0f, 9.0f), col, true, 0.4f);
                T (fn (25, [&] (int i) { const float a = -1.5708f + (a1 + 1.5708f) * (float) i / 24.0f; return P (x + std::cos (a) * 9.0f, y + std::sin (a) * 9.0f); }), col);
                T ({ { ex - tx * 4.0f + nx * 3.0f, ey - ty * 4.0f + ny * 3.0f }, { ex, ey }, { ex - tx * 4.0f - nx * 3.0f, ey - ty * 4.0f - ny * 3.0f } }, col);
                break;
            }
            case gWob:
                T (fn (41, [&] (int i) { const float a = (float) i / 40.0f * tau, r = 8.0f + val * 3.5f * std::sin (3.0f * a + 0.5f); return P (x + std::cos (a) * r * 1.25f, y + std::sin (a) * r); }), col);
                break;
            case gDrops:
            {
                T (oval (x - 7.0f, y, 6.0f, 6.0f), col);
                const int n = rnd (val * 5.0f);
                for (int i = 0; i < n; ++i) Neon::bulb (g, x + 3.0f + (float) i * 3.2f, y + (gR (i + 7) - 0.5f) * 14.0f, col, 1.0f, 1.5f);
                break;
            }
            case gFlow:
            {
                const float l = 10.0f + val * 22.0f, ex = x - 16.0f + l, ey = y + 2.5f * std::sin (9.4f);
                for (int j = 0; j < 3; ++j) T (fn (13, [&] (int i) { return P (x - 16.0f + l * (float) i / 12.0f, y - 7.0f + (float) j * 7.0f + 2.5f * std::sin ((float) i * 0.7f + (float) j)); }), col, false, 0.45f);
                T ({ { ex - 4.0f, ey - 4.0f }, { ex, ey }, { ex - 4.0f, ey + 4.0f } }, col, false, 0.45f);
                break;
            }
            case gSwell: T (oval (x, y, 5.0f, 5.0f), col, true, 0.45f); T (oval (x, y, 5.0f + val * 6.0f, 5.0f + val * 6.0f), col); break;
            case gSpark:
            {
                const int n = rnd (val * 5.0f);
                for (int i = 0; i < 5; ++i)
                {
                    const float px = x - 12.0f + gR (i + 60) * 24.0f, py = y - 7.0f + gR (i + 70) * 14.0f;
                    T (seg (px - 3.0f, py, px + 3.0f, py), col, i >= n, 0.4f);
                    T (seg (px, py - 3.0f, px, py + 3.0f), col, i >= n, 0.4f);
                }
                break;
            }
            case gTrip:
                for (int j = 0; j < 3; ++j)
                    T (fn (41, [&] (int i) { const float a = (float) i / 40.0f * tau, r = 3.5f + (float) j * 3.4f + val * 2.4f * std::sin (5.0f * a + (float) j); return P (x + std::cos (a) * r * 1.2f, y + std::sin (a) * r); }), col, false, 0.45f);
                break;
            case gDetail: T (fn (49, [&] (int i) { return P (x - 16.0f + 32.0f * (float) i / 48.0f, y + 7.0f * std::sin ((float) i / 48.0f * (1.0f + val * 5.0f) * tau)); }), col, false, 0.5f); break;
            case gChaos:  T (fn (17, [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y + (gR (i + 11) - 0.5f) * 20.0f * val); }), col, false, 0.5f); break;
            case gHold:   for (int i = 0; i < 6; ++i) Neon::bulb (g, x - 14.0f + (float) i * 5.6f, y, col, juce::jmax (0.0f, 1.0f - (float) i / (1.0f + val * 6.0f)), 2.3f); break;
            case gGrain:
                for (int j = 0; j < 3; ++j)
                    for (int i = 0; i < 5; ++i) Neon::bulb (g, x - 12.0f + (float) i * 6.0f, y - 7.0f + (float) j * 7.0f, col, 0.9f, 0.7f + val * 1.7f);
                break;
            case gSharp:  T (fn (33, [&] (int i) { const float t = (float) i / 16.0f - 1.0f, q = t / (0.75f - 0.62f * val); return P (x + t * 16.0f, y + 9.0f - 18.0f * std::exp (-q * q)); }), col); break;
            case gScatter: for (int i = 0; i < 9; ++i) Neon::bulb (g, x - 14.0f + (float) i * 3.5f, y + (gR (i + 20) - 0.5f) * 20.0f * val, col, 0.9f, 1.4f); break;
            case gChange:
            {
                const float ex = x - 1.0f + val * 6.0f;
                T (Neon::roundRect (x - 16.0f, y - 5.0f, 10.0f, 10.0f, 1.0f), col, false, 0.45f);
                T (oval (x + 11.0f, y, 5.0f, 5.0f), col, false, 0.45f);
                T (seg (x - 3.0f, y, ex, y), col, none, 0.45f);
                T ({ { ex - 3.0f, y - 3.0f }, { ex, y }, { ex - 3.0f, y + 3.0f } }, col, none, 0.45f);
                break;
            }
            case gShiver:
                for (int j = 0; j < 3; ++j) T (fn (13, [&] (int i) { return P (x - 9.0f + (float) j * 9.0f + ((i % 2) != 0 ? 1.0f : -1.0f) * val * 3.0f, y - 11.0f + 22.0f * (float) i / 12.0f); }), col, false, 0.45f);
                break;
            case gGrow:
            {
                const float l = 8.0f + val * 22.0f, q = l * 0.28f;
                auto px = [&] (float t) { return x - 15.0f + l * t; };
                auto py = [&] (float t) { return y + 8.0f - l * 0.5f * t; };
                T (seg (px (0.0f), py (0.0f), px (1.0f), py (1.0f)), col);
                T (seg (px (0.4f), py (0.4f), px (0.4f) + q * 0.9f, py (0.4f) + q * 0.5f - q * 0.2f), col, false, 0.45f);
                T (seg (px (0.75f), py (0.75f), px (0.75f) + q * 0.2f, py (0.75f) - q - q * 0.2f), col, false, 0.45f);
                break;
            }
            case gCover:
            {
                fr();
                const int n = rnd (val * 5.0f);
                for (int i = 0; i < n; ++i) T (seg (x - 14.0f, y + 9.0f - (float) i * 4.5f, x + 14.0f, y + 9.0f - (float) i * 4.5f), col, false, 0.6f);
                break;
            }
            case gSeeds:
            {
                const int n = 1 + rnd (val * 9.0f);
                for (int i = 0; i < n; ++i) Neon::bulb (g, x - 14.0f + gR (i + 80) * 28.0f, y - 9.0f + gR (i + 90) * 18.0f, col, 1.0f, 1.6f);
                break;
            }
            case gRings:
            {
                const int n = none ? 0 : 1 + rnd (val * 2.0f);
                Neon::bulb (g, x, y, col, 1.0f, 1.6f);
                for (int j = 0; j < 3; ++j) { const float r = 3.5f + (float) j * 3.8f; T (oval (x, y, r * 1.2f, r), col, j >= n, 0.5f); }
                break;
            }
            case gShatter: T (fn (9, [&] (int i) { return P (x - 16.0f + (float) i * 4.0f, y + ((i % 2) != 0 ? -1.0f : 1.0f) * (1.0f + val * 9.0f) * (0.5f + 0.5f * gR (i + 33))); }), col); break;
            case gLead:
                T (Neon::roundRect (x - 15.0f, y - 9.0f, 13.0f, 18.0f, 2.0f), col, true);
                T (Neon::roundRect (x + 2.0f, y - 9.0f, 13.0f, 18.0f, 2.0f), col, true);
                T (seg (x, y - 11.0f, x, y + 11.0f), col, none, 0.3f + val * 0.9f);
                break;
            case gTwist:
                T (fn (49, [&] (int i) { const float a = (float) i / 48.0f * (0.75f + val * 3.0f) * tau, r = 10.5f * (float) i / 48.0f; return P (x + std::cos (a) * r * 1.3f, y + std::sin (a) * r); }), col, false, 0.5f);
                break;
            case gBulge:
                fr();
                for (float o : { -9.0f, 0.0f, 9.0f })
                    T (fn (13, [&] (int i) { return P (x + o + (o > 0.0f ? 1.0f : o < 0.0f ? -1.0f : 0.0f) * val * 6.0f * std::sin ((float) i / 12.0f * pi), y - 11.0f + 22.0f * (float) i / 12.0f); }), col, false, 0.45f);
                break;
            case gLayer:
                T (Neon::roundRect (x - 10.0f + val * 6.0f, y - 8.0f - val * 3.0f, 20.0f, 14.0f, 2.0f), col, none, 0.45f);
                T (Neon::roundRect (x - 13.0f, y - 5.0f, 20.0f, 14.0f, 2.0f), col);
                break;
            case gTumble:
            {
                auto q = [&] (float a) { return fn (5, [&] (int i) { const float b = a + 0.7854f + (float) i * 1.5708f; return P (x + std::cos (b) * 10.0f, y + std::sin (b) * 10.0f); }); };
                T (q (0.0f), col, true, 0.45f);
                T (q (val * 0.7854f), col);
                break;
            }
            case gLight:
                Neon::bulb (g, x, y, col, 0.3f + 0.7f * val, 3.2f);
                for (int i = 0; i < 8; ++i)
                {
                    const float a = (float) i * 0.7854f, r = 7.0f + val * 5.0f;
                    T (seg (x + std::cos (a) * 6.0f, y + std::sin (a) * 6.0f, x + std::cos (a) * r, y + std::sin (a) * r), col, none, 0.4f);
                }
                break;
            case gFrost:
            {
                fr();
                const int n = rnd (val * 20.0f);
                for (int i = 0; i < n; ++i) Neon::bulb (g, x - 14.0f + gR (i) * 28.0f, y - 9.0f + gR (i + 40) * 18.0f, pale, 0.9f, 1.0f);
                break;
            }
            case gLfo:   T (fn (33, [&] (int i) { return P (x - 16.0f + (float) i, y + (1.0f + val * 9.0f) * std::sin ((float) i / 32.0f * 2.0f * tau)); }), col, none, 0.5f); break;
            case gSway:
                T (seg (x, y - 10.0f, x, y + 8.0f), col, true, 0.4f);
                for (float d : { -1.0f, 1.0f })
                {
                    const float a = val * 0.9f * d, ex = x + std::sin (a) * 18.0f, ey = y - 10.0f + std::cos (a) * 18.0f;
                    T (seg (x, y - 10.0f, ex, ey), col, false, 0.45f);
                    Neon::bulb (g, ex, ey, col, 1.0f, 2.2f);
                }
                break;
            case gPoint:
                for (float d : { -1.0f, 1.0f })
                    T (fn (25, [&] (int i) { const float t = (float) i / 24.0f; return P (x + d * 9.0f * std::pow (std::sin (t * pi), 0.6f + val * 1.8f), y + 10.0f - 20.0f * t); }), col);
                break;
            case gOpen:
                for (int j = 0; j < 5; ++j) { const float a = (float) (j - 2) * (0.08f + val * 0.38f); T (seg (x, y + 10.0f, x + std::sin (a) * 20.0f, y + 10.0f - std::cos (a) * 20.0f), col, false, 0.5f); }
                break;
            case gZoom:
            {
                const int n = rnd (val * 2.0f), j0 = 0;
                const float ks[3] = { 1.0f, 0.62f, 0.3f };
                for (int j = j0; j < 3; ++j) T (Neon::roundRect (x - 15.0f * ks[j], y - 10.0f * ks[j], 30.0f * ks[j], 20.0f * ks[j], 2.0f), col, j > n, 0.5f);
                break;
            }
            case gOffset: T (seg (x, y - 11.0f, x, y + 11.0f), col, true, 0.4f); T (Neon::roundRect (x - 6.0f + (val - 0.5f) * 18.0f, y - 6.0f, 12.0f, 12.0f, 2.0f), col); break;
            case gVis:    fr(); T ({ { x - 13.0f, y + 7.0f }, { x - 5.0f, y - 4.0f }, { x, y + 2.0f }, { x + 6.0f, y - 6.0f }, { x + 13.0f, y + 7.0f } }, col, none, 0.25f + 0.5f * val); break;
            case gHaze:
                for (int j = 0; j < 3; ++j) T (fn (17, [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y - 7.0f + (float) j * 7.0f + val * 3.0f * std::sin ((float) i * 0.9f + (float) j * 1.7f)); }), col, false, 0.45f);
                break;
            case gSmoke:
            {
                const int n = 1 + rnd (val * 3.0f);
                for (int kk = 0; kk < n; ++kk)
                {
                    const float xk = x - 11.0f + 22.0f * ((float) kk + 0.5f) / (float) n;
                    T (fn (9, [&] (int i) { return P (xk + 2.5f * std::sin ((float) i * 0.9f + (float) kk), y + 10.0f - 20.0f * (float) i / 8.0f); }), col, false, 0.45f);
                }
                break;
            }
            case gAsh:
            {
                const int m = rnd (16.0f * (1.0f - 0.8f * val));
                auto f = [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y + 4.0f * std::sin ((float) i * 0.8f)); };
                T (fn (m + 1, f), col, false, 0.5f);
                if (m < 16) T (fn (17 - m, [&] (int i) { return f (m + i); }), grey, false, 0.4f);
                break;
            }
            case gRise:
            {
                const float ey = y + 10.0f - (6.0f + val * 14.0f);
                T (seg (x, y + 10.0f, x, ey), col);
                T ({ { x - 4.0f, ey + 4.0f }, { x, ey }, { x + 4.0f, ey + 4.0f } }, col);
                break;
            }
            case gWisp:
            {
                const int n = 1 + rnd (val * 4.0f);
                for (int kk = 0; kk < n; ++kk)
                {
                    const float d = ((float) kk - (float) (n - 1) / 2.0f) * 5.0f;
                    T (fn (9, [&] (int i) { return P (x + d * (float) i / 8.0f + 1.5f * std::sin ((float) (i + kk)), y + 10.0f - 20.0f * (float) i / 8.0f); }), col, false, 0.3f);
                }
                break;
            }
            case gForce:
                Neon::bulb (g, x, y, col, 1.0f, 2.0f + val * 2.5f);
                for (int i = 0; i < 8; ++i)
                {
                    const float a = (float) i * 0.7854f, r0 = 5.0f + val * 2.0f, r1 = r0 + 2.0f + val * 6.0f;
                    T (seg (x + std::cos (a) * r0 * 1.2f, y + std::sin (a) * r0, x + std::cos (a) * r1 * 1.2f, y + std::sin (a) * r1), col, none, 0.45f);
                }
                break;
            case gLows:
                for (int i = 0; i < 3; ++i)
                {
                    static const float tall[] = { 1.0f, 0.6f, 0.35f };
                    const float o = (float) (i - 1) * 10.0f;
                    T (seg (x + o, y + 10.0f, x + o, y + 10.0f - (4.0f + val * 16.0f * tall[i])), col, i > 0 && none, 0.8f);
                }
                T (seg (x - 15.0f, y + 10.0f, x + 15.0f, y + 10.0f), col, true, 0.4f);
                break;
            case gDry:
                T (fn (31, [&] (int i) { const float a = (float) i / 30.0f * tau, r = 8.0f + 1.4f * std::sin (3.0f * a); return P (x + std::cos (a) * r * 1.3f, y + std::sin (a) * r); }), col, false, 0.35f + val * 0.7f);
                T (fn (21, [&] (int i) { const float a = (float) i / 20.0f * tau, r = 4.0f + 0.7f * std::sin (3.0f * a); return P (x + std::cos (a) * r * 1.3f, y + std::sin (a) * r); }), col, val > 0.5f, 0.4f);
                break;
            case gStretch:
            {
                const float d = 5.0f + val * 8.0f;
                T (oval (x - d, y, 5.5f, 5.5f), col, false, 0.5f);
                T (oval (x + d, y, 5.5f, 5.5f), col, false, 0.5f);
                T (seg (x - d + 5.0f, y, x + d - 5.0f, y), col, val < 0.3f, 0.2f + val * 0.5f);
                break;
            }
            case gThick:
                T (fn (17, [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y + 5.0f * std::sin ((float) i * 0.8f) * (1.0f - val * 0.65f)); }), col, false, 0.3f + val * 1.1f);
                break;
            case gWither:
                for (int i = 0; i < 4; ++i)
                {
                    const float xx = x - 12.0f + (float) i * 8.0f, part = (float) i / 3.0f, tall = 16.0f * (1.0f - val * 0.75f * part);
                    T (seg (xx, y + 10.0f, xx + (i % 2 ? 2.0f : -2.0f) * val, y + 10.0f - tall), col, part > 1.15f - val, 0.5f);
                }
                break;
            case gLean:
                for (int i = 0; i < 3; ++i)
                {
                    const float xx = x - 9.0f + (float) i * 9.0f;
                    T (fn (9, [&] (int j) { const float t = (float) j / 8.0f; return P (xx + val * 9.0f * t * t, y + 10.0f - 20.0f * t); }), col, false, 0.5f);
                }
                break;
            case gMarble:
                fr();
                for (int j = 0; j < 2; ++j) T (fn (13, [&] (int i) { return P (x - 15.0f + (float) i * 2.5f, y - 4.0f + (float) j * 8.0f + std::sin ((float) i * 0.9f + (float) j * 2.0f) * 3.0f); }), col, none, 0.3f + 0.5f * val);
                break;
            case gBleed:
                for (float j : { 2.0f, 1.0f })
                    T (Neon::roundRect (x - 8.0f - j * val * 4.0f, y - 6.0f - j * val * 3.0f, 16.0f + j * val * 8.0f, 12.0f + j * val * 6.0f, 3.0f + j * val * 2.0f), col, none, 0.5f - j * 0.12f);
                T (Neon::roundRect (x - 8.0f, y - 6.0f, 16.0f, 12.0f, 3.0f), col);
                break;
            case gReach: T (Neon::roundRect (x - 5.0f, y - 4.0f, 10.0f, 8.0f, 2.0f), col); T (oval (x, y, 7.0f + val * 9.0f, 6.0f + val * 5.0f), col, none, 0.3f); break;
            default: break;
        }
    }

    // The drawing for one fader, in a 34 x 24 box centred on (x, y). False when the fader has none.
    bool glyph (int k, float x, float y, float v01, juce::Colour col)
    {
        if (inkGlyph (k, x, y, v01, col)) return true;
        const float val = v01;
        if (const int shared = glyphKind (k); shared == gSize) return glyph (F::vsize, x, y, v01, col);
        else if (shared != gNone) { sharedGlyph (shared, x, y, v01, col); return true; }
        const juce::Colour RD (0xffff6a6a), BL (0xff6aa8ff), PK (0xffff5fae), pale (0xffd8dae0), white (0xffffffff);
        auto T = [this] (const Line& p, juce::Colour c, bool off = false, float w = 0.55f) { tube (p, c, w, off); };
        auto fr = [&] { T (Neon::roundRect (x - 17.0f, y - 12.0f, 34.0f, 24.0f, 4.0f), col, true); };
        auto dots = [&] (int n, juce::Colour c, float r) { for (int i = 0; i < n; ++i) Neon::bulb (g, x - 14.0f + gR (i) * 28.0f, y - 9.0f + gR (i + 40) * 18.0f, c, 0.9f, r); };
        auto fn = [] (int n, auto f) { Line p; for (int i = 0; i < n; ++i) p.push_back (f (i)); return p; };
        using P = juce::Point<float>;
        const bool none = val < 0.02f;
        switch (k)
        {
            case F::vpix:
            {
                const int n = 2 + rnd (val * 5.0f), m = juce::jmax (1, rnd ((float) n * 0.7f));
                fr();
                for (int i = 1; i < n; ++i) { const float xx = x - 17.0f + 34.0f * (float) i / (float) n; T (seg (xx, y - 11.0f, xx, y + 11.0f), col, false, 0.4f); }
                for (int i = 1; i <= m; ++i) { const float yy = y - 12.0f + 24.0f * (float) i / (float) (m + 1); T (seg (x - 16.0f, yy, x + 16.0f, yy), col, false, 0.4f); }
                return true;
            }
            case F::vsize:  { fr(); const float s = 0.3f + 0.7f * val; T (Neon::roundRect (x - 15.0f * s, y - 10.0f * s, 30.0f * s, 20.0f * s, 3.0f), col); return true; }
            case F::vdet:
            {
                static const float ratios[6][2] = { { 1, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 3, 5 }, { 4, 5 } };
                const auto& r = ratios[juce::jlimit (0, 5, rnd (val * 5.0f))];
                T (fn (81, [&] (int i) { const float s = (float) i / 80.0f * 6.2832f; return P (x + 15.0f * std::sin (r[0] * s + 0.7f), y + 11.0f * std::sin (r[1] * s)); }), col);
                return true;
            }
            case F::vbend:
                T (seg (x - 16.0f, y, x + 16.0f, y), col, true);
                for (float d : { -1.0f, 1.0f }) T (fn (17, [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y + d * (1.5f + val * 9.0f) * std::sin ((float) i / 16.0f * 3.1416f)); }), col);
                return true;
            case F::vevo:   T (oval (x, y, 15.0f, 6.0f), col, true); T (oval (x, y, 15.0f - 4.0f * val, 6.0f + 4.0f * val, val * 1.2f), col); return true;
            case F::vdetune:
            {
                const int n = 1 + rnd (val * 3.0f);
                for (int i = 0; i < n; ++i) T (oval (x, y, 15.0f, 7.0f, ((float) i - (float) (n - 1) / 2.0f) * 0.32f), col, false, 0.45f);
                return true;
            }
            case F::vdwell:
            {
                const Line z { { x - 13.0f, y + 6.0f }, { x - 4.0f, y - 7.0f }, { x + 5.0f, y + 6.0f }, { x + 13.0f, y - 7.0f } };
                T (z, col, false, 0.45f);
                for (auto q : z) Neon::bulb (g, q.x, q.y, col, 0.25f + 0.75f * val, 1.5f + 3.0f * val);
                return true;
            }
            case F::vslew:
            {
                const float kk = 1.0f - std::exp (-1.0f / (0.2f + val * val * 7.0f));
                float f = 8.0f;
                Line p;
                for (int i = 0; i <= 32; ++i) { const float t = (float) i / 32.0f, tg = t < 0.25f || t >= 0.75f ? 8.0f : -8.0f; f += (tg - f) * kk; p.push_back ({ x - 16.0f + 32.0f * t, y + f }); }
                T (p, col);
                return true;
            }
            case F::vgrid:
                fr();
                for (float d : { -8.5f, 0.0f, 8.5f }) T (seg (x + d, y - 11.0f, x + d, y + 11.0f), col, none, 0.3f + 0.3f * val);
                for (float d : { -6.0f, 0.0f, 6.0f }) T (seg (x - 16.0f, y + d, x + 16.0f, y + d), col, none, 0.3f + 0.3f * val);
                return true;
            case F::vtear:
                for (int i = 0; i < 5; ++i) { const float d = val * 9.0f * ((i % 2) != 0 ? 1.0f : -1.0f) * (0.3f + 0.7f * gR (i)), yy = y - 10.0f + (float) i * 5.0f; T (seg (x - 12.0f + d, yy, x + 12.0f + d, yy), col); }
                return true;
            case F::vfold:
            {
                const int n = 1 + rnd (val * 5.0f);
                T (fn (n * 2 + 1, [&] (int i) { return P (x - 16.0f + 32.0f * (float) i / (float) (n * 2), y + ((i % 2) != 0 ? -9.0f : 9.0f)); }), col);
                return true;
            }
            case F::vsteps:
            {
                const int n = 2 + rnd (val * 6.0f);
                Line p;
                for (int i = 0; i < n; ++i)
                {
                    const float yy = y + 10.0f - 20.0f * (float) i / (float) (n - 1);
                    p.push_back ({ x - 16.0f + 32.0f * (float) i / (float) n, yy });
                    p.push_back ({ x - 16.0f + 32.0f * (float) (i + 1) / (float) n, yy });
                }
                T (p, col);
                return true;
            }
            case F::vtrack:
            {
                fr();
                const int n = 1 + rnd (val * 2.0f);
                for (int j = 0; j < n; ++j)
                    T (fn (17, [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y + 5.0f - (float) j * 4.0f + ((i % 2) != 0 ? 1.0f : -1.0f) * (0.6f + val * 2.4f)); }), col, false, 0.45f);
                return true;
            }
            case F::vsmear:
                T (Neon::roundRect (x - 16.0f, y - 8.0f, 10.0f, 16.0f, 2.0f), col);
                if (! none) for (int i = 0; i < 3; ++i) { const float d = -5.0f + (float) i * 5.0f; T (seg (x - 4.0f, y + d, x - 4.0f + val * 20.0f * (0.6f + 0.4f * gR (i)), y + d), col, false, 0.5f); }
                return true;
            case F::vpink:
                T (Neon::roundRect (x + 6.0f, y - 8.0f, 10.0f, 16.0f, 2.0f), col);
                if (! none) for (int i = 0; i < 3; ++i) { const float d = -5.0f + (float) i * 5.0f; T (seg (x + 4.0f, y + d, x + 4.0f - val * 20.0f * (0.6f + 0.4f * gR (i)), y + d), i == 1 ? BL : PK, false, 0.5f); }
                return true;
            case F::vstk:
            {
                const int n = 1 + rnd (val * 4.0f);
                for (int i = 0; i < n; ++i)
                {
                    const float yy = y - 9.0f + 18.0f * ((float) i + 0.5f) / (float) n, x0 = x - 15.0f + gR (i) * 12.0f, l = 8.0f + gR (i + 9) * 14.0f;
                    T (seg (x0, yy, juce::jmin (x + 16.0f, x0 + l), yy), col, false, 0.45f);
                    Neon::bulb (g, x0, yy, col, 1.0f, 1.8f);
                }
                return true;
            }
            case F::vrain:
            {
                const float l = 8.0f + val * 24.0f;
                for (int i = 0; i < 6; ++i) T (seg (x - 16.0f + l * (float) i / 6.0f + 0.8f, y, x - 16.0f + l * (float) (i + 1) / 6.0f - 0.8f, y), hsl ((float) i / 6.0f * 300.0f, 0.9f, 0.6f));
                Neon::bulb (g, x - 16.0f, y, white, 1.0f, 2.0f);
                return true;
            }
            case F::vnoise: fr(); dots (rnd (val * 22.0f), col, 1.2f); return true;
            case F::vjit:
                for (int i = 0; i < 5; ++i) { const float d = val * 7.0f * (gR (i + 3) - 0.5f) * 2.0f, yy = y - 10.0f + (float) i * 5.0f; T (seg (x - 13.0f + d, yy, x + 13.0f + d, yy), col, false, 0.45f); }
                return true;
            case F::vhead:
                T ({ { x - 17.0f, y + 4.0f }, { x - 17.0f, y - 12.0f }, { x + 17.0f, y - 12.0f }, { x + 17.0f, y + 4.0f } }, col, true);
                T (seg (x - 17.0f, y + 4.0f, x + 17.0f, y + 4.0f), col, true);
                for (int j = 0; j < 2; ++j) { const float d = val * 10.0f * (j != 0 ? 1.0f : 0.5f), yy = y + 7.0f + (float) j * 4.0f; T (seg (x - 17.0f + d, yy, x + 17.0f + d, yy), col, false, 0.5f); }
                return true;
            case F::vflag:
                for (float o : { -13.0f, 13.0f }) T (fn (13, [&] (int i) { const float t = (float) i / 12.0f; return P (x + o + val * 13.0f * std::pow (1.0f - t, 2.2f), y - 11.0f + 22.0f * t); }), col);
                T (seg (x - 13.0f, y + 11.0f, x + 13.0f, y + 11.0f), col);
                return true;
            case F::vzone:
            {
                const int n = 1 + rnd (val * 3.0f);
                fr();
                for (int i = 0; i < n; ++i)
                {
                    const float y0 = y - 12.0f + 24.0f * (float) i / (float) n, d = (gR (i + 5) - 0.5f) * 14.0f * (n > 1 ? 1.0f : 0.0f);
                    if (i != 0) T (seg (x - 17.0f, y0, x + 17.0f, y0), col, false, 0.4f);
                    T (seg (x - 8.0f + d, y0 + 12.0f / (float) n, x + 8.0f + d, y0 + 12.0f / (float) n), col, false, 0.5f);
                }
                return true;
            }
            case F::vvary:
                for (int i = 0; i < 4; ++i)
                {
                    const float l = 14.0f * (1.0f - val) + (4.0f + 24.0f * gR (i + 2)) * val, o = (gR (i) - 0.5f) * 10.0f * val, yy = y - 9.0f + (float) i * 6.0f;
                    T (seg (x - l / 2.0f - o, yy, x + l / 2.0f - o, yy), col, false, 0.5f);
                }
                return true;
            case F::vdrift:
            {
                const float l = 10.0f + val * 22.0f, ex = x - 16.0f + l, ey = y + 4.0f * std::sin (12.8f);
                T (fn (17, [&] (int i) { return P (x - 16.0f + l * (float) i / 16.0f, y + 4.0f * std::sin ((float) i * 0.8f)); }), col);
                T ({ { ex - 4.0f, ey - 4.0f }, { ex, ey }, { ex - 4.0f, ey + 4.0f } }, col);
                return true;
            }
            case F::vhold:
            {
                fr();
                const float d = val * 14.0f, by = y + 8.0f - d;
                T (seg (x - 16.0f, by, x + 16.0f, by), col, false, 0.7f);
                T (seg (x - 9.0f, by - 3.0f, x - 9.0f, juce::jmax (y - 11.0f, by - 9.0f)), col, false, 0.45f);
                T ({ { x + 3.0f, y - 2.0f }, { x + 3.0f, y - 8.0f }, { x, y - 5.0f }, { x + 3.0f, y - 8.0f }, { x + 6.0f, y - 5.0f } }, col, none, 0.45f);
                return true;
            }
            case F::vsync:
                for (int j = 0; j < 3; ++j) T (fn (13, [&] (int i) { return P (x - 8.0f + (float) j * 8.0f + val * 5.0f * std::sin ((float) i * 0.9f + (float) j), y - 11.0f + 22.0f * (float) i / 12.0f); }), col, false, 0.5f);
                return true;
            case F::vmelt:
                T (seg (x - 16.0f, y - 9.0f, x + 16.0f, y - 9.0f), col, false, 0.5f);
                for (int i = 0; i < 7; ++i) { const float xx = x - 14.0f + (float) i * 4.6f; T (seg (xx, y - 9.0f, xx, y - 9.0f + 2.0f + val * 19.0f * (0.35f + 0.65f * gR (i + 1))), col, none, 0.45f); }
                return true;
            case F::vhook:
                for (int i = 0; i < 3; ++i)
                {
                    const float yy = y - 8.0f + (float) i * 8.0f, q = val * 7.0f;
                    T ({ { x - 15.0f, yy }, { x + 6.0f, yy }, { x + 11.0f, yy + q * 0.35f }, { x + 13.0f, yy + q }, { x + 9.0f, yy + q * 1.35f } }, col, false, 0.5f);
                }
                return true;
            case F::vbars:
            {
                fr();
                const int n = rnd (val * 4.0f);
                for (int i = 0; i < n; ++i) { const float yy = y - 9.0f + 18.0f * ((float) i + 0.5f) / (float) n; T (seg (x - 15.0f, yy, x + 15.0f, yy), juce::Colour (0xffb8bac0), false, 0.9f); }
                return true;
            }
            case F::voften:
            {
                const int n = rnd (val * 5.0f);
                for (int i = 0; i < 5; ++i) Neon::bulb (g, x - 13.0f + (float) i * 6.5f, y + ((i % 2) != 0 ? 4.0f : -4.0f), col, i < n ? 1.0f : 0.0f, 2.6f);
                return true;
            }
            case F::vchroma:
            {
                const float d = val * 6.0f;
                T (Neon::roundRect (x - 9.0f - d, y - 7.0f, 18.0f, 14.0f, 2.0f), RD, false, 0.45f);
                T (Neon::roundRect (x - 9.0f + d, y - 7.0f, 18.0f, 14.0f, 2.0f), BL, false, 0.45f);
                T (Neon::roundRect (x - 9.0f, y - 7.0f, 18.0f, 14.0f, 2.0f), col, false, 0.45f);
                return true;
            }
            case F::vage:
            {
                fr();
                const int n = rnd (val * 9.0f);
                for (int i = 0; i < n; ++i) { const float xx = x - 14.0f + gR (i + 2) * 22.0f, yy = y - 9.0f + gR (i + 30) * 18.0f; T (seg (xx, yy, xx + 3.0f + gR (i) * 5.0f, yy), pale, false, 0.45f); }
                return true;
            }
            case F::vsig:
                T (fn (25, [&] (int i) { return P (x - 16.0f + 32.0f * (float) i / 24.0f, y + 9.0f * (1.0f - 0.75f * val) * std::sin ((float) i * 0.7f) + (gR (i) - 0.5f) * 9.0f * val); }), col, false, 0.5f);
                return true;
            case F::vclog:
                for (int j = 0; j < 3; ++j)
                    for (int i = 0; i < 6; ++i)
                    {
                        const float yy = y - 7.0f + (float) j * 7.0f, x0 = x - 16.0f + 32.0f * (float) i / 6.0f, l = 32.0f / 6.0f * (1.0f - 0.75f * val * (0.5f + 0.5f * gR (i + j * 7)));
                        T (seg (x0, yy, x0 + juce::jmax (0.5f, l - 1.5f), yy), col, false, 0.5f);
                    }
                return true;
            case F::vhum:
                fr();
                for (float d : { -5.0f, 5.0f }) T (fn (17, [&] (int i) { return P (x - 16.0f + (float) i * 2.0f, y + d + 1.2f * std::sin ((float) i * 0.8f)); }), pale, none, 0.3f + val * 0.9f);
                return true;
            case F::vlock:
            {
                const float d = val * 11.0f;
                T ({ { x - 13.0f + d, y - 11.0f }, { x + 13.0f + d, y - 11.0f }, { x + 13.0f - d, y + 11.0f }, { x - 13.0f - d, y + 11.0f }, { x - 13.0f + d, y - 11.0f } }, col);
                return true;
            }
            case F::vpull:
                for (float o : { -13.0f, 13.0f }) T (fn (13, [&] (int i) { const float t = (float) i / 12.0f; return P (x + o + val * 12.0f * std::exp (-t * 7.0f), y - 11.0f + 22.0f * t); }), col);
                T (seg (x - 13.0f, y + 11.0f, x + 13.0f, y + 11.0f), col);
                T (seg (x - 13.0f + val * 12.0f, y - 11.0f, x + 13.0f + val * 12.0f, y - 11.0f), col);
                return true;
            case F::vclock:
                for (int i = 0; i < 4; ++i) Neon::bulb (g, x - 12.0f + (float) i * 8.0f, y, hsl (std::fmod ((float) i * 70.0f + 20.0f + val * 300.0f, 360.0f), 0.9f, 0.6f), 1.0f, 3.0f);
                return true;
            case F::vshut:
            {
                fr();
                const int n = none ? 0 : 1 + rnd (val * 2.0f);
                for (int j = 0; j < n; ++j)
                {
                    const float yy = y - 8.0f + 16.0f * ((float) j + 0.5f) / (float) n;
                    T (fn (15, [&] (int i) { return P (x - 14.0f + (float) i * 2.0f, yy + ((i % 2) != 0 ? 1.6f : -1.6f)); }), pale, false, 0.45f);
                }
                T ({ { x + 10.0f, y - 3.0f }, { x + 14.0f, y }, { x + 10.0f, y + 3.0f } }, col, none, 0.45f);
                return true;
            }
            case F::vcurve:
            {
                const float b = val * 5.0f;
                Line p;
                auto side = [&] (float x0, float y0, float x1, float y1, float nx, float ny)
                {
                    for (int i = 0; i < 9; ++i) { const float t = (float) i / 8.0f, kk = std::sin (t * 3.1416f) * b; p.push_back ({ x0 + (x1 - x0) * t + nx * kk, y0 + (y1 - y0) * t + ny * kk }); }
                };
                side (x - 14.0f, y - 9.0f, x + 14.0f, y - 9.0f, 0.0f, -1.0f);
                side (x + 14.0f, y - 9.0f, x + 14.0f, y + 9.0f, 1.0f, 0.0f);
                side (x + 14.0f, y + 9.0f, x - 14.0f, y + 9.0f, 0.0f, 1.0f);
                side (x - 14.0f, y + 9.0f, x - 14.0f, y - 9.0f, -1.0f, 0.0f);
                T (p, col);
                return true;
            }
            case F::vscan:
                for (int i = 0; i < 7; ++i) { const float yy = y - 10.5f + (float) i * 3.5f; const bool odd = (i % 2) != 0; T (seg (x - 15.0f, yy, x + 15.0f, yy), col, odd && val > 0.12f, odd ? 0.5f * (1.0f - val) + 0.15f : 0.55f); }
                return true;
            case F::vmask:
            {
                const juce::Colour rgb[3] = { RD, juce::Colour (0xff6dff9a), BL };
                for (int j = 0; j < 3; ++j)
                    for (int i = 0; i < 6; ++i) Neon::bulb (g, x - 13.0f + (float) i * 5.2f + ((j % 2) != 0 ? 2.6f : 0.0f), y - 7.0f + (float) j * 7.0f, rgb[i % 3], 0.15f + 0.85f * val, 1.7f);
                return true;
            }
            case F::vglow:
                Neon::bulb (g, x, y, col, 1.0f, 3.0f);
                T (oval (x, y, 5.0f + val * 5.0f, 5.0f + val * 5.0f), col, none, 0.35f);
                T (oval (x, y, 7.0f + val * 9.0f, 7.0f + val * 4.5f), col, val < 0.3f, 0.25f);
                return true;
            case F::vlace:
                for (int i = 0; i < 6; ++i) { const float d = (i % 2) != 0 ? val * 7.0f : 0.0f, yy = y - 10.0f + (float) i * 4.0f; T (seg (x - 13.0f + d, yy, x + 7.0f + d, yy), col, false, 0.5f); }
                return true;
            case F::vglass:
                fr();
                T (seg (x - 12.0f, y + 2.0f, x - 12.0f + val * 14.0f + 2.0f, y + 2.0f - (val * 14.0f + 2.0f) * 0.75f), white, none, 0.4f);
                T (seg (x - 6.0f, y + 6.0f, x - 6.0f + val * 10.0f + 2.0f, y + 6.0f - (val * 10.0f + 2.0f) * 0.75f), white, none, 0.3f);
                return true;
            case F::vbleed:
                T (Neon::roundRect (x - 14.0f, y - 8.0f, 10.0f, 16.0f, 2.0f), col);
                for (int j = 1; j <= 3; ++j) { const float xx = x - 4.0f + (float) j * val * 6.5f; T (seg (xx, y - 7.0f, xx, y + 7.0f), col, none, 0.6f - (float) j * 0.13f); }
                return true;
            case F::vghost:
            {
                const float d = 4.0f + val * 12.0f;
                T (Neon::roundRect (x - 15.0f + d, y - 8.0f, 12.0f, 16.0f, 2.0f), col, none, 0.3f + 0.3f * val);
                T (Neon::roundRect (x - 15.0f, y - 8.0f, 12.0f, 16.0f, 2.0f), col);
                return true;
            }
            case F::vsnow:  fr(); dots (rnd (val * 24.0f), pale, 1.0f); return true;
            case F::vring:
            {
                Line p { { x - 16.0f, y + 7.0f }, { x - 7.0f, y + 7.0f }, { x - 7.0f, y - 7.0f } };
                for (int i = 1; i <= 24; ++i) p.push_back ({ x - 7.0f + (float) i * 0.95f, y - 7.0f + val * 9.0f * std::sin ((float) i * 0.9f) * std::exp (-(float) i * 0.13f) });
                T (p, col);
                return true;
            }
            case F::vsplit:
            {
                const float d = val * 8.0f;
                T (oval (x - d, y, 8.0f, 8.0f), RD, false, 0.45f);
                T (oval (x + d, y, 8.0f, 8.0f), BL, false, 0.45f);
                T (oval (x, y, 8.0f, 8.0f), col, false, 0.45f);
                return true;
            }
            case F::vscram:
                for (int i = 0; i < 5; ++i) Neon::bulb (g, x - 13.0f + (float) i * 6.5f, y, hsl (std::fmod ((float) i * 72.0f + val * 300.0f + 140.0f, 360.0f), 0.9f, 0.6f), 1.0f, 2.6f);
                return true;
            case F::vburn:
                T (oval (x, y, 10.0f, 10.0f), col, ! none);
                T (fn (17, [&] (int i) { const float t = -1.5708f + (float) i / 16.0f * 3.1416f; return P (x + std::cos (t) * 10.0f, y + std::sin (t) * 10.0f); }), col, none);
                T (seg (x, y - 10.0f, x, y + 10.0f), col, none, 0.45f);
                if (! none) Neon::bulb (g, x + 4.0f, y, col, val, 3.0f);
                return true;
            case F::vstreak:
                Neon::bulb (g, x - 12.0f, y, white, 1.0f, 2.4f);
                T (seg (x - 12.0f, y, x - 12.0f + 4.0f + val * 26.0f, y), col, false, 0.6f);
                for (float d : { -5.0f, 5.0f }) T (seg (x - 12.0f, y + d, x - 12.0f + 3.0f + val * 14.0f, y + d), col, none, 0.35f);
                return true;
            case F::vkey:
                fr();
                T (oval (x, y, 2.0f + val * 9.0f, 2.0f + val * 8.0f), col, none);
                for (float d : { -8.0f, -3.0f, 2.0f, 7.0f }) T (seg (x - 14.0f, y + d, x - 2.0f - val * 9.0f, y + d), col, false, 0.3f);
                return true;
            default: break;
        }
        return false;
    }
    // Inkwell's drawings, worked out from the mockup's own drawing code (VisualiserInkwell.inc)
    static const InkGlyph* findInkGlyph (int k)
    {
        for (const auto& q : inkGlyphs) if (q.key == k) return &q;
        return nullptr;
    }
    bool inkGlyph (int k, float x, float y, float v01, juce::Colour col)
    {
        const auto* q = findInkGlyph (k);
        if (q == nullptr) return false;
        const float* d = inkGlyphData + q->at[juce::jlimit (0, inkGlyphSteps, juce::roundToInt (v01 * (float) inkGlyphSteps))];
        const int tubes = (int) *d++;
        for (int i = 0; i < tubes; ++i)
        {
            const int n = (int) *d++;
            const bool off = *d++ > 0.5f;
            const float w = *d++;
            Line p;
            for (int j = 0; j < n; ++j, d += 2) p.push_back ({ x + d[0], y + d[1] });
            tube (p, col, w, off);
        }
        const int lamps = (int) *d++;
        for (int i = 0; i < lamps; ++i, d += 4) Neon::bulb (g, x + d[0], y + d[1], col, d[2], d[3]);
        return true;
    }
    static bool hasGlyph (int k)
    {
        if (findInkGlyph (k) != nullptr) return true;
        static const int keys[] = { F::vpix, F::vsize, F::vdet, F::vbend, F::vevo, F::vdetune, F::vdwell, F::vslew, F::vgrid, F::vtear, F::vfold, F::vsteps, F::vtrack, F::vsmear, F::vpink, F::vstk, F::vrain, F::vnoise,
                                    F::vjit, F::vhead, F::vflag, F::vzone, F::vvary, F::vdrift, F::vhold, F::vsync, F::vmelt, F::vhook, F::vbars, F::voften, F::vchroma, F::vage, F::vsig, F::vclog, F::vhum, F::vlock,
                                    F::vpull, F::vclock, F::vshut, F::vcurve, F::vscan, F::vmask, F::vglow, F::vlace, F::vglass, F::vbleed, F::vghost, F::vsnow, F::vring, F::vsplit, F::vscram, F::vburn, F::vstreak, F::vkey };
        return glyphKind (k) != gNone || std::find (std::begin (keys), std::end (keys), k) != std::end (keys);
    }
    // A fader with its drawing in front of it, where it has one and there is room
    void gfader (int key, float x, float y, float w, juce::Colour c, Shape kind, const juce::String& label = {})
    {
        if (! hasGlyph (key) || w < 120.0f) { sfader (key, x, y, w, c, kind, label); return; }
        glyph (key, x + 17.0f, y - 11.0f, S().v[(size_t) key], kind == rainbow ? juce::Colour (0xffffffff) : c);
        const float room = w - 42.0f;     // a long name takes the place of the number: the drawing already shows the value
        sfader (key, x + 42.0f, y, room, c, kind, label, Neon::textWidth (label.isEmpty() ? name (key) : label, 16.0f) + 30.0f < room);
    }

    // Picture buttons for a choice: a small frame for each option with a drawing of it, and its name underneath
    static Neon::Lines choicePicture (int key, int i, float x, float y)
    {
        using P = juce::Point<float>;
        auto fn = [] (int n, auto f) { Line p; for (int j = 0; j < n; ++j) p.push_back (f (j)); return p; };
        auto ring = [] (float cx, float cy, auto f, int n = 20) { Line p; for (int j = 0; j <= n; ++j) { const float a = (float) j / (float) n * 6.2832f, r = f (a); p.push_back ({ cx + std::cos (a) * r, cy + std::sin (a) * r }); } return p; };
        Neon::Lines out;
        for (const auto& q : inkPictures)
            if (q.key == key && i >= 0 && i < q.count)
            {
                const float* d = inkPictureData + q.at[i];
                const int lines = (int) *d++;
                for (int l = 0; l < lines; ++l)
                {
                    const int n = (int) *d++;
                    Line p;
                    for (int j = 0; j < n; ++j, d += 2) p.push_back ({ x + d[0], y + d[1] });
                    out.push_back (std::move (p));
                }
                return out;
            }
        if (key == C::vfig)
        {
            if (i == 0) out.push_back (fn (61, [&] (int j) { const float s = (float) j / 60.0f * 6.2832f; return P (x + 11.0f * std::sin (2.0f * s + 0.7f), y + 8.0f * std::sin (3.0f * s)); }));
            if (i == 1) out.push_back (fn (121, [&] (int j) { const float s = (float) j / 120.0f * 6.2832f; return P (x + 6.0f * std::cos (s) + 4.0f * std::cos (9.0f * s), y + 6.0f * std::sin (s) + 4.0f * std::sin (9.0f * s)); }));
            if (i == 2) for (float kk : { 1.0f, 0.62f, 0.34f, 0.14f }) out.push_back (Neon::roundRect (x - 12.0f * kk, y - 9.0f * kk, 24.0f * kk, 18.0f * kk, 1.0f));
            if (i == 3) for (float o : { -5.0f, 0.0f, 5.0f }) out.push_back ({ { x - 8.0f + o, y + 7.0f - o * 0.5f }, { x - 1.0f + o, y - 8.0f - o * 0.5f }, { x + 5.0f + o, y + 7.0f - o * 0.5f }, { x + 9.0f + o, y - 1.0f - o * 0.5f } });
            if (i == 4) out.push_back (fn (97, [&] (int j)
            {
                const float s = (float) j / 96.0f * 6.2832f, cq = std::cos (s), sq = std::sin (s), m = juce::jmax (std::abs (cq), std::abs (sq));
                return P (x + cq / m * 8.0f + 2.6f * std::cos (12.0f * s), y + sq / m * 6.5f + 2.6f * std::sin (12.0f * s));
            }));
        }
        else if (key == C::vpat)
        {
            if (i == 0) for (float o : { -9.0f, -3.0f, 3.0f, 9.0f }) out.push_back (seg (x + o, y - 8.0f, x + o, y + 8.0f));
            if (i == 1) { out.push_back (ring (x - 5.0f, y - 2.0f, [] (float a) { return 5.0f + 1.2f * std::sin (a * 3.0f); })); out.push_back (ring (x + 6.0f, y + 3.0f, [] (float a) { return 4.0f + std::sin (a * 2.0f); })); }
            if (i == 2) for (int j = 0; j < 3; ++j) out.push_back (fn (13, [&] (int n) { return P (x - 12.0f + (float) n * 2.0f, y - 6.0f + (float) j * 6.0f + (gR (n + j * 13) - 0.5f) * 5.0f); }));
            if (i == 3) for (float r : { 9.0f, 5.5f, 2.2f }) out.push_back (ring (x, y, [r] (float) { return r; }));
            if (i == 4) for (float o : { -7.0f, -2.0f, 3.0f, 8.0f }) out.push_back (seg (x - 12.0f, y + o, x + 12.0f, y + o - 4.0f));
        }
        else if (key == C::vtape)
        {
            if (i == 0) for (float o : { -8.0f, 0.0f, 8.0f }) out.push_back (Neon::roundRect (x + o - 3.2f, y - 8.0f, 6.4f, 16.0f, 1.5f));
            if (i == 1) { out.push_back (seg (x - 10.0f, y - 6.0f, x + 4.0f, y - 6.0f)); out.push_back (seg (x - 4.0f, y, x + 12.0f, y)); out.push_back (seg (x - 12.0f, y + 6.0f, x - 3.0f, y + 6.0f)); }
            if (i == 2) for (int j = 0; j < 4; ++j) out.push_back (fn (13, [&] (int n) { return P (x - 12.0f + (float) n * 2.0f, y - 6.0f + (float) j * 4.0f + ((n % 2) != 0 ? 1.4f : -1.4f) * (0.5f + gR (n + j * 5))); }));
        }
        else if (key == C::kcut)
        {
            if (i == 0) { out.push_back ({ { x - 11.0f, y + 7.0f }, { x - 4.0f, y - 8.0f }, { x + 1.0f, y + 7.0f }, { x - 11.0f, y + 7.0f } }); out.push_back ({ { x + 3.0f, y + 7.0f }, { x + 11.0f, y - 5.0f }, { x - 1.0f, y - 8.0f }, { x + 3.0f, y + 7.0f } }); }
            if (i == 1) for (float o : { -6.0f, 6.0f }) out.push_back ({ { x + o, y - 8.0f }, { x + o + 6.0f, y }, { x + o, y + 8.0f }, { x + o - 6.0f, y }, { x + o, y - 8.0f } });
            if (i == 2) for (auto o : { P (-8.0f, -4.0f), P (0.0f, -4.0f), P (8.0f, -4.0f), P (-4.0f, 2.0f), P (4.0f, 2.0f) })
                            out.push_back (fn (11, [&] (int j) { const float a = (float) j / 10.0f * 3.1416f; return P (x + o.x + std::cos (a) * 4.6f, y + o.y + std::sin (a) * 4.6f); }));
            if (i == 3) out.push_back (fn (81, [&] (int j) { const float a = (float) j / 80.0f * 6.2832f, r = 9.5f * std::cos (2.0f * a); return P (x + r * std::cos (a) * 1.2f, y + r * std::sin (a)); }));
        }
        else if (key == C::psrc)
        {
            auto blob = [] (float a) { return 7.5f + 1.6f * std::sin (3.0f * a); };
            if (i == 0) out.push_back (ring (x, y, blob, 24));
            if (i == 1) for (int j = 0; j < 6; ++j) out.push_back (fn (4, [&] (int n) { const float a = ((float) j + (float) n / 3.0f * 0.55f) / 6.0f * 6.2832f, r = blob (a); return P (x + std::cos (a) * r, y + std::sin (a) * r); }));
            if (i == 2) for (auto o : { P (-7.0f, 3.0f), P (1.0f, -5.0f), P (8.0f, 4.0f) }) out.push_back (ring (x + o.x, y + o.y, [] (float) { return 2.3f; }, 10));
        }
        else if (key == C::ihit)
        {
            if (i == 0) out.push_back (ring (x, y, [] (float a) { return 5.0f + 2.2f * std::sin (5.0f * a); }, 30));
            if (i == 1) for (float r : { 9.0f, 5.5f, 2.2f }) out.push_back (ring (x, y, [r] (float) { return r; }));
            if (i == 2) { out.push_back (seg (x - 11.0f, y + 5.0f, x + 11.0f, y - 5.0f)); out.push_back (seg (x - 9.0f, y + 8.0f, x + 2.0f, y + 3.0f)); }
        }
        else if (key == C::isrc)
        {
            if (i == 0) { out.push_back (fn (25, [&] (int j) { return P (x - 11.0f + (float) j * 0.92f, y + 5.0f * std::sin ((float) j * 0.5f)); })); out.push_back (ring (x + 8.0f, y - 3.0f, [] (float) { return 2.0f; }, 10)); }
            if (i == 1) { out.push_back (ring (x, y, [] (float) { return 3.0f; }, 12)); out.push_back (ring (x, y, [] (float) { return 8.0f; })); }
            if (i == 2) { out.push_back (Neon::roundRect (x - 12.0f, y - 8.0f, 24.0f, 16.0f, 2.0f)); out.push_back (Neon::roundRect (x - 8.0f, y - 4.5f, 16.0f, 9.0f, 1.0f)); }
            if (i == 3) for (auto o : { P (-7.0f, -4.0f), P (1.0f, 2.0f), P (8.0f, -6.0f) }) { out.push_back (ring (x + o.x, y + o.y + 4.0f, [] (float) { return 2.4f; }, 10)); out.push_back (seg (x + o.x, y + o.y - 5.0f, x + o.x, y + o.y)); }
            if (i == 4) { out.push_back (seg (x - 11.0f, y + 6.0f, x + 3.0f, y - 7.0f)); out.push_back (seg (x - 4.0f, y + 7.0f, x + 11.0f, y - 3.0f)); }
        }
        else if (key == C::lhit)
        {
            if (i == 0) { out.push_back (ring (x - 4.0f, y, [] (float) { return 6.0f; })); out.push_back (ring (x + 9.0f, y - 4.0f, [] (float) { return 2.2f; }, 10)); }
            if (i == 1) { out.push_back (ring (x - 7.0f, y, [] (float) { return 5.0f; }, 18)); out.push_back (ring (x + 7.0f, y, [] (float) { return 5.0f; }, 18)); out.push_back (seg (x - 1.0f, y, x + 1.0f, y)); }
            if (i == 2) { out.push_back (ring (x, y, [] (float) { return 4.5f; }, 18)); out.push_back (ring (x, y, [] (float) { return 8.5f; }, 24)); }
        }
        else if (key == C::bhit)
        {
            if (i == 0) for (auto o : { P (-8.0f, 3.0f), P (-2.0f, -5.0f), P (4.0f, 4.0f), P (9.0f, -3.0f) }) out.push_back (ring (x + o.x, y + o.y, [] (float) { return 1.8f; }, 8));
            if (i == 1) for (int j = 0; j < 8; ++j) out.push_back (ring (x + std::cos ((float) j * 0.7854f) * 8.5f, y + std::sin ((float) j * 0.7854f) * 7.0f, [] (float) { return 1.5f; }, 8));
            if (i == 2)
            {
                out.push_back (ring (x, y, [] (float) { return 6.5f; }));
                for (float sx : { -1.0f, 1.0f }) for (float sy : { -1.0f, 1.0f }) out.push_back (seg (x + sx * 10.0f, y + sy * 7.0f, x + sx * 6.0f, y + sy * 4.0f));
            }
        }
        else if (key == C::broot)
        {
            if (i == 0) for (auto o : { P (-9.0f, 4.0f), P (-3.0f, -5.0f), P (3.0f, 5.0f), P (9.0f, -4.0f), P (0.0f, 0.0f) }) out.push_back (ring (x + o.x, y + o.y, [] (float) { return 1.6f; }, 8));
            if (i == 1) { out.push_back (ring (x, y, [] (float) { return 2.4f; }, 10)); out.push_back (seg (x, y - 3.0f, x, y - 8.0f)); out.push_back (seg (x + 3.0f, y + 2.0f, x + 8.0f, y + 5.0f)); out.push_back (seg (x - 3.0f, y + 2.0f, x - 8.0f, y + 5.0f)); }
            if (i == 2) { out.push_back (Neon::roundRect (x - 12.0f, y - 8.0f, 24.0f, 16.0f, 2.0f)); out.push_back (seg (x - 12.0f, y, x - 7.0f, y)); out.push_back (seg (x + 12.0f, y, x + 7.0f, y)); out.push_back (seg (x, y - 8.0f, x, y - 4.0f)); out.push_back (seg (x, y + 8.0f, x, y + 4.0f)); }
            if (i == 3) for (auto o : { P (-2.0f, -2.0f), P (3.0f, -4.0f), P (1.0f, 3.0f), P (-4.0f, 2.0f), P (5.0f, 1.0f) }) out.push_back (ring (x + o.x - 3.0f, y + o.y, [] (float) { return 1.5f; }, 8));
        }
        else if (key == C::vvfit)
        {
            // fill: the film is bigger than the screen; fit: all of it sits inside
            out.push_back (Neon::roundRect (x - 9.5f, y - 7.5f, 19.0f, 15.0f, 2.0f));
            out.push_back (i == 0 ? Neon::roundRect (x - 13.0f, y - 7.5f, 26.0f, 15.0f, 2.0f) : Neon::roundRect (x - 9.5f, y - 5.0f, 19.0f, 10.0f, 1.0f));
        }
        else if (key == C::vaspect)
        {
            out.push_back (i == 0 ? Neon::roundRect (x - 13.0f, y - 7.5f, 26.0f, 15.0f, 2.0f) : Neon::roundRect (x - 9.5f, y - 7.5f, 19.0f, 15.0f, 2.0f));
        }
        return out;
    }
    void picRow (int key, float x, float y, float bw, const juce::StringArray& options, const juce::String& label = {})
    {
        const auto c = nc();
        if (label.isNotEmpty()) x += word (label, x, y + 4.0f, 15.0f, c, false) + 12.0f;
        for (int i = 0; i < options.size(); ++i)
        {
            const bool on = S().w[(size_t) key] == i;
            const float bx = x + (float) i * bw, fw = bw - 6.0f, fy = y - 17.0f, fh = 34.0f;
            if (on) tube (Neon::roundRect (bx, fy, fw, fh, 7.0f), c, 0.6f);
            else    glassBox ({ bx, fy, fw, fh }, 7.0f, juce::Colour (0x730a0a0c));
            for (const auto& p : choicePicture (key, i, bx + fw * 0.5f, y)) tube (p, c, 0.6f, ! on);
            word (options[i], bx + fw * 0.5f, y + 31.0f, 12.5f, c, on, Neon::Align::centre);
            hit ({ bx, fy, fw, fh + 16.0f }, {}, [this_ = &v, key, i] { this_->settings.w[(size_t) key] = i; this_->edited = true; this_->changed(); });
        }
    }
    // A quiet label over a group of faders
    void stage (const juce::String& t, float x, float y)
    {
        juce::GlyphArrangement ga;
        ga.addLineOfText (Theme::get().heading (10.5f), t.toUpperCase(), x, y);
        for (int i = 0; i < ga.getNumGlyphs(); ++i) ga.getGlyph (i).moveBy (2.5f * (float) i, 0.0f);
        g.setColour (grey);
        ga.draw (g);
    }

    // TV: each channel has its own shape controls; glitch and vhs add disturbances to motion
    void tvSection (int which, float x, float y, float w)
    {
        const float hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        const int form = S().w[C::vform];
        const bool taped = form == 1 || form >= 5;
        const juce::StringArray mirrors { "off", "2-way", "4-way", "6-way", "8-way" };
        if (which == 0)
        {
            const float room = juce::jmax (244.0f, piece.designHeight - 84.0f);      // the shape card is as tall as the screen: the rows spread to use it
            if (form == 6)
            {
                // video: a film of your own on a loop, then the tape's faults over it
                auto* self = &v;
                const auto col = nc();
                const bool has = v.video != nullptr;
                const float cw = word (has ? "change video" : "choose a video", x, y + 14.0f, 20.0f, col, true);
                ui ({ x - 4.0f, y - 8.0f, cw + 8.0f, 28.0f }, [self] { self->chooseVideo(); });
                cap (has ? "playing on a loop: " + v.video->file.getFileName() : juce::String ("or drop one on the visualiser (MP4 or MOV)"), x, y + 34.0f);
                picRow (C::vvfit, x + w - 2.0f * 58.0f, y + 12.0f, 58.0f, { "fill", "fit" });
                row ("mirror", C::vmirror, mirrors, x, y + 82.0f);
                static const int keys[6][2] = { { F::vpix, F::vvspeed }, { F::vvbright, F::vvtint }, { F::vvpump, F::vvjump }, { F::vtrack, F::vjit }, { F::vstk, F::vnoise }, { F::vsmear, F::vpink } };
                static const Shape kinds[6][2] = { { jag, wave }, { plain, rings }, { rings, jag }, { plain, wave }, { rings, jag }, { plain, plain } };
                const float sp = juce::jmin (62.0f, (room - 112.0f) / 6.0f);
                for (int i = 0; i < 6; ++i)
                {
                    const float yy = y + 122.0f + (float) i * sp;
                    gfader (keys[i][0], x, yy, hw, nc(), kinds[i][0]);
                    gfader (keys[i][1], x2, yy, hw, nc(), kinds[i][1]);
                }
            }
            else if (form == 5)
            {
                // vhs: the tape's own controls
                static const int keys[5][3] = { { F::vpix, F::vtrack, F::vdet }, { F::vstk, F::vrain, F::vnoise }, { F::vjit, F::vhead, F::vflag }, { F::vzone, F::vvary, -1 }, { F::vsmear, F::vpink, -1 } };
                static const Shape kinds[5][3] = { { jag, plain, plain }, { rings, plain, jag }, { wave, plain, wave }, { jag, wave, plain }, { plain, plain, plain } };
                const float rg = juce::jmin (40.0f, 26.0f + (room - 244.0f) / 9.0f), fy = y + 3.0f * rg + 90.0f, sp = juce::jmin (66.0f, (room - 3.0f * rg - 98.0f) / 4.0f);
                picRow (C::vtape, x, y + 12.0f, (w + 6.0f) / 5.0f, { "fields", "streaks", "static" });
                row ("fields", C::vfshape, { "bars", "waves", "blocks", "ramps" }, x, y + 57.0f + rg * 0.5f);
                row ("lines", C::vlshape, { "thin", "wide", "broken", "bent" }, x, y + 57.0f + rg * 1.5f);
                row ("mirror", C::vmirror, mirrors, x, y + 57.0f + rg * 2.5f);
                const float tw = (w - 40.0f) / 3.0f;
                for (int i = 0; i < 5; ++i)
                    for (int j = 0; j < 3; ++j)
                    {
                        if (keys[i][j] < 0) continue;
                        if (keys[i][2] < 0) gfader (keys[i][j], x + (float) j * (hw + 28.0f), fy + (float) i * sp, hw, nc(), kinds[i][j]);      // a row of two has room for the drawings
                        else                sfader (keys[i][j], x + (float) j * (tw + 20.0f), fy + (float) i * sp, tw, nc(), kinds[i][j]);
                    }
            }
            else if (form == 1)
            {
                // glitch: the circuit's own controls
                static const int keys[5][2] = { { F::vpix, F::vsize }, { F::vdet, F::vtear }, { F::vfold, F::vsteps }, { F::vtrack, F::vsmear }, { F::vpink, -1 } };
                static const Shape kinds[5][2] = { { jag, plain }, { wave, jag }, { rings, jag }, { plain, plain }, { plain, plain } };
                const float rg = juce::jmin (48.0f, 32.0f + (room - 244.0f) / 8.0f), sp = juce::jmin (74.0f, (room - rg - 92.0f) / 4.0f);
                picRow (C::vpat, x, y + 12.0f, (w + 6.0f) / 5.0f, { "bars", "blobs", "texture", "rings", "lines" });
                row ("mirror", C::vmirror, mirrors, x, y + 70.0f);
                for (int i = 0; i < 5; ++i)
                {
                    const float yy = y + 84.0f + rg + (float) i * sp;
                    gfader (keys[i][0], x, yy, hw, nc(), kinds[i][0]);
                    if (keys[i][1] >= 0) gfader (keys[i][1], x2, yy, hw, nc(), kinds[i][1]);
                }
            }
            else if (form == 0)
            {
                // scope: the figure the beam draws, and how the beam behaves
                static const int keys[5][2] = { { F::vpix, F::vsize }, { F::vdet, F::vbend }, { F::vevo, F::vdetune }, { F::vdwell, F::vslew }, { F::vgrid, -1 } };
                static const Shape kinds[5][2] = { { jag, plain }, { wave, rings }, { rings, wave }, { plain, wave }, { plain, plain } };
                const float sp = juce::jmin (74.0f, (room - 100.0f) / 4.4f);
                picRow (C::vfig, x, y + 12.0f, (w + 6.0f) / 5.0f, { "lissajous", "rose", "tunnel", "stack", "loops" });
                for (int i = 0; i < 5; ++i)
                {
                    const float yy = y + 92.0f + (float) i * sp;
                    gfader (keys[i][0], x, yy, hw, nc(), kinds[i][0]);
                    if (keys[i][1] >= 0) gfader (keys[i][1], x2, yy, hw, nc(), kinds[i][1]);
                }
                cap ("evolve: the figure morphs and tumbles", x2, y + 92.0f + 4.0f * sp - 8.0f);
                cap ("detune: the line opens into a ribbon", x2, y + 92.0f + 4.0f * sp + 6.0f);
            }
            else
            {
                static const char* const detail[] = { "how many loops the trace makes", "how busy the patterns are", "how many bands of colour", "how many loops the trace makes", "how many lines in the raster", "how many bands of colour" };
                const float f = juce::jmin (1.45f, room / 244.0f), y2 = y + 24.0f + 78.0f * f, y3 = y + 24.0f + 152.0f * f;
                gfader (F::vpix, x, y + 24.0f, w, nc(), jag);
                cap ("how many lines the picture is made of: " + juce::String (juce::roundToInt (48.0f + S().v[F::vpix] * 232.0f)) + " now", x, y + 46.0f);
                gfader (F::vdet, x, y2, hw, nc(), wave);     cap (detail[juce::jlimit (0, 5, form)], x, y2 + 22.0f);
                gfader (F::vsize, x2, y2, hw, nc(), plain);  cap ("how much of the screen it fills", x2, y2 + 22.0f);
                gfader (F::vbend, x, y3, w, nc(), rings);    cap ("how far the lows bend and swell the picture", x, y3 + 22.0f);
            }
        }
        else if (which == 1)
        {
            static const char* const says[4][2] = { { "each hit sends a ring of new", "colour out across the screen" }, { "each hit, parts of the picture", "trade to their next colour" },
                                                    { "colours drift round, faster", "when the music is louder" }, { "lows, mids and highs each", "shift their own colours" } };
            wrow ("tones", S().tonesKey(), { "one", "complement", "split", "triad" }, x, y, nc(), true);
            hueWheel (x + 56.0f, y + 98.0f, 48.0f);
            cap ("round for hue,", x + 12.0f, y + 172.0f);
            cap ("in and out for tint", x + 12.0f, y + 186.0f);
            const float bx = x + 136.0f, cw = 200.0f, cx = x + w - cw, bw = cx - 22.0f - bx;
            gfader (F::vpsy, bx, y + 50.0f, bw, {}, rainbow);
            gfader (F::vsplit, bx, y + 98.0f, bw, nc(), plain);
            gfader (F::vscram, bx, y + 146.0f, bw, nc(), jag);
            gfader (F::vburn, bx, y + 194.0f, bw, nc(), wave);
            gfader (F::vstreak, cx, y + 50.0f, cw, nc(), plain);
            gfader (F::vkey, cx, y + 98.0f, cw, nc(), plain);
            row ("colours", C::vcolour, { "ring", "swap", "flow", "bands" }, cx, y + 136.0f);
            gfader (F::vwash, cx, y + 176.0f, cw, nc(), rings);
            for (int i = 0; i < 2; ++i) cap (says[juce::jlimit (0, 3, S().w[C::vcolour])][i], cx, y + 198.0f + (float) i * 14.0f);
        }
        else if (which == 2)
        {
            auto roll = [r = &v.readout] { return r->roll.load() * juce::MathConstants<float>::twoPi; };
            if (taped)
            {
                // glitch and vhs: disturbances join the motion card
                wheel (F::vroll, x + 50.0f, y + 44.0f, 38.0f, nc(), roll, "roll");
                const float rx = x + 150.0f, rw = w - 150.0f;
                gfader (F::vdrift, rx, y + 18.0f, rw, nc(), plain);
                gfader (F::vhold, rx, y + 60.0f, rw, nc(), plain);
                gfader (F::vsync, rx, y + 102.0f, rw, nc(), wave);
                gfader (F::vmelt, x, y + 150.0f, hw, nc(), plain);
                gfader (F::vhook, x2, y + 150.0f, hw, nc(), wave);
                gfader (F::vbars, x, y + 194.0f, hw, nc(), jag);
                gfader (F::voften, x2, y + 194.0f, hw, nc(), rings);
                cap ("disturbances: each one lands in its own place, size and length", x, y + 218.0f);
            }
            else
            {
                wheel (F::vroll, x + 58.0f, y + 50.0f, 44.0f, nc(), roll, "roll");
                cap ("hits roll it a frame, slowly", x, y + 140.0f);
                const float rx = x + 172.0f, rw = w - 172.0f;
                gfader (F::vdrift, rx, y + 24.0f, rw, nc(), plain);   cap ("how fast it moves on its own", rx, y + 46.0f);
                gfader (F::vhold, rx, y + 92.0f, rw, nc(), plain);    cap ("a loose hold: the picture creeps up", rx, y + 114.0f);
                gfader (F::vsync, x, y + 184.0f, w, nc(), wave);      cap ("lows wobble the lines sideways; hits tear the top a little", x, y + 206.0f);
            }
        }
        else
        {
            trailWords (x, y);
            gfader (F::vtrails, x, y + 52.0f, w, nc(), comet);
            cap ("phosphor glowing on", x, y + 74.0f);
            cap ("after the beam", x, y + 88.0f);
        }
    }

    void pictureSection (int which, float x, float y, float w)
    {
        const float hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        if (which == 0)
        {
            mirrorRow (x, y);
            static const int keys[3][2] = { { F::psize, F::poff }, { F::pvis, F::phaze }, { F::pamt, F::pdent } };
            static const Shape kinds[3][2] = { { plain, plain }, { plain, wave }, { rings, rings } };
            static const char* const says[3][2] = { { "how big the picture sits", "slides it off the mirror fold" }, { "how clearly the picture shows", "smoke bends it like heat" }, { "how much of it smokes", "how far the shape stands out" } };
            const float room = juce::jmax (244.0f, piece.designHeight - 84.0f), sp = juce::jmin (62.0f, (room - 150.0f) / 2.4f);
            picRow (C::psrc, x, y + 56.0f, (w - 92.0f) / 3.0f, { "shape", "edges", "lights" }, "smoke from");
            for (int n = 0; n < 3; ++n)
            {
                const float yy = y + 132.0f + (float) n * sp;
                gfader (keys[n][0], x, yy, hw, nc(), kinds[n][0]);
                gfader (keys[n][1], x2, yy, hw, nc(), kinds[n][1]);
                if (sp >= 50.0f) { cap (says[n][0], x, yy + 22.0f); cap (says[n][1], x2, yy + 22.0f); }
            }
        }
        else if (which == 1)
        {
            const float cx = wideColour (x, y, w, F::pplfo, F::pprate, F::ppsway, C::ppsyon);
            row ("smoke", C::pcolour, { "picture", "ring" }, cx, y + 122.0f);
            gfader (F::pash, cx, y + 164.0f, 218.0f, nc(), plain);
            const bool ring = S().w[C::pcolour] != 0;
            cap (ring ? "smoke takes its colours from" : "smoke takes the colours of the", cx, y + 186.0f);
            cap (ring ? "the hue ring and tones here" : "picture, wherever it leaves it", cx, y + 200.0f);
            cap ("Ash: thin smoke fades to grey.", cx, y + 214.0f);
        }
        else if (which == 2)
        {
            const float tw = (w - 40.0f) / 3.0f, xa = x + tw + 20.0f, xb = x + 2.0f * (tw + 20.0f);
            row ("smoke will", C::pdir, { "rise", "spread", "fall" }, x, y);
            gfader (F::prise, x, y + 52.0f, tw, nc(), plain);     cap ("how fast it travels", x, y + 74.0f);
            gfader (F::pswirl, xa, y + 52.0f, tw, nc(), wave);    cap ("mids curl it more", xa, y + 74.0f);
            gfader (F::pwisp, xb, y + 52.0f, tw, nc(), jag);      cap ("highs add threads", xb, y + 74.0f);
            gfader (F::pwind, x, y + 116.0f, tw, nc(), wave);     cap ("a slow side breeze", x, y + 138.0f);
            gfader (F::pspin, xa, y + 116.0f, tw, nc(), plain);   cap ("hits turn it", xa, y + 138.0f);
            gfader (F::pidle, xb, y + 116.0f, tw, nc(), plain);   cap ("a steady turn", xb, y + 138.0f);
            gfader (F::ppuff, x, y + 180.0f, w, nc(), rings);     cap ("each hit puffs smoke off the shape, or sends a ring through the puff", x, y + 202.0f);
        }
        else
        {
            trailWords (x, y);
            gfader (F::ptrails, x, y + 52.0f, w, nc(), comet);
            gfader (F::phang, x, y + 122.0f, w, nc(), plain);
            cap ("how long smoke", x, y + 144.0f);
            cap ("hangs in the air", x, y + 158.0f);
        }
    }

    // The picture in use, how to choose another, and what the shape is doing to the smoke
    void pictureSpecial (float x, float y, float w)
    {
        static const char* const acts[4][3] = { { "smoke pours out from behind the 3D shape", "how much pours", "lows pour more" },
                                                { "a puff of cloud sits on the shape, and every beat punches it in", "how thick the puff is", "lows make it throb" },
                                                { "one stream of smoke wraps round the 3D shape", "how thick the stream", "lows feed the stream" },
                                                { "the picture is 3D smoke, and blows away", "how fast it re-forms", "lows blow it harder" } };
        auto* self = &v;
        const float ts = 104.0f;
        const auto col = nc();
        const auto* act = acts[juce::jlimit (0, 3, S().w[C::pform])];
        const juce::Rectangle<float> frame (x, y - 6.0f, ts, ts);
        {
            juce::Graphics::ScopedSaveState state (g);
            juce::Path round;
            round.addRoundedRectangle (frame, 8.0f);
            g.reduceClipRegion (round);
            g.setColour (juce::Colour (0xff0a0a0c));
            g.fillRect (frame);
            if (v.pic != nullptr && v.pic->small.isValid())
            {
                const float a = v.pic->aspect, dw = a >= 1.0f ? ts : ts * a, dh = a >= 1.0f ? ts / a : ts;
                g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
                g.drawImage (v.pic->small, { x + (ts - dw) * 0.5f, y - 6.0f + (ts - dh) * 0.5f, dw, dh });
            }
        }
        tube (Neon::roundRect (x, y - 6.0f, ts, ts, 8.0f), col, 0.6f);
        ui (frame, [self] { self->choosePicture(); });
        const float rx = x + ts + 22.0f, cw = word ("choose picture", rx, y + 14.0f, 20.0f, col, true);
        ui ({ rx - 4.0f, y - 8.0f, cw + 8.0f, 28.0f }, [self] { self->choosePicture(); });
        cap ("or drop one on the visualiser", rx, y + 34.0f);
        const float tw0 = word ("try", rx, y + 66.0f, 15.0f, col, false);
        words ({ "moon", "flower", "sunset" }, rx + tw0 + 12.0f, y + 66.0f, 17.0f, col, v.pic != nullptr ? v.pic->sample : -1, 11.0f,
               [self] (int i) { self->setPicture (Picture::builtIn (i)); self->last = {}; }, false);
        cap (v.pic != nullptr && ! v.pic->plain ? "fills its frame: what stands out is the shape" : "plain ground found: the shape is cut out", rx, y + 86.0f);
        cap (juce::String ("Now: ") + act[0] + ".", x, y + 124.0f);
        const float tw = (w - 40.0f) / 3.0f, xa = x + tw + 20.0f, xb = x + 2.0f * (tw + 20.0f);
        gfader (F::psmoke, x, y + 166.0f, tw, nc(), plain);   cap (act[1], x, y + 188.0f);
        gfader (F::pfeed, xa, y + 166.0f, tw, nc(), rings);   cap (act[2], xa, y + 188.0f);
        gfader (F::preach, xb, y + 166.0f, tw, nc(), plain);  cap ("how far smoke strays", xb, y + 188.0f);
    }

    //==========================================================================
    // Inkwell: the glow beside the screen, then colour, pattern, light and dark, mirrors, picture and trails
    const juce::Colour dimmed { 0xff55575e };        // a control that does nothing with the other settings as they are
    void iwFader (int key, float x, float y, float w, Shape kind, bool off = false)
    {
        if (off) gfader (key, x, y, w, dimmed, kind == rainbow ? plain : kind);
        else gfader (key, x, y, w, kind == rainbow ? juce::Colour() : nc(), kind);
    }
    // A named row of words that sets one of inkwell's choices
    float iwWords (const juce::String& title, int key, const juce::StringArray& options, float x, float y, float gap, juce::Colour c)
    {
        const float kw = word (title, x, y, 15.0f, c, false);
        return words (options, x + kw + 12.0f, y, 17.0f, c, S().w[(size_t) key], gap,
                      [this_ = &v, key] (int i) { this_->settings.w[(size_t) key] = i; this_->edited = true; this_->changed(); });
    }
    // A small pad: drag the lamp across and up
    void iwPad (int kx, int ky, float x, float y, float w, float h, juce::Colour c, const juce::String& label)
    {
        const float vx = S().v[(size_t) kx], vy = S().v[(size_t) ky];
        glassBox ({ x, y, w, h }, 10.0f, juce::Colour (0x80080a0a));
        tube ({ { x + w * 0.5f, y + 8.0f }, { x + w * 0.5f, y + h - 8.0f } }, c, 0.4f, true);
        tube ({ { x + 8.0f, y + h * 0.5f }, { x + w - 8.0f, y + h * 0.5f } }, c, 0.4f, true);
        Neon::bulb (g, x + 10.0f + (w - 20.0f) * vx, y + h - 10.0f - (h - 20.0f) * vy, c, 1.0f, 6.5f);
        if (label.isNotEmpty()) cap (label, x, y + h + 15.0f);
        hit ({ x, y, w, h }, [this_ = &v, kx, ky, x, y, w, h] (float px, float py)
        {
            auto& st = this_->settings;
            st.v[(size_t) kx] = juce::jlimit (0.0f, 1.0f, (px - x - 10.0f) / (w - 20.0f));
            st.v[(size_t) ky] = juce::jlimit (0.0f, 1.0f, (y + h - 10.0f - py) / (h - 20.0f));
            this_->last = juce::String (faderLabel (kx)) + "  " + faderText (kx, st.v[(size_t) kx]) + " across, " + faderText (ky, st.v[(size_t) ky]) + " up";
            this_->edited = true;
            this_->changed();
        });
    }

    void iwLight (float x, float y0, float w)
    {
        static const char* const glowCaps[] = { "the thickest ink burns brightest, like coals", "the thin edges and wisps glow, the cores stay dark", "threads of light run through the ink and drift with it",
                                                "points of light hang inside the ink and twinkle", "light rolls through the ink in waves; lows send one", "the ink glows softly and spills light into the water" };
        heading ("light", x, y0 + 28.0f, "from inside the ink");
        const float y = y0 + 62.0f, hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        picRow (C::wglow, x, y + 12.0f, (w + 6.0f) / 6.0f, { "heart", "fringe", "veins", "sparks", "waves", "halo" });
        cap (glowCaps[juce::jlimit (0, 5, S().w[C::wglow])], x, y + 62.0f);
        const auto cc = nc();
        iwWords ("comes in on", C::wlfrom, { "loudest lows", "routing", "both" }, x, y + 94.0f, 10.0f, cc);
        iwWords ("which ink", C::wgwho, { "all", "lows", "mids", "highs", "loudest" }, x, y + 122.0f, 10.0f, cc);
        const int glow = S().w[C::wglow];
        const bool moving = glow >= 2 && glow <= 4;
        struct Pair { int a; Shape ka; int b; Shape kb; };
        // Attack, Hold and Release are the envelope that whatever wakes the glow goes through
        const Pair rows[] = { { F::wlight, plain, F::wopen, rings }, { F::wswell, plain, F::wlhold, plain }, { F::wlinger, plain, F::wflick, jag },
                              { F::wspill, plain, F::wdepth, plain }, { F::wheat, plain, F::wgdet, plain }, { F::wlhue, rainbow, F::wltint, plain }, { F::wtravel, wave, -1, plain } };
        auto off = [&] (int k) { return ((k == F::wgdet || k == F::wtravel) && ! moving) || (k == F::wlhue && S().v[F::wltint] < 0.02f); };
        for (int i = 0; i < 7; ++i)
        {
            const float yy = y + 158.0f + (float) i * 35.0f;
            iwFader (rows[i].a, x, yy, hw, rows[i].ka, off (rows[i].a));
            if (rows[i].b >= 0) iwFader (rows[i].b, x2, yy, hw, rows[i].kb, off (rows[i].b));
        }
        cap (S().w[C::wlfrom] == 1 ? "routing: plug sounds into the light column; Hold and Release keep each hit lit" : "each loudest low wakes the glow: Attack, then Hold, then Release",
             x, y + 158.0f + 6.0f * 35.0f + 26.0f);
    }

    void iwColour (float x, float y0, float w)
    {
        heading ("colour", x, y0 + 28.0f);
        const float y = y0 + 62.0f;
        wrow ("tones", C::wtones, { "one", "complement", "split", "triad" }, x, y, nc(), true);
        hueWheel (x + 56.0f, y + 98.0f, 48.0f);
        cap ("round for hue,", x + 12.0f, y + 172.0f);
        cap ("in and out for tint", x + 12.0f, y + 186.0f);
        const float bx = x + 132.0f, bw = w - 132.0f;
        const auto cc = nc();
        gfader (F::wpsy, bx, y + 56.0f, bw, {}, rainbow);
        iwWords ("mix like", C::wmix, { "paint", "light", "layers" }, bx, y + 102.0f, 11.0f, cc);
        gfader (F::wblend, bx, y + 150.0f, bw, nc(), wave);
        gfader (F::wbleed, bx, y + 196.0f, bw, nc(), rings);
        gfader (F::wdrift, x, y + 274.0f, w, nc(), plain);
        static const char* const mixCaps[] = { "paint: blue and yellow make green", "light: colours add up and glow", "layers: the thickest ink shows on top" };
        cap (mixCaps[juce::jlimit (0, 2, S().w[C::wmix])], x, y + 296.0f);
    }

    void iwPattern (float x, float y0, float w)
    {
        static const char* const formCaps[] = { "drops fall into dark water and curl into rings as they sink", "ink rises from below in slow plumes", "sheets of ink drift across on a current",
                                                "each hit fires a ring of ink out from the middle", "a band of heavy ink hangs from the top in fingers" };
        heading ("pattern", x, y0 + 28.0f, "how the ink moves");
        const float y = y0 + 62.0f, hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        const std::pair<int, Shape> left[] = { { F::wweight, plain }, { F::wcurl, wave }, { F::wthick, plain }, { F::wtendril, jag }, { F::wbillow, rings }, { F::wturb, jag }, { F::wscale, wave } };
        const std::pair<int, Shape> right[] = { { F::wpace, plain }, { F::wcurrent, wave }, { F::wcdir, plain }, { F::wcsway, wave }, { F::wwhirl, plain }, { F::wshear, plain }, { F::wkick, rings } };
        const bool still = S().v[F::wcurrent] < 0.02f;     // no current: its direction and meander do nothing
        for (int i = 0; i < 7; ++i) gfader (left[i].first, x, y + 18.0f + (float) i * 40.0f, hw, nc(), left[i].second);
        for (int i = 0; i < 7; ++i) iwFader (right[i].first, x2, y + 18.0f + (float) i * 40.0f, hw, right[i].second, still && (right[i].first == F::wcdir || right[i].first == F::wcsway));
        cap (juce::String ("Now: ") + formCaps[juce::jlimit (0, 4, S().w[C::wform])] + ".", x, y + 292.0f);
        if (S().v[F::wpace] < 0.97f) cap ("Pace slows the whole tank for slow, ambient pieces", x, y + 306.0f);
    }

    void iwShadows (float x, float y0, float w)
    {
        const bool off = S().w[C::wltype] == 0;
        heading ("light and dark", x, y0 + 28.0f, off ? "dim ones need light from outside" : "and light from outside");
        const float y = y0 + 62.0f, hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        const auto cc = nc();
        iwWords ("from outside", C::wltype, { "off", "shaft", "lamp", "behind", "rim" }, x, y + 12.0f, 10.0f, cc);
        iwWords ("through", C::wgobo, { "open", "blinds", "leaves", "window", "ripples" }, x, y + 40.0f, 10.0f, cc);
        iwPad (F::wlx, F::wly, x, y + 58.0f, 96.0f, 50.0f, nc(), {});
        if (! off)
        {
            const auto lc = nc();
            auto* r = &v.readout;
            const float px = x + 10.0f + 76.0f * S().v[F::wlx], py = y + 58.0f + 40.0f - 30.0f * S().v[F::wly];
            dyn ({ px - 14.0f, py - 14.0f, 28.0f, 28.0f }, [=] (juce::Graphics& gg) { const float lv = r->glow.load(); Neon::bulb (gg, px, py, lc, 0.25f + lv * 0.75f, 3.0f + lv * 4.0f); });
        }
        auto dk = [off] (int k) { return off && (k == F::wout || k == F::wbeam || k == F::wshadow || k == F::wsoft || k == F::wshaft || k == F::whaze || k == F::wrim || k == F::wsway); };
        const float rx = x + 114.0f, rw = w - 114.0f;
        iwFader (F::wout, rx, y + 80.0f, rw, plain, dk (F::wout));
        iwFader (F::wbeam, rx, y + 114.0f, rw, plain, dk (F::wbeam));
        struct Pair { int a; Shape ka; int b; Shape kb; };
        const Pair rows[] = { { F::wdark, plain, F::wshadow, plain }, { F::wsoft, wave, F::wshaft, comet }, { F::whaze, wave, F::wrim, plain },
                              { F::wsheen, jag, F::wfill, plain }, { F::wsway, wave, F::wcontr, plain } };
        for (int i = 0; i < 5; ++i)
        {
            const float yy = y + 156.0f + (float) i * 36.0f;
            iwFader (rows[i].a, x, yy, hw, rows[i].ka, dk (rows[i].a));
            iwFader (rows[i].b, x2, yy, hw, rows[i].kb, dk (rows[i].b));
        }
    }

    void iwMirrors (float x, float y0, float w)
    {
        const bool off = S().w[C::wmtype] == 0;
        heading ("mirrors", x, y0 + 28.0f, off ? "off: only Zoom works" : juce::String());
        const float y = y0 + 62.0f;
        picRow (C::wmtype, x, y + 12.0f, (w + 6.0f) / 6.0f, { "off", "book", "cross", "wheel", "tiles", "fan" });
        iwWords ("copies", C::wflip, { "reflect", "rotate", "alternate" }, x, y + 72.0f, 11.0f, nc());
        iwPad (F::wmx, F::wmy, x, y + 90.0f, 104.0f, 72.0f, off ? dimmed : nc(), "drag the middle");
        const float rx = x + 122.0f, rw = (w - 122.0f - 20.0f) / 2.0f;
        iwFader (F::wpieces, rx, y + 112.0f, rw, plain, off);
        iwFader (F::wmang, rx + rw + 20.0f, y + 112.0f, rw, plain, off);
        iwFader (F::wlook, rx, y + 156.0f, rw, plain, off);
        iwFader (F::wzoom, rx + rw + 20.0f, y + 156.0f, rw, plain);
        const float tw = (w - 40.0f) / 3.0f;
        const int grid[3][3] = { { F::wseam, F::wlines, F::wbend }, { F::wspin, F::widle, F::wmturn }, { F::wmlows, F::wmdrift, F::wnest } };
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) iwFader (grid[i][j], x + (float) j * (tw + 20.0f), y + 218.0f + (float) i * 40.0f, tw, plain, off);
    }

    void iwTrails (float x, float y0, float w)
    {
        static const char* const trailCaps[4][2] = { { "the glow lingers and drifts", "outward as it fades" }, { "a ghost copy is left", "about eight times a second" },
                                                     { "the afterglow rises like heat", "off a flame, wavering" }, { "the afterglow soaks into the", "water, blurring and deepening" } };
        heading ("trails", x, y0 + 28.0f);
        const float y = y0 + 62.0f;
        picRow (C::wtrail, x, y + 12.0f, (w + 6.0f) / 4.0f, { "smooth", "echo", "rise", "soak" });
        for (int i = 0; i < 2; ++i) cap (trailCaps[juce::jlimit (0, 3, S().w[C::wtrail])][i], x, y + 62.0f + (float) i * 13.0f);
        gfader (F::wtrails, x, y + 122.0f, w, nc(), comet);
        gfader (F::wtdrift, x, y + 170.0f, w, nc(), plain);
        gfader (F::wtshift, x, y + 218.0f, w, {}, rainbow);
        cap (S().v[F::wtrails] < 0.02f ? "trails are off: raise Trails" : "with no music, trails still follow the ink", x, y + 250.0f);
    }

    // The picture look's card, in place of mirrors. The picture in the ink: in front (ink gathers behind it), edge
    // flash (ink bursts out from its outline, never over it), or pools, traces and casts; what makes it stand out
    // against the ink; and a simple count of mirrors
    void iwPicture (float x, float y0, float w)
    {
        static const char* const useCaps[] = { "the picture sits in front; ink gathers behind it",
                                               "ink flashes out from the outline, never over it", "the ink is drawn into the shape and pools there",
                                               "the ink runs round the outline and keeps drawing it", "light only gets through the shape" };
        heading ("picture", x, y0 + 28.0f, "in the ink");
        auto* self = &v;
        const float y = y0 + 60.0f, ts = 46.0f;
        const auto col = nc();
        const int use = juce::jlimit (0, 4, S().w[C::wpuse]);
        const bool front = use < 2, flash = use == 1;
        auto tile = [&] (float tx, auto&& draw)
        {
            const juce::Rectangle<float> frame (tx, y - 6.0f, ts, ts);
            {
                juce::Graphics::ScopedSaveState state (g);
                juce::Path round;
                round.addRoundedRectangle (frame, 8.0f);
                g.reduceClipRegion (round);
                g.setColour (juce::Colour (0xff0a0a0c));
                g.fillRect (frame);
                if (v.pic != nullptr) draw (frame);
            }
            tube (Neon::roundRect (tx, y - 6.0f, ts, ts, 8.0f), col, 0.6f);
            ui (frame, [self] { self->choosePicture(); });
        };
        auto fit = [&] (juce::Rectangle<float> f)
        {
            const float a = v.pic->aspect, dw = a >= 1.0f ? ts : ts * a, dh = a >= 1.0f ? ts / a : ts;
            return juce::Rectangle<float> (f.getX() + (ts - dw) * 0.5f, f.getY() + (ts - dh) * 0.5f, dw, dh);
        };
        tile (x, [&] (juce::Rectangle<float> f)
        {
            if (! v.pic->small.isValid()) return;
            g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            g.drawImage (v.pic->small, fit (f));
        });
        // The shape that was found, in the card's colour
        tile (x + ts + 10.0f, [&] (juce::Rectangle<float> f)
        {
            const int n = 128, step = Picture::size / n;
            juce::Image shape (juce::Image::ARGB, n, n, true);
            {
                juce::Image::BitmapData px (shape, juce::Image::BitmapData::writeOnly);
                for (int yy = 0; yy < n; ++yy)
                    for (int xx = 0; xx < n; ++xx)
                    {
                        const auto a = v.pic->pixels[(size_t) (((Picture::size - 1 - yy * step) * Picture::size + xx * step) * 4 + 3)];
                        px.setPixelColour (xx, yy, col.withAlpha ((float) a / 255.0f * 0.85f));
                    }
            }
            g.drawImage (shape, fit (f));
        });
        const float rx = x + 2.0f * ts + 26.0f, cw = word ("choose", rx, y + 8.0f, 18.0f, col, true);
        ui ({ rx - 4.0f, y - 12.0f, cw + 8.0f, 26.0f }, [self] { self->choosePicture(); });
        cap ("or drop one on the visualiser", rx, y + 22.0f);
        const float tw0 = word ("try", rx, y + 40.0f, 14.0f, col, false);
        words ({ "moon", "flower", "sunset" }, rx + tw0 + 12.0f, y + 40.0f, 15.0f, col, v.pic != nullptr ? v.pic->sample : -1, 10.0f,
               [self] (int i)
               {
                   self->setPicture (Picture::builtIn (i));
                   self->edited = true;
                   self->changed();
                   self->last = {};
               }, false);
        picRow (C::wpuse, x, y + 56.0f, (w + 6.0f) / 5.0f, { "in front", "edge flash", "pools", "traces", "casts" });
        cap (useCaps[use], x, y + 106.0f);
        iwWords ("flash on", C::wpon, { "hits", "loudest lows", "loudness" }, x, y + 128.0f, 10.0f, flash ? col : dimmed);
        const float hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        auto off = [&] (int k)
        {
            if (k == F::wpsz || k == F::wphold) return false;
            if (k == F::wpflash || k == F::wpreach) return ! flash;
            return ! front;
        };
        const int left[] = { F::wpsz, F::wphold, F::wpshow, F::wplift, F::wpmus };
        const int right[] = { F::wpglow, F::wpback, F::wpshad, F::wpflash, F::wpreach };
        for (int i = 0; i < 5; ++i)
        {
            iwFader (left[i], x, y + 160.0f + (float) i * 29.0f, hw, plain, off (left[i]));
            iwFader (right[i], x2, y + 160.0f + (float) i * 29.0f, hw, plain, off (right[i]));
        }
        iwWords ("mirrors", C::wpmir, { "off", "2", "4", "6", "8" }, x, y + 304.0f, 14.0f, col);
    }

    // Where the ink comes from: the drops and plumes of the form at the top, and the extra sources
    void iwSources (float x, float y0, float w)
    {
        heading ("the ink", x, y0 + 28.0f, "where it comes from");
        const float y = y0 + 62.0f, hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        const int src = juce::jlimit (0, 3, S().w[C::wsrc]);
        picRow (C::wsrc, x, y + 12.0f, (w - 86.0f) / 4.0f, { "only the ink", "anywhere", "the centre", "both" }, "also from");
        const bool none = src == 0, noAim = src < 2, unlit = src != 1 && src != 3;
        auto off = [&] (int k) { return (none && (k == F::wsrate || k == F::wssize || k == F::wspush || k == F::wslen)) || (noAim && (k == F::waiml || k == F::waimm || k == F::waimh || k == F::waims))
                                        || (unlit && (k == F::wplit || k == F::wplmus)); };
        iwWords ("plumes lit by", C::wplby, { "loudness", "lows", "mids", "highs", "the glow" }, x, y + 66.0f, 10.0f, unlit ? dimmed : nc());
        const int left[] = { F::wink, F::wdrop, F::wspread, F::wfeather, F::wdissolve, F::wsrate, F::wssize, F::waims };
        const int right[] = { F::wspush, F::wslen, F::wplit, F::wplmus, F::waiml, F::waimm, F::waimh };
        for (int i = 0; i < 8; ++i) iwFader (left[i], x, y + 92.0f + (float) i * 30.0f, hw, plain, off (left[i]));
        for (int i = 0; i < 7; ++i) iwFader (right[i], x2, y + 92.0f + (float) i * 30.0f, hw, plain, off (right[i]));
        iwWords ("aim", C::wside, { "one way", "both sides" }, x2, y + 92.0f + 7.0f * 30.0f, 11.0f, noAim ? dimmed : nc());
    }

    void trailsRow (float x, float y) { wrow ("trails", S().trailModeKey(), { "smooth", "echo" }, x, y, nc()); }
    void idleWheel (float x, float y)
    {
        wheel (S().idleKey(), x + 58.0f, y + 50.0f, 44.0f, nc(), [r = &v.readout] { return -r->turn.load(); }, "idle spin");
    }

    // shape (0), colour (1), motion (2) or trails (3) of the mode on show
    void section (int which, float x, float y0, float w)
    {
        static const char* const titles[] = { "shape", "colour", "motion", "trails" };
        heading (titles[which], x, y0 + 28.0f);
        const float y = y0 + 62.0f;
        const int style = S().style;
        const float hw = (w - 28.0f) / 2.0f, rx = x + 172.0f, rw = w - 172.0f;
        if (style == kaleido)      { kaleidoSection (which, x, y, w); return; }
        if (style == lotus)        { lotusSection (which, x, y, w); return; }
        if (style == pictureStyle) { pictureSection (which, x, y, w); return; }
        if (style == tvStyle)      { tvSection (which, x, y, w); return; }
        if (which == 1)
        {
            if (style == ink)         moreColour (x, y, w, F::iplfo, F::iprate, F::ipsway, C::ipsyon, C::icolour, F::iwash);
            else if (style == liquid) moreColour (x, y, w, F::lplfo, F::lprate, F::lpsway, C::lpsyon, C::lcolour, F::lwash);
            else if (style == bloom)  moreColour (x, y, w, F::bplfo, F::bprate, F::bpsway, C::bpsyon, C::bcolour, F::bwash);
            else                      colourSection (x, y, w);
            return;
        }
        const float room = juce::jmax (244.0f, piece.designHeight - 84.0f);      // the shape card is as tall as the screen
        if (style == ink)
        {
            if (which == 0)
            {
                // Mirror and its folds, where the ink comes in, then the whirl and morph of the whole pattern
                const float sp = juce::jmin (58.0f, (room - 150.0f) / 4.6f);
                float yy = y + 46.0f;
                mirrorRow (x, y);
                bulbCount (F::seg, 10, x, yy, w, nc(), false);
                yy += sp;
                gfader (F::trip, x, yy, hw, nc(), wave);
                gfader (F::depth, x + hw + 28.0f, yy, hw, nc(), plain);
                yy += sp + 8.0f;
                picRow (C::isrc, x, yy, (w + 6.0f) / 5.0f, { "drift", "centre", "edges", "drops", "strokes" });
                yy += sp + 34.0f;
                gfader (F::iwhirl, x, yy, hw, nc(), wave);
                gfader (F::imorph, x + hw + 28.0f, yy, hw, nc(), wave);
                yy += sp;
                gfader (F::ilows, x, yy, w, nc(), rings);
                if (sp >= 50.0f) cap ("the loudest lows push the whirl and the morph along", x, yy + 22.0f);
            }
            else if (which == 2)
            {
                idleWheel (x, y);
                gfader (F::spin, x, y + 166.0f, 132.0f, nc(), plain);
                gfader (F::idetail, x, y + 218.0f, 132.0f, nc(), plain);
                xyPad (F::scale, F::swirl, rx, y, rw, 82.0f, nc());
                gfader (F::chaos, rx, y + 166.0f, rw, nc(), jag);
                bulbCount (F::vort, 7, rx, y + 218.0f, rw, nc(), true);
            }
            else
            {
                trailsRow (x, y);
                gfader (F::trails, x, y + 52.0f, w, nc(), comet);
                gfader (F::drops, x, y + 108.0f, w, nc(), plain);
                gfader (F::fade, x, y + 160.0f, w, nc(), plain);
            }
        }
        else if (style == liquid)
        {
            if (which == 0)
            {
                bulbCount (F::lcount, 9, x, y + 22.0f, w, nc(), false);
                gfader (F::lsize, x, y + 84.0f, hw, nc(), plain);
                gfader (F::lwob, x + hw + 28.0f, y + 84.0f, hw, nc(), wave);
                gfader (F::ldrops, x, y + 142.0f, w, nc(), comet);
                const auto cd = nc();
                layersPic (x, y + 184.0f, cd, F::ldepth);
                gfader (F::ldepth, x + 86.0f, y + 200.0f, w - 86.0f, cd, plain);
                if (const float sp = juce::jmin (62.0f, room - 222.0f); sp >= 40.0f)
                {
                    gfader (F::lthick, x, y + 200.0f + sp, hw, nc(), plain);
                    gfader (F::lstr, x + hw + 28.0f, y + 200.0f + sp, hw, nc(), wave);
                    if (sp >= 60.0f) { cap ("from water to honey", x, y + 222.0f + sp); cap ("how far blobs pull into threads", x + hw + 28.0f, y + 222.0f + sp); }
                }
            }
            else if (which == 2)
            {
                idleWheel (x, y);
                gfader (F::lspin, rx, y + 24.0f, rw, nc(), plain);
                gfader (F::lflow, rx, y + 80.0f, rw, nc(), wave);
                gfader (F::lswell, x, y + 166.0f, w, nc(), rings);
            }
            else { trailsRow (x, y); gfader (F::ltrails, x, y + 52.0f, w, nc(), comet); }
        }
        else if (style == sand)
        {
            if (which == 0)
            {
                gfader (F::sgrain, x, y + 22.0f, hw, nc(), jag);
                gfader (F::scomp, x + hw + 28.0f, y + 22.0f, hw, nc(), wave);
                gfader (F::ssharp, x, y + 80.0f, hw, nc(), plain);
                gfader (F::sscatter, x + hw + 28.0f, y + 80.0f, hw, nc(), jag);
                gfader (F::schange, x, y + 138.0f, w, nc(), comet);
            }
            else if (which == 2) { idleWheel (x, y); gfader (F::sspin, rx, y + 40.0f, rw, nc(), plain); }
            else { trailsRow (x, y); gfader (F::strails, x, y + 52.0f, w, nc(), comet); }
        }
        else
        {
            if (which == 0)
            {
                mirrorRow (x, y);
                gfader (F::bspeed, x, y + 56.0f, hw, nc(), comet);
                gfader (F::bcover, x + hw + 28.0f, y + 56.0f, hw, nc(), wave);
                gfader (F::bseeds, x, y + 114.0f, hw, nc(), jag);
                gfader (F::bfresh, x + hw + 28.0f, y + 114.0f, hw, nc(), plain);
                picRow (C::broot, x, y + 176.0f, (w + 6.0f) / 4.0f, { "scatter", "centre", "edges", "cluster" });
                if (const float sp = juce::jmin (60.0f, (room - 236.0f) / 2.0f); sp >= 40.0f)
                {
                    const float x2 = x + hw + 28.0f;
                    gfader (F::blean, x, y + 250.0f, hw, nc(), wave);
                    gfader (F::bsap, x2, y + 250.0f, hw, nc(), comet);
                    gfader (F::bage, x, y + 250.0f + sp, hw, nc(), plain);
                    gfader (F::bwither, x2, y + 250.0f + sp, hw, nc(), jag);
                    if (sp >= 58.0f)
                    {
                        cap ("growth leans upward", x, y + 272.0f); cap ("light runs out along the branches", x2, y + 272.0f);
                        cap ("old growth changes colour", x, y + 272.0f + sp); cap ("dies back when the music goes quiet", x2, y + 272.0f + sp);
                    }
                }
            }
            else if (which == 2) { idleWheel (x, y); gfader (F::bspin, rx, y + 40.0f, rw, nc(), plain); }
            else { trailsRow (x, y); gfader (F::btrails, x, y + 52.0f, w, nc(), comet); }
        }
    }

    // The controls only this mode has
    void special (float x, float y0, float w)
    {
        static const char* const styles[] = { "ink", "liquid", "sand", "bloom", "kaleido", "lotus", "picture", "tv", "inkwell", "forest" };
        heading (juce::String ("only in ") + styles[S().style], x, y0 + 28.0f);
        const float y = y0 + 62.0f, hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        auto* r = &v.readout;
        if (S().style == kaleido)
        {
            gfader (F::klight, x, y + 24.0f, hw, nc(), plain);     cap ("a steady lamp", x, y + 46.0f);
            gfader (F::kbreathe, x2, y + 24.0f, hw, nc(), wave);   cap ("a slow swell with the sound", x2, y + 46.0f);
            gfader (F::kfrost, x, y + 98.0f, hw, nc(), wave);      cap ("clear to seedy glass", x, y + 120.0f);
            gfader (F::kspark, x2, y + 98.0f, hw, nc(), jag);      cap ("slow glints", x2, y + 120.0f);
        }
        else if (S().style == lotus)
        {
            cap ("These three shape the glass look.", x, y + 10.0f);
            gfader (F::zlight, x, y + 50.0f, hw, nc(), plain);     cap ("a steady lamp", x, y + 72.0f);
            gfader (F::zfrost, x2, y + 50.0f, hw, nc(), wave);     cap ("clear to seedy glass", x2, y + 72.0f);
            gfader (F::zlead, x, y + 124.0f, hw, nc(), plain);     cap ("the lines between petals", x, y + 146.0f);
        }
        else if (S().style == pictureStyle) pictureSpecial (x, y, w);
        else if (S().style == tvStyle)
        {
            // The tube itself: the glass, the lines, the phosphor, and what the set does to the signal
            static const int left[] = { F::vcurve, F::vscan, F::vmask, F::vglow, F::vlace }, right[] = { F::vglass, F::vbleed, F::vghost, F::vsnow, F::vring };
            for (int i = 0; i < 5; ++i)
            {
                gfader (left[i], x, y + 22.0f + (float) i * 48.0f, hw, nc(), i == 1 ? jag : plain);
                gfader (right[i], x2, y + 22.0f + (float) i * 48.0f, hw, nc(), i == 3 ? jag : i == 1 ? wave : plain);
            }
        }
        else if (S().style == ink)
        {
            breatheRing (F::breathe, x + 58.0f, y + 50.0f, 44.0f, nc());
            const float rx = x + 150.0f, rw = w - 150.0f;
            gfader (F::marble, rx, y + 20.0f, rw, nc(), wave);
            gfader (F::bleed, rx, y + 66.0f, rw, nc(), rings);
            gfader (F::idry, rx, y + 112.0f, rw, nc(), plain);
            gfader (F::ipig, rx, y + 158.0f, rw, nc(), jag);
            small ("Marble: veins in the ink. Bleed: colour soaks out past the edges.", x, y + 196.0f, dim);
            small ("Dry edge: ink gathers at its rim. Pigment: colour settles into grain.", x, y + 210.0f, dim);
        }
        else if (S().style == liquid)
        {
            mirrorRow (x, y);
            thermometer (F::lheat, x + 26.0f, y + 40.0f, 92.0f, nc());
            const float rx = x + 84.0f, rw = w - 84.0f;
            mergeBlobs (F::lmerge, rx, y + 74.0f, rw, nc());
            gfader (F::lshim, rx, y + 156.0f, rw, nc(), jag);
            small ("light rippling through the oil, brighter on highs", rx, y + 178.0f, dim);
        }
        else if (S().style == sand)
        {
            mirrorRow (x, y);
            grainTray (F::sdens, x, y + 46.0f, w - 130.0f, 72.0f, nc());
            wheel (F::sdrift, x + w - 50.0f, y + 76.0f, 38.0f, nc(), [r, amount = S().v[F::sdrift]] { return (float) std::fmod (r->clock.load() * (double) amount * 2.0, 6.283185307); }, "drift");
            gfader (F::sres, x, y + 176.0f, w, nc(), jag);
            small ("hats and highs make the grains shiver", x, y + 198.0f, dim);
        }
        else
        {
            branchStem (F::bbranch, x, y + 34.0f, w, nc());
            small ("from round spots to long branches", x, y + 72.0f, dim);
            gfader (F::brings, x, y + 124.0f, w - 124.0f, nc(), rings);
            small ("each hit sends a ring of light", x, y + 146.0f, dim);
            small ("through the growth", x, y + 160.0f, dim);
            wheel (F::bhalo, x + w - 48.0f, y + 130.0f, 36.0f, nc(), [r] { return (float) std::fmod (r->clock.load() * 0.4, 6.283185307); }, "halo");
        }
    }

    // The bar along the top: which mode, which page, the mode's looks and forms (tv: its channels, and the
    // shape of its screen), and the scenes
    void top (float x, float y0, float w)
    {
        auto* self = &v;
        const int style = S().style;
        const float sx = words ({ "ink", "liquid", "sand", "bloom", "kaleido", "lotus", "picture", "tv", "inkwell", "forest" }, x, y0 + 42.0f, 18.0f, nc(), style, 8.0f,
                                [self] (int i)
                                {
                                    // Mapping carries on into the new mode: a macro can gather faders from several modes
                                    self->settings.style = i;
                                    self->last = self->macLearn >= 0 ? "Mapping macro " + juce::String (self->macLearn + 1) + ": tap faders to add them, drag under one to set its range" : juce::String();
                                    self->edited = true;
                                    self->changed();
                                });
        words ({ "controls", "routing" }, x, y0 + 82.0f, 20.0f, nc(), v.page, 20.0f, [self] (int i) { self->page = i; self->last = {}; self->relayout(); }, false);
        const int looks = iconCount (style, 0), forms = iconCount (style, 1);
        const float yb = y0 - 10.0f, x1 = juce::jmax (x + 420.0f, sx + 16.0f);
        // Every mode keeps room for the six macros between the pictures and the scenes (tv: after its screen shape)
        const float screenRoom = style == tvStyle ? 150.0f : 0.0f;
        float bw = juce::jmin (112.0f, (w - 520.0f) / ((float) (looks + forms) + 2.2f));
        bw = juce::jlimit (50.0f, 112.0f, juce::jmin (bw, (x + w - 356.0f - 300.0f - screenRoom - x1 - 70.0f) / (float) juce::jmax (1, looks + forms)));
        const float x2 = x1 + (float) looks * bw + 40.0f, x3 = x2 + (float) forms * bw + 44.0f, xm = x3 + screenRoom - 14.0f;
        heading ("look", x1, yb + 28.0f);
        iconRow (0, x1, yb + 66.0f, bw, nc());
        heading (style == bloom ? "kind" : style == sand ? "plate" : style == kaleido ? "mirrors" : style == lotus ? "petals" : style == pictureStyle ? "the shape" : style == tvStyle ? "channel" : style == inkwell ? "the ink" : "form", x2, yb + 28.0f);
        iconRow (1, x2, yb + 66.0f, bw, nc());
        macros (xm, yb, x + w - 356.0f - xm);
        if (style == tvStyle)
        {
            heading ("screen", x3, yb + 28.0f);
            picRow (C::vaspect, x3, y0 + 52.0f, 52.0f, { "wide", "4:3" });
        }
        // What was last touched, and its value: it changes with every drag anywhere, so it is drawn with the moving parts
        const float ly = y0 + 106.0f;
        dyn ({ x, ly - 12.0f, 400.0f, 16.0f }, [self, x, ly] (juce::Graphics& gg) { if (self->last.isNotEmpty()) Neon::label (gg, self->last, x, ly, Neon::Align::left, juce::Colour (0xffb8bac0), 11.5f); });
        sceneLamps (x + w - 340.0f, y0 - 10.0f, 340.0f);
    }

    // Routing page: what the music is doing (low, mid, high) and how hard the picture follows it
    void follow (float x, float y0, float w)
    {
        auto* r = &v.readout;
        const bool rainbowOn = Theme::get().isRainbow();
        const auto col = rainbowOn ? juce::Colour (0xffbfeaff) : Theme::get().themeColour();
        heading ("music follow", x, y0 + 28.0f);
        float y = y0 + 62.0f;
        static const char* const rows[] = { "low", "mid", "high" };
        for (int i = 0; i < 3; ++i) word (rows[i], x, y + (float) i * 26.0f + 5.0f, 15.0f, col, false);
        dyn ({ x + 46.0f, y - 6.0f, w - 44.0f, 64.0f }, [=] (juce::Graphics& gg)
        {
            const int n = 14;
            const float x0 = x + 52.0f, gap = (w - 60.0f) / (float) (n - 1);
            for (int i = 0; i < 3; ++i)
            {
                const float level = r->band[(size_t) i].load();
                const auto c = rainbowOn ? Theme::get().pal (i) : col;
                for (int j = 0; j < n; ++j)
                    Neon::bulb (gg, x0 + (float) j * gap, y + (float) i * 26.0f, c, juce::jlimit (0.0f, 1.0f, level * (float) n - (float) j) * 0.95f, 3.6f);
            }
        });
        y += 3.0f * 26.0f + 10.0f;
        const float th = 84.0f, ty = y + 22.0f, gp = juce::jmin (64.0f, (w - 120.0f) / 4.0f + 8.0f);
        vtube (F::pulse, x + 18.0f, ty, th, nc(), [r] { return r->reaction[dPulse].load(); });
        vtube (F::flash, x + 18.0f + gp, ty, th, nc(), [r] { return r->reaction[dFlash].load(); });
        vtube (F::stir, x + 18.0f + gp * 2.0f, ty, th, nc(), [r] { return r->reaction[dStir].load() * 0.6f; });
        vtube (F::react, x + 18.0f + gp * 3.0f, ty, th, nc(), [r] { return r->signal[sLevel].load(); }, "gain");
        wheel (F::speed, x + w - 46.0f, ty + th * 0.46f, 38.0f, nc(), [r] { return r->flow.load() * 1.3f; });
    }

    // TV: what the signal has been through on its way to the tube
    void signalCard (float x, float y0, float w)
    {
        // Grouped by where each fault happens, in the order the signal meets them
        static const int tape[] = { F::vage, F::vclog, F::vshut }, air[] = { F::vsig, F::vhum }, set[] = { F::vchroma, F::vlock, F::vpull, F::vclock };
        static const Shape airKind[] = { jag, wave }, setKind[] = { plain, wave, rings, rainbow };
        heading ("signal", x, y0 + 28.0f);
        const float y = y0 + 62.0f, hw = (w - 28.0f) / 2.0f, x2 = x + hw + 28.0f;
        stage ("on the tape", x, y - 4.0f);
        for (int i = 0; i < 3; ++i) gfader (tape[i], x, y + 30.0f + (float) i * 42.0f, hw, nc(), jag);
        stage ("in the air", x, y + 140.0f);
        for (int i = 0; i < 2; ++i) gfader (air[i], x, y + 174.0f + (float) i * 42.0f, hw, nc(), airKind[i]);
        stage ("in the set", x2, y - 4.0f);
        for (int i = 0; i < 4; ++i) gfader (set[i], x2, y + 30.0f + (float) i * 42.0f, hw, setKind[i] == rainbow ? juce::Colour() : nc(), setKind[i]);
        cap ("clog, colour lock and shuttle", x2, y + 30.0f + 4.0f * 42.0f - 12.0f);
        cap ("are set off or cleared by hits", x2, y + 30.0f + 4.0f * 42.0f + 2.0f);
    }

    // Eight lamps that each keep a whole look
    void sceneLamps (float x, float y, float w)
    {
        auto* self = &v;
        heading ("scenes", x, y + 28.0f);
        const auto sc = nc();
        const float sw = word ("store", x + w, y + 30.0f, 17.0f, sc, v.storing, Neon::Align::right);
        ui ({ x + w - sw - 6.0f, y + 10.0f, sw + 12.0f, 28.0f }, [self]
        {
            self->storing = ! self->storing;
            self->last = self->storing ? "pick a lamp to store this look" : juce::String();
            self->pieces[cTop].dirty = true;
            self->repaint();
        });
        const float gap = juce::jmin (46.0f, (w - 20.0f) / 7.0f);
        for (int i = 0; i < 8; ++i)
        {
            const float bx = x + 12.0f + (float) i * gap, by = y + 66.0f;
            const bool has = v.scenes[(size_t) i].has_value();
            Neon::bulb (g, bx, by, sc, v.scene == i && has ? 1.0f : has ? 0.45f : 0.0f, 8.0f);
            small (juce::String (i + 1), bx, by + 24.0f, has ? juce::Colour (0xffb8bac0) : dim, Neon::Align::centre, 10.5f);
            ui ({ bx - gap * 0.5f, by - 16.0f, gap, 46.0f }, [self, i] { self->sceneClicked (i); });
        }
        small (v.storing ? "Now pick a lamp to keep this look in." : "Click store, then a lamp, to keep a look. Click a lit lamp to bring it back.", x, y + 112.0f, dim);
    }

    //==========================================================================
    // Routing

    // A strip of recent hits or levels with a line you drag: only what reaches the line gets through.
    // which: 0 loudest lows, 1 transients, 2 low, 3 mid, 4 high
    // An upright bar with round ends, for the parts that move. Its body is a plain rectangle, which costs one
    // quad, and its two ends join `caps`, filled once for all the bars: a whole bar as a shape is cut into rows.
    static void pill (juce::Graphics& gg, juce::Path& caps, float x, float y, float w, float h)
    {
        if (h > w)
        {
            gg.fillRect (x, y + w * 0.5f, w, h - w);
            caps.addEllipse (x, y + h - w, w, w);
        }
        caps.addEllipse (x, y, w, w);
    }

    void gateStrip (int which, float x, float y, float w, float h, juce::Colour c)
    {
        static const int keys[] = { F::gate, F::tgate, F::lgate, F::mgate, F::hgate };
        static const char* const names[] = { "loudest lows", "transients", "low", "mid", "high" };
        static const char* const notes[] = { "low hits", "every sharp hit", "level", "level", "level" };
        const int key = keys[which];
        const float val = S().v[(size_t) key];
        const float lw = word (names[which], x, y - 8.0f, 16.0f, c, true);
        small (notes[which], x + lw + 12.0f, y - 9.0f, dim);
        valTxt (key, x + w, y - 9.0f);
        glassBox ({ x, y, w, h }, 8.0f, juce::Colour (0x8008080a));
        const float ly = y + h - 4.0f - (h - 8.0f) * val;
        tube ({ { x + 4.0f, ly }, { x + w - 4.0f, ly } }, c, 0.5f);
        Neon::bulb (g, x + w - 8.0f, ly, c, 1.0f, 5.0f);
        hit ({ x, y - 8.0f, w, h + 16.0f }, [set = setter (key), y, h] (float, float py) { set ((y + h - 4.0f - py) / (h - 8.0f)); }, {}, resetOf (key));
        dyn ({ x + 2.0f, y + 2.0f, w - 4.0f, h - 4.0f }, [=, r = &v.readout] (juce::Graphics& gg)
        {
            const double now = r->clock.load();
            const auto lit = c.interpolatedWith (juce::Colours::white, 0.45f);
            const float base = y + h - 4.0f, span = w - 24.0f;
            const juce::SpinLock::ScopedLockType lock (r->lock);
            if (which < 2)
            {
                juce::Path over, under;         // the round ends of every bar of one colour, as a single shape
                const auto* list = which == 0 ? r->kicks.data() : r->sharps.data();
                const int count = which == 0 ? r->numKicks : r->numSharps;
                for (int i = 0; i < count; ++i)
                {
                    const float age = (float) (now - list[i].time);
                    if (age > 5.0f) continue;
                    const float bx = x + w - 14.0f - age / 5.0f * span, bh = juce::jmax (3.0f, (h - 8.0f) * list[i].rel);
                    const bool counts = list[i].rel >= val - 0.001f;
                    gg.setColour (counts ? lit : juce::Colour (0xff55585f));
                    pill (gg, counts ? over : under, bx - 1.5f, base - bh, 3.0f, bh);
                }
                gg.setColour (juce::Colour (0xff55585f));
                gg.fillPath (under);
                gg.setColour (lit);
                gg.fillPath (over);
            }
            else
            {
                // Plain rectangles one at a time: each is a single quad, where a list of them is cut into rows
                for (int i = 0; i < r->numLevels; ++i)
                {
                    const auto& q = r->levels[(size_t) i];
                    const float age = (float) (now - q.time), lv = q.v[which - 2];
                    if (age > 5.0f) continue;
                    const float bx = x + w - 14.0f - age / 5.0f * span, bh = juce::jmax (1.0f, (h - 8.0f) * juce::jmin (1.0f, lv));
                    gg.setColour (lv >= val ? lit : juce::Colour (0xff4a4d55));
                    gg.fillRect (bx - 1.0f, base - bh, 2.0f, bh);
                }
            }
        });
    }

    void gates (float x, float y, float w)
    {
        heading ("what counts", x, y + 28.0f, "drag a line up to let only the bigger ones through");
        for (int i = 0; i < 5; ++i) gateStrip (i, x, y + 70.0f + (float) i * 76.0f, w, 42.0f, nc());
    }

    // Listening bands: the live spectrum, with a tube for low, mid and high whose ends you drag
    void bands (float x, float y, float w)
    {
        auto* self = &v;
        heading ("listening bands", x, y + 28.0f);
        const float sx = x + 50.0f, sw = w - 58.0f, sy = y + 46.0f, sh = 112.0f;
        const std::array<juce::Colour, 3> bc { nc(), nc(), nc() };
        glassBox ({ sx - 8.0f, sy, sw + 16.0f, sh }, 8.0f, juce::Colour (0x8008080a));
        static const std::pair<float, const char*> ticks[] = { { 50.0f, "50" }, { 100.0f, "100" }, { 200.0f, "200" }, { 500.0f, "500" }, { 1000.0f, "1k" }, { 2000.0f, "2k" }, { 5000.0f, "5k" }, { 10000.0f, "10k" } };
        for (auto& t : ticks) small (t.second, sx + sw * hzToT (t.first), sy + sh + 14.0f, dim, Neon::Align::centre);
        dyn ({ sx - 6.0f, sy + 2.0f, sw + 12.0f, sh - 4.0f }, [=, range = S().bandHz] (juce::Graphics& gg)
        {
            const int n = VisListener::spectrumBars;
            const float bar = juce::jmax (2.0f, sw / (float) n - 3.0f);
            std::array<juce::Path, 4> bars;         // the bars' round ends, one shape a colour: outside every band, then low, mid and high
            const std::array<juce::Colour, 4> colours { juce::Colour (0xff4a4d55), bc[0].interpolatedWith (juce::Colours::white, 0.3f),
                                                        bc[1].interpolatedWith (juce::Colours::white, 0.3f), bc[2].interpolatedWith (juce::Colours::white, 0.3f) };
            for (int i = 0; i < n; ++i)
            {
                const float fc = tToHz (((float) i + 0.5f) / (float) n);
                auto& shown = self->spectrumShown[(size_t) i];
                shown = juce::jmax (self->ctx.engine.visListener.spectrum[(size_t) i].load (std::memory_order_relaxed), shown * 0.86f);
                size_t in = 0;
                for (size_t k = 0; k < 3; ++k)
                    if (fc >= range[k][0] && fc <= range[k][1]) in = k + 1;
                const float bx = sx + sw * ((float) i + 0.5f) / (float) n, bh = juce::jmax (bar, shown * (sh - 16.0f));
                gg.setColour (colours[in]);
                pill (gg, bars[in], bx - bar * 0.5f, sy + sh - 6.0f - bh, bar, bh);
            }
            for (size_t k = 0; k < bars.size(); ++k)
            {
                gg.setColour (colours[k]);
                gg.fillPath (bars[k]);
            }
        });
        static const char* const names[] = { "low", "mid", "high" };
        for (int k = 0; k < 3; ++k)
        {
            const float yy = sy + sh + 50.0f + (float) k * 42.0f;
            const auto cl = bc[(size_t) k];
            const float a = S().bandHz[(size_t) k][0], b = S().bandHz[(size_t) k][1], ta = hzToT (a), tb = hzToT (b), xa = sx + sw * ta, xb = sx + sw * tb;
            word (names[k], x, yy + 5.0f, 16.0f, cl, true);
            tube ({ { sx, yy }, { sx + sw, yy } }, cl, 0.6f, true);
            tube ({ { xa, yy }, { xb, yy } }, cl);
            Neon::bulb (g, xa, yy, cl, 1.0f, 5.5f);
            Neon::bulb (g, xb, yy, cl, 1.0f, 5.5f);
            small (hzText (a) + " to " + hzText (b), sx + sw, yy - 13.0f, dim, Neon::Align::right);
            auto moved = [self, k]
            {
                const auto& o = self->settings.bandHz[(size_t) k];
                self->last = juce::String (names[k]) + " listens to " + hzText (o[0]) + " to " + hzText (o[1]);
                self->edited = true;
                self->changed();
            };
            hit ({ xa - 12.0f, yy - 14.0f, 24.0f, 28.0f }, [self, k, sx, sw, moved] (float px, float)
            {
                auto& o = self->settings.bandHz[(size_t) k];
                o[0] = juce::jlimit (Settings::lowestHz, o[1] / 1.25f, tToHz ((px - sx) / sw));
                moved();
            });
            hit ({ xb - 12.0f, yy - 14.0f, 24.0f, 28.0f }, [self, k, sx, sw, moved] (float px, float)
            {
                auto& o = self->settings.bandHz[(size_t) k];
                o[1] = juce::jlimit (o[0] * 1.25f, Settings::highestHz, tToHz ((px - sx) / sw));
                moved();
            });
            // The middle slides the whole band, keeping its width
            if (xb - xa > 24.0f)
                hit ({ xa + 12.0f, yy - 14.0f, xb - xa - 24.0f, 28.0f }, [self, k, sx, sw, ta, tb, moved, grab = std::optional<float>()] (float px, float) mutable
                {
                    const float t = (px - sx) / sw;
                    if (! grab.has_value()) grab = ta - t;
                    const float t0 = juce::jlimit (0.0f, 1.0f - (tb - ta), t + *grab);
                    self->settings.bandHz[(size_t) k] = { tToHz (t0), tToHz (t0 + tb - ta) };
                    moved();
                });
        }
        small ("Drag the ends of a tube to set what that band listens to,", x, sy + sh + 50.0f + 3.0f * 42.0f - 10.0f, dim);
        small ("or the middle to slide it.", x, sy + sh + 50.0f + 3.0f * 42.0f + 5.0f, dim);
        sfader (F::nudge, x, y + 418.0f, w, nc(), plain, "sync nudge");
    }

    // The matrix: sounds down the side, reactions along the top, a socket where they meet
    void matrix (float x, float y, float w)
    {
        auto* self = &v;
        auto* r = &v.readout;
        heading ("routing", x, y + 28.0f);
        const auto rc = nc();
        const float rw = word ("reset wiring", x + w, y + 30.0f, 15.0f, rc, false, Neon::Align::right);
        ui ({ x + w - rw - 6.0f, y + 12.0f, rw + 12.0f, 26.0f }, [self]
        {
            Settings defaults;
            self->settings.resetWiring();
            self->settings.resetBands();
            for (int k : { F::gate, F::tgate, F::lgate, F::mgate, F::hgate, F::nudge }) self->settings.v[(size_t) k] = defaults.v[(size_t) k];
            self->last = "wiring reset";
            self->edited = true;
            self->changed();
        });

        std::array<juce::Colour, numSources> sc;
        for (auto& c : sc) c = nc();
        const auto dc = Theme::get().isRainbow() ? juce::Colour (0xffd8dae0) : Theme::get().themeColour();
        const float lx = x + 124.0f, cw = (w - 124.0f) / (float) numDests, rh = 34.5f, ty = y + 70.0f;
        for (int d = 0; d < numDests; ++d)
        {
            const float cx = lx + cw * ((float) d + 0.5f);
            word (destNames[d], cx, ty, 17.0f, dc, true, Neon::Align::centre);
            dyn ({ cx - 5.0f, ty + 8.0f, 10.0f, 10.0f }, [=] (juce::Graphics& gg) { Neon::bulb (gg, cx, ty + 13.0f, dc, 0.1f + 0.75f * juce::jmin (1.0f, r->reaction[(size_t) d].load()), 3.0f); });
        }
        for (int s = 0; s < numSources; ++s)
        {
            const float yy = ty + 46.0f + (float) s * rh;
            const auto col = sc[(size_t) s];
            word (sourceNames[s], lx - 24.0f, yy + 5.0f, 15.0f, col, true, Neon::Align::right);
            dyn ({ lx - 16.0f, yy - 5.0f, 10.0f, 10.0f }, [=] (juce::Graphics& gg) { Neon::bulb (gg, lx - 11.0f, yy, col, 0.12f + 0.9f * juce::jmin (1.0f, r->signal[(size_t) s].load()), 3.4f); });
            g.setColour (juce::Colours::white.withAlpha (0.045f));
            g.drawLine (lx, yy, x + w, yy, 1.0f);
            for (int d = 0; d < numDests; ++d)
            {
                const float cx = lx + cw * ((float) d + 0.5f), a = S().route[(size_t) s][(size_t) d];
                g.setColour (juce::Colour (0xff101012));
                g.fillEllipse (cx - 10.0f, yy - 10.0f, 20.0f, 20.0f);
                g.setColour (juce::Colour (a > 0.0f ? 0xff55585f : 0xff3a3c42));
                g.drawEllipse (cx - 10.0f, yy - 10.0f, 20.0f, 20.0f, 1.2f);
                if (a > 0.0f)
                {
                    // The ring round the socket is the strength; the lamp inside flickers with the sound
                    Line p;
                    const int n = juce::jmax (2, juce::roundToInt (40.0f * a));
                    for (int q = 0; q <= n; ++q)
                    {
                        const float an = -juce::MathConstants<float>::halfPi + a * juce::MathConstants<float>::twoPi * (float) q / (float) n;
                        p.push_back ({ cx + std::cos (an) * 14.5f, yy + std::sin (an) * 14.5f });
                    }
                    tube (p, col, 0.6f);
                    const float lamp = 3.0f + a * 3.5f;
                    Neon::bulb (g, cx, yy, col, 0.3f + a * 0.5f, lamp);
                    dyn ({ cx - lamp - 1.0f, yy - lamp - 1.0f, lamp * 2.0f + 2.0f, lamp * 2.0f + 2.0f }, [=] (juce::Graphics& gg)
                    {
                        const float lv = juce::jmin (1.0f, r->signal[(size_t) s].load()) * a;
                        if (lv > 0.3f + a * 0.5f) Neon::bulb (gg, cx, yy, col, lv, lamp);
                    });
                }
                // Click an empty socket to plug it in, drag up or down for strength, click a lit one to unplug
                auto say = [self, s, d]
                {
                    const float now = self->settings.route[(size_t) s][(size_t) d];
                    self->last = sourceNames[s] + " to " + destNames[d] + (now > 0.0f ? "  " + juce::String (juce::roundToInt (now * 100.0f)) + "%" : juce::String ("  unplugged"));
                    self->edited = true;
                    self->changed();
                };
                hit ({ cx - cw * 0.5f, yy - rh * 0.5f, cw, rh },
                     [self, s, d, say] (float, float py)
                     {
                         auto& c = self->cell;
                         if (! c.started) { c.started = true; c.y = py; return; }
                         if (std::abs (c.y - py) > 3.0f) c.moved = true;
                         if (! c.moved) return;
                         const float to = juce::jlimit (0.0f, 1.0f, c.from + (c.y - py) / 70.0f);
                         self->settings.route[(size_t) s][(size_t) d] = to < 0.02f ? 0.0f : to;
                         say();
                     },
                     [self, s, d, say]
                     {
                         float& now = self->settings.route[(size_t) s][(size_t) d];
                         self->cell = { now > 0.0f ? now : 1.0f, 0.0f, now > 0.0f, false, false };
                         if (now <= 0.0f) { now = 1.0f; say(); }
                     },
                     {},
                     [self, s, d, say]
                     {
                         if (self->cell.was && ! self->cell.moved) { self->settings.route[(size_t) s][(size_t) d] = 0.0f; say(); }
                     });
            }
        }
        small ("Click a socket to plug a sound into a reaction. Drag up or down on it for strength. Click a lit one to unplug.", x, ty + 46.0f + (float) numSources * rh, dim);
    }

    //==========================================================================
    // One card: its glass, then its contents in their own coordinates (392 wide less the margins)
    void drawCard()
    {
        const auto box = piece.box;
        const float K = cardScale (box, piece.designWidth, piece.designHeight), w = juce::jmin (box.getWidth() / K - 32.0f, piece.designWidth > panelWidth ? 640.0f : cardSpread[card]);
        const float ox = box.getX() + (box.getWidth() - (w + 32.0f) * K) * 0.5f + 16.0f * K;
        const float oy = box.getY() + juce::jmin ((box.getHeight() - piece.designHeight * K) * 0.5f, box.getHeight() * 0.06f);
        setPlace ({});
        g.setColour (juce::Colour (0xc20d0d0f));
        g.fillRoundedRectangle (box, 14.0f);
        g.setColour (juce::Colour (0xff34363c));
        g.drawRoundedRectangle (box.reduced (0.5f), 14.0f, 1.0f);
        {
            juce::Graphics::ScopedSaveState state (g);
            g.reduceClipRegion (box.getSmallestIntegerContainer());
            const auto t = juce::AffineTransform::scale (K).translated (ox, oy);
            g.addTransform (t);
            setPlace (t);
            if (S().style == inkwell && v.page == 0 && inkwellCard (w)) {}
            else if (S().style == forest && v.page == 0 && forestCard (w)) {}
            else switch (card)
            {
                case cTop:     top (0.0f, 0.0f, w); break;
                case cFollow:  follow (0.0f, 0.0f, w); break;
                case cSignal:  signalCard (0.0f, 0.0f, w); break;
                case cHits:    hitsCard (0.0f, 0.0f, w); break;
                case cShape:   section (0, 0.0f, 0.0f, w); break;
                case cColour:  section (1, 0.0f, 0.0f, w); break;
                case cMotion:  section (2, 0.0f, 0.0f, w); break;
                case cTrails:  section (3, 0.0f, 0.0f, w); break;
                case cSpecial: special (0.0f, 0.0f, w); break;
                case cBands:   bands (0.0f, 0.0f, w); break;
                case cGates:   gates (0.0f, 0.0f, w); break;
                case cRoute:   matrix (0.0f, 0.0f, w); break;
                default: break;
            }
        }
        setPlace ({});
        block (box);
    }

    //==========================================================================
    // Forest: where and what beside the screen, then six cards of faders, on two pages
    static std::vector<Line> forestIcon (int row, int i)
    {
        using P = juce::Point<float>;
        auto arc = [] (float cx, float cy, float rx, float ry, float a0, float a1, int n = 14) { Line p; for (int j = 0; j <= n; ++j) { const float a = a0 + (a1 - a0) * (float) j / (float) n; p.push_back ({ cx + std::cos (a) * rx, cy + std::sin (a) * ry }); } return p; };
        auto cap = [&] (float cx, float cy, float r, float stem) -> std::vector<Line> { Line c = arc (cx, cy, r, r * 0.8f, 3.1416f, 6.2832f); c.push_back ({ cx - r, cy }); return { c, { P (cx - r * 0.16f, cy), P (cx - r * 0.2f, cy + stem) }, { P (cx + r * 0.16f, cy), P (cx + r * 0.2f, cy + stem) } }; };
        auto add = [] (std::vector<Line>& to, std::vector<Line> more) { for (auto& l : more) to.push_back (std::move (l)); };
        std::vector<Line> out;
        if (row == 0) switch (i)
        {
            case 0: { Line m = arc (0, 0, 13, 13, 0.9f, 5.4f, 18); Line in = arc (5.5f, 0, 10, 10, 4.45f, 1.85f, 14); m.insert (m.end(), in.begin(), in.end()); out.push_back (m); break; }           // night: a crescent moon
            case 1: for (int k = 0; k < 3; ++k) { const float x = k == 0 ? -6.0f : k == 1 ? 8.0f : 2.0f, y = k == 0 ? -4.0f : k == 1 ? -9.0f : 8.0f, r = k == 0 ? 8.0f : 4.5f;                             // fairy: sparkles
                        out.push_back ({ P (x, y - r), P (x + r * 0.22f, y - r * 0.22f), P (x + r, y), P (x + r * 0.22f, y + r * 0.22f), P (x, y + r), P (x - r * 0.22f, y + r * 0.22f), P (x - r, y), P (x - r * 0.22f, y - r * 0.22f), P (x, y - r) }); } break;
            case 2: out.push_back (arc (0, 4, 10, 10, 3.1416f, 6.2832f)); out.push_back ({ P (-16, 4), P (16, 4) }); out.push_back ({ P (-10, 10), P (10, 10) }); out.push_back ({ P (-5, 15), P (5, 15) }); break;   // dusk: the sun going down
            case 3: out.push_back (Neon::roundRect (-15.0f, -4.0f, 30.0f, 8.0f, 4.0f)); for (int k = -1; k <= 1; ++k) out.push_back ({ P ((float) k * 9.0f, 8.0f), P ((float) k * 11.0f, 15.0f) }); break;          // blacklight: a tube lamp
            default: add (out, cap (0, 0, 13, 13)); out.push_back (arc (0, 0, 17, 14, 3.3f, 6.1f)); break;                                                                                               // neon: a cap traced twice
        }
        else switch (i)
        {
            case 0: add (out, cap (-7, 2, 9, 11)); out.push_back ({ P (8, 13), P (8, -3) }); out.push_back (arc (8, -7, 7, 7, 0.0f, 6.2832f)); break;                            // grove: a mushroom and a tree
            case 1: for (int k = -1; k <= 1; ++k) { out.push_back ({ P ((float) k * 10.0f - 2.0f, 14.0f), P ((float) k * 10.0f - 1.0f, -14.0f) }); out.push_back ({ P ((float) k * 10.0f + 2.0f, 14.0f), P ((float) k * 10.0f + 1.0f, -14.0f) }); } break;   // woods: trunks
            case 2: for (int k = -2; k <= 2; ++k) out.push_back ({ P ((float) k * 6.0f, 13.0f), P ((float) k * 7.0f + 2.0f, 13.0f - (k % 2 == 0 ? 12.0f : 8.0f)) }); out.push_back (arc (2, -9, 4, 4, 0.0f, 6.2832f, 10)); break;   // meadow: grass and a flower
            case 3: add (out, cap (0, -2, 16, 16)); add (out, cap (-11, 9, 4, 5)); break;                                                                                        // giants: one huge cap
            case 4: for (int k = 0; k < 2; ++k) { Line w; for (int j = 0; j <= 16; ++j) w.push_back ({ -15.0f + (float) j * 1.9f, 6.0f + (float) k * 7.0f + std::sin ((float) j * 0.8f) * 1.8f }); out.push_back (w); }   // marsh: water and reeds
                     out.push_back ({ P (-4, 4), P (-5, -12) }); out.push_back ({ P (5, 4), P (7, -8) }); break;
            default: { Line a = arc (0, 14, 13, 24, 3.1416f, 6.2832f, 16); out.push_back (a); out.push_back (arc (0, 14, 8, 17, 3.1416f, 6.2832f, 14)); add (out, cap (0, 9, 4.5f, 5));      // enchanted: a gate arch, a little cap in it and a sparkle above
                       const float sx = 11.0f, sy2 = -12.0f, r = 4.0f; out.push_back ({ P (sx, sy2 - r), P (sx + r * 0.22f, sy2 - r * 0.22f), P (sx + r, sy2), P (sx + r * 0.22f, sy2 + r * 0.22f), P (sx, sy2 + r), P (sx - r * 0.22f, sy2 + r * 0.22f), P (sx - r, sy2), P (sx - r * 0.22f, sy2 - r * 0.22f), P (sx, sy2 - r) }); break; }
        }
        return out;
    }
    static const char* forestShort (int key)
    {
        switch (key)
        {
            case F::f_litter: return "Twigs and litter";
            case F::f_dew:    return "Dew";
            case F::f_walk:   return "Boardwalks";
            case F::f_life:   return "Frogs and bats";
            case F::f_ptheme: return "Place colours";
            case F::f_fish:   return "Glowing fish";
            case F::f_fire:   return "Water fireflies";
            case F::f_mounds: return "Mounds";
            case F::f_tmush:  return "On trees";
            case F::f_mloud:  return "Loud walks faster";
            case F::f_mlunge: return "Hits push on";
            case F::f_mhit:   return "Hits send a wave";
            case F::f_mheight: return "Cap height";
            case F::f_size:   return "Cap size";
            case F::f_theight: return "Tree height";
            case F::f_logs:   return "Logs, stumps";
            case F::f_vinecol: return "Vine colour";
            case F::f_wmist:  return "Water mist";
            case F::f_cmist:  return "Cloud mist";
            case F::f_fglow:  return "Mist glow";
            default:          return nullptr;
        }
    }
    // Every fader of one of the forest's groups, two across. Gives the y under the last row.
    float fFaders (const char* group, float x, float y, float w)
    {
        const float hw = (w - 16.0f) / 2.0f;
        int n = 0;
        for (int i = 0; i < Forest::K::count; ++i)
            if (std::strcmp (Forest::faderCard (i), group) == 0)
            {
                const int key = F::f_gill + i;
                if (key >= F::f_capw0 && key <= F::f_capw0 + 7) continue;      // the cap mixer's pictures hold these
                const char* shortName = forestShort (key);
                gfader (key, x + (float) (n % 2) * (hw + 16.0f), y + (float) (n / 2) * 40.0f, hw, key == F::f_hue ? juce::Colour() : nc(), key == F::f_hue ? rainbow : plain, shortName != nullptr ? juce::String (shortName) : juce::String());
                ++n;
            }
        return y + (float) ((n + 1) / 2) * 40.0f;
    }
    // A named row of words for one of the forest's choices; the words go on to more lines when the row is full.
    // values, when given, are what each word sets the choice to. Gives the y of the next row.
    float fWords (const juce::String& title, int key, const juce::StringArray& options, float x, float y, float w, juce::Colour c, std::vector<int> values = {}, float size = 14.5f)
    {
        float cx = x;
        if (title.isNotEmpty()) cx += word (title, x, y, 13.5f, c, false) + 10.0f;
        const float x0 = cx;
        const int now = S().w[(size_t) key];
        for (int i = 0; i < options.size(); ++i)
        {
            const int value = values.empty() ? i : values[(size_t) i];
            const float tw = Neon::textWidth (options[i], size);
            if (cx + tw > x + w && cx > x0) { cx = x0; y += size * 1.45f; }
            word (options[i], cx, y, size, c, now == value);
            hit ({ cx - 4.0f, y - size, tw + 8.0f, size * 1.3f }, {}, [this_ = &v, key, value] { this_->settings.w[(size_t) key] = value; this_->edited = true; this_->changed(); });
            cx += tw + 9.0f;
        }
        return y + size * 1.45f + 7.0f;
    }
    // A small drawing for each option of one of the forest's choices, round (x, y)
    static Neon::Lines forestPicture (int key, int i, float x, float y)
    {
        using P = juce::Point<float>;
        Neon::Lines out;
        auto L = [&] (std::initializer_list<P> pts) { Line l; for (auto q : pts) l.push_back ({ x + q.x, y + q.y }); out.push_back (std::move (l)); };
        auto arc = [&] (float cx, float cy, float rx, float ry, float a0, float a1, int n = 12) { Line l; for (int j = 0; j <= n; ++j) { const float a = a0 + (a1 - a0) * (float) j / (float) n; l.push_back ({ x + cx + std::cos (a) * rx, y + cy + std::sin (a) * ry }); } out.push_back (std::move (l)); };
        auto stem = [&] (float cx, float top, float w2 = 1.5f) { L ({ { cx - w2, top }, { cx - w2, 9.0f } }); L ({ { cx + w2, top }, { cx + w2, 9.0f } }); };
        auto dome = [&] (float cx, float base, float r, float h) { arc (cx, base, r, h, 3.1416f, 6.2832f); L ({ { cx - r, base }, { cx + r, base } }); };
        auto pine = [&] (float cx, float s) { L ({ { cx, 10.0f }, { cx, -11.0f * s } }); for (int k = 0; k < 3; ++k) { const float yy = (-5.0f + (float) k * 5.5f) * s + (1.0f - s) * 6.0f, ww = (4.0f + (float) k * 2.0f) * s; L ({ { cx - ww, yy }, { cx, yy - 5.0f * s }, { cx + ww, yy } }); } };
        auto round = [&] (float cx, float cy, float r) { Line l; for (int j = 0; j <= 20; ++j) { const float a = (float) j / 20.0f * 6.2832f, rr = r * (1.0f + 0.14f * std::sin (a * 5.0f + cx)); l.push_back ({ x + cx + std::cos (a) * rr, y + cy + std::sin (a) * rr * 0.85f }); } out.push_back (std::move (l)); };
        if (key == C::fcap) switch (i)
        {
            case 0: dome (-6.0f, 2.0f, 5.5f, 5.0f); stem (-6.0f, 2.0f, 1.0f); L ({ { 1.5f, 4.0f }, { 6.5f, -6.0f }, { 11.5f, 4.0f }, { 1.5f, 4.0f } }); stem (6.5f, 4.0f, 1.0f); break;
            case 1: dome (0.0f, 0.0f, 9.0f, 9.0f); stem (0.0f, 0.0f); break;
            case 2: dome (0.0f, -1.0f, 11.5f, 3.5f); stem (0.0f, -1.0f); break;
            case 3: L ({ { -8.0f, 1.0f }, { 0.0f, -10.0f }, { 8.0f, 1.0f }, { -8.0f, 1.0f } }); stem (0.0f, 1.0f); break;
            case 4: dome (0.0f, -4.0f, 12.0f, 3.5f); arc (0.0f, -7.2f, 2.6f, 2.2f, 3.1416f, 6.2832f, 6); stem (0.0f, -4.0f, 1.0f); break;
            case 5: L ({ { -9.0f, -8.0f }, { -1.5f, 2.0f } }); L ({ { 9.0f, -8.0f }, { 1.5f, 2.0f } }); arc (0.0f, -8.0f, 9.0f, 2.2f, 0.0f, 6.2832f, 16); stem (0.0f, 2.0f); break;
            case 6: L ({ { -7.0f, 2.0f }, { -6.2f, -3.0f }, { -3.5f, -8.0f }, { 0.0f, -10.0f }, { 3.5f, -8.0f }, { 6.2f, -3.0f }, { 7.0f, 2.0f }, { -7.0f, 2.0f } }); stem (0.0f, 2.0f); break;
            case 7: arc (0.0f, -1.5f, 7.5f, 7.0f, 0.0f, 6.2832f, 20); stem (0.0f, 5.0f, 2.0f); break;
            default: arc (0.0f, -3.0f, 5.0f, 8.0f, 0.0f, 6.2832f, 18); for (float d : { -4.0f, 0.0f, 4.0f }) L ({ { -3.0f, -3.0f + d }, { -1.0f, -4.5f + d }, { 1.0f, -3.0f + d }, { 3.0f, -4.5f + d } }); stem (0.0f, 5.0f); break;
        }
        else if (key == C::ftree) switch (i)
        {
            case 0: pine (-6.0f, 1.0f); round (6.0f, -2.0f, 5.5f); L ({ { 6.0f, 10.0f }, { 6.0f, 3.0f } }); break;
            case 1: L ({ { -3.0f, -10.0f }, { -3.6f, 4.0f }, { -7.5f, 10.0f } }); L ({ { 3.0f, -10.0f }, { 3.6f, 4.0f }, { 7.5f, 10.0f } }); L ({ { -1.0f, -4.0f }, { -0.6f, 5.0f } }); L ({ { 1.2f, -8.0f }, { 1.0f, 1.0f } }); break;
            case 2: L ({ { -1.0f, 10.0f }, { -1.0f, -2.0f } }); L ({ { 1.0f, 10.0f }, { 1.0f, -2.0f } }); for (float d : { -1.0f, 1.0f }) for (float k : { 0.45f, 1.0f }) { Line l; for (int j = 0; j <= 8; ++j) { const float t = (float) j / 8.0f; l.push_back ({ x + d * 12.0f * k * t, y - 2.0f - 9.0f * t * (1.0f - t) * 2.2f * (1.4f - k * 0.6f) + 7.0f * t * t * k }); } out.push_back (std::move (l)); } L ({ { 0.0f, -2.0f }, { 0.0f, -10.0f } }); break;
            case 3: pine (0.0f, 1.0f); break;
            case 4: round (0.0f, -3.0f, 8.0f); L ({ { 0.0f, 10.0f }, { 0.0f, 0.0f }, { -3.5f, -4.0f } }); L ({ { 0.0f, 1.0f }, { 3.5f, -3.0f } }); break;
            case 5: L ({ { -1.0f, 10.0f }, { -0.5f, -10.0f } }); L ({ { 1.0f, 10.0f }, { 0.5f, -10.0f } }); for (float yy : { 5.0f, 0.0f, -5.0f }) L ({ { -1.0f, yy }, { 0.6f, yy } }); for (float d : { -1.0f, 1.0f }) for (float k : { 0.5f, 1.0f }) { Line l; for (int j = 0; j <= 8; ++j) { const float t = (float) j / 8.0f; l.push_back ({ x + d * 9.0f * k * t, y - 8.0f - 4.0f * std::sin (t * 3.1416f) * k + 12.0f * t * t * k }); } out.push_back (std::move (l)); } break;
            case 6: L ({ { -3.0f, 10.0f }, { -2.2f, -6.0f }, { -1.0f, -10.0f }, { 0.5f, -5.5f }, { 2.0f, -8.0f }, { 3.0f, 10.0f } }); L ({ { -2.4f, -1.0f }, { -8.0f, -4.5f } }); L ({ { 2.6f, 2.0f }, { 7.5f, -1.0f } }); break;
            default: L ({ { -2.0f, 10.0f }, { -3.0f, 5.0f }, { -0.5f, 1.0f }, { -2.5f, -3.0f } }); L ({ { 2.0f, 10.0f }, { 1.0f, 5.0f }, { 3.5f, 1.0f }, { 1.5f, -3.0f } }); round (0.0f, -5.5f, 5.0f); arc (0.0f, -5.5f, 11.5f, 4.5f, 3.3f, 6.1f); break;
        }
        else if (key == C::fplace) switch (i)
        {
            case 0: { Line l; for (int j = 0; j <= 14; ++j) { const float t = (float) j / 14.0f; l.push_back ({ x - 11.0f + 22.0f * t, y + 5.0f * std::sin (t * 6.6f) }); } out.push_back (std::move (l)); for (float d : { -7.0f, 0.0f, 7.0f }) arc (d, -7.0f, 1.3f, 1.3f, 0.0f, 6.2832f, 8); break; }
            case 1: dome (-6.0f, 3.0f, 6.0f, 6.0f); stem (-6.0f, 3.0f, 1.0f); round (7.0f, -3.0f, 5.0f); L ({ { 7.0f, 9.0f }, { 7.0f, 2.0f } }); break;
            case 2: pine (-6.0f, 1.0f); pine (6.0f, 0.8f); break;
            case 3: L ({ { -12.0f, 8.0f }, { 12.0f, 8.0f } }); for (int k = -3; k <= 3; ++k) L ({ { (float) k * 3.4f, 8.0f }, { (float) k * 3.4f + ((k % 2) != 0 ? 1.5f : -1.2f), 8.0f - ((k % 2) != 0 ? 5.0f : 3.2f) } }); arc (6.0f, -5.0f, 3.2f, 3.2f, 0.0f, 6.2832f, 12); break;
            case 4: L ({ { -12.0f, -6.0f }, { -3.0f, 9.0f }, { 3.0f, 9.0f }, { 12.0f, -6.0f } }); for (float d : { -1.0f, 0.0f, 1.0f }) { Line l; for (int j = 0; j <= 6; ++j) { const float t = (float) j / 6.0f; l.push_back ({ x + d * 7.0f * t, y + 8.0f - 12.0f * t * (1.0f - 0.45f * t * std::abs (d)) }); } out.push_back (std::move (l)); } break;
            case 5: dome (0.0f, -1.0f, 12.0f, 9.0f); stem (0.0f, -1.0f, 2.2f); L ({ { 10.0f, 9.0f }, { 10.0f, 4.0f } }); arc (10.0f, 3.0f, 2.0f, 2.0f, 0.0f, 6.2832f, 8); break;
            case 6: arc (-5.0f, 8.0f, 7.0f, 9.0f, 3.1416f, 6.2832f); arc (6.5f, 8.0f, 5.0f, 5.5f, 3.1416f, 6.2832f, 8); L ({ { -12.5f, 8.0f }, { 12.0f, 8.0f } }); break;
            case 7: for (float d : { 3.0f, 8.0f }) { Line l; for (int j = 0; j <= 14; ++j) l.push_back ({ x - 12.0f + (float) j * 1.7f, y + d + std::sin ((float) j * 0.9f) * 1.4f }); out.push_back (std::move (l)); } for (float d : { -5.0f, 2.0f, 7.0f }) { L ({ { d, 2.0f }, { d + 0.6f, -9.0f } }); arc (d + 0.6f, -7.0f, 0.9f, 2.4f, 0.0f, 6.2832f, 8); } break;
            case 8: L ({ { -8.0f, 9.0f }, { -8.0f, -1.0f }, { 0.0f, -9.0f }, { 8.0f, -1.0f }, { 8.0f, 9.0f }, { -8.0f, 9.0f } }); L ({ { -10.5f, 1.2f }, { 0.0f, -9.0f }, { 10.5f, 1.2f } }); L ({ { -2.0f, 9.0f }, { -2.0f, 3.0f }, { 2.0f, 3.0f }, { 2.0f, 9.0f } }); break;
            case 9: arc (-3.0f, 6.0f, 8.5f, 2.6f, 0.0f, 6.2832f, 16); arc (5.0f, -1.0f, 6.0f, 2.0f, 0.0f, 6.2832f, 14); arc (-4.0f, -3.0f, 6.0f, 5.0f, 3.1416f, 6.2832f); break;
            case 10: arc (0.0f, 10.0f, 11.0f, 19.0f, 3.1416f, 6.2832f, 16); arc (0.0f, 10.0f, 7.0f, 13.0f, 3.1416f, 6.2832f, 14); L ({ { -3.0f, 10.0f }, { 0.0f, 2.0f }, { 3.0f, 10.0f } }); break;
            case 11: L ({ { -9.0f, 9.0f }, { -9.0f, -1.0f } }); L ({ { -4.0f, 9.0f }, { -4.0f, -1.0f } }); arc (0.5f, -1.0f, 4.5f, 7.0f, 3.1416f, 6.2832f, 10); arc (0.5f, -1.0f, 9.5f, 10.0f, 3.1416f, 5.3f, 10); L ({ { 5.0f, 9.0f }, { 5.0f, -1.0f } }); L ({ { 10.0f, 9.0f }, { 10.0f, 3.0f }, { 8.0f, 1.0f } }); break;      // ruins: a gate arch with one side fallen
            case 12: arc (0.0f, 9.0f, 11.0f, 17.0f, 3.1416f, 6.2832f, 16); arc (1.0f, 9.0f, 7.5f, 12.0f, 3.3f, 6.2832f, 12); arc (-1.5f, 9.0f, 9.0f, 14.5f, 3.1416f, 6.0f, 12); dome (0.0f, 6.0f, 3.5f, 3.0f); stem (0.0f, 6.0f, 0.7f); break;      // root tunnels: roots over the path, a little cap inside
            case 13: arc (0.0f, 5.0f, 12.0f, 4.5f, 0.0f, 6.2832f, 18); arc (0.0f, 5.5f, 6.0f, 2.0f, 0.0f, 6.2832f, 12); for (float d : { -5.0f, 0.5f, 6.0f }) { Line l; for (int j = 0; j <= 8; ++j) { const float t = (float) j / 8.0f; l.push_back ({ x + d + std::sin (t * 6.0f + d) * 1.6f, y - 1.0f - 10.0f * t }); } out.push_back (std::move (l)); } break;      // springs: a clear pool with steam rising
            case 15: round (0.0f, -3.0f, 6.5f); L ({ { 0.0f, 9.0f }, { 0.0f, 3.5f } }); for (float d : { -9.0f, -4.5f, 4.5f, 9.0f }) { L ({ { d, -9.0f }, { d, -9.0f + (d < 0.0f ? 5.0f : 7.0f) - std::abs (d) * 0.3f } }); arc (d, 6.0f, 1.2f, 1.2f, 0.0f, 6.2832f, 8); } break;      // light festival: a tree, lights hung beside it and set in the ground
            case 16: L ({ { -12.0f, 3.0f }, { 12.0f, -3.0f } }); L ({ { -12.0f, -1.5f }, { 12.0f, -7.5f } }); for (int k = 0; k < 6; ++k) { const float d = -10.0f + (float) k * 4.0f; L ({ { d, 3.0f - (d + 12.0f) * 0.25f }, { d, -1.5f - (d + 12.0f) * 0.25f } }); } for (float d : { -6.0f, 6.0f }) arc (d, 0.2f - (d + 12.0f) * 0.25f, 1.1f, 1.1f, 0.0f, 6.2832f, 8); for (float d : { 6.0f, 9.0f }) { Line l; for (int j = 0; j <= 12; ++j) l.push_back ({ x - 10.0f + (float) j * 1.7f, y + d - (float) j * 0.3f + std::sin ((float) j * 1.0f) * 0.9f }); out.push_back (std::move (l)); } break;      // boardwalk: boards along the shore, lanterns on them, water beside
            default: arc (0.0f, 9.0f, 9.0f, 16.0f, 3.1416f, 6.2832f, 14); for (float d : { -6.0f, 0.0f, 6.0f }) { L ({ { d, 9.0f }, { d, 4.0f } }); arc (d, 2.5f, 1.6f, 1.6f, 0.0f, 6.2832f, 8); } L ({ { -12.0f, 9.0f }, { 12.0f, 9.0f } }); break;      // gardens: an arch over a row of flowers
        }
        else if (key == C::fshape)
        {
            static const float wh[4][2] = { { 24.0f, 17.0f }, { 23.0f, 13.0f }, { 26.0f, 11.0f }, { 26.0f, 7.3f } };
            const auto& q = wh[juce::jlimit (0, 3, i)];
            out.push_back (Neon::roundRect (x - q[0] * 0.5f, y - q[1] * 0.5f, q[0], q[1], 2.0f));
            if (i == 0) for (float d : { -1.0f, 1.0f }) { L ({ { d * 4.0f, 0.0f }, { d * 9.0f, 0.0f } }); L ({ { d * 7.0f, -2.0f }, { d * 9.0f, 0.0f }, { d * 7.0f, 2.0f } }); }
        }
        return out;
    }
    // Picture buttons for one of the forest's choices, so many to a row. Gives the y of what comes next.
    float fPics (const juce::String& title, int key, const juce::StringArray& options, float x, float y, float w, int perRow)
    {
        const auto c = nc();
        stage (title, x, y);
        y += 26.0f;
        const float bw = w / (float) perRow, fw = juce::jmin (bw - 6.0f, 62.0f), pitch = 51.0f;
        for (int i = 0; i < options.size(); ++i)
        {
            const bool on = S().w[(size_t) key] == i;
            const float cx = x + ((float) (i % perRow) + 0.5f) * bw, cy = y + (float) (i / perRow) * pitch, bx = cx - fw * 0.5f, fy = cy - 15.0f, fh = 30.0f;
            if (on) tube (Neon::roundRect (bx, fy, fw, fh, 7.0f), c, 0.6f);
            else    glassBox ({ bx, fy, fw, fh }, 7.0f, juce::Colour (0x730a0a0c));
            for (const auto& p : forestPicture (key, i, cx, cy)) tube (p, c, 0.6f, ! on);
            word (options[i], cx, cy + 27.0f, 11.5f, c, on, Neon::Align::centre);
            hit ({ bx, fy, fw, fh + 14.0f }, {}, [this_ = &v, key, i] { this_->settings.w[(size_t) key] = i; this_->edited = true; this_->changed(); });
        }
        return y + (float) ((options.size() + perRow - 1) / perRow) * pitch + 2.0f;
    }
    // The cap mixer: one picture for each kind of cap. A click switches a kind on or off, a drag up or down sets how much of it grows.
    float capMixer (float x, float y, float w)
    {
        static const char* names[8] = { "domes", "flats", "cones", "parasols", "funnels", "bells", "puffballs", "morels" };
        const auto c0 = nc();
        stage ("caps", x, y);
        small ("click to switch on or off, drag up or down for how many", x + 52.0f, y - 1.0f, dim);
        {
            const float tw = Neon::textWidth ("all", 13.5f);
            word ("all", x + w - tw, y, 13.5f, c0, false);
            hit ({ x + w - tw - 6.0f, y - 14.0f, tw + 12.0f, 20.0f }, {}, [this_ = &v] { for (int k = 0; k < 8; ++k) this_->settings.v[(size_t) (F::f_capw0 + k)] = 0.5f; this_->settings.w[(size_t) C::fcap] = 0; this_->edited = true; this_->changed(); });
        }
        y += 30.0f;
        const int perRow = 4;
        const float bw = w / (float) perRow, fw = juce::jmin (bw - 8.0f, 70.0f), fh = 42.0f, pitch = 63.0f;
        const bool locked = S().w[(size_t) C::fcap] != 0;      // an old scene that holds one kind only
        for (int i = 0; i < 8; ++i)
        {
            const auto c = nc();
            const int key = F::f_capw0 + i;
            const float amt = locked ? (S().w[(size_t) C::fcap] == i + 1 ? 0.5f : 0.0f) : S().v[(size_t) key];
            const bool on = amt > 0.004f;
            const float cx = x + ((float) (i % perRow) + 0.5f) * bw, cy = y + (float) (i / perRow) * pitch + 6.0f, bx = cx - fw * 0.5f, fy = cy - fh * 0.5f;
            glassBox ({ bx, fy, fw, fh }, 8.0f, juce::Colour (0x730a0a0c));
            if (on)
            {
                const float lv = (fh - 4.0f) * amt;      // the level inside the button shows the amount
                g.setColour (c.withAlpha (0.20f));
                g.fillRoundedRectangle (bx + 2.0f, fy + fh - 2.0f - lv, fw - 4.0f, lv, 6.0f);
                tube (Neon::roundRect (bx, fy, fw, fh, 8.0f), c, 0.6f);
                tube ({ { bx + 5.0f, fy + fh - 2.0f - lv }, { bx + fw - 5.0f, fy + fh - 2.0f - lv } }, c, 0.45f);
            }
            for (const auto& p : forestPicture (C::fcap, i + 1, cx, cy + 1.0f)) tube (p, c, 0.65f, ! on);
            word (names[i], cx, cy + fh * 0.5f + 13.0f, 11.5f, c, on, Neon::Align::centre);
            struct St { float y0 = -1.0e9f, v0 = 0.0f; bool moved = false; };
            auto st = std::make_shared<St>();
            auto unlock = [] (Visualiser* t)      // leave an old one-kind choice behind, keeping what it showed
            {
                auto& s = t->settings;
                const int k = s.w[(size_t) C::fcap];
                if (k == 0) return;
                for (int j = 0; j < 8; ++j) s.v[(size_t) (F::f_capw0 + j)] = j + 1 == k ? 0.5f : 0.0f;
                s.w[(size_t) C::fcap] = 0;
            };
            hit ({ bx, fy, fw, fh + 16.0f },
                 [this_ = &v, key, st, unlock] (float, float py)
                 {
                     auto& s = this_->settings;
                     if (st->y0 < -1.0e8f) { unlock (this_); st->y0 = py; st->v0 = s.v[(size_t) key]; return; }
                     if (std::abs (py - st->y0) > 3.0f) st->moved = true;
                     if (! st->moved) return;
                     s.v[(size_t) key] = juce::jlimit (0.0f, 1.0f, st->v0 - (py - st->y0) / 60.0f);
                     this_->last = juce::String (faderLabel (key)) + "  " + juce::String (juce::roundToInt (s.v[(size_t) key] * 100.0f)) + "%";
                     this_->edited = true; this_->changed();
                 },
                 {}, resetOf (key),
                 [this_ = &v, key, st, unlock]
                 {
                     if (st->moved) return;
                     unlock (this_);
                     auto& s = this_->settings;
                     s.v[(size_t) key] = s.v[(size_t) key] > 0.004f ? 0.0f : 0.5f;
                     this_->last = juce::String (faderLabel (key)) + (s.v[(size_t) key] > 0.0f ? "  on" : "  off");
                     this_->edited = true; this_->changed();
                 });
        }
        return y + 2.0f * pitch + 4.0f;
    }
    // ---- The forest's menu: nine sections by subject, each in its own colour. The side card picks the section and holds its
    // choices and key controls as drawings you drag; the six cards along the bottom hold the rest of that section's faders.
    static constexpr int fSecCount = 9;
    static const char* fSecName (int i) { static const char* const n[fSecCount] = { "mushrooms", "trees", "plants", "water", "places", "air", "light", "music", "walk" }; return n[juce::jlimit (0, fSecCount - 1, i)]; }
    juce::Colour fSecColour (int i) const
    {
        auto& th = Theme::get();
        if (! th.isRainbow()) return th.themeColour();
        return i == 8 ? juce::Colour (0xffd8dae0) : th.pal (i);
    }
    static Neon::Lines fSecPicture (int i, float x, float y)
    {
        using P = juce::Point<float>;
        Neon::Lines out;
        auto L = [&] (std::initializer_list<P> pts) { Line l; for (auto q : pts) l.push_back ({ x + q.x, y + q.y }); out.push_back (std::move (l)); };
        auto arc = [&] (float cx, float cy, float rx, float ry, float a0, float a1, int n = 12) { Line l; for (int j = 0; j <= n; ++j) { const float a = a0 + (a1 - a0) * (float) j / (float) n; l.push_back ({ x + cx + std::cos (a) * rx, y + cy + std::sin (a) * ry }); } out.push_back (std::move (l)); };
        switch (i)
        {
            case 0: return forestPicture (C::fcap, 1, x, y);
            case 1: return forestPicture (C::ftree, 4, x, y);
            case 2: for (float d : { -7.0f, -2.5f, 2.5f, 7.0f }) { Line l; for (int j = 0; j <= 8; ++j) { const float t = (float) j / 8.0f; l.push_back ({ x + d * 0.4f + d * 1.1f * t * t, y + 9.0f - 18.0f * t + 5.0f * t * t }); } out.push_back (std::move (l)); } L ({ { -11.0f, 9.0f }, { 11.0f, 9.0f } }); break;
            case 3: for (float d : { -5.0f, 1.0f, 7.0f }) { Line l; for (int j = 0; j <= 14; ++j) l.push_back ({ x - 12.0f + (float) j * 1.7f, y + d + std::sin ((float) j * 0.9f + d) * 1.5f }); out.push_back (std::move (l)); } break;
            case 4: L ({ { 0.0f, 10.0f }, { 0.0f, -10.0f } }); L ({ { 0.0f, -8.0f }, { 9.0f, -8.0f }, { 12.0f, -5.5f }, { 9.0f, -3.0f }, { 0.0f, -3.0f } }); L ({ { 0.0f, -1.0f }, { -9.0f, -1.0f }, { -12.0f, 1.5f }, { -9.0f, 4.0f }, { 0.0f, 4.0f } }); break;
            case 5: for (auto q : { P { -8.0f, -6.0f }, P { 2.0f, -8.0f }, P { 9.0f, -1.0f }, P { -3.0f, 1.0f }, P { -9.0f, 6.0f }, P { 5.0f, 7.0f } }) arc (q.x, q.y, 1.4f, 1.4f, 0.0f, 6.2832f, 8); break;
            case 6: arc (-2.0f, 0.0f, 8.5f, 8.5f, 0.9f, 5.4f, 16); arc (1.5f, 0.0f, 6.5f, 7.0f, 1.25f, 5.05f, 14); L ({ { 9.0f, -8.0f }, { 9.0f, -3.0f } }); L ({ { 6.5f, -5.5f }, { 11.5f, -5.5f } }); break;
            case 7: { static const float h[5] = { 6.0f, 14.0f, 9.0f, 17.0f, 5.0f }; for (int k = 0; k < 5; ++k) L ({ { -10.0f + (float) k * 5.0f, 9.0f }, { -10.0f + (float) k * 5.0f, 9.0f - h[k] } }); break; }
            default: arc (0.0f, 0.0f, 11.0f, 6.0f, 3.1416f, 6.2832f, 12); arc (0.0f, 0.0f, 11.0f, 6.0f, 0.0f, 3.1416f, 12); arc (0.0f, 0.0f, 3.2f, 3.2f, 0.0f, 6.2832f, 10); break;
        }
        return out;
    }
    // A fader's own drawing, large, as the control: drag it up or down. Gives nothing back; it takes a box about 78 by 86.
    void bigDrag (int key, float cx, float cy, juce::Colour c, const juce::String& label = {})
    {
        const float bw = 78.0f, bh = 58.0f, val = S().v[(size_t) key];
        glassBox ({ cx - bw * 0.5f, cy - bh * 0.5f, bw, bh }, 9.0f, juce::Colour (0x730a0a0c));
        {
            const float lv = (bh - 6.0f) * val;      // a quiet level behind the drawing
            g.setColour (c.withAlpha (0.10f));
            g.fillRoundedRectangle (cx - bw * 0.5f + 3.0f, cy + bh * 0.5f - 3.0f - lv, bw - 6.0f, lv, 6.0f);
        }
        if (hasGlyph (key))
        {
            const auto saved = place;
            juce::Graphics::ScopedSaveState state (g);
            const auto t = juce::AffineTransform::scale (1.9f, 1.9f, cx, cy);
            g.addTransform (t);
            setPlace (t.followedBy (saved));
            glyph (key, cx, cy, val, c);
            setPlace (saved);
        }
        const char* sn = forestShort (key);
        word (label.isNotEmpty() ? label : sn != nullptr ? juce::String (sn) : name (key), cx, cy + bh * 0.5f + 14.0f, 12.5f, c, true, Neon::Align::centre);
        small (juce::String (juce::roundToInt (val * 100.0f)) + "%", cx, cy + bh * 0.5f + 26.0f, grey, Neon::Align::centre, 10.0f);
        struct St { float y0 = -1.0e9f, v0 = 0.0f; };
        auto st = std::make_shared<St>();
        hit ({ cx - bw * 0.5f, cy - bh * 0.5f, bw, bh + 28.0f },
             [this_ = &v, key, st] (float, float py)
             {
                 auto& s = this_->settings;
                 if (st->y0 < -1.0e8f) { st->y0 = py; st->v0 = s.v[(size_t) key]; return; }
                 s.v[(size_t) key] = juce::jlimit (0.0f, 1.0f, st->v0 - (py - st->y0) / 110.0f);
                 this_->last = juce::String (faderLabel (key)) + "  " + faderText (key, s.v[(size_t) key]);
                 this_->edited = true; this_->changed();
             },
             {}, resetOf (key));
    }
    float bigDrags (std::initializer_list<int> keys, float x, float y, float w, juce::Colour c)
    {
        const int n = (int) keys.size(); const float bw = w / (float) juce::jmax (4, n); int i = 0;
        for (int k : keys) { bigDrag (k, x + ((float) i + 0.5f) * bw, y + 34.0f, c); ++i; }
        return y + 104.0f;
    }
    // Two values on one drawing: up and down sets one, sideways the other
    void heroHit (juce::Rectangle<float> box, int keyV, int keyH)
    {
        struct St { float x0 = -1.0e9f, y0 = 0.0f, v0 = 0.0f, h0 = 0.0f; };
        auto st = std::make_shared<St>();
        hit (box,
             [this_ = &v, keyV, keyH, st] (float px, float py)
             {
                 auto& s = this_->settings;
                 if (st->x0 < -1.0e8f) { st->x0 = px; st->y0 = py; st->v0 = s.v[(size_t) keyV]; st->h0 = s.v[(size_t) keyH]; return; }
                 const float dx = px - st->x0, dy = py - st->y0;
                 s.v[(size_t) keyV] = juce::jlimit (0.0f, 1.0f, st->v0 - dy / 120.0f);
                 s.v[(size_t) keyH] = juce::jlimit (0.0f, 1.0f, st->h0 + dx / 150.0f);
                 const int shown = std::abs (dy) >= std::abs (dx) ? keyV : keyH;
                 this_->last = juce::String (faderLabel (shown)) + "  " + faderText (shown, s.v[(size_t) shown]);
                 this_->edited = true; this_->changed();
             },
             {}, [a = resetOf (keyV), b = resetOf (keyH)] { a(); b(); });
    }
    // The mushroom you drag: taller or shorter up and down, wider or narrower sideways
    void heroMushroom (float x, float y, float w, juce::Colour c, float h)
    {
        const float mh = S().v[(size_t) F::f_mheight], sz = S().v[(size_t) F::f_size], q = h / 168.0f, cx = x + w * 0.5f, by = y + h - 14.0f;
        glassBox ({ x, y, w, h }, 10.0f, juce::Colour (0x730a0a0c));
        const float stem = (18.0f + 92.0f * mh) * q, r = (16.0f + 36.0f * sz) * q, sw = 3.0f + r * 0.16f, top = by - stem;
        tube ({ { x + 14.0f, by }, { x + w - 14.0f, by } }, c, 0.5f, true);
        tube ({ { cx - sw, by }, { cx - sw * 0.8f, top } }, c, 0.8f);
        tube ({ { cx + sw, by }, { cx + sw * 0.8f, top } }, c, 0.8f);
        { Line l; for (int j = 0; j <= 24; ++j) { const float a = 3.1416f + 3.1416f * (float) j / 24.0f; l.push_back ({ cx + std::cos (a) * r, top + std::sin (a) * r * 0.62f }); } l.push_back ({ cx - r, top }); tube (l, c, 0.9f); }
        for (float d : { -0.55f, 0.0f, 0.5f }) tube (Neon::roundRect (cx + d * r - 2.0f, top - r * (0.42f - std::abs (d) * 0.3f) - 2.0f, 4.0f, 4.0f, 2.0f), c, 0.45f);
        small ("height " + juce::String (juce::roundToInt (mh * 100.0f)) + "%", x + 10.0f, y + 16.0f, grey, Neon::Align::left, 10.5f);
        small ("size " + juce::String (juce::roundToInt (sz * 100.0f)) + "%", x + w - 10.0f, y + 16.0f, grey, Neon::Align::right, 10.5f);
        small ("drag up or down for height, sideways for size", cx, y + h + 13.0f, dim, Neon::Align::centre, 10.5f);
        heroHit ({ x, y, w, h }, F::f_mheight, F::f_size);
    }
    // The trees you drag: taller or shorter up and down, more or fewer sideways
    void heroTrees (float x, float y, float w, juce::Colour c, float h)
    {
        const float th = S().v[(size_t) F::f_theight], amt = S().v[(size_t) F::f_trees], q = h / 168.0f, cx = x + w * 0.5f, by = y + h - 14.0f;
        glassBox ({ x, y, w, h }, 10.0f, juce::Colour (0x730a0a0c));
        tube ({ { x + 14.0f, by }, { x + w - 14.0f, by } }, c, 0.5f, true);
        auto tree = [&] (float tx, float k, bool lit)
        {
            const float H = (34.0f + 100.0f * th) * k * q, r = (13.0f + 9.0f * th) * k * q;
            tube ({ { tx, by }, { tx, by - H + r } }, c, 0.8f * k + 0.2f, ! lit);
            Line l; for (int j = 0; j <= 22; ++j) { const float a = (float) j / 22.0f * 6.2832f, rr = r * (1.0f + 0.13f * std::sin (a * 5.0f + tx)); l.push_back ({ tx + std::cos (a) * rr, by - H + r * 0.2f + std::sin (a) * rr * 1.15f }); }
            tube (l, c, 0.8f * k + 0.2f, ! lit);
        };
        const int n = juce::roundToInt (amt * 6.0f);
        for (int k = 0; k < 6; ++k) { const float side = (k % 2) != 0 ? 1.0f : -1.0f, tx = cx + side * (34.0f + (float) (k / 2) * 30.0f); if (tx > x + 16.0f && tx < x + w - 16.0f) tree (tx, 0.62f - (float) (k / 2) * 0.08f, k < n); }
        tree (cx, 1.0f, true);
        small ("height " + juce::String (juce::roundToInt (th * 100.0f)) + "%", x + 10.0f, y + 16.0f, grey, Neon::Align::left, 10.5f);
        small ("how many " + juce::String (juce::roundToInt (amt * 100.0f)) + "%", x + w - 10.0f, y + 16.0f, grey, Neon::Align::right, 10.5f);
        small ("drag up or down for height, sideways for how many", cx, y + h + 13.0f, dim, Neon::Align::centre, 10.5f);
        heroHit ({ x, y, w, h }, F::f_theight, F::f_trees);
    }
    // A titled group of faders, two across, in the section's colour
    float fGroup (const char* title, const char* note, std::initializer_list<int> keys, float x, float w)
    {
        heading (title, x, 28.0f, note);
        const float hw = (w - 16.0f) / 2.0f, y = 62.0f; int n = 0;
        for (int key : keys)
        {
            const char* sn = forestShort (key);
            gfader (key, x + (float) (n % 2) * (hw + 16.0f), y + (float) (n / 2) * 40.0f, hw, key == F::f_hue ? juce::Colour() : nc(), key == F::f_hue ? rainbow : plain, sn != nullptr ? juce::String (sn) : juce::String());
            ++n;
        }
        return y + (float) ((n + 1) / 2) * 40.0f;
    }
    void forestWorld (float x, float y0, float w)
    {
        auto* self = &v;
        const int sec = juce::jlimit (0, fSecCount - 1, v.forestPage);
        heading ("the forest", x, y0 + 28.0f, fSecName (sec));
        // the nine sections: a picture and a name each, in its own colour
        float y = y0 + 62.0f;
        const int perRow = 5; const float bw = w / (float) perRow, fw = juce::jmin (bw - 6.0f, 66.0f), pitch = 47.0f;
        for (int i = 0; i < fSecCount; ++i)
        {
            const auto c = fSecColour (i); const bool on = i == sec;
            const float cx = x + ((float) (i % perRow) + 0.5f) * bw, cy = y + (float) (i / perRow) * pitch, bx = cx - fw * 0.5f, fy = cy - 15.0f, fh = 30.0f;
            if (on) { g.setColour (c.withAlpha (0.14f)); g.fillRoundedRectangle (bx, fy, fw, fh, 7.0f); tube (Neon::roundRect (bx, fy, fw, fh, 7.0f), c, 0.6f); }
            else    glassBox ({ bx, fy, fw, fh }, 7.0f, juce::Colour (0x730a0a0c));
            for (const auto& p : fSecPicture (i, cx, cy)) tube (p, c, 0.6f, ! on);
            word (fSecName (i), cx, cy + 27.0f, 11.5f, c, on, Neon::Align::centre);
            ui ({ bx, fy, fw, fh + 14.0f }, [self, i] { self->forestPage = i; self->relayout(); });
        }
        y += 2.0f * pitch + 2.0f;
        fixCi = sec; const auto c = fSecColour (sec); const float room = y0 + piece.designHeight - 14.0f;      // how far down this card goes
        switch (sec)
        {
            case 0: y = capMixer (x, y, w); stage ("shape", x, y + 6.0f); heroMushroom (x, y + 16.0f, w, c, juce::jlimit (90.0f, 168.0f, room - (y + 16.0f) - 20.0f)); break;
            case 1: y = fPics ("kinds of tree", C::ftree, { "mixed", "old trunks", "tree ferns", "pines", "broadleaf", "birches", "dead snags", "gnarled" }, x, y, w, 4); stage ("height and how many", x, y + 4.0f); heroTrees (x, y + 14.0f, w, c, juce::jlimit (90.0f, 168.0f, room - (y + 14.0f) - 20.0f)); break;
            case 2: stage ("how much grows", x, y); bigDrags ({ F::f_grass, F::f_fern, F::f_shrub, F::f_plants }, x, y + 12.0f, w, c); break;
            case 3:
                stage ("which water", x, y); y += 22.0f;
                y = fWords ({}, C::fwater, { "as it comes", "lake", "marsh", "river", "great lake" }, x, y, w, c, { 0, 13, 14, 15, 16 }) - 5.0f;
                y = fWords ("ponds", C::fwater, { "round", "long", "island", "twin", "mere", "spring" }, x, y, w, c, { 1, 2, 3, 4, 5, 6 }) - 5.0f;
                y = fWords ("creeks", C::fwater, { "crossing", "back", "left", "right", "braided", "widening" }, x, y, w, c, { 7, 8, 9, 10, 11, 12 }) + 6.0f;
                bigDrags ({ F::f_wfreq, F::f_wbig, F::f_lily, F::f_wmist }, x, y, w, c);
                break;
            case 4: y = fPics ("place", C::fplace, { "as they come", "grove", "pine hollow", "clearing", "fern gully", "giant grove", "boulders", "swamp", "village", "pools", "tree tunnel", "ruins", "root tunnels", "springs", "gardens", "light festival", "boardwalk" }, x, y, w, 5) - 14.0f; fWords ("places geometry (a place may set its own water and such)", C::fpgeo, { "on", "off" }, x, y + 22.0f, w, c); break;
            case 5: stage ("in the air", x, y); y = bigDrags ({ F::f_spores, F::f_leaves, F::f_flies, F::f_fog }, x, y + 12.0f, w, c); break;
            case 6:
                stage ("the night", x, y); y = bigDrags ({ F::f_moon, F::f_dark, F::f_stars, F::f_glow }, x, y + 12.0f, w, c);
                gfader (F::f_hue, x, y + 28.0f, w, {}, rainbow);
                break;
            case 7: stage ("with the music", x, y); bigDrags ({ F::f_music, F::f_mglow, F::f_mhit }, x, y + 12.0f, w, c); break;
            default:
                stage ("the walk", x, y); y = bigDrags ({ F::f_speed, F::f_eye, F::f_tilt }, x, y + 12.0f, w, c);
                y = fPics ("picture shape", C::fshape, { "window", "16:9", "21:9", "32:9" }, x, y + 8.0f, w * 0.62f, 4) - 16.0f;
                y = fWords ("sharpness", C::fqual, { "auto", "low", "medium", "high", "extra", "native" }, x, y + 22.0f, w, c);
                fWords ("leaf shadows (festival lamps)", C::fleafsh, { "on", "off" }, x, y + 2.0f, w, c);
                break;
        }
        fixCi = -1;
    }
    bool forestCard (float w)
    {
        if (card == cShape) { forestWorld (0.0f, 0.0f, w); return true; }
        const int slot = card == cColour ? 0 : card == cMotion ? 1 : card == cSignal ? 2 : card == cHits ? 3 : card == cSpecial ? 4 : card == cTrails ? 5 : -1;
        if (slot < 0) return false;
        const int sec = juce::jlimit (0, fSecCount - 1, v.forestPage);
        const float x = 0.0f; const auto c = fSecColour (sec);
        fixCi = sec;
        switch (sec * 10 + slot)
        {
            // mushrooms
            case 0:  fGroup ("how many", "", { F::f_mush, F::f_sizevar }, x, w); break;
            case 1:  fGroup ("cap light", "every cap is a real light", { F::f_gill, F::f_rim, F::f_spots, F::f_cap }, x, w); break;
            case 2:  fGroup ("light reach", "", { F::f_glow, F::f_fglow }, x, w); break;
            case 3:  fGroup ("on wood", "caps that grow from bark", { F::f_tmush, F::f_clog }, x, w); break;
            // trees
            case 10: fGroup ("overhead", "", { F::f_canopy, F::f_boughs }, x, w); break;
            case 11: fGroup ("ivy", "", { F::f_ivyd, F::f_ivy }, x, w); break;
            case 12: fGroup ("vines", "", { F::f_vines, F::f_vinecol }, x, w); break;
            case 13: fGroup ("fallen wood", "", { F::f_logs }, x, w); break;
            // plants
            case 20: fGroup ("the floor", "", { F::f_moss, F::f_litter, F::f_rocks, F::f_relief }, x, w); break;
            case 21: fGroup ("glowing plants", "small lights low down", { F::f_ggrass, F::f_gflower, F::f_roots }, x, w); break;
            case 22: fGroup ("dew", "", { F::f_dew }, x, w); break;
            // water
            case 30: fGroup ("how much", "", { F::f_wmix, F::f_walk }, x, w); break;
            case 31: fGroup ("surface", "", { F::f_refl, F::f_rip, F::f_wglow }, x, w); break;
            case 32: fGroup ("on the water", "", { F::f_lantern, F::f_fish, F::f_fire }, x, w); break;
            // places
            case 40: fGroup ("places", "the forest changes as you walk", { F::f_plen, F::f_ptheme }, x, w); break;
            case 41: fGroup ("sights", "", { F::f_lm, F::f_back }, x, w); break;
            case 42: fGroup ("the land", "", { F::f_hills, F::f_mounds, F::f_wind }, x, w); break;
            case 43: fGroup ("everything", "75% follows each amount", { F::f_dens }, x, w); break;
            // air
            case 50: fGroup ("spores", "", { F::f_sporesz, F::f_sporedrift }, x, w); break;
            case 51: fGroup ("embers", "", { F::f_ember }, x, w); break;
            case 52: fGroup ("creatures", "in the air and by the water", { F::f_bfly, F::f_moth, F::f_life }, x, w); break;
            case 53: fGroup ("mist", "", { F::f_gmist, F::f_cmist, F::f_shafts }, x, w); break;
            // light
            case 60: fGroup ("colour", "", { F::f_spread, F::f_sat, F::f_hdrift }, x, w); break;
            case 61: fGroup ("haze", "", { F::f_bloom }, x, w); break;
            case 62: fGroup ("lens", "", { F::f_dof, F::f_sharp }, x, w); break;
            // music
            case 70: fGroup ("hits", "", { F::f_mlunge, F::f_mcol }, x, w); break;
            case 71: fGroup ("bands", "", { F::f_mhigh, F::f_mmid, F::f_mloud }, x, w); break;
            case 72:
            {
                heading ("cap parts", x, 28.0f, "what lifts each");
                float yy = 62.0f; static const char* const parts[] = { "rim", "spots", "cap", "gills" };
                for (int i = 0; i < 4; ++i) yy = fWords (parts[i], C::fwith1 + i, { "off", "lows", "mids", "highs", "loudness" }, x, yy, w, c, {}, 16.5f) + 2.0f;
                break;
            }
            case 73:
            {
                heading ("pulse", x, 28.0f, "each kind of light has its own");
                float yy = 62.0f; static const char* const kinds[] = { "mushrooms", "small plants", "ivy, roots", "vines, lamps", "embers" };
                for (int i = 0; i < 5; ++i) yy = fWords (kinds[i], C::fpulse1 + i, { "steady", "breathe", "beat", "wave" }, x, yy, w, c, {}, 16.5f) + 2.0f;
                break;
            }
            case 74: fGroup ("breathe", "", { F::f_pbs, F::f_pbd, F::f_pdim }, x, w); break;
            case 75: fGroup ("shockwave", "", { F::f_pspd, F::f_ptail }, x, w); break;
            // walk
            case 80: fGroup ("pace", "always forward", { F::f_bob, F::f_sway }, x, w); break;
            default: break;
        }
        fixCi = -1;
        return true;
    }

    bool inkwellCard (float w)
    {
        switch (card)
        {
            case cShape:   iwLight (0.0f, 0.0f, w); return true;
            case cColour:  iwColour (0.0f, 0.0f, w); return true;
            case cMotion:  iwPattern (0.0f, 0.0f, w); return true;
            case cSignal:  iwShadows (0.0f, 0.0f, w); return true;
            case cHits:    if (S().w[C::wsurface] == 5) iwPicture (0.0f, 0.0f, w); else iwMirrors (0.0f, 0.0f, w); return true;
            case cSpecial: iwSources (0.0f, 0.0f, w); return true;
            case cTrails:  iwTrails (0.0f, 0.0f, w); return true;
            default:       return false;
        }
    }

    // The word over the picture that gives it the whole window, or brings the controls back
    void drawChrome (float Z)
    {
        auto* self = &v;
        setPlace ({});
        const auto box = piece.box;
        const auto col = Theme::get().themeColour();
        if (v.maximised) word ("show controls", box.getRight() - 6.0f, box.getY() + 24.0f, 19.0f, col, true, Neon::Align::right);
        else             word ("fill window", box.getRight() - 6.0f * Z, box.getBottom() - 8.0f * Z, 15.0f * Z, col, false, Neon::Align::right);
        ui (box, [self] { self->toggleMaximised(); });
    }
};

void Visualiser::rebuild (int n, const Layout& l, float scale)
{
    auto& p = pieces[(size_t) n];
    p.dirty = false;
    p.area = p.box.getSmallestIntegerContainer().expanded (n == cChrome ? 16 : 8).getIntersection (getLocalBounds());
    if (p.area.isEmpty()) { p.art = {}; p.hits.clear(); p.live.clear(); return; }
    if (p.glow == nullptr) p.glow = std::make_unique<Neon::GlowLayer>();

    auto steady = [&] (juce::Graphics& gg)
    {
        p.hits.clear();
        p.live.clear();
        Draw d { *this, gg, p, n, n * 3 };
        if (n == cChrome) d.drawChrome (l.Z);
        else              d.drawCard();
        Neon::glow().base = Neon::glow().current = {};
    };

    // Once with nothing drawn, to gather the lit shapes for the glow
    auto& glow = Neon::glow();
    glow.sources.clear();
    glow.collecting = true;
    glow.alpha = 1.0f;
    {
        juce::Image none (juce::Image::ARGB, 1, 1, true);
        juce::Graphics dg (none);
        dg.reduceClipRegion (juce::Rectangle<int>());
        steady (dg);
    }
    glow.collecting = false;
    p.glow->build (p.area.getWidth(), p.area.getHeight(), n == cChrome ? l.Z : cardScale (p.box, p.designWidth, p.designHeight));

    // Then for real, into a picture (a new picture each time: one drawn over in place can show stale on the Mac)
    juce::Image image (juce::Image::ARGB, juce::jmax (1, juce::roundToInt ((float) p.area.getWidth() * scale)), juce::jmax (1, juce::roundToInt ((float) p.area.getHeight() * scale)), true);
    {
        juce::Graphics ig (image);
        ig.addTransform (juce::AffineTransform::translation ((float) -p.area.getX(), (float) -p.area.getY()).scaled (scale));
        p.glow->draw (ig, p.area.toFloat());
        steady (ig);
    }
    p.art = image;
}

void Visualiser::markAll()
{
    for (auto& p : pieces) p.dirty = true;
}

void Visualiser::relayout()
{
    wholePanel = true;
    changed();
    wholePanel = false;
}

void Visualiser::paint (juce::Graphics& g)
{
    struct Timed          // GLOWTAG_VIS_STATS=1 also prints how long the panel takes to draw
    {
        Visualiser& v;
        const double from = juce::Time::getMillisecondCounterHiRes();
        ~Timed()
        {
            const double took = juce::Time::getMillisecondCounterHiRes() - from;
            v.statPanel = v.statPanel.load() + took;
            v.statPanelWorst = juce::jmax (v.statPanelWorst.load(), took);
            ++v.statPanels;
        }
    } timed { *this };
    juce::String error;
    {
        const juce::SpinLock::ScopedLockType lock (readout.lock);
        error = readout.error;
    }

    const auto l = layout();
    const float scale = (float) g.getInternalContext().getPhysicalPixelScaleFactor();
    const auto look = Theme::get().themeColour().getARGB() ^ (Theme::get().isRainbow() ? 0x5a5a5a5au : 0u);
    if (std::abs (scale - artScale) > 0.001f || look != artLook)
    {
        artScale = scale;
        artLook = look;
        markAll();
    }

    // The dark surround, with a rounded window in it for the picture the graphics card draws underneath
    // A shape is worked out against everything being drawn again, so the plain part of the surround is laid
    // as rectangles, and the screen's frame (its round corners and two outlines) only when it needs drawing.
    if (! maximised)
    {
        const auto frame = l.screen.expanded (7.0f).getSmallestIntegerContainer();
        g.setColour (juce::Colour (0xff141416));
        juce::RectangleList<int> outside (getLocalBounds());
        outside.subtract (frame);
        g.fillRectList (outside);
        if (g.clipRegionIntersects (frame))
        {
            juce::Graphics::ScopedSaveState state (g);
            g.reduceClipRegion (frame);
            juce::Path surround;
            surround.addRectangle (frame.toFloat());
            surround.addRoundedRectangle (l.screen, 12.0f * l.Z);
            surround.setUsingNonZeroWinding (false);
            g.fillPath (surround);
            g.setColour (juce::Colour (0xff3a3c42));
            g.drawRoundedRectangle (l.screen.expanded (0.5f), 12.0f * l.Z, 1.0f);
            g.setColour (juce::Colour (0xff26282d));
            g.drawRoundedRectangle (l.screen.expanded (5.5f), 16.0f * l.Z, 1.0f);
        }
    }
    if (error.isNotEmpty())
    {
        g.setColour (juce::Colours::white.withAlpha (0.8f));
        g.setFont (Theme::get().body (13.0f));
        g.drawFittedText ("The visualiser could not start on this graphics card:\n" + error, l.screen.toNearestInt().reduced (40), juce::Justification::centred, 12);
    }

    // The steady part of each card (glass, tubes, words, their glow) is kept as a picture and only drawn
    // again when something on that card changes. Each frame lays the pictures down and adds the moving parts.
    for (int n = 0; n < numPieces; ++n)
    {
        auto& p = pieces[(size_t) n];
        if (p.shown != l.shown[(size_t) n] || p.box != l.box[(size_t) n] || ! juce::approximatelyEqual (p.designWidth, l.designWidth[(size_t) n])
            || ! juce::approximatelyEqual (p.designHeight, l.designHeight[(size_t) n]))
        {
            p.shown = l.shown[(size_t) n];
            p.box = l.box[(size_t) n];
            p.designWidth = l.designWidth[(size_t) n];
            p.designHeight = l.designHeight[(size_t) n];
            p.dirty = true;
        }
        if (! p.shown) { p.hits.clear(); p.live.clear(); p.art = {}; continue; }
        if (p.dirty || ! p.art.isValid()) rebuild (n, l, scale);
        if (n == cChrome && maximised && ! chromeShown) continue;
        if (p.art.isValid() && g.clipRegionIntersects (p.area))
            g.drawImage (p.art, p.area.toFloat());
        for (auto& part : p.live)
        {
            if (! g.clipRegionIntersects (part.box)) continue;
            juce::Graphics::ScopedSaveState state (g);
            g.reduceClipRegion (part.box);          // so each lamp and bar is worked out against its own box, not the whole panel
            g.addTransform (part.place);
            part.draw (g);
        }
    }
}

//==============================================================================
// Scenes

void Visualiser::sceneClicked (int i)
{
    if (i < 0 || i >= (int) scenes.size()) return;
    if (storing)
    {
        scenes[(size_t) i] = settings;
        storing = false;
        scene = i;
        last = "stored in scene " + juce::String (i + 1);
        edited = true;
        relayout();
    }
    else if (scenes[(size_t) i].has_value())
    {
        // A scene is a look: the mode and everything that shapes and colours it. What the picture
        // listens to (wiring, lines, bands, sync) and the backdrop stay as they are.
        const auto& from = *scenes[(size_t) i];
        const auto keep = settings;
        settings.style = from.style;
        settings.v = from.v;
        settings.w = from.w;
        settings.mac = from.mac;
        macLearn = -1;
        for (int k : { F::gate, F::tgate, F::lgate, F::mgate, F::hgate, F::nudge, F::back }) settings.v[(size_t) k] = keep.v[(size_t) k];
        scene = i;
        last = "scene " + juce::String (i + 1);
        edited = true;
        relayout();
    }
}

juce::var Visualiser::scenesVar() const
{
    juce::Array<juce::var> list;
    for (auto& s : scenes) list.add (s.has_value() ? s->toVar() : juce::var());
    return list;
}

//==============================================================================
// Pointer

const Visualiser::Hit* Visualiser::hitAt (juce::Point<float> p) const
{
    for (int n = numPieces - 1; n >= 0; --n)          // the word over the picture first
    {
        auto& piece = pieces[(size_t) n];
        if (! piece.shown) continue;
        for (auto& h : piece.hits)
            if (h.box.contains (p)) return &h;
    }
    return nullptr;
}

void Visualiser::mouseDown (const juce::MouseEvent& e)
{
    if (auto* h = hitAt (e.position))
    {
        const auto hitCopy = *h;
        if (e.mods.isAltDown() && probeLane (hitCopy, e.position))
            return;            // the lists are rebuilt by the repaint a click can cause
        if (hitCopy.click != nullptr) hitCopy.click();
        activeCard = hitCopy.card;
        activeDrag = hitCopy.drag;
        activeUp = hitCopy.up;
        if (activeDrag != nullptr) activeDrag (e.position.x, e.position.y);
        return;
    }
    // Anywhere on the picture: stir it by hand
    if (screenBox.contains (e.position) && ! screenBox.isEmpty())
    {
        draggingPicture = true;
        dragX = (e.position.x - screenBox.getX()) / screenBox.getWidth();
        dragY = (e.position.y - screenBox.getY()) / screenBox.getHeight();
    }
}

void Visualiser::mouseDrag (const juce::MouseEvent& e)
{
    if (draggingPicture)
    {
        dragX = juce::jlimit (0.0f, 1.0f, (e.position.x - screenBox.getX()) / screenBox.getWidth());
        dragY = juce::jlimit (0.0f, 1.0f, (e.position.y - screenBox.getY()) / screenBox.getHeight());
    }
    else if (activeDrag != nullptr)
        activeDrag (e.position.x, e.position.y);
}

void Visualiser::mouseUp (const juce::MouseEvent&)
{
    if (draggingPicture) { draggingPicture = false; dragX = -1.0f; dragY = -1.0f; }
    activeDrag = nullptr;
    if (activeUp != nullptr) { const auto up = activeUp; activeUp = nullptr; up(); }
    activeCard = -1;
    saveDue = true;
}

void Visualiser::mouseMove (const juce::MouseEvent& e)
{
    lastPointerMove = juce::Time::getMillisecondCounter();
    auto* h = hitAt (e.position);
    setMouseCursor (h != nullptr && (h->drag != nullptr || h->click != nullptr) ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
}

void Visualiser::mouseDoubleClick (const juce::MouseEvent& e)
{
    if (auto* h = hitAt (e.position))
    {
        if (h->reset != nullptr) { const auto reset = h->reset; reset(); }       // back to where it started
        return;
    }
    if (screenBox.contains (e.position)) toggleMaximised();                      // the picture takes the window, or gives it back
}

void Visualiser::mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) {}

void Visualiser::resized()
{
    changed();
}

//==============================================================================
// The macros: six knobs in the top bar of every mode. They are shared by the modes, so a macro keeps where it
// is when the mode changes, and each mode's faders can be mapped to it.

void Visualiser::toggleMacLearn (int i)
{
    macLearn = macLearn == i ? -1 : i;
    last = macLearn >= 0 ? "Mapping macro " + juce::String (i + 1) + ": tap faders to add them, drag under one to set its range"
                         : juce::String();
    markAll();
    repaint();
}

void Visualiser::macroKnobDrag (int i, float px, float py)
{
    auto& m = macPress;
    auto& knob = settings.mac[(size_t) i].v;
    if (m.pending) { m.pending = false; m.x0 = px; m.y0 = py; m.v0 = juce::jlimit (0.0f, 1.0f, knob); }
    knob = juce::jlimit (0.0f, 1.0f, m.v0 + (m.y0 - py) / 110.0f + (px - m.x0) / 170.0f);
    last = "macro " + juce::String (i + 1) + "  " + juce::String (juce::roundToInt (knob * 100.0f)) + "%";
    edited = true;
    changed();
}

// A press on a fader (or any control that sets one): while a macro is being mapped it adds the fader to it (or, on one already
// mapped to it, sets the nearer end of its range, or takes it off again with a plain tap); a fader that follows
// a macro says so; any other fader moves as usual
void Visualiser::macroFaderDrag (int key, float u, float px, float py, const std::function<void (float)>& set)
{
    auto& m = macPress;
    const juce::String nm (faderLabel (key));
    auto pct = [] (float x) { return juce::String (juce::roundToInt (x * 100.0f)) + "%"; };
    if (m.pending)
    {
        m.pending = false;
        m.kind = 0;
        m.key = key;
        int which = -1;
        const auto* map = settings.mapOf (key, &which);
        if (macLearn >= 0)
        {
            if (map == nullptr || which != macLearn)
            {
                if (map != nullptr)
                {
                    auto& maps = settings.mac[(size_t) which].maps;
                    maps.erase (std::remove_if (maps.begin(), maps.end(), [key] (const Settings::Map& q) { return q.key == key; }), maps.end());
                }
                settings.mac[(size_t) macLearn].maps.push_back ({ key, 0.0f, 1.0f });
                macAdded = key;
                macAddedAt = juce::Time::getMillisecondCounter();
                last = nm + " follows macro " + juce::String (macLearn + 1) + " now. Drag under it to set its range";
                m.kind = 1;
                edited = true;
                changed();
                markAll();
                repaint();
                return;
            }
            m.kind = 2;
            m.macro = which;
            m.x0 = px;
            m.y0 = py;
            m.moved = false;
            const float dl = std::abs (u - map->lo), dh = std::abs (u - map->hi);
            m.hi = ! (dl < dh || (juce::approximatelyEqual (dl, dh) && u < map->lo));
            return;
        }
        if (map != nullptr)
        {
            last = nm + " follows macro " + juce::String (which + 1) + ". Tap map under it to change that";
            m.kind = 1;
            markAll();
            repaint();
            return;
        }
    }
    if (m.kind == 0) { set (u); return; }
    if (m.kind != 2) return;
    if (std::hypot (px - m.x0, py - m.y0) > 3.0f) m.moved = true;
    if (! m.moved) return;
    for (auto& q : settings.mac[(size_t) m.macro].maps)
        if (q.key == key)
        {
            (m.hi ? q.hi : q.lo) = juce::jlimit (0.0f, 1.0f, u);
            last = nm + ": macro " + juce::String (m.macro + 1) + " at 0 gives " + pct (q.lo) + ", at max gives " + pct (q.hi);
        }
    edited = true;
    changed();
}

void Visualiser::macroFaderUp()
{
    auto m = macPress;
    macPress = {};
    if (m.kind != 2 || m.moved) return;
    // The second tap of a double-click on a fader that was just added keeps it (it used to take it off again)
    if (m.key == macAdded && juce::Time::getMillisecondCounter() - macAddedAt < (juce::uint32) juce::MouseEvent::getDoubleClickTimeout() + 150) return;
    auto& maps = settings.mac[(size_t) m.macro].maps;
    maps.erase (std::remove_if (maps.begin(), maps.end(), [&m] (const Settings::Map& q) { return q.key == m.key; }), maps.end());
    last = juce::String (faderLabel (m.key)) + " no longer follows macro " + juce::String (m.macro + 1);
    edited = true;
    changed();
    markAll();
    repaint();
}

//==============================================================================
// Automation

bool Visualiser::readSetting (const Settings& s, const AutoTarget& t, float& out)
{
    if (t.kind != AutoTarget::vis) return false;
    switch (t.module)
    {
        case 0: if (t.param < 0 || t.param >= F::count) return false; out = s.v[(size_t) t.param]; return true;
        case 1: if (t.param < 0 || t.param >= C::count) return false; out = (float) s.w[(size_t) t.param]; return true;
        case 2: { int a = 0, b = 0; if (! routeCell (t.param, a, b)) return false; out = s.route[(size_t) a][(size_t) b]; return true; }
        case 3: out = (float) s.style; return true;
        case 4: if (t.param < 0 || t.param >= numMacros) return false; out = s.mac[(size_t) t.param].v; return true;
        default: return false;
    }
}

void Visualiser::writeSetting (Settings& s, const AutoTarget& t, float raw)
{
    if (t.kind != AutoTarget::vis) return;
    switch (t.module)
    {
        case 0: if (t.param >= 0 && t.param < F::count) s.v[(size_t) t.param] = juce::jlimit (0.0f, 1.0f, raw); break;
        case 1: if (t.param >= 0 && t.param < C::count) s.w[(size_t) t.param] = juce::jmax (0, juce::roundToInt (raw)); break;
        case 2: { int a = 0, b = 0; if (routeCell (t.param, a, b)) s.route[(size_t) a][(size_t) b] = juce::jlimit (0.0f, 1.0f, raw); break; }
        case 3: s.style = juce::jlimit (0, numStyles - 1, juce::roundToInt (raw)); break;
        case 4: if (t.param >= 0 && t.param < numMacros) s.mac[(size_t) t.param].v = juce::jlimit (0.0f, 1.0f, raw); break;
        default: break;
    }
}

std::vector<AppContext::ParamInfo> Visualiser::automatableParams() const
{
    using P = AppContext::ParamInfo;
    std::vector<P> out;
    auto fader = [&] (const char* group, int key)
    {
        P p; p.group = group; p.name = juce::String (faderLabel (key)).toLowerCase(); p.target = { AutoTarget::vis, 0, key };
        out.push_back (p);
    };
    auto choice = [&] (const char* group, const char* name, int key, int count)
    {
        P p; p.group = group; p.name = name; p.hi = (float) (count - 1); p.stepped = true; p.target = { AutoTarget::vis, 1, key };
        out.push_back (p);
    };
    {
        P p; p.group = "visualiser"; p.name = "mode"; p.hi = (float) (numStyles - 1); p.stepped = true; p.target = { AutoTarget::vis, 3, 0 };
        out.push_back (p);
    }
    for (int k : { F::react, F::pulse, F::stir, F::flash, F::speed, F::back, F::gate, F::nudge }) fader ("visualiser", k);
    for (int k : { F::tgate, F::lgate, F::mgate, F::hgate }) { fader ("visualiser", k); out.back().name << " line"; }
    for (int k : { F::hue, F::tint, F::psy, F::trip, F::seg, F::depth, F::spin, F::idle, F::scale, F::swirl, F::idetail, F::chaos, F::vort, F::trails, F::drops, F::fade, F::breathe, F::marble, F::bleed })
        fader ("ink", k);
    choice ("ink", "look", C::surface, 3); choice ("ink", "form", C::form, 4); choice ("ink", "mirror", C::mirror, 5);
    choice ("ink", "tones", C::tones, 4); choice ("ink", "trail kind", C::trails, 2);
    for (int k : { F::lhue, F::ltint, F::lpsy, F::lcount, F::lsize, F::lwob, F::ldrops, F::ldepth, F::lspin, F::lidle, F::lflow, F::lswell, F::ltrails, F::lheat, F::lmerge, F::lshim })
        fader ("liquid", k);
    choice ("liquid", "look", C::lsurface, 3); choice ("liquid", "form", C::lform, 4); choice ("liquid", "mirror", C::lmirror, 5);
    choice ("liquid", "tones", C::ltones, 4); choice ("liquid", "trail kind", C::ltrails, 2);
    for (int k : { F::shue, F::stint, F::spsy, F::sgrain, F::scomp, F::ssharp, F::sscatter, F::schange, F::sspin, F::sidle, F::strails, F::sdens, F::sdrift, F::sres })
        fader ("sand", k);
    choice ("sand", "look", C::ssurface, 3); choice ("sand", "plate", C::sform, 3); choice ("sand", "mirror", C::smirror, 5);
    choice ("sand", "tones", C::stones, 4); choice ("sand", "trail kind", C::strails, 2);
    for (int k : { F::bhue, F::btint, F::bpsy, F::bspeed, F::bcover, F::bseeds, F::bfresh, F::bspin, F::bidle, F::btrails, F::bbranch, F::brings, F::bhalo })
        fader ("bloom", k);
    choice ("bloom", "look", C::bsurface, 3); choice ("bloom", "kind", C::btype, 3); choice ("bloom", "mirror", C::bmirror, 5);
    choice ("bloom", "tones", C::btones, 4); choice ("bloom", "trail kind", C::btrails, 2);
    for (int k : { F::khue, F::ktint, F::kpsy, F::kplfo, F::kprate, F::kpsway, F::kwash, F::kseg, F::ksize, F::kjag, F::klead, F::ktwist, F::kbulge, F::klayer,
                   F::kspin, F::kidle, F::ktumble, F::kswell, F::kripple, F::ktrails, F::klight, F::kbreathe, F::kfrost, F::kspark })
        fader ("kaleidoscope", k);
    choice ("kaleidoscope", "look", C::ksurface, 3); choice ("kaleidoscope", "mirrors", C::kform, 3); choice ("kaleidoscope", "cut", C::kcut, 4);
    choice ("kaleidoscope", "tones", C::ktones, 4); choice ("kaleidoscope", "colours", C::kcolour, 4); choice ("kaleidoscope", "sway with", C::kpsyon, 4);
    choice ("kaleidoscope", "trail kind", C::ktrails, 2);
    for (int k : { F::zhue, F::ztint, F::zpsy, F::zplfo, F::zprate, F::zpsway, F::zwash, F::zpetals, F::ztwist, F::zpoint, F::zopen,
                   F::zspin, F::zidle, F::zspeed, F::zlunge, F::ztrails, F::zlight, F::zfrost, F::zlead })
        fader ("lotus", k);
    choice ("lotus", "look", C::zsurface, 3); choice ("lotus", "petals", C::zform, 3);
    choice ("lotus", "tones", C::ztones, 4); choice ("lotus", "colours", C::zcolour, 4); choice ("lotus", "sway with", C::zpsyon, 4);
    choice ("lotus", "trail kind", C::ztrails, 2);
    for (int k : { F::phue, F::ptint, F::ppsy, F::pplfo, F::pprate, F::ppsway, F::pash, F::psize, F::poff, F::pvis, F::phaze, F::pamt, F::pdent,
                   F::prise, F::pswirl, F::pwisp, F::pwind, F::pspin, F::pidle, F::ppuff, F::ptrails, F::phang, F::psmoke, F::pfeed, F::preach })
        fader ("picture", k);
    choice ("picture", "look", C::psurface, 3); choice ("picture", "the shape", C::pform, 4); choice ("picture", "mirror", C::pmirror, 5);
    choice ("picture", "smoke from", C::psrc, 3); choice ("picture", "smoke will", C::pdir, 3);
    choice ("picture", "tones", C::ptones, 4); choice ("picture", "smoke colour", C::pcolour, 2); choice ("picture", "sway with", C::ppsyon, 4);
    choice ("picture", "trail kind", C::ptrails, 2);
    for (int k : { F::vhue, F::vtint, F::vpsy, F::vwash, F::vsplit, F::vscram, F::vburn, F::vstreak, F::vkey,
                   F::vpix, F::vdet, F::vsize, F::vbend, F::vevo, F::vdetune, F::vdwell, F::vslew, F::vgrid,
                   F::vtear, F::vfold, F::vsteps, F::vtrack, F::vsmear, F::vpink, F::vstk, F::vrain, F::vnoise, F::vjit, F::vhead, F::vflag, F::vzone, F::vvary,
                   F::vroll, F::vdrift, F::vhold, F::vsync, F::vmelt, F::vhook, F::vbars, F::voften,
                   F::vchroma, F::vage, F::vsig, F::vclog, F::vhum, F::vlock, F::vpull, F::vclock, F::vshut,
                   F::vtrails, F::vcurve, F::vscan, F::vmask, F::vglow, F::vlace, F::vglass, F::vbleed, F::vghost, F::vsnow, F::vring })
        fader ("tv", k);
    choice ("tv", "look", C::vsurface, 3); choice ("tv", "channel", C::vform, 7); choice ("tv", "screen", C::vaspect, 2);
    choice ("tv", "figure", C::vfig, 5); choice ("tv", "pattern", C::vpat, 5); choice ("tv", "mirror", C::vmirror, 5);
    choice ("tv", "tape", C::vtape, 3); choice ("tv", "fields", C::vfshape, 4); choice ("tv", "lines", C::vlshape, 4);
    choice ("tv", "tones", C::vtones, 4); choice ("tv", "colours", C::vcolour, 4); choice ("tv", "trail kind", C::vtrails, 2);
    // Added later, so they sit after everything that was there before
    for (int k : { F::iplfo, F::iprate, F::ipsway, F::iwash, F::ihitk, F::idry, F::ipig, F::iwhirl, F::imorph, F::ilows }) fader ("ink", k);
    choice ("ink", "colours", C::icolour, 4); choice ("ink", "sway with", C::ipsyon, 4); choice ("ink", "hit", C::ihit, 3); choice ("ink", "ink from", C::isrc, 5);
    for (int k : { F::lplfo, F::lprate, F::lpsway, F::lwash, F::lhitk, F::lthick, F::lstr }) fader ("liquid", k);
    choice ("liquid", "colours", C::lcolour, 4); choice ("liquid", "sway with", C::lpsyon, 4); choice ("liquid", "hit", C::lhit, 3);
    for (int k : { F::bplfo, F::bprate, F::bpsway, F::bwash, F::bhitk, F::bage, F::bwither, F::blean, F::bsap }) fader ("bloom", k);
    choice ("bloom", "colours", C::bcolour, 4); choice ("bloom", "sway with", C::bpsyon, 4); choice ("bloom", "hit", C::bhit, 3); choice ("bloom", "grows from", C::broot, 4);
    for (int k = F::whue; k <= F::wtshift; ++k) fader ("inkwell", k);
    for (int k = F::f_gill; k <= F::f_sharp; ++k) fader ("forest", k);
    choice ("forest", "look", C::flook, 5); choice ("forest", "form", C::fform, 6); choice ("forest", "caps", C::fcap, 9); choice ("forest", "trees", C::ftree, 8);
    choice ("forest", "water", C::fwater, 17); choice ("forest", "place", C::fplace, 17); choice ("forest", "places geometry", C::fpgeo, 2); choice ("forest", "leaf shadows", C::fleafsh, 2); choice ("forest", "sharpness", C::fqual, 6); choice ("forest", "picture shape", C::fshape, 4);
    choice ("forest", "mushrooms pulse", C::fpulse1, 4); choice ("forest", "small plants pulse", C::fpulse2, 4); choice ("forest", "ivy and roots pulse", C::fpulse3, 4);
    choice ("forest", "vines and lanterns pulse", C::fpulse4, 4); choice ("forest", "embers pulse", C::fpulse5, 4);
    choice ("forest", "rim with", C::fwith1, 5); choice ("forest", "spots with", C::fwith2, 5); choice ("forest", "cap with", C::fwith3, 5); choice ("forest", "gills with", C::fwith4, 5);
    choice ("inkwell", "look", C::wsurface, 6); choice ("inkwell", "the ink", C::wform, 5); choice ("inkwell", "tones", C::wtones, 4);
    choice ("inkwell", "outside light", C::wltype, 5); choice ("inkwell", "glow", C::wglow, 6); choice ("inkwell", "which ink", C::wgwho, 5);
    choice ("inkwell", "trail kind", C::wtrail, 4); choice ("inkwell", "glow comes in on", C::wlfrom, 3); choice ("inkwell", "through", C::wgobo, 5);
    choice ("inkwell", "mirrors", C::wmtype, 6); choice ("inkwell", "copies", C::wflip, 3); choice ("inkwell", "mix like", C::wmix, 3);
    choice ("inkwell", "also from", C::wsrc, 4); choice ("inkwell", "aim", C::wside, 2); choice ("inkwell", "plumes lit by", C::wplby, 5);
    for (int k : { F::vvspeed, F::vvbright, F::vvtint, F::vvpump, F::vvjump }) fader ("tv", k);      // the video channel
    choice ("tv", "video fit", C::vvfit, 2);
    choice ("inkwell", "picture use", C::wpuse, 5); choice ("inkwell", "flash on", C::wpon, 3); choice ("inkwell", "picture mirrors", C::wpmir, 5);
    for (int i = 0; i < numMacros; ++i)
    {
        P p; p.group = "macros"; p.name = "macro " + juce::String (i + 1); p.target = { AutoTarget::vis, 4, i };
        out.push_back (p);
    }
    for (int s = 0; s < numSources; ++s)
        for (int d = 0; d < numDests; ++d)
        {
            P p; p.group = "routing"; p.name = sourceNames[s] + " to " + destNames[d];
            p.target = { AutoTarget::vis, 2, routeParam (s, d) };
            out.push_back (p);
        }
    return out;
}

void Visualiser::applyAutomation()
{
    if (! ctx.project.visTrack || ctx.project.visLanes.empty()) return;
    const double beat = ctx.engine.getPosition();
    bool moved = false;
    for (auto& lane : ctx.project.visLanes)
    {
        if (! lane.plays()) continue;
        const float raw = lane.raw (Auto::valueAt (lane.points, beat));
        float was = 0.0f;
        if (! readSetting (settings, lane.target, was) || std::abs (was - raw) < 1.0e-5f) continue;
        writeSetting (settings, lane.target, raw);
        writeSetting (seen, lane.target, raw);       // the lane moved it, not a hand
        moved = true;
    }
    // The picture takes every new value at once. The panel's own drawing of the controls is costly (every card is
    // drawn again), so while a lane is moving them it follows about eight times a second, and once more when the lane rests.
    static juce::uint32 lastPanel = 0; static bool panelDue = false;
    const juce::uint32 nowMs = juce::Time::getMillisecondCounter();
    if (moved)
    {
        const juce::SpinLock::ScopedLockType lock (sharedLock);
        shared = settings;
        panelDue = true;
    }
    if (! panelDue || nowMs - lastPanel < 125) return;
    panelDue = false; lastPanel = nowMs;
    markAll();
    if (view == full && ! maximised) repaint();
}

void Visualiser::reportTouches()
{
    if (! ctx.project.visTrack) { seen = settings; return; }
    std::vector<std::pair<AutoTarget, float>> moved;
    for (int i = 0; i < F::count; ++i)
        if (! juce::approximatelyEqual (settings.v[(size_t) i], seen.v[(size_t) i])) moved.push_back ({ { AutoTarget::vis, 0, i }, settings.v[(size_t) i] });
    for (int i = 0; i < C::count; ++i)
        if (settings.w[(size_t) i] != seen.w[(size_t) i]) moved.push_back ({ { AutoTarget::vis, 1, i }, (float) settings.w[(size_t) i] });
    for (int s = 0; s < numSources; ++s)
        for (int d = 0; d < numDests; ++d)
            if (! juce::approximatelyEqual (settings.route[(size_t) s][(size_t) d], seen.route[(size_t) s][(size_t) d]))
                moved.push_back ({ { AutoTarget::vis, 2, routeParam (s, d) }, settings.route[(size_t) s][(size_t) d] });
    if (settings.style != seen.style) moved.push_back ({ { AutoTarget::vis, 3, 0 }, (float) settings.style });
    for (int i = 0; i < numMacros; ++i)
        if (! juce::approximatelyEqual (settings.mac[(size_t) i].v, seen.mac[(size_t) i].v)) moved.push_back ({ { AutoTarget::vis, 4, i }, settings.mac[(size_t) i].v });
    seen = settings;
    for (auto& [t, raw] : moved) ctx.paramTouched (AppContext::visSlot, t, raw);
}

bool Visualiser::probeLane (const Hit& h, juce::Point<float> at)
{
    if (! h.setting || (h.drag == nullptr && h.click == nullptr)) return false;
    // Run the control on marked values, see which one it wrote, then put everything back
    const auto before = settings;
    const auto lastBefore = last;
    constexpr float mark = -7.0f;
    for (auto& x : settings.v) x = mark;
    for (auto& x : settings.w) x = (int) mark;
    for (auto& row : settings.route) for (auto& x : row) x = mark;
    for (auto& m : settings.mac) m.v = mark;
    probing = true;
    if (h.click != nullptr) h.click();
    if (h.drag != nullptr) h.drag (at.x, at.y);
    probing = false;
    AutoTarget found;
    for (int i = 0; i < F::count && ! found.valid(); ++i) if (! juce::approximatelyEqual (settings.v[(size_t) i], mark)) found = { AutoTarget::vis, 0, i };
    for (int i = 0; i < C::count && ! found.valid(); ++i) if (settings.w[(size_t) i] != (int) mark) found = { AutoTarget::vis, 1, i };
    for (int s = 0; s < numSources && ! found.valid(); ++s)
        for (int d = 0; d < numDests && ! found.valid(); ++d)
            if (! juce::approximatelyEqual (settings.route[(size_t) s][(size_t) d], mark)) found = { AutoTarget::vis, 2, routeParam (s, d) };
    if (! found.valid() && settings.style != before.style) found = { AutoTarget::vis, 3, 0 };
    for (int i = 0; i < numMacros && ! found.valid(); ++i) if (! juce::approximatelyEqual (settings.mac[(size_t) i].v, mark)) found = { AutoTarget::vis, 4, i };
    settings = before;
    last = lastBefore;
    cell = {};
    {
        const juce::SpinLock::ScopedLockType lock (sharedLock);
        shared = settings;
    }
    repaint();
    if (! found.valid()) return false;
    ctx.showLane (AppContext::visSlot, found);
    return true;
}
