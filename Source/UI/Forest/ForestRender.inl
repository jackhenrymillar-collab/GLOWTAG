// Forest: the renderer. Surfaces first, then light, water, mist, and the camera finish (port of 04_tex.js,
// the drawing half of 06_chunks.js and 08_render.js). Included inside the body of Forest::Engine.

// ---- texture maps, painted once at start-up: colour + height, then bump + roughness + crevice shade
static constexpr int TEXN = 2048, CUTN = 1024, NMAT = 7, NCUT = 7;
GLuint texA = 0, texN = 0, texC = 0;
GLuint arrayTex (int n, int layers)
{
    GLuint t = 0; glGenTextures (1, &t); glBindTexture (GL_TEXTURE_2D_ARRAY, t);
    int lv = 0; for (int s = n; s >= 1; s >>= 1, ++lv) glTexImage3D (GL_TEXTURE_2D_ARRAY, lv, GL_RGBA8, s, s, layers, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri (GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, lv - 1);
    glTexParameteri (GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri (GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    GLfloat most = 1; glGetFloatv (0x84FF, &most); if (glGetError() == GL_NO_ERROR && most > 1) glTexParameterf (GL_TEXTURE_2D_ARRAY, 0x84FE, std::min (16.0f, most));      // stays crisp seen at a low angle
    glTexParameterf (GL_TEXTURE_2D_ARRAY, GL_TEXTURE_LOD_BIAS, -0.4f);                                                                    // a little finer than the card would pick: the frame smoothing takes the shimmer out
    return t;
}
void paintLayers (Prog& pr, GLuint t, int n, int layers, GLuint uA)
{
    GLuint f = 0; glGenFramebuffers (1, &f); glBindFramebuffer (GL_FRAMEBUFFER, f); glViewport (0, 0, n, n); glDisable (GL_DEPTH_TEST); glDisable (GL_BLEND);
    for (int i = 0; i < layers; ++i)
    {
        glFramebufferTextureLayer (GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, t, 0, i); const GLenum b = GL_COLOR_ATTACHMENT0; glDrawBuffers (1, &b);
        use (pr); U ("uLayer", i); if (uA) UT ("uA", uA); fsq();
    }
    glBindFramebuffer (GL_FRAMEBUFFER, 0); glDeleteFramebuffers (1, &f); glBindTexture (GL_TEXTURE_2D_ARRAY, t); glGenerateMipmap (GL_TEXTURE_2D_ARRAY);
}
bool makeTextures()
{
    Prog a, n, c;
    if (! makeProg (a, ForestShaders::FSV, ForestShaders::TEX_A, {}, "textures") || ! makeProg (n, ForestShaders::FSV, ForestShaders::TEX_N, {}, "bumps") || ! makeProg (c, ForestShaders::FSV, ForestShaders::TEX_C, {}, "leaves")) return false;
    texA = arrayTex (TEXN, NMAT); texN = arrayTex (TEXN, NMAT); texC = arrayTex (CUTN, NCUT);
    paintLayers (a, texA, TEXN, NMAT, 0); paintLayers (n, texN, TEXN, NMAT, texA); paintLayers (c, texC, CUTN, NCUT, 0);
    glBindTexture (GL_TEXTURE_2D_ARRAY, texC); glTexParameteri (GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri (GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    for (Prog* p : { &a, &n, &c }) glDeleteProgram (p->p);
    return true;
}

// ---- the shapes and the pieces of forest on the card
GLuint lightBuf = 0, lightVAO = 0, terrainIB = 0, zeroInst = 0; int lightCount = 0;
std::vector<ShapeGL> farGL;         // trees far ahead: the same shape without its small leaves
const D FARZ = 44;
std::vector<int> ORD, lodOf; std::vector<uint8_t> isG, isFlower, smallP, shadowSkip, flyCode, isMush, isLod;
void makeMeshes()
{
    farGL.assign (MESH.size(), ShapeGL {});
    for (size_t k = 0; k < MESH.size(); ++k)
    {
        auto& s = MESH[k]; makeMesh (s.gl, s.verts, s.nv, s.idx, s.ni, s.wide);
        float r2 = 0, hy = 0; for (uint32_t q = 0; q < s.nv; ++q) { const float* v = s.verts + (size_t) q * 12; r2 = std::max (r2, v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); hy = std::max (hy, std::abs (v[1])); }
        s.rad = std::sqrt (r2); s.hgt = hy;
        // A far tree is drawn without its small leaves: from there the big leaf cards have already taken their place.
        const std::string& nm = s.name;
        if (nm.size() == 3 && nm[0] == 't' && nm[1] >= '0' && nm[1] <= '9')
        {
            std::vector<uint32_t> I; I.reserve (s.ni);
            auto ix = [&] (uint32_t q) { if (s.wide) { uint32_t v; std::memcpy (&v, (const uint8_t*) s.idx + (size_t) q * 4, 4); return v; } uint16_t v; std::memcpy (&v, (const uint8_t*) s.idx + (size_t) q * 2, 2); return (uint32_t) v; };
            auto small = [&] (uint32_t vi) { const float* v = s.verts + (size_t) vi * 12; const float lr = v[9] - std::floor (v[9]); return v[8] > .5f && v[8] < 1.5f && lr > .5f; };
            for (uint32_t q = 0; q + 2 < s.ni; q += 3) { const uint32_t a = ix (q), b = ix (q + 1), c = ix (q + 2); if (small (a) && small (b) && small (c)) continue; I.push_back (a); I.push_back (b); I.push_back (c); }
            if (I.size() < s.ni)
            {
                ShapeGL& m = farGL[k]; glGenVertexArrays (1, &m.vao); glBindVertexArray (m.vao); glBindBuffer (GL_ARRAY_BUFFER, s.gl.vb); meshAttribs();
                glGenBuffers (1, &m.ib); glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, m.ib); glBufferData (GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr) (I.size() * 4), I.data(), GL_STATIC_DRAW);
                glGenBuffers (1, &m.inst); glBindBuffer (GL_ARRAY_BUFFER, m.inst); instAttribs();
                glBindVertexArray (0); m.n = (int) I.size(); m.type = GL_UNSIGNED_INT; m.count = 0;          // m.vb stays 0: the corners belong to the near shape
            }
        }
    }
    meshBytes.clear(); meshBytes.shrink_to_fit(); for (auto& s : MESH) { s.verts = nullptr; s.idx = nullptr; }
    glGenBuffers (1, &lightBuf); glGenVertexArrays (1, &lightVAO); glBindVertexArray (lightVAO); glBindBuffer (GL_ARRAY_BUFFER, lightBuf);
    for (int i = 0; i < 2; ++i) { glEnableVertexAttribArray ((GLuint) i); glVertexAttribPointer ((GLuint) i, 4, GL_FLOAT, GL_FALSE, 32, (const void*) (intptr_t) (i * 16)); glVertexAttribDivisor ((GLuint) i, 1); }
    glBindVertexArray (0);
    std::vector<uint16_t> I; const int N = CR + 1;
    for (int j = 0; j < CR; ++j) for (int i = 0; i < CR; ++i) { const int a = j * N + i; for (int q : { a, a + N, a + N + 1, a, a + N + 1, a + 1 }) I.push_back ((uint16_t) q); }
    glGenBuffers (1, &terrainIB); glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, terrainIB); glBufferData (GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr) (I.size() * 2), I.data(), GL_STATIC_DRAW);
    const float z[12] = {}; glGenBuffers (1, &zeroInst); glBindBuffer (GL_ARRAY_BUFFER, zeroInst); glBufferData (GL_ARRAY_BUFFER, sizeof (z), z, GL_STATIC_DRAW);
    // per kind: what the drawing needs to know about it
    const size_t n = (size_t) NT; isG.assign (n, 0); isFlower.assign (n, 0); smallP.assign (n, 0); shadowSkip.assign (n, 0); flyCode.assign (n, 0); isMush.assign (n, 0); isLod.assign (n, 0); lodOf.assign (n, 0);
    std::vector<int> pri (n, 1);
    for (int t = 0; t < NT; ++t)
    {
        const std::string& nm = MESH[(size_t) t].name; const size_t i = (size_t) t; auto is = [&] (const char* s) { return nm == s; }; auto starts = [&] (const char* s) { return nm.rfind (s, 0) == 0; };
        const bool digit1 = nm.size() > 1 && nm[1] >= '0' && nm[1] <= '9';
        isG[i] = nm[0] == 'g'; isFlower[i] = is ("flower");
        for (const char* s : { "hosta", "foxglove", "cattail", "horsetail", "cushion", "bramble", "fiddle", "twig", "cone", "leafpile", "proot", "paver", "paver2", "string", "string2", "hlamp", "tubel" }) if (is (s)) smallP[i] = 1;
        isMush[i] = nm[0] == 'm' && nm.size() <= 3 && ! is ("moth"); isLod[i] = isMush[i] && nm.size() == 3; lodOf[i] = isLod[i] ? ty (nm.substr (0, 2)) : t;
        shadowSkip[i] = isG[i] || isFlower[i] || is ("pad") || is ("lily") || is ("bfly") || is ("moth") || is ("lantern") || is ("vine") || is ("dfly") || is ("bat") || is ("frog") || smallP[i] || isLod[i] || (nm[0] == 'b' && nm.size() == 2) || nm[0] == 'i';
        flyCode[i] = is ("bfly") ? 1 : is ("moth") ? 2 : is ("frog") ? 3 : is ("dfly") ? 4 : is ("bat") ? 5 : 0;
        const bool big = (nm[0] == 't' && digit1) || (nm[0] == 'm' && digit1 && nm.size() == 2) || starts ("rock") || is ("log") || is ("stump") || is ("arch") || is ("plank") || starts ("cabin") || is ("bridge") || is ("pier") || is ("hollow");
        pri[i] = big ? 0 : (isG[i] || smallP[i] || isFlower[i]) ? 2 : 1;
    }
    ORD.resize (n); for (int t = 0; t < NT; ++t) ORD[(size_t) t] = t;
    std::stable_sort (ORD.begin(), ORD.end(), [&] (int a, int b) { return pri[(size_t) a] < pri[(size_t) b]; });
}
void uploadChunk (Chunk& c)
{
    glGenVertexArrays (1, &c.gl.vao); glBindVertexArray (c.gl.vao); glGenBuffers (1, &c.gl.vb); glBindBuffer (GL_ARRAY_BUFFER, c.gl.vb);
    glBufferData (GL_ARRAY_BUFFER, (GLsizeiptr) (c.V.size() * 4), c.V.data(), GL_STATIC_DRAW); meshAttribs();
    glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, terrainIB); glBindBuffer (GL_ARRAY_BUFFER, zeroInst); instAttribs();
    if (! c.rootI.empty())
    {
        makeMesh (c.gl.roots, c.rootV.data(), c.rootV.size() / 12, c.rootI.data(), c.rootI.size(), true); setInst (c.gl.roots, c.rootInst, 12);
    }
    glBindVertexArray (0); c.V.clear(); c.V.shrink_to_fit(); c.rootV.clear(); c.rootV.shrink_to_fit(); c.rootI.clear(); c.rootI.shrink_to_fit();
}
void freeChunk (Chunk& c) { if (c.gl.vao) glDeleteVertexArrays (1, &c.gl.vao); if (c.gl.vb) glDeleteBuffers (1, &c.gl.vb); freeMesh (c.gl.roots); c.gl = {}; }
void drawTerrain (const Chunk& c) { glBindVertexArray (c.gl.vao); glDrawElementsInstanced (GL_TRIANGLES, CR * CR * 6, GL_UNSIGNED_SHORT, nullptr, 1); }

