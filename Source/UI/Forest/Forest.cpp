#include "Forest.h"
#include <juce_opengl/juce_opengl.h>
#include <cstring>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <set>
#include <map>
#include <pthread.h>
#include <thread>
#include <memory>
#include "ForestMath.h"
#include "ForestData.h"

using namespace juce::gl;

namespace Forest
{
struct LookDef { const char* name; const char* note; float moon[3], mk; bool low; float skyA[3], skyB[3], ambS[3], ambG[3], fog[3], fog2[3], shaft[3], capDark, exp, hue, neon, spotK; };
struct FormDef { const char* name; const char* note; float f[6]; };
struct Quality { float s; bool taa, shadow; int shEvery; float ao, pom, steps, ssr, shaftSteps; };
#define FOREST_TABLES 1
#include "ForestTables.inc"
#include "ForestShaders.inc"

struct ShapeGL { GLuint vao = 0, vb = 0, ib = 0, inst = 0; GLenum type = GL_UNSIGNED_SHORT; int n = 0, count = 0; };
struct WaterGL { GLuint vao = 0, buf = 0; std::vector<uint8_t> dtex; };
struct ChunkGL { GLuint vao = 0, vb = 0; ShapeGL roots; };

struct Engine
{
#include "ForestWorld.inl"
#include "ForestChunks.inl"
#include "ForestGL.inl"
#include "ForestApp.inl"
#include "ForestRender.inl"
};

static const char* const keys[] = {
   #define X(key, def, label, card, drawing) #key,
    FOREST_FADERS (X)
   #undef X
};
static const char* const labels[] = {
   #define X(key, def, label, card, drawing) label,
    FOREST_FADERS (X)
   #undef X
};
static const char* const cards[] = {
   #define X(key, def, label, card, drawing) card,
    FOREST_FADERS (X)
   #undef X
};
static const float defaults[] = {
   #define X(key, def, label, card, drawing) def,
    FOREST_FADERS (X)
   #undef X
};
static bool inRange (int i) { return i >= 0 && i < K::count; }
const char* faderKey (int i)     { return inRange (i) ? keys[i] : ""; }
const char* faderLabel (int i)   { return inRange (i) ? labels[i] : ""; }
const char* faderCard (int i)    { return inRange (i) ? cards[i] : ""; }
float faderDefault (int i)       { return inRange (i) ? defaults[i] : 0.0f; }
float lookValue (int look, int i) { return inRange (i) && look >= 0 && look < numLooks ? LOOK_V[look][i] : faderDefault (i); }
const char* lookNote (int look)  { return look >= 0 && look < numLooks ? LOOKS[look].note : ""; }
const char* formNote (int form)  { return form >= 0 && form < numForms ? FORMS[form].note : ""; }
const char* placeName (int place)
{
    static const char* const names[numPlaces] = { "grove", "pine hollow", "clearing", "fern gully", "giant grove", "boulder field", "swamp", "village", "pools", "tree tunnel", "ruins", "root tunnels", "springs", "gardens" };
    return place >= 0 && place < numPlaces ? names[place] : "";
}

struct Scene::Impl { Engine e; bool made = false; };
Scene::Scene() {}
Scene::~Scene() {}

bool Scene::create (juce::String& error)
{
    impl = std::make_unique<Impl>(); Engine& e = impl->e;
    static_assert (sizeof (Engine::Vals) == sizeof (float) * (size_t) K::count, "one float for each fader");
    {
        juce::MemoryInputStream packed (ForestData::ForestMeshes_bin, (size_t) ForestData::ForestMeshes_binSize, false);
        juce::GZIPDecompressorInputStream unpack (&packed, false, juce::GZIPDecompressorInputStream::gzipFormat);
        juce::MemoryBlock raw; unpack.readIntoMemoryBlock (raw);
        std::vector<uint8_t> bytes ((const uint8_t*) raw.getData(), (const uint8_t*) raw.getData() + raw.getSize());
        if (! e.loadShapes (std::move (bytes))) { error = "forest: its shapes could not be read"; impl.reset(); return false; }
    }
    glGenVertexArrays (1, &e.emptyVAO);
    const bool ok = e.makeTextures() && e.makePrograms();
    if (! ok || ! e.glError.empty()) { error = e.glError.empty() ? "forest: could not start" : juce::String (e.glError); destroy(); return false; }
    e.makeMeshes();
    impl->made = true;
    return true;
}

void Scene::destroy()
{
    if (impl == nullptr) return;
    Engine& e = impl->e;
    for (auto& kv : e.chunks) e.freeChunk (*kv.second);
    e.releaseWaters(); e.freeTargets(); e.freeOut();
    for (auto& s : e.MESH) e.freeMesh (s.gl);
    for (auto& m : e.farGL) e.freeMesh (m);
    for (GLuint* t : { &e.texA, &e.texN, &e.texC, &e.wdTex, &e.shTex.id }) if (*t) glDeleteTextures (1, t);
    if (e.fSh.id) glDeleteFramebuffers (1, &e.fSh.id);
    for (GLuint* b : { &e.lightBuf, &e.terrainIB, &e.zeroInst }) if (*b) glDeleteBuffers (1, b);
    for (GLuint* v : { &e.lightVAO, &e.emptyVAO }) if (*v) glDeleteVertexArrays (1, v);
    for (Engine::Prog* p : { &e.PR.obj, &e.PR.ter, &e.PR.sh, &e.PR.light, &e.PR.pl, &e.PR.water, &e.PR.atmo, &e.PR.part, &e.PR.taa, &e.PR.shaft, &e.PR.blur, &e.PR.down, &e.PR.up, &e.PR.post, &e.PR.ups, &e.PR.cas }) if (p->p) glDeleteProgram (p->p);
    impl.reset();
}

unsigned int Scene::frame (const Params& p, float dt, int width, int height)
{
    if (impl == nullptr || ! impl->made) return 0;
    return impl->e.step (p, (double) dt, width, height);
}

juce::String Scene::status() const { return impl != nullptr ? juce::String (placeName (impl->e.W.pn)) : juce::String(); }
}
