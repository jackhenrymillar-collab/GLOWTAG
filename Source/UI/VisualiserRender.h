#pragma once

#include "Visualiser.h"
#include "VisualiserVideo.h"
#include "Forest/Forest.h"
#include "../Engine/VisListener.h"
#include <map>
#include <string>

// The drawing side of the visualiser. Lives on the graphics thread: every frame it reads what the
// listener found, works out the six reactions, and draws the chosen mode.
namespace Vis
{
class Renderer
{
public:
    struct Out { unsigned int framebuffer; int x, y, w, h; float gain; };   // where the finished picture goes, in pixels

    void create (juce::String& error);
    void destroy();
    void frame (const Settings&, VisListener&, double latencySeconds, const Out&, juce::Point<float> drag, Readout&, const std::shared_ptr<const Picture>&);
    bool ok = false;
    float forestStart = -1.0f, forestCam[6] = {}; bool forestCamOn = false;     // for checks: where to stand in the forest, and a camera off the path
    std::shared_ptr<VideoLoop> video;           // the film the tv's video channel plays, if one is loaded (set before each frame)

private:
    struct Program
    {
        unsigned int id = 0;
        std::map<std::string, int> locations;
        bool build (const char* fragment, juce::String& error);
        int u (const char* name);
    };
    struct Target
    {
        unsigned int tex = 0, fbo = 0;
        int w = 0, h = 0;
        void make (int width, int height);
        void release();
    };
    struct Splat { float x, y, r, amount; float colour[3]; };
    struct Onset { double time; float strength, phase; };
    struct Edge { bool high = false; double time = -9.0; };

    void analyse (float dt, const Settings&, VisListener&, double latency, Readout&);
    void fire (int kind, float rel, const Settings&, Readout&);
    void hitSignal (int source, float strength, const Settings&);
    void burst (float strength, const Settings&);
    void common (Program&, const Settings&, float aspect);
    void trailOut (int W, int H, float dt, float aspect, float amount, bool echo, float psy, float zoom, const Out&);
    void ensureSim (float aspect);
    void ensureTrail (int w, int h);

    void usePicture (const std::shared_ptr<const Picture>&);
    void clearSim();

    Program inkStep, inkShow, trail, liquidProg, sandProg, bloomStep, bloomShow, kalProg, lotusProg, picStep, picShow, tvSrc, tvShow, out;
    Target sim[2], trails[2], fresh;
    int simIndex = 0, trailIndex = 0;
    unsigned int vao = 0, vbo = 0;

    double T = 0.0, lastTime = 0.0, lastTransient = -9.0, sandTime = -9.0, bloomTime = 0.0, levelTime = 0.0;
    float ph = 0.0f, theta = 0.0f, omega = 0.0f, spinRate = 0.0f, fluidRate = 0.0f, twist = 0.0f, echoTime = 0.0f;
    float liquidPhase = 0.0f, liquidLast = -1.0f, bloomSteps = 0.0f;
    int sandA = 0, sandB = 1, sandCount = 0, lastStyle = -1;
    bool seed = true;
    std::array<float, numSources> signal {};
    std::array<float, numDests> reaction {};
    std::array<Edge, numSources> edges;
    float band[3] = {}, peak[3] = { 0.12f, 0.12f, 0.12f }, level = 0.0f;
    VisListener::Bands rawBands { 0.0, 0.0f, 0.0f, 0.0f };
    std::vector<VisListener::Hit> hitQueue;
    std::vector<VisListener::Bands> bandQueue;
    std::vector<Splat> splats;
    std::vector<Onset> onsets;
    juce::Random random;

