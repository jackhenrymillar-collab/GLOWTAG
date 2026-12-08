#include "VisualiserRender.h"
#include "VisualiserShaders.inc"

using namespace juce::gl;

namespace Vis
{
static float clamp01 (float v) { return juce::jlimit (0.0f, 1.0f, v); }

//==============================================================================
// Settings

static const float faderDefaults[] = {
   #define X(name, def, label, fmt) def,
    VIS_FADERS (X)
   #undef X
};
static const char* const faderNames[] = {
   #define X(name, def, label, fmt) #name,
    VIS_FADERS (X)
   #undef X
};
static const char* const faderLabels[] = {
   #define X(name, def, label, fmt) label,
    VIS_FADERS (X)
   #undef X
};
static const char* const faderFormats[] = {
   #define X(name, def, label, fmt) #fmt,
    VIS_FADERS (X)
   #undef X
};
static const int choiceDefaults[] = {
   #define Y(name, def) def,
    VIS_CHOICES (Y)
   #undef Y
};
static const char* const choiceNames[] = {
   #define Y(name, def) #name,
    VIS_CHOICES (Y)
   #undef Y
};
static const char* const styleNames[] = { "ink", "liquid", "sand", "bloom", "kaleido", "lotus", "picture", "tv", "inkwell", "forest" };

const char* faderLabel (int fader) { return faderLabels[fader]; }
int faderByName (const juce::String& name) { for (int i = 0; i < F::count; ++i) if (name == faderNames[i]) return i; return -1; }

// The psychedelic LFO: one swing takes 60 seconds at the bottom of its fader, down to 2 at the top
static float lfoSeconds (float v) { return 60.0f * std::pow (1.0f / 30.0f, v); }

juce::String faderText (int fader, float v)
{
    const juce::String f (faderFormats[fader]);
    if (f == "hue") return juce::String (juce::roundToInt (v * 360.0f)) + juce::String::fromUTF8 ("\xc2\xb0");
    if (f == "mp") return juce::String (juce::roundToInt (2.0f + v * 14.0f));
    if (f == "deg") return juce::String (juce::roundToInt (v * 180.0f)) + juce::String::fromUTF8 ("\xc2\xb0");
    if (f == "dir")
    {
        const int d = juce::roundToInt (v * 360.0f) % 360;
        static const char* const ways[] = { "up", "right", "down", "left" };
        return d % 90 == 0 ? juce::String (ways[d / 90]) : juce::String (d) + juce::String::fromUTF8 ("\xc2\xb0");
    }
    if (f == "seg") return juce::String (juce::roundToInt (3.0f + v * 9.0f));
    if (f == "vort") return juce::String (juce::roundToInt (v * 6.0f));
    if (f == "cnt") return juce::String (4 + juce::roundToInt (v * 8.0f));
    if (f == "lfo") { const float sec = lfoSeconds (v); return (sec < 10.0f ? juce::String (sec, 1) : juce::String (juce::roundToInt (sec))) + " s"; }
    if (f == "rate") return juce::String (videoRate (v), 2) + "x";
    if (f == "ms") { const int m = juce::roundToInt ((v - 0.5f) * 160.0f); return (m > 0 ? "+" : "") + juce::String (m) + " ms"; }
    return juce::String (juce::roundToInt (v * 100.0f)) + "%";
}

void Settings::resetWiring()
{
    for (auto& row : route) row.fill (0.0f);
    route[sBig][dPulse] = 1.0f;  route[sLow][dPulse] = 0.4f;
    route[sBig][dFlash] = 1.0f;  route[sSnare][dFlash] = 0.6f;
    route[sBig][dSpin] = 1.0f;
    route[sBig][dStir] = 1.0f;   route[sLow][dStir] = 1.0f;
    route[sBig][dBurst] = 1.0f;
    route[sLevel][dLight] = 0.32f;           // inkwell's glow follows the loudness gently (as Jack set it in the mockup)
}

const Settings::Map* Settings::mapOf (int key, int* which) const
{
    for (int i = 0; i < numMacros; ++i)
        for (auto& m : mac[(size_t) i].maps)
            if (m.key == key) { if (which != nullptr) *which = i; return &m; }
    return nullptr;
}

void Settings::applyMacros (const std::array<float, numMacros>& effective)
{
    for (int i = 0; i < numMacros; ++i)
        for (auto& m : mac[(size_t) i].maps)
            if (m.key >= 0 && m.key < F::count) v[(size_t) m.key] = clamp01 (m.lo + (m.hi - m.lo) * effective[(size_t) i]);
}

void Settings::resetBands()
{
    bandHz = { { { 35.0f, 140.0f }, { 200.0f, 2000.0f }, { 3000.0f, 12000.0f } } };
}

void Settings::reset()
{
    for (int i = 0; i < F::count; ++i) v[(size_t) i] = faderDefaults[i];
    for (int i = 0; i < C::count; ++i) w[(size_t) i] = choiceDefaults[i];
    style = ink;
    for (auto& m : mac) m = {};
    resetWiring();
    resetBands();
}

juce::var Settings::toVar() const
{
    auto* o = new juce::DynamicObject();
    o->setProperty ("style", styleNames[juce::jlimit (0, numStyles - 1, style)]);
    auto* fv = new juce::DynamicObject();
    for (int i = 0; i < F::count; ++i) fv->setProperty (faderNames[i], v[(size_t) i]);
    auto* cv = new juce::DynamicObject();
    for (int i = 0; i < C::count; ++i) cv->setProperty (choiceNames[i], w[(size_t) i]);
    juce::Array<juce::var> wires;
    for (int s = 0; s < numSources; ++s)
        for (int d = 0; d < numDests; ++d)
            if (route[(size_t) s][(size_t) d] > 0.0f)
            {
                juce::Array<juce::var> wire;
                wire.add (s); wire.add (d); wire.add (route[(size_t) s][(size_t) d]);
                wires.add (wire);
            }
    o->setProperty ("faders", juce::var (fv));
    o->setProperty ("choices", juce::var (cv));
    o->setProperty ("wires", wires);
    juce::Array<juce::var> ranges;
    for (auto& b : bandHz) { juce::Array<juce::var> r; r.add (b[0]); r.add (b[1]); ranges.add (r); }
    o->setProperty ("bands", ranges);
    juce::Array<juce::var> macros;
    for (auto& m : mac)
    {
        auto* mo = new juce::DynamicObject();
        mo->setProperty ("v", m.v);
        juce::Array<juce::var> maps;
        for (auto& q : m.maps)
        {
            auto* qo = new juce::DynamicObject();
            qo->setProperty ("k", faderNames[q.key]);
            qo->setProperty ("lo", q.lo);
            qo->setProperty ("hi", q.hi);
            maps.add (juce::var (qo));
        }
        mo->setProperty ("maps", maps);
        macros.add (juce::var (mo));
    }
    o->setProperty ("macros", macros);
    return juce::var (o);
}

void Settings::fromVar (const juce::var& var)
{
    if (! var.isObject()) return;
    reset();
    for (int i = 0; i < numStyles; ++i)
        if (var["style"].toString() == styleNames[i]) style = i;
    for (int i = 0; i < F::count; ++i)
        if (var["faders"].hasProperty (faderNames[i])) v[(size_t) i] = clamp01 ((float) var["faders"][faderNames[i]]);
    for (int i = 0; i < C::count; ++i)
        if (var["choices"].hasProperty (choiceNames[i])) w[(size_t) i] = juce::jlimit (0, i >= C::flook ? 16 : 6, (int) var["choices"][choiceNames[i]]);      // the forest has more waters and places than any other choice has words
    if (auto* wires = var["wires"].getArray())
    {
        for (auto& row : route) row.fill (0.0f);
        for (auto& wire : *wires)
            if (wire.size() == 3)
            {
                const int s = wire[0], d = wire[1];
                if (s >= 0 && s < numSources && d >= 0 && d < numDests) route[(size_t) s][(size_t) d] = clamp01 ((float) wire[2]);
            }
    }
    if (auto* ranges = var["bands"].getArray())
        for (int k = 0; k < 3 && k < ranges->size(); ++k)
        {
            const auto& r = ranges->getReference (k);
            if (r.size() != 2) continue;
            const float a = juce::jlimit (lowestHz, highestHz / 1.25f, (float) r[0]);
            bandHz[(size_t) k] = { a, juce::jlimit (a * 1.25f, highestHz, (float) r[1]) };
        }
    // Songs saved before inkwell came have no light cable: give them the default one
    if (! var.hasProperty ("macros") && route[sLevel][dLight] <= 0.0f) route[sLevel][dLight] = 0.32f;
    if (auto* macros = var["macros"].getArray())
        for (int i = 0; i < numMacros && i < macros->size(); ++i)
        {
            const auto& m = macros->getReference (i);
            mac[(size_t) i].v = clamp01 ((float) m["v"]);
            if (auto* maps = m["maps"].getArray())
                for (auto& q : *maps)
                    for (int k = 0; k < F::count; ++k)
                        if (q["k"].toString() == faderNames[k] && mapOf (k) == nullptr)
                            mac[(size_t) i].maps.push_back ({ k, clamp01 ((float) q["lo"]), clamp01 ((float) q["hi"]) });
        }
}

// Kaleidoscope and lotus have no mirror of their own (their mirrors are their form), so they answer with ink's.
// TV does not spin: it answers with ink's spin and idle, which are not used while it is on show.
// Forest has none of these (its controls are all its own): it answers with ink's, which it never reads
int Settings::hueKey() const       { static const int k[] = { F::hue, F::lhue, F::shue, F::bhue, F::khue, F::zhue, F::phue, F::vhue, F::whue, F::hue };                         return k[style]; }
int Settings::tintKey() const      { static const int k[] = { F::tint, F::ltint, F::stint, F::btint, F::ktint, F::ztint, F::ptint, F::vtint, F::wtint, F::tint };                  return k[style]; }
int Settings::psyKey() const       { static const int k[] = { F::psy, F::lpsy, F::spsy, F::bpsy, F::kpsy, F::zpsy, F::ppsy, F::vpsy, F::wpsy, F::psy };                         return k[style]; }
int Settings::trailsKey() const    { static const int k[] = { F::trails, F::ltrails, F::strails, F::btrails, F::ktrails, F::ztrails, F::ptrails, F::vtrails, F::wtrails, F::trails };    return k[style]; }
int Settings::spinKey() const      { static const int k[] = { F::spin, F::lspin, F::sspin, F::bspin, F::kspin, F::zspin, F::pspin, F::spin, F::wspin, F::spin };                  return k[style]; }
int Settings::idleKey() const      { static const int k[] = { F::idle, F::lidle, F::sidle, F::bidle, F::kidle, F::zidle, F::pidle, F::idle, F::widle, F::idle };                  return k[style]; }
int Settings::tonesKey() const     { static const int k[] = { C::tones, C::ltones, C::stones, C::btones, C::ktones, C::ztones, C::ptones, C::vtones, C::wtones, C::tones };           return k[style]; }
int Settings::trailModeKey() const { static const int k[] = { C::trails, C::ltrails, C::strails, C::btrails, C::ktrails, C::ztrails, C::ptrails, C::vtrails, C::wtrail, C::trails };    return k[style]; }
int Settings::surfaceKey() const   { static const int k[] = { C::surface, C::lsurface, C::ssurface, C::bsurface, C::ksurface, C::zsurface, C::psurface, C::vsurface, C::wsurface, C::flook }; return k[style]; }
int Settings::mirrorKey() const    { static const int k[] = { C::mirror, C::lmirror, C::smirror, C::bmirror, C::mirror, C::mirror, C::pmirror, C::vmirror, C::wmtype, C::mirror };      return k[style]; }
int Settings::formKey() const      { static const int k[] = { C::form, C::lform, C::sform, C::btype, C::kform, C::zform, C::pform, C::vform, C::wform, C::fform };                  return k[style]; }

static juce::Colour hsl (float h, float s, float l)
{
    h = std::fmod (std::fmod (h, 360.0f) + 360.0f, 360.0f) / 360.0f;
    auto f = [&] (float n)
    {
        const float k = std::fmod (n + h * 12.0f, 12.0f), a = s * juce::jmin (l, 1.0f - l);
        return l - a * juce::jmax (-1.0f, juce::jmin (k - 3.0f, 9.0f - k, 1.0f));
    };
    return juce::Colour::fromFloatRGBA (f (0), f (8), f (4), 1.0f);
}

// One hue makes the whole palette: shades of it, or it with its complement, a split pair or a triad
std::array<juce::Colour, 3> Settings::palette (float shift) const
{
    const float h = v[(size_t) hueKey()] * 360.0f + shift, t = v[(size_t) tintKey()];
    switch (w[(size_t) tonesKey()])
    {
        case 0:  return { hsl (h, 0.95f, 0.5f), hsl (h - 60.0f * t, 0.9f, 0.58f), hsl (h + 22.0f * t, 0.95f, 0.46f) };
        case 2:  return { hsl (h, 0.92f, 0.56f), hsl (h + 150.0f, 0.92f, 0.55f), hsl (h + 210.0f, 0.92f, 0.58f) };
        case 3:  return { hsl (h, 0.92f, 0.56f), hsl (h + 120.0f, 0.92f, 0.55f), hsl (h + 240.0f, 0.92f, 0.58f) };
        default: return { hsl (h, 0.92f, 0.56f), hsl (h + 180.0f, 0.92f, 0.55f), hsl (h - 30.0f * t, 0.92f, 0.6f) };
    }
}

//==============================================================================
// Drawing

// The last step: the trails and the fresh picture together, darker towards the corners, dimmed when it sits behind the app
static const char* const outShader = R"GLSL(#version 330 core
in vec2 uv;out vec4 o;uniform sampler2D tex,cur;uniform float gain;
void main(){vec2 cc=uv-.5;o=vec4(max(texture(tex,uv).rgb,texture(cur,uv).rgb)*(1.-.55*dot(cc,cc))*gain,1.);})GLSL";

bool Renderer::Program::build (const char* fragment, juce::String& error)
{
    auto compile = [&] (GLenum type, const char* source) -> GLuint
    {
        const GLuint sh = glCreateShader (type);
        glShaderSource (sh, 1, &source, nullptr);
        glCompileShader (sh);
        GLint built = 0;
        glGetShaderiv (sh, GL_COMPILE_STATUS, &built);
        if (! built)
        {
            char log[1024] = {};
            glGetShaderInfoLog (sh, sizeof (log) - 1, nullptr, log);
            error << log << "\n";
        }
        return sh;
    };
    const GLuint vs = compile (GL_VERTEX_SHADER, VisShaders::VS), fs = compile (GL_FRAGMENT_SHADER, fragment);
    id = glCreateProgram();
    glAttachShader (id, vs);
    glAttachShader (id, fs);
    glBindAttribLocation (id, 0, "p");
    glLinkProgram (id);
    GLint linked = 0;
    glGetProgramiv (id, GL_LINK_STATUS, &linked);
    glDeleteShader (vs);
    glDeleteShader (fs);
    locations.clear();
    return linked != 0;
}

GLint Renderer::Program::u (const char* name)
{
    auto it = locations.find (name);
    if (it != locations.end()) return it->second;
    const GLint loc = glGetUniformLocation (id, name);
    locations[name] = loc;
    return loc;
}