std::map<std::pair<int, int>, ChunkP> chunks;         // keyed (cz, cx)
bool mergeDirty = false; D mergeG = 1, mergeZ = -1e9, GDENS = 1; std::vector<float> mergeBuf, mergeFar;
void mergeInstances (D camZ, bool moveOnly = false)
{
    mergeZ = camZ; mergeG = GDENS; const D gB = mergeG + .06;
    for (int t = 0; t < NT; ++t)
    {
        const size_t ti = (size_t) t; const bool grassy = isG[ti] || isFlower[ti], mush = isMush[ti], hasFar = farGL[ti].vao != 0; if (moveOnly && ! grassy && ! mush && ! hasFar) continue;
        const bool lod = isLod[ti]; const size_t src = (size_t) lodOf[ti]; auto& a = mergeBuf; a.clear();
        for (auto& kv : chunks)
        {
            const Chunk& c = *kv.second; const auto& p = c.inst[src]; if (p.empty()) continue;
            if (grassy)
            {
                if (c.cz * CS > camZ + 60 || c.cz * CS + CS < camZ - 12) continue;
                for (size_t i = 0; i < p.size(); i += 12)
                {
                    const D dz = p[i + 2] - camZ; if (dz < -5 || dz > 60) continue; const D u = std::min (1.0, std::max (0.0, (dz - 4 - 19.6) / 36.4));
                    if (p[i + 10] > gB * (1 - u * u * (3 - 2 * u))) continue; a.insert (a.end(), p.begin() + (long) i, p.begin() + (long) i + 12);
                }
            }
            else if (mush)
            {
                for (size_t i = 0; i < p.size(); i += 12)
                {
                    const D dz = p[i + 2] - camZ; if (dz < -8) continue; const bool far = dz > 17 || (p[i + 3] < .22f && dz > 9); if (far != lod) continue;
                    a.insert (a.end(), p.begin() + (long) i, p.begin() + (long) i + 12);
                }
            }
            else if (hasFar)
            {
                for (size_t i = 0; i < p.size(); i += 12) { auto& to = p[i + 2] - camZ > FARZ ? mergeFar : a; to.insert (to.end(), p.begin() + (long) i, p.begin() + (long) i + 12); }
            }
            else a.insert (a.end(), p.begin(), p.end());
        }
        setInst (MESH[ti].gl, a.data(), a.size());
        if (hasFar) { setInst (farGL[ti], mergeFar.data(), mergeFar.size()); mergeFar.clear(); }
    }
    if (moveOnly) return;
    std::vector<float> L; for (auto& kv : chunks) L.insert (L.end(), kv.second->lights.begin(), kv.second->lights.end());
    glBindBuffer (GL_ARRAY_BUFFER, lightBuf); glBufferData (GL_ARRAY_BUFFER, (GLsizeiptr) (L.size() * 4), L.data(), GL_DYNAMIC_DRAW); lightCount = (int) (L.size() / 8);
}
// ---- the world is built on other cores -------------------------------------------------------------------------------
// Each builder thread has an Engine of its own that only ever runs the world and chunk code (no drawing), so nothing is
// shared but the queue below. A chunk comes out the same whichever thread makes it: it depends only on its place and on
// the world settings, which every builder copies when they change.
struct BuildPool
{
    std::mutex m; std::condition_variable cv, done;
    std::deque<std::pair<int, int>> jobs;                       // (cx, cz), nearest first
    std::set<std::pair<int, int>> building;
    std::map<std::pair<int, int>, ChunkP> ready;
    int gen = 0; bool quit = false; WorldParams wp; MorePicks wq;
    std::vector<pthread_t> th; std::vector<std::unique_ptr<Engine>> eng;
};
struct BuildArg { BuildPool* pool; Engine* e; };
std::unique_ptr<BuildPool> pool; std::vector<std::unique_ptr<BuildArg>> poolArgs;
static void* buildMain (void* a)
{
    BuildPool& P = *((BuildArg*) a)->pool; Engine& w = *((BuildArg*) a)->e; int mine = -1;
    for (;;)
    {
        std::unique_lock<std::mutex> lk (P.m);
        P.cv.wait (lk, [&] { return P.quit || ! P.jobs.empty(); });
        if (P.quit) return nullptr;
        const auto k = P.jobs.front(); P.jobs.pop_front(); P.building.insert (k); const int g = P.gen;
        if (mine != g) { w.WP = P.wp; w.WQ = P.wq; }
        lk.unlock();
        if (mine != g) { w.worldReset(); mine = g; }
        ChunkP c = w.buildChunk (k.first, k.second);
        lk.lock();
        if (g == P.gen) { P.building.erase (k); P.ready[k] = std::move (c); }
        P.done.notify_all();
    }
}
void startPool()
{
    if (pool != nullptr) return;
    pool = std::make_unique<BuildPool>(); pool->wp = WP; pool->wq = WQ;
    const int n = std::max (1, std::min (4, (int) std::thread::hardware_concurrency() - 2));
    pthread_attr_t at; pthread_attr_init (&at); pthread_attr_setstacksize (&at, 16u << 20);      // the chunk code is one very large function
    for (int i = 0; i < n; ++i)
    {
        auto e = std::make_unique<Engine>(); e->MESH = MESH; e->typeIx = typeIx; e->TI = TI; e->NT = NT; e->catField = catField; e->catK = catK; e->WP = WP; e->WQ = WQ;
        poolArgs.push_back (std::make_unique<BuildArg> (BuildArg { pool.get(), e.get() })); pool->eng.push_back (std::move (e));
        pthread_t t; if (pthread_create (&t, &at, &Engine::buildMain, poolArgs.back().get()) == 0) pool->th.push_back (t);
    }
    pthread_attr_destroy (&at);
}
void stopPool()
{
    if (pool == nullptr) return;
    { std::lock_guard<std::mutex> lk (pool->m); pool->quit = true; pool->jobs.clear(); }
    pool->cv.notify_all(); for (auto& t : pool->th) pthread_join (t, nullptr);
    pool.reset(); poolArgs.clear();
}
~Engine() { stopPool(); }
void poolNewWorld()          // the world's settings changed: what was asked for or made before no longer counts
{
    if (pool == nullptr) return;
    std::lock_guard<std::mutex> lk (pool->m); ++pool->gen; pool->jobs.clear(); pool->building.clear(); pool->ready.clear(); pool->wp = WP; pool->wq = WQ;
}
void updateChunks (D camZ, bool all)
{
    auto keys = chunkSet (camZ); std::map<std::pair<int, int>, bool> want; for (auto& k : keys) want[{ k.second, k.first }] = true;
    bool changed = false;
    for (auto it = chunks.begin(); it != chunks.end();) { if (! want.count (it->first)) { freeChunk (*it->second); it = chunks.erase (it); changed = true; } else ++it; }
    std::stable_sort (keys.begin(), keys.end(), [&] (auto& a, auto& b) { return std::abs (a.second * CS - camZ) < std::abs (b.second * CS - camZ); });
    startPool();
    bool pending = false;
    if (pool->th.empty())        // no builder thread could be started: build here, as before
    {
        int built = 0;
        for (auto& k : keys)
        {
            const std::pair<int, int> key { k.second, k.first };
            if (! chunks.count (key)) { if (! all && built >= 1) { pending = true; break; } auto c = buildChunk (k.first, k.second); uploadChunk (*c); chunks[key] = c; ++built; changed = true; }
        }
    }
    else
    {
        std::vector<ChunkP> take;
        {
            std::unique_lock<std::mutex> lk (pool->m);
            pool->jobs.clear();          // asked again each frame, nearest first, so the queue follows the walk
            for (auto& k : keys)
            {
                const std::pair<int, int> key { k.second, k.first }, ck { k.first, k.second };
                if (! chunks.count (key) && ! pool->building.count (ck) && ! pool->ready.count (ck)) pool->jobs.push_back (ck);
            }
            pool->cv.notify_all();
            if (all) pool->done.wait (lk, [&] { return pool->jobs.empty() && pool->building.empty(); });
            for (auto it = pool->ready.begin(); it != pool->ready.end();)
            {
                const std::pair<int, int> key { it->first.second, it->first.first };
                if (! want.count (key)) { it = pool->ready.erase (it); continue; }
                if (! all && take.size() >= 2) { ++it; continue; }       // at most two are handed to the graphics card in one frame
                take.push_back (it->second); it = pool->ready.erase (it);
            }
            pending = ! pool->jobs.empty() || ! pool->building.empty() || ! pool->ready.empty();
        }
        for (auto& c : take) { uploadChunk (*c); chunks[{ c->cz, c->cx }] = c; changed = true; }
    }
    if (changed) mergeDirty = true;
    if (mergeDirty && ! pending) { mergeDirty = false; mergeInstances (camZ); }
    else if (std::abs (camZ - mergeZ) > 3 || std::abs (GDENS - mergeG) > .04) mergeInstances (camZ, true);
}
void releaseWaters() { for (auto& kv : segCache) { auto& g = kv.second->gl; if (g.vao) glDeleteVertexArrays (1, &g.vao); if (g.buf) glDeleteBuffers (1, &g.buf); g = {}; } }
void clearChunks() { for (auto& kv : chunks) freeChunk (*kv.second); chunks.clear(); worldReset(); wdKey.clear(); poolNewWorld(); }