    // Kaleidoscope, lotus and picture hear the music slowed right down (about half a second to rise, over a
    // second to fall), so it moves them without flashing. Each also keeps where its colour changes and its
    // psychedelic swing have got to.
    struct Slow
    {
        float sb[3] = {}, level = 0.0f, hit = 0.0f, hitEased = 0.0f;
        float lfo = 0.0f, psyNow = 0.0f, psyPhase = 0.0f;
        float swaps = 0.0f, swapEased = 0.0f, flow = 0.0f;
        void follow (float dt, const float* bandsNow, float levelNow);
        float psy (float dt, float base, float lfoDepth, float rate, float sway, int swayWith);
        void colours (float dt, float wash);
    };
    struct { Slow s; float turn = 0.0f, turnTo = 0.0f, phase = 0.0f, dir = 1.0f, flash = 0.0f; int count = 0; } kal;
    struct { Slow s; float push = 0.0f, speed = 0.0f, depth = 0.0f, wind = 0.0f, ring = 0.0f, colour = 0.0f; } lot;
    struct { Slow s; float puff = 0.0f, angle = 0.0f, lastTheta = 0.0f, beat = 0.0f, beatSpeed = 0.0f, dragX = 0.0f, dragY = 0.0f; double lastTime = -9.0; bool dragging = false; } pic;
    // Ink, liquid and bloom keep the same slowed-down sound for their colours, and each its own extras
    struct Stroke { float x0 = 0.0f, y0 = 0.0f, dx = 0.0f, dy = 0.0f, length = 0.0f; double from = -99.0; };
    struct
    {
        Slow s;
        float whirlPhase = 0.0f, whirlKick = 0.0f, whirlSpeed = 0.0f, dir = 1.0f, morphPhase = 0.0f, lows = 0.0f;
        int count = 0;
        float ripple[4] = { 0.0f, 0.0f, 9.0f, 0.0f };      // where, how old, how strong
        float saved[3] = {};                                // falling drops: ink saved up by each dropper
        Stroke strokes[3];
    } inkMore;
    struct { Slow s; float kick = 0.0f; float pos[12][2] = {}; bool placed[12] = {}; } liq;
    struct { Slow s; float quiet = 0.0f, quietFor = 0.0f, cx = 0.5f, cy = 0.5f; double heard = -99.0; } blm;
    float moreColours (Program&, Slow&, const Settings&, float dt, int psyKey, int lfoKey, int rateKey, int swayKey, int washKey, int withKey, int colourKey, Readout&);
    void inkLow (float strength, const Settings&);
    juce::Point<float> inkAt (int kind, const Settings&);
    void inkBurst (float strength, const Settings&);
    // TV: an analog set. Its picture is worked out small (one texel is one visible pixel) and kept between
    // frames for the afterglow and the feedback channel; a second pass puts it through tape, aerial, set and tube.
    struct Tv
    {
        Slow s;
        float rollTo = 0.0f, roll = 0.0f, rollCount = 0.0f;         // whole frames the picture has rolled (target, eased); hits count towards the next
        float scope = 0.0f, nudge = 0.0f, nudgeEased = 0.0f;        // the scope's slow phase, and the hits that push it round
        float drift = 0.0f, feedback = 0.0f, glitchTime = 0.0f, glitchKick = 0.0f;
        int form = -1, frames = 0;
        float clog = 0.0f;                                          // builds as the tape runs; a hit knocks it clear
        struct { float hue = 0.0f, dir = 1.0f, lost = 0.0f; } colour;                              // the colour reference drifts, snaps back, and drops out
        struct { double from = -9.0; float length = 0.0f, pos = 0.0f, speed = 0.0f, count = 2.0f, seed = 0.0f; } shuttle;
        struct { float knock = 0.0f, tension = 0.0f, tracking = 0.0f, y = 0.3f; } tape;         // the transport: tracking error and tension
        struct { float skew = 0.0f, skewSpeed = 0.0f, hold = 0.0f, y = 0.0f, ySpeed = 0.0f; } sync;   // the set's lock on the picture
        struct Streak { float y; double time; float x, size; };
        struct Event { int type; double time; float length, y, height, push, slant, seed; };
        std::vector<Streak> streaks;                                // vhs: bright streaks that hits add
        std::vector<Event> events;                                  // disturbances: melt, hooks, bars, shear
        std::vector<float> trace;                                   // the scope's beam, as points
        float traceLength = 0.0f;
    } tv;
    Target tvPicture[2], tvBeam;
    unsigned int videoTex = 0;                  // the film's newest frame
    VideoLoop* videoShown = nullptr;            // whose frame that is
    bool videoFilled = false;
    bool takeVideoFrame();
    int tvIndex = 0;
    unsigned int beamProgram = 0, beamVao = 0, beamVbo = 0;
    int beamEnergy = -1;
    void ensureTv (int w, int h);
    void tvStreak (float size);
    void tvEvent (float strength, const Settings&);
    void tvUnlock (float strength);
    void tvFigure (const Settings&, float pictureAspect, int gw, int gh);
    void drawTv (const Settings&, float dt, int W, int H, float aspect, const Out&, Readout&);

