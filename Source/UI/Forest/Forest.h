#pragma once

// Forest: an endless walk through a glowing mushroom forest, drawn as a real 3D scene (land, water, trees,
// mushrooms, lights, mist). It was settled as a browser mockup first (tools/visualiser/forest); the land and what
// grows on it are ported from that file by file, and its shapes, shaders and control tables are made from the
// mockup's own files by tools/visualiser/forest/bake.js, so the app shows the same forest.
#include <juce_core/juce_core.h>
#include <memory>
#include "ForestTables.inc"

namespace Forest
{
    struct K { enum : int {
       #define X(key, def, label, card, drawing) key,
        FOREST_FADERS (X)
       #undef X
        count }; };

    const char* faderKey (int);
    const char* faderLabel (int);
    const char* faderCard (int);                   // which card of the panel it sits on
    float faderDefault (int);
    float lookValue (int look, int fader);         // where a look puts each fader
    const char* lookNote (int look);
    const char* formNote (int form);
    constexpr int numLooks = 5, numForms = 6, numPlaces = 14;
    const char* placeName (int place);

    // Everything the scene is told each frame
    struct Params
    {
        float v[K::count];
        int look = 0, form = 0;
        int cap = 0, tree = 0;                      // 0 mixed, else one kind only
        int water = 0;                              // 0 as it comes, 1-6 a pond, 7-12 a creek, 13 lake, 14 marsh, 15 river, 16 great lake
        int place = 0;                              // 0 as they come, else one place only
        bool leafShadows = true;                    // leaves and fronds shadow each other under the upward festival lamps
        bool placeGeometry = true;                  // a place may set its own water and such (the light festival's flat, dark water)
        int quality = 0;                            // 0 auto, 1 low, 2 medium, 3 high, 4 extra high, 5 native (every pixel of the screen)
        int pulse[5] = { 0, 0, 0, 0, 0 };           // mushrooms, small plants, ivy and roots, vines and lanterns, embers: steady, breathe, beat, shockwave
        int glowWith[4] = { 0, 3, 0, 4 };           // rim, spots, cap, gills: off, lows, mids, highs, loudness
        float lo = 0, mid = 0, hi = 0;              // the music right now, each 0 to 1
        float hit = 0;                              // a low hit this frame, 0 or its strength
        bool testCamera = false; float camera[6] = {};      // for checks: x, eye height, z, look-at x, dy, z
        float startAt = -1;                         // for checks: where along the path to stand
    };

    class Scene
    {
    public:
        Scene();
        ~Scene();
        bool create (juce::String& error);          // on the graphics thread
        void destroy();
        // Draws one frame at about (width x height) scaled by the quality, and gives the texture it is in
        unsigned int frame (const Params&, float dt, int width, int height);
        juce::String status() const;                // which place the walk is in
    private:
        struct Impl;
        std::unique_ptr<Impl> impl;
    };
}