void Renderer::Target::make (int width, int height)
{
    release();
    w = width; h = height;
    glGenTextures (1, &tex);
    glBindTexture (GL_TEXTURE_2D, tex);
    glTexImage2D (GL_TEXTURE_2D, 0, GL_RGBA16F, w, h, 0, GL_RGBA, GL_HALF_FLOAT, nullptr);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glGenFramebuffers (1, &fbo);
    glBindFramebuffer (GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D (GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
    glClearColor (0, 0, 0, 1);
    glClear (GL_COLOR_BUFFER_BIT);
}

void Renderer::Target::release()
{
    if (tex != 0) glDeleteTextures (1, &tex);
    if (fbo != 0) glDeleteFramebuffers (1, &fbo);
    tex = fbo = 0; w = h = 0;
}

// The scope's beam: a tiny program that draws points and lines, each adding a little light
static bool buildBeam (GLuint& program, GLuint& vao, GLuint& vbo, GLint& energy, juce::String& error)
{
    auto compile = [&] (GLenum type, const char* source)
    {
        const GLuint sh = glCreateShader (type);
        glShaderSource (sh, 1, &source, nullptr);
        glCompileShader (sh);
        GLint built = 0;
        glGetShaderiv (sh, GL_COMPILE_STATUS, &built);
        if (! built)
        {
            char log[1024] = {};
            glGetShaderInfoLog (sh, sizeof (log) - 1, nullptr, log);
            error << log << "\n";
        }
        return sh;
    };
    const GLuint vs = compile (GL_VERTEX_SHADER, "#version 330 core\nlayout(location=0) in vec2 p;void main(){gl_Position=vec4(p,0.,1.);gl_PointSize=1.;}");
    const GLuint fs = compile (GL_FRAGMENT_SHADER, "#version 330 core\nuniform float e;out vec4 o;void main(){o=vec4(e,e,e,0.);}");
    program = glCreateProgram();
    glAttachShader (program, vs);
    glAttachShader (program, fs);
    glBindAttribLocation (program, 0, "p");
    glLinkProgram (program);
    GLint linked = 0;
    glGetProgramiv (program, GL_LINK_STATUS, &linked);
    glDeleteShader (vs);
    glDeleteShader (fs);
    energy = glGetUniformLocation (program, "e");
    glGenVertexArrays (1, &vao);
    glBindVertexArray (vao);
    glGenBuffers (1, &vbo);
    glBindBuffer (GL_ARRAY_BUFFER, vbo);
    glEnableVertexAttribArray (0);
    glVertexAttribPointer (0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glBindVertexArray (0);
    return linked != 0;
}

void Renderer::create (juce::String& error)
{
    glGenVertexArrays (1, &vao);
    glBindVertexArray (vao);
    glGenBuffers (1, &vbo);
    glBindBuffer (GL_ARRAY_BUFFER, vbo);
    static const float tri[] = { -1, -1, 3, -1, -1, 3 };
    glBufferData (GL_ARRAY_BUFFER, sizeof (tri), tri, GL_STATIC_DRAW);
    glEnableVertexAttribArray (0);
    glVertexAttribPointer (0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);

    ok = inkStep.build (VisShaders::INK_STEP, error);
    ok = inkShow.build (VisShaders::INK_SHOW, error) && ok;
    ok = trail.build (VisShaders::TRAIL, error) && ok;
    ok = liquidProg.build (VisShaders::LIQ, error) && ok;
    ok = sandProg.build (VisShaders::SAND, error) && ok;
    ok = bloomStep.build (VisShaders::BL_STEP, error) && ok;
    ok = bloomShow.build (VisShaders::BL_SHOW, error) && ok;
    ok = kalProg.build (VisShaders::KAL, error) && ok;
    ok = lotusProg.build (VisShaders::LOTUS, error) && ok;
    ok = picStep.build (VisShaders::PIC_STEP, error) && ok;
    ok = picShow.build (VisShaders::PIC_SHOW, error) && ok;
    ok = tvSrc.build (VisShaders::TV_SRC, error) && ok;
    ok = tvShow.build (VisShaders::TV_SHOW, error) && ok;
    ok = iwVelProg.build (VisShaders::WK_VEL, error) && ok;
    ok = iwJacProg.build (VisShaders::WK_JAC, error) && ok;
    ok = iwProjProg.build (VisShaders::WK_PROJ, error) && ok;
    ok = iwDyeProg.build (VisShaders::WK_DYE, error) && ok;
    ok = iwShowProg.build (VisShaders::WK_SHOW, error) && ok;
    ok = iwTrailProg.build (VisShaders::WK_TRAIL, error) && ok;
    ok = buildBeam (beamProgram, beamVao, beamVbo, beamEnergy, error) && ok;
    glBindVertexArray (vao);
    ok = out.build (outShader, error) && ok;
    lastTime = juce::Time::getMillisecondCounterHiRes() * 0.001;
    seed = true;
}

void Renderer::destroy()
{
    for (auto* p : { &inkStep, &inkShow, &trail, &liquidProg, &sandProg, &bloomStep, &bloomShow, &kalProg, &lotusProg, &picStep, &picShow, &tvSrc, &tvShow, &iwVelProg, &iwJacProg, &iwProjProg, &iwDyeProg, &iwShowProg, &iwTrailProg, &out })
        if (p->id != 0) { glDeleteProgram (p->id); p->id = 0; }
    for (auto* t : { &sim[0], &sim[1], &trails[0], &trails[1], &fresh, &tvPicture[0], &tvPicture[1], &tvBeam, &iwVel[0], &iwVel[1], &iwPr[0], &iwPr[1], &iwDye[0], &iwDye[1] }) t->release();
    if (forestScene != nullptr) { forestScene->destroy(); forestScene.reset(); }
    if (forestOut.id != 0) { glDeleteProgram (forestOut.id); forestOut.id = 0; }
    forestFailed = false;
    if (beamProgram != 0) glDeleteProgram (beamProgram);
    if (beamVbo != 0) glDeleteBuffers (1, &beamVbo);
    if (beamVao != 0) glDeleteVertexArrays (1, &beamVao);
    beamProgram = beamVbo = beamVao = 0;
    if (videoTex != 0) glDeleteTextures (1, &videoTex);
    videoTex = 0;
    videoShown = nullptr;
    videoFilled = false;
    video.reset();
    if (picTex != 0) glDeleteTextures (1, &picTex);
    if (picDistTex != 0) glDeleteTextures (1, &picDistTex);
    picTex = picDistTex = 0;
    picture.reset();
    if (vbo != 0) glDeleteBuffers (1, &vbo);
    if (vao != 0) glDeleteVertexArrays (1, &vao);
    vbo = vao = 0;
}

void Renderer::ensureSim (float aspect)
{
    const int h = 300, w = juce::jmax (8, juce::roundToInt (300.0f * aspect));
    if (sim[0].w == w && sim[0].h == h) return;
    sim[0].make (w, h);
    sim[1].make (w, h);
    simIndex = 0;
    seed = true;
}

void Renderer::clearSim()
{
    for (auto& t : sim)
    {
        if (t.fbo == 0) continue;
        glBindFramebuffer (GL_FRAMEBUFFER, t.fbo);
        glClearColor (0, 0, 0, 1);
        glClear (GL_COLOR_BUFFER_BIT);
    }
}

// The picture goes to the graphics card once, when it changes: its colours (with the shape in the fourth
// channel) at several sizes, so the shaders can read it soft or sharp, and the distance from the shape's outline
void Renderer::usePicture (const std::shared_ptr<const Picture>& p)
{
    if (p == picture || p == nullptr) return;
    picture = p;
    auto make = [] (GLuint& tex, bool sizes)
    {
        if (tex == 0) glGenTextures (1, &tex);
        glBindTexture (GL_TEXTURE_2D, tex);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, sizes ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    };
    glPixelStorei (GL_UNPACK_ALIGNMENT, 4);
    make (picTex, true);
    glTexImage2D (GL_TEXTURE_2D, 0, GL_RGBA8, Picture::size, Picture::size, 0, GL_RGBA, GL_UNSIGNED_BYTE, p->pixels.data());
    glGenerateMipmap (GL_TEXTURE_2D);
    make (picDistTex, false);
    glTexImage2D (GL_TEXTURE_2D, 0, GL_RG16F, Picture::grid, Picture::grid, 0, GL_RG, GL_FLOAT, p->distance.data());
    glBindTexture (GL_TEXTURE_2D, 0);
}

void Renderer::Slow::follow (float dt, const float* bandsNow, float levelNow)
{
    auto ease = [dt] (float a, float b, float up, float down) { return a + (b - a) * (1.0f - std::exp (-dt * (b > a ? up : down))); };
    for (int i = 0; i < 3; ++i) sb[i] = ease (sb[i], bandsNow[i], 2.2f, 0.8f);
    level = ease (level, levelNow, 2.0f, 0.8f);
    hit *= std::exp (-dt * 1.1f);
    hitEased = ease (hitEased, hit, 3.0f, 1.2f);
}

// Psychedelic moves two ways: a slow triangle LFO swings it at a steady pace, evenly above and below the
// fader, and sway lets the chosen part of the music push it up
float Renderer::Slow::psy (float dt, float base, float lfoDepth, float rate, float sway, int swayWith)
{
    lfo = std::fmod (lfo + dt * juce::MathConstants<float>::twoPi / lfoSeconds (rate), juce::MathConstants<float>::twoPi);
    const float with[] = { sb[0], sb[1], sb[2], hitEased };
    psyNow = juce::jlimit (-1.0f, 1.0f, base + lfoDepth * std::asin (std::sin (lfo)) * 0.63662f + sway * with[juce::jlimit (0, 3, swayWith)] * 1.4f);
    psyPhase += dt * 0.5f * psyNow;
    return psyNow;
}

// Colour changes: swap counts the hits and eases from one to the next; flow drifts faster when the music is louder
void Renderer::Slow::colours (float dt, float wash)
{
    if (swaps - swapEased > 2.0f) swaps = std::floor (swapEased) + 2.0f;
    swapEased += juce::jmin (swaps - swapEased, dt * 1.5f);
    flow += dt * wash * (0.03f + level * 0.9f);
}

void Renderer::ensureTrail (int w, int h)
{
    if (trails[0].w == w && trails[0].h == h) return;
    trails[0].make (w, h);
    trails[1].make (w, h);
    fresh.make (w, h);
    trailIndex = 0;
}

//==============================================================================
// What the music is doing, turned into the six reactions

void Renderer::burst (float strength, const Settings& S)
{
    if (strength < 0.05f) return;
    if (S.style == sand)
    {
        static const int every[] = { 4, 3, 2, 1 };
        if (++sandCount % every[juce::jlimit (0, 3, juce::roundToInt (S.v[F::schange] * 3.0f))] == 0)
        {
            const int max = 2 + juce::roundToInt (S.v[F::scomp] * 10.0f);
            int next;
            do { next = random.nextInt (max); } while (next == sandB);
            sandA = sandB; sandB = next; sandTime = T;
        }
    }
    if (S.style == kaleido)
    {
        // Every burst turns the tube a notch, so the shards tumble into a new picture; now and then it turns back the other way
        ++kal.count;
        kal.s.swaps += 1.0f;
        kal.s.hit = juce::jmin (1.0f, kal.s.hit + 0.45f + strength * 0.4f);
        if (kal.count % 7 == 0) kal.dir = -kal.dir;
        kal.turnTo += (0.3f + strength * 0.9f) * S.v[F::ktumble] * 1.5f * kal.dir;
    }
    else if (S.style == lotus)
    {
        // A hit pushes you deeper for a moment: the speed follows the push up and falls back, a lunge and never a jump
        lot.push += strength * S.v[F::zlunge] * 1.2f;
        lot.s.swaps += 1.0f;
        lot.s.hit = juce::jmin (1.0f, lot.s.hit + 0.45f + strength * 0.4f);
    }
    else if (S.style == tvStyle)
    {
        // A hit knocks the set and the tape: it may roll the picture, set off a disturbance, lose sync or colour, start a shuttle, clear a clogged head
        auto rnd = [this] { return random.nextFloat(); };
        const int form = S.w[C::vform];
        tv.s.swaps += 1.0f;
        tv.s.hit = juce::jmin (1.0f, tv.s.hit + 0.45f + strength * 0.4f);
        tv.rollCount += strength * S.v[F::vroll] * 1.4f;
        if (tv.rollCount >= 1.0f) { tv.rollCount = 0.0f; tv.rollTo += 1.0f; }
        tv.nudge += strength * 0.6f;
        if ((form == 1 || form >= 5) && rnd() < 0.25f + S.v[F::voften] * 0.75f) tvEvent (strength, S);
        if (form >= 5) tvStreak (0.5f + strength * 0.5f);
        if (form == 6 && video != nullptr && rnd() < S.v[F::vvjump] * (0.25f + 0.75f * strength)) video->jump (rnd());        // video: a hit may throw the film to another place
        tv.tape.knock += (rnd() - 0.5f) * strength * 1.2f;
        tv.tape.tension = juce::jmin (1.0f, tv.tape.tension + strength * 0.5f * rnd());
        if (rnd() < S.v[F::vlock] * (0.08f + 0.22f * strength + (std::abs (tv.tape.knock) > 0.6f ? 0.4f : 0.0f))) tvUnlock (0.4f + strength * 0.6f);
        if (tv.clog > 0.3f && rnd() < 0.25f + strength * 0.5f) tv.clog = 0.0f;
        if (rnd() < S.v[F::vclock] * (0.06f + 0.2f * strength)) tv.colour.lost = 0.25f + rnd() * 0.9f;
        if (T - tv.shuttle.from > (double) tv.shuttle.length && rnd() < S.v[F::vshut] * (0.05f + 0.25f * strength))
        {
            auto& h = tv.shuttle;
            h.from = T;
            h.length = 0.35f + rnd() * 1.3f;
            h.pos = rnd();
            h.speed = rnd() < 0.4f ? 0.0f : (rnd() < 0.5f ? -1.0f : 1.0f) * (0.6f + rnd() * 1.4f);
            h.count = 1.0f + std::floor (rnd() * 3.0f);
            h.seed = rnd() * 50.0f;
        }
        tv.glitchKick = juce::jmin (1.0f, tv.glitchKick + 0.4f + strength * 0.5f);
        if (strength > 0.5f) tv.glitchTime = std::floor (tv.glitchTime) + 1.0f;
    }
    else if (S.style == ink || S.style == liquid || S.style == bloom)
    {
        auto& s = S.style == ink ? inkMore.s : S.style == liquid ? liq.s : blm.s;
        s.swaps += 1.0f;
        s.hit = juce::jmin (1.0f, s.hit + 0.45f + strength * 0.4f);
        if (S.style == liquid) liq.kick = juce::jmin (1.6f, liq.kick + (0.4f + strength) * (0.4f + S.v[F::lhitk] * 1.2f));
    }
    else if (S.style == pictureStyle)
    {
        pic.s.hit = juce::jmin (1.0f, pic.s.hit + 0.45f + strength * 0.4f);
        pic.puff = juce::jmin (1.6f, pic.puff + 0.4f + strength);
        pic.beatSpeed += (0.4f + strength) * 11.0f;
    }
    onsets.insert (onsets.begin(), { T, strength, ph });
    if (onsets.size() > 6) onsets.resize (6);
    if (S.style == ink && sim[0].h > 0) inkBurst (strength, S);
    if (S.style == inkwell) iwBurst (strength, S);
}

// The loudest lows push ink's whirl along: each one is a shove that eases off, now and then the other way
void Renderer::inkLow (float strength, const Settings& S)
{
    auto& k = inkMore;
    k.lows = juce::jmin (1.5f, k.lows + strength);
    if (++k.count % 5 == 0) k.dir = -k.dir;
    k.whirlSpeed += strength * S.v[F::ilows] * 2.2f * k.dir;
}

// Where ink comes in. With a mirror the middle of the screen is the corner of the ink, so 'centre' and
// 'edges' are worked out from there
juce::Point<float> Renderer::inkAt (int kind, const Settings& S)
{
    auto rnd = [this] { return random.nextFloat(); };
    const int m = S.w[C::mirror];
    const float a = (float) sim[0].w / (float) juce::jmax (1, sim[0].h);
    const bool fx = m > 0, fy = m >= 2;
    auto mid = [&] (bool f) { return f ? rnd() * 0.13f : 0.5f + (rnd() - 0.5f) * 0.24f; };
    auto far = [&] (bool f) { return f ? 0.88f + rnd() * 0.1f : (rnd() < 0.5f ? 0.02f + rnd() * 0.08f : 0.9f + rnd() * 0.08f); };
    if (kind == 1) { const float x = mid (fx) * a; return { x, mid (fy) }; }
    if (kind == 2)
    {
        if (rnd() < 0.5f) { const float x = far (fx) * a; return { x, rnd() }; }
        const float x = rnd() * a; return { x, far (fy) };
    }
    const float x = rnd() * a; return { x, rnd() };
}

void Renderer::inkBurst (float strength, const Settings& S)
{
    auto rnd = [this] { return random.nextFloat(); };
    auto channel = [] (int i) { return std::array<float, 3> { i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f }; };
    auto splat = [&] (float x, float y, float r, float amount, int ch) { const auto col = channel (ch); splats.push_back ({ x, y, r, amount, { col[0], col[1], col[2] } }); };
    const int m = S.w[C::mirror], from = S.w[C::isrc], does = S.w[C::ihit];
    const float a = (float) sim[0].w / (float) sim[0].h, k = 0.4f + S.v[F::ihitk] * 1.2f, drops = S.v[F::drops];
    // With a mirror the middle of the screen is the corner of the ink, so bursts start near the fold
    auto usual = [&] { const float x = m > 0 ? rnd() * a * 0.35f : a * (0.3f + rnd() * 0.4f); return juce::Point<float> (x, m >= 2 ? rnd() * 0.35f : 0.3f + rnd() * 0.4f); };
    if (does == 1)          // a ripple through the ink that is already there
    {
        const auto p = from == 0 ? usual() : inkAt (from, S);
        inkMore.ripple[0] = p.x; inkMore.ripple[1] = p.y; inkMore.ripple[2] = 0.0f; inkMore.ripple[3] = strength * k;
        return;
    }
    if (does == 2)          // a quick stroke across the picture
    {
        const auto p = inkAt (from == 1 ? 1 : 3, S);
        const float an = rnd() * juce::MathConstants<float>::twoPi, len = (0.12f + 0.3f * strength) * k;
        for (int i = 0; i < 6; ++i)
        {
            const float along = len * ((float) i / 5.0f - 0.5f);
            splat (juce::jlimit (0.0f, a, p.x + std::cos (an) * along), clamp01 (p.y + std::sin (an) * along), 0.03f + 0.03f * strength, (0.4f + strength) * (0.2f + drops) * k * 0.5f, i % 3);
        }
        return;
    }
    const auto p = from > 0 ? inkAt (from, S) : usual();
    splat (p.x, p.y, (0.09f + 0.12f * strength) * std::sqrt (k), (0.5f + strength) * (0.35f + drops) * k, random.nextInt (2));
    if (strength > 0.5f) splat (p.x + 0.05f, p.y + 0.05f, 0.04f, (0.6f * drops + 0.2f) * k, 2);
}

// One step of the moving colours for ink, liquid and bloom: returns where psychedelic stands now
float Renderer::moreColours (Program& p, Slow& s, const Settings& S, float dt, int psyKey, int lfoKey, int rateKey, int swayKey, int washKey, int withKey, int colourKey, Readout& readout)
{
    s.follow (dt, band, level);
    s.colours (dt, S.v[(size_t) washKey]);
    const float now = s.psy (dt, S.v[(size_t) psyKey], S.v[(size_t) lfoKey], S.v[(size_t) rateKey], S.v[(size_t) swayKey], S.w[(size_t) withKey]);
    glUniform1f (p.u ("wash"), S.v[(size_t) washKey]);
    glUniform1f (p.u ("cstep"), s.swapEased);
    glUniform1f (p.u ("cflow"), s.flow);
    glUniform3fv (p.u ("sb"), 1, s.sb);
    glUniform1i (p.u ("colm"), S.w[(size_t) colourKey]);
    float ages[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
    for (size_t i = 0; i < onsets.size() && i < 6; ++i) ages[i] = (float) (T - onsets[i].time);
    glUniform1fv (p.u ("hon"), 6, ages);
    readout.psyNow.store (now);
    return now;
}

void Renderer::hitSignal (int source, float strength, const Settings& S)
{
    signal[(size_t) source] = juce::jmax (signal[(size_t) source], strength);
    if (source == sTrans) lastTransient = T;
    if (source == sBig && S.style == ink) inkLow (strength, S);
    if (source == sBig && S.style == inkwell) iwLow (strength, S);
    if (source == sBig && S.style == forest) forestHit = juce::jmax (forestHit, strength);
    for (int d = 0; d < numDests; ++d)
    {
        const float amount = S.route[(size_t) source][(size_t) d];
        if (amount <= 0.0f) continue;
        if (d == dSpin && S.style != tvStyle) omega += S.v[(size_t) S.spinKey()] * (0.4f + strength) * 2.6f * amount;
        if (d == dBurst) burst (strength * amount, S);
    }
}

// One found hit can feed several sounds at once: kick, loudest lows and transients are separate
void Renderer::fire (int kind, float rel, const Settings& S, Readout& readout)
{
    const float strength = clamp01 (rel * (0.55f + S.v[F::react] * 0.8f));
    const bool big = kind == VisListener::kick && rel >= S.v[F::gate] - 0.001f;
    if (kind == VisListener::kick)
    {
        const juce::SpinLock::ScopedLockType lock (readout.lock);
        if (readout.numKicks == (int) readout.kicks.size())
        {
            std::move (readout.kicks.begin() + 1, readout.kicks.end(), readout.kicks.begin());
            --readout.numKicks;
        }
        readout.kicks[(size_t) readout.numKicks++] = { T, rel, big };
    }
    // Every sharp hit is a transient; only those at or above its line get through
    const bool sharp = rel >= S.v[F::tgate] - 0.001f;
    {
        const juce::SpinLock::ScopedLockType lock (readout.lock);
        if (readout.numSharps == (int) readout.sharps.size())
        {
            std::move (readout.sharps.begin() + 1, readout.sharps.end(), readout.sharps.begin());
            --readout.numSharps;
        }
        readout.sharps[(size_t) readout.numSharps++] = { T, rel, sharp };
    }
    static const int sourceOf[] = { sKick, sSnare, sHat };
    if (kind != VisListener::tone) hitSignal (sourceOf[kind], strength, S);
    if (big) hitSignal (sBig, strength, S);
    if (sharp && (T - lastTransient > 0.05 || strength > signal[sTrans])) hitSignal (sTrans, strength, S);
}

void Renderer::analyse (float dt, const Settings& S, VisListener& ear, double latency, Readout& readout)
{
    {
        VisListener::Hit hits[64];
        const int n = ear.readHits (hits, 64);
        hitQueue.insert (hitQueue.end(), hits, hits + n);
        VisListener::Bands bands[256];
        const int nb = ear.readBands (bands, 256);
        bandQueue.insert (bandQueue.end(), bands, bands + nb);
        if (bandQueue.size() > 2048) bandQueue.erase (bandQueue.begin(), bandQueue.end() - 1024);
    }
    // A sound is heard `latency` after the engine made it; the picture is drawn a touch ahead so it lands together
    const double now = ear.audioNow() - latency + 0.012 - (double) (S.v[F::nudge] - 0.5f) * 0.16;
    size_t used = 0;
    while (used < bandQueue.size() && bandQueue[used].time <= now) rawBands = bandQueue[used++];
    bandQueue.erase (bandQueue.begin(), bandQueue.begin() + (std::ptrdiff_t) used);
    if (used == 0 && ear.audioNow() - rawBands.time > 0.25) rawBands = { rawBands.time, 0.0f, 0.0f, 0.0f };   // no sound arriving

    const float gain = 0.4f + S.v[F::react] * 1.3f;
    const float raw[] = { rawBands.low, rawBands.mid, rawBands.high };
    for (int k = 0; k < 3; ++k)
    {
        peak[k] = juce::jmax (raw[k], peak[k] * (1.0f - dt * 0.12f), 0.12f);
        const float v = clamp01 (std::pow (raw[k] / peak[k], 1.6f) * gain);
        band[k] += (v - band[k]) * (1.0f - std::exp (-dt * (v > band[k] ? 45.0f : 7.0f)));
    }
    level = (band[0] + band[1] + band[2]) / 3.0f;

    signal[sKick] *= std::exp (-dt * 5.5f);  signal[sBig] *= std::exp (-dt * 5.5f);
    signal[sSnare] *= std::exp (-dt * 7.0f); signal[sHat] *= std::exp (-dt * 12.0f);
    signal[sTrans] *= std::exp (-dt * 16.0f);
    for (size_t i = 0; i < hitQueue.size();)
    {
        if (hitQueue[i].time <= now)
        {
            const auto h = hitQueue[i];
            hitQueue.erase (hitQueue.begin() + (std::ptrdiff_t) i);
            fire (h.kind, h.rel, S, readout);
        }
        else ++i;
    }
    // A level only reaches the wiring while it is at or above its line (the meters and the picture's own
    // use of low, mid and high are not held back)
    static const int lines[] = { F::lgate, F::mgate, F::hgate };
    for (int k = 0; k < 3; ++k) signal[(size_t) (sLow + k)] = band[k] >= S.v[(size_t) lines[k]] ? band[k] : 0.0f;
    signal[sLevel] = level;
    if (T - levelTime > 0.033)
    {
        levelTime = T;
        const juce::SpinLock::ScopedLockType lock (readout.lock);
        if (readout.numLevels == (int) readout.levels.size())
        {
            std::move (readout.levels.begin() + 1, readout.levels.end(), readout.levels.begin());
            --readout.numLevels;
        }
        readout.levels[(size_t) readout.numLevels++] = { T, { band[0], band[1], band[2] } };
    }

    reaction.fill (0.0f);
    for (int s = 0; s < numSources; ++s)
        for (int d = 0; d < numDests; ++d)
        {
            const float amount = S.route[(size_t) s][(size_t) d];
            if (amount <= 0.0f) continue;
            const float v = signal[(size_t) s] * amount;
            reaction[(size_t) d] += v;
            if (s <= sTrans) continue;                                   // hits already acted when they landed
            if (d == dSpin && S.style != tvStyle) omega += S.v[(size_t) S.spinKey()] * v * dt * 5.0f;
            if (d == dBurst)
            {
                auto& e = edges[(size_t) s];
                if (v > 0.6f && ! e.high && T - e.time > 0.25) { e.high = true; e.time = T; burst (v, S); }
                else if (v < 0.45f) e.high = false;
            }
        }
    for (auto& r : reaction) r = juce::jmin (1.5f, r);
    while (! onsets.empty() && T - onsets.back().time > 6.0) onsets.pop_back();

    // The beat turns the whole picture; the far past of the turn lags behind and reads as a twist
    omega *= std::exp (-dt * 5.0f);
    const float idle = S.style == tvStyle ? 0.0f : S.v[(size_t) S.idleKey()];
    spinRate = omega + idle * idle * 1.6f + idle * 0.08f;
    theta += spinRate * dt;
    fluidRate += (spinRate - fluidRate) * (1.0f - std::exp (-dt / 2.5f));
    twist = juce::jlimit (-7.0f, 7.0f, (twist - ((spinRate - fluidRate) + spinRate * 0.25f) * dt * 1.6f) * std::exp (-dt / 3.5f));
    ph += dt * (0.25f + S.v[F::speed] * 1.6f) * (0.7f + S.v[F::stir] * reaction[dStir] * 1.6f);

    for (int i = 0; i < numSources; ++i) readout.signal[(size_t) i].store (signal[(size_t) i]);
    for (int i = 0; i < numDests; ++i) readout.reaction[(size_t) i].store (reaction[(size_t) i]);
    for (int i = 0; i < 3; ++i) readout.band[(size_t) i].store (band[i]);
    readout.clock.store (T);
    readout.turn.store (theta);
    readout.flow.store (ph);
}

//==============================================================================

void Renderer::common (Program& p, const Settings& S, float aspect)
{
    glUseProgram (p.id);
    const auto c = S.palette (reaction[dHue] * 90.0f);
    glUniform1f (p.u ("t"), (float) std::fmod (T, 3600.0));
    glUniform1f (p.u ("asp"), aspect);
    glUniform1f (p.u ("glow"), 1.0f);
    glUniform1f (p.u ("flash"), reaction[dFlash] * S.v[F::flash] * 1.6f);
    glUniform1f (p.u ("low"), band[0]);
    glUniform1f (p.u ("mid"), band[1]);
    glUniform1f (p.u ("high"), band[2]);
    glUniform1f (p.u ("lvl"), level);
    glUniform1f (p.u ("ph"), ph);
    glUniform1f (p.u ("pz"), S.v[F::pulse] * reaction[dPulse] * 0.24f);
    for (int i = 0; i < 3; ++i)
    {
        static const char* names[] = { "c1", "c2", "c3" };
        glUniform3f (p.u (names[i]), c[(size_t) i].getFloatRed(), c[(size_t) i].getFloatGreen(), c[(size_t) i].getFloatBlue());
    }
}

// Trails: the last frames linger and drift outward. Echo stamps a ghost about eight times a second instead.
void Renderer::trailOut (int W, int H, float dt, float aspect, float amount, bool echo, float psy, float zoom, const Out& o)
{
    auto& from = trails[trailIndex];
    auto& to = trails[1 - trailIndex];
    float cap = 1.0f;
    if (echo) { echoTime += dt; if (echoTime >= 0.12f) echoTime = 0.0f; else cap = 0.0f; }
    glUseProgram (trail.id);
    glBindFramebuffer (GL_FRAMEBUFFER, to.fbo);
    glViewport (0, 0, W, H);
    glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, fresh.tex); glUniform1i (trail.u ("cur"), 0);
    glActiveTexture (GL_TEXTURE1); glBindTexture (GL_TEXTURE_2D, from.tex);  glUniform1i (trail.u ("trail"), 1);
    glUniform1f (trail.u ("tdec"), amount < 0.02f ? 0.0f : std::pow (0.82f + 0.172f * amount, dt * 60.0f));
    glUniform1f (trail.u ("tzoom"), 1.0f - (0.001f + 0.0035f * amount) * zoom * (1.0f + reaction[dPulse]));
    glUniform1f (trail.u ("psy"), psy);
    glUniform1f (trail.u ("cap"), cap);
    glUniform1f (trail.u ("asp"), aspect);
    glUniform1f (trail.u ("trot"), spinRate * dt * 0.7f);
    glDrawArrays (GL_TRIANGLES, 0, 3);
    trailIndex = 1 - trailIndex;

    glUseProgram (out.id);
    glBindFramebuffer (GL_FRAMEBUFFER, o.framebuffer);
    glViewport (o.x, o.y, o.w, o.h);
    glActiveTexture (GL_TEXTURE1); glBindTexture (GL_TEXTURE_2D, fresh.tex); glUniform1i (out.u ("cur"), 1);
    glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, to.tex);    glUniform1i (out.u ("tex"), 0);
    glUniform1f (out.u ("gain"), o.gain);
    glDrawArrays (GL_TRIANGLES, 0, 3);
}

void Renderer::frame (const Settings& given, VisListener& ear, double latency, const Out& o, juce::Point<float> drag, Readout& readout, const std::shared_ptr<const Picture>& image)
{
    if (! ok || o.w < 8 || o.h < 8) return;
    // The macros set the faders that follow them (in any mode), on a copy that everything below reads
    const bool macros = std::any_of (given.mac.begin(), given.mac.end(), [] (const Settings::Macro& m) { return ! m.maps.empty(); });
    if (macros) { withMacros = given; withMacros.applyMacros (macEff); }
    const Settings& S = macros ? withMacros : given;
    const double wall = juce::Time::getMillisecondCounterHiRes() * 0.001;
    const float dt = (float) juce::jlimit (0.001, 0.05, wall - lastTime);
    lastTime = wall;
    T += dt;
    if (S.style != lastStyle) { lastStyle = S.style; seed = true; iw.seed = true; onsets.clear(); splats.clear(); }
    usePicture (image);
    analyse (dt, S, ear, latency, readout);
    // Sounds plugged into m1 to m6 lift a macro from where its knob sits towards max, in proportion, so a
    // steady sound like the level never pins it at the top
    for (int i = 0; i < numMacros; ++i)
    {
        const float v = given.mac[(size_t) i].v;
        macEff[(size_t) i] = clamp01 (v + (1.0f - v) * juce::jmin (1.0f, reaction[(size_t) (dM1 + i)]));
        readout.macro[(size_t) i].store (macEff[(size_t) i]);
    }
    if (macros) withMacros.applyMacros (macEff);

    GLint oldVao = 0;
    glGetIntegerv (GL_VERTEX_ARRAY_BINDING, &oldVao);
    glBindVertexArray (vao);
    glDisable (GL_BLEND);
    glDisable (GL_DEPTH_TEST);
    glDisable (GL_SCISSOR_TEST);
    glDisable (GL_CULL_FACE);

    // The picture is worked out at a moderate size and stretched: soft shapes lose nothing by it.
    // Liquid has crisp rims, so it is worked out a little larger than the window and brought down, which
    // smooths them (twice the size cost frames on a 100 Hz screen for little more smoothness).
    const float shrink = S.style == liquid ? juce::jmin (1.15f, 1500.0f / (float) o.h, 2800.0f / (float) o.w)
                                           : juce::jmin (1.0f, 900.0f / (float) o.h);
    const int W = juce::jmax (8, juce::roundToInt ((float) o.w * shrink)), H = juce::jmax (8, juce::roundToInt ((float) o.h * shrink));
    const float aspect = (float) W / (float) H;
    const bool dragging = drag.x >= 0.0f;
    const float psy = S.v[(size_t) S.psyKey()], trailAmount = S.v[(size_t) S.trailsKey()];
    const bool echo = S.w[(size_t) S.trailModeKey()] == 1;
    auto rnd = [this] { return random.nextFloat(); };

    if (S.style == ink)
    {
        const int m = S.w[C::mirror];
        ensureSim (m == 1 ? aspect / 2.0f : aspect);
        const float sw = (float) sim[0].w / (float) sim[0].h;
        if (seed)
        {
            seed = false;
            for (int i = 0; i < 9; ++i)
                splats.push_back ({ rnd() * sw, rnd(), 0.08f + rnd() * 0.12f, 0.7f, { i % 3 == 0 ? 1.0f : 0.0f, i % 3 == 1 ? 1.0f : 0.0f, i % 3 == 2 ? 1.0f : 0.0f } });
        }
        // Three drifting droppers feed ink with the low, middle and high sound
        const float d = S.v[F::drops] * dt * 2.2f, chaos = S.v[F::chaos];
        const float t = (float) std::fmod (T, 3600.0);
        for (int i = 0; i < 3; ++i)
        {
            const float b = band[i], wv = 0.13f + (float) i * 0.07f, fi = (float) i;
            float x = sw * (0.5f + 0.42f * std::cos (t * wv + fi * 2.1f + chaos * 1.5f * std::sin (t * 1.1f + fi)));
            float y = 0.5f + 0.42f * std::sin (t * wv * 1.3f + fi + chaos * 1.5f * std::cos (t * 0.9f + fi * 2.0f));
            float amount = d * b * (i == 0 ? 2.2f : 1.5f), radius = 0.04f + 0.07f * b;
            const int from = S.w[C::isrc];
            if (from == 1)          // from the middle
            {
                x = std::abs ((m > 0 ? 0.0f : sw * 0.5f) + 0.12f * std::cos (t * wv * 2.0f + fi * 2.1f));
                y = std::abs ((m >= 2 ? 0.0f : 0.5f) + 0.12f * std::sin (t * wv * 2.6f + fi));
            }
            else if (from == 2)     // round the outer edge of the picture (with a mirror, the sides that are not the fold)
            {
                float e[4][4] = { { 0.97f, 0.0f, 0.97f, 1.0f }, { 0.0f, 0.97f, 1.0f, 0.97f } };
                int n = 2;
                if (m == 0) { const float left[] = { 0.03f, 1.0f, 0.03f, 0.0f }; std::copy (left, left + 4, e[n++]); }
                if (m < 2)  { const float top[] = { 1.0f, 0.03f, 0.0f, 0.03f };  std::copy (top, top + 4, e[n++]); }
                const float q = std::fmod (t * wv * 0.35f + fi / 3.0f, 1.0f) * (float) n;
                const int side = juce::jlimit (0, n - 1, (int) q);
                const float along = q - std::floor (q);
                x = sw * (e[side][0] + (e[side][2] - e[side][0]) * along);
                y = e[side][1] + (e[side][3] - e[side][1]) * along;
            }
            else if (from == 3)     // falling drops: the ink saves up, then lands all at once somewhere new
            {
                auto& saved = inkMore.saved[i];
                if (b > 0.15f) saved += amount;
                if (saved > 0.5f + 0.3f * fi)
                {
                    const auto p = inkAt (3, S);
                    splats.push_back ({ p.x, p.y, 0.05f + 0.07f * b, saved * 0.9f, { i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f } });
                    saved = 0.0f;
                }
                continue;
            }
            else if (from == 4)     // brush strokes: each dropper sweeps a short straight line, then lifts and starts another
            {
                auto& st = inkMore.strokes[i];
                if (T - st.from > (double) st.length)
                {
                    const auto p = inkAt (3, S);
                    const float an = rnd() * juce::MathConstants<float>::twoPi, len = 0.18f + rnd() * 0.3f;
                    st = { p.x, p.y, std::cos (an) * len, std::sin (an) * len, 0.35f + rnd() * 0.5f, T };
                }
                const float along = (float) (T - st.from) / st.length;
                x = juce::jlimit (0.0f, sw, st.x0 + st.dx * along);
                y = clamp01 (st.y0 + st.dy * along);
                amount *= 1.6f; radius = 0.03f + 0.04f * b;
            }
            if (b > 0.15f) splats.push_back ({ x, y, radius, amount, { i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f } });
        }
        if (dragging)
        {
            // The pointer is folded the way the picture is, so the ink lands under it
            float rx = (drag.x - 0.5f) * aspect, ry = drag.y - 0.5f;
            if (m > 0) rx = std::abs (rx);
            if (m == 2) ry = std::abs (ry);
            if (m > 2)
            {
                const float seg = juce::MathConstants<float>::twoPi / (m == 3 ? 3.0f : 4.0f), len = std::hypot (rx, ry);
                float an = std::fmod (std::atan2 (rx, ry) + seg * 0.5f, seg);
                if (an < 0.0f) an += seg;
                an = std::abs (an - seg * 0.5f);
                rx = len * std::sin (an); ry = len * std::cos (an);
            }
            splats.push_back ({ m > 0 ? rx * 2.0f / aspect * sw : drag.x * sw, m >= 2 ? ry * 2.0f : drag.y, 0.05f, dt * 6.0f, { 0.0f, 1.0f, 0.0f } });
        }

        float sp[32] = {}, sc[24] = {};
        const int use = juce::jmin (8, (int) splats.size());
        for (int i = 0; i < use; ++i)
        {
            const auto& s = splats[(size_t) i];
            sp[i * 4] = s.x; sp[i * 4 + 1] = s.y; sp[i * 4 + 2] = s.r; sp[i * 4 + 3] = s.amount;
            sc[i * 3] = s.colour[0]; sc[i * 3 + 1] = s.colour[1]; sc[i * 3 + 2] = s.colour[2];
        }
        splats.erase (splats.begin(), splats.begin() + use);
        if (splats.size() > 64) splats.resize (64);

        auto& p = inkStep;
        common (p, S, aspect);
        glUniform1f (p.u ("asp"), sw);
        glUniform1f (p.u ("dt"), dt);
        glUniform1f (p.u ("swirl"), (0.3f + S.v[F::swirl] * 2.4f) * (0.55f + S.v[F::stir] * reaction[dStir] * 1.8f));
        glUniform1f (p.u ("flow"), (0.4f + band[1] * 1.4f) * juce::jmin (1.0f, S.v[F::vort] * 3.0f));
        const int nv = juce::roundToInt (S.v[F::vort] * 6.0f);
        float vx[18] = {};
        for (int i = 0; i < nv; ++i)
        {
            const float fi = (float) i;
            vx[i * 3]     = sw * (0.5f + 0.4f * std::sin (t * (0.07f + fi * 0.023f) + fi * 1.7f + chaos * 0.9f * std::sin (t * 1.3f + fi)));
            vx[i * 3 + 1] = 0.5f + 0.4f * std::cos (t * (0.05f + fi * 0.031f) + fi * 2.9f + chaos * 0.9f * std::cos (t * 1.1f + fi * 3.0f));
            vx[i * 3 + 2] = (i % 2 ? 1.0f : -1.0f) * (0.5f + chaos * 0.9f) * (1.0f + band[1] * 0.6f + reaction[dStir] * chaos * 1.6f);
        }
        glUniform1f (p.u ("swl"), 0.0f);
        glUniform1f (p.u ("cf"), juce::jmin (spinRate * spinRate * 0.02f, 0.12f) / 0.11f);
        glUniform2f (p.u ("ctr"), m > 0 ? 0.0f : sw * 0.5f, m >= 2 ? 0.0f : 0.5f);
        glUniform1f (p.u ("comp"), S.w[C::tones] == 0 ? 0.0f : 0.07f);
        glUniform3fv (p.u ("vx"), 6, vx);
        glUniform1i (p.u ("nv"), nv);
        glUniform1f (p.u ("scale"), 0.6f + S.v[F::scale] * 2.4f);
        glUniform1f (p.u ("detail"), S.v[F::idetail]);
        glUniform1f (p.u ("chaos"), chaos * (1.0f + reaction[dStir] * 0.35f));
        {
            auto& r = inkMore.ripple;
            r[2] += dt;
            if (r[2] > 1.6f) r[3] = 0.0f;
            glUniform4f (p.u ("rip"), r[0], r[1], r[2], r[3] * std::exp (-r[2] * 2.2f));
        }
        glUniform1f (p.u ("fade"), std::pow (0.982f + S.v[F::fade] * 0.0175f, dt * 60.0f));
        glUniform4fv (p.u ("sp"), 8, sp);
        glUniform3fv (p.u ("sc"), 8, sc);
        glUniform1i (p.u ("ns"), use);
        auto& a = sim[simIndex];
        auto& b = sim[1 - simIndex];
        glBindFramebuffer (GL_FRAMEBUFFER, b.fbo);
        glViewport (0, 0, b.w, b.h);
        glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, a.tex); glUniform1i (p.u ("prev"), 0);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        simIndex = 1 - simIndex;

        ensureTrail (W, H);
        auto& s = inkShow;
        common (s, S, aspect);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, b.tex); glUniform1i (s.u ("dye"), 0);
        glUniform2f (s.u ("px"), 1.4f / (float) b.w, 1.4f / (float) b.h);
        glUniform1i (s.u ("mir"), m);
        glUniform1f (s.u ("sharp"), S.w[C::tones] == 0 ? 1.4f : 7.0f);
        glUniform1f (s.u ("mono"), S.w[C::tones] == 0 ? S.v[F::tint] : 0.0f);
        glUniform1f (s.u ("rot"), theta);
        glUniform1i (s.u ("form"), S.w[C::form]);
        glUniform1i (s.u ("surf"), S.w[C::surface]);
        glUniform1f (s.u ("lsp"), S.v[F::depth] * (0.45f + reaction[dPulse] * 0.5f));
        glUniform1f (s.u ("segs"), (float) juce::roundToInt (3.0f + S.v[F::seg] * 9.0f));
        glUniform1f (s.u ("tw"), twist);
        const float ipsy = moreColours (s, inkMore.s, S, dt, F::psy, F::iplfo, F::iprate, F::ipsway, F::iwash, C::ipsyon, C::icolour, readout);
        glUniform1f (s.u ("psy"), ipsy);
        {
            // The whole pattern whirls and morphs, slowly on its own and further with each of the loudest lows
            auto& k = inkMore;
            const float pace = 0.4f + S.v[F::speed] * 1.4f;
            k.lows *= std::exp (-dt * 1.6f);
            k.whirlSpeed *= std::exp (-dt * 1.2f);
            k.whirlKick = (k.whirlKick + k.whirlSpeed * dt * 3.0f) * std::exp (-dt * 0.25f);
            k.whirlPhase += dt * 0.35f * pace;
            k.morphPhase += dt * pace * (0.5f + 2.5f * S.v[F::ilows] * k.lows);
            glUniform1f (s.u ("wa"), S.v[F::iwhirl] * (1.5f * std::sin (k.whirlPhase * 0.6f) + k.whirlKick * 2.2f));
            glUniform1f (s.u ("wb"), S.v[F::iwhirl] * 0.3f);
            glUniform1f (s.u ("morph"), S.v[F::imorph] * (1.0f + S.v[F::ilows] * k.lows * 1.2f));
            glUniform1f (s.u ("mph"), k.morphPhase);
            glUniform1f (s.u ("dry"), S.v[F::idry]);
            glUniform1f (s.u ("pig"), S.v[F::ipig]);
        }
        glUniform1f (s.u ("trip"), S.v[F::trip]);
        glUniform1f (s.u ("marble"), S.v[F::marble]);
        glUniform1f (s.u ("bleed"), S.v[F::bleed]);
        glUniform1f (s.u ("breathe"), S.v[F::breathe]);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        trailOut (W, H, dt, aspect, trailAmount, echo, std::abs (ipsy), 1.0f, o);
    }
    else if (S.style == liquid)
    {
        auto& p = liquidProg;
        common (p, S, aspect);
        ensureTrail (W, H);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        if (liquidLast < 0.0f) liquidLast = ph;
        // Thickness slows the oil and makes each blob lag behind where it is headed
        const float thick = S.v[F::lthick];
        liquidPhase += (ph - liquidLast) * (0.3f + S.v[F::lflow] * 1.7f) * std::pow (1.8f, (0.5f - thick) * 2.0f);
        liquidLast = ph;
        liq.kick *= std::exp (-dt * (1.2f + (1.0f - thick) * 2.4f));
        const int onHit = S.w[C::lhit];
        const float lag = 1.0f - std::exp (-dt * (2.0f + (1.0f - thick) * 30.0f)), kick = liq.kick;
        const int count = 4 + juce::roundToInt (S.v[F::lcount] * 8.0f), form = S.w[C::lform];
        const float size = 0.45f + S.v[F::lsize] * 0.9f, swell = S.v[F::lswell] * 2.0f, lp = liquidPhase, t = (float) std::fmod (T, 3600.0);
        float bl[48] = {};
        int n = 0;
        for (int i = 0; i < count; ++i, ++n)
        {
            const float fi = (float) i, a = fi * 2.399f;
            float bx, by;
            if (form == 1)        // lava lamp: columns that rise and sink
            {
                bx = aspect * 0.84f * (std::fmod (fi * 0.618f + 0.13f, 1.0f) * 2.0f - 1.0f) + 0.07f * std::sin (lp * 0.2f + fi);
                by = 0.86f * std::sin (lp * 0.075f * (1.0f + (float) (i % 4) * 0.22f) + fi * 1.9f);
            }
            else if (form == 2)   // orbit
            {
                const float r = 0.2f + 0.62f * std::fmod (fi * 0.37f + 0.1f, 1.0f), an = lp * 0.11f * (i % 2 ? 1.0f : -1.0f) * (1.25f - r) + a;
                bx = std::cos (an) * r * juce::jmin (aspect, 1.6f);
                by = std::sin (an) * r;
            }
            else
            {
                bx = aspect * 0.78f * std::sin (lp * 0.11f * (1.0f + (float) (i % 5) * 0.13f) + a * 1.3f) + 0.2f * std::sin (t * 0.21f + fi);
                by = 0.78f * std::cos (lp * 0.09f * (1.0f + (float) (i % 4) * 0.17f) + a * 2.1f) + 0.12f * std::cos (t * 0.17f + fi * 2.0f);
            }
            by += S.v[F::lheat] * 0.6f * std::sin (lp * 0.34f * (1.0f + (float) (i % 3) * 0.35f) + fi * 2.3f);    // heat: they rise and fall faster
            if (onHit == 1)       // a hit knocks the blobs apart; they drift back together
            {
                const float apart = 1.0f + kick * (i % 2 ? 0.42f : 0.2f);
                bx = bx * apart + kick * 0.12f * std::cos (a * 3.1f);
                by = by * apart + kick * 0.12f * std::sin (a * 3.1f);
            }
            if (! liq.placed[i]) { liq.placed[i] = true; liq.pos[i][0] = bx; liq.pos[i][1] = by; }
            bx = liq.pos[i][0] += (bx - liq.pos[i][0]) * lag;
            by = liq.pos[i][1] += (by - liq.pos[i][1]) * lag;
            bl[n * 3] = bx; bl[n * 3 + 1] = by;
            bl[n * 3 + 2] = (0.17f + 0.11f * (float) ((i * 7) % 5) / 5.0f) * size * (1.0f + (band[0] * 0.3f + reaction[dPulse] * (i % 2 ? 0.45f : 0.25f)) * swell)
                            * (onHit == 2 ? 1.0f + kick * 0.35f * (i % 2 ? 1.0f : 0.6f) : onHit == 1 ? 1.0f - juce::jmin (0.3f, kick * 0.15f) : 1.0f);
        }
        // Each burst spits a droplet out from the middle
        const int drops = onHit != 0 ? 0 : juce::jmin ((int) onsets.size(), juce::roundToInt (S.v[F::ldrops] * 6.0f));
        for (int i = 0; i < drops && n < 16; ++i)
        {
            const auto& on = onsets[(size_t) i];
            const float age = (float) (T - on.time);
            if (age > 2.6f) continue;
            const float d = on.phase * 7.3f;
            bl[n * 3] = std::cos (d) * age * 0.6f; bl[n * 3 + 1] = std::sin (d) * age * 0.6f;
            bl[n * 3 + 2] = 0.2f * size * on.strength * (0.5f + S.v[F::ldrops]) * (0.4f + S.v[F::lhitk] * 1.2f) * juce::jmax (0.0f, 1.0f - age / 2.6f);
            ++n;
        }
        if (dragging && n < 16) { bl[n * 3] = (drag.x - 0.5f) * 2.0f * aspect; bl[n * 3 + 1] = (drag.y - 0.5f) * 2.0f; bl[n * 3 + 2] = 0.2f * size; ++n; }
        glUniform3fv (p.u ("bl"), 16, bl);
        glUniform1i (p.u ("nb"), n);
        glUniform1f (p.u ("rot"), theta);
        const float lpsy = moreColours (p, liq.s, S, dt, F::lpsy, F::lplfo, F::lprate, F::lpsway, F::lwash, C::lpsyon, C::lcolour, readout);
        glUniform1f (p.u ("psy"), lpsy);
        glUniform1f (p.u ("se"), std::pow (2.0f, (0.5f - S.v[F::lstr]) * 1.6f));
        glUniform1f (p.u ("thin"), std::pow (3.0f, (0.5f - thick) * 2.0f));
        glUniform1f (p.u ("stirv"), reaction[dStir] * S.v[F::stir]);
        glUniform1i (p.u ("surf"), S.w[C::lsurface]);
        glUniform1i (p.u ("form"), form);
        glUniform1f (p.u ("wob"), S.v[F::lwob]);
        glUniform1f (p.u ("lay"), S.v[F::ldepth]);
        glUniform1i (p.u ("mir"), S.w[C::lmirror]);
        glUniform1f (p.u ("TH"), 1.01f * std::pow (1.9f, (0.5f - S.v[F::lmerge]) * 2.0f));
        glUniform1f (p.u ("shim"), S.v[F::lshim]);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        trailOut (W, H, dt, aspect, trailAmount, echo, std::abs (lpsy), 1.6f, o);
    }
    else if (S.style == sand)
    {
        static const float modes[12][2] = { { 1, 2 }, { 2, 3 }, { 1, 4 }, { 3, 4 }, { 2, 5 }, { 1, 6 }, { 3, 5 }, { 4, 5 }, { 2, 7 }, { 3, 7 }, { 5, 6 }, { 4, 7 } };
        auto& p = sandProg;
        common (p, S, aspect);
        ensureTrail (W, H);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        const float k = clamp01 ((float) (T - sandTime) / 0.45f), blend = k * k * (3.0f - 2.0f * k);
        glUniform4f (p.u ("md"), modes[sandA][0], modes[sandA][1], modes[sandB][0], modes[sandB][1]);
        glUniform1f (p.u ("bl"), blend);
        glUniform1f (p.u ("rot"), theta);
        glUniform1f (p.u ("psy"), psy);
        glUniform1f (p.u ("grain"), S.v[F::sgrain]);
        glUniform1f (p.u ("shake"), clamp01 ((reaction[dPulse] * 0.55f + reaction[dStir] * 0.12f) * S.v[F::sscatter] * 2.0f + S.v[F::sres] * band[2] * 0.9f));
        glUniform1f (p.u ("dnk"), 0.3f + S.v[F::sdens] * 1.4f);
        glUniform1f (p.u ("drift"), S.v[F::sdrift]);
        glUniform1i (p.u ("mir"), S.w[C::smirror]);
        glUniform1f (p.u ("sharp"), S.v[F::ssharp]);
        glUniform1i (p.u ("surf"), S.w[C::ssurface]);
        glUniform1i (p.u ("form"), S.w[C::sform]);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        trailOut (W, H, dt, aspect, trailAmount, echo, psy, 1.0f, o);
    }
    else if (S.style == kaleido)
    {
        auto& p = kalProg;
        auto& k = kal;
        common (p, S, aspect);
        ensureTrail (W, H);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        k.turnTo += reaction[dStir] * S.v[F::stir] * S.v[F::ktumble] * dt * 0.9f * k.dir;
        k.turn += (k.turnTo - k.turn) * (1.0f - std::exp (-dt * 3.5f));
        k.s.follow (dt, band, level);
        {
            const float flashNow = reaction[dFlash] * S.v[F::flash] * 1.6f;
            k.flash += (flashNow - k.flash) * (1.0f - std::exp (-dt * (flashNow > k.flash ? 1.8f : 0.7f)));
        }
        k.s.colours (dt, S.v[F::kwash]);
        const float kpsy = k.s.psy (dt, S.v[F::kpsy], S.v[F::kplfo], S.v[F::kprate], S.v[F::kpsway], S.w[C::kpsyon]);
        k.phase += dt * S.v[F::ktumble] * 2.8f * (0.4f + S.v[F::speed] * 1.4f) * (1.0f + k.s.sb[1] * 1.3f);
        glUniform1f (p.u ("rot"), theta);
        glUniform1f (p.u ("psy"), kpsy);
        glUniform1f (p.u ("segs"), (float) juce::roundToInt (3.0f + S.v[F::kseg] * 9.0f));
        glUniform1f (p.u ("size"), S.v[F::ksize]);
        glUniform1f (p.u ("jag"), S.v[F::kjag]);
        glUniform1f (p.u ("lead"), S.v[F::klead]);
        glUniform1f (p.u ("light"), S.v[F::klight]);
        glUniform1f (p.u ("spark"), S.v[F::kspark]);
        glUniform1f (p.u ("frost"), S.v[F::kfrost]);
        glUniform1f (p.u ("turn"), k.turn);
        glUniform1f (p.u ("tph"), k.phase);
        glUniform1i (p.u ("surf"), S.w[C::ksurface]);
        glUniform1i (p.u ("form"), S.w[C::kform]);
        glUniform1f (p.u ("breathe"), S.v[F::kbreathe]);
        glUniform1f (p.u ("swell"), S.v[F::kswell]);
        glUniform1f (p.u ("wash"), S.v[F::kwash]);
        glUniform1f (p.u ("ripple"), S.v[F::kripple]);
        glUniform1f (p.u ("sfl"), k.flash);
        glUniform3fv (p.u ("sb"), 1, k.s.sb);
        glUniform1f (p.u ("cstep"), k.s.swapEased);
        glUniform1f (p.u ("cflow"), k.s.flow);
        glUniform1i (p.u ("colm"), S.w[C::kcolour]);
        glUniform1i (p.u ("cut"), S.w[C::kcut]);
        glUniform1f (p.u ("twist"), S.v[F::ktwist]);
        glUniform1f (p.u ("bulge"), S.v[F::kbulge]);
        glUniform1f (p.u ("layer"), S.v[F::klayer]);
        glUniform1f (p.u ("pph"), k.s.psyPhase);
        float ages[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
        for (size_t i = 0; i < onsets.size() && i < 6; ++i) ages[i] = (float) (T - onsets[i].time);
        glUniform1fv (p.u ("ons"), 6, ages);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        readout.psyNow.store (kpsy);
        trailOut (W, H, dt, aspect, trailAmount, echo, std::abs (kpsy), 1.0f, o);
    }
    else if (S.style == lotus)
    {
        auto& p = lotusProg;
        auto& z = lot;
        common (p, S, aspect);
        ensureTrail (W, H);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        z.s.follow (dt, band, level);
        z.push *= std::exp (-dt * 1.6f);
        z.speed += (z.push - z.speed) * (1.0f - std::exp (-dt * 5.0f));
        {
            // How far in we are, counted in rings. Only the part of the depth that matters is kept (the rest
            // repeats), so it can run for hours
            const float N = (float) (4 + juce::roundToInt (S.v[F::zpetals] * 8.0f));
            const float du = dt * ((0.03f + S.v[F::zspeed] * 0.75f) * (0.4f + S.v[F::speed] * 1.4f) + z.speed + reaction[dStir] * S.v[F::stir] * 0.25f) * N / juce::MathConstants<float>::twoPi;
            z.depth += du;
            z.wind = std::fmod (z.wind + S.v[F::ztwist] * 0.6f * du * (1.0f + z.s.sb[1] * 0.6f), N);
            while (z.depth > 1.0f)
            {
                z.depth -= 1.0f;
                z.ring = std::fmod (z.ring + 2.0f, 128.0f);
                z.colour = std::fmod (std::fmod (z.colour - 0.46f, 3.0f) + 3.0f, 3.0f);
            }
        }
        z.s.colours (dt, S.v[F::zwash]);
        const float zpsy = z.s.psy (dt, S.v[F::zpsy], S.v[F::zplfo], S.v[F::zprate], S.v[F::zpsway], S.w[C::zpsyon]);
        glUniform1f (p.u ("rot"), theta);
        glUniform1f (p.u ("psy"), zpsy);
        glUniform1f (p.u ("pph"), z.s.psyPhase);
        glUniform1f (p.u ("zf"), z.depth);
        glUniform1f (p.u ("zr"), z.wind);
        glUniform1f (p.u ("zw"), z.ring);
        glUniform1f (p.u ("zc"), z.colour);
        glUniform1f (p.u ("fa"), S.v[F::zpetals]);
        glUniform1f (p.u ("fb"), S.v[F::ztwist]);
        glUniform1f (p.u ("fc"), S.v[F::zpoint]);
        glUniform1f (p.u ("fo"), S.v[F::zopen]);
        glUniform1f (p.u ("lead"), S.v[F::zlead]);
        glUniform1f (p.u ("frost"), S.v[F::zfrost]);
        glUniform1f (p.u ("light"), S.v[F::zlight]);
        glUniform1f (p.u ("wash"), S.v[F::zwash]);
        glUniform1f (p.u ("cstep"), z.s.swapEased);
        glUniform1f (p.u ("cflow"), z.s.flow);
        glUniform3fv (p.u ("sb"), 1, z.s.sb);
        glUniform1i (p.u ("surf"), S.w[C::zsurface]);
        glUniform1i (p.u ("form"), S.w[C::zform]);
        glUniform1i (p.u ("colm"), S.w[C::zcolour]);
        float ages[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
        for (size_t i = 0; i < onsets.size() && i < 6; ++i) ages[i] = (float) (T - onsets[i].time);
        glUniform1fv (p.u ("ons"), 6, ages);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        readout.psyNow.store (zpsy);
        trailOut (W, H, dt, aspect, trailAmount, echo, std::abs (zpsy), 1.0f, o);
    }
    else if (S.style == pictureStyle && picture != nullptr)
    {
        // Picture: the shape of a dropped picture works on smoke. The smoke is the same kind of flowing dye as
        // ink, kept close to the shape; the shape is lit as a rounded 3D form.
        auto& k = pic;
        ensureSim (aspect);
        if (seed) { seed = false; clearSim(); }
        ensureTrail (W, H);
        const float sw = (float) sim[0].w / (float) sim[0].h;
        const int m = S.w[C::pmirror], act = S.w[C::pform];
        k.s.follow (dt, band, level);
        k.puff *= std::exp (-dt * 2.4f);            // the short push each hit gives
        {
            // The beat: a spring the lows lean on and every hit kicks
            const float w = 13.0f, z = 0.32f, target = k.s.sb[0] * S.v[F::pfeed] * 0.9f;
            k.beatSpeed += (-w * w * (k.beat - target) - 2.0f * z * w * k.beatSpeed) * dt;
            k.beat += k.beatSpeed * dt;
        }
        const float ppsy = k.s.psy (dt, S.v[F::ppsy], S.v[F::pplfo], S.v[F::pprate], S.v[F::ppsway], S.w[C::ppsyon]);
        // The picture stands upright: it only turns if spin is given to it, and comes back level when spin is taken away
        if (T - k.lastTime > 0.3) k.lastTheta = theta;
        k.lastTime = T;
        k.angle += theta - k.lastTheta;
        k.lastTheta = theta;
        if (S.v[F::pspin] < 0.005f && S.v[F::pidle] < 0.005f) k.angle = std::atan2 (std::sin (k.angle), std::cos (k.angle)) * std::exp (-dt * 2.0f);
        // With mirrors on, Offset slides the picture off the fold toward the middle of its slice, so the mirrors show whole copies of it
        float cx = 0.0f, cy = 0.0f;
        {
            const float off = S.v[F::poff];
            if (m == 1) cx = off * sw * 0.5f;
            else if (m == 2) { cx = off * sw * 0.5f; cy = off * 0.5f; }
            else if (m > 2)
            {
                const float a = juce::MathConstants<float>::twoPi / (m == 3 ? 3.0f : 4.0f) / 4.0f, r = off * 0.9f;
                cx = std::sin (a) * r; cy = -0.5f + std::cos (a) * r;
            }
        }
        // Dragging on the picture pushes the smoke along with the pointer (found through the same spin and mirror fold as the screen)
        float dp[4] = {};
        if (dragging)
        {
            float dx = (drag.x - 0.5f) * aspect, dy = drag.y - 0.5f;
            const float ca = std::cos (k.angle), sa = std::sin (k.angle);
            const float rx = ca * dx + sa * dy, ry = -sa * dx + ca * dy;
            dx = rx; dy = ry;
            if (m == 1) dx = std::abs (dx);
            else if (m == 2) { dx = std::abs (dx); dy = std::abs (dy); }
            else if (m > 2)
            {
                const float seg = juce::MathConstants<float>::twoPi / (m == 3 ? 3.0f : 4.0f), len = std::hypot (dx, dy);
                float an = std::fmod (std::atan2 (dx, dy) + seg * 0.5f, seg);
                if (an < 0.0f) an += seg;
                an = std::abs (an - seg * 0.5f);
                dx = len * std::sin (an); dy = len * std::cos (an);
            }
            const float qx = dx + sw * 0.5f, qy = dy + (m > 2 ? 0.0f : 0.5f);
            if (k.dragging)
            {
                dp[0] = qx; dp[1] = qy;
                dp[2] = juce::jlimit (-45.0f, 45.0f, (qx - k.dragX) / dt * 9.0f);
                dp[3] = juce::jlimit (-45.0f, 45.0f, (qy - k.dragY) / dt * 9.0f);
            }
            k.dragging = true; k.dragX = qx; k.dragY = qy;
        }
        else k.dragging = false;
        float ages[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
        for (size_t i = 0; i < onsets.size() && i < 6; ++i) ages[i] = (float) (T - onsets[i].time);
        auto shared = [&] (Program& p)
        {
            glActiveTexture (GL_TEXTURE1); glBindTexture (GL_TEXTURE_2D, picTex);     glUniform1i (p.u ("pic"), 1);
            glActiveTexture (GL_TEXTURE2); glBindTexture (GL_TEXTURE_2D, picDistTex); glUniform1i (p.u ("pic2"), 2);
            glActiveTexture (GL_TEXTURE0);
            glUniform1f (p.u ("psz"), 0.3f + 0.62f * S.v[F::psize]);
            glUniform1f (p.u ("pasp"), picture->aspect);
            glUniform1f (p.u ("plain"), picture->plain ? 1.0f : 0.0f);
            glUniform1f (p.u ("lifted"), picture->lifted ? 1.0f : 0.0f);
            glUniform1f (p.u ("amt"), S.v[F::pamt]);
            glUniform1i (p.u ("src"), S.w[C::psrc]);
            glUniform1i (p.u ("act"), act);
            glUniform2f (p.u ("pctr"), cx, cy);
            glUniform1f (p.u ("reach"), 0.08f + S.v[F::preach] * 0.9f);
            glUniform1fv (p.u ("ons"), 6, ages);
        };
        auto& p = picStep;
        common (p, S, aspect);
        glUniform1f (p.u ("asp"), sw);
        shared (p);
        glUniform1f (p.u ("dt"), dt);
        glUniform1f (p.u ("fade"), std::pow (0.5f, dt / (0.4f * std::pow (20.0f, S.v[F::phang]))));
        glUniform1f (p.u ("swirl"), (0.5f + S.v[F::pswirl] * 4.0f) * (0.6f + k.s.sb[1] * 1.1f + reaction[dStir] * S.v[F::stir] * 1.2f));
        glUniform1f (p.u ("wisp"), S.v[F::pwisp] * 3.6f * (0.5f + k.s.sb[2] * 1.6f));
        glUniform1f (p.u ("rise"), (0.4f + S.v[F::prise] * 4.6f) * (0.75f + k.s.sb[0] * (0.3f + S.v[F::pfeed] * 0.7f)));
        glUniform1f (p.u ("wind"), S.v[F::pwind] * 2.2f);
        glUniform1f (p.u ("puff"), k.puff * S.v[F::ppuff] * 4.0f);
        glUniform1f (p.u ("emit"), (S.v[F::psmoke] * 1.6f + S.v[F::pfeed] * k.s.sb[0] * 3.2f + k.puff * S.v[F::ppuff] * 1.1f) * 0.45f);
        glUniform1f (p.u ("cph"), (float) std::fmod (T, 3600.0) * 0.03f);
        glUniform4fv (p.u ("dp"), 1, dp);
        glUniform1i (p.u ("dir"), S.w[C::pdir]);
        glUniform1i (p.u ("colm"), S.w[C::pcolour]);
        // cloud: how thick the puff of cloud is (beats). heal: how fast the puff settles back (beats) or the picture re-forms (melts)
        glUniform1f (p.u ("bv"), juce::jlimit (-3.5f, 3.5f, k.beatSpeed * 0.2f));
        glUniform1f (p.u ("cloud"), 0.3f + S.v[F::psmoke]);
        glUniform1f (p.u ("heal"), act == 3 ? 2.0f + S.v[F::psmoke] * 12.0f : 1.5f / (0.8f + S.v[F::phang] * 5.0f));
        glUniform1f (p.u ("blow"), clamp01 (0.05f + k.s.sb[0] * S.v[F::pfeed] * 0.55f + k.puff * S.v[F::ppuff] * 0.5f));
        glUniform1f (p.u ("ringk"), S.v[F::ppuff] * 3.0f);
        glUniform3fv (p.u ("k1"), 1, picture->palette[0].data());
        glUniform3fv (p.u ("k2"), 1, picture->palette[1].data());
        glUniform3fv (p.u ("k3"), 1, picture->palette[2].data());
        auto& a = sim[simIndex];
        auto& b = sim[1 - simIndex];
        glBindFramebuffer (GL_FRAMEBUFFER, b.fbo);
        glViewport (0, 0, b.w, b.h);
        glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, a.tex); glUniform1i (p.u ("prev"), 0);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        simIndex = 1 - simIndex;

        auto& s = picShow;
        common (s, S, aspect);
        shared (s);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        glBindTexture (GL_TEXTURE_2D, b.tex); glUniform1i (s.u ("dye"), 0);
        glUniform2f (s.u ("px"), 1.4f / (float) b.w, 1.4f / (float) b.h);
        glUniform1f (s.u ("rot"), k.angle);
        glUniform1f (s.u ("psy"), ppsy);
        glUniform1f (s.u ("pph"), k.s.psyPhase);
        glUniform1f (s.u ("vis"), S.v[F::pvis]);
        glUniform1f (s.u ("haze"), S.v[F::phaze]);
        glUniform1f (s.u ("ash"), S.v[F::pash]);
        glUniform1i (s.u ("surf"), S.w[C::psurface]);
        glUniform1i (s.u ("mir"), m);
        glUniform1f (s.u ("bx"), k.beat);
        glUniform1f (s.u ("dent"), S.v[F::pdent] * 1.1f);
        glUniform1f (s.u ("ringk"), S.v[F::ppuff] * 0.35f);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        readout.psyNow.store (ppsy);
        trailOut (W, H, dt, aspect, trailAmount, echo, std::abs (ppsy), 1.0f, o);
        glActiveTexture (GL_TEXTURE2); glBindTexture (GL_TEXTURE_2D, 0);
    }
    else if (S.style == tvStyle) drawTv (S, dt, W, H, aspect, o, readout);
    else if (S.style == inkwell) { drawInkwell (S, dt, W, H, aspect, o, drag); readout.glow.store (iw.lev); }
    else if (S.style == forest) drawForest (S, dt, o, readout);
    else if (S.style == bloom)
    {
        // Bloom: growth that forms, glows, dims and dissolves. Big hits plant new growth.
        ensureSim (aspect);
        const float sw = (float) sim[0].w / (float) sim[0].h;
        const int kind = juce::jlimit (0, 2, S.w[C::btype]);
        auto seedSize = [&] { return (kind == 1 ? 0.038f : 0.02f) + rnd() * 0.016f; };
        bool clear = false;
        auto& k = blm;
        const int root = S.w[C::broot], onHit = S.w[C::bhit];
        // Where growth starts: anywhere, the middle, the edges, or in a cluster that moves to a new place with each hit
        auto at = [&]() -> juce::Point<float>
        {
            if (root == 1) { const float an = rnd() * juce::MathConstants<float>::twoPi, r = rnd() * 0.16f; return { sw * 0.5f + std::cos (an) * r, 0.5f + std::sin (an) * r }; }
            if (root == 2)
            {
                const float side = rnd() * 4.0f, e = 0.04f + rnd() * 0.07f;
                if (side < 1.0f) return { sw * side, e };
                if (side < 2.0f) return { sw * (side - 1.0f), 1.0f - e };
                if (side < 3.0f) return { sw * e, side - 2.0f };
                return { sw * (1.0f - e), side - 3.0f };
            }
            if (root == 3) { const float x = juce::jlimit (0.04f, 0.96f, k.cx + (rnd() - 0.5f) * 0.2f) * sw; return { x, juce::jlimit (0.04f, 0.96f, k.cy + (rnd() - 0.5f) * 0.2f) }; }
            const float x = (0.06f + rnd() * 0.88f) * sw; return { x, 0.06f + rnd() * 0.88f };
        };
        // Quiet for a while and the growth withers; the next big hit brings it back in a rush. Long silence
        // (nothing playing) is left alone, so the picture at rest stays as it was.
        {
            if (level >= 0.14f) k.heard = T;
            const bool quietNow = level < 0.14f && T - k.heard < 30.0;
            k.quietFor = quietNow ? k.quietFor + dt : 0.0f;
            const bool withering = k.quietFor > 1.2f;
            k.quiet += ((withering ? 1.0f : 0.0f) - k.quiet) * (1.0f - std::exp (-dt * (withering ? 0.8f : 3.0f)));
        }
        if (seed)
        {
            seed = false; clear = true; bloomTime = T;
            for (int i = 0; i < 4; ++i)
            {
                const auto p = root != 0 ? at() : juce::Point<float> ((0.15f + rnd() * 0.7f) * sw, 0.15f + rnd() * 0.7f);
                splats.push_back ({ p.x, p.y, seedSize(), 1.0f, {} });
            }
        }
        if (rnd() < band[2] * 0.03f * dt * 60.0f) splats.push_back ({ rnd() * sw, rnd(), 0.01f, 1.0f, {} });
        const double idleGap = 2.8 - (double) S.v[F::bseeds] * 2.0;
        if ((reaction[dBurst] > 0.4f && T - bloomTime > 0.22) || T - bloomTime > idleGap)
        {
            const bool hit = T - bloomTime <= idleGap;
            const float force = 0.4f + S.v[F::bhitk] * 1.2f;
            const int n = ! hit ? 1 : 1 + juce::roundToInt (reaction[dBurst] * S.v[F::bseeds] * 4.0f * force + k.quiet * S.v[F::bwither] * 6.0f);
            bloomTime = T;
            if (hit)
            {
                k.cx = 0.12f + rnd() * 0.76f; k.cy = 0.12f + rnd() * 0.76f;
                if (k.quiet > 0.3f) k.quiet *= 0.2f;
            }
            if (hit && onHit == 1)          // a ring of seeds that grow toward each other
            {
                const auto p = at();
                const float rr = 0.07f + 0.13f * rnd() * force;
                const int count = 5 + juce::roundToInt (force * 7.0f);
                for (int i = 0; i < count; ++i)
                {
                    const float an = (float) i / (float) count * juce::MathConstants<float>::twoPi;
                    splats.push_back ({ juce::jlimit (0.02f * sw, 0.98f * sw, p.x + std::cos (an) * rr), juce::jlimit (0.02f, 0.98f, p.y + std::sin (an) * rr), seedSize() * 0.8f, 1.0f, {} });
                }
            }
            else if (hit && onHit == 2)     // burns a hole in the growth and leaves one seed in it
            {
                const auto p = at();
                splats.push_back ({ p.x, p.y, (0.05f + 0.09f * reaction[dBurst]) * force, -1.0f, {} });
                splats.push_back ({ p.x, p.y, seedSize(), 1.0f, {} });
            }
            else
                for (int i = 0; i < n; ++i) { const auto p = at(); splats.push_back ({ p.x, p.y, seedSize(), 1.0f, {} }); }
        }
        if (dragging) splats.push_back ({ drag.x * sw, drag.y, 0.018f, 1.0f, {} });

        static const float types[3][2] = { { 0.055f, 0.062f }, { 0.03f, 0.0625f }, { 0.029f, 0.057f } };
        bloomSteps += (8.0f + (float) juce::roundToInt (S.v[F::bspeed] * 20.0f)) * 60.0f * dt;
        const int steps = juce::jlimit (1, 40, (int) bloomSteps);
        bloomSteps = juce::jmin (bloomSteps - (float) steps, 40.0f);
        auto& p = bloomStep;
        common (p, S, aspect);
        glUniform1f (p.u ("asp"), sw);
        glUniform2f (p.u ("px"), 1.0f / (float) sim[0].w, 1.0f / (float) sim[0].h);
        glUniform1f (p.u ("fd"), types[kind][0] + (level - 0.4f) * 0.0025f);
        glUniform1f (p.u ("kl"), types[kind][1] - (S.v[F::bbranch] - 0.5f) * 0.005f);
        glUniform2f (p.u ("lean"), 0.0f, S.v[F::blean] * 0.85f);
        glViewport (0, 0, sim[0].w, sim[0].h);
        glActiveTexture (GL_TEXTURE0);
        glUniform1i (p.u ("prev"), 0);
        const float span = (300.0f + 3000.0f * S.v[F::bcover]) * (kind == 1 ? 1.8f : 1.0f);
        for (int it = 0; it < steps; ++it)
        {
            float sp[32] = {};
            const int use = it > 5 ? 0 : juce::jmin (8, (int) splats.size());
            for (int i = 0; i < use; ++i)
            {
                const auto& s = splats[(size_t) i];
                sp[i * 4] = s.x / sw; sp[i * 4 + 1] = s.y; sp[i * 4 + 2] = s.r; sp[i * 4 + 3] = s.amount;
            }
            splats.erase (splats.begin(), splats.begin() + use);
            glUniform4fv (p.u ("sp"), 8, sp);
            glUniform1i (p.u ("ns"), use);
            glUniform1f (p.u ("clr"), it == 0 && clear ? 1.0f : 0.0f);
            glUniform1f (p.u ("up"), it == 0 ? (float) steps / span + k.quiet * S.v[F::bwither] * (float) steps / 260.0f : 0.0f);
            glUniform1f (p.u ("dn"), it == 0 ? (float) steps / 900.0f : 0.0f);
            auto& a = sim[simIndex];
            auto& b = sim[1 - simIndex];
            glBindFramebuffer (GL_FRAMEBUFFER, b.fbo);
            glBindTexture (GL_TEXTURE_2D, a.tex);
            glDrawArrays (GL_TRIANGLES, 0, 3);
            simIndex = 1 - simIndex;
        }
        if (splats.size() > 64) splats.resize (64);

        ensureTrail (W, H);
        auto& s = bloomShow;
        common (s, S, aspect);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        glBindTexture (GL_TEXTURE_2D, sim[simIndex].tex);
        glUniform1i (s.u ("dye"), 0);
        glUniform2f (s.u ("px"), 1.2f / (float) sim[0].w, 1.2f / (float) sim[0].h);
        glUniform1f (s.u ("rot"), theta);
        const float bpsy = moreColours (s, k.s, S, dt, F::bpsy, F::bplfo, F::bprate, F::bpsway, F::bwash, C::bpsyon, C::bcolour, readout);
        glUniform1f (s.u ("psy"), bpsy);
        glUniform1f (s.u ("agek"), S.v[F::bage]);
        glUniform1f (s.u ("sap"), S.v[F::bsap]);
        glUniform1f (s.u ("fresh"), S.v[F::bfresh]);
        glUniform1i (s.u ("surf"), S.w[C::bsurface]);
        glUniform1i (s.u ("mir"), S.w[C::bmirror]);
        glUniform1f (s.u ("halo"), S.v[F::bhalo]);
        glUniform1f (s.u ("ringk"), S.v[F::brings]);
        float ages[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
        for (size_t i = 0; i < onsets.size() && i < 6; ++i) ages[i] = (float) (T - onsets[i].time);
        glUniform1fv (s.u ("ons"), 6, ages);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        trailOut (W, H, dt, aspect, trailAmount, echo, std::abs (bpsy), 1.0f, o);
    }

    glActiveTexture (GL_TEXTURE1); glBindTexture (GL_TEXTURE_2D, 0);
    glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, 0);
    glUseProgram (0);
    glBindVertexArray ((GLuint) oldVao);
}

//==============================================================================
// TV

void Renderer::ensureTv (int w, int h)
{
    if (tvPicture[0].w == w && tvPicture[0].h == h) return;
    tvPicture[0].make (w, h);
    tvPicture[1].make (w, h);
    tvBeam.make (w, h);
    tvIndex = 0;
    tv.form = -1;
}

// VHS streaks: hits add them, and a few arrive on their own
void Renderer::tvStreak (float size)
{
    tv.streaks.insert (tv.streaks.begin(), { 0.08f + random.nextFloat() * 0.84f, T, random.nextFloat() * 0.45f, juce::jmin (1.0f, size * (0.4f + random.nextFloat() * 0.6f)) });
    if (tv.streaks.size() > 6) tv.streaks.resize (6);
}

// Sync: a knock makes the set lose lock. The picture slants and jumps at once, holds there a moment, then
// the set pulls it back in and overshoots
void Renderer::tvUnlock (float strength)
{
    auto rnd = [this] { return random.nextFloat(); };
    auto& y = tv.sync;
    y.skew = (rnd() < 0.5f ? -1.0f : 1.0f) * (0.06f + rnd() * 0.3f) * strength;
    y.skewSpeed = 0.0f;
    y.hold = 0.1f + rnd() * 0.4f;
    y.ySpeed += (rnd() - 0.5f) * 5.0f * strength;
}

// Disturbances: a kind picked by the Melt / Hooks / Bars weights (shear rides along with hooks), then a
// random place, size, length, push and seed
void Renderer::tvEvent (float strength, const Settings& S)
{
    auto rnd = [this] { return random.nextFloat(); };
    const float w[4] = { S.v[F::vmelt], S.v[F::vhook] * 0.7f, S.v[F::vbars], S.v[F::vhook] * 0.4f }, total = w[0] + w[1] + w[2] + w[3];
    if (total < 0.01f) return;
    float u = rnd() * total;
    int type = 0;
    while (type < 3 && u > w[type]) { u -= w[type]; ++type; }
    const float sign = rnd() < 0.5f ? -1.0f : 1.0f;
    float y = 0.15f + rnd() * 0.8f, slant = (rnd() - 0.5f) * 0.8f;
    // Melt keeps to the edges: a shallow strip along the top or bottom, or (more often) a slanted tear that
    // cuts off a corner or runs up one side
    if (type == 0)
    {
        const float base = sign > 0.0f ? 0.0f : 1.0f;
        if (rnd() < 0.6f)
        {
            const float dir = rnd() < 0.5f ? -1.0f : 1.0f, xc = 0.2f + rnd() * 0.6f, depth = 0.18f + rnd() * 0.42f;
            slant = dir * sign * depth / (dir > 0.0f ? 1.0f - xc : xc);
            y = base - slant * (xc - 0.5f) + sign * 0.03f;
        }
        else
        {
            slant = (rnd() - 0.5f) * 0.25f;
            y = base + sign * (0.07f + rnd() * 0.2f);
        }
    }
    Tv::Event e;
    e.type = type + 1;
    e.time = T;
    e.length = (0.5f + rnd() * 2.2f) * (type == 2 ? 0.6f : 1.0f);
    e.y = y;
    e.height = type == 2 ? 0.04f + rnd() * 0.14f : 0.12f + rnd() * 0.45f;
    e.push = sign * (0.04f + rnd() * 0.22f) * (0.6f + strength * 0.6f);
    e.slant = slant;
    e.seed = rnd() * 100.0f;
    tv.events.insert (tv.events.begin(), e);
    if (tv.events.size() > 4) tv.events.resize (4);
    if (rnd() < S.v[F::vlock] * 0.5f) tvUnlock (0.5f + strength * 0.5f);
}

// The figure the scope's beam draws, as oscilloscope artists make them: two or more signals played against
// each other on X and Y. Lissajous: two sines. Rose: a small circle carried round a big one many times.
// Tunnel: a square whose size zigzags between frames that recede. Stack: the beam jumps between the corners
// of a shape, copy after copy. Loops: a square with a fast small circle riding on it.
// Lows swell the figure, mids deepen its modulation, highs make it shiver, hits nudge its phase.
// Nothing on a scope holds still, because no two oscillators stay in step: Evolve sets how far the parts of
// each figure breathe and how far the whole figure (a solid thing, seen in perspective) tumbles; Detune pulls
// the oscillators off their ratio so the line opens into a ribbon. Slew is the circuit's slowness: each jump
// becomes a curve that eases into its target (X slower than Y, so the curves hook).
void Renderer::tvFigure (const Settings& S, float pictureAspect, int gw, int gh)
{
    static const float ratios[6][2] = { { 1, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 3, 5 }, { 4, 5 } };
    constexpr int N = 8192;
    constexpr float TAU = juce::MathConstants<float>::twoPi;
    auto& o = tv.trace;
    o.resize ((size_t) N * 2);
    const int n = juce::jlimit (0, 5, juce::roundToInt (S.v[F::vdet] * 5.0f)), fig = S.w[C::vfig];
    const float lo = tv.s.sb[0], mi = tv.s.sb[1], hi = tv.s.sb[2], A = 0.42f + 0.5f * S.v[F::vsize] * (0.65f + 0.6f * lo), bd = S.v[F::vbend], turn = tv.scope + tv.nudgeEased;
    const float E = S.v[F::vevo], dt2 = S.v[F::vdetune], te = turn * 6.0f * (0.3f + 1.4f * E);
    auto sn = [te] (float f, float p = 0.0f) { return std::sin (te * f + p); };
    const float M = 1.0f + (float) juce::roundToInt (dt2 * 5.0f), eps = dt2 * (0.004f + 0.012f * (0.5f + 0.5f * sn (0.21f)));
    auto square = [] (float th, float& x, float& y) { const float c = std::cos (th), s = std::sin (th), m = juce::jmax (std::abs (c), std::abs (s)); x = c / m; y = s / m; };
    const float ry = E * 0.75f * sn (0.11f), rx = E * 0.5f * sn (0.083f, 1.0f), cay = std::cos (ry), say = std::sin (ry), cax = std::cos (rx), sax = std::sin (rx);
    const float t = (float) std::fmod (T, 3600.0);
    for (int i = 0; i < N; ++i)
    {
        const float s = (float) i / (float) N;
        float x = 0.0f, y = 0.0f, z = 0.0f;
        if (fig == 1)
        {
            const float k = 8.0f + 4.0f * (float) n, th = s * TAU * M, Rr = A * 0.72f * (1.0f + E * 0.12f * sn (0.19f)), r = A * (0.3f + 0.35f * bd + 0.25f * mi + E * 0.22f * sn (0.13f));
            const float q = sn (0.09f), r2 = E * A * 0.22f * q * q, w = (k + 1.0f) * (1.0f + eps);
            x = Rr * std::cos (th + turn * 0.15f) + r * std::cos (w * th - turn * 0.6f) + r2 * std::cos ((k / 2.0f + 1.0f) * th + te * 0.4f);
            y = Rr * std::sin (th + turn * 0.15f) + r * std::sin (w * th - turn * 0.6f) + r2 * std::sin ((k / 2.0f + 1.0f) * th + te * 0.4f);
            z = r * std::sin (w * th - turn * 0.6f) * 0.9f;
        }
        else if (fig == 2)
        {
            const float Fn = 4.0f + (float) n, w = s * Fn, j = std::floor (w), u = w - j;
            float dp = std::fmod (turn * 0.25f, 1.0f); if (dp < 0.0f) dp += 1.0f;
            const float H = 40.0f + 16.0f * (float) n, zt = 1.0f - std::abs (2.0f * std::fmod (u * H, 1.0f) - 1.0f), d = j + 1.0f - dp + zt, zz = A * 2.6f / (0.3f + d);
            const float tw = E * 0.5f * sn (0.1f) * d * 0.35f + dt2 * 0.25f * d, k = 1.0f - juce::jmin (1.0f, zz / (A * 2.2f));
            float cx, cy; square (u * TAU, cx, cy);
            const float asq = 1.3f + E * 0.25f * sn (0.17f), qx = cx * asq * zz, qy = cy * zz * (1.0f + E * 0.15f * sn (0.23f, 2.0f)), ct = std::cos (tw), st = std::sin (tw);
            x = ((bd * 0.5f + E * 0.35f) * std::sin (turn * 0.13f) + mi * 0.2f) * k + qx * ct - qy * st;
            y = (0.25f * bd + E * 0.25f) * std::cos (turn * 0.17f) * k + qx * st + qy * ct;
        }
        else if (fig == 3)
        {
            const int K = 3 + n;
            const float w = s * (float) K * 4.0f;
            const int j = (int) std::floor (w / 4.0f), v = ((int) std::floor (w)) % 4;
            const float c = (float) j - (float) (K - 1) / 2.0f, sc = A * (0.7f + 0.45f * mi) * (1.0f + E * 0.12f * c * sn (0.15f));
            const float V[4][2] = { { -0.55f - E * 0.2f * sn (0.12f, 1.0f), -0.6f }, { -0.05f + (0.25f + E * 0.4f) * std::sin (turn * 0.3f), 0.75f + E * 0.15f * sn (0.2f) },
                                    { 0.5f + E * 0.15f * sn (0.14f), -0.6f }, { 0.82f, -0.15f + (0.2f + E * 0.35f) * std::cos (turn * 0.23f) } };
            const float fan = c * (E * 0.16f * sn (0.2f) + dt2 * 0.12f), cf = std::cos (fan), sf = std::sin (fan), vx = sc * V[v][0], vy = sc * V[v][1];
            x = c * A * 0.2f * (0.6f + bd) * (1.0f + E * 0.5f * sn (0.1f, 2.0f)) + vx * cf - vy * sf;
            y = -c * A * 0.2f * (1.0f + E * 0.5f * sn (0.13f)) + vx * sf + vy * cf;
            z = c * A * 0.3f;
        }
        else if (fig == 4)
        {
            const float th = s * TAU * 2.0f;
            const bool second = s >= 0.5f;
            const float sc = second ? 0.55f + E * 0.15f * sn (0.16f) : 1.0f, ro = second ? turn * 0.2f + E * sn (0.07f) * 1.2f : 0.0f;
            float qx, qy; square (th, qx, qy);
            const float rd = 0.5f + 0.5f * sn (0.15f), mx = qx + (std::cos (th) - qx) * E * rd, my = qy + (std::sin (th) - qy) * E * rd;
            const float K = (30.0f + 14.0f * (float) n) * (1.0f + eps * 0.3f), r = A * (0.05f + 0.3f * bd * (0.4f + mi) + E * 0.08f * (1.0f + sn (0.27f)));
            const float px = mx * A * 1.05f * sc, py = my * A * 0.95f * sc, cr = std::cos (ro), sr = std::sin (ro);
            x = px * cr - py * sr + r * std::cos (K * th + turn + te * 0.5f);
            y = px * sr + py * cr + r * std::sin (K * th * (1.01f + dt2 * 0.02f) + turn + te * 0.5f);
            z = r * std::cos (K * th + turn) * 1.5f + (second ? -A * 0.3f : A * 0.2f);
        }
        else
        {
            const float ra = ratios[n][0], rb = ratios[n][1], th = s * TAU * M, m = 0.6f * mi + E * 0.35f * (0.5f + 0.5f * sn (0.17f)), rb2 = rb * (1.0f + eps);
            x = (A * std::sin (ra * th + turn) + A * 0.3f * m * std::sin ((ra * 3.0f + 1.0f) * th + turn * 1.7f + te * 0.2f)) * 1.2f;
            y = A * std::sin (rb2 * th + E * sn (0.06f) * 1.5f) + A * 0.3f * m * std::sin ((rb * 2.0f + 1.0f) * th - turn * 1.3f);
            z = A * 0.7f * std::sin ((ra + rb) * th + te * 0.3f);
        }
        if (fig != 2)
        {
            const float x1 = x * cay + z * say, z1 = -x * say + z * cay, y1 = y * cax - z1 * sax, z2 = y * sax + z1 * cax, pp = 1.0f / (1.0f - z2 * 0.28f);
            x = x1 * pp; y = y1 * pp;
        }
        o[(size_t) i * 2]     = x + hi * 0.012f * std::sin (s * TAU * 11.0f + t * 1.3f);
        o[(size_t) i * 2 + 1] = y + hi * 0.012f * std::sin (s * TAU * 9.0f + t * 1.1f);
    }
    const float slew = S.v[F::vslew], tc = 1.0f + slew * slew * (float) N * 0.006f * (fig == 2 ? 0.3f : 1.0f), ay = 1.0f - std::exp (-1.0f / tc), ax = 1.0f - std::exp (-1.0f / (tc * 1.8f));
    float fx = o[(size_t) N * 2 - 2], fy = o[(size_t) N * 2 - 1];
    for (int pass = 0; pass < 2; ++pass)
        for (size_t i = 0; i < (size_t) N; ++i)
        {
            fx += (o[i * 2] - fx) * ax;
            fy += (o[i * 2 + 1] - fy) * ay;
            if (pass == 1) { o[i * 2] = fx / pictureAspect; o[i * 2 + 1] = fy; }
        }
    float length = 0.0f;
    for (size_t i = 1; i < (size_t) N; ++i) length += std::hypot ((o[i * 2] - o[i * 2 - 2]) * (float) gw * 0.5f, (o[i * 2 + 1] - o[i * 2 - 1]) * (float) gh * 0.5f);
    tv.traceLength = length;
}

// The film's newest frame goes to the card, if there is a new one. False until the first frame has arrived.
bool Renderer::takeVideoFrame()
{
    if (videoShown != video.get()) { videoShown = video.get(); videoFilled = false; }
    if (videoTex == 0)
    {
        glGenTextures (1, &videoTex);
        glBindTexture (GL_TEXTURE_2D, videoTex);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);      // the tv's picture is far coarser than the film
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    video->newest ([this] (const VideoLoop::Frame& f)
    {
        if (f.width < 2 || f.height < 2 || f.stride < f.width * 4) return;
        glBindTexture (GL_TEXTURE_2D, videoTex);
        glPixelStorei (GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei (GL_UNPACK_ROW_LENGTH, f.stride / 4);
        glTexImage2D (GL_TEXTURE_2D, 0, GL_RGBA8, f.width, f.height, 0, GL_BGRA, GL_UNSIGNED_BYTE, f.data);
        glPixelStorei (GL_UNPACK_ROW_LENGTH, 0);
        glPixelStorei (GL_UNPACK_ALIGNMENT, 4);
        glGenerateMipmap (GL_TEXTURE_2D);
        videoFilled = true;
    });
    return videoFilled;
}

void Renderer::drawTv (const Settings& S, float dt, int W, int H, float aspect, const Out& o, Readout& readout)
{
    auto rnd = [this] { return random.nextFloat(); };
    auto& k = tv;
    const int form = S.w[C::vform];
    const bool taped = form == 1 || form >= 5;          // glitch, vhs and video: the channels with tape faults
    const float t = (float) std::fmod (T, 3600.0);
    ensureTrail (W, H);

    // The sound is slowed right down before it touches the set: about half a second to rise, over a second to fall
    k.s.follow (dt, band, level);
    k.s.colours (dt, S.v[F::vwash]);
    const float vpsy = S.v[F::vpsy];
    k.s.psyNow = vpsy;
    k.s.psyPhase += dt * 0.5f * vpsy;

    // Motion: the picture drifts on its own, faster with the mids; hits nudge the scope round and, now and then,
    // roll the picture a whole frame
    const float drift = (0.05f + S.v[F::vdrift] * 0.9f) * (0.4f + S.v[F::speed] * 1.2f) * (1.0f + k.s.sb[1] * 0.8f + reaction[dStir] * S.v[F::stir] * 0.4f);
    k.scope += dt * drift * 0.6f;
    k.drift += dt * drift;
    k.nudgeEased += (k.nudge - k.nudgeEased) * (1.0f - std::exp (-dt * 2.5f));
    k.rollTo += dt * S.v[F::vhold] * 0.12f;
    k.roll += (k.rollTo - k.roll) * (1.0f - std::exp (-dt * 1.6f));
    if (k.roll > 64.0f) { k.roll -= 64.0f; k.rollTo -= 64.0f; }         // only the part of a frame matters, so it can run for hours

    // The tape transport (tracking error and tension) and the set's sync, both knocked by hits
    {
        auto& tp = k.tape;
        auto& y = k.sync;
        const float ds = juce::jmin (dt, 0.03f);
        tp.knock *= std::exp (-dt * 0.5f);
        tp.tension *= std::exp (-dt * 0.8f);
        tp.tracking = juce::jlimit (-1.0f, 1.0f, (std::sin (t * 0.11f) + 0.6f * std::sin (t * 0.043f + 1.3f)) * 0.4f + tp.knock);
        tp.y = std::fmod (std::fmod (tp.y + dt * tp.tracking * 0.3f, 1.0f) + 1.0f, 1.0f);
        if (y.hold > 0.0f) y.hold -= dt;
        else { y.skewSpeed += (-y.skew * 200.0f - y.skewSpeed * 9.0f) * ds; y.skew += y.skewSpeed * ds; }
        y.ySpeed += (-y.y * 70.0f - y.ySpeed * 6.0f) * ds;
        y.y += y.ySpeed * ds;
        if (rnd() < dt * S.v[F::vsig] * S.v[F::vlock] * 1.5f) tvUnlock (0.5f);
        ++k.frames;
        // Head clog builds up as the tape runs and a hit knocks it clear; the colour reference drifts one way
        // and snaps back when it has gone too far
        const float clog = S.v[F::vclog], lock = S.v[F::vclock];
        k.clog = clog > 0.0f ? juce::jmin (1.0f, k.clog + dt * clog * 0.14f * (0.4f + k.s.level)) : 0.0f;
        auto& q = k.colour;
        q.hue += dt * q.dir * lock * 0.35f * (0.5f + k.s.sb[1] * 2.0f);
        if (std::abs (q.hue) > 0.2f + 1.9f * lock || lock <= 0.0f) { q.hue = 0.0f; q.dir = rnd() < 0.5f ? -1.0f : 1.0f; }
        if (q.lost > 0.0f) q.lost -= dt;
        k.shuttle.pos += dt * k.shuttle.speed;
    }

    // Its own low resolution picture: Pixels is how many lines it has (the scope is worked out twice as fine)
    const float pasp = S.w[C::vaspect] != 0 ? juce::jmin (aspect, 4.0f / 3.0f) : aspect;
    // (and a film is shown finer still, or nothing in it could be made out; its pink is held back for the same reason)
    const float pinkNow = S.v[F::vpink] * (form == 6 ? 0.45f : 1.0f);
    const int gh = juce::roundToInt (form == 6 ? 96.0f + S.v[F::vpix] * 384.0f : (48.0f + S.v[F::vpix] * 232.0f) * (form == 0 ? 2.0f : 1.0f)), gw = juce::jmax (8, juce::roundToInt ((float) gh * pasp));
    ensureTv (gw, gh);
    auto& ta = tvPicture[tvIndex];
    auto& tb = tvPicture[1 - tvIndex];
    if (k.form != form)
    {
        // The fourth channel of the picture carries the pink trail, so a fresh picture starts with none
        k.form = form;
        glClearColor (0, 0, 0, 0);
        for (auto* x : { &ta, &tb }) { glBindFramebuffer (GL_FRAMEBUFFER, x->fbo); glClear (GL_COLOR_BUFFER_BIT); }
        glClearColor (0, 0, 0, 1);
    }

    if (form == 0)
    {
        // Scope: lines carry the trace, points add the dwell (they pile up wherever the beam is slow)
        tvFigure (S, pasp, gw, gh);
        const int N = (int) k.trace.size() / 2;
        const float length = juce::jmax (k.traceLength, 1.0f), base = juce::jmin (0.8f, 9.0f * (float) gh / length);
        glBindFramebuffer (GL_FRAMEBUFFER, tvBeam.fbo);
        glViewport (0, 0, gw, gh);
        glClearColor (0, 0, 0, 0);
        glClear (GL_COLOR_BUFFER_BIT);
        glClearColor (0, 0, 0, 1);
        glUseProgram (beamProgram);
        glBindVertexArray (beamVao);
        glBindBuffer (GL_ARRAY_BUFFER, beamVbo);
        glBufferData (GL_ARRAY_BUFFER, (GLsizeiptr) (k.trace.size() * sizeof (float)), k.trace.data(), GL_DYNAMIC_DRAW);
        glEnable (GL_BLEND);
        glBlendFunc (GL_ONE, GL_ONE);
        glUniform1f (beamEnergy, base);
        glDrawArrays (GL_LINE_STRIP, 0, N);
        glUniform1f (beamEnergy, base * S.v[F::vdwell] * 1.1f * length / (float) N);
        glDrawArrays (GL_POINTS, 0, N);
        glDisable (GL_BLEND);
        glBindBuffer (GL_ARRAY_BUFFER, vbo);
        glBindVertexArray (vao);
    }

    float ages[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
    for (size_t i = 0; i < onsets.size() && i < 6; ++i) ages[i] = (float) (T - onsets[i].time);
    {
        auto& p = tvSrc;
        common (p, S, aspect);
        glBindFramebuffer (GL_FRAMEBUFFER, tb.fbo);
        glViewport (0, 0, gw, gh);
        glActiveTexture (GL_TEXTURE2); glBindTexture (GL_TEXTURE_2D, tvBeam.tex); glUniform1i (p.u ("bm"), 2);
        glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, ta.tex);     glUniform1i (p.u ("prev"), 0);
        glUniform1f (p.u ("grid"), S.v[F::vgrid]);
        glUniform1f (p.u ("asp"), (float) gw / (float) gh);
        const bool feedbackChannel = form == 3;
        const float glow = S.v[F::vtrails];
        glUniform2f (p.u ("res"), (float) gw, (float) gh);
        glUniform1i (p.u ("form"), form);
        glUniform1i (p.u ("colm"), S.w[C::vcolour]);
        glUniform1i (p.u ("npt"), 96);
        {
            // The XY trace the other channels use: two slow sine waves against each other, with a second harmonic
            // for the mids and a fine shiver for the highs
            static const float ratios[6][2] = { { 1, 1 }, { 1, 2 }, { 2, 3 }, { 3, 4 }, { 3, 5 }, { 4, 5 } };
            constexpr int N = 96;
            float a[N * 2];
            const auto& r = ratios[juce::jlimit (0, 5, juce::roundToInt (S.v[F::vdet] * 5.0f))];
            const float A = 0.32f + 0.42f * S.v[F::vsize] * (0.65f + 0.6f * k.s.sb[0]) + 0.06f * S.v[F::vbend] * k.s.sb[0], m = 0.6f * k.s.sb[1], hi = k.s.sb[2], turn = k.scope + k.nudgeEased;
            for (int i = 0; i < N; ++i)
            {
                const float s = (float) i / (float) (N - 1) * juce::MathConstants<float>::twoPi;
                a[i * 2]     = (A * std::sin (r[0] * s + turn) + A * 0.3f * m * std::sin ((r[0] * 3.0f + 1.0f) * s + turn * 1.7f)) * 1.2f + hi * 0.012f * std::sin (s * 11.0f + t * 1.3f);
                a[i * 2 + 1] = A * std::sin (r[1] * s) + A * 0.3f * m * std::sin ((r[1] * 2.0f + 1.0f) * s - turn * 1.3f) + hi * 0.012f * std::sin (s * 9.0f + t * 1.1f);
            }
            glUniform2fv (p.u ("pts"), N, a);
        }
        glUniform1f (p.u ("det"), S.v[F::vdet]);
        glUniform1f (p.u ("size"), S.v[F::vsize]);
        glUniform1f (p.u ("bend"), S.v[F::vbend]);
        glUniform1f (p.u ("dec"), glow < 0.02f ? 0.0f : std::pow (feedbackChannel ? 0.6f + 0.25f * glow : 0.72f + 0.27f * glow, dt * 60.0f));
        k.feedback += dt * drift * (0.35f + 1.2f * k.s.sb[0]);
        k.glitchKick *= std::exp (-dt * 2.2f);
        k.glitchTime += dt * (0.25f + drift * 0.8f);
        glUniform1f (p.u ("gt"), k.glitchTime);
        glUniform1f (p.u ("gk"), k.glitchKick);
        glUniform1f (p.u ("tear"), S.v[F::vtear]);
        glUniform1f (p.u ("fold"), S.v[F::vfold]);
        glUniform1f (p.u ("smear"), S.v[F::vsmear]);
        glUniform1f (p.u ("pink"), pinkNow);
        glUniform1f (p.u ("track"), S.v[F::vtrack]);
        glUniform1f (p.u ("steps"), S.v[F::vsteps]);
        glUniform1i (p.u ("pat"), S.w[C::vpat]);
        glUniform1i (p.u ("tape"), S.w[C::vtape]);
        glUniform1i (p.u ("fsh"), S.w[C::vfshape]);
        glUniform1i (p.u ("lsh"), S.w[C::vlshape]);
        glUniform1f (p.u ("zones"), form == 6 ? 0.0f : S.v[F::vzone]);
        glUniform1f (p.u ("vary"), S.v[F::vvary]);
        glUniform1f (p.u ("stk"), S.v[F::vstk]);
        glUniform1f (p.u ("rain"), S.v[F::vrain]);
        glUniform1f (p.u ("vnz"), S.v[F::vnoise]);
        glUniform1f (p.u ("jit"), S.v[F::vjit]);
        glUniform1f (p.u ("head"), S.v[F::vhead]);
        glUniform1f (p.u ("tpy"), k.tape.y);
        glUniform1f (p.u ("tpk"), juce::jmin (1.0f, 0.3f + std::abs (k.tape.tracking) * 1.2f));
        glUniform1f (p.u ("ten"), juce::jmin (1.0f, k.tape.tension + 0.12f * (1.0f + std::sin (t * 0.3f))));
        glUniform1f (p.u ("flag"), S.v[F::vflag]);
        if (form >= 5 && rnd() < dt * (0.15f + 0.5f * S.v[F::vstk]) * (S.w[C::vtape] == 1 ? 2.0f : 1.0f)) tvStreak (0.25f + rnd() * 0.4f);
        {
            float a[24] = {};
            for (size_t i = 0; i < 6; ++i)
            {
                if (i < k.streaks.size()) { const auto& q = k.streaks[i]; a[i * 4] = q.y; a[i * 4 + 1] = (float) (T - q.time); a[i * 4 + 2] = q.x; a[i * 4 + 3] = q.size; }
                else a[i * 4 + 1] = -1.0f;
            }
            glUniform4fv (p.u ("strk"), 6, a);
        }
        {
            // Video: the film's newest frame, fitted to the screen. Fill covers the screen and cuts the film's sides
            // (or its top and bottom); fit shows all of it with black bars. With no film the set shows a test card
            glActiveTexture (GL_TEXTURE3);
            const bool playing = form == 6 && video != nullptr && takeVideoFrame();
            if (playing)
            {
                video->setRate (videoRate (S.v[F::vvspeed]));
                glBindTexture (GL_TEXTURE_2D, videoTex);
            }
            glUniform1i (p.u ("vid"), 3);
            glActiveTexture (GL_TEXTURE0);
            const float q = ((float) gw / (float) gh) / (playing ? juce::jmax (0.05f, video->aspect()) : 1.0f);
            const bool fill = S.w[C::vvfit] == 0;
            glUniform2f (p.u ("vsc"), fill ? juce::jmin (q, 1.0f) : juce::jmax (q, 1.0f), fill ? (q < 1.0f ? 1.0f : 1.0f / q) : (q < 1.0f ? 1.0f / q : 1.0f));
            glUniform1f (p.u ("vok"), playing ? 1.0f : 0.0f);
            glUniform1f (p.u ("vbri"), S.v[F::vvbright]);
            glUniform1f (p.u ("vtnt"), S.v[F::vvtint]);
            glUniform1f (p.u ("vpmp"), S.v[F::vvpump]);
        }
        glUniform1i (p.u ("mir"), S.w[C::vmirror]);
        glUniform1f (p.u ("fz"), k.feedback);
        glUniform1f (p.u ("fr"), 0.12f + 0.3f * S.v[F::vbend] + 0.35f * k.s.sb[1]);
        glUniform1f (p.u ("fh"), 0.04f + S.v[F::vwash] * 0.25f);
        glUniform1f (p.u ("wash"), S.v[F::vwash]);
        glUniform1f (p.u ("cstep"), k.s.swapEased);
        glUniform1f (p.u ("cflow"), k.s.flow);
        glUniform1f (p.u ("dph"), k.drift);
        glUniform1f (p.u ("psy"), vpsy);
        glUniform1f (p.u ("pph"), k.s.psyPhase);
        glUniform3fv (p.u ("sb"), 1, k.s.sb);
        glUniform1fv (p.u ("ons"), 6, ages);
        glDrawArrays (GL_TRIANGLES, 0, 3);
        tvIndex = 1 - tvIndex;
    }
    {
        auto& p = tvShow;
        common (p, S, aspect);
        glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
        glViewport (0, 0, W, H);
        glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, tb.tex); glUniform1i (p.u ("src"), 0);
        glUniform2f (p.u ("res"), (float) gw, (float) gh);
        glUniform2f (p.u ("scr"), (float) W * pasp / aspect, (float) H);
        glUniform1i (p.u ("look"), S.w[C::vsurface]);
        glUniform1f (p.u ("curve"), S.v[F::vcurve]);
        glUniform1f (p.u ("scan"), S.v[F::vscan]);
        glUniform1f (p.u ("mask"), S.v[F::vmask]);
        glUniform1f (p.u ("bloomk"), S.v[F::vglow]);
        if (taped && rnd() < dt * S.v[F::voften] * 0.5f) tvEvent (0.3f, S);
        k.events.erase (std::remove_if (k.events.begin(), k.events.end(), [this] (const Tv::Event& e) { return T - e.time >= (double) e.length; }), k.events.end());
        {
            float a[16] = {}, b[16] = {};
            for (size_t i = 0; i < k.events.size() && i < 4; ++i)
            {
                const auto& e = k.events[i];
                a[i * 4] = (float) e.type; a[i * 4 + 1] = (float) (T - e.time) / e.length; a[i * 4 + 2] = e.y; a[i * 4 + 3] = e.height;
                b[i * 4] = e.push; b[i * 4 + 1] = e.slant; b[i * 4 + 2] = e.seed; b[i * 4 + 3] = e.length;
            }
            glUniform4fv (p.u ("ev"), 4, a);
            glUniform4fv (p.u ("ev2"), 4, b);
            glUniform1i (p.u ("evon"), taped ? 1 : 0);
        }
        glUniform1f (p.u ("glass"), S.v[F::vglass]);
        glUniform1f (p.u ("bleed"), S.v[F::vbleed]);
        glUniform1f (p.u ("ghost"), S.v[F::vghost]);
        glUniform1f (p.u ("snow"), S.v[F::vsnow]);
        glUniform1f (p.u ("roll"), std::fmod (std::fmod (k.roll + k.sync.y, 1.0f) + 1.0f, 1.0f));
        glActiveTexture (GL_TEXTURE1); glBindTexture (GL_TEXTURE_2D, ta.tex); glUniform1i (p.u ("old"), 1);
        glActiveTexture (GL_TEXTURE0);
        glUniform1f (p.u ("par"), pasp);
        glUniform1f (p.u ("clog"), juce::jmax (0.0f, (k.clog - 0.15f) / 0.85f) * juce::jmin (1.0f, 0.5f + S.v[F::vclog]));
        glUniform1f (p.u ("chue"), k.colour.hue);
        glUniform1f (p.u ("cband"), k.colour.lost > 0.0f ? 1.0f : 0.0f);
        glUniform1f (p.u ("hum"), S.v[F::vhum]);
        glUniform4f (p.u ("shut"), T - k.shuttle.from < (double) k.shuttle.length ? 1.0f : 0.0f, k.shuttle.pos, k.shuttle.count, k.shuttle.seed);
        glUniform1f (p.u ("pink"), taped ? pinkNow : 0.0f);
        glUniform1f (p.u ("chroma"), S.v[F::vchroma]);
        glUniform1f (p.u ("age"), S.v[F::vage]);
        glUniform1f (p.u ("sig"), S.v[F::vsig]);
        glUniform1f (p.u ("skw"), k.sync.skew);
        glUniform1f (p.u ("pull"), S.v[F::vpull]);
        glUniform1f (p.u ("lace"), S.v[F::vlace]);
        glUniform1f (p.u ("ring"), S.v[F::vring]);
        glUniform1f (p.u ("fld"), (float) (k.frames % 2));
        glUniform1f (p.u ("wob"), S.v[F::vsync]);
        glUniform1f (p.u ("split"), S.v[F::vsplit]);
        glUniform1f (p.u ("streak"), S.v[F::vstreak]);
        glUniform1f (p.u ("scram"), S.v[F::vscram]);
        glUniform1f (p.u ("burn"), S.v[F::vburn]);
        glUniform1f (p.u ("keyk"), S.v[F::vkey]);
        glUniform1f (p.u ("gt"), k.glitchTime);
        glUniform1f (p.u ("tear"), S.v[F::vsync] * k.s.hitEased);
        glUniform3fv (p.u ("sb"), 1, k.s.sb);
        glDrawArrays (GL_TRIANGLES, 0, 3);
    }
    readout.roll.store (k.roll);
    readout.psyNow.store (vpsy);
    const bool echo = S.w[C::vtrails] == 1;
    trailOut (W, H, dt, aspect, echo ? S.v[F::vtrails] * 0.8f : 0.0f, echo, std::abs (vpsy), 0.0f, o);
    glActiveTexture (GL_TEXTURE3); glBindTexture (GL_TEXTURE_2D, 0);
    glActiveTexture (GL_TEXTURE2); glBindTexture (GL_TEXTURE_2D, 0);
}
}