// ---- programs and targets
struct { Prog obj, ter, sh, light, pl, water, atmo, part, sheet, taa, shaft, blur, down, up, post, ups, cas; } PR;
Tex shTex; Fbo fSh; M4 shM = m4::ortho (-1, 1, -1, 1, 0, 1), prevVP; V3 RO { 0, 0, 0 }; bool hasPrev = false; int frameN = 0, histI = 0, shFrame = 0;
int SHN = 0;
// the moon's shadow map: twice as fine on high and above
void ensureShadow (int n)
{
    if (n == SHN) return;
    if (shTex.id) glDeleteTextures (1, &shTex.id); if (fSh.id) glDeleteFramebuffers (1, &fSh.id);
    SHN = n; shTex = tex2d (SHN, SHN, GL_DEPTH_COMPONENT24, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_LINEAR);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE); glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    fSh = fbo ({}, &shTex); hasPrev = false;
}
bool makePrograms()
{
    namespace S = ForestShaders; const std::initializer_list<const char*> ATTR { "aP", "aN", "aUV", "aE", "iA", "iB", "iC" };
    bool ok = makeProg (PR.obj, S::OBJ_VS, S::OBJ_FS, ATTR, "things");
    ok = makeProg (PR.ter, S::OBJ_VS, S::TER_FS, ATTR, "ground") && ok;
    ok = makeProg (PR.sh, S::OBJ_VS, S::SHADOW_FS, ATTR, "shadows") && ok;
    ok = makeProg (PR.light, S::FSV, S::LIGHT_FS, {}, "light") && ok;
    ok = makeProg (PR.pl, S::PL_VS, S::PL_FS, { "lA", "lB" }, "lamps") && ok;
    ok = makeProg (PR.water, S::WATER_VS, S::WATER_FS, { "aP" }, "water") && ok;
    ok = makeProg (PR.atmo, S::FSV, S::ATMO_FS, {}, "mist") && ok;
    ok = makeProg (PR.part, S::PART_VS, S::PART_FS, {}, "spores") && ok;
    ok = makeProg (PR.sheet, S::OBJ_VS, S::SHEET_FS, ATTR, "laser sheets") && ok;
    ok = makeProg (PR.taa, S::FSV, S::TAA_FS, {}, "smoothing") && ok;
    ok = makeProg (PR.shaft, S::FSV, S::SHAFT_FS, {}, "rays") && ok;
    ok = makeProg (PR.blur, S::FSV, S::BLUR_FS, {}, "blur") && ok;
    ok = makeProg (PR.down, S::FSV, S::DOWN_FS, {}, "glow down") && ok;
    ok = makeProg (PR.up, S::FSV, S::UP_FS, {}, "glow up") && ok;
    ok = makeProg (PR.post, S::FSV, S::POST_FS, {}, "finish") && ok;
    ok = makeProg (PR.ups, S::FSV, UPS_FS, {}, "upscale") && ok;
    ok = makeProg (PR.cas, S::FSV, CAS_FS, {}, "sharpen") && ok;
    ensureShadow (2048);
    return ok;
}
// ---- the picture at the screen's own size. The forest is worked out at its own size (see step), then brought to
// the size it is shown at with a filter that keeps edges (Catmull-Rom, held between the nearest texels so it
// cannot ring), and sharpened by how much its surroundings can take (contrast adaptive), by the Sharpness fader.
static constexpr const char* UPS_FS = R"GLSL(#version 330 core
uniform sampler2D uS;uniform vec2 uSrc,uDst;uniform float uPlain;out vec4 o;
void main(){vec2 uv=gl_FragCoord.xy/uDst;if(uPlain>.5){o=vec4(texture(uS,uv).rgb,1.);return;}
 vec2 sp=uv*uSrc,tc=floor(sp-.5)+.5,f=sp-tc;vec2 w0=f*(-.5+f*(1.-.5*f)),w1=1.+f*f*(-2.5+1.5*f),w2=f*(.5+f*(2.-1.5*f)),w3=f*f*(-.5+.5*f);vec2 w12=w1+w2,t0=(tc-1.)/uSrc,t3=(tc+2.)/uSrc,t12=(tc+w2/w12)/uSrc;
 vec3 r=texture(uS,vec2(t0.x,t0.y)).rgb*w0.x*w0.y+texture(uS,vec2(t12.x,t0.y)).rgb*w12.x*w0.y+texture(uS,vec2(t3.x,t0.y)).rgb*w3.x*w0.y
 +texture(uS,vec2(t0.x,t12.y)).rgb*w0.x*w12.y+texture(uS,vec2(t12.x,t12.y)).rgb*w12.x*w12.y+texture(uS,vec2(t3.x,t12.y)).rgb*w3.x*w12.y
 +texture(uS,vec2(t0.x,t3.y)).rgb*w0.x*w3.y+texture(uS,vec2(t12.x,t3.y)).rgb*w12.x*w3.y+texture(uS,vec2(t3.x,t3.y)).rgb*w3.x*w3.y;
 vec3 a=texture(uS,tc/uSrc).rgb,b=texture(uS,(tc+vec2(1.,0.))/uSrc).rgb,c=texture(uS,(tc+vec2(0.,1.))/uSrc).rgb,d=texture(uS,(tc+1.)/uSrc).rgb;
 o=vec4(clamp(r,min(min(a,b),min(c,d)),max(max(a,b),max(c,d))),1.);}
)GLSL";
static constexpr const char* CAS_FS = R"GLSL(#version 330 core
uniform sampler2D uS;uniform vec2 uPx;uniform float uK,uStep;out vec4 o;
void main(){vec2 uv=gl_FragCoord.xy*uPx,q=uPx*uStep;vec3 e=texture(uS,uv).rgb,a=texture(uS,uv-vec2(0.,q.y)).rgb,b=texture(uS,uv-vec2(q.x,0.)).rgb,c=texture(uS,uv+vec2(q.x,0.)).rgb,d=texture(uS,uv+vec2(0.,q.y)).rgb;
 vec3 mn=min(e,min(min(a,b),min(c,d))),mx=max(e,max(max(a,b),max(c,d)));
 vec3 amp=sqrt(clamp(min(mn,1.-mx)/max(mx,vec3(1e-4)),0.,1.));vec3 w=amp*(-1./mix(12.,3.6,uK));
 o=vec4(clamp((e+(a+b+c+d)*w)/(1.+4.*w),0.,1.),1.);}
)GLSL";
struct { int w = 0, h = 0; Tex a, b; Fbo fa, fb; } OUT;
void freeOut() { for (GLuint* t : { &OUT.a.id, &OUT.b.id }) if (*t) glDeleteTextures (1, t); for (GLuint* f : { &OUT.fa.id, &OUT.fb.id }) if (*f) glDeleteFramebuffers (1, f); OUT = {}; }
// From the finished frame to the texture that is shown, ow x oh
GLuint present (int ow, int oh)
{
    const D k = V.sharp * (QL().taa ? 1 : .5); const bool same = ow == RT.w && oh == RT.h;      // gentler on low, which has no frame smoothing to hide the grain
    if (same && k < .01) return RT.final.id;
    if (OUT.w != ow || OUT.h != oh)
    {
        freeOut(); OUT.w = ow; OUT.h = oh;
        OUT.a = tex2d (ow, oh, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, GL_LINEAR); OUT.fa = fbo ({ OUT.a }); OUT.b = tex2d (ow, oh, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, GL_LINEAR); OUT.fb = fbo ({ OUT.b });
    }
    glDisable (GL_DEPTH_TEST); glDisable (GL_BLEND); glDisable (GL_CULL_FACE);
    GLuint from = RT.final.id;
    if (! same) { target (k < .01 ? OUT.fb : OUT.fa); use (PR.ups); UT ("uS", from); U ("uSrc", { (D) RT.w, (D) RT.h }); U ("uDst", { (D) ow, (D) oh }); U ("uPlain", oh <= RT.h ? 1 : 0); fsq(); from = OUT.a.id; }
    if (k >= .01) { target (OUT.fb); use (PR.cas); UT ("uS", from); U ("uPx", { 1.0 / ow, 1.0 / oh }); U ("uK", k); U ("uStep", std::min (2.0, std::max (1.0, (D) oh / RT.h))); fsq(); }
    glBindVertexArray (0); glUseProgram (0); glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, 0);
    return OUT.b.id;
}
struct Targets
{
    int w = 0, h = 0; std::vector<GLuint> tex, fb;
    Tex g0, g1, g2, gD, lit, lit2, scene, sA, sB, hist[2], down[6], up[6], final;
    Fbo fG, fLit, fLit2, fScene, fSA, fSB, fHist[2], fDown[6], fUp[6], fFinal;
} RT;
void freeTargets() { if (! RT.tex.empty()) glDeleteTextures ((GLsizei) RT.tex.size(), RT.tex.data()); if (! RT.fb.empty()) glDeleteFramebuffers ((GLsizei) RT.fb.size(), RT.fb.data()); RT = {}; }
void makeTargets (int w, int h)
{
    freeTargets(); Targets& R = RT; R.w = w; R.h = h;
    auto T = [&] (Tex t) { R.tex.push_back (t.id); return t; }; auto F = [&] (Fbo f) { R.fb.push_back (f.id); return f; };
    R.g0 = T (tex2d (w, h, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST)); R.g1 = T (hdrTex (w, h, GL_NEAREST)); R.g2 = T (hdrTex (w, h, GL_NEAREST)); R.gD = T (depthTex (w, h)); R.fG = F (fbo ({ R.g0, R.g1, R.g2 }, &R.gD));
    R.lit = T (hdrTex (w, h)); R.fLit = F (fbo ({ R.lit })); R.lit2 = T (hdrTex (w, h)); R.fLit2 = F (fbo ({ R.lit2 })); R.scene = T (hdrTex (w, h)); R.fScene = F (fbo ({ R.scene }));
    { const int sw = std::max (2, w >> 1), sh2 = std::max (2, h >> 1); R.sA = T (hdrTex (sw, sh2)); R.fSA = F (fbo ({ R.sA })); R.sB = T (hdrTex (sw, sh2)); R.fSB = F (fbo ({ R.sB })); }
    for (int i = 0; i < 2; ++i) { R.hist[i] = T (hdrTex (w, h)); R.fHist[i] = F (fbo ({ R.hist[i] })); }
    int mw = w, mh = h;
    for (int i = 0; i < 6; ++i) { mw = std::max (2, mw >> 1); mh = std::max (2, mh >> 1); R.down[i] = T (hdrTex (mw, mh)); R.fDown[i] = F (fbo ({ R.down[i] })); R.up[i] = T (hdrTex (mw, mh)); R.fUp[i] = F (fbo ({ R.up[i] })); }
    R.final = T (tex2d (w, h, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, GL_LINEAR)); R.fFinal = F (fbo ({ R.final }));
    hasPrev = false;
}
static D halton (int i, int b) { D f = 1, r = 0; while (i > 0) { f /= b; r += f * (i % b); i = i / b; } return r; }