    // Inkwell: real fluid ink (velocity, pressure, dye) worked out small, then shown through its mirrors with the
    // ink as its own light. The macros (any mode) are applied to a copy of the settings before anything reads them.
    struct InkDrop { float x, y, r, a, ch[3], vx, vy, lit; };
    struct InkPlume { float x, y, dx, dy, ch[3], t, life, s, lit; };
    struct
    {
        float gph = 0.0f, gpk = 0.0f, gw[3] = { 1.0f, 1.0f, 1.0f }, sb[3] = {}, lo = 0.0f, lev = 0.0f, tw = 0.0f, tv = 0.0f, turn = 0.0f, wd = 1.0f;
        float acc = 0.0f, mc[2] = {}, hd = 0.0f, echo = 0.0f, dq[2] = {}, sacc[3] = {}, aacc = 0.0f, env = 0.0f, eh = 0.0f, cph = 0.0f, plev = 0.0f, lit = 0.0f, facc = 0.0f;
        int wn = 0;
        bool seed = true, dragging = false;
        std::vector<InkDrop> q;
        std::vector<InkPlume> plumes;
        std::vector<std::array<float, 4>> edges;     // points on the picture's outline (u, v) and the way out from each
        const Picture* edgesFor = nullptr;
    } iw;
    Program iwVelProg, iwJacProg, iwProjProg, iwDyeProg, iwShowProg, iwTrailProg;
    Target iwVel[2], iwPr[2], iwDye[2];
    int iwV = 0, iwP = 0, iwD = 0;
    Settings withMacros;
    std::array<float, numMacros> macEff {};
    void ensureInkwell (float aspect);
    void iwSplat (float x, float y, float r, float a, const float* ch, float vx = 0.0f, float vy = 0.0f);
    void iwChannel (float* ch);
    void iwEmit (float dt, float sw, int form, const Settings&);
    void iwRing (float strength, const Settings&);
    void iwPlume (float x, float y, float angle, const float* ch, float strength, const Settings&, float lit = 0.0f);
    void iwCentre (int band, float strength, const Settings&);
    void iwAnywhere (float strength, const Settings&);
    void iwSources (float dt, const Settings&);
    int iwUse (const Settings&) const;
    void iwFlash (float strength, const Settings&);
    void iwBurst (float strength, const Settings&);
    void iwLow (float strength, const Settings&);
    juce::Point<float> iwMap (float x, float y, const Settings&);
    int iwPieces (const Settings&) const;
    int iwMirror (const Settings&) const;
    float iwZoom (const Settings&) const;
    void drawInkwell (const Settings&, float dt, int W, int H, float aspect, const Out&, juce::Point<float> drag);

    // Forest: a 3D scene of its own (Source/UI/Forest), drawn to a texture and then put on the screen in the picture
    // shape that was chosen (the window's own, 16:9, 21:9 or 32:9)
    std::unique_ptr<Forest::Scene> forestScene;
    bool forestFailed = false;
    float forestHit = 0.0f;
    Program forestOut;
    void drawForest (const Settings&, float dt, const Out&, Readout&);

    std::shared_ptr<const Picture> picture;     // the one whose textures are on the card
    unsigned int picTex = 0, picDistTex = 0;
};
}