void drawScene (const std::vector<float>& dens, bool shadow)
{
    U ("uTerrain", 1); const D cz = CAM.pos[2];
    for (auto& kv : chunks) { const Chunk& c = *kv.second; if (shadow ? (c.cz * CS > cz + 68 || c.cz * CS + CS < cz - 20) : c.cz * CS + CS < cz - 3) continue; drawTerrain (c); }
    U ("uTerrain", 0);
    for (int t = 0; t < NT; ++t)
    {
        const size_t i = (size_t) t; if (shadow && shadowSkip[i]) continue;
        const D d = dens[(size_t) lodOf[i]];
        U ("uDens", d <= 0 ? -.5 : d); U ("uFar", isG[i] || isFlower[i] ? 56 : 0); drawMesh (MESH[i].gl); drawMesh (farGL[i]);
    }
}

GLuint wdTex = 0; std::string wdKey;
// One frame into RT.final. w and h are the size it is worked out at.
void draw (int w, int h)
{
    if (RT.w != w || RT.h != h) makeTargets (w, h);
    ensureShadow ((quality == 0 ? qAuto : std::min (quality - 1, 3)) >= 2 ? 4096 : 2048);
    Targets& R = RT; const Quality& Q = QL(); const Env E = ENV(); ++frameN;
    const bool taa = Q.taa; const D jx = taa ? (halton (frameN % 16 + 1, 2) - .5) * 2 / w : 0, jy = taa ? (halton (frameN % 16 + 1, 3) - .5) * 2 / h : 0;
    // everything is drawn relative to a point near the camera (RO), so the sums stay exact however far the walk has gone
    const D roZ = std::round (CAM.pos[2] / 64) * 64; const bool roMoved = roZ != RO[2];
    if (roMoved) { if (hasPrev) for (size_t r = 0; r < 4; ++r) prevVP[12 + r] += prevVP[8 + r] * (float) (roZ - RO[2]); RO = { 0, 0, roZ }; }
    const D fov = .95; const M4 proj = m4::persp (fov, (D) w / h, .08, 260, jx, jy), projU = m4::persp (fov, (D) w / h, .08, 260), view = m4::look (v3::sub (CAM.pos, RO), v3::sub (CAM.tgt, RO), CAM.up),
        VP = m4::mul (proj, view), VPu = m4::mul (projU, view), IVP = m4::inv (VP);
    const V3 moonD = E.moonD;
    glDepthFunc (GL_LESS); glFrontFace (GL_CCW); glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE); glEnable (GL_PROGRAM_POINT_SIZE);
    // moon shadow map
    if (Q.shadow && (shFrame++ % Q.shEvery == 0 || ! hasPrev || roMoved))
    {
        const V3 c { CAM.pos[0] + CAM.fwd[0] * 24, CAM.pos[1], CAM.pos[2] + CAM.fwd[2] * 24 - RO[2] };
        const M4 lv = m4::look (v3::add (c, v3::mul (moonD, 90)), c, { 0, 1, 0 }), lp = m4::ortho (-40, 40, -40, 40, 10, 190), lvp = m4::mul (lp, lv);
        shM = m4::mul (M4 { .5f, 0, 0, 0, 0, .5f, 0, 0, 0, 0, .5f, 0, .5f, .5f, .5f, 1 }, lvp);
        target (fSh); glEnable (GL_DEPTH_TEST); glDepthMask (GL_TRUE); glDisable (GL_BLEND); glClear (GL_DEPTH_BUFFER_BIT); glEnable (GL_POLYGON_OFFSET_FILL); glPolygonOffset (2, 4);
        use (PR.sh); U ("uCull", 0); U ("uZMax", 74); U ("uVP", lvp); U ("uT", t); U ("uSway", E.sway); U ("uCam", CAM.pos); UT ("uC", texC); U ("uFar", 0);
        drawScene (E.dens, true); glDisable (GL_POLYGON_OFFSET_FILL);
    }
    // surfaces
    target (R.fG); glEnable (GL_DEPTH_TEST); glDepthMask (GL_TRUE); glDisable (GL_BLEND); glDisable (GL_CULL_FACE); glClearColor (0, 0, 0, 0); glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    auto pal = [&] { U ("uHue", E.hue); U ("uSpread", E.spread); U ("uSat", E.sat); };
    auto wv = [&]
    {
        float wvs[8], sk[Walk::NSH * 2]; for (int i = 0; i < 4; ++i) { wvs[i * 2] = (float) W.waves[i][0]; wvs[i * 2 + 1] = (float) W.waves[i][1]; } for (int i = 0; i < Walk::NSH; ++i) { sk[i * 2] = (float) W.sh[i][0]; sk[i * 2 + 1] = (float) W.sh[i][1]; }
        UA ("uWv", wvs); U ("uWaveAmt", E.waveAmt); U ("uEmber", V.ember * 1.6); U ("uLantern", V.lantern * 1.5); U ("uFestY", CAM.ground); UA ("uMus", E.mus); U ("uMusG", E.mus[3]); U ("uCreat", 1); U ("uGGrass", V.ggrass); U ("uTwA", E.twA); U ("uTwB", E.twB); U ("uRoots", V.roots * 1.6);
        U ("uIvy", V.ivy); U ("uVines", .4 + V.vines); U ("uVineCol", V.vinecol); U ("uIvyD", V.ivyd * 1.25); U ("uT", t); UA ("uSk", sk);
        U ("uPu", { .25 + V.pbs * V.pbs * 5, V.pbd * .92, V.pdim * .9, shockSpeed (V.pspd) * (.04 + V.ptail * V.ptail * 5.84) }); U ("uPM", { (D) PMV[0], (D) PMV[1], (D) PMV[2], (D) PMV[3] }); U ("uPE", PMV[4]); U ("uBeat", W.beat); U ("uStartle", W.startle);
    };
    use (PR.obj); U ("uShow", E.pond); U ("uVP", VP); U ("uCam", CAM.pos); U ("uT", t); U ("uSway", E.sway); UT ("uA", texA); UT ("uN", texN); UT ("uC", texC); U ("uCapDark", E.capDark); U ("uGill", V.gill * 3); U ("uRim", V.rim); U ("uSpots", V.spots * E.spotK);
    U ("uCapGlow", V.cap * 2.2 + E.capGlow); U ("uMoss", V.moss); U ("uFlowerGlow", E.flowerGlow); U ("uDew", V.dew * 1.4); pal(); wv();
    U ("uTerrain", 0); U ("uDens", 1); U ("uFar", 0); U ("uFly", 0); U ("uCull", 0);
    if (V.roots > 0) for (auto& kv : chunks) { const Chunk& c = *kv.second; if (c.gl.roots.vao && c.cz * CS + CS > CAM.pos[2] - 3) drawMesh (c.gl.roots); }
    {
        // what lies wholly outside the view to the left, to the right or behind is left out before any work is done on it
        auto pl = [&] (const char* n, D sg, bool side)
        {
            D a[4]; for (size_t j = 0; j < 4; ++j) a[j] = VP[j * 4 + 3] + (side ? sg * VP[j * 4] : 0);
            const D l = std::max (1e-9, std::sqrt (a[0] * a[0] + a[1] * a[1] + a[2] * a[2])); U (n, { a[0] / l, a[1] / l, a[2] / l, a[3] / l });
        };
        pl ("uPlA", 1, true); pl ("uPlB", -1, true); pl ("uPlC", 0, false); U ("uCull", 1);
    }
    for (int tyi : ORD)
    {
        const size_t i = (size_t) tyi; const D d = E.dens[(size_t) lodOf[i]];      // a type is drawn even with its fader at zero: what a place sets by hand carries rank -1
        U ("uDens", d <= 0 ? -.5 : d); U ("uFar", isG[i] || isFlower[i] ? 56 : smallP[i] ? 75 : 0); U ("uFly", flyCode[i]); U ("uRad", MESH[i].rad); U ("uH", MESH[i].hgt); drawMesh (MESH[i].gl); drawMesh (farGL[i]);
    }
    use (PR.ter); U ("uVP", VP); U ("uCam", CAM.pos); U ("uT", t); UT ("uA", texA); UT ("uN", texN); U ("uRelief", V.relief); U ("uPom", Q.pom); U ("uMossAmt", V.moss); pal(); U ("uTerrain", 1);
    for (auto& kv : chunks) { const Chunk& c = *kv.second; if (c.cz * CS + CS < CAM.pos[2] - 3) continue; drawTerrain (c); }
    std::vector<WaterP> segs;
    for (int s = (int) std::floor ((CAM.pos[2] - 20) / SEG) - 2; s <= (int) std::floor ((CAM.pos[2] + 116) / SEG) + 2; ++s) { WaterP ws = waterSeg (s); if (ws->on && ws->box[3] > CAM.pos[2] - 20 && ws->box[1] < CAM.pos[2] + 116) segs.push_back (ws); }
    float WBu[32] = {}, WLu[32] = {}; std::vector<WaterP> near8 = segs;
    std::stable_sort (near8.begin(), near8.end(), [&] (const WaterP& p, const WaterP& q) { return std::abs (p->zc - CAM.pos[2] - 20) < std::abs (q->zc - CAM.pos[2] - 20); });
    if (near8.size() > 8) near8.resize (8);
    for (size_t i = 0; i < near8.size(); ++i) { const Water& ws = *near8[i]; for (size_t q = 0; q < 4; ++q) WBu[i * 4 + q] = (float) ws.box[q]; WLu[i * 4] = (float) ws.wl; WLu[i * 4 + 2] = ws.clear ? 1.0f : 0.0f; WLu[i * 4 + 1] = ws.clear ? 1.2f : ws.murk != 0 ? 1.4f : ws.big == 4 ? 1.2f : ws.pond || ws.big ? 1.0f : .7f; }
    {
        std::string key = wdKey; if (V.wmist > 0) { key.clear(); for (auto& ws : near8) key += std::to_string ((long) jsRound (ws->zc * 10)) + ","; }
        if (! wdTex)
        {
            glGenTextures (1, &wdTex); glBindTexture (GL_TEXTURE_2D_ARRAY, wdTex); glTexImage3D (GL_TEXTURE_2D_ARRAY, 0, GL_R8, 64, 64, 8, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);
            for (GLenum p : { GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER }) glTexParameteri (GL_TEXTURE_2D_ARRAY, p, GL_LINEAR); for (GLenum p : { GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T }) glTexParameteri (GL_TEXTURE_2D_ARRAY, p, GL_CLAMP_TO_EDGE);
        }
        if (key != wdKey)
        {
            wdKey = key; glBindTexture (GL_TEXTURE_2D_ARRAY, wdTex); glPixelStorei (GL_UNPACK_ALIGNMENT, 1);
            for (size_t i = 0; i < near8.size(); ++i)
            {
                Water& ws = *near8[i];
                if (ws.gl.dtex.empty()) { ws.gl.dtex.resize (4096); const D* B = ws.box; for (int j = 0; j < 64; ++j) for (int q = 0; q < 64; ++q) ws.gl.dtex[(size_t) (j * 64 + q)] = (uint8_t) std::max (0.0, std::min (255.0, jsRound (ws.dist (B[0] + (q + .5) / 64 * (B[2] - B[0]), B[1] + (j + .5) / 64 * (B[3] - B[1])) * 16 + 128))); }
                glTexSubImage3D (GL_TEXTURE_2D_ARRAY, 0, 0, 0, (GLint) i, 64, 64, 1, GL_RED, GL_UNSIGNED_BYTE, ws.gl.dtex.data());
            }
            glPixelStorei (GL_UNPACK_ALIGNMENT, 4);
        }
    }
    // light
    glDisable (GL_DEPTH_TEST); glDepthMask (GL_FALSE);
    auto G = [&] (int rw, int rh) { UT ("g0", R.g0.id); UT ("g1", R.g1.id); UT ("g2", R.g2.id); UT ("gD", R.gD.id); U ("uIVP", IVP); U ("uVPj", VP); U ("uCam", CAM.pos); U ("uRes", { (D) rw, (D) rh }); U ("uFrame", taa ? frameN % 64 : 0); };
    auto SK = [&] { U ("uSkyT", t); U ("uSkyA", E.skyA); U ("uSkyB", E.skyB); U ("uMoonD", moonD); U ("uMoonC", E.moonC); U ("uStars", V.stars); };
    target (R.fLit); use (PR.light); UT ("uSh", shTex.id); U ("uShM", shM); U ("uSkyC", E.ambSky); U ("uGndC", E.ambGnd); U ("uAO", Q.ao); U ("uNeon", E.neon); U ("uShTex", 1.6 / SHN); G (w, h); SK(); pal(); fsq();
    if (lightCount)
    {
        glEnable (GL_BLEND); glBlendFunc (GL_ONE, GL_ONE); use (PR.pl); U ("uFlowerGlow", E.flowerGlow); U ("uV", view); U ("uDens", E.lightDens); U ("uReach", V.glow); U ("uGlowAmt", E.glowAmt); U ("uSteps", Q.steps); U ("uFogGlow", V.fglow * (.3 + V.fog * 2)); U ("uFestP", std::min (E.fest * (1 + E.show), 2.0)); U ("uLeafSh", leafSh ? 1.0 : 0.0); U ("uFogD", E.fogD); U ("uMistY", CAM.ground); U ("uHaloSh", Q.steps > 5 ? 6 : Q.steps > 0 ? 4 : Q.taa ? 3 : 0); G (w, h); pal(); wv();
        glEnable (GL_CULL_FACE); glCullFace (GL_BACK); glBindVertexArray (lightVAO); glDrawArraysInstanced (GL_TRIANGLES, 0, 36, lightCount); glDisable (GL_CULL_FACE); glDisable (GL_BLEND);
    }
    // water: mirrors what is on screen, shows the floor beneath
    float la[48] = {}, lb[48] = {}; size_t lzn = 0;
    {       // the laser fans nearest the camera, for their mirror image in the water and their sheets of lit mist
        std::vector<std::pair<D, const float*>> L; const size_t ft = (size_t) TI.f2[FLFAN];
        for (auto& kv : chunks) { const auto& p = kv.second->inst[ft]; for (size_t i = 0; i + 12 <= p.size(); i += 12) { const D dx = p[i] - CAM.pos[0], dz = p[i + 2] - CAM.pos[2]; L.push_back ({ dx * dx + dz * dz, &p[i] }); } }
        std::sort (L.begin(), L.end(), [] (const auto& x, const auto& y) { return x.first < y.first; });
        lzn = std::min<size_t> (12, L.size());
        for (size_t k = 0; k < lzn; ++k) { const float* q = L[k].second; la[k * 4] = q[0]; la[k * 4 + 1] = q[1]; la[k * 4 + 2] = q[2]; la[k * 4 + 3] = q[4]; lb[k * 4] = q[6]; lb[k * 4 + 1] = q[8]; lb[k * 4 + 2] = q[9]; }
    }
    if (! segs.empty())
    {
        glBindFramebuffer (GL_READ_FRAMEBUFFER, R.fLit.id); glBindFramebuffer (GL_DRAW_FRAMEBUFFER, R.fLit2.id); glBlitFramebuffer (0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        target (R.fLit); glEnable (GL_BLEND); glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        use (PR.water); U ("uVP", VP); U ("uPondL", E.pond); U ("uShow", E.pond);
        {
            UA ("uLzA", la); UA ("uLzB", lb); U ("uLzN", (D) lzn); U ("uFestY", CAM.ground); U ("uLantern", V.lantern * 1.5);
        } UT ("uLit", R.lit2.id); U ("uT", t); U ("uRefl", V.refl); U ("uRip", V.rip * 2.2 + .25); U ("uSsr", Q.ssr); U ("uWGlow", V.wglow * 1.6); U ("uCamZ", CAM.pos[2]); G (w, h); SK(); pal();
        for (auto& wp : segs)
        {
            Water& ws = *wp;
            if (! ws.gl.vao)
            {
                glGenVertexArrays (1, &ws.gl.vao); glBindVertexArray (ws.gl.vao); glGenBuffers (1, &ws.gl.buf); glBindBuffer (GL_ARRAY_BUFFER, ws.gl.buf); const D* B = ws.box; const float y = (float) ws.wl;
                const float q[12] = { (float) B[0], y, (float) B[1], (float) B[2], y, (float) B[1], (float) B[0], y, (float) B[3], (float) B[2], y, (float) B[3] };
                glBufferData (GL_ARRAY_BUFFER, sizeof (q), q, GL_STATIC_DRAW); glEnableVertexAttribArray (0); glVertexAttribPointer (0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
            }
            const bool fw = (ws.fest || ws.flake) && WP.pgeo; U ("uCur", ws.cur); U ("uGlowK", fw ? 0.0 : (D) ws.glow); U ("uRip", (fw ? .03 : (D) V.rip) * 2.2 + .25); U ("uMurk", ws.clear ? -1.0 - ws.shade * .99 : ws.murk); U ("uFish", ws.flake ? std::max ((D) V.fish, .7) * 2.2 : V.fish * (ws.big == 4 ? 1.6 : ws.big ? 1.2 : 0)); U ("uFlat", (ws.fest || ws.flake) && WP.pgeo ? 1.0 : 0.0); U ("uRefl", ws.big == 4 && WP.pgeo ? 1.0 : (D) V.refl); glBindVertexArray (ws.gl.vao); glDrawArrays (GL_TRIANGLE_STRIP, 0, 4);
        }
        glDisable (GL_BLEND);
    }
    // mist, god rays, sky
    const bool rays = (Q.shadow && V.shafts > 0) || V.wmist > 0 || E.fest > 0;
    if (rays)
    {
        target (R.fSA); use (PR.shaft); UA ("uLzA", la); UA ("uLzB", lb); U ("uLzN", (D) lzn); U ("uPondL", E.pond); U ("uShow", E.pond); UT ("uSh", shTex.id); U ("uShM", shM); U ("uFogD", E.fogD); U ("uMistD", E.mistD); U ("uMistY", CAM.ground); U ("uShSteps", Q.shaftSteps); U ("uT", t); U ("uShOn", Q.shadow && V.shafts > 0 ? 1 : 0);
        G (R.sA.w, R.sA.h); UA ("uWB", WBu); UA ("uWL", WLu); U ("uWMist", V.wmist * 1.6); U ("uFest", E.fest * (1 + E.show * 1.8)); UT ("uWD", wdTex); fsq();
        target (R.fSB); use (PR.blur); UT ("uS", R.sA.id); U ("uDir", { 1.0 / R.sA.w, 0 }); fsq(); target (R.fSA); use (PR.blur); UT ("uS", R.sB.id); U ("uDir", { 0, 1.0 / R.sA.h }); fsq();
    }
    target (R.fScene); use (PR.atmo); U ("uPondL", rays ? E.pond : 0); U ("uPondH", E.pondH); U ("uLzK", V.lantern * 0); UT ("uLit", R.lit.id); UT ("uShaftT", R.sA.id); UT ("uSoft", R.up[3].id); U ("uFogC", E.fogC); U ("uFogC2", E.fogC2); U ("uShaftC", E.shaftC); U ("uFogD", E.fogD); U ("uMistD", E.mistD); U ("uMistY", CAM.ground);
    U ("uShaft", rays && Q.shadow ? V.shafts * 2 : 0); U ("uWMist", rays ? V.wmist * 1.6 : 0); U ("uFest", rays ? E.fest * (1 + E.show * 1.8) : 0); U ("uBack", std::min (1.0, V.back + .4 * E.tw) * 1.6); G (w, h); SK(); pal(); fsq();
    // spores and fireflies
    glEnable (GL_BLEND); glBlendFunc (GL_ONE, GL_ONE);
    glBindVertexArray (emptyVAO);
    use (PR.part); UT ("uSoft", R.up[3].id); U ("uVP", VP); U ("uCam", CAM.pos); U ("uT", t); UT ("gD", R.gD.id); U ("uRes", { (D) w, (D) h }); U ("uPx", h / (2 * std::tan (fov / 2))); U ("uHi", M.hi); U ("uHiAmt", E.hiAmt); U ("uDrift", .3 + V.sporedrift * 3); U ("uSize", .5 + V.sporesz * 2.2); U ("uStartle", W.startle); pal();
    const D vk = 1 - .7 * E.vil;   // the village has fewer spores and fireflies
    U ("uKind", 0); U ("uCount", jsRound (V.spores * V.spores * 5200 * vk)); glDrawArrays (GL_POINTS, 0, 5200); U ("uKind", 3); U ("uCount", jsRound (V.leaves * 260)); glDrawArrays (GL_POINTS, 0, 260); U ("uKind", 1); U ("uCount", jsRound (V.flies * 170 * vk)); glDrawArrays (GL_POINTS, 0, 170);
    for (auto& wp : segs) { const Water& ws = *wp; if (ws.zc > CAM.pos[2] + 95) continue; U ("uKind", 2); U ("uCount", jsRound (V.fire * 300 * vk)); U ("uWat", { ws.xc, ws.wl, ws.zc, ws.pond ? std::max (ws.rx, ws.rz) * 1.1 : 7 }); glDrawArrays (GL_POINTS, 0, 300); if (ws.isd) { U ("uSwarm", 1); U ("uCount", jsRound (V.fire * 1100 * vk)); U ("uWat", { ws.xc, ws.wl, ws.zc, 60 }); glDrawArrays (GL_POINTS, 0, 1100); U ("uSwarm", 0); } }
    glDisable (GL_BLEND);
    // steady the edges over time
    Tex src = R.scene;
    if (taa) { const int cur = histI, prev = 1 - histI; target (R.fHist[cur]); use (PR.taa); UT ("uCur", R.scene.id); UT ("uHist", R.hist[prev].id); U ("uPrevVP", hasPrev ? prevVP : VPu); U ("uBlend", hasPrev ? .9 : 0); G (w, h); fsq(); src = R.hist[cur]; histI = prev; }
    prevVP = VPu; hasPrev = true;
    // the laser sheets go on after the smoothing: smoothing a wide soft light makes it trail behind its own beams when the lasers swing
    if (const ShapeGL& fan = MESH[(size_t) TI.f2[FLFAN]].gl; fan.count > 0)
    {
        if (taa) { target (R.fScene); use (PR.taa); UT ("uCur", src.id); UT ("uHist", src.id); U ("uPrevVP", VPu); U ("uBlend", 0); G (w, h); fsq(); src = R.scene; } else target (R.fScene);
        glEnable (GL_BLEND); glBlendFunc (GL_ONE, GL_ONE);
        use (PR.sheet); U ("uShow", E.pond); U ("uVP", VPu); U ("uCam", CAM.pos); U ("uT", t); U ("uSway", E.sway); UT ("gD", R.gD.id); U ("uRes", { (D) w, (D) h }); pal(); wv();
        U ("uTerrain", 0); U ("uDens", 1); U ("uFar", 0); U ("uFly", 0); U ("uCull", 0); drawMesh (fan);
        glDisable (GL_BLEND);
    }
    // glow and focus
    Tex s = src; for (int i = 0; i < 6; ++i) { target (R.fDown[i]); use (PR.down); UT ("uS", s.id); U ("uPx", { 1.0 / s.w, 1.0 / s.h }); U ("uFirst", i == 0 ? 1 : 0); fsq(); s = R.down[i]; }
    Tex u = R.down[5]; for (int i = 4; i >= 0; --i) { target (R.fUp[i]); use (PR.up); UT ("uS", u.id); UT ("uB", R.down[i].id); U ("uPx", { 1.0 / R.up[i].w, 1.0 / R.up[i].h }); U ("uMixK", .62); fsq(); u = R.up[i]; }
    target (R.fFinal); use (PR.post); UT ("uS", src.id); UT ("uB1", R.down[0].id); UT ("uB2", R.down[1].id); UT ("uBl", R.up[0].id); UT ("gD", R.gD.id); U ("uRes", { (D) w, (D) h }); U ("uBloom", V.bloom * .9 * E.bloomK); U ("uDof", V.dof); U ("uFocus", 5.5); U ("uExp", E.exposure); U ("uVig", .5); U ("uGrain", .012); U ("uT", t); U ("uSharp", taa ? .2 : 0); fsq();
    // leave the card as the rest of the app expects it
    glDepthMask (GL_TRUE); glDisable (GL_PROGRAM_POINT_SIZE); glBindVertexArray (0); glUseProgram (0);
    for (int i = 7; i >= 0; --i) { glActiveTexture ((GLenum) (GL_TEXTURE0 + i)); glBindTexture (GL_TEXTURE_2D, 0); glBindTexture (GL_TEXTURE_2D_ARRAY, 0); }
}
