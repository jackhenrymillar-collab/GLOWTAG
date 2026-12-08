// Forest: the forest in pieces of 16 x 16. Each piece is a terrain mesh and everything that grows on it, each
// thing at its own spot (port of 06_chunks.js). Included inside the body of Forest::Engine. Nothing here draws:
// a piece is worked out as plain numbers, and the drawing side sends them to the card.
//
// The order of the random numbers matters: it is what makes the same forest as the mockup. JavaScript works
// arguments out left to right; C++ only promises that inside braces, so everything is passed in braces here.

static constexpr int CS = 16, CR = 56;
D wideK = 1;                       // a picture wider than 16:9 shows more forest to each side

struct Shape                       // one fixed shape from the baked file
{
    std::string name;
    D R = 0, ys = 0, H = 0, FL[3] = { 0, 0, 0 };
    std::vector<std::array<D, 4>> TP;
    const float* verts = nullptr; const void* idx = nullptr; uint32_t nv = 0, ni = 0; bool wide = false;
    float rad = 0, hgt = 0;         // how far its corners reach from its foot, and how high: for leaving out what is outside the view
    ShapeGL gl;
    std::array<D, 3> trunk (D y, D an) const
    {
        const D t = std::pow (sat ((y + .6) / (H + .6)), 1 / 1.15), f = t * ((D) TP.size() - 1);
        const int i = std::min ((int) TP.size() - 2, (int) std::floor (f)); const D u = f - i;
        const D fl = 1 + FL[0] * std::exp (-std::max (0.0, y + .2) * 1.9) * (.35 + .9 * std::pow (.5 + .5 * std::cos (an * FL[1] + FL[2] + std::sin (an * 2) * .7), 2));
        return { mix (TP[(size_t) i][0], TP[(size_t) i + 1][0], u), mix (TP[(size_t) i][2], TP[(size_t) i + 1][2], u), mix (TP[(size_t) i][3], TP[(size_t) i + 1][3], u) * fl };
    }
    std::array<D, 4> pt (D t) const            // a point along a log: x y z radius
    {
        const int n = (int) TP.size() - 1; const D f = sat (t) * n; const int i = std::min (n - 1, (int) std::floor (f)); const D u = f - i;
        std::array<D, 4> o; for (size_t q = 0; q < 4; ++q) o[q] = mix (TP[(size_t) i][q], TP[(size_t) i + 1][q], u); return o;
    }
};
std::vector<Shape> MESH;                      // in the order of TYPES
std::unordered_map<std::string, int> typeIx;
std::vector<uint8_t> meshBytes;
int NT = 0;
int ty (const std::string& n) const { auto f = typeIx.find (n); return f == typeIx.end() ? -1 : f->second; }

struct TypeIx
{
    int m[8], mL[8], b[4], t[7][4], iv[7][4][2], grass[6], rock[4], plants[9], canopy[2], bough[2], cabin[11], paver[2], string[2], tarch[2], tvault[2], rarch, rcol[2], rblock, rwall, lbox, garch, bench, gvine[2], gvspan[2], topi[3], hedge, rhod[2], gstep, gwall, kerb, gclump[2], solar, rootarch[2], bpost, strs[2], lantern2, grassW[2], rockR[2];
    int fern, shrub, log, stump, pad, lily, flower, lantern, bfly, moth, vine, arch, twig, cone, leafpile, proot, boat, plank, stone, frog, dfly, bat, lamppost, hlamp, tubel, bridge, bridgeA, pier, hollow, fmet[2], fneon[2], fwrap, ffib, fstake, fflwr, fspot, fpic[3], frope, ffount, flaser, f2[63];
} TI;
std::vector<int> catField; std::vector<D> catK;      // which of a place's amounts thins this kind, and by how much
enum { cNone, cGrass, cMush, cFern, cShrub, cFlower, cRock, cLog };
static D placeAmount (const Place& p, int f) { switch (f) { case cGrass: return p.grass; case cMush: return p.mush; case cFern: return p.fern; case cShrub: return p.shrub; case cFlower: return p.flower; case cRock: return p.rock; case cLog: return p.log; default: return 1; } }
const int PLANTK[NP][9] = { { 2, 1, 0, 1, 2, 1, 2, 1, 1 }, { 0, 0, 0, 1, 3, 2, 1, 1, 0 }, { 1, 5, 0, 0, 3, 1, 2, 0, 0 }, { 3, 0, 0, 3, 2, 0, 0, 5, 3 }, { 2, 2, 0, 0, 2, 0, 1, 1, 3 },
                            { 0, 1, 0, 1, 4, 3, 2, 0, 0 }, { 1, 0, 3, 4, 1, 0, 0, 1, 3 }, { 2, 3, 0, 0, 2, 1, 2, 0, 1 }, { 3, 1, 2, 2, 2, 0, 1, 3, 3 }, { 3, 0, 0, 1, 3, 2, 0, 4, 2 },
                            { 2, 3, 0, 0, 3, 2, 1, 1, 1 }, { 3, 0, 0, 1, 3, 1, 0, 4, 2 }, { 3, 1, 3, 3, 2, 0, 0, 3, 3 }, { 3, 3, 0, 0, 3, 0, 0, 1, 2 }, { 3, 1, 1, 1, 3, 0, 1, 3, 2 }, { 3, 1, 3, 2, 2, 0, 1, 3, 3 } };
enum { BIVY, BIVY2, FLROPE, FLROPE2, FPERG, FNTREE0, FNTREE1, FNTREE2, FRING, FORB, FLOTUS, FPIC3, FPIC4, FPIC5, FPIC6, FBIRD, FPROJ, FBEAM, FPAV, FCOVER, FRAIL, FMOVE, FTUN0, FTUN1, FTUN2, VFENCE, VBARREL, VWOOD, VWELL, VFIRE, FSKY, FDRONE, FPALM0, FPALM1, FTFERN, FLFAN, FLT0, FLT1, FLT2, FTUN3, FTW0, FTW1, FTW2, FTW3, FTW4, FTW5, FTW6, FTW7, FTW8, FTW9, FTWDECK, FTWPLAT, FTWLANT, FTWI0, FTWI1, FTWI2, FTWI3, FTWI4, FTWI5, FTWI6, FTWI7, FTWI8, FTWI9, NF2 };
struct MorePicks { int tree = 0, cap = 0; D size = 1, sizeMax = 1.55, sizevar = .5, mh = 1, th = 1, capw[8] = { 1, 1, 1, 1, 1, 1, 1, 1 }; } WQ;
// how tall trees stand at z: with places geometry on, the tallest by the great lakes
D thAt (D z)
{
    const D th = WQ.th; if (! WP.pgeo) return th;
    const int s0 = (int) std::floor (z / SEG); D f = 0;
    for (int s = s0 - 4; s <= s0 + 4; ++s) { const Water& w = *waterSeg (s); if (w.on && w.big == 4) f = std::max (f, 1 - sstep (w.rz + 4, w.rz + 24, std::abs (z - w.zc))); }
    return mix (th, std::max (th, 1.8), f);
}
// which cap kind a random number picks, by the amounts set for each kind (all zero = all alike)
int capK (D u) const
{
    if (WQ.cap) return WQ.cap - 1;
    D t = 0; for (int k = 0; k < 8; ++k) t += WQ.capw[k];
    if (! (t > 0)) return std::min (7, (int) std::floor (u * 8));
    D a = u * t; for (int k = 0; k < 8; ++k) { a -= WQ.capw[k]; if (a < 0) return k; }
    return 7;
}       // WP.tree, WP.cap, WP.size, WP.sizevar

// the baked shapes: "FMSH", count, then per shape its name, numbers, trunk line, corners and triangles
bool loadShapes (std::vector<uint8_t>&& bytes)
{
    meshBytes = std::move (bytes);
    const uint8_t* p = meshBytes.data(); const uint8_t* end = p + meshBytes.size();
    auto u32 = [&] { uint32_t v = 0; if (p + 4 <= end) std::memcpy (&v, p, 4); p += 4; return v; };
    if (meshBytes.size() < 8 || std::memcmp (p, "FMSH", 4) != 0) return false;
    p += 4; const uint32_t n = u32();
    MESH.clear(); typeIx.clear();
    for (uint32_t k = 0; k < n && p < end; ++k)
    {
        Shape s; const uint32_t len = u32(); s.name.assign ((const char*) p, len); p += len;
        u32(); s.nv = u32(); s.ni = u32(); s.wide = u32() != 0;
        float f[6]; std::memcpy (f, p, 24); p += 24; s.R = f[0]; s.ys = f[1]; s.H = f[2]; s.FL[0] = f[3]; s.FL[1] = f[4]; s.FL[2] = f[5];
        const uint32_t ntp = u32();
        for (uint32_t q = 0; q < ntp; ++q) { float t[4]; std::memcpy (t, p, 16); p += 16; s.TP.push_back ({ t[0], t[1], t[2], t[3] }); }
        s.verts = (const float*) p; p += (size_t) s.nv * 48; s.idx = p; p += (size_t) s.ni * (s.wide ? 4 : 2);
        if (p > end) return false;
        typeIx[s.name] = (int) MESH.size(); MESH.push_back (std::move (s));
    }
    NT = (int) MESH.size();
    auto T = [this] (const std::string& nm) { return ty (nm); };
    const char* abcd = "abcd";
    for (int k = 0; k < 8; ++k) { TI.m[k] = T ("m" + std::to_string (k)); TI.mL[k] = T ("m" + std::to_string (k) + "L"); }
    for (int k = 0; k < 4; ++k) TI.b[k] = T ("b" + std::to_string (k));
    for (int k = 0; k < 7; ++k) for (int v = 0; v < 4; ++v)
    {
        TI.t[k][v] = T (std::string ("t") + std::to_string (k) + abcd[v]);
        for (int q = 0; q < 2; ++q) TI.iv[k][v][q] = T (std::string ("i") + std::to_string (k) + abcd[v] + std::to_string (q));
    }
    const char* GR[6] = { "grass", "grass2", "grass3", "grass4", "grass5", "grass6" }; for (int k = 0; k < 6; ++k) TI.grass[k] = T (GR[k]);
    const char* RK[4] = { "rock", "rock2", "rock3", "rock4" }; for (int k = 0; k < 4; ++k) TI.rock[k] = T (RK[k]);
    const char* PL[9] = { "hosta", "foxglove", "cattail", "horsetail", "cushion", "bramble", "sapling", "fiddle", "bigleaf" }; for (int k = 0; k < 9; ++k) TI.plants[k] = T (PL[k]);
    TI.canopy[0] = T ("canopy"); TI.canopy[1] = T ("canopy2"); TI.bough[0] = T ("bough"); TI.bough[1] = T ("bough2");
    for (int k = 0; k < 11; ++k) TI.cabin[k] = T ("cabin" + std::to_string (k));
    TI.paver[0] = T ("paver"); TI.paver[1] = T ("paver2"); TI.string[0] = T ("string"); TI.string[1] = T ("string2");
    TI.tarch[0] = T ("tarch"); TI.tarch[1] = T ("tarch2"); TI.tvault[0] = T ("tvault"); TI.tvault[1] = T ("tvault2");
    TI.rarch = T ("rarch"); TI.rcol[0] = T ("rcol"); TI.rcol[1] = T ("rcol2"); TI.rblock = T ("rblock"); TI.rwall = T ("rwall"); TI.rootarch[0] = T ("rootarch"); TI.rootarch[1] = T ("rootarch2");
    TI.bpost = T ("bpost"); TI.lbox = T ("lbox"); TI.garch = T ("garch"); TI.bench = T ("bench"); TI.gvine[0] = T ("gvine"); TI.gvine[1] = T ("gvine2"); TI.gvspan[0] = T ("gvspan"); TI.gvspan[1] = T ("gvspan2"); TI.topi[0] = T ("topi0"); TI.topi[1] = T ("topi1"); TI.topi[2] = T ("topi2"); TI.hedge = T ("hedge"); TI.rhod[0] = T ("rhod"); TI.rhod[1] = T ("rhod2"); TI.gstep = T ("gstep"); TI.gwall = T ("gwall"); TI.kerb = T ("kerb"); TI.gclump[0] = T ("gclump"); TI.gclump[1] = T ("gclump2"); TI.solar = T ("solar"); TI.strs[0] = T ("strs"); TI.strs[1] = T ("strs2"); TI.lantern2 = T ("lantern"); TI.grassW[0] = T ("grass3"); TI.grassW[1] = T ("grass6"); TI.rockR[0] = T ("rock4"); TI.rockR[1] = T ("rock3");
    TI.fern = T ("fern"); TI.shrub = T ("shrub"); TI.log = T ("log"); TI.stump = T ("stump"); TI.pad = T ("pad"); TI.lily = T ("lily"); TI.flower = T ("flower"); TI.lantern = T ("lantern");
    TI.bfly = T ("bfly"); TI.moth = T ("moth"); TI.vine = T ("vine"); TI.arch = T ("arch"); TI.twig = T ("twig"); TI.cone = T ("cone"); TI.leafpile = T ("leafpile"); TI.proot = T ("proot");
    { static const char* const F2N[NF2] = { "bivy", "bivy2", "flrope", "flrope2", "fperg", "fntree0", "fntree1", "fntree2", "fring", "forb", "flotus", "fpic3", "fpic4", "fpic5", "fpic6", "fbird", "fproj", "fbeam", "fpav", "fcover", "frail", "fmove", "ftun0", "ftun1", "ftun2", "vfence", "vbarrel", "vwood", "vwell", "vfire", "fsky", "fdrone", "fpalm0", "fpalm1", "ftfern", "flfan", "flt0", "flt1", "flt2", "ftun3", "ftw0", "ftw1", "ftw2", "ftw3", "ftw4", "ftw5", "ftw6", "ftw7", "ftw8", "ftw9", "ftwdeck", "ftwplat", "ftwlant", "ftwi0", "ftwi1", "ftwi2", "ftwi3", "ftwi4", "ftwi5", "ftwi6", "ftwi7", "ftwi8", "ftwi9" }; for (int k = 0; k < NF2; ++k) TI.f2[k] = T (F2N[k]); }
    TI.fmet[0] = T ("fmet"); TI.fmet[1] = T ("fmet2"); TI.fneon[0] = T ("fneon"); TI.fneon[1] = T ("fneon2"); TI.fwrap = T ("fwrap"); TI.ffib = T ("ffib"); TI.fstake = T ("fstake"); TI.fflwr = T ("fflwr"); TI.fspot = T ("fspot"); TI.fpic[0] = T ("fpic0"); TI.fpic[1] = T ("fpic1"); TI.fpic[2] = T ("fpic2"); TI.frope = T ("frope"); TI.ffount = T ("ffount"); TI.flaser = T ("flaser");
    TI.boat = T ("boat"); TI.plank = T ("plank"); TI.stone = T ("stone"); TI.frog = T ("frog"); TI.dfly = T ("dfly"); TI.bat = T ("bat"); TI.lamppost = T ("lamppost"); TI.hlamp = T ("hlamp");
    TI.tubel = T ("tubel"); TI.bridge = T ("bridge"); TI.bridgeA = T ("bridgeA"); TI.pier = T ("pier"); TI.hollow = T ("hollow");
    for (int* q = (int*) &TI; q < (int*) (&TI + 1); ++q) if (*q < 0) return false;
    catField.assign ((size_t) NT, cNone); catK.assign ((size_t) NT, 1);
    auto cat = [&] (int t, int f, D k) { catField[(size_t) t] = f; catK[(size_t) t] = k; };
    for (int k = 0; k < 6; ++k) cat (TI.grass[k], cGrass, 1);
    for (int k = 0; k < 8; ++k) cat (TI.m[k], cMush, .65);
    cat (TI.hollow, cLog, .6); cat (TI.rock[2], cRock, .5); cat (TI.rock[3], cRock, .5);
    for (int k : { 0, 8, 7, 3, 2 }) cat (TI.plants[k], cFern, .8);
    cat (TI.plants[4], cGrass, .8); cat (TI.plants[5], cShrub, .8); cat (TI.plants[6], cShrub, .8); cat (TI.plants[1], cFlower, .6);
    cat (TI.fern, cFern, .56); cat (TI.shrub, cShrub, 1); cat (TI.flower, cFlower, .5); cat (TI.rock[0], cRock, .5); cat (TI.rock[1], cRock, .5); cat (TI.log, cLog, .6); cat (TI.stump, cLog, .6);
    return true;
}

struct Chunk
{
    int cx = 0, cz = 0;
    std::vector<float> V;                           // terrain corners, 12 numbers each
    std::vector<std::vector<float>> inst;           // per kind: 12 numbers for each thing
    std::vector<float> lights;                      // 8 numbers for each light
    std::vector<float> rootV; std::vector<uint32_t> rootI; float rootInst[12] = {};
    ChunkGL gl;
};
using ChunkP = std::shared_ptr<Chunk>;

// a tube along a list of points (x y z r), as the mockup's tube() makes it for the roots
static void rootTube (std::vector<float>& v, std::vector<uint32_t>& ix, const std::vector<std::array<D, 4>>& pts, int S, D part, D vs, D uRep)
{
    const uint32_t base = (uint32_t) (v.size() / 12); V3 up { 0, 0, 1 }; D len = 0; const int n = (int) pts.size();
    auto P = [&] (int k) { return V3 { pts[(size_t) k][0], pts[(size_t) k][1], pts[(size_t) k][2] }; };
    for (int k = 0; k < n; ++k)
    {
        const V3 a = P (std::max (0, k - 1)), b = P (std::min (n - 1, k + 1)), t = v3::norm (v3::sub (b, a));
        V3 x = v3::norm (v3::cross (up, t)); if (! std::isfinite (x[0]) || v3::len (v3::cross (up, t)) < 1e-4) x = { 1, 0, 0 };
        const V3 y = v3::cross (t, x); up = y;
        if (k) len += v3::len (v3::sub (P (k), P (k - 1)));
        for (int j = 0; j <= S; ++j)
        {
            const D an = (D) j / S * 6.28318, c = std::cos (an), s = std::sin (an), r = pts[(size_t) k][3];
            const V3 nn = v3::add (v3::mul (x, c), v3::mul (y, s)), p = v3::add (P (k), v3::mul (nn, r));
            for (D q : { p[0], p[1], p[2], nn[0], nn[1], nn[2], (D) j / S * uRep, len * vs, part, 0.0, 0.0, 1.0 }) v.push_back ((float) q);
        }
    }
    for (int k = 0; k < n - 1; ++k) for (int j = 0; j < S; ++j)
    {
        const uint32_t a = base + (uint32_t) (k * (S + 1) + j), s1 = (uint32_t) S + 1;
        for (uint32_t q : { a, a + 1, a + s1 + 1, a, a + s1 + 1, a + s1 }) ix.push_back (q);
    }
}

static D mLY (int k, const Shape& m) { return k == 4 ? .96 : k == 6 ? .5 : k == 7 ? .72 : m.ys * .9; }   // where a mushroom's light sits
static D mLR (int k, const Shape& m) { return (k == 4 || k == 6 || k == 7) ? -m.R : m.R; }
ChunkP buildChunk (int cx, int cz)
{
    const D x0 = cx * CS, z0 = cz * CS, st = (D) CS / CR; const int N = CR + 1, G = N + 2;
    std::vector<float> hs ((size_t) (G * G)), wd ((size_t) (G * G)), wl ((size_t) (G * G)), hm ((size_t) (G * G));
    for (int j = 0; j < G; ++j) for (int i = 0; i < G; ++i)
    {
        const size_t k = (size_t) (j * G + i);
        hs[k] = (float) height (x0 + (i - 1) * st, z0 + (j - 1) * st); wd[k] = (float) H_wd; wl[k] = (float) H_wl; hm[k] = (float) H_m;
    }
    auto cp = std::make_shared<Chunk>(); Chunk& c = *cp; c.cx = cx; c.cz = cz;
    c.V.resize ((size_t) (N * N * 12)); std::vector<float> W ((size_t) (N * N * 4));
    for (int j = 0; j < N; ++j) for (int i = 0; i < N; ++i)
    {
        const size_t k = (size_t) ((j + 1) * G + i + 1), o = (size_t) ((j * N + i) * 12); const D x = x0 + i * st, z = z0 + j * st;
        const D nx = hs[k - 1] - hs[k + 1], nz = hs[k - (size_t) G] - hs[k + (size_t) G]; const V3 n = v3::norm ({ nx, 2 * st, nz });
        const D dp = std::abs (x - path (z)), tr = (1 - sstep (.15, 1.1, dp + (vnoise (x * .7, z * .7, 81) - .5) * 1.1)) * .8 * sstep (.25, .6, vnoise (x * .13, z * .13, 82) + .25);
        const D d = wd[k], lush = d > 0 ? 1 - sstep (.2, 4.5, d) : 0, v1 = fbm (x * .045, z * .045, 60, 2), v2 = vnoise (x * .4, z * .4, 61);
        D moss = sat (hm[k] * 1.1 + (v1 - .5) * 3.2 + lush * .9 + (v2 - .5) * .7 + .22 + placeAt (x, z, v2).moss * .55) * (1 - tr), soil = sat (tr + (d < .5 ? 1 - sstep (-.3, .5, d) * .6 : 0) + sat ((.32 - v1) * 3) * .35);
        D lit = std::max (.02, 1 - moss - soil); if (d < 0) { moss *= sat (1 + d * 3); soil = 1; }
        D gs = 1, gtr = 0;
        { const D gq = placeW (z, 13); if (gq > 0 && d > .3) { gbedAt (x, z); const D pm = 1 - sstep (1.08, 1.33, dp), gg = std::max (pm, GB_g), gm = GB_m * (1 - gg), k2 = 1 / (moss + soil + lit); moss = mix (moss * k2, (1 - gg) * (1 - gm), gq); soil = mix (soil * k2, gg, gq); lit = mix (lit * k2, gm, gq); gs = 1 + gq; gtr = std::max (gg, gm) * gq; }
          const D fq = placeW (z, 14) * (1 - sstep (6, 12, dp)); if (fq > 0 && d > .3) { const D pn = fpn (z), pm = 1 - sstep (pn, 1.22 * pn, dp), lawn = (1 - sstep (1.8, 4.2, dp + (v2 - .5) * 1.5)) * (1 - pm), mul = 1 - pm - lawn, k2 = 1 / (moss + soil + lit); moss = mix (moss * k2, lawn, fq); soil = mix (soil * k2, pm, fq); lit = mix (lit * k2, mul, fq); gs = 1 + fq; gtr = std::max (gtr, pm * fq); } }
        const D s = moss + soil + lit, wet = d < 9 ? 1 - sstep (-.15, .9, d) : 0;
        const D vals[12] = { x, hs[k], z, n[0], n[1], n[2], d, (D) wl[k] - hs[k], moss / s * gs, lit / s * gs, soil / s * gs, wet };
        for (size_t q = 0; q < 12; ++q) c.V[o + q] = (float) vals[q];
        const size_t wo = (size_t) ((j * N + i) * 4); W[wo] = (float) (moss / s); W[wo + 1] = (float) lush; W[wo + 2] = (float) d; W[wo + 3] = (float) std::max (tr, gtr);
    }
    c.inst.resize ((size_t) NT);
    auto hAt = [&] (D x, D z)
    {
        const D fx = clampD ((x - x0) / st, 0, CR - .001), fz = clampD ((z - z0) / st, 0, CR - .001); const int i = (int) std::floor (fx), j = (int) std::floor (fz);
        const D u = fx - i, v = fz - j; const size_t k = (size_t) ((j + 1) * G + i + 1);
        return mix (mix (hs[k], hs[k + 1], u), mix (hs[k + (size_t) G], hs[k + (size_t) G + 1], u), v);
    };
    auto wAt = [&] (D x, D z) { const int i = (int) clampD (jsRound ((x - x0) / st), 0, CR), j = (int) clampD (jsRound ((z - z0) / st), 0, CR); return (size_t) ((j * N + i) * 4); };
    Rng R (std::floor (ih (cx, cz, 999) * 4e9) + 1); auto rr = [&] (D a, D b) { const D q = R(); return a + (b - a) * q; };
    D LR = 0;
    auto PUSH = [&] (int t, std::initializer_list<D> v) { auto& a = c.inst[(size_t) t]; for (D q : v) a.push_back ((float) q); };
    auto LT = [&] (std::initializer_list<D> v) { for (D q : v) c.lights.push_back ((float) q); };
    // put: x y z scale yaw width hue glow lean rank tint. A thing's rank says how soon it goes when its kind is thinned.
    auto sprD = [&] (D x, D z) { D d = 99; const int q = (int) std::floor (z / SEG); for (int s = q - 1; s <= q + 1; ++s) { const Water& w = *waterSeg (s); if (w.on && w.spring) d = std::min (d, w.dist (x, z)); } return d; };
    auto gthin = [&] (D rk, D x, D z) { const D t = sat ((std::abs (x - path (z)) - 13) / 9), f = t * t * (3 - 2 * t) * 1.3; return f < .03 ? 9.0 : std::min (9.0, rk / f); };
    auto fthin = [&] (D rk, D x, D z, D d0 = 5) { const D t = sat ((std::abs (x - path (z)) - d0) / 9), f = t * t * (3 - 2 * t); return f < .03 ? 9.0 : std::min (9.0, rk / f); };      // the festival keeps the ground by its path clear
    auto fest = [&] (D x, D z) { return &placeAt (x, z, .5) == &PLACES[14]; };
    auto gard = [&] (D x, D z) { return std::abs (x - path (z)) < 16 && &placeAt (x, z, .5) == &PLACES[13]; };
    std::function<D (D, D, D)> vthin;      // the village's open ground; set once the cabins of this chunk are known
    std::function<D (D, D)> vsh;           // with places geometry on, what grows in the village is kept short, and taller only against its houses
    auto put = [&] (int t, const std::array<D, 11>& a) -> D
    {
        const D sd = R(); D rank = a[9], sc = a[3]; const D r0 = rank, sc0 = sc;
        if (const int cf = catField[(size_t) t]; cf != cNone)
        {
            const Place& pa = placeAt (a[0], a[2], sd);
            rank = std::min (9.0, rank / (placeAmount (pa, cf) * catK[(size_t) t]));
            if (&pa == &PLACES[12]) { const D d = sprD (a[0], a[2]); if (d < 5.5) { const D f = cf == cGrass ? std::max (.3, sstep (.2, 5.5, d)) : sstep (.2, 5.5, d); rank = f < .03 ? 9.0 : std::min (9.0, rank / f); } }      // growth keeps back from a spring's rim
            if (&pa == &PLACES[13]) { if (cf == cGrass) sc *= .3; else rank = gthin (rank, a[0], a[2]); }
            if (&pa == &PLACES[14]) { if (cf == cGrass) { if (std::abs (a[0] - path (a[2])) < 1.9) sc *= .45; else { rank *= .45; sc *= 1.12; } } else rank = cf == cMush ? fthin (rank, a[0], a[2], 5) : fthin (rank * .7, a[0], a[2], 2.6); }      // the gardens: a short lawn, wild growth only well back
            if (&pa == &PLACES[7])
            {
                if (WP.pgeo) { if (cf == cRock || cf == cLog) rank = vthin (rank, a[0], a[2]); else { rank *= .55; if (cf != cMush) sc *= vsh (a[0], a[2]) * (cf == cGrass ? 1.15 : 1); } }
                else if (cf == cGrass) rank = std::min (9.0, rank / std::max (.3, std::min (1.0, .3 + .07 * std::abs (a[0] - path (a[2])))));      // shorter, thinner grass near the way
                else rank = vthin (rank, a[0], a[2]);
            }
            if (WP.pgeo && ftwW (a[2]) > .3)      // under the tree walk the floor is set, whatever the faders say
            {
                const D e = r0 / catK[(size_t) t];
                if (cf == cGrass) { rank = e <= 1 ? -1 : 9; sc = sc0; } else if (cf == cFern || cf == cShrub || cf == cFlower) rank = e <= (cf == cFern ? 1.3 : 1.4) ? -1 : 9; else if (cf == cMush) rank = e <= .91 ? -1 : 9;
            }
        }
        LR = rank; PUSH (t, { a[0], a[1], a[2], sc, a[4], a[5], a[6], a[7], a[8], sd, rank, a[10] }); return sd;
    };
    struct Tree { D x, z, rad; int ty, kind, var; D sc, yaw, by, trk; };
    std::vector<Tree> trees; std::vector<Landmark> LMS;
    {
        const D L = landSpan();
        for (int i = (int) std::floor ((z0 - 40) / L) - 1; i <= (int) std::floor ((z0 + CS + 40) / L) + 1; ++i) { const Landmark lm = landmark (i); if (lm.ok && lm.z > z0 - 40 && lm.z < z0 + CS + 40) LMS.push_back (lm); }
    }
    auto lmHit = [&] (D x, D z, D r) { for (auto& lm : LMS) if (std::hypot (x - lm.x, z - lm.z) < r) return true; return false; };
    std::vector<Cabin> CB;
    for (int j = (int) std::floor ((z0 - 40) / CBP); j <= (int) std::ceil ((z0 + CS + 40) / CBP); ++j) { const Cabin cb = cabin (j); if (cb.ok) CB.push_back (cb); }
    const D PLn = placeLen();
    auto isP = [&] (D z, int id) { return placeId (std::floor (z / PLn)) == id; };
    auto inC = [&] (D x, D z) { return x >= x0 && x < x0 + CS && z >= z0 && z < z0 + CS; };
    auto segD = [] (D x, D z, D ax, D az, D bx, D bz) { const D dx = bx - ax, dz = bz - az, t = clampD (((x - ax) * dx + (z - az) * dz) / (dx * dx + dz * dz), 0, 1); return std::hypot (x - ax - dx * t, z - az - dz * t); };
    auto vilD = [&] (D x, D z) { D d = 99; for (auto& cb : CB) d = std::min ({ d, std::hypot (x - cb.x, z - cb.z) - 4.7, segD (x, z, cb.dx, cb.dz, cb.px, cb.pz) - 1 }); return d; };
    // the village keeps the ground by its way and round its cabins open: growth thins out toward them and thickens further back
    vsh = [&] (D x, D z) { return WP.pgeo && &placeAt (x, z, .5) == &PLACES[7] ? mix (.36, 1, 1 - sstep (.3, 3.5, vilD (x, z))) : 1.0; };
    vthin = [&] (D rk, D x, D z) { const D t = sat ((std::min (std::abs (x - path (z)), vilD (x, z) + 2.5) - 4.5) / 12.5), f = t * t * (3 - 2 * t) * 1.3; return f < .03 ? 9.0 : std::min (9.0, rk / f); };

    // trees
    for (int j = 0; j < 5; ++j) for (int i = 0; i < 5; ++i)
    {
        const D x = x0 + (i + rr (.1, .9)) * 3.2; const D z = z0 + (j + rr (.1, .9)) * 3.2;
        const size_t w = wAt (x, z); const D reg = vnoise (x * .022, z * .022, 70), r = R();
        const Place& PL = placeAt (x, z, std::fmod (reg * 3, 1.0));
        int kind = 6; D acc = 0; for (int q = 0; q < 7; ++q) { acc += PL.tk[q]; if (r < acc) { kind = q; break; } }
        if (R() < .05) kind = (int) std::floor (reg * 70) % 7;
        if (WQ.tree) kind = WQ.tree - 1;
        const D rad = kind == 0 ? 1.5 : kind == 6 ? 1.1 : .7;
        if (std::abs (x - path (z)) < 1.5 + rad || W[w + 2] < .7 + rad * .5 || lmHit (x, z, 7.5) || vilD (x, z) < 1 + rad) { R(); R(); R(); continue; }
        bool ok = true; for (auto& t : trees) if (std::hypot (t.x - x, t.z - z) < 2.2 + rad) ok = false;
        if (! ok) { R(); R(); R(); continue; }
        const int var = (int) std::floor (R() * 4), tty = TI.t[kind][var]; const int vz = &PL == &PLACES[7] ? (std::abs (x - path (z)) < 10 || vilD (x, z) < 3.5 ? 1 : 2) : 0;      // few thin trees inside the village, very tall ones close round it
        const D tsc = rr (.8, 1.2) * thAt (z) * (vz == 1 ? .6 : vz == 2 ? 1.75 : 1), tq = (.35 + rad * .5) * std::min (tsc, 1.6), tby = std::min ({ hAt (x, z), hAt (x - tq, z), hAt (x + tq, z), hAt (x, z - tq), hAt (x, z + tq) }) - .05, tyaw = rr (0, 6.28), trk0 = std::min (9.0, R() / PL.tree), trk = vz == 1 ? (kind == 0 ? 9.0 : std::min (9.0, trk0 * 5)) : vz == 2 ? trk0 * .5 : &PL == &PLACES[13] ? gthin (trk0, x, z) : &PL == &PLACES[14] ? (drC (x, z) || isC (x, z) || twC (x, z)) ? 9.0 : (skyZ (z) ? std::min (9.0, fthin (trk0, x, z) * 4) : fthin (trk0, x, z)) : &PL == &PLACES[12] && sprD (x, z) < 3.5 ? 9.0 : trk0;
        trees.push_back ({ x, z, rad, tty, kind, var, tsc, tyaw, tby, trk });
        put (tty, { x, tby, z, tsc, tyaw, 1, (D) kind, 0, 0, trk, rr (.8, 1.15) });
        if (PL.n == "light festival" && std::abs (x - path (z)) > 9 && trk < 1 && flfW (z) < .5 && ih (std::floor (x * 7), std::floor (z * 7), 1790) < .3)   // festival: some trees further back are lit from a lamp at their foot
        {
            const D hu = 8 + std::fmod (std::fmod (fhue ((int) std::floor (z / 12), ((int) std::floor (x)) & 3) + (ih (std::floor (x * 7), 3, 1791) - .5) * .1, 1.0) + 1, 1.0) * .999;
            PUSH (TI.fspot, { x + .8, tby + .05, z, 1.2, 0, 1, hu - 8, 1, 0, 0, 0, 0 }); LT ({ x + .6, tby + 1.4, z, 5, hu, .9, 0, .2 }); LT ({ x, tby + 5.5 * tsc, z, 7.5, hu, .7, 0, .2 });
        }
    }
    // mushrooms that grow out of the bark, in clusters that climb the trunk
    Rng R2 (std::floor (ih (cx, cz, 777) * 4e9) + 3); auto r2 = [&] (D a, D b) { const D q = R2(); return a + (b - a) * q; };
    auto put2 = [&] (int t, const std::array<D, 7>& a) { const D s1 = R2(), s2 = R2(); PUSH (t, { a[0], a[1], a[2], a[3], a[4], 1, a[5], a[6], 0, s1, 0, s2 }); };
    for (auto& t : trees)
    {
        if (t.trk > WP.treeD || R2() > .8) continue;
        const D ih2 = R2(), ir = R2(), ia = R2() * 6.28, rd = t.rad * .55 + .5; const int q = R2() < .5 ? 0 : 1; const D s1 = R2(), s2 = R2();
        PUSH (TI.iv[t.kind][t.var][q], { t.x, t.by, t.z, t.sc, t.yaw, 1, ih2, 1, 0, s1, ir, s2 });
        LT ({ t.x + std::cos (ia) * rd, t.by + 1.3 * thAt (t.z), t.z + std::sin (ia) * rd, 3.4, 7 + ih2 * .999, .38, ir, .5 });
        LT ({ t.x - std::cos (ia) * rd, t.by + 3.8 * thAt (t.z), t.z - std::sin (ia) * rd, 3.6, 7 + ih2 * .999, .3, ir, .5 });
    }
    if (WP.tmush > 0) for (auto& t : trees)
    {
        if (t.trk > WP.treeD) continue;
        const Shape& m = MESH[(size_t) t.ty]; const D sc = t.sc, cy = std::cos (t.yaw), sy = std::sin (t.yaw);
        int nc = 0; if (R2() < WP.tmush * .8) nc = 1 + (int) std::floor (R2() * (.6 + WP.tmush * 2.6));
        const D hmax = std::min (5.5 * thAt (t.z), m.H * sc * .55);
        for (int q = 0; q < nc; ++q)
        {
            const int kind = (int) std::floor (R2() * 4); const D hue = R2(), big = t.kind == 0 ? 1.5 : 1; D wa = r2 (0, 6.28); D h = r2 (.45, hmax * .75);
            const std::array<D, 4> cn { 5 + R2() * 10, 2 + R2() * 3, 4 + R2() * 9, 6 + R2() * 10 }; const int cnt = (int) cn[(size_t) kind];
            const D jit = std::array<D, 4> { .28, .8, .4, .6 }[(size_t) kind]; D lx = 0, ly = 0, lz = 0; int ln = 0;
            for (int k = 0; k < cnt && h < hmax; ++k)
            {
                const D a = wa + r2 (-jit, jit), wx = std::cos (a), wz = std::sin (a), px = cy * wx - sy * wz, pz = sy * wx + cy * wz; const auto tr = m.trunk (h / sc, std::atan2 (pz, -px));
                const D X = t.x + (cy * tr[0] + sy * tr[1]) * sc + wx * tr[2] * sc * .93, Z = t.z + (-sy * tr[0] + cy * tr[1]) * sc + wz * tr[2] * sc * .93, Y = t.by + h;
                const std::array<D, 4> ss { r2 (.09, .26), r2 (.12, .34), r2 (.14, .34), r2 (.06, .17) }; const D s = ss[(size_t) kind] * big * (.75 + .5 * (1 - (D) k / cnt));
                put2 (TI.b[kind], { X, Y, Z, s, 1.5708 - a, std::fmod (hue + r2 (-.03, .03) + 1, 1.0), r2 (.3, .55) }); lx += X; ly += Y; lz += Z; ++ln;
                const std::array<D, 4> hh { r2 (.05, .13), r2 (.3, .7), r2 (.05, .16), r2 (.035, .1) }; h += hh[(size_t) kind] * big; wa += r2 (-.12, .12);
            }
            if (ln) LT ({ lx / ln + std::cos (wa) * .3, ly / ln, lz / ln + std::sin (wa) * .3, 4.6 + ln * .1, hue, .3 + ln * .012, 0, -.55 });
        }
    }
    // roots that creep out over the ground from each tree, and vines that hang near them
    {
        for (auto& t : trees)
        {
            if (t.trk > WP.treeD) continue;
            const int nr = 3 + (int) std::floor (R() * 3);
            for (int q = 0; q < nr; ++q)
            {
                D an = rr (0, 6.28), px = t.x + std::cos (an) * t.rad * .5, pz = t.z + std::sin (an) * t.rad * .5; const D len = rr (1.6, 4.2); const int ns = 14;
                std::vector<std::array<D, 4>> pts;
                for (int k = 0; k <= ns; ++k)
                {
                    const D u = (D) k / ns, rr2 = mix (.06, .01, u) * (.6 + t.rad * .5); pts.push_back ({ px, hAt (px, pz) + .004 - rr2 * .15, pz, rr2 });
                    an += rr (-.32, .32); px += std::cos (an) * len / ns; pz += std::sin (an) * len / ns;
                }
                const size_t b0 = c.rootV.size(); rootTube (c.rootV, c.rootI, pts, 5, 13, .6, 1);
                for (size_t k = b0; k < c.rootV.size(); k += 12) c.rootV[k + 9] = (float) (q + t.x);
                if (q % 2 == 0) { const D f = std::floor ((D) (float) (q + t.x)), hq = f * .618 + .31; LT ({ pts[6][0], pts[6][1] + .22, pts[6][2], 2.1, 9 + (hq - std::floor (hq)) * .999, .3, 0, .12 }); }
            }
        }
        // the festival's tree of light roots: lines of light that run out over the ground from its foot
        for (int sk = (int) std::floor ((z0 - 8) / 12.0); sk <= (int) std::floor ((z0 + CS + 8) / 12.0); ++sk)
        {
            const D zr = sk * 12 + 6.5; if (sk < 1 || ! isP (zr, 14) || fkind (sk) != 3) continue;
            const D yw = std::atan2 (path (zr + .5) - path (zr - .5), 1), fs = ih (sk, 4, 1530) < .5 ? -1 : 1, tx = path (zr) + fs * 5.2 * std::cos (yw), tz = zr - fs * 5.2 * std::sin (yw); if (! inC (tx, tz)) continue;
            for (int q = 0; q < 10; ++q)
            {
                D an = q * .628 + ih (sk, q, 1562) * .5, px = tx + std::cos (an) * .6, pz = tz + std::sin (an) * .6; const D len = 4 + ih (sk, q, 1563) * 3.5; const int ns = 20; std::vector<std::array<D, 4>> pts;
                for (int k = 0; k <= ns; ++k) { const D hy = height (px, pz); if (H_wd < .6 && k > 1) break; pts.push_back ({ px, hy + .035, pz, .035 * (1 - .55 * k / ns) }); an += (ih (sk, q * 32 + k, 1564) - .5) * .55; px += std::cos (an) * len / ns; pz += std::sin (an) * len / ns; }
                const size_t b0 = c.rootV.size(); const D e = 4 + std::fmod (std::fmod (fhue (sk, q), 1.0) + 1, 1.0) * .99; rootTube (c.rootV, c.rootI, pts, 4, 29, .5, 1);
                for (size_t k = b0; k < c.rootV.size(); k += 12) c.rootV[k + 9] = (float) e;
            }
        }
        if (! c.rootI.empty()) { const D a = R(), b = R(); const float ri[12] = { 0, 0, 0, 1, 0, 1, (float) a, 1, 0, (float) b, 0, 1 }; std::memcpy (c.rootInst, ri, sizeof (ri)); }
    }
    auto vine = [&] (D x, D z, D top, D low, D rank)
    {
        const D L = std::max (1.2, top - low);
        put (TI.vine, { x, top, z, L, rr (0, 6.28), 1 / L, R(), rr (.6, 1), 0, rank, 0 });
        auto& I = c.inst[(size_t) TI.vine]; const D hue = I[I.size() - 12 + 6];
        if (isP (z, 7)) { I.resize (I.size() - 12); return; }      // no hanging vine lights in the village
        LT ({ x, top - L - .05, z, 2.2, 4 + hue * .999, .42, rank, .06 });
    };
    for (auto& t : trees)
    {
        if (R() < .04 + .6 * W[wAt (t.x, t.z) + 1] && t.trk <= WP.treeD)
        {
            const D a = rr (0, 6.28), d = rr (1.2, 3), x = t.x + std::cos (a) * d, z = t.z + std::sin (a) * d;
            if (std::abs (x - path (z)) > .8) { const D top = hAt (x, z) + rr (6, 9) * thAt (z), low = hAt (x, z) + rr (1.6, 3.2), rk = .35 + R() * .65; vine (x, z, top, low, rk); }
            else { R(); R(); R(); }
        }
    }
    auto nearTree = [&] (D x, D z) { D m = 99; for (auto& t : trees) m = std::min (m, std::hypot (t.x - x, t.z - z) - t.rad * .6); return m; };
    // the other plants grow in patches, each place favouring its own kinds; then the litter
    for (int k = 0; k < 260; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D q1 = R(), q2 = R(), q3 = R(), q4 = R(), q5 = R(), q6 = R();
        if (W[w + 2] < .1 || std::abs (x - path (z)) < 1.1 || vilD (x, z) < .2) continue;
        const int* pk = PLANTK[&placeAt (x, z, q4) - PLACES]; const bool wet = W[w + 2] < 2.4; D tot = 0, wt[9];
        for (int i = 0; i < 9; ++i) { wt[i] = i == 2 ? (wet ? pk[i] + 3 : 0) : i == 3 && wet ? pk[i] + 1 : pk[i]; tot += wt[i]; }
        D q = q1 * tot; int tyk = 0; for (int i = 0; i < 9; ++i) { q -= wt[i]; if (q <= 0) { tyk = i; break; } }
        if (vnoise (x * .13 + tyk * 13.7, z * .13, 70 + tyk) < .47 || nearTree (x, z) < .3) continue;
        put (TI.plants[tyk], { x, hAt (x, z) - (tyk == 4 ? .03 : 0), z, (tyk == 4 ? .5 + q5 * .8 : .75 + q5 * .7) * (1 + W[w + 1] * .3), q2 * 6.28, 1, q3, 1, 0, q6, .6 + q5 * .5 });
    }
    for (int k = 0; k < 30; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D a = R(), b = R(), e = R(); if (W[w + 2] < .15 || gard (x, z)) continue;
        PUSH (TI.twig, { x, hAt (x, z), z, .6 + a, b * 6.28, 1, 0, 0, 0, e, R(), .7 + a * .4 });
    }
    for (int k = 0; k < 34; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D a = R(), b = R(), e = R(); if (W[w + 2] < .15 || e > placeAt (x, z, a).tk[2] * 1.5 + .06 || gard (x, z)) continue;
        PUSH (TI.cone, { x, hAt (x, z), z, .8 + a * .6, b * 6.28, 1, 0, 0, 0, e, R(), 1 });
    }
    for (int k = 0; k < 22; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D a = R(), b = R(), e = R(); if (W[w + 2] < .15 || std::abs (x - path (z)) < .5 || gard (x, z)) continue;
        PUSH (TI.leafpile, { x, hAt (x, z), z, .8 + a * 1.2, b * 6.28, 1, 0, 0, 0, e, R(), 1 });
    }
    // big mushrooms in families of one colour
    const D MH = WQ.mh;    // how tall mushrooms stand for their width
    auto mush = [&] (D x, D z, D H, int kind, D hue, D rank, D lean, D lyaw)
    {
        const size_t w = wAt (x, z); if (W[w + 2] < .12 || std::abs (x - path (z)) < .45 + H * .3 || nearTree (x, z) < .15 || vilD (x, z) < .3) return false;
        if (isP (z, 7)) { if (vilD (x, z) > 1.8 && std::abs (x - path (z)) > 2.8) return false; H = std::min (H, .05 + H * .15); }      // the village has only tiny mushrooms, by its houses and its way
        H *= MH * vsh (x, z);
        const D y = hAt (x, z), wsc = rr (.78, 1.25) / MH, glow = rr (.55, 1);
        const D sd = put (TI.m[kind], { x, y, z, H, lyaw, wsc, hue, glow, lean, rank, rr (0, 1) }); const D er = LR;
        if (std::fmod (sd * 7.31, 1.0) < .4 && H > .3) LT ({ x, y + .1 * H, z, .5 + H * 1.2, 2, .5, er, .05 });
        if (R() < .3) put (TI.moth, { x, y + H * rr (.5, 1.1), z, rr (.03, .05), 0, 1, hue, 1, rr (.4, 1.1) * std::min (2.0, .6 + H), R(), 0 });
        const Shape& m = MESH[(size_t) TI.m[kind]]; const D lx = lean * m.ys * m.ys * H;
        LT ({ x + std::cos (lyaw) * lx, y + mLY (kind, m) * H, z - std::sin (lyaw) * lx, .55 + H * 3.5, hue, glow * std::min (1.6, .25 + H * .8), er, H * mLR (kind, m) * wsc });
        return true;
    };
    for (int k = 0; k < 40; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D pms = placeAt (x, z, .5).ms, like = .3 + W[w] * .4 + W[w + 1] * .9;
        const D hue = R(); const D kr = R(); const int kind = capK (kr); const D big = std::pow (R(), 2.2);
        const D n1 = R(), n2 = R(); const int n = 1 + (int) std::floor (n1 * n2 * 6); const D rank0 = R() * .75;
        if (R() > like) { for (int q = 0; q < n * 7; ++q) R(); continue; }
        for (int q = 0; q < n; ++q)
        {
            const D a = rr (0, 6.28), d = q ? rr (.25, 1.1) * (1 + big) : 0; const bool twf = WP.pgeo && ftwW (z) > .3; const D sv = twf ? 1 : WQ.sizevar;
            const D H = (q ? rr (mix (.6, .2, sv), mix (.9, .8, sv)) : 1) * (mix (.9, .15, sv) + big * mix (.5, 4.6, sv)) * (kind == 2 ? .8 : 1) * (twf ? WQ.sizeMax : WQ.size * pms) * (twf ? std::min (1.0, std::max (.12, (std::abs (x - path (z)) - 2.5) * .09)) : 1.0);      // under the tree walk the biggest stand well back so no cap reaches the boards
            int kd; if (R() < .8 || WQ.cap) { R(); kd = kind; } else kd = capK (R());
            const D hu = hue + rr (-.04, .04), rk = q ? std::min (1.0, rank0 + R() * .4) : rank0, ln = rr (0, .35), ly = a + rr (-.5, .5);
            mush (x + std::cos (a) * d, z + std::sin (a) * d, H, kd, hu, rk, ln, ly);
        }
    }
    // carpets of little ones
    for (int k = 0; k < 32; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D hue = R(); const int kind = capK (R()), n = 4 + (int) std::floor (R() * 9); const D rank = R();
        if (R() > .25 + W[w] * .5 + W[w + 1]) { for (int q = 0; q < n * 6; ++q) R(); continue; }
        bool any = false;
        for (int q = 0; q < n; ++q)
        {
            const D a = rr (0, 6.28), d = rr (0, .55), px = x + std::cos (a) * d, pz = z + std::sin (a) * d; const size_t w2 = wAt (px, pz); const D H = rr (.06, .2);
            if (W[w2 + 2] < .05 || std::abs (px - path (pz)) < .3) { R(); R(); R(); continue; }
            put (TI.m[kind], { px, hAt (px, pz), pz, H * MH, a, rr (.8, 1.3) / MH, hue, rr (.6, 1), rr (0, .5), rank, R() }); any = true;
        }
        if (any) LT ({ x, hAt (x, z) + .22, z, 1.5, hue, .3, LR, .2 });
    }
    // more families for the top of the Mushrooms fader: their ranks lie above 1, so they only show past where it used to stop
    {
        Rng R3 (std::floor (ih (cx, cz, 555) * 4e9) + 7); auto r3 = [&] (D a, D b) { const D q = R3(); return a + (b - a) * q; };
        for (int k = 0; k < 70; ++k)
        {
            const D x = x0 + r3 (0, CS); const D z = z0 + r3 (0, CS); const size_t w = wAt (x, z); const D pms = placeAt (x, z, .5).ms, like = .35 + W[w] * .4 + W[w + 1] * .9;
            const D hue = R3(); const D kr = R3(); const int kind = capK (kr); const D big = std::pow (R3(), 2.6);
            const int n = 1 + (int) std::floor (R3() * 5); const D rank0 = 1.02 + R3() * 1.1; const bool ok = R3() <= like;
            for (int q = 0; q < n; ++q)
            {
                const D a = r3 (0, 6.28); const D d = q ? r3 (.25, 1.1) * (1 + big) : 0; const D H0 = (q ? r3 (.3, .8) : 1) * (.16 + big * 2.4) * WQ.size * pms;
                const D wsc = r3 (.78, 1.25) / MH; const D glow = r3 (.55, 1); const D lean = r3 (0, .35); const D lyaw = a + r3 (-.5, .5); const D sd = R3(); const D tint = R3(); const D hu = hue + r3 (-.04, .04);
                const D px = x + std::cos (a) * d, pz = z + std::sin (a) * d; const size_t w2 = wAt (px, pz);
                if (! ok || W[w2 + 2] < .12 || std::abs (px - path (pz)) < .45 + H0 * .3 || nearTree (px, pz) < .15 || vilD (px, pz) < .3 || gard (px, pz) || fest (px, pz) || (isP (pz, 7) && vilD (px, pz) > 1.8 && std::abs (px - path (pz)) > 2.8)) continue;
                const D H = (isP (pz, 7) ? std::min (H0, .05 + H0 * .15) : H0) * MH * vsh (px, pz), y = hAt (px, pz); const Shape& m = MESH[(size_t) TI.m[kind]]; const D lx = lean * m.ys * m.ys * H;
                PUSH (TI.m[kind], { px, y, pz, H, lyaw, wsc, hu, glow, lean, sd, rank0, tint });
                if (H > .3 || sd < .35) LT ({ px + std::cos (lyaw) * lx, y + mLY (kind, m) * H, pz - std::sin (lyaw) * lx, .55 + H * 3.5, hu, glow * std::min (1.6, .25 + H * .8), rank0, H * mLR (kind, m) * wsc });
            }
        }
    }
    // undergrowth
    for (int k = 0; k < 160; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z);
        if (W[w + 2] < .1 || std::abs (x - path (z)) < 1.25 || R() > .2 + W[w] * .6 + W[w + 1] * .9 || vilD (x, z) < .2) continue;
        put (TI.fern, { x, hAt (x, z), z, rr (.7, 1.5) * (1 + W[w + 1] * .5), rr (0, 6.28), 1, 0, 0, 0, R(), rr (.7, 1.15) });
    }
    for (int k = 0; k < 26; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z);
        if (W[w + 2] < .2 || std::abs (x - path (z)) < 1.5 || R() > .35 + W[w + 1] || vilD (x, z) < .4) continue;
        put (TI.shrub, { x, hAt (x, z), z, rr (.8, 1.7), rr (0, 6.28), 1, 0, 0, 0, R(), rr (.7, 1.1) });
    }
    for (int k = 0; k < 32; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const D sc = (std::pow (R(), 2.5) * .9 + .12) * placeAt (x, z, .5).rs;
        if (std::abs (x - path (z)) < .5 + sc || vilD (x, z) < sc) continue;
        const int rt = TI.rock[(int) std::floor (R() * 4)];
        put (rt, { x, hAt (x, z) - sc * .12, z, sc, rr (0, 6.28), rr (.8, 1.2), 0, 0, 0, R(), rr (.7, 1.1) });
    }
    for (int k = 0; k < 5; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z);
        if (W[w + 2] < 1 || std::abs (x - path (z)) < 2.8 || nearTree (x, z) < 1.2 || vilD (x, z) < 1.5) continue;
        const bool st2 = R() < .4; const bool cov = ! st2 && R2() < WP.clog * .5 && ! gard (x, z) && ! fest (x, z); const D lby = hAt (x, z) - .03, lsc = cov ? rr (1.35, 1.8) : rr (.8, 1.25), lyaw = rr (0, 6.28);
        put (st2 ? TI.stump : TI.log, { x, lby, z, lsc, lyaw, 1, 0, 0, 0, R(), rr (.8, 1.1) });
        if (cov)
        {
            const Shape& m = MESH[(size_t) TI.log]; const D cy = std::cos (lyaw), sy = std::sin (lyaw), hue = R2(); const int n = 70 + (int) std::floor (R2() * 50), kd = (int) std::floor (R2() * 8), bk = (int) std::floor (R2() * 4);
            for (int k2 = 0; k2 < n; ++k2)
            {
                const D tt = r2 (.03, .97); const auto o = m.pt (tt); const D ph = r2 (-2.1, 2.1); const bool top = std::abs (ph) < .75; const D rr3 = o[3] * (top ? .9 : .95);
                const D lx = o[0], ly = o[1] + rr3 * std::cos (ph), lz = o[2] + rr3 * std::sin (ph);
                const D X = x + (cy * lx + sy * lz) * lsc, Z = z + (-sy * lx + cy * lz) * lsc, Y = lby + ly * lsc, hh = std::fmod (hue + r2 (-.04, .04) + 1, 1.0);
                if (top)
                {
                    int mk; if (R2() < .7) mk = kd; else mk = (int) std::floor (R2() * 8);
                    const D s0 = r2 (.1, .3), sa = R2(), sb = R2();
                    put2 (TI.m[mk], { X, Y, Z, s0 * (.6 + .8 * sa * sb), r2 (0, 6.28), hh, r2 (.6, .95) });
                }
                else
                {
                    const D sg = ph > 0 ? 1 : -1, wa = std::atan2 (cy * sg, sy * sg) + r2 (-.5, .5);
                    int bb; if (R2() < .6) bb = bk; else bb = (int) std::floor (R2() * 4);
                    put2 (TI.b[bb], { X, Y, Z, r2 (.08, .2), 1.5708 - wa, hh, r2 (.6, .95) });
                }
            }
            for (D tt : { .2, .5, .8 }) { const auto o = m.pt (tt); LT ({ x + (cy * o[0] + sy * o[2]) * lsc, lby + (o[1] + o[3] + .3) * lsc, z + (-sy * o[0] + cy * o[2]) * lsc, 3.4, hue, .5, 0, -.4 }); }
        }
        if (! st2)
        {
            const D hue = R();
            for (int q = 0; q < 7; ++q)
            {
                const D a = rr (0, 6.28), px = x + std::cos (a) * rr (.3, 1.6), pz = z + std::sin (a) * rr (.2, .5);
                if (W[wAt (px, pz) + 2] > .1) put (TI.m[capK ((q + .5) / 8)], { px, hAt (px, pz), pz, rr (.08, .28), a, 1, hue, .8, rr (0, .4), R(), R() });
            }
            LT ({ x, hAt (x, z) + .35, z, 1.8, hue, .35, R(), .2 });
        }
    }
    for (int k = 0; k < 40; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D hue = R(), rank = R();
        if (R() > .4 + W[w] * .7 + W[w + 1]) continue;
        int fn = 0;
        for (int q = 0; q < 12; ++q)
        {
            const D px = x + rr (-.8, .8), pz = z + rr (-.8, .8); const size_t w2 = wAt (px, pz); if (W[w2 + 2] < .08 || W[w2 + 3] > .3) continue;
            put (TI.flower, { px, hAt (px, pz), pz, rr (.14, .34), rr (0, 6.28), 1, hue, rr (.4, 1), 0, rank, R() }); ++fn;
        }
        if (fn > 3) LT ({ x, hAt (x, z) + .3, z, 2, 10 + hue * .999, .5, rank * 2, .3 });
        if (R() < .6) put (TI.bfly, { x, hAt (x, z) + rr (.35, 1.2), z, rr (.05, .08), 0, 1, R(), 1, rr (.8, 2.2), R(), 0 });
    }
    // rock outcrops well off the path
    for (int k = 0; k < 2; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const D sc = rr (1.8, 3.4) * placeAt (x, z, .5).rs; const size_t w = wAt (x, z);
        if (R() > .45 || std::abs (x - path (z)) < 4.5 + sc || W[w + 2] < 2 + sc || lmHit (x, z, 8)) continue;
        const int rt = TI.rock[(int) std::floor (R() * 4)];
        put (rt, { x, hAt (x, z) - sc * .3, z, sc, rr (0, 6.28), rr (.8, 1.2), 0, 0, 0, R() * .6, rr (.7, 1.05) });
    }
    // the path: boardwalk over ponds, lakes and marsh, stepping stones over creeks, stone steps on rises
    for (int zi = (int) std::ceil (z0); zi < z0 + CS; ++zi)
    {
        const D z = zi + .5, x = path (z); if (x < x0 || x >= x0 + CS) continue;
        const D g = height (x, z); WaterP wn; D dn = 99; const int sq = (int) std::floor (z / SEG);
        for (int s = sq - 2; s <= sq + 2; ++s) { WaterP w = waterSeg (s); if (! w->on) continue; const D d = w->dist (x, z); if (d < dn) { dn = d; wn = w; } }
        const D yw = std::atan2 (path (z + .5) - path (z - .5), 1), h1 = std::fmod (zi * .618, 1.0), h2 = std::fmod (zi * .371, 1.0);
        const D dk = deckY (z);
        if (dk > -1e8)
        {
            const D da = deckY (z + .5), db = deckY (z - .5); const bool over = wn && wn->pool && std::abs (z - wn->zc) < 2.6;
            PUSH (over ? TI.bridgeA : TI.bridge, { x, dk, z, 1, yw, 1, 0, 1, da > -1e8 && db > -1e8 ? da - db : 0, h1, 0, .8 + h2 * .3 });
            if (wn && wn->pool && zi == (int) std::floor (wn->zc))
            {
                const D zc = wn->zc, xc = path (zc), ya = std::atan2 (path (zc + .5) - path (zc - .5), 1);
                PUSH (TI.pier, { xc, deckY (zc), zc, 1, ya, 1, 0, 1, 0, h1, 0, .85 + h2 * .25 });
                for (D e : { -6.2, 6.2 }) for (D sd : { -1.0, 1.0 })
                {
                    const D zz = zc + e, yy = std::atan2 (path (zz + .5) - path (zz - .5), 1), lx = path (zz) + sd * .86 * std::cos (yy), lz = zz - sd * .86 * std::sin (yy), ly = deckY (zz) + .37;
                    put (TI.lantern, { lx, ly, lz, .2, 0, 1, 0, 1, 0, 0, 0 }); LT ({ lx, ly + .25, lz, 4.2, 3, .8, 0, .15 });
                }
            }
        }
        else if (wn && dn < 1.6 && (wn->pond || wn->big))
        {
            const D py = std::max (g + .06, wn->wl + .12 - std::max (0.0, dn) * .2); put (TI.plank, { x, py, z, 1, 200 + path (z + .5) - path (z - .5), 1, 0, 0, 0, 0, .75 + h1 * .3 });
            if (wn->big == 4 && ! wn->flake && dn < (wn->bw ? 0 : -1) && zi % 8 == 0)
            {
                const D sd = wn->bw ? wn->side : (zi / 8) % 2 ? 1 : -1, lx = x + sd * .44 * std::cos (yw), lz = z - sd * .44 * std::sin (yw);
                put (TI.lantern, { lx, py + .03, lz, .3, 0, 1, 0, 1, 0, 0, 0 }); LT ({ lx, py + .25, lz, 3.4, 3, .75, 0, .15 });
            }
        }
        else if (wn && dn < .8) put (TI.stone, { x + (zi % 2 ? .2 : -.2) + (h1 - .5) * .15, wn->wl + .06 + h2 * .03, z + (h2 - .5) * .2, .3 + h1 * .12, h1 * 6.28, .9 + h2 * .3, 0, 0, 0, 0, .8 + h2 * .3 });
        else if (dn > 2.5)
        {
            const D sl = std::abs (height (path (z + 1), z + 1) - height (path (z - 1), z - 1)) * .5;
            if (sl > .2 && ! gardT (z).ok) put (TI.stone, { x + (h1 - .5) * .3, g + .03, z, .5 + h2 * .15, yw + (h1 - .5) * .3, 1.5 + h1 * .5, 0, 0, 0, 0, .75 + h2 * .3 });
        }
        if (wn && (wn->fest || wn->flake) && dn < 1.6 && dk <= -1e8) { const D py = std::max (g + .06, wn->wl + .12 - std::max (0.0, dn) * .2), hu = std::fmod (zi * .083, 1.0); for (const D sd : { -1.0, 1.0 }) PUSH (TI.fstake, { x + sd * .5 * std::cos (yw), py - .08, z - sd * .5 * std::sin (yw), .9, 0, 1, hu, 1, 0, h1, 0, 0 }); if (zi % 2 == 0) LT ({ x, py + .3, z, 2.4, 8 + hu * .999, .5, 0, .2 }); }      // the festival's bridges: a row of small lights of every colour along both edges
        // strings of bulbs on slim posts over bridges and some boardwalks: a pair of posts every 6 m, strings along both sides and one across
        {
            const D fh = wn && wn->fest && ! wn->cp ? ih (std::floor (wn->zc / SEG), 8, 1121) : 9; const bool onB = dk > -1e8, cov = ! onB && dn < 1.6 && fh < .3, rl = ! onB && dn < 1.6 && fh >= .3 && fh < .6, ovB = ih (wn ? std::floor (wn->zc) : std::floor (zi / 60.0), 9, 1101) < .45, onW = ! onB && ! cov && ! rl && wn && dn < 1.6 && (wn->pond || wn->big) && wn->big != 4 && ! wn->vil && (wn->fest ? fh < .85 : ih (std::floor (wn->zc), 7, 1101) < .45);
            const int st = isP (z, 14) ? (int) std::floor (ih (wn ? std::floor (wn->zc / SEG) : std::floor (zi / 36.0), 3, 1120) * 4) % 4 : 0;
            // covered bridge and handrail pieces run from path point to path point (yaw 200+ = sheared, not turned), so every piece meets the next on a bend
            auto pyq = [&] (D q) { const D xq = path (q); return std::max (height (xq, q) + .06, wn->wl + .12 - std::max (0.0, wn->dist (xq, q)) * .2); };
            if (cov && zi % 2 == 0)   // some festival crossings are covered timber bridges
            {
                const D xa = path (zi), xb = path (zi + 2.0), pa = pyq (zi), pb = pyq (zi + 2.0), py = pa; PUSH (TI.f2[FCOVER], { xa, pa, (D) zi, 1, 200 + (xb - xa) / 2, 1, 0, 1, (pb - pa) / 2, h1, 0, .8 + h2 * .25 });
                if (zi % 4 == 0) LT ({ x, py + 1.7, z + .5, 4.5, 3, .75, 0, .15 });
            }
            if (rl && zi % 2 == 0)   // and some have handrails hung with curtains of small lights instead of lights overhead
            {
                const D py = std::max (g + .06, wn->wl + .12 - std::max (0.0, dn) * .2), h = fh < .54 ? -1 : std::fmod (zi * .041, 1.0);
                const D xa = path (zi), xb = path (zi + 2.0), pa = pyq (zi), pb = pyq (zi + 2.0); for (int sd : { -1, 1 }) PUSH (TI.f2[FRAIL], { xa + sd * .52, pa, (D) zi, 1, 200 + (xb - xa) / 2, 1, h, 1, (pb - pa) / 2, h1, 0, .12 });
                if (zi % 4 == 0) LT ({ x, py + .6, z + .5, 3.6, h < 0 ? 3 : 8 + h * .999, .7, 0, .2 });
            }
            if (((onB && ovB) || onW) && ((zi % 6) + 6) % 6 == 0)
            {
                const D hw = onB ? .86 : .5, by = onB ? dk + .3 : std::max (g + .06, wn->wl + .12 - std::max (0.0, dn) * .2), cy = std::cos (yw), sy = std::sin (yw);
                const D z2 = z + 6, x2 = path (z2), dk2 = deckY (z2); const bool ok2 = onB ? dk2 > -1e8 : wn->dist (x2, z2) < 1.6;
                const D yw2 = std::atan2 (path (z2 + .5) - path (z2 - .5), 1), by2 = onB ? dk2 + .3 : std::max (height (x2, z2) + .06, wn->wl + .12 - std::max (0.0, wn->dist (x2, z2)) * .2), col = ih (zi, 1, 1102) < .6 ? .2 : .8;
                for (int sd : { -1, 1 })
                {
                    const D lx = x + sd * hw * cy, lz = z - sd * hw * sy; PUSH (TI.bpost, { lx, by, lz, 1, yw, 1, 0, 0, 0, h1, 0, .8 + h2 * .2 });
                    { const D hv = ih (zi, sd + 2, 1110); if (hv < .88) PUSH (TI.f2[hv < .44 ? BIVY : BIVY2], { lx, by, lz, 1, hv * 40, 1, hv, .2, 0, hv, 0, .75 + hv * .4 }); }
                    if (ok2) { const D ex = x2 + sd * hw * std::cos (yw2), ez = z2 - sd * hw * std::sin (yw2), dd = std::hypot (ex - lx, ez - lz); PUSH (st == 1 ? TI.f2[sd > 0 ? FLROPE : FLROPE2] : TI.strs[sd > 0 ? 0 : 1], { lx, by + 2.38, lz, dd / 6, std::atan2 (-(ez - lz), ex - lx), 1, st == 1 ? 0 : col, 1, st == 1 ? 0 : (by2 - by) / dd, h1, 0, 1 }); }
                }
                if (ok2)
                {
                    static const int EL[4][2] = { { 0, -1 }, { 1, -1 }, { 0, 2 }, { 0, 3 } };
                    for (const int e : EL[st])
                    {
                        if (e < 0) continue;
                        const int sd = ((zi / 6) % 2 ? 1 : -1) * (e > 1 ? -1 : 1); const bool rope = e % 2 == 1; const D lx = x + sd * hw * cy, lz = z - sd * hw * sy, ex = x2 - sd * hw * std::cos (yw2), ez = z2 + sd * hw * std::sin (yw2), dd = std::hypot (ex - lx, ez - lz);
                        PUSH (rope ? TI.f2[FLROPE] : TI.strs[e ? 1 : 0], { lx, by + 2.38, lz, dd / 6, std::atan2 (-(ez - lz), ex - lx), 1, rope ? 0 : col, 1, rope ? 0 : (by2 - by) / dd, h2, 0, 1 });
                    }
                    LT ({ (x + x2) / 2, (by + by2) / 2 + 1.9, z + 3, 5.5, 3, .6, 0, .15 });
                }
            }
        }
        if (isP (z, 7) && dn > .6)      // village: paved way, small lights at its edge, lamp posts with strings of bulbs between them
        {
            for (int q = 0; q < 7; ++q)
            {
                const D px = x + (ih (zi, q, 881) - .5) * 2.8, pz = z + (ih (zi, q, 882) - .5) * 1.1;
                PUSH (TI.paver[q % 2 ? 0 : 1], { px, height (px, pz) + .025, pz, .27 + ih (zi, q, 883) * .2, ih (zi, q, 884) * 6.28, 1, 0, 0, 0, ih (zi, q, 885), 0, .75 + ih (zi, q, 886) * .4 });
            }
            for (int sd : { -1, 1 })      // lengths of old post-and-rail fence beside the way
            {
                const int zo = zi + (sd > 0 ? 7 : 0), fr = (int) std::floor (zo / 14.0);
                if (zi % 2 == 0 && ih (fr, sd + 2, 1911) < .65 && zo % 14 < 10)
                {
                    const D xa = path (zi) + sd * 2.05, xb = path (zi + 2) + sd * 2.05;
                    if (vilD (xa, zi) > 1.6 && vilD (xb, zi + 2) > 1.6)
                    {
                        const D pa = height (xa, zi), wa = H_wd, pb = height (xb, zi + 2);
                        if (wa > 1.2 && H_wd > 1.2) PUSH (TI.f2[VFENCE], { xa, pa, (D) zi, 1, 200 + (xb - xa) / 2, 1, 0, 0, (pb - pa) / 2, ih (zi, sd + 2, 1912), 0, .8 + ih (zi, sd + 2, 1913) * .3 });
                    }
                }
            }
            const int vs = (int) std::floor (ih ((int) std::floor (zi / 36.0), 3, 1201) * 4) % 4;      // the lights change every 36 m: posts with long strings, short posts with strings, pairs of posts, low lights only
            if (vs == 3) { if (zi % 6 == 0) for (D sd : { -1.0, 1.0 }) { const D lx = x + sd * 1.6, ly = height (lx, z); put (TI.lantern, { lx, ly, z, .13, 0, 1, 0, 1, 0, 0, 0 }); LT ({ lx, ly + .2, z, 1.9, 3, .55, 0, .1 }); } }
            else if (zi % 5 == 0) { const D sd = (zi / 5) % 2 ? 1 : -1, lx = x + sd * 1.6, ly = height (lx, z); put (TI.lantern, { lx, ly, z, .13, 0, 1, 0, 1, 0, 0, 0 }); LT ({ lx, ly + .2, z, 1.9, 3, .55, 0, .1 }); }
            if (vs == 0 && zi % 16 == 0)
            {
                const D sd = (zi / 16) % 2 ? 1 : -1, lx = x + sd * 1.95, ly = height (lx, z);
                PUSH (TI.lamppost, { lx, ly, z, 1, sd > 0 ? 3.14159 : 0, 1, 0, 1, 0, h1, 0, 1 }); LT ({ lx - sd * .65, ly + 2.5, z, 7, 3, .95, 0, .15 });
            }
            if (vs == 2 && zi % 16 == 0) for (D sd : { -1.0, 1.0 }) { const D lx = x + sd * 2, ly = height (lx, z); PUSH (TI.lamppost, { lx, ly, z, 1, sd > 0 ? 3.14159 : 0, 1, 0, 1, 0, h1, 0, 1 }); LT ({ lx - sd * .65, ly + 2.5, z, 7, 3, .95, 0, .15 }); }
            // small tidy plants in a border along both sides of the way, the kind changing every few metres
            for (int q = 0; q < 4; ++q)
            {
                const int sdi = q % 2 ? 1 : -1; const D sd = sdi, px = x + sd * (2.2 + ih (zi, q, 1211) * .45), pz = z + (q >> 1) * .5 + (ih (zi, q, 1212) - .5) * .2; if (vilD (px, pz) < .7) continue;
                const int run = (int) std::floor ((zi + sdi * 3) / 7.0), bk = (int) std::floor (ih (run, sdi + 2, 1213) * 4) % 4; const D a = ih (zi, q, 1214);
                const int ty = bk == 0 ? TI.plants[4] : bk == 1 ? TI.flower : bk == 2 ? TI.plants[0] : TI.grass[1];
                PUSH (ty, { px, height (px, pz) - (bk == 0 ? .03 : 0), pz, bk == 0 ? .32 + a * .16 : bk == 1 ? .5 + a * .2 : bk == 2 ? .34 + a * .12 : .55 + a * .2, ih (zi, q, 1215) * 6.28, 1, ih (run, sdi + 2, 1216), 1, 0, ih (zi, q, 1217), a * .5, .7 + a * .4 });
            }
            // a few larger trees set at chosen spots beside the way, each with a lantern hung from it
            if (zi % 40 == 9)
            {
                const D sd = ih (zi, 1, 1221) < .5 ? -1 : 1, tx = x + sd * (5 + ih (zi, 2, 1221) * 2.5), tz = z + (ih (zi, 3, 1221) - .5) * 4;
                if (vilD (tx, tz) > 3 && ! lmHit (tx, tz, 7.5) && dn > 9)
                {
                    const int kind = ih (zi, 4, 1221) < .7 ? 3 : 4; const D ty = height (tx, tz) - .05;
                    PUSH (TI.t[kind][(int) std::floor (ih (zi, 5, 1221) * 4) % 4], { tx, ty, tz, (1.9 + ih (zi, 6, 1221) * .4) * WQ.th, ih (zi, 7, 1221) * 6.28, 1, (D) kind, 0, 0, ih (zi, 8, 1221), 0, .85 + ih (zi, 9, 1221) * .25 });
                    const D hx = tx - sd * 1.5, hz = tz + (ih (zi, 10, 1221) - .5) * 1.6, hy = height (hx, hz) + 2.5;
                    PUSH (TI.hlamp, { hx, hy, hz, 1.2, ih (zi, 11, 1221) * 6.28, 1, 0, 1, 0, ih (zi, 12, 1221), 0, 1 }); LT ({ hx, hy + .3, hz, 4.8, 3, .65, 0, .2 });
                }
            }
            // a well or a place to sit round a fire every so often beside the way
            if (zi % 20 == 4)
            {
                const D sd = ih (zi, 1, 1931) < .5 ? -1 : 1, wx = x + sd * (4.4 + ih (zi, 2, 1931) * 1.6), wz = z + (ih (zi, 3, 1931) - .5) * 3;
                if (vilD (wx, wz) > 2.6)
                {
                    const D wy = height (wx, wz);
                    if (H_wd > 2.5)
                    {
                        if (ih (zi, 4, 1931) < .45) { PUSH (TI.f2[VWELL], { wx, wy, wz, 1, ih (zi, 5, 1931) * 6.28, 1, 0, 0, 0, h1, 0, .85 + h2 * .25 }); PUSH (TI.lantern, { wx + sd * 1.15, wy, wz + .6, .16, 0, 1, 0, 1, 0, h1, 0, 0 }); LT ({ wx + sd * 1.15, wy + .3, wz + .6, 3, 3, .6, 0, .15 }); }
                        else
                        {
                            PUSH (TI.f2[VFIRE], { wx, wy, wz, 1, h1 * 6.28, 1, 0, 0, 0, h1, 0, .9 }); LT ({ wx, wy + .45, wz, 4.2, 2, .8, 0, .15 });
                            const int n = ih (zi, 6, 1931) < .5 ? 4 : 3;
                            for (int k = 0; k < n; ++k)
                            {
                                const D a = ih (zi, 7, 1931) * 6.28 + k * 6.283 / (n + 1), bx = wx + std::cos (a) * 1.9, bz = wz + std::sin (a) * 1.9;
                                if (k % 2) PUSH (TI.stump, { bx, height (bx, bz) - .03, bz, .55, a, 1, 0, 0, 0, h2, 0, .9 });
                                else PUSH (TI.bench, { bx, height (bx, bz), bz, 1, std::atan2 (-std::cos (a), -std::sin (a)), 1, 0, 1, 0, h1, 0, 1 });
                            }
                        }
                    }
                }
            }
            // shrubs, ferns and tufts fill the ground between the houses
            for (int q = 0; q < 5; ++q)
            {
                const D sd = q % 2 ? 1 : -1, px = x + sd * (3.2 + ih (zi, q, 1941) * 12), pz = z + ih (zi, q, 1942) - .5, vd = vilD (px, pz); if (vd < .9) continue;
                const D py = height (px, pz); if (H_wd < .9) continue;
                const D a = ih (zi, q, 1943), b = ih (zi, q, 1944); const int ty = a < .4 ? 0 : a < .6 ? 1 : a < .8 ? 2 : 3; const D ks = WP.pgeo != 0 ? mix (.55, 1, 1 - sstep (.5, 4, vd)) : 1;
                const int TT[4] = { TI.shrub, TI.fern, TI.grass[1], TI.plants[0] }; const D SS[4] = { .75 + b * .7, .8 + b * .6, .6 + b * .4, .36 + b * .14 };
                PUSH (TT[ty], { px, py, pz, SS[ty] * ks, ih (zi, q, 1945) * 6.28, 1, 0, ty > 1 ? 1.0 : 0.0, 0, ih (zi, q, 1946), b * .7, .7 + b * .4 });
            }
        }
        if (const GardT gt = dn > .6 ? gardT (z) : GardT(); gt.ok)      // gardens: terraces, each one kind of garden with its own beds, a flight of timber steps and planted walls between them
        {
            const int ui = (int) std::floor (gt.u), gk = gkind (gt), key = gt.key; const bool fl = gt.k < gt.kmax, flat = gt.u < gt.fl - .3;
            const int tCush = TI.plants[4], tHosta = TI.plants[0], tFox = TI.plants[1], tFid = TI.plants[7], tBig = TI.plants[8], tSap = TI.plants[6];
            auto F = [&] (int ty, D px, D pz, D sc, D hue, D gl, D sdh, D tint) { const D hh = height (px, pz); if (H_wd < .5 || std::abs (px - path (pz)) < 1.45) return; if (ty == TI.flower) { ty = TI.gclump[sdh < .5 ? 0 : 1]; sc *= 1.7; } PUSH (ty, { px, hh - (ty == tCush ? .03 : 0), pz, sc, sdh * 6.28, 1, hue, gl, 0, sdh, 0, tint }); };
            struct AR { bool ok; D xa, ga, ya, hv; };
            auto ARCH = [&] (D za, int q) -> AR
            {
                const D xa = path (za), ga = height (xa, za), ya = std::atan2 (path (za + .5) - path (za - .5), 1), hv = ih (key, q, 1341); if (H_wd < .5) return { false, 0, 0, 0, 0 };
                PUSH (TI.garch, { xa, ga, za, 1, ya, 1, 0, 1, 0, hv, 0, 1 });
                PUSH (TI.gvine[hv < .5 ? 0 : 1], { xa, ga, za, 1, ya + (ih (key, q, 1342) < .5 ? 0 : 3.14159), 1, ih (key, 5, 1343) + (hv - .5) * .1, .2, 0, hv, 0, .75 + hv * .4 });
                return { true, xa, ga, ya, hv };
            };
            // the edge of the gravel: brick, a low box hedge, or clipped cushions
            if (! (fl && gt.u >= gt.fl))
            {
                const int es = gk == 2 || gk == 3 ? 1 : gk == 1 || gk == 6 ? 2 : 0;
                for (int sdi : { -1, 1 })
                {
                    const D sd = sdi, px = x + sd * (es == 1 ? 1.45 : 1.31), hh = height (px, z); if (H_wd < .5) continue;
                    if (es == 0) PUSH (TI.kerb, { px, hh, z, 1, yw + 1.5708, 1, 0, 0, 0, h1, 0, .8 + h2 * .3 });
                    else if (es == 1) PUSH (TI.hedge, { px, hh - .02, z, 1, yw + 1.5708, 1, 0, 0, 0, ih (zi, sdi + 2, 1303), 0, .8 + h2 * .3 });
                    else for (int q = 0; q < 2; ++q) PUSH (tCush, { px + (ih (zi, q + sdi * 3, 1304) - .5) * .1, hh - .03, z + q * .5, .3 + ih (zi, q + sdi * 3, 1305) * .08, ih (zi, q, 1306) * 6.28, 1, 0, 1, 0, ih (zi, q + sdi * 3, 1306), 0, .8 });
                }
            }
            // little solar lamps in the ground beside the path
            if (ih (zi, 1, 1421) < .7)
            {
                const D sd = zi % 2 ? 1 : -1, pz = z + (ih (zi, 2, 1421) - .5) * .6, px = path (pz) + sd * (1.6 + ih (zi, 3, 1421) * .12), hh = height (px, pz);
                if (H_wd > .5) { PUSH (TI.solar, { px, hh, pz, .85 + ih (zi, 4, 1421) * .3, 0, 1, 0, 1, 0, ih (zi, 5, 1421), 0, 1 }); LT ({ px, hh + .3, pz, 1.5, 3, .42, 0, .04 }); }
            }
            if (ui == 0 && key % 2 == 0) { const D sd = gt.k % 4 ? 1 : -1, lx = x + sd * 1.9, ly = height (lx, z); PUSH (TI.lamppost, { lx, ly, z, 1, sd > 0 ? 3.14159 : 0, 1, 0, 1, 0, h1, 0, 1 }); LT ({ lx - sd * .65, ly + 2.5, z, 6, 3, .8, 0, .15 }); }
            // archways over the path where a terrace begins and at the head of its steps
            if (ui == 0 && gk != 3)
            {
                if (ih (key, 5, 1345) < .8) { const AR a = ARCH (gt.z0 + .7, 11); if (a.ok) LT ({ a.xa, a.ga + 2.3, gt.z0 + .7, 4.2, 3, .45, 0, .15 }); }
                if (fl && ih (key, 6, 1345) < .6) { const AR a = ARCH (gt.z0 + gt.fl - .45, 12); if (a.ok) LT ({ a.xa, a.ga + 2.3, gt.z0 + gt.fl - .45, 4.2, 3, .45, 0, .15 }); }
            }
            // the flight of steps, and beside it the timber walls with a planted strip above each
            if (fl && ui == (int) GTL - 1)
            {
                const D zt = gt.z0 + gt.fl - .1, y0 = height (path (zt), zt);
                for (int q = 0; q < gt.n; ++q) { const D zc = gt.z0 + gt.fl + (q + .5) * GSR, xc = path (zc); PUSH (TI.gstep, { xc, height (xc, zc) + GSH * .5 + .015, zc, 1, std::atan2 (path (zc + .5) - path (zc - .5), 1), 1, 0, 0, 0, ih (key, q, 1380), 0, .8 + ih (key, q, 1381) * .3 }); }
                for (int sdi : { -1, 1 }) for (int e : { 0, 1 }) { const D tz = gt.z0 + (e ? GTL + .25 : gt.fl - .3), tx = path (tz) + sdi * 1.9; const int n = sdi + e * 4; PUSH (TI.topi[ih (key, n, 1382) < .5 ? 1 : 0], { tx, height (tx, tz) - .02, tz, .8 + ih (key, n, 1383) * .3, 0, 1, 0, 0, 0, ih (key, n, 1384), 0, .9 }); }
                for (int j = 0; j < gt.T; ++j)
                {
                    const D uj = gtierU (gt, j), zc = gt.z0 + uj + .18, zt2 = gt.z0 + uj - .35, xc = path (zc), z1 = gt.z0 + (j ? gtierU (gt, j - 1) + .35 : gt.fl - .8), zw = std::max (.2, zt2 + .1 - z1);
                    for (int sdi : { -1, 1 }) for (int m = 0; m < 12; ++m)
                    {
                        const D sd = sdi, px = xc + sd * (1.85 + m), yt = height (px, zt2); if (H_wd < .5) continue;
                        PUSH (TI.gwall, { px, yt + .05, zc, 1, sd > 0 ? 0 : 3.14159, 1, 0, 0, 0, ih (key, m + sdi * 20 + j * 50, 1385), 0, .75 + ih (key, m + sdi * 20 + j * 50, 1386) * .35 });
                        const D ck = ih (key, m / 2 + sdi * 9 + j * 30, 1387), ch = ih (key, m / 2 + sdi * 9 + j * 30, 1388);
                        for (int q = 0; q < 5; ++q)
                        {
                            const int n = m * 5 + q + sdi * 70 + j * 150; const D a = ih (key, n, 1389), qx = px + (ih (key, n, 1390) - .5), qz = z1 + ih (key, n, 1391) * zw;
                            F (ck < .3 ? TI.flower : ck < .45 ? tHosta : ck < .6 ? TI.grass[2] : ck < .75 ? tCush : ck < .88 ? tFox : TI.fern, qx, qz, ck < .3 ? .5 + a * .25 : ck < .45 ? .5 + a * .2 : ck < .6 ? .7 + a * .3 : ck < .75 ? .35 + a * .2 : ck < .88 ? .8 + a * .3 : .7 + a * .3, ch, .3, a, .75 + a * .4);
                        }
                    }
                }
            }
            // the beds of this terrace, each planted when the walk reaches its row
            for (const GBed& b : gbeds (gt))
            {
                if ((int) std::floor (b.z - gt.z0) != ui) continue;
                const D bx = path (b.z) + b.off, sg = b.off > 0 ? 1 : -1, ar = 3.14159 * b.rx * b.rz; const int bk = key * 8 + b.id, n = std::min (280, (int) std::floor (ar * (b.st == 4 ? 5 : b.st == 9 ? 1.2 : 14)));
                for (int q = 0; q < n; ++q)
                {
                    const D a = ih (bk, q, 1371) * 6.2832, rr2 = std::sqrt (ih (bk, q, 1372)) * .92, px = bx + std::cos (a) * rr2 * b.rx, pz = b.z + std::sin (a) * rr2 * b.rz, tall = b.sq ? sat (.5 + (px - bx) * sg / (2 * b.rx)) : 1 - rr2;
                    const int cl = (int) std::floor (a * .8) + (int) std::floor (rr2 * 2.5) * 7; const D ch = ih (bk, cl, 1373), ck = ih (bk, cl, 1374), v = ih (bk, q, 1375); int ty; D sc, hue = ch;
                    if (b.st == 0)
                    {
                        if (tall < .3) { ty = ck < .4 ? tCush : TI.flower; sc = ck < .4 ? .3 + v * .15 : .45 + v * .2; }
                        else if (tall < .65) { ty = ck < .3 ? tHosta : ck < .75 ? TI.flower : TI.grass[1]; sc = ck < .3 ? .5 + v * .2 : ck < .75 ? .65 + v * .25 : .9 + v * .3; }
                        else { ty = ck < .35 ? tFox : ck < .6 ? TI.grass[3] : ck < .8 ? tFid : tBig; sc = ck < .35 ? .85 + v * .4 : ck < .6 ? .8 + v * .3 : .9 + v * .2; }
                    }
                    else if (b.st == 1) { ty = TI.flower; sc = .5 + tall * .3 + v * .12; hue = b.hue + (ck < .3 ? .5 : 0) + (v - .5) * .05; }
                    else if (b.st == 2) { ty = tall < .4 ? tHosta : tall < .7 ? (ck < .5 ? TI.fern : tFid) : tBig; sc = tall < .4 ? .5 + v * .25 : .75 + v * .35; }
                    else if (b.st == 3) { ty = ck < .55 ? (ck < .3 ? TI.grass[2] : TI.grass[4]) : ck < .82 ? tCush : TI.flower; sc = ck < .55 ? .7 + tall * .5 + v * .3 : ck < .82 ? .5 + v * .45 : .55 + v * .2; }
                    else if (b.st == 4) { if (tall > .55) continue; ty = ck < .35 ? tHosta : ck < .6 ? TI.fern : ck < .8 ? TI.grass[3] : TI.flower; sc = ck < .35 ? .55 + v * .25 : ck < .6 ? .8 + v * .3 : ck < .8 ? .8 + v * .3 : .6 + v * .2; }
                    else { ty = ck < .5 ? tCush : TI.grass[2]; sc = ck < .5 ? .7 + v * 1.1 : .7 + v * .3; }
                    F (ty, px, pz, sc, hue, ty == TI.flower || ty == tFox ? .3 : 0, v, .72 + v * .4);
                }
                // accents set on purpose: clipped balls and cones, flowering shrubs, a rock or two
                const int na = b.st == 4 ? 5 : b.st == 9 ? 4 : b.sq ? 3 : b.st == 1 || b.st == 3 ? 1 : ih (bk, 1, 1376) < .5 ? 1 : 0;
                for (int q = 0; q < na; ++q)
                {
                    const D ax = b.sq ? bx + sg * b.rx * (b.st == 4 ? .25 + ih (bk, q, 1377) * .5 : .45) : bx + (na > 1 ? (ih (bk, q, 1377) - .5) * b.rx : 0), az = b.sq || na > 1 ? b.z + ((q + .5) / na - .5) * 1.7 * b.rz + (ih (bk, q, 1378) - .5) * .4 : b.z, ak = ih (bk, q, 1379), hh = height (ax, az); if (H_wd < .5) continue;
                    if (b.st == 4) PUSH (TI.rhod[ak < .5 ? 0 : 1], { ax, hh - .03, az, .85 + ih (bk, q, 1392) * .75, ak * 6.28, 1, b.hue + (ih (bk, q, 1393) < .3 ? .45 : 0), .25, 0, ak, 0, .8 + ak * .3 });
                    else if (b.st == 9)
                    {
                        PUSH (TI.rock[ak < .5 ? 0 : 1], { ax, hh + .1, az, .45 + ih (bk, q, 1392) * .5, ak * 6.28, 1, 0, 0, 0, ak, 0, .8 + ak * .3 });
                        if (q == 0) { PUSH (tSap, { ax + 1.1, height (ax + 1.1, az + .8), az + .8, 2.3, ak * 6.28, 1, 0, 0, 0, ak, 0, 1 }); put (TI.lantern, { ax - 1.3, height (ax - 1.3, az - .6), az - .6, .24, 0, 1, 0, 1, 0, 0, 0 }); LT ({ ax - 1.3, hh + .3, az - .6, 2.6, 3, .55, 0, .12 }); }
                    }
                    else PUSH (ak < .4 ? TI.topi[0] : ak < .7 ? TI.topi[1] : ak < .85 ? TI.topi[2] : TI.rhod[ak < .93 ? 0 : 1], { ax, hh - .02, az, ak < .85 ? .75 + ih (bk, q, 1392) * .5 : .6 + ih (bk, q, 1392) * .3, ak * 6.28, 1, b.hue, .25, 0, ak, 0, .9 });
                }
                // the edge of the bed: small stones, clipped cushions, or none
                if (b.ed < 2 && b.st != 9)
                {
                    const int ne = (int) std::ceil (6.2832 * std::sqrt ((b.rx * b.rx + b.rz * b.rz) / 2) / (b.ed ? .42 : .3));
                    for (int q = 0; q < ne; ++q)
                    {
                        const D a = (D) q / ne * 6.2832, ca = std::cos (a), sa = std::sin (a), ex = b.sq ? (ca < 0 ? -1 : 1) * std::sqrt (std::abs (ca)) : ca, ez = b.sq ? (sa < 0 ? -1 : 1) * std::sqrt (std::abs (sa)) : sa;
                        const D px = bx + ex * b.rx * 1.03, pz = b.z + ez * b.rz * 1.03, hh = height (px, pz), v = ih (bk, q, 1394); if (H_wd < .5 || std::abs (px - path (pz)) < 1.42) continue;
                        if (b.ed == 0) PUSH (TI.stone, { px, hh + .05 + v * .02, pz, .11 + v * .06, v * 6.28, .9 + v * .3, 0, 0, 0, 0, 0, .85 + v * .4 });
                        else PUSH (tCush, { px, hh - .03, pz, .24 + v * .07, v * 6.28, 1, 0, 1, 0, v, 0, .8 });
                    }
                }
                if (b.st == 2 && ih (bk, 2, 1395) < .6)      // only very small glowing mushrooms, in a bed of leaves
                {
                    const D mh = ih (bk, 3, 1395), mx = bx + b.rx * .4, mz = b.z - b.rz * .3;
                    for (int q = 0; q < 5; ++q) { const D px = mx + (ih (bk, q, 1396) - .5) * .5, pz = mz + (ih (bk, q, 1397) - .5) * .5; PUSH (TI.m[capK (ih (bk, 4, 1395))], { px, height (px, pz), pz, .07 + ih (bk, q, 1398) * .06, ih (bk, q, 1399) * 6.28, 1, mh, .7, 0, ih (bk, q, 1400), .3, .5 }); }
                    LT ({ mx, height (mx, mz) + .12, mz, 1.1, mh, .3, .3, .03 });
                }
            }
            // what each kind adds beyond its beds
            if (gk == 1 && flat) for (int sdi : { -1, 1 }) for (int b = 0; b < 3; ++b) for (int q = 0; q < 4; ++q)      // ribbons of one colour each
            {
                const int n = q + b * 4 + sdi * 20; const D sd = sdi, o = 2.4 + b * 1.5 + .6 * std::sin (z * .3 + b * 1.7 + sd + key), px = x + sd * (o + (ih (zi, n, 1311) - .5) * .5), pz = z + (q + ih (zi, n, 1312)) / 4;
                F (TI.flower, px, pz, .55 + ih (zi, n, 1313) * .25, ih (key, b + sdi * 5, 1302), .3, ih (zi, n, 1314), .8);
            }
            if (gk == 2)
            {
                if (flat && ui % 2 == 1) for (int sdi : { -1, 1 }) { const D px = x + sdi * 2.3; PUSH (TI.topi[ih (key, 3, 1331) < .5 ? 0 : 1], { px, height (px, z) - .02, z, .85, 0, 1, 0, 0, 0, ih (zi, sdi + 2, 1332), 0, .9 }); }
                if (ui == 2) { const D sd = gt.k % 2 ? -1 : 1, bx = x + sd * 2.1; PUSH (TI.bench, { bx, height (bx, z), z, 1, yw + (sd > 0 ? -1.5708 : 1.5708), 1, 0, 0, 0, h1, 0, 1 }); }
            }
            if (gk == 3 && ui + .6 < gt.fl)      // a tunnel of arches under leaves and roses, vines strung from one to the next
            {
                const D za = gt.z0 + ui + .6; const AR a = ARCH (za, ui);
                if (a.ok)
                {
                    if (ui + 1.6 < gt.fl) PUSH (TI.gvspan[a.hv < .5 ? 1 : 0], { a.xa, a.ga, za, 1, a.ya, 1, ih (key, 5, 1343), .2, 0, a.hv, 0, .75 + a.hv * .4 });
                    if (ui % 3 == 0) LT ({ a.xa, a.ga + 2.3, za, 4.2, 3, .45, 0, .15 });
                }
            }
            if (gk == 4)
            {
                if (ui == 1 || ui == 4)
                {
                    const D sd = ui == 1 ? 1 : -1, lx = x + sd * 1.9, ly = height (lx, z); PUSH (TI.bpost, { lx, ly, z, 1, 0, 1, 0, 0, 0, h1, 0, .9 });
                    if (ui == 1) { const D z2 = z + 3, ex = path (z2) - sd * 1.9, ey = height (ex, z2), dd = std::hypot (ex - lx, z2 - z); PUSH (TI.strs[0], { lx, ly + 2.38, z, dd / 6, std::atan2 (-(z2 - z), ex - lx), 1, .8, 1, (ey - ly) / dd, h1, 0, 1 }); LT ({ (lx + ex) / 2, (ly + ey) / 2 + 1.9, z + 1.5, 4.5, 3, .45, 0, .15 }); }
                }
                if (ui == 2)
                {
                    const GBed& b = gbeds (gt)[0]; const D tx = path (b.z) + b.off, tz = b.z; const int kind = ih (key, 4, 1351) < .6 ? 3 : 4;
                    PUSH (TI.t[kind][(int) std::floor (ih (key, 5, 1351) * 4) % 4], { tx, height (tx, tz) - .05, tz, (1.1 + ih (key, 6, 1351) * .3) * WQ.th, ih (key, 7, 1351) * 6.28, 1, (D) kind, 0, 0, ih (key, 8, 1351), 0, .9 });
                    const D sd = b.off > 0 ? -1 : 1, bx = x + sd * 2.1; PUSH (TI.bench, { bx, height (bx, z), z, 1, yw + (sd > 0 ? -1.5708 : 1.5708), 1, 0, 0, 0, h1, 0, 1 });
                }
            }
            if (gk == 7 && ui == 2) { const D sd = gt.k % 2 ? -1 : 1, bx = x + sd * 2.1; PUSH (TI.bench, { bx, height (bx, z), z, 1, yw + (sd > 0 ? -1.5708 : 1.5708), 1, 0, 0, 0, h1, 0, 1 }); }
        }
        if (isP (z, 14))   // light festival: sections of 12 m, each one display in its own colours; rows of small lights and a rope rail along the path; placed trees lit from the ground
        {
            const D cy = std::cos (yw), sy = std::sin (yw), th = WQ.th; const int sk = (int) std::floor (zi / 12.0), u = zi - sk * 12, kd0 = fkind (sk), kd = drC (path (z), z) || isC (path (z), z) || twC (path (z), z) || (skyZ (z) && (kd0 == 8 || sk % 2)) ? -1 : kd0; const D fs = ih (sk, 4, 1530) < .5 ? -1 : 1;
            auto O = [&] (D sd, D d, D dz = 0) { const D zz = z + dz; return std::array<D, 2> { path (zz) + sd * d * cy, zz - sd * d * sy }; };
            auto FL = [&] (D px, D py, D pz, D r, D h, D g) { LT ({ px, py, pz, r, h < 0 ? 3.0 : 8 + std::fmod (std::fmod (h, 1.0) + 1, 1.0) * .999, g, 0, .2 }); };
            auto LU = [&] (D px, D py, D pz, D r, D h, D g) { LT ({ px, py, pz, r, 11 + std::fmod (std::fmod (h, 1.0) + 1, 1.0) * .999, g, 0, .2 }); };
            auto TREE = [&] (D px, D pz, int kind, D sc, int n) -> D { const D ty = height (px, pz); if (H_wd < 1.2 || lmHit (px, pz, 7.5)) return -1e9; const D wd0 = H_wd, rb = .42 * sc * th; D lo = ty; lo = std::min (lo, height (px + rb, pz)); lo = std::min (lo, height (px - rb, pz)); lo = std::min (lo, height (px, pz + rb)); lo = std::min (lo, height (px, pz - rb)); H_wd = wd0; PUSH (kind >= 7 ? TI.f2[FLT0 + (int) std::floor (ih (zi, n, 1511) * 3) % 3] : TI.t[kind][(int) std::floor (ih (zi, n, 1511) * 4) % 4], { px, lo - .05, pz, sc * th, ih (zi, n, 1512) * 6.28, 1, (D) (kind >= 7 ? 3 : kind), 0, 0, ih (zi, n, 1513), 0, .85 + ih (zi, n, 1514) * .25 }); return ty; };
            auto PH = [&] (D h0) { const D q = std::fmod (std::fmod (h0, 1.0) + 1, 1.0); if (ih (zi, 7, 1880) > .8) return q; D bh = 0, bd = 9; for (const D p : { 0.0, .15, .333, .66, 1.0 }) { const D d = std::abs (q - p); if (d < bd) { bd = d; bh = p >= 1 ? 0 : p; } } return bh; };
            auto FD = [] (D d, D sc, bool fern) { return sc < 1.1 ? std::max (d, 1.2 + 3.2 * sc * (fern ? .7 : 1)) : d; };   // short palms and tree ferns stand back, so no frond crosses the path at eye height
            auto UP = [&] (D px, D pz, D ty, D h0, D sd) { const D h = PH (h0); const D sx = px - sd * .9 * cy, sz = pz + sd * .9 * sy; PUSH (TI.fspot, { sx, height (sx, sz), sz, 1, 0, 1, h, 1, 0, 0, 0, 0 }); LU (sx, ty + .35, sz, 22, h, 2.6); };
            if (dn > .6 && fpn (z) > .99 && ! twC (x, z)) { const D sd = zi % 2 ? 1 : -1; const auto q = O (sd, 1.36 * fpn (z)); const D hh = height (q[0], q[1]); if (H_wd > .4) { PUSH (TI.fstake, { q[0], hh, q[1], 1, 0, 1, fhue (sk, 0), 1, 0, h1, 0, 0 }); if ((zi >> 1) % 2 == 0) FL (q[0], hh + .45, q[1], 3.4, fhue (sk, 0), .24); } }
            if (zi % 3 == 0 && dn > 1.2 && fpn (z) > .99 && fpn (z + 3) > .99 && ! twC (x, z))
            {
                const D rs = ih (sk, 3, 1505) < .5 ? -1 : 1; const auto a = O (rs, 1.62); const D z2 = z + 3, yw2 = std::atan2 (path (z2 + .5) - path (z2 - .5), 1), bx = path (z2) + rs * 1.62 * std::cos (yw2), bz = z2 - rs * 1.62 * std::sin (yw2), ha = height (a[0], a[1]), wa = H_wd, hb = height (bx, bz), dd = std::hypot (bx - a[0], bz - a[1]);
                if (wa > .5 && H_wd > .5) PUSH (TI.frope, { a[0], ha, a[1], dd / 3, std::atan2 (bx - a[0], bz - a[1]), 1, 0, 0, (hb - ha) / dd, h1, 0, .8 + h2 * .3 });
            }
            {   // some stretches are paved with stone, some have flagstones set in the gravel, the rest are plain gravel
                const int sf = (int) std::floor (ih (std::floor (sk / 2.0), 2, 1690) * 3) % 3;
                if (sf && dn > 1.8 && ! twC (x, z)) for (int q = 0; q < (sf == 1 ? 9 : 3); ++q) { const D px = x + (ih (zi, q, 1691) - .5) * (sf == 1 ? 2 : 1.5) * fpn (z), pz = z + (ih (zi, q, 1692) - .5) * 1.1; PUSH (TI.paver[q % 2 ? 0 : 1], { px, height (px, pz) + .025, pz, (sf == 1 ? .24 : .34) + ih (zi, q, 1693) * .2, ih (zi, q, 1694) * 6.28, 1, 0, 0, 0, ih (zi, q, 1695), 0, .75 + ih (zi, q, 1696) * .4 }); }
            }
            if (u == 0 && dn > 1.2 && ih (sk, 7, 1670) < .55 && ! skyZ (z) && kd >= 0)   // pictures drawn in light, all along the way
            {
                const D sd = ih (zi, 1, 1670) < .5 ? -1 : 1; const auto o = O (sd, 3.6 + ih (zi, 2, 1670) * 2.4); const D hh = height (o[0], o[1]);
                if (H_wd > .6) { const int k = (int) std::floor (ih (zi, 3, 1670) * 7) % 7; const bool th2 = ih (zi, 4, 1670) < .5 || fimmK (sk); const D h = th2 ? fhue (sk, 0) : ih (zi, 5, 1670), sc = 1.9 + ih (zi, 6, 1670) * .9; PUSH (k < 3 ? TI.fpic[k] : TI.f2[FPIC3 + k - 3], { o[0], hh, o[1], sc, yw + 3.14159 + sd * .6, 1, h, 1, 0, h1, 0, th2 ? .2 : .8 }); FL (o[0] - sd * 1.2 * cy, hh + 1.5 * sc, o[1] + sd * 1.2 * sy, 6.5, h, .6); }
            }
            {   // tree boardwalks: boards hung among very tall, slim trees, platforms round some trunks, woven lanterns and a few washes of colour
                const int sT = ftwAt ((int) std::floor ((D) zi / SEG));
                if (sT >= 0)
                {
                    const int zl = zi - sT * SEG; const D dk = ftwY (z), ps = (zl >> 4) % 2 ? 1 : -1; const bool pl = zl % 16 == 8 && dk > -1e8 && dk - g > 2.2; const D cw = ftwCw (z); const auto CH = [&] (D sd_, D d_) { static const D FLHc[6] = { 0, .333, .66, .15, 0, .66 }; return FLHc[(int) std::floor (ih ((int) std::floor ((D) zi / 14) * 2 + (sd_ > 0 ? 1 : 0), (int) std::floor (d_ / 22), 2310) * 6) % 6]; };
                    if (zi % 2 == 0)
                    {
                        const D xa = path (zi), xb = path (zi + 2), pa = ftwY (zi), pb = ftwY (zi + 2);
                        if (pa > -1e8 && pb > -1e8 && (pa > height (xa, zi) - .1 || pb > height (xb, zi + 2) - .1)) { PUSH (TI.f2[FTWDECK], { xa, pa, (D) zi, 1, 200 + (xb - xa) / 2, 1, 0, 0, (pb - pa) / 2, h1, 0, .8 + h2 * .25 }); if (zi % 4 == 0) LT ({ x, pa + .5, z + .5, 4.2, 3, .3 * (1 - .85 * cw), 0, .2 }); }
                    }
                    if (pl)
                    {
                        const auto o = O (ps, 1.8); const D ty = height (o[0], o[1]);
                        PUSH (TI.f2[FTW0 + (zl >> 4) % 4], { o[0], ty - .1, o[1], 1.2, ih (zi, 6, 2302) * 6.28, 1, 9, 0, 0, 0, 0, .9 }); PUSH (TI.f2[FTWPLAT], { o[0], dk - .03, o[1], 1, yw + (ps > 0 ? 0 : 3.14159), 1, 0, 0, 0, h1, 0, .85 }); LT ({ o[0] + ps * .75 * cy, dk - 1.6, o[1] - ps * .75 * sy, 16, cw > .5 ? 11 + CH (ps, 2) * .999 : 11.08, 3.4, 0, .1 });
                    }
                    for (int j = 0; j < 4; ++j)
                    {
                        const int zq = j < 3 ? zi * 3 + j : 3000000 + zi; const D sd = (zi + j) % 2 ? 1 : -1, hd = ih (zq, 2, 2301), d = j == 0 ? 2.6 + hd * hd * 18 : j == 1 ? 8 + hd * 30 : j == 2 ? 20 + hd * 46 : 32 + hd * 36; const bool nearP = std::abs ((zl % 16) - 8) <= 3 && sd == ps && d < 4.8;
                        if (ih (zq, 1, 2301) < (zl < 6 || zl > 3 * SEG - 6 ? .4 : .82 + .14 * cw) && ! nearP)
                        {
                            const D dz = (ih (zq, 3, 2301) - .5) * 1.4; const auto o = O (sd, d, dz); const D ty = height (o[0], o[1]);
                            if (H_wd > 1.2 && ! lmHit (o[0], o[1], 3))
                            {
                                const D hk = ih (zq, 4, 2301);
                                const int tk = j >= 2 || d > 16 ? 8 + (int) std::floor (hk * 2) % 2 : d < 7.5 ? (int) std::floor (hk * 4) % 4 : (int) std::floor (hk * 8) % 8; const D tsc = .8 + ih (zq, 5, 2301) * .5, tyw = ih (zq, 6, 2301) * 6.28;
                                PUSH (TI.f2[FTW0 + tk], { o[0], ty - .1, o[1], tsc, tyw, 1 - .3 * cw, 9, 0, 0, ih (zq, 7, 2301), 0, .8 + ih (zq, 8, 2301) * .35 });
                                if (WP.pgeo && d < 34 && ih (zq, 15, 2301) < .5) PUSH (TI.f2[FTWI0 + tk], { o[0], ty - .1, o[1], tsc, tyw, 1 - .3 * cw, 0, 0, 0, ih (zq, 7, 2301), 0, .8 + ih (zq, 8, 2301) * .35 });   // plain ivy up half the trunks
                                const D hl = ih (zq, 9, 2301), ref = dk > -1e8 ? std::max (dk, ty) : ty;
                                if (cw > .5) { if (d < 20 || hl > .7) { const D hu = CH (sd, d), sx = o[0] - sd * .8 * cy, sz = o[1] + sd * .8 * sy; if (d < 18) PUSH (TI.fspot, { sx, height (sx, sz), sz, 1, 0, 1, hu, 1, 0, 0, 0, 0 }); LT ({ sx, ty + .35, sz, 20, 11 + hu * .999, .7, 0, .1 }); if (d < 26 && ih (zq, 16, 2301) < .6) LT ({ sx, ty + 10 + ih (zq, 14, 2301) * 8, sz, 18, 11 + hu * .999, .8, 0, .1 }); } }   // the colour part: every tree has its own cone lamp at its foot, in the trail's lamp colours, the same colour for a whole cluster of trees
                                else if (j < 2 && d > 5 && (d < 10 ? hl < .5 : hl < .2)) { const D ls = .8 + ih (zq, 11, 2301) * .4, ly = d < 9 ? ref + 3.9 + ih (zq, 10, 2301) * 2.2 : ty + 6 + ih (zq, 10, 2301) * 6; const auto q = O (sd, d - 1.25 * ls, dz); PUSH (TI.f2[FTWLANT], { o[0], ly, o[1], ls, yw + (sd > 0 ? 3.14159 : 0), 1, .095, .6, 0, h1, 0, 0 }); LT ({ q[0], ly - 1.9 * ls, q[1], 11, 3, .9, 0, .2 }); }
                                else if (d > 6 && d < 44 && hl > .7) { static const D HU[6] = { .36, .62, .36, .6, .48, .8 }; const D hu = ih (zq, 12, 2301) < .72 ? .085 + ih (zq, 13, 2301) * .03 : HU[(int) std::floor (ih (zq, 13, 2301) * 6) % 6], sx = o[0] - sd * .9 * cy, sz = o[1] + sd * .9 * sy; if (hl < .77) { PUSH (TI.fspot, { sx, height (sx, sz), sz, 1, 0, 1, hu, 1, 0, 0, 0, 0 }); LT ({ sx, ty + .35, sz, 34, 11 + hu * .999, 4.6, 0, .1 }); } else LT ({ sx, ty + 10 + ih (zq, 14, 2301) * 9, sz, 24, 11 + hu * .999, 2.5, 0, .1 }); }   // lamps stand well back from the walk: strong narrow ones at the foot that reach high up the trunk, and ones mounted up the trunk for the high leaves; most warm, some coloured
                            }
                        }
                    }
                }
            }
            {   // on the islands walk, two lengths of the boardwalk pass through tunnels of light: an A-frame of tubes, then rings that change colour along the way
                const int s0 = fisAt ((int) std::floor ((D) zi / SEG));
                if (s0 >= 0 && zi % 2 == 0)
                {
                    const D zl2 = zi - s0 * SEG; const bool tk = ih (s0, 3, 2270) < .5, tA = tk && zl2 >= 24 && zl2 < 36, tB = ! tk && zl2 >= 72 && zl2 < 86;
                    if (tA || tB)
                    {
                        const Water& wI = *waterSeg (s0); auto PY = [&] (D q) { return std::max (height (path (q), q) + .06, wI.wl + .12); };
                        static const D RG[8] = { .6, .52, .42, .33, .12, .06, .95, .9 }; const D xa = path (zi), xb = path (zi + 2), pa = PY (zi), pb = PY (zi + 2), hu = tA ? .76 + .1 * std::sin (zl2 * .8) : RG[std::min (7, (int) std::floor ((zl2 - 72) / 14 * 8))];
                        PUSH (TI.f2[tA ? FTUN3 : FTUN0], { xa, pa, (D) zi, 1, 200 + (xb - xa) / 2, 1, hu, 1, (pb - pa) / 2, h1, 0, tA ? .1 : .02 }); FL ((xa + xb) / 2, pa + 1.3, zi + 1, 5, hu, .6);
                    }
                }
            }
            if (dn > 1.2 && ! skyZ (z) && kd >= 0 && kd != 14)   // more pictures in light, in deep red, green and blue, also further back among the trees
                for (const int g : { 0, 1, 2 })
                {
                    static const int GU[3] = { 5, 3, 9 }; static const D GC[3] = { .75, .4, .4 }; static const D PR3[3] = { 0, .333, .66 };
                    if (u != GU[g] || ih (sk, g, 1885) >= GC[g]) continue;
                    const D sd = g == 0 ? (ih (sk, 7, 1670) < .55 && ih (sk * 12, 1, 1670) >= .5 ? -1 : 1) : ih (sk, g, 1886) < .5 ? -1 : 1; const auto o = O (sd, g == 0 ? 3.4 + ih (sk, g, 1887) * 2.6 : 6.5 + ih (sk, g, 1887) * 4.5); const D hh = height (o[0], o[1]);
                    if (H_wd < .6 || lmHit (o[0], o[1], 3)) continue;
                    const int k = (int) std::floor (ih (sk, g, 1888) * 7) % 7, pr = (int) std::floor (ih (sk, g, 1889) * 3) % 3; const bool multi = ih (sk, g, 1890) < .35; const D sc = (g == 0 ? 1.9 : 2.4) + ih (sk, g, 1891) * 1.1;
                    PUSH (k < 3 ? TI.fpic[k] : TI.f2[FPIC3 + k - 3], { o[0], hh, o[1], sc, yw + 3.14159 + sd * (.5 + ih (sk, g, 1892) * .5), 1, pr / 3.0, 1, 0, h1, 0, multi ? -2.0 : -1.0 }); FL (o[0] - sd * 1.2 * cy, hh + 1.5 * sc, o[1] + sd * 1.2 * sy, 6.5, PR3[pr], .5);
                }
            if ((u == 2 || u == 8) && kd >= 0 && kd != 2 && kd != 7 && kd < 8) { const D sd = ((zi / 6) % 2 ? 1 : -1) * (ih (zi, 1, 1520) < .25 ? -1 : 1); const auto q = O (sd, 5.8 + ih (zi, 2, 1520) * 2.6); const D ty = TREE (q[0], q[1], 7, (1.2 + ih (zi, 4, 1520) * .4) * .8, 5); if (ty > -1e8) { UP (q[0], q[1], ty, fhue (sk, u == 2 ? 0 : 1), sd); if (ih (zi, 6, 1520) < .4) { const D bs = (1.2 + ih (zi, 4, 1520) * .4) * th; PUSH (TI.f2[FBIRD], { q[0], ty + 2.5, q[1] - .8 * bs, 1.3, yw + 3.14159, 1, fhue (sk, u == 2 ? 1 : 0), 1, 0, h1, 0, .5 }); FL (q[0], ty + 2.5, q[1] - .8 * bs - .5, 3, fhue (sk, u == 2 ? 1 : 0), .6); } } }
            if (zi % 8 == 4 && flfW (z) < .5) for (const D sd : { -1.0, 1.0 }) { const auto q = O (sd, 11 + ih (zi, sd + 2, 1525) * 4); const D hh = height (q[0], q[1]); if (H_wd > 0) FL (q[0], hh + 4.5, q[1], 10, fhue (sk, (zi >> 3) + (sd > 0 ? 1 : 0)), .5); }   // a wash of colour on the forest further back
            if (u == 6 && kd == 12)   // a great wide tree wound with warm lights, tubes of light and lanterns hanging from its boughs
            {
                const auto o = O (fs, 7.5); const D ty = TREE (o[0], o[1], 4, 2.1, 61);
                if (ty > -1e8)
                {
                    PUSH (TI.fwrap, { o[0], ty, o[1], 2 * th, ih (sk, 1, 1711) * 6.28, 1, -1, 1, 0, ih (sk, 2, 1711), 0, 0 });
                    for (int q = 0; q < 11; ++q)
                    {
                        const D a = q / 11.0 * 6.283 + ih (sk, q, 1712), d = 2.2 + ih (sk, q, 1713) * 4.2, px = o[0] + std::cos (a) * d, pz = o[1] + std::sin (a) * d, y = ty + 4.2 + ih (sk, q, 1714) * 2.6;
                        PUSH (TI.fmet[q % 2 ? 0 : 1], { px, y, pz, 1.1 + ih (sk, q, 1715) * .5, ih (sk, q, 1716) * 6.28, 1, -1, 1, 0, ih (sk, q, 1717), 0, 0 });
                        if (q % 3 == 0) LT ({ px, y - 1.2, pz, 5, 3, .6, 0, .2 });
                        if (q % 2) { const D lx = o[0] + std::cos (a + .5) * d * .8, lz = o[1] + std::sin (a + .5) * d * .8; PUSH (TI.lantern, { lx, ty + 3 + ih (sk, q, 1718), lz, .3, 0, 1, 0, 1, 0, 0, 0, 0 }); }
                    }
                    LT ({ o[0] - fs * 1.2 * cy, ty + 2.2, o[1] + fs * 1.2 * sy, 7, 3, .9, 0, .2 }); LT ({ o[0], ty + 7 * th, o[1], 9, 3, .8, 0, .2 });
                }
            }
            if (dn > 1.2 && fimmSeg ((int) std::floor (z / SEG))) for (const D sd : { -1.0, 1.0 })   // deep forest lit in one colour or two: trees close on both sides, hanging lights all the way
            {
                const int e = sd > 0 ? 1 : 0; static const int TK[5] = { 3, 2, 3, 4, 0 };
                if (zi % 2 == e) { const auto o = O (sd, 2.5 + ih (zi, e, 1761) * 1.7); TREE (o[0], o[1], TK[(int) std::floor (ih (zi, e, 1762) * 5) % 5], .8 + ih (zi, e, 1763) * .3, 70 + e); }
                else { const auto o = O (sd, 5 + ih (zi, e, 1764) * 7, ih (zi, e, 1765) - .5); TREE (o[0], o[1], TK[(int) std::floor (ih (zi, e + 2, 1762) * 5) % 5], .85 + ih (zi, e + 2, 1763) * .4, 72 + e); }
                for (int q = 0; q < 3; ++q)   // small mushrooms of every kind beside the path, glowing in the stretch's own colours
                {
                    const int g = q * 2 + e; const D hq = ih (zi, g, 1801); if (hq > .8) continue;
                    const D far = ih (zi, g, 1802); const auto mx = O (sd, 1.5 + far * far * 2.2, ih (zi, g, 1803) - .5); const D my = height (mx[0], mx[1]); if (H_wd < .3) continue;
                    const D H = (.06 + ih (zi, g, 1804) * ih (zi, g, 1805) * .3) * MH; const int kind = capK (ih (zi, g, 1806));
                    const D hue = 8 + std::fmod (std::fmod (fhue (sk, q + e) + (ih (zi, g, 1807) - .5) * .14, 1.0) + 1, 1.0) * .999, wsc = (.8 + ih (zi, g, 1808) * .5) / MH, glow = .6 + ih (zi, g, 1809) * .4;
                    PUSH (TI.m[kind], { mx[0], my, mx[1], H, ih (zi, g, 1810) * 6.28, wsc, hue, glow, ih (zi, g, 1811) * .4, ih (zi, g, 1812), hq * .9, ih (zi, g, 1813) });
                    if (hq < .2) { const Shape& m = MESH[(size_t) TI.m[kind]]; LT ({ mx[0], my + mLY (kind, m) * H, mx[1], .55 + H * 3.5, hue, glow * std::min (1.6, .25 + H * .8), hq * .9, -H * mLR (kind, m) * wsc }); }
                }
                const auto o = O (sd, .5 + ih (zi, e, 1766) * 5.6, ih (zi, e, 1767) - .5); const D hh = height (o[0], o[1]);
                if (H_wd > .3) { const D y = hh + 4.3 + ih (zi, e, 1768) * 2.6, h = fhue (sk, zi + e); PUSH (TI.fmet[e ? 0 : 1], { o[0], y, o[1], 1 + ih (zi, e, 1769) * .5, ih (zi, e, 1770) * 6.28, 1, h, 1, 0, ih (zi, e, 1771), 0, .03 }); if (zi % 4 == e * 2) FL (o[0], y - 1.2, o[1], 6, h, .55); }
            }
            if (dn > 1.2 && fleafSeg ((int) std::floor (z / SEG))) for (const D sd : { -1.0, 1.0 })   // a misty trail through short leafy trees of many kinds, lit from lamps at their feet
            {
                const int e = sd > 0 ? 1 : 0; static const int TK[6] = { 5, 6, 5, 1, 4, 6 }; static const D FLH2[6] = { 0, .333, .66, .15, 0, .66 }; const D h = FLH2[(int) std::floor (ih ((int) std::floor (z / SEG), (int) std::floor ((zi + e * 3) / 6.0) * 2 + e, 1822) * 6) % 6];
                {       // palms and tree ferns close on both sides, leaning in over the path, each group washed in one strong colour
                    const auto o = O (sd, FD (1.4 + ih (zi, e, 1831) * 1.1, .5 + std::pow (ih (zi, e, 1835), 1.6) * .95, ih (zi, e, 1834) >= .55), ih (zi, e, 1837) - .5); const D hh = height (o[0], o[1]);
                    if (H_wd > .3)
                    {
                        const D pk = ih (zi, e, 1834), sc = .5 + std::pow (ih (zi, e, 1835), 1.6) * .95; const int nm = pk < .3 ? FPALM0 : pk < .55 ? FPALM1 : FTFERN;
                        PUSH (TI.f2[nm], { o[0], hh - .05, o[1], sc, yw + (sd > 0 ? 3.14159 : 0) + (ih (zi, e, 1838) - .5) * .7, 1, 0, 0, .03 + ih (zi, e, 1839) * .03, ih (zi, e, 1840), 0, .42 + ih (zi, e, 1829) * .2 });
                    }
                }
                {       // a second, deeper row of very mixed sizes; a few of its bigger, leafier trees have a lamp at the foot aimed narrowly up
                    const auto o = O (sd, std::max (2.7 + ih (zi, e, 1861) * 2.3, std::min (5.2, 1.2 + 2.6 * (.6 + std::pow (ih (zi, e, 1865), 1.5) * 1.25))), ih (zi, e, 1862) - .5); const D hh = height (o[0], o[1]);
                    if (H_wd > .3)
                    {
                        const int bl = (int) std::floor ((zi + e * 4) / 8.0); const bool pick = ih (bl, e, 1871) < .85 && (zi + e * 4) - bl * 8 == (int) std::floor (ih (bl, e, 1870) * 8) % 8; const D pk = pick ? .3 + ih (zi, e, 1864) * .7 : ih (zi, e, 1864), sc = std::max (pick ? 1.05 : 0.0, .6 + std::pow (ih (zi, e, 1865), 1.5) * 1.25); const bool lf = pk >= .62; const int nm = pk < .24 ? FPALM0 : pk < .46 ? FPALM1 : FTFERN;
                        if (lf) TREE (o[0], o[1], 7, sc * .42, 90 + e); else PUSH (TI.f2[nm], { o[0], hh - .05, o[1], sc, yw + (sd > 0 ? 3.14159 : 0) + (ih (zi, e, 1866) - .5) * 1.6, 1, 0, 0, .015 + ih (zi, e, 1867) * .03, ih (zi, e, 1868), 0, .42 + ih (zi, e, 1869) * .2 });
                        if (pick) { const D sx = o[0] - sd * .34 * cy, sz = o[1] + sd * .34 * sy; PUSH (TI.fspot, { sx, height (sx, sz), sz, .8, 0, 1, h, 1, 0, 0, 0, 0 }); LT ({ sx, hh + .25, sz, 8 + 5.5 * sc, 11 + h * .999, 6, 0, .1 }); }
                    }
                }
                if (zi % 2 != e)
                {
                    const auto o = O (sd, 4.4 + ih (zi, e, 1832) * 6, ih (zi, e, 1833) - .5); TREE (o[0], o[1], TK[(int) std::floor (ih (zi, e, 1826) * 6) % 6], .4 + std::pow (ih (zi, e, 1827), 1.4) * .75, 80 + e);
                }
                for (int q = 0; q < 2; ++q)
                {
                    const int g = q * 2 + e; const D pk = ih (zi, g, 1841); if (pk > .85) continue;
                    const auto po = O (sd, 1.05 + ih (zi, g, 1842) * 2.8, ih (zi, g, 1843) - .5); const D py = height (po[0], po[1]); if (H_wd < .4) continue;
                    PUSH (pk < .3 ? TI.plants[8] : pk < .55 ? TI.fern : pk < .7 ? TI.plants[7] : TI.shrub, { po[0], py, po[1], (pk < .3 ? 1 : pk < .55 ? 1.2 : pk < .7 ? 1 : .9) * (.9 + ih (zi, g, 1844) * .7), ih (zi, g, 1845) * 6.28, 1, 0, 0, 0, ih (zi, g, 1846), 0, .75 + ih (zi, g, 1847) * .35 });
                }
            }
            else if (dn > 1.6) for (const D sd : { -1.0, 1.0 })   // shrubs and leafy plants set along the sides of every festival path
            {
                const int e = sd > 0 ? 1 : 0; const D pk = ih (zi, e, 1851);
                if (pk < .5) { const auto po = O (sd, 2.2 + ih (zi, e, 1852) * 2.4, ih (zi, e, 1853) - .5); const D py = height (po[0], po[1]); if (H_wd > .6) PUSH (pk < .26 ? TI.shrub : pk < .38 ? TI.fern : pk < .45 ? TI.plants[8] : TI.plants[7], { po[0], py, po[1], (pk < .26 ? .75 : 1) * (.8 + ih (zi, e, 1854) * .6), ih (zi, e, 1855) * 6.28, 1, 0, 0, 0, ih (zi, e, 1856), 0, .75 + ih (zi, e, 1857) * .35 }); }
            }
            if (u == 6 && kd == 13)   // a walk under hanging lights of only two colours
                for (int q = 0; q < 14; ++q)
                {
                    const auto o = O (q % 2 ? 1 : -1, 1.4 + ih (sk, q, 1721) * 3, (q / 14.0 - .5) * 11.5); const D hh = height (o[0], o[1]); if (H_wd < .3) continue;
                    const D y = hh + 4.3 + ih (sk, q, 1722) * 1.6, h = fhue (sk, q);
                    PUSH (TI.fmet[q % 2 ? 0 : 1], { o[0], y, o[1], 1 + ih (sk, q, 1723) * .4, ih (sk, q, 1724) * 6.28, 1, h, 1, 0, ih (sk, q, 1725), 0, 0 }); if (q % 3 == 0) FL (o[0], y - 1.2, o[1], 4.5, h, .55);
                }
            if (kd == 11 && u % 3 == 1)   // the mist show: fans of lasers and moving lights that sweep through thick mist
            {
                const int q = (u - 1) / 3;
                for (const D sd : { -1.0, 1.0 })
                {
                    if (q < 2 && sd != (q % 2 ? 1 : -1)) continue;
                    const int e = q * 2 + (sd > 0 ? 1 : 0); const auto o = O (sd, 4 + ih (sk, e, 1701) * 3, 0); const D hh = height (o[0], o[1]); if (H_wd < .4) continue; const D h = fhue (sk, e);
                    PUSH (q < 2 ? TI.flaser : TI.f2[FMOVE], { o[0], hh + (q < 2 ? 2.45 : 0), o[1], 1, yw + (sd > 0 ? 3.14159 : 0) + (ih (sk, e, 1702) - .5) * .8, 1, h, 1, .35 + ih (sk, e, 1703) * .4, ih (sk, e, 1704), 0, q < 2 ? .12 : .3 }); if (q < 2) PUSH (TI.bpost, { o[0], hh, o[1], 1, 0, 1, 0, 0, 0, h1, 0, .8 });
                    PUSH (TI.fspot, { o[0], hh, o[1], 1.6, 0, 1, h, 1, 0, 0, 0, 0 }); FL (o[0], hh + 1, o[1], 4.5, h, .7);
                }
            }
            if (u == 6)
            {
                if (kd == 0)   // tubes of falling light hung overhead
                {
                    for (int q = 0; q < 7; ++q) { const auto o = O (q % 2 ? 1 : -1, .3 + ih (sk, q, 1531) * 4.5, (ih (sk, q, 1532) - .5) * 10); const D hh = height (o[0], o[1]); if (H_wd < .3) continue; const D y = hh + 4.3 + ih (sk, q, 1533) * 1.8; PUSH (TI.fmet[q % 2 ? 0 : 1], { o[0], y, o[1], 1 + ih (sk, q, 1534) * .5, ih (sk, q, 1535) * 6.28, 1, fhue (sk, q), 1, 0, ih (sk, q, 1536), 0, .12 }); if (q < 4) FL (o[0], y - 1.2, o[1], 4.5, fhue (sk, q), .5); }
                }
                else if (kd == 1)   // glowing lines strung between two trunks
                {
                    for (const D sd : { -1.0, 1.0 })
                    {
                        const int e = sd > 0 ? 1 : 0; const auto A = O (sd, 3.6 + ih (sk, e, 1541), -3.2), B = O (sd, 3.6 + ih (sk, e + 2, 1541), 3.2); const D ya = TREE (A[0], A[1], 3, 1.15, 7 + e), yb = TREE (B[0], B[1], 3, 1.15, 10 + e); if (ya < -1e8 || yb < -1e8) continue;
                        const D dd = std::hypot (B[0] - A[0], B[1] - A[1]), yy = std::max (ya, yb) + .9;
                        PUSH (TI.fneon[sd > 0 ? 0 : 1], { A[0], yy, A[1], dd / 6, std::atan2 (-(B[1] - A[1]), B[0] - A[0]), 1, fhue (sk, e), 1, 0, h1, 0, sd > 0 ? .33 : .12 }); FL ((A[0] + B[0]) / 2, yy + .8, (A[1] + B[1]) / 2, 5, fhue (sk, e), .7); FL (A[0], ya + 5 * th, A[1], 7, fhue (sk, 1 - e), .6);
                    }
                }
                else if (kd == 2)   // an avenue of trunks wound with small warm lights, more of them in the verges
                {
                    for (int q = 0; q < 4; ++q) for (const D sd : { -1.0, 1.0 }) { const int e = q * 2 + (sd > 0 ? 1 : 0); const auto o = O (sd, 2.9 + ih (sk, e, 1551) * .5, -4.5 + q * 3); const D ty = TREE (o[0], o[1], 3, 1.1, 20 + e); if (ty < -1e8) continue; PUSH (TI.fwrap, { o[0], ty, o[1], 1.1 * th, ih (sk, e, 1552) * 6.28, 1, -1, 1, 0, ih (sk, e, 1553), 0, 0 }); LT ({ o[0] - sd * .5 * cy, ty + 2.2, o[1] + sd * .5 * sy, 4.2, 3, .7, 0, .2 }); }
                    for (int q = 0; q < 60; ++q) { const auto o = O (q % 2 ? 1 : -1, 1.45 + ih (sk, q, 1554) * 1.5, (ih (sk, q, 1555) - .5) * 12); const D hh = height (o[0], o[1]); if (H_wd < .4) continue; PUSH (TI.fstake, { o[0], hh - .12, o[1], .8, 0, 1, -1, 1, 0, ih (sk, q, 1556), 0, 0 }); }
                }
                else if (kd == 3)   // the tree of light roots (the roots themselves are laid with the chunk's roots)
                {
                    const auto o = O (fs, 5.2); const D ty = TREE (o[0], o[1], 0, 1.5, 30);
                    if (ty > -1e8) { for (int q = 0; q < 3; ++q) { const D a = q * 2.1 + ih (sk, q, 1561); FL (o[0] + std::cos (a) * 2.5, ty + 5.5 * th + q, o[1] + std::sin (a) * 2.5, 7, fhue (sk, q) + q * .07, .7); } for (int q = 0; q < 5; ++q) { const D a = q * 1.257 + ih (sk, 5, 1561) * 6; FL (o[0] + std::cos (a) * 2.8, ty + .4, o[1] + std::sin (a) * 2.8, 3.6, fhue (sk, q), .55); } }
                }
                else if (kd == 4)   // a tree hung with strands of light over a field of tiny lights
                {
                    const auto o = O (fs, 4.6); const D ty = TREE (o[0], o[1], 4, 1.35, 31);
                    if (ty > -1e8) { PUSH (TI.ffib, { o[0], ty + 4.2 * th, o[1], 1.25, 0, 1, fhue (sk, 0), 1, 0, h1, 0, .1 }); FL (o[0], ty + 3, o[1], 6.5, fhue (sk, 0), .9); FL (o[0], ty + 7 * th, o[1], 7.5, fhue (sk, 1), .7); }
                    for (int q = 0; q < 130; ++q) { const D a = ih (sk, q, 1571) * 6.28, d = 1 + std::sqrt (ih (sk, q, 1572)) * 7.5, qx = o[0] + std::cos (a) * d, qz = o[1] + std::sin (a) * d; if (std::abs (qx - path (qz)) < 1.5) continue; const D hh = height (qx, qz); if (H_wd < .4) continue; PUSH (TI.fstake, { qx, hh - .1, qz, .9, 0, 1, fhue (sk, q % 3 ? 1 : 0), 1, 0, ih (sk, q, 1573), 0, 0 }); if (q % 22 == 0) FL (qx, hh + .3, qz, 3.5, fhue (sk, q % 3 ? 1 : 0), .4); }
                }
                else if (kd == 5)   // pictures drawn in light beside the path, flower lights along its verges
                {
                    for (const D sd : { fs }) { const int e = sd > 0 ? 1 : 0; const auto o = O (sd, 4.2, sd * 3); const D hh = height (o[0], o[1]); if (H_wd < .5) continue; const int k = (int) std::floor (ih (sk, e, 1581) * 7) % 7; PUSH (k < 3 ? TI.fpic[k] : TI.f2[FPIC3 + k - 3], { o[0], hh, o[1], 2.3 + ih (sk, e, 1582) * .6, yw + 3.14159 + sd * .6, 1, fhue (sk, e), 1, 0, h1, 0, .8 }); FL (o[0] - sd * 1.2 * cy, hh + 3.4, o[1] + sd * 1.2 * sy, 7, fhue (sk, e), .6); }
                    for (int q = 0; q < 18; ++q) { const auto o = O (q % 2 ? 1 : -1, 1.5 + ih (sk, q, 1583) * .9, (q / 18.0 - .5) * 11.5); const D hh = height (o[0], o[1]); if (H_wd < .4) continue; PUSH (TI.fflwr, { o[0], hh, o[1], .9 + ih (sk, q, 1584) * .5, ih (sk, q, 1585) * 6.28, 1, fhue (sk, q & 1), 1, 0, ih (sk, q, 1586), 0, .5 }); if (q % 3 == 0) FL (o[0], hh + .35, o[1], 2, fhue (sk, q & 1), .45); }
                }
                else if (kd == 6)   // beams of light through the trees
                {
                    for (const D sd : { fs }) { const int e = sd > 0 ? 1 : 0; const auto o = O (sd, 5 + ih (sk, e, 1591) * 2, sd * 2); const D hh = height (o[0], o[1]); if (H_wd < .5) continue; PUSH (TI.flaser, { o[0], hh + .5, o[1], 1, yw + (sd > 0 ? 3.14159 : 0), 1, fhue (sk, e), 1, 0, h1, 0, .12 }); PUSH (TI.fspot, { o[0], hh, o[1], 1.6, 0, 1, fhue (sk, e), 1, 0, 0, 0, 0 }); FL (o[0], hh + 1, o[1], 4, fhue (sk, e), .7); }
                }
                else if (kd == 7)   // a grove where every tree is lit its own colour
                {
                    const D h0 = ih (sk, 7, 1597);
                    for (int q = 0; q < 6; ++q) { const D sd = q % 2 ? 1 : -1; const auto o = O (sd, 5.8 + ih (sk, q, 1595) * 2.6, -5 + q * 2); const D ty = TREE (o[0], o[1], 7, (1.2 + ih (sk, q, 1596) * .4) * .8, 40 + q); if (ty > -1e8) UP (o[0], o[1], ty, h0 + q / 6.0, sd); }
                }
                else if (kd == 8)   // the neon forest: bare trees dressed in tubes of light
                {
                    const D h0 = ih (sk, 7, 1640);
                    for (int q = 0; q < 6; ++q)
                    {
                        const D sd = q % 2 ? 1 : -1; const auto o = O (sd, 2.8 + ih (sk, q, 1641) * 4, -5 + q * 2); const D hh = height (o[0], o[1]); if (H_wd < 1 || lmHit (o[0], o[1], 5)) continue;
                        const int m = (int) std::floor (ih (sk, q, 1642) * 3) % 3; const D h = m ? fhue (sk, q) + (q >> 1) * .21 : h0 + q * .13;
                        PUSH (TI.f2[FNTREE0 + m], { o[0], hh, o[1], 1 + ih (sk, q, 1643) * .4, ih (sk, q, 1644) * 6.28, 1, h, 1, 0, ih (sk, q, 1645), 0, m ? .06 : .95 }); FL (o[0], hh + 4.2, o[1], 8, h + (m ? 0 : .3), .85); FL (o[0] - sd * 1.2 * cy, hh + 1, o[1] + sd * 1.2 * sy, 4.5, h, .6);
                    }
                }
                else if (kd == 9)   // ropes of mixed lanterns over the path, on posts grown with ivy
                {
                    for (int q = 0; q < 4; ++q)
                    {
                        const D dz = -4.5 + q * 3; const auto A = O (-1, 1.6, dz), B = O (1, 1.6, dz); const D ha = height (A[0], A[1]), wa = H_wd, hb = height (B[0], B[1]); if (wa < .5 || H_wd < .5) continue;
                        const D by = std::max (ha, hb), dd = std::hypot (B[0] - A[0], B[1] - A[1]);
                        for (int e = 0; e < 2; ++e) { const auto& p = e ? B : A; const D hv = ih (sk, q * 2 + e, 1651); PUSH (TI.bpost, { p[0], e ? hb : ha, p[1], 1, yw, 1, 0, 0, 0, hv, 0, .8 + hv * .2 }); PUSH (TI.f2[hv < .5 ? BIVY : BIVY2], { p[0], e ? hb : ha, p[1], 1, hv * 40, 1, hv, .2, 0, hv, 0, .75 + hv * .4 }); }
                        PUSH (TI.f2[q % 2 ? FLROPE : FLROPE2], { A[0], by + 2.36, A[1], dd / 6, std::atan2 (-(B[1] - A[1]), B[0] - A[0]), 1, 0, 1, 0, h1, 0, 1 }); LT ({ (A[0] + B[0]) / 2, by + 1.7, (A[1] + B[1]) / 2, 5, 3, .75, 0, .15 });
                        if (q < 3) { const auto& p = q % 2 ? A : B; const auto n = O (q % 2 ? -1 : 1, 1.6, dz + 3); const D d2 = std::hypot (n[0] - p[0], n[1] - p[1]); PUSH (TI.f2[q % 2 ? FLROPE2 : FLROPE], { p[0], by + 2.36, p[1], d2 / 6, std::atan2 (-(n[1] - p[1]), n[0] - p[0]), 1, 0, 1, 0, h2, 0, 1 }); }
                    }
                }
                else if (kd == 10)   // timber frames over the path, grown with vines and wound with small lights
                {
                    const int tk = (int) std::floor (ih (sk, 3, 1661) * 3) % 3; const bool rb = ih (sk, 4, 1661) < .5; const D h0 = ih (sk, 5, 1661);
                    for (int q = 0; q < 4; ++q)
                    {
                        const D za = z - 4 + q * 2, xa = path (za), xb = path (za + 2), pa = height (xa, za); if (H_wd < 1.7) continue;
                        const D pb = height (xb, za + 2), hu = rb ? h0 + q * (tk == 2 ? 0 : .22) : fhue (sk, q & 1), hw = std::fmod (std::fmod (hu, 1.0) + 1, 1.0);
                        PUSH (TI.f2[FTUN0 + tk], { xa, pa, za, 1, 200 + (xb - xa) / 2, 1, hw, 1, (pb - pa) / 2, ih (sk, q, 1662), 0, tk == 2 ? (rb ? 1 : .3) : tk == 1 ? (rb ? .22 : .5) : (rb ? .22 : .08) });
                        FL ((xa + xb) / 2, (pa + pb) / 2 + 1.3, za + 1, 5, hu + (tk == 2 ? q * .2 : 0), tk == 2 ? .75 : .6);
                    }
                }
            }
        }
        if (placeW (z, 9) > .5 && dn > 1)   // tree tunnel: trunks that lean in from both banks and close overhead, leaves on the lane, a lantern now and then
        {
            for (int sd : { -1, 1 })
            {
                const D hq = ih (zi, sd + 2, 991); if (hq > .8) continue;
                const D dp = 3.1 + ih (zi, sd + 2, 992) * 1.3, bx = x + sd * dp, bz = z + (ih (zi, sd + 2, 993) - .5) * .9, by = height (bx, bz); if (H_wd < .8) continue;
                PUSH (TI.tarch[hq < .4 ? 0 : 1], { bx, by - .25, bz, (dp + 1.4) / 5.3 * (.95 + ih (zi, sd + 2, 994) * .25), (sd > 0 ? 3.14159 : 0) + yw + (ih (zi, sd + 2, 995) - .5) * .5, 1, 0, 0, 0, hq, ih (zi, sd + 2, 996) * .8, .6 + hq * .6 });
            }
            for (int q = 0; q < 2; ++q)
            {
                const D px = x + (ih (zi, q, 997) - .5) * 2.6, pz = z + ih (zi, q, 998);
                PUSH (TI.leafpile, { px, height (px, pz), pz, .9 + ih (zi, q, 999) * 1.3, ih (zi, q, 996) * 6.28, 1, 0, 0, 0, ih (zi, q, 995), ih (zi, q, 994) * .7, 1 });
            }
            for (int q = 0; q < 4; ++q)   // small mushrooms along both sides of the lane, in runs of one colour
            {
                const int sd = q % 2 ? 1 : -1; const D hq = ih (zi, q, 981); if (hq > .75) continue;
                const D px = x + sd * (.75 + ih (zi, q, 982) * 1.5), pz = z + ih (zi, q, 983) - .5, H = (.08 + ih (zi, q, 984) * ih (zi, q, 985) * .5) * MH;
                const int kind = capK (ih (zi, q, 986));
                const D hue = std::fmod (ih (std::floor (zi / 6.0), sd + 2, 987) + ih (zi, q, 988) * .08, 1.0), y = height (px, pz), wsc = (.8 + ih (zi, q, 989) * .5) / MH, glow = .6 + ih (zi, q, 990) * .4, rank = hq * .9;
                PUSH (TI.m[kind], { px, y, pz, H, ih (zi, q, 979) * 6.28, wsc, hue, glow, ih (zi, q, 978) * .4, ih (zi, q, 977), rank, ih (zi, q, 976) });
                if (hq < .3) { const Shape& m = MESH[(size_t) TI.m[kind]]; LT ({ px, y + mLY (kind, m) * H, pz, .55 + H * 3.5, hue, glow * std::min (1.6, .25 + H * .8), rank, H * mLR (kind, m) * wsc }); }
            }
            if (zi % 3 == 0) PUSH (TI.tvault[h1 < .5 ? 0 : 1], { x, g, z, .95 + h2 * .15, yw + (h1 - .5) * .2, 1, 0, 0, 0, h1, 0, .6 + h2 * .5 });
            if (zi % 9 == 0) { const D lx = x + (h1 < .5 ? -1 : 1) * (1.1 + h2 * .5), ly = g + 3.4 + h2 * .5; PUSH (TI.hlamp, { lx, ly, z, 1.5, h1 * 6.28, 1, 0, 1, 0, h1, 0, 1 }); LT ({ lx, ly + .3, z, 7.5, 3, .8, 0, .2 }); }
        }
        if (WP.ench && dn > 1 && placeW (z, 9) <= .5)   // enchanted: mushrooms keep to both sides of the path, small ones at its edge and taller ones behind them
        {
            const D kt = std::floor (z / 22); const bool inT = std::abs (z - kt * 22 - 11) < 4.6 && isP (kt * 22 + 11, 11);
            for (int q = 0; q < 8; ++q)
            {
                const int sd = q % 2 ? 1 : -1; const D hq = ih (zi, q, 1001); if (hq > .88) continue;
                const D far = ih (zi, q, 1002); const bool tall = q >= 6 && hq < .22; if (tall && inT) continue;
                const D px = x + sd * (tall ? 2.1 + far * 1.6 : .8 + far * far * 1.7), pz = z + ih (zi, q, 1003) - .5, y = height (px, pz); if (H_wd < (isP (z, 12) ? 3.2 : .3)) continue;
                const D H = (tall ? .7 + ih (zi, q, 1004) * 1.1 : .1 + ih (zi, q, 1004) * ih (zi, q, 1005) * .7) * MH; const int kind = capK (ih (zi, q, 1006));
                const D hue = std::fmod (ih (std::floor (zi / 5.0), sd + 2, 1007) + ih (zi, q, 1008) * .12, 1.0), wsc = (.8 + ih (zi, q, 1009) * .5) / MH, glow = .6 + ih (zi, q, 1010) * .4, rank = hq * .9;
                PUSH (TI.m[kind], { px, y, pz, H, ih (zi, q, 1011) * 6.28, wsc, hue, glow, ih (zi, q, 1012) * .4, ih (zi, q, 1013), rank, ih (zi, q, 1014) });
                if (tall || hq < .25) { const Shape& m = MESH[(size_t) TI.m[kind]]; LT ({ px, y + mLY (kind, m) * H, pz, .55 + H * 3.5, hue, glow * std::min (1.6, .25 + H * .8), rank, H * mLR (kind, m) * wsc }); }
            }
        }
        if (isP (z, 10) && dn > .6)   // ruins: worn flagstones, now and then a gate arch, a pair of columns or a piece of wall, and fallen stones in the woods
        {
            for (int q = 0; q < 5; ++q)
            {
                if (ih (zi, q, 1021) > .72) continue; const D px = x + (ih (zi, q, 1022) - .5) * 2.6, pz = z + (ih (zi, q, 1023) - .5) * 1.1;
                PUSH (TI.paver[q % 2 ? 0 : 1], { px, height (px, pz) + .025, pz, .3 + ih (zi, q, 1024) * .25, ih (zi, q, 1025) * 6.28, 1, 0, 0, 0, ih (zi, q, 1026), 0, .6 + ih (zi, q, 1027) * .35 });
            }
            const int m14 = ((zi % 14) + 14) % 14; const D f = ih (std::floor (zi / 14.0), 1, 1031), tint = .7 + h2 * .3, cy = std::cos (yw), sy = std::sin (yw);
            if (m14 == 7 && isP (z - 6, 10) && isP (z + 6, 10))
            {
                if (f < .42)
                {
                    PUSH (TI.rarch, { x, g, z, 1 + h1 * .15, yw, 1, 0, 0, 0, h1, 0, tint });
                    for (int sd : { -1, 1 }) { const D lx = x + sd * 2.9 * cy, lz = z - sd * 2.9 * sy + .75, ly = height (lx, lz); PUSH (TI.lantern2, { lx, ly, lz, .2, 0, 1, 0, 1, 0, h1, 0, 0 }); LT ({ lx, ly + .3, lz, 4, 3, .7, 0, .15 }); }
                }
                else if (f < .78)
                {
                    for (int sd : { -1, 1 }) { const D px = x + sd * 2.2 * cy, pz = z - sd * 2.2 * sy; PUSH (TI.rcol[ih (zi, sd + 2, 1033) < .6 ? 0 : 1], { px, height (px, pz), pz, 1 + ih (zi, sd + 2, 1034) * .2, ih (zi, sd + 2, 1035) * 6.28, 1, 0, 0, 0, h1, 0, tint }); }
                }
                else { const int sd = h1 < .5 ? -1 : 1; const D px = x + sd * 3.4 * cy, pz = z - sd * 3.4 * sy; PUSH (TI.rwall, { px, height (px, pz), pz, 1.1, yw + 1.5708 + (h2 - .5) * .3, 1, 0, 0, 0, h1, 0, tint }); }
            }
            else
            {
                const D hq = ih (zi, 3, 1036);
                if (hq < .2)
                {
                    const int sd = ih (zi, 4, 1037) < .5 ? -1 : 1; const D bx = x + sd * (2.4 + ih (zi, 5, 1038) * 4.5), bz = z + ih (zi, 6, 1039) - .5, by = height (bx, bz);
                    if (H_wd > 1) PUSH (hq < .06 ? TI.rcol[0] : hq < .12 ? TI.rcol[1] : TI.rblock, { bx, by, bz, .85 + ih (zi, 7, 1040) * .4, ih (zi, 8, 1041) * 6.28, 1, 0, 0, 0, hq, 0, .65 + ih (zi, 9, 1042) * .35 });
                }
            }
        }
        if (dn > 1)
        {
            const D kt = std::floor (z / 22), zc = kt * 22 + 11, d = z - zc;
            if (std::abs (d) < 3.6 && isP (zc, 11) && isP (zc - 8, 11) && isP (zc + 8, 11))   // a short tunnel of roots over the path, little mushrooms inside
            {
                PUSH (TI.rootarch[h1 < .5 ? 0 : 1], { x, g, z, .95 + h2 * .2, yw + (h1 - .5) * .35 + (zi % 2 ? 3.14159 : 0), 1, 0, 0, 0, h1, h2 * .6, .6 + h2 * .4 });
                const D th = ih (kt, 3, 1056);
                for (int q = 0; q < 6; ++q)
                {
                    const int sd = q % 2 ? 1 : -1; const D hq = ih (zi, q, 1051); if (hq > .85) continue;
                    const D px = x + sd * (.85 + ih (zi, q, 1052) * .8), pz = z + ih (zi, q, 1053) - .5, y = height (px, pz), H = (.05 + ih (zi, q, 1054) * .22) * MH; const int kind = capK (ih (zi, q, 1055));
                    const D hue = std::fmod (th + ih (zi, q, 1057) * .1, 1.0), wsc = (.8 + ih (zi, q, 1058) * .5) / MH, rank = hq * .5;
                    PUSH (TI.m[kind], { px, y, pz, H, ih (zi, q, 1059) * 6.28, wsc, hue, 1, ih (zi, q, 1060) * .4, ih (zi, q, 1061), rank, ih (zi, q, 1062) });
                    if (hq < .4) { const Shape& m = MESH[(size_t) TI.m[kind]]; LT ({ px, y + mLY (kind, m) * H, pz, 1.5 + H * 2.8, hue, .5, rank, H * mLR (kind, m) * wsc }); }
                }
                if (std::abs (d - .5) < .1) LT ({ x, g + 1.9, z, 4.5, th, .35, 0, .3 });
                if (std::abs (d) > 3.4) for (int sd : { -1, 1 })
                {
                    const bool old = (h1 < .5) == (sd > 0); const D tx = x + sd * (3 + h2 * .6), tz = z + (d > 0 ? .8 : -.8), ty = height (tx, tz);
                    PUSH (old ? TI.t[0][0] : TI.t[6][1], { tx, ty - .05, tz, 1.25 + h2 * .3, h1 * 6.28 * sd, 1, old ? 0.0 : 6.0, 0, 0, h2, 0, .9 + h2 * .2 });
                }
            }
        }
        if (dn > 3.5 && std::fmod (zi * .7548, 1.0) < .11) PUSH (TI.proot, { x, g, z, .8 + h2 * .6, yw + (h2 - .5) * .9, 1, 0, 0, 0, h1, h2, .8 + h2 * .3 });
    }
    // the village: cabins back in the woods, each with a paved side path, a lamp post where it leaves the way and a string of bulbs to the eave
    static const D FO[11] = { 3.1, 2.65, 2.65, 2.75, 2.05, 2.6, 3.1, 2.25, 1.6, 2.6, 2.15 }, HS[11] = { 2.5, 2.6, 2.6, 2.3, 2.2, 2.55, 2.6, 2.4, 3.9, 2.6, 2.3 }, HW[11] = { 2.3, 2.4, 2.4, 2.3, 1.6, 1.9, 2.2, 1.3, 1.6, 1.5, 3.6 };
    static const D KS[11] = { 1, 1, 1, 1, .62, .8, 1, .6, .75, .8, .8 }, WD[11] = { 3.3, 3.3, 3.3, 2.9, 2.1, 2.6, 3, 2.3, 3.3, 2.9, 2.4 };
    // most homes have fairy lights strung across their own front: warm white, or coloured on about a third
    auto FY = [&] (const Cabin& cb)
    {
        if (std::fmod (cb.hue * 13, 1.0) >= .75) return;
        const D fx = cb.fx, fz = cb.fz; const int t = cb.type; const D fo = FO[t] * cb.sc, hs = HS[t] * cb.sc, hw = HW[t] * cb.sc, ax = cb.x + fx * fo + fz * hw, az = cb.z + fz * fo - fx * hw, bx = cb.x + fx * fo - fz * hw, bz = cb.z + fz * fo + fx * hw;
        if (inC (ax, az)) { PUSH (TI.strs[cb.hue < .5 ? 0 : 1], { ax, cb.y + hs, az, hw / 3, std::atan2 (-(bz - az), bx - ax), 1, std::fmod (cb.hue * 29, 1.0) < .35 ? .2 : .8, 1, 0, cb.hue, 0, 1 }); LT ({ cb.x + fx * (fo + .4), cb.y + hs - .4, cb.z + fz * (fo + .4), 4.2, 3, .55, 0, .15 }); }
    };
    // a house on the far shore of the village lake has a jetty of its own, a light at its end and often a boat
    auto JT = [&] (const Cabin& cb)
    {
        const D fx = cb.fx, fz = cb.fz, yw = std::atan2 (fx, fz); const int hk = (int) std::floor (cb.hue * 1e6); bool has = false; int wet = 0; D l0 = 0, l1 = 0, l2 = 0, l3 = 0;
        for (int q = 0; q < 18 && wet < 6; ++q)
        {
            const D d = cb.sc * 3.6 + .6 + q * .8, px = cb.x + fx * d, pz = cb.z + fz * d, g = height (px, pz); if (H_wd >= 1.2) continue; if (H_wd <= 0) ++wet;
            const D py = std::max (g + .06, H_wl + .14); if (inC (px, pz)) PUSH (TI.plank, { px, py, pz, .8, yw, 1, 0, 0, 0, ih (q, hk, 1951), 0, .75 + ih (q, hk, 1952) * .3 });
            l0 = px; l1 = py; l2 = pz; l3 = H_wl; has = true;
        }
        if (has && wet > 2)
        {
            const D lx = l0 - fz * .3, lz = l2 + fx * .3; if (inC (lx, lz)) { PUSH (TI.lantern, { lx, l1, lz, .2, 0, 1, 0, 1, 0, cb.hue, 0, 0 }); LT ({ lx, l1 + .25, lz, 3.6, 3, .75, 0, .15 }); }
            const D bx = l0 + fz * 1.5, bz = l2 - fx * 1.5; if (ih (hk, 3, 1953) < .6 && inC (bx, bz)) PUSH (TI.boat, { bx, l3 - .07, bz, .9, yw + 1.5708, 1, ih (hk, 4, 1953), 0, 0, ih (hk, 5, 1953), 0, .75 + ih (hk, 6, 1953) * .3 });
        }
    };
    for (auto& cb : CB)
    {
        const D fx = cb.fx, fz = cb.fz, ks = cb.sc * KS[cb.type]; Rng Q (std::floor (cb.hue * 1e9) + 11);
        if (inC (cb.x, cb.z))
        {
            PUSH (TI.cabin[cb.type], { cb.x, cb.y, cb.z, cb.sc, cb.yaw, 1, cb.hue, 1, 0, cb.hue, 0, 1 });
            LT ({ cb.x + fx * 4.4 * ks, cb.y + 1.9 * cb.sc, cb.z + fz * 4.4 * ks, 7.5, 3, .95, 0, .2 });
            if (cb.type != 3) LT ({ cb.x - fz * 4.2 * ks, cb.y + 1.7, cb.z + fx * 4.2 * ks, 5, 3, .6, 0, .2, cb.x + fz * 4.2 * ks, cb.y + 1.7, cb.z - fx * 4.2 * ks, 5, 3, .6, 0, .2, cb.x - fx * 4 * ks, cb.y + 1.7, cb.z - fz * 4 * ks, 4.5, 3, .5, 0, .2 });
        }
        if (cb.lake) { FY (cb); JT (cb); continue; }
        // its side path: paved on land, on boards where it crosses the water
        const D Lp = std::hypot (cb.px - cb.dx, cb.pz - cb.dz), nx = -(cb.pz - cb.dz) / Lp, nz = (cb.px - cb.dx) / Lp, pyw = std::atan2 (cb.px - cb.dx, cb.pz - cb.dz);
        std::vector<int> wet; std::vector<D> wly;
        for (int q = 0; q < Lp / .8; ++q)
        {
            const D t = (q + .5) * .8 / Lp, px = mix (cb.dx, cb.px, t), pz = mix (cb.dz, cb.pz, t);
            if (std::abs (px - x0 - CS / 2.0) > CS / 2.0 + 2 || std::abs (pz - z0 - CS / 2.0) > CS / 2.0 + 2) { wet.push_back (0); wly.push_back (0); continue; }
            const D g = height (px, pz); const int wt = H_wd < .7 ? 1 : 0; wet.push_back (wt); wly.push_back (H_wl + .14);
            if (wt && inC (px, pz)) { const D qa = Q(), qb = Q(); PUSH (TI.plank, { px, std::max (g + .06, H_wl + .14), pz, .8, pyw, 1, 0, 0, 0, qa, 0, .75 + qb * .3 }); }
        }
        for (int q = 0; q < Lp / .33; ++q)
        {
            const D t = q * .33 / Lp, o = (Q() - .5) * 1.5, a = Q(), b = Q(), e = Q(), px = mix (cb.dx, cb.px, t) + nx * o, pz = mix (cb.dz, cb.pz, t) + nz * o;
            if (! inC (px, pz) || wet[(size_t) std::min ((int) wet.size() - 1, (int) std::floor (t * Lp / .8))]) continue;
            PUSH (TI.paver[q % 2 ? 0 : 1], { px, std::max (hAt (px, pz), mix (cb.y + .2, -99, sat (t * 4))) + .025, pz, .27 + a * .2, b * 6.28, 1, 0, 0, 0, e, 0, .75 + a * .4 });
        }
        for (int q = 1; q < Lp / 5.5; ++q)
        {
            const D t = q * 5.5 / Lp, sd = q % 2 ? 1 : -1; const size_t k = (size_t) std::min ((int) wet.size() - 1, (int) std::floor (t * Lp / .8)); const int wt = wet[k];
            const D off = wt ? .5 : 1.05, px = mix (cb.dx, cb.px, t) + nx * sd * off, pz = mix (cb.dz, cb.pz, t) + nz * sd * off; if (! inC (px, pz)) continue;
            const D ly = wt ? wly[k] : hAt (px, pz); PUSH (TI.lantern, { px, ly, pz, .13, 0, 1, 0, 1, 0, Q(), 0, 0 }); LT ({ px, ly + .2, pz, 1.9, 3, .55, 0, .1 });
        }
        {
            const D lx = cb.px + cb.sd * .5, lz = cb.pz + 1.2;
            if (inC (lx, lz) && std::fmod (cb.hue * 17, 1.0) < .3 && (int) std::floor (ih ((int) std::floor (cb.pz / 36.0), 3, 1201) * 4) % 2 == 1)
            {
                const D ly = hAt (lx, lz);
                PUSH (TI.lamppost, { lx, ly, lz, 1, cb.sd > 0 ? 3.14159 : 0, 1, 0, 1, 0, cb.hue, 0, 1 }); LT ({ lx - cb.sd * .65, ly + 2.5, lz, 6.5, 3, .9, 0, .15 });
            }
        }
        FY (cb);
        { const D lx = cb.px + cb.sd * .6, lz = cb.pz - 1.15; if (inC (lx, lz)) PUSH (TI.lbox, { lx, hAt (lx, lz), lz, 1, cb.sd > 0 ? 3.14159 : 0, 1, 0, 1, 0, cb.hue, 0, 1 }); }
        // what is left about the yard: barrels by the door, a bench, a stack of firewood by the wall, now and then a well beside the side path
        {
            const int hk = (int) std::floor (cb.hue * 1e6);
            auto P = [&] (int t, D f, D r, D sc, D yw) { const D px = cb.x + fx * f - fz * r, pz = cb.z + fz * f + fx * r; if (inC (px, pz)) PUSH (t, { px, hAt (px, pz), pz, sc, cb.yaw + yw, 1, 0, 0, 0, ih (hk, (int) std::floor (f * 7 + r * 13), 1903), 0, .8 + ih (hk, (int) std::floor (f * 5 + r * 3), 1904) * .3 }); };
            const D wd = WD[cb.type], s1 = ih (hk, 1, 1901) < .5 ? 1 : -1;
            if (ih (hk, 2, 1901) < .7) { P (TI.f2[VBARREL], wd * cb.sc + .45, s1 * (wd * .62 * cb.sc), .9 + ih (hk, 3, 1901) * .25, 0); if (ih (hk, 4, 1901) < .5) P (TI.f2[VBARREL], wd * cb.sc + .5, s1 * (wd * .62 * cb.sc) + s1 * .68, .75 + ih (hk, 5, 1901) * .2, 1); }
            if (ih (hk, 6, 1901) < .55) P (TI.bench, wd * cb.sc + .55, -s1 * (wd * .5 * cb.sc + .3), 1, 3.14159);
            if (ih (hk, 10, 1901) < .55 && ! cb.far)      // a fence across the front of many yards, with a gap for the path
                for (int s : { -1, 1 }) for (int k = 0; k < 2; ++k)
                {
                    const D o = s > 0 ? 1 + 2 * k : -(3 + 2 * k), px = cb.x + fx * (wd * cb.sc + 1.9) - fz * o, pz = cb.z + fz * (wd * cb.sc + 1.9) + fx * o;
                    if (inC (px, pz)) PUSH (TI.f2[VFENCE], { px, hAt (px, pz), pz, 1, std::atan2 (-fz, fx), 1, 0, 0, 0, ih (hk, k + s + 5, 1905), 0, .8 + ih (hk, k, 1906) * .3 });
                }
            if (cb.type != 3 && ih (hk, 7, 1901) < .65) P (TI.f2[VWOOD], -.4, -s1 * (wd * cb.sc + .75), .9, 1.5708);
            if (ih (hk, 8, 1901) < .1 && Lp > 7)
            {
                const D t = .45, px = mix (cb.dx, cb.px, t) + nx * 2.6 * s1, pz = mix (cb.dz, cb.pz, t) + nz * 2.6 * s1;
                if (inC (px, pz)) { const D g = height (px, pz); if (H_wd > 2.2) { PUSH (TI.f2[VWELL], { px, g, pz, 1, cb.yaw, 1, 0, 0, 0, cb.hue, 0, .85 + cb.hue * .25 }); PUSH (TI.lantern, { px, g + 1.75, pz, .16, 0, 1, 0, 1, 0, cb.hue, 0, 0 }); LT ({ px, g + 1.6, pz, 3.2, 3, .6, 0, .15 }); } }
            }
        }
    }
    // village water: a wharf out from the way with lights at its head, a boat or two moored at it and others adrift
    for (int s = (int) std::floor (z0 / SEG) - 1; s <= (int) std::floor ((z0 + CS) / SEG) + 1; ++s)
    {
        const Water& w = *waterSeg (s); if (! w.on || ! w.vil) continue;
        const D zw = w.zc + (w.vlk ? 0 : 2), dir = -w.side, xw = path (zw), yw = dir * 1.5708; D ex = 0, ey = 0; bool has = false; int wet = 0;
        for (int q = 0; q < 22 && wet < (w.vlk ? 9 : 6); ++q)
        {
            const D px = xw + dir * (1 + q * .8), g = height (px, zw); if (H_wd >= 1) continue; if (H_wd <= 0) ++wet;
            const D py = std::max (g + .06, H_wl + .14); if (inC (px, zw)) PUSH (TI.plank, { px, py, zw, .8, yw, 1, 0, 0, 0, ih (s, q, 1955), 0, .75 + ih (s, q, 1956) * .3 });
            ex = px; ey = py; has = true;
        }
        if (has && wet > 2)
            for (int e : { -1, 1 })
            {
                const D lz = zw + e * .8;
                if (inC (ex, lz)) { PUSH (TI.plank, { ex, ey, lz, .8, yw, 1, 0, 0, 0, ih (s, e + 2, 1957), 0, .8 }); PUSH (TI.lantern, { ex, ey, lz + e * .25, .2, 0, 1, 0, 1, 0, ih (s, e + 2, 1958), 0, 0 }); LT ({ ex, ey + .25, lz + e * .25, 3.6, 3, .75, 0, .15 }); }
                const D bz = zw + e * 2.1;
                if ((e < 0 || ih (s, 5, 1959) < .5) && inC (ex, bz)) PUSH (TI.boat, { ex - dir * .3, w.wl - .07, bz, .85 + ih (s, e + 2, 1959) * .2, ih (s, e + 3, 1959) * .6 - .3, 1, ih (s, e + 4, 1959), 0, 0, ih (s, e + 6, 1959), 0, .75 + ih (s, e + 8, 1959) * .3 });
            }
        for (int k = 0; k < (w.vlk ? 3 : 1); ++k)
        {
            const D z = w.zc + (ih (s, k, 1962) - .5) * 1.1 * w.rz, x = w.cx (z) + (ih (s, k, 1961) - .5) * 1.1 * w.rx; if (! inC (x, z) || w.dist (x, z) > -1.5 || std::abs (x - path (z)) < 4.5) continue;
            const D yaw = ih (s, k, 1963) * 6.28, bs = .85 + ih (s, k, 1964) * .3; PUSH (TI.boat, { x, w.wl - .07, z, bs, yaw, 1, ih (s, k, 1965), 0, 0, ih (s, k, 1966), 0, .7 + ih (s, k, 1967) * .4 });
            const D bx = x + std::cos (yaw) * 1.04 * bs, bz = z - std::sin (yaw) * 1.04 * bs, by = w.wl - .07 + 1.2 * bs; PUSH (TI.lantern, { bx, by, bz, .26, 0, 1, 0, 1, 0, ih (s, k, 1968), 0, 0 }); LT ({ bx, by + .1, bz, 3.6, 3, .8, 0, .15 });
        }
    }
    // lanterns and light tubes hung in the village trees
    for (auto& t : trees)
    {
        if (! isP (t.z, 7) || std::abs (t.x - path (t.z)) > 10 || t.trk > WP.treeD) continue;
        const D q = R2(), a = R2() * 6.28, d = 1.1 + R2() * .8, x = t.x + std::cos (a) * d, z = t.z + std::sin (a) * d, e = R2(), f = R2(); if (std::abs (x - path (z)) < .7 || vilD (x, z) < .5) continue;
        if (q < .12) { const D y = hAt (x, z) + 2.3 + e * 1.2; PUSH (TI.hlamp, { x, y, z, 1 + f * .6, a, 1, 0, 1, 0, e, 0, 1 }); LT ({ x, y + .3, z, 4.8, 3, .65, 0, .2 }); }
        else if (q < .68 && ! isP (z, 7))
        {
            const int n = 3 + (int) std::floor (e * 4); const D y0 = hAt (x, z) + 2.6;
            for (int k = 0; k < n; ++k) { const D u = ih (k, std::floor (e * 1e6), 771), v = ih (k, std::floor (e * 1e6), 772); PUSH (TI.tubel, { x + (u - .5) * 1.8, y0 + v * 1.6, z + (ih (k, std::floor (f * 1e6), 773) - .5) * 1.8, .8 + u * .6, 0, 1, 0, 1, 0, u, 0, 1 }); }
            LT ({ x, y0 + .8, z, 4.6, 5.2, .6, 0, .2 });
        }
    }
    // hollow trunks: old standing shells with a way in, lit from inside by what grows there
    for (int k = 0; k < 2; ++k)
    {
        const D x = x0 + rr (0, CS); const D z = z0 + rr (0, CS); const size_t w = wAt (x, z); const D h1 = R(), h2 = R(), h3 = R(), h4 = R(), h5 = R(), dx = x - path (z);
        if (h1 > .22 || W[w + 2] < 1.5 || std::abs (dx) < 3 || std::abs (dx) > 11 || nearTree (x, z) < 1.3 || vilD (x, z) < 1.2 || lmHit (x, z, 7)) continue;
        const D sc = .8 + h2 * .6, yaw = (dx > 0 ? 3.14159 : 0) + (h3 - .5) * 1.1, y = hAt (x, z) - .05; put (TI.hollow, { x, y, z, sc, yaw, 1, 0, 0, 0, h5 * .5, .8 + h2 * .3 });
        for (int q = 0; q < 5; ++q) { const D a = R2() * 6.28, d = R2() * .32 * sc; put2 (TI.m[q % 8], { x + std::cos (a) * d, y + .04, z + std::sin (a) * d, r2 (.08, .2), a, std::fmod (h4 + r2 (-.03, .03) + 1, 1.0), .95 }); }
        LT ({ x, y + .45 * sc, z, 3.6, h4, .7, 0, -.3 });
    }
    // row boats on the great lakes: some adrift, some moored at the boardwalk
    {
        const int sq = (int) std::floor (z0 / SEG);
        for (int s = sq - 2; s <= sq + 2; ++s)
        {
            const Water& w = *waterSeg (s); if (! w.on || w.big != 4) continue;
            for (int k = 0; k < 3; ++k)
            {
                const bool moor = k < 1; const D z = w.zc + ((k + ih (s, k, 901)) / 3 - .5) * w.rz * 1.5, sd = ih (s, k, 902) < .5 ? -1 : 1, X = w.bw ? w.side * (moor ? 1.75 : 3.5 + ih (s, k, 903) * 16) : moor ? sd * 1.75 : sd * (3.5 + ih (s, k, 903) * (w.rx - 6)), x = path (z) + X;
                if (x < x0 || x >= x0 + CS || z < z0 || z >= z0 + CS || w.dist (x, z) > -1.6) continue;
                const D yaw = moor ? std::atan2 (path (z + .5) - path (z - .5), 1) + 1.5708 + (ih (s, k, 904) - .5) * .3 : ih (s, k, 904) * 6.28, bs = .85 + ih (s, k, 905) * .3;
                put (TI.boat, { x, w.wl - .07, z, .85 + ih (s, k, 905) * .3, yaw, 1, ih (s, k, 906), 0, 0, 0, .7 + ih (s, k, 907) * .4 });
                const D bx = x + std::cos (yaw) * 1.04 * bs, bz = z - std::sin (yaw) * 1.04 * bs, by = w.wl - .07 + 1.2 * bs; put (TI.lantern, { bx, by, bz, .26, 0, 1, 0, 1, 0, 0, 0 }); LT ({ bx, by + .1, bz, 3.6, 3, .8, 0, .15 });
            }
        }
    }
    // the drone clearing: open ground with a very large display flying overhead
    {
        const int sq = (int) std::floor (z0 / SEG);
        for (int s = sq - 3; s <= sq + 2; ++s)
        {
            if (! fdrSeg (s)) continue; const D dz = s * SEG + SEG + 30, dx = path (dz), dy = height (dx, dz) + 30;
            for (D za : { (D) s * SEG, dz }) if (inC (path (za), za)) for (int i = 0; i < 1600; ++i) PUSH (TI.f2[FDRONE], { dx, dy, dz, .45, 0, 1, 0, 1, 1600, (i + .5) / 1600, 0, 1 });   // held by two chunks so it is in the sky for the whole walk across
        }
    }
    // the festival lake: works of light afloat along the shore walk, many small lights and lilies on the water
    {
        const int sq = (int) std::floor (z0 / SEG);
        for (int s = sq - 3; s <= sq + 2; ++s)
        {
            const Water& w = *waterSeg (s); if (! w.on || ! w.flake) continue;
            const D wl = w.wl;
            auto P = [&] (int t, D px, D pz, D sc, D ya, D hu, D sp, D gl) { if (inC (px, pz) && w.dist (px, pz) < -.5) PUSH (t, { px, wl, pz, sc, ya, 1, hu, gl, 0, .5, 0, sp }); };
            auto L = [&] (D px, D py, D pz, D r, D hu, D g) { if (inC (px, pz)) LT ({ px, py, pz, r, 8 + std::fmod (std::fmod (hu, 1.0) + 1, 1.0) * .999, g, 0, .2 }); };
            if (w.sky)      // a clearing: paper lanterns rise over the near half of the lake, a drone display turns over the far half, big amber and red lilies and lotus lanterns float below
            {
                for (int k = 0; k < 110; ++k)
                {
                    const D z = w.zc - w.rz * .95 + ih (s, k, 2001) * w.rz * 1.05, x = path (z) + w.side * (2 + ih (s, k, 2002) * 34); if (! inC (x, z)) continue;
                    PUSH (TI.f2[FSKY], { x, wl + .5, z, .9 + ih (s, k, 2003) * 1.1, ih (s, k, 2008) * 6.28, 1, ih (s, k, 2004) < .7 ? -1 : .02 + ih (s, k, 2005) * .07, .9, 30 + ih (s, k, 2006) * 26, ih (s, k, 2007), 0, 0 });
                    if (k % 9 == 0) L (x, wl + 2.5, z, 10, .07, .4);
                }
                {
                    const D dz = w.zc + w.rz * .45, dx = path (dz) + w.side * 21;
                    if (inC (dx, dz)) { for (int i = 0; i < 280; ++i) PUSH (TI.f2[FDRONE], { dx, wl + 17, dz, .3, 0, 1, 0, 1, 280, (i + .5) / 280, 0, 0 }); for (int e : { -1, 0, 1 }) LT ({ dx, wl + 2.5, dz + e * 7, 12, 5, .35, 0, .2 }); }
                }
                for (int k = 0; k < 460; ++k)
                {
                    const D z = w.zc + (ih (s, k, 2011) - .5) * 2 * w.rz, x = path (z) + w.side * (1.5 + ih (s, k, 2012) * 30); if (! inC (x, z) || w.dist (x, z) > -.8) continue;
                    const int m = k % 4; const D h = ih (s, k, 2013) < .5 ? ih (s, k, 2014) * .03 : .06 + ih (s, k, 2014) * .045;
                    if (m == 2) { if (k % 8 == 2) { P (TI.f2[FLOTUS], x, z, .42 + .4 * ih (s, k, 2015), ih (s, k, 2016) * 6.28, h, .08, .7); L (x, wl + .5, z, 3.2, h, .5); } }
                    else { const D sc = .42 + .5 * ih (s, k, 2015); put (TI.pad, { x, wl + .004, z, sc, ih (s, k, 2016) * 6.28, 1, 0, 0, 0, ih (s, k, 2017), ih (s, k, 2018) }); if (m != 1) put (TI.lily, { x + sc * .3, wl + .01, z, sc, 0, 1, 8 + h, 1, 0, ih (s, k, 2017), 0 }); }
                }
                continue;
            }
            for (int k = 0; k < 9; ++k)
            {
                const D fz = w.zc + ((k + .5) / 9 - .5) * 2 * (w.rz - 9), fx = path (fz) + w.side * (8 + ih (s, k, 1741) * 9), h = ih (s, k, 1742); const int a = (k + (int) std::floor (ih (s, 0, 1743) * 4)) % 4; if (w.dist (fx, fz) > -2.5) continue;
                if (a == 0) { P (TI.ffount, fx, fz, 1.2, 0, .55, .12, .8); L (fx, wl + 1.5, fz, 8, .55, 1); L (fx, wl + 4.5, fz, 6, .6, .7); }
                else if (a == 1) { for (int q = 0; q < 7; ++q) { const D z2 = fz + (q - 3) * 1.7; P (TI.f2[FRING], fx, z2, .5 + .13 * q, 0, h + q * .07, 0, .8); if (q % 2 == 0) L (fx, wl + 1, z2, 4.5, h + q * .07, .7); } }
                else if (a == 2) { for (int q = 0; q < 10; ++q) { const D ox = fx + (ih (s, k * 16 + q, 1744) - .5) * 8, oz = fz + (ih (s, k * 16 + q, 1745) - .5) * 8, sc = .45 + ih (s, k * 16 + q, 1746) * 1.4; P (TI.f2[FORB], ox, oz, sc, 0, h, 0, .2); if (q % 2 == 0) L (ox, wl + .5 * sc + .2, oz, 2.5 + 2.5 * sc, h, .45); } }
                else { P (TI.f2[FLOTUS], fx, fz, 1.9, h * 6, h, .3, .8); L (fx, wl + 1.3, fz, 7.5, h, 1); for (int q = 0; q < 5; ++q) { const D an = q * 1.2566 + h * 6, ox = fx + std::cos (an) * 3.6, oz = fz + std::sin (an) * 3.6; P (TI.f2[FLOTUS], ox, oz, .75, an, h + .12, .2, .8); L (ox, wl + .5, oz, 3, h + .12, .6); } }
            }
            for (int k = 0; k < 6; ++k)   // large works of light on the far bank, mirrored in the lake
            {
                const D fz = w.zc + ((k + .5) / 6 - .5) * 2 * (w.rz - 6) + (ih (s, k, 1781) - .5) * 5; D d = 6; bool wet = false;
                for (; d < 70; d += 1.5) { const D dd = w.dist (path (fz) + w.side * d, fz); if (dd < -1) wet = true; else if (wet && dd > 1.6) break; }
                if (d >= 70) continue; const D bx = path (fz) + w.side * d; if (! inC (bx, fz)) continue;
                const int kk = (k + (int) std::floor (ih (s, 1, 1782) * 7)) % 7; const D sc = 3.2 + ih (s, k, 1783) * 1.3, hu = ih (s, k, 1784), by = height (bx, fz);
                PUSH (kk < 3 ? TI.fpic[kk] : TI.f2[FPIC3 + kk - 3], { bx, by, fz, sc, 1.5708, 1, hu, 1, 0, .5, 0, .8 }); L (bx - w.side * 1.5, by + 1.5 * sc, fz, 9, hu, .7);
            }
            for (int k = 0; k < 260; ++k)
            {
                const D z = w.zc + (ih (s, k, 1751) - .5) * 2 * w.rz, x = path (z) + w.side * (1.5 + ih (s, k, 1752) * 26); if (! inC (x, z) || w.dist (x, z) > -.6) continue; const int m = k % 3;
                if (m == 0) { const D h = .47 + (ih (s, k, 1753) - .5) * .5; PUSH (TI.fstake, { x, wl - .2, z, 1.1, 0, 1, h, .5, 0, ih (s, k, 1754), 0, 0 }); if (k % 15 == 0) L (x, wl + .15, z, 2.6, h, .3); }
                else { const D sc = .2 + .2 * ih (s, k, 1755); put (TI.pad, { x, wl + .004, z, sc, ih (s, k, 1756) * 6.28, 1, 0, 0, 0, ih (s, k, 1757), ih (s, k, 1758) }); if (m == 1) put (TI.lily, { x + sc * .3, wl + .01, z, sc, 0, 1, ih (s, k, 1759), 1, 0, ih (s, k, 1757), 0 }); }
            }
        }
    }
    // the festival pond: a brick edge all the way round, trees on its banks each lit its own colour, a lit fountain, small lights afloat, and row boats
    {
        const int sq = (int) std::floor (z0 / SEG);
        for (int s = sq - 2; s <= sq + 2; ++s)
        {
            const Water& w = *waterSeg (s); if (! w.on || ! w.fest) continue;
            const D zc = w.zc, cxw = w.cx (zc), pvz = zc + (ih (s, 6, 1630) - .5) * w.rz * .5, pvx = w.cx (pvz) - w.side * (w.rx + 3.8); const int N = (int) jsRound (6.283 * std::sqrt ((w.rx * w.rx + w.rz * w.rz) / 2) * 1.15 / .56); static const D RH[7] = { 0, .08, .36, .5, .62, .78, .9 }, RC[8] = { 0, .33, .62, .08, .47, .78, .55, .9 };
            auto FL = [&] (D px, D py, D pz, D r, D h, D g) { LT ({ px, py, pz, r, 8 + std::fmod (std::fmod (h, 1.0) + 1, 1.0) * .999, g, 0, .2 }); };
            auto rim = [&] (int k) { const D a = (D) k / N * 6.2832, ca = std::cos (a) * w.rx, sa = std::sin (a) * w.rz; D t = 1.6; for (; t > .1; t -= .02) { const D z = zc + sa * t; if (w.dist (w.cx (z) + ca * t, z) < .3) break; } const D z = zc + sa * t; return std::array<D, 2> { w.cx (z) + ca * t, z }; };
            for (int k = 0; k < N; ++k)
            {
                const D a = (D) k / N * 6.2832, ze = zc + std::sin (a) * w.rz * 1.15, xe = w.cx (ze) + std::cos (a) * w.rx * 1.15; if (xe < x0 - 8 || xe > x0 + CS + 8 || ze < z0 - 8 || ze > z0 + CS + 8) continue;
                const auto p = rim (k);
                if (inC (p[0], p[1]) && std::abs (p[0] - path (p[1])) > 1.4)
                {
                    const auto q = rim (k + 1); const D hh = height (p[0], p[1]), dd = std::hypot (q[0] - p[0], q[1] - p[1]), ya = std::atan2 (-(q[1] - p[1]), q[0] - p[0]);
                    if (dd < 1.6) for (int e = 0; e < 2; ++e) PUSH (TI.kerb, { (p[0] + q[0]) / 2, hh - .02 + e * .115, (p[1] + q[1]) / 2, std::max (.6, dd / 1.04), ya, 1, 0, 0, 0, ih (s, k * 2 + e, 1601), 0, .75 + ih (s, k * 2 + e, 1602) * .35 });
                }
                if (w.isd ? k % 6 == 1 : w.cp ? k % 2 == 1 : k % 8 == 3)
                {
                    const D ox = p[0] - cxw, oz = p[1] - zc, ol0 = std::hypot (ox, oz), ol = ol0 > 0 ? ol0 : 1, to = w.cp ? 3 + ((k >> 1) % 2) * 3.5 : 3, tx = p[0] + ox / ol * to, tz = p[1] + oz / ol * to; if (! inC (tx, tz) || std::abs (tx - path (tz)) < 4 || (! w.cp && std::hypot (tx - pvx, tz - pvz) < 5.5)) continue;
                    const D ty = height (tx, tz); if (H_wd < 1.5) continue;
                    static const int RK[4] = { 3, 4, 2, 0 }; const int kq = w.cp ? k >> 1 : k >> 3, kind = RK[kq % 4]; const D h = w.cp ? RC[((kq >> 2) * 3 + s) % 8] : ih (s, k, 1603) < WP.theme * 1.3 ? RH[(kq + s) % 7] : ih (s, k, 1604), cg = w.cp ? 1.5 : 1;
                    PUSH (TI.t[kind][(int) std::floor (ih (s, k, 1605) * 4) % 4], { tx, ty - .05, tz, (1.2 + ih (s, k, 1606) * .4) * (w.cp ? 1.35 : 1) * WQ.th, ih (s, k, 1607) * 6.28, 1, (D) kind, 0, 0, ih (s, k, 1608), 0, .85 + ih (s, k, 1609) * .25 });
                    const D sx = p[0] + ox / ol * 1.8, sz = p[1] + oz / ol * 1.8;
                    if (w.lz) { if (kq % 16 == 0) { const D lh = std::fmod (flzHue (s) + (ih (s, 44, 77) < .5 && (kq >> 4) % 2 == 1 ? .5 : 0), 1.), ly = height (sx, sz); PUSH (TI.f2[FLFAN], { sx, ly, sz, 1, std::atan2 (oz, -ox) + (ih (s, k, 2111) - .5) * .5, 1, lh, .5, .5 + ih (s, k, 2112) * .5, ih (s, k, 2113), 0, .012 }); FL (sx, ly + 1, sz, 4.4, lh, .7); } }       // round the laser pond the trees stand dark and every second one has a fan of lasers at its foot, aimed across the water
                    else if (w.isd) { if (kq % 2 == 0) FL (tx - ox / ol * 1.6, ty + 4.5, tz - oz / ol * 1.6, 11, h, 1.3); }
                    else { PUSH (TI.fspot, { sx, height (sx, sz), sz, 1, 0, 1, h, 1, 0, 0, 0, 0 }); FL (sx, ty + 1.5, sz, w.cp ? 8 : 6, h, .9 * cg); FL (tx, ty + 6 * WQ.th, tz, w.cp ? 11 : 8, h, .8 * cg); if (w.cp) { FL (tx, ty + 11 * WQ.th, tz, 10, h, 1.2); FL (tx - ox / ol * 1.6, ty + 3.5, tz - oz / ol * 1.6, 7, h, 1.1); } }
                }
            }
            {   // two works of light art in each pond; a pavilion on the far bank, and beams of light into the sky behind it
                const D wl = w.wl;
                auto P = [&] (int t, D px, D pz, D sc, D ya, D hu, D sp, D y) { if (inC (px, pz) && w.dist (px, pz) < -.5 && std::abs (px - path (pz)) > 2.2) PUSH (t, { px, y, pz, sc, ya, 1, hu, t == TI.f2[FORB] ? .2 : .8, 0, .5, 0, sp }); };
                auto L = [&] (D px, D py, D pz, D r, D hu, D g) { if (inC (px, pz)) FL (px, py, pz, r, hu, g); };
                int A[2]; A[0] = (int) std::floor (ih (s, 1, 1630) * 5) % 5; A[1] = (A[0] + 1 + (int) std::floor (ih (s, 2, 1630) * 4) % 4) % 5; if (w.cp && ! w.isd) A[1] = 0;
                for (int e = w.lz ? 2 : w.cp && ! w.isd ? 1 : 0; e < 2; ++e)
                {
                    const D fz = zc + (e ? .42 : -.32) * w.rz, fx = w.cx (fz) + w.side * w.rx * (w.cross ? (e ? .5 : -.5) : e ? .12 : -.15), h = ih (s, e + 3, 1630); const int a = A[e]; if (w.dist (fx, fz) > -2.5) continue;
                    if (a == 0) { P (TI.ffount, fx, fz, 1.2, 0, .55, .12, wl); L (fx, wl + 1.5, fz, 8, .55, 1); L (fx, wl + 4.5, fz, 6, .6, .7); }
                    else if (a == 1) { for (int k = 0; k < 7; ++k) { const D rz2 = fz + (k - 3) * 1.7; P (TI.f2[FRING], fx, rz2, .5 + .13 * k, 0, h + k * .07, 0, wl); if (k % 2 == 0) L (fx, wl + 1, rz2, 4.5, h + k * .07, .7); } }
                    else if (a == 2) { for (int k = 0; k < 10; ++k) { const D ox = fx + (ih (s, k, 1632) - .5) * 8, oz = fz + (ih (s, k, 1633) - .5) * 8, sc = .45 + ih (s, k, 1634) * 1.4, hu = h + (ih (s, k, 1635) < .5 ? 0 : .14); P (TI.f2[FORB], ox, oz, sc, 0, hu, 0, wl); if (k % 2 == 0) L (ox, wl + .5 * sc + .2, oz, 2.5 + 2.5 * sc, hu, .45); } }
                    else if (a == 3) { P (TI.f2[FLOTUS], fx, fz, 1.9, ih (s, 5, 1636) * 6, h, .3, wl); L (fx, wl + 1.3, fz, 7.5, h, 1); for (int k = 0; k < 5; ++k) { const D an = k * 1.2566 + h * 6, ox = fx + std::cos (an) * 3.6, oz = fz + std::sin (an) * 3.6; P (TI.f2[FLOTUS], ox, oz, .75, an, h + .12, .2, wl); L (ox, wl + .5, oz, 3, h + .12, .6); } }
                    else { P (TI.bpost, fx, fz - 3, 1, 0, 0, .9, wl - .5); P (TI.bpost, fx, fz + 3, 1, 0, 0, .9, wl - .5); P (TI.fneon[0], fx, fz - 3, 1, -1.5708, h, .33, wl + .35); P (TI.fneon[1], fx + .05, fz - 3, 1, -1.5708, h + .3, .2, wl + .9); L (fx, wl + 1.4, fz, 7, h, .9); }
                }
                if (! w.cp && inC (pvx, pvz) && w.dist (pvx, pvz) > 1.2) { const D py = std::max (height (pvx, pvz), wl + .15); PUSH (TI.f2[FPAV], { pvx, py, pvz, 1, w.side > 0 ? 0 : 3.14159, 1, -1, 1, 0, .5, 0, .9 }); LT ({ pvx, py + 2.3, pvz, 7.5, 3, .95, 0, .2 }); LT ({ pvx + w.side * 3, py + 1.2, pvz, 4, 3, .6, 0, .2 }); }
                { const D bx = pvx - w.side * 4.5, bz = pvz + 3.5; if (! w.cp && inC (bx, bz) && w.dist (bx, bz) > 1) { const D by = height (bx, bz), hb = ih (s, 7, 1630); PUSH (TI.f2[FBEAM], { bx, by, bz, 1, hb * 6.28, 1, hb, 1, 0, .5, 0, .5 }); FL (bx, by + 2, bz, 6, hb, .8); } }
            }
            if (w.isd) for (int k = 0; k < (int) w.isl2.size(); ++k)   // each island holds a lit tree, a work of light or another attraction, with shrubs round it and small lights at its edge
            {
                const auto& q = w.isl2[(size_t) k]; const D iz = q[1], ix = path (iz) + q[0], r = q[2]; if (ix < x0 - 8 || ix > x0 + CS + 8 || iz < z0 - 8 || iz > z0 + CS + 8) continue;
                static const D PR4[4] = { 0, .333, .66, .15 }; const D th = WQ.th, pr = PR4[(int) std::floor (ih (s, k, 2201) * 4) % 4], sg = q[0] > 0 ? 1 : -1; const int a = (k + (int) std::floor (ih (s, 0, 2202) * 5)) % 5; const D iy = height (ix, iz); const bool on = inC (ix, iz) && w.dist (ix, iz) > .4;
                for (int j = 0; j < 4 + (int) std::floor (r * 2); ++j)
                {
                    const int g = k * 16 + j; const D an = ih (s, g, 2203) * 6.28, rr = r * (.3 + ih (s, g, 2204) * .5), px = ix + std::cos (an) * rr / q[3], pz = iz + std::sin (an) * rr; if (! inC (px, pz) || w.dist (px, pz) < .25) continue;
                    const D py = height (px, pz), pk = ih (s, g, 2205);
                    if (j % 3 == 2) { PUSH (TI.fstake, { px, py, pz, 1, 0, 1, pr, 1, 0, ih (s, g, 2206), 0, 0 }); if (j % 6 == 2) FL (px, py + .4, pz, 2.6, pr, .35); }
                    else PUSH (pk < .35 ? TI.shrub : pk < .6 ? TI.fern : pk < .8 ? TI.plants[8] : TI.plants[7], { px, py, pz, (pk < .35 ? .7 : 1) * (.7 + ih (s, g, 2207) * .6), ih (s, g, 2208) * 6.28, 1, 0, 0, 0, ih (s, g, 2209), 0, .75 + ih (s, g, 2210) * .35 });
                }
                if (! on) continue;
                if (q[7] > .5)   // the big islands: tall, busy trees with strands and tubes of light hung in them
                {
                    static const D P2[4] = { .6, .333, 0, .15 }; const D S = 1.25 + ih (s, k, 2251) * .3, tS = S * th, p2 = P2[k % 4];
                    PUSH (TI.t[4][(int) std::floor (ih (s, k, 2252) * 4) % 4], { ix, iy - .05, iz, tS, ih (s, k, 2253) * 6.28, 1, 4, 0, 0, ih (s, k, 2254), 0, .9 }); PUSH (TI.ffib, { ix, iy + 4.2 * tS / 1.35, iz, 1.25 * S / 1.35, 0, 1, pr, 1, 0, ih (s, k, 2255), 0, .1 }); FL (ix, iy + 3, iz, 7, pr, .9); FL (ix, iy + 7 * tS / 1.35, iz, 8.5, p2, .8);
                    for (int j = 0; j < 2; ++j)
                    {
                        const int g = k * 8 + j; const D an = ih (s, g, 2256) * 6.28, px = ix + std::cos (an) * r * .45 / q[3], pz = iz + std::sin (an) * r * .45; if (! inC (px, pz) || w.dist (px, pz) < .8) continue;
                        const D py = height (px, pz), sc = (1 + ih (s, g, 2257) * .3) * th;
                        PUSH (TI.f2[j ? FLT2 : FLT0 + (int) std::floor (ih (s, g, 2258) * 3) % 3], { px, py - .05, pz, sc, ih (s, g, 2259) * 6.28, 1, 3, 0, 0, ih (s, g, 2260), 0, .9 }); PUSH (TI.fspot, { px + .8, py, pz + .3, 1, 0, 1, p2, 1, 0, 0, 0, 0 }); LT ({ px + .8, py + .35, pz + .3, 15, 11 + p2 * .999, 2.4, 0, .2 });
                        for (int e = 0; e < 4; ++e) { const D a2 = e * 1.57 + an; PUSH (TI.fmet[e % 2 ? 0 : 1], { px + std::cos (a2) * 1.5 * sc, py + (4 + e * .7) * sc, pz + std::sin (a2) * 1.5 * sc, 1, a2, 1, e % 2 ? pr : p2, 1, 0, ih (s, g * 4 + e, 2267), 0, .03 }); }
                        FL (px, py + 5 * sc, pz, 7, pr, .7);
                    }
                    continue;
                }
                if (a == 0 || r > 2.9) { const D sc = (.3 + r * .09) * th, sx = ix - sg * .7, sz = iz + .3; PUSH (TI.f2[FLT0 + (int) std::floor (ih (s, k, 2231) * 3) % 3], { ix, iy - .05, iz, sc, ih (s, k, 2232) * 6.28, 1, 3, 0, 0, ih (s, k, 2233), 0, .85 + ih (s, k, 2234) * .25 }); PUSH (TI.fspot, { sx, height (sx, sz), sz, 1, 0, 1, pr, 1, 0, 0, 0, 0 }); LT ({ sx, iy + .35, sz, 14, 11 + pr * .999, 2.6, 0, .2 }); }
                if (a == 1) { const D sc = 1.5 + r * .3; const int kk = (int) std::floor (ih (s, k, 2235) * 7) % 7; PUSH (kk < 3 ? TI.fpic[kk] : TI.f2[FPIC3 + kk - 3], { ix + (r > 2.9 ? sg * -1.2 : 0), iy, iz + (r > 2.9 ? 1.2 : 0), sc, 3.14159 + sg * .9, 1, ((int) std::floor (pr * 3 + .5) % 3) / 3.0, 1, 0, .5, 0, ih (s, k, 2236) < .4 ? -2.0 : -1.0 }); FL (ix - sg * 1.2, iy + 1.5 * sc, iz, 6.5, pr, .6); }
                else if (a == 2) { const int m = (int) std::floor (ih (s, k, 2237) * 3) % 3; PUSH (TI.f2[FNTREE0 + m], { ix, iy, iz, .5 + r * .08, ih (s, k, 2238) * 6.28, 1, pr, 1, 0, ih (s, k, 2239), 0, m ? .06 : .95 }); FL (ix, iy + 4, iz, 8, pr, .85); FL (ix - sg * 1.2, iy + 1, iz, 4.5, pr, .6); }
                else if (a == 3) { for (int j = 0; j < 5; ++j) { const int g = k * 16 + j; const D ox = ix + (ih (s, g, 2241) - .5) * r * .9 / q[3], oz = iz + (ih (s, g, 2242) - .5) * r * .9, sc = .4 + ih (s, g, 2243) * .9; if (w.dist (ox, oz) < .3) continue; const D oy = height (ox, oz); PUSH (TI.f2[FORB], { ox, oy, oz, sc, 0, 1, pr, .2, 0, .5, 0, 0 }); if (j % 2 == 0) FL (ox, oy + .5 * sc + .2, oz, 2.5 + 2.5 * sc, pr, .45); } }
                else if (a == 4 && r <= 2.9) { static const int RK2[4] = { 3, 4, 2, 0 }; const int kind = RK2[k % 4]; PUSH (TI.t[kind][(int) std::floor (ih (s, k, 2244) * 4) % 4], { ix, iy - .05, iz, (.45 + r * .08) * th, ih (s, k, 2245) * 6.28, 1, (D) kind, 0, 0, ih (s, k, 2246), 0, .9 }); for (int j = 0; j < 3; ++j) { const D an = j * 2.1 + ih (s, k, 2247) * 6; PUSH (TI.fmet[j % 2 ? 0 : 1], { ix + std::cos (an) * 1.1, iy + 2.6 + j * .4, iz + std::sin (an) * 1.1, 1, an, 1, pr, 1, 0, ih (s, k * 4 + j, 2248), 0, .03 }); } FL (ix, iy + 3, iz, 7, pr, .8); }
            }
            for (int k = 0; k < (w.isd ? 160 : w.cp ? 0 : 60); ++k) { const D z = zc + (ih (s, k, 1612) - .5) * 2.4 * w.rz, x = w.cx (z) + (ih (s, k, 1611) - .5) * 2.4 * w.rx; if (! inC (x, z) || w.dist (x, z) > -.6) continue; const D h = ih (s, k, 1613) < WP.theme * 1.3 ? .47 + (ih (s, k, 1614) - .5) * .1 : ih (s, k, 1614); PUSH (TI.fstake, { x, w.wl - .2, z, 1.1, 0, 1, h, .5, 0, ih (s, k, 1615), 0, 0 }); if (k % 5 == 0) FL (x, w.wl + .15, z, 2.6, h, .3); }
            for (int k = 0; k < (w.cp ? 0 : 3); ++k)
            {
                const D z = zc + (ih (s, k, 1622) - .5) * 1.2 * w.rz, x = w.cx (z) + (ih (s, k, 1621) - .5) * 1.2 * w.rx; if (! inC (x, z) || w.dist (x, z) > -1.5 || std::abs (x - path (z)) < 4.5) continue;
                const D yaw = ih (s, k, 1623) * 6.28, bs = .85 + ih (s, k, 1624) * .3; PUSH (TI.boat, { x, w.wl - .07, z, bs, yaw, 1, ih (s, k, 1625), 0, 0, ih (s, k, 1626), 0, .7 + ih (s, k, 1627) * .4 });
                const D bx = x + std::cos (yaw) * 1.04 * bs, bz = z - std::sin (yaw) * 1.04 * bs, by = w.wl - .07 + 1.2 * bs; PUSH (TI.lantern, { bx, by, bz, .26, 0, 1, 0, 1, 0, ih (s, k, 1628), 0, 0 }); LT ({ bx, by + .1, bz, 3.6, 3, .8, 0, .15 });
            }
        }
    }
    // dragonflies over water, frogs on the pads, bats in the gaps, boughs arching over the path
    {
        const int sq = (int) std::floor (z0 / SEG);
        for (int s = sq - 2; s <= sq + 2; ++s)
        {
            const Water& w = *waterSeg (s); if (! w.on) continue;
            const int n = (int) jsRound (8 * std::min (4.0, std::max (1.0, (w.box[2] - w.box[0]) * (w.box[3] - w.box[1]) / 260)));
            for (int k = 0; k < n; ++k)
            {
                const D x = mix (w.box[0], w.box[2], ih (s, k, 701)), z = mix (w.box[1], w.box[3], ih (s, k, 702)); if (x < x0 || x >= x0 + CS || z < z0 || z >= z0 + CS || w.dist (x, z) > .6) continue;
                put (TI.dfly, { x, w.wl + .45 + ih (s, k, 703) * 1.1, z, .1 + ih (s, k, 704) * .05, 0, 1, ih (s, k, 705), 1, 1.3, ih (s, k, 706), ih (s, k, 707) * .8 });
            }
        }
        if (R2() < .15) put (TI.bat, { x0 + r2 (2, 14), hAt (x0 + 8, z0 + 8) + r2 (6.5, 10), z0 + r2 (2, 14), r2 (.2, .3), 0, 1, 0, 0, r2 (5, 8), R2(), r2 (0, .8) });
        for (auto& t : trees)
        {
            const D dx = path (t.z) - t.x, ad = std::abs (dx); if (ad < 2.4 || ad > 7 || t.trk > WP.treeD || R2() > .4) continue;
            const D mh = MESH[(size_t) t.ty].H, H = (mh != 0 ? mh : 9) * t.sc, by = r2 (4.4, 6.6); if (H < by + 1.5) continue;
            const int bt = TI.bough[R2() < .5 ? 0 : 1]; const D bs = r2 (.85, 1.15) * std::min (1.25, (ad + 3.5) / 7), byaw = (dx > 0 ? 0 : 3.14159) + r2 (-.35, .35), brk = R2(), btn = R2() * .8; r2 (.6, 1);
            put (bt, { t.x, t.by + by, t.z, bs, byaw, 1, 0, 0, 0, brk, btn });
        }
    }
    // the canopy: slabs of high leaves with gaps between them
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 4; ++i)
    {
        const D x = x0 + (i + R()) * 4; const D z = z0 + (j + R()) * 4; const D mk = fbm (x * .05, z * .05, 33, 2), pt = std::min (1.0, placeAt (x, z, .5).tree), q1 = R(), q2 = R(), q3 = R(), q4 = R();
        if (mk < .46 || q1 > pt || gard (x, z)) continue;
        PUSH (TI.canopy[q2 < .5 ? 0 : 1], { x, hAt (x, z) + 8.5 + q3 * 4.5, z, .9 + q4 * .6, q2 * 6.28, 1, 0, 0, 0, q1, q3 * .999, .6 + q4 * .4 });
    }
    // landmarks
    for (auto& lm : LMS)
    {
        Rng Q (lm.seed); auto q = [&] (D a, D b) { const D v = Q(); return a + (b - a) * v; };
        auto pin = [&] (int t, const std::array<D, 11>& a) { const D sd = Q(); if (inC (a[0], a[2])) PUSH (t, { a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], sd, a[9], a[10] }); };
        auto lt = [&] (D x, D y, D z, D r, D hue, D g, D cr) { if (inC (x, z)) LT ({ x, y, z, r, hue, g, 0, cr }); };
        if (lm.type == 0)
        {
            const int n = 13 + (int) std::floor (Q() * 6); const D rad = q (2.8, 3.6); const int kind = (int) std::floor (Q() * 8); const D hue = Q(); const Shape& m = MESH[(size_t) TI.m[kind]];
            for (int k = 0; k < n; ++k)
            {
                const D a = (D) k / n * 6.283 + q (-.1, .1), x = lm.x + std::cos (a) * rad, z = lm.z + std::sin (a) * rad, H = q (.5, .95); if (std::abs (x - path (z)) < .75) continue;
                const D y = height (x, z); pin (TI.m[kind], { x, y, z, H, a, q (.9, 1.2), hue, q (.8, 1), q (0, .2), 0, Q() }); lt (x, y + H * m.ys * .9, z, .55 + H * 3.5, hue, .7, H * m.R);
            }
            lt (lm.x, height (lm.x, lm.z) + .4, lm.z, 4.5, hue, .3, .5);
        }
        else if (lm.type == 1)
        {
            const int n = 7 + (int) std::floor (Q() * 3); const D rad = q (4, 5);
            for (int k = 0; k < n; ++k)
            {
                const D a = (D) k / n * 6.283 + q (-.12, .12), x = lm.x + std::cos (a) * rad, z = lm.z + std::sin (a) * rad, sc = q (2.2, 3.3); if (std::abs (x - path (z)) < 1.4) continue;
                const int rt = Q() < .5 ? TI.rock[0] : TI.rock[1]; pin (rt, { x, height (x, z) + sc * .1, z, sc, q (0, 6.28), q (.3, .42), 0, 0, 0, 0, q (.8, 1.1) });
            }
            lt (lm.x, height (lm.x, lm.z) + .5, lm.z, 5, 2, .7, .3);
        }
        else if (lm.type == 2)
        {
            const D sd = Q() < .5 ? -1 : 1, x = lm.x + sd * q (5.2, 6.6), z = lm.z, sc = q (2.3, 2.9); const int var = Q() < .5 ? 0 : 1; const D yaw = q (0, 6.28), by = height (x, z) - .25, hue = Q(); const int kind = (int) std::floor (Q() * 8);
            pin (TI.t[0][var], { x, by, z, sc, yaw, 1, 0, 0, 0, 0, q (.85, 1.1) }); pin (TI.iv[0][var][1], { x, by, z, sc, yaw, 1, hue, 1, 0, 0, Q() });
            lt (x - sd * 2.6, by + 2, z, 5, 7 + hue * .999, .5, .5); lt (x - sd * 2.6, by + 5.5, z, 5, 7 + hue * .999, .4, .5);
            for (int k = 0; k < 26; ++k)
            {
                const D a = q (0, 6.28), d = sc * q (1.5, 2.6), px = x + std::cos (a) * d, pz = z + std::sin (a) * d; if (std::abs (px - path (pz)) < .6) continue;
                pin (TI.m[kind], { px, height (px, pz), pz, q (.12, .45), a, q (.9, 1.2), hue, q (.7, 1), q (0, .3), 0, Q() });
            }
            lt (x + sd * -2.5, by + 1.2, z, 5.5, hue, .45, .4); lt (x, by + 1, z + 3, 4, hue, .3, .4); lt (x, by + 1, z - 3, 4, hue, .3, .4);
        }
        else if (lm.type == 3)
        {
            const D sd = Q() < .5 ? -1 : 1, x = lm.x + sd * q (3.8, 4.8), z = lm.z, lsc = q (2.5, 3.1), lyaw = 1.5708 + q (-.22, .22), lby = height (x, z) - .12 * lsc; const Shape& m = MESH[(size_t) TI.log];
            const D cy = std::cos (lyaw), sy = std::sin (lyaw), hue = Q(); const int kd = (int) std::floor (Q() * 8), bk = (int) std::floor (Q() * 4);
            pin (TI.log, { x, lby, z, lsc, lyaw, 1, 0, 0, 0, 0, q (.8, 1.05) });
            for (int k = 0; k < 170; ++k)
            {
                const D tt = q (.03, .97); const auto o = m.pt (tt); const D ph = q (-2.1, 2.1); const bool top = std::abs (ph) < .8; const D r3 = o[3] * (top ? .9 : .95), lx = o[0], ly = o[1] + r3 * std::cos (ph), lz = o[2] + r3 * std::sin (ph);
                const D X = x + (cy * lx + sy * lz) * lsc, Z = z + (-sy * lx + cy * lz) * lsc, Y = lby + ly * lsc, hh = std::fmod (hue + q (-.05, .05) + 1, 1.0);
                if (top)
                {
                    int mk; if (Q() < .7) mk = kd; else mk = (int) std::floor (Q() * 8);
                    const D s0 = q (.14, .5), sa = Q(), sb = Q();
                    pin (TI.m[mk], { X, Y, Z, s0 * (.6 + .8 * sa * sb), q (0, 6.28), 1, hh, q (.6, .95), 0, 0, Q() });
                }
                else
                {
                    const D sg = ph > 0 ? 1 : -1, wa = std::atan2 (cy * sg, sy * sg) + q (-.5, .5);
                    int bb; if (Q() < .6) bb = bk; else bb = (int) std::floor (Q() * 4);
                    pin (TI.b[bb], { X, Y, Z, q (.12, .34), 1.5708 - wa, 1, hh, q (.6, .95), 0, 0, Q() });
                }
            }
            for (D tt : { .12, .37, .62, .87 }) { const auto o = m.pt (tt); lt (x + (cy * o[0] + sy * o[2]) * lsc, lby + (o[1] + o[3] + .3) * lsc, z + (-sy * o[0] + cy * o[2]) * lsc, 3.4, hue, .5, .4); }
        }
        else
        {
            const D y = height (lm.x, lm.z); pin (TI.arch, { lm.x, y, lm.z, q (1, 1.15), q (-.25, .25), 1, 0, 0, 0, 0, q (.8, 1.05) });
            lt (lm.x - 3.2, y + .6, lm.z + 1.5, 4.5, 2, .6, .3); lt (lm.x + 3.2, y + .6, lm.z + 1.5, 4.5, 2, .6, .3);
            for (int k = 0; k < 5; ++k)
            {
                const D vx = lm.x + q (-2.6, 2.6), top = y + 6.1 - std::abs (vx - lm.x) * .5, L = q (1.2, 2.6), h2 = Q(), vz = lm.z + q (-.4, .4);
                pin (TI.vine, { vx, top, vz, L, q (0, 6.28), 1 / L, h2, q (.7, 1), 0, 0, 0 }); lt (vx, top - L - .05, vz, 2.4, 4 + h2 * .999, .45, .06);
            }
        }
    }
    // grass, blade by blade, thick on moss and at the banks, reeds in the shallows
    float gcell[16] = {};
    for (int k = 0; k < 9200; ++k)
    {
        const D x = x0 + R() * CS; const D z = z0 + R() * CS; const size_t w = wAt (x, z); const D d = W[w + 2], q1 = R(), q2 = R(), q3 = R(), q4 = R();
        if (d < -.3 || (! CB.empty() && vilD (x, z) < -.15)) continue;
        const D dens = d < .35 ? .95 : .3 + W[w] * .7 + W[w + 1] * .8 - W[w + 3] * 1.1 + (isP (z, 7) ? .45 : 0); if (q1 > dens) continue;
        const bool reed = d < .3 && q2 < .3 && std::abs (x - path (z)) > 1.6; if (d < .3 && ! reed && std::abs (x - path (z)) < 1.2 && q3 > .3) continue;
        const D sc = reed ? .7 + q3 * .9 : (.16 + q3 * .22) * (1 + W[w + 1] * .6 + W[w] * .25); const D rk = R(), vr = std::fmod (q3 * 7.13 + q4 * 3.7, 1.0);
        const int gt = TI.grass[reed || rk < .3 || vr < .45 ? (q4 < .5 ? 0 : 1) : vr < .6 ? 2 : vr < .78 ? 3 : vr < .9 ? 4 : 5];
        put (gt, { x, hAt (x, z), z, sc, q2 * 6.28, reed ? .9 : 1 + q4, 0, 0, 0, rk, reed ? -.3 - q4 * .3 : q4 });
        if (LR < .6) gcell[std::min (3, (int) std::floor ((z - z0) / 4)) * 4 + std::min (3, (int) std::floor ((x - x0) / 4))]++;
    }
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 4; ++i)
    {
        const D n = gcell[j * 4 + i]; if (n < 8) continue; const D x = x0 + i * 4 + .6 + ih (cx * 4 + i, cz * 4 + j, 1401) * 2.8, z = z0 + j * 4 + .6 + ih (cx * 4 + i, cz * 4 + j, 1402) * 2.8;
        LT ({ x, hAt (x, z) + .5, z, 6.2, 6, std::min (1.0, n / 160) * .34, 0, 1.1 });
    }
    // lily pads and lilies
    const int s0 = (int) std::floor (z0 / SEG);
    for (int s = s0 - 2; s <= s0 + 2; ++s)
    {
        const Water& w = *waterSeg (s);
        const int am = w.on ? (int) jsRound (std::min (5.0, std::max (1.0, (w.box[2] - w.box[0]) * (w.box[3] - w.box[1]) / 260)) * (w.murk != 0 ? 1.7 : 1)) : 1;
        auto out = [&] (D x, D z) { return x < x0 || x >= x0 + CS || z < z0 || z >= z0 + CS; };
        if (w.on) for (int k = 0; k < 36 * std::min (2, am); ++k)
        {
            const D x = mix (w.box[0], w.box[2], ih (s, k, 401)), z = mix (w.box[1], w.box[3], ih (s, k, 402)); if (out (x, z) || w.dist (x, z) > 1.2 || (w.big == 4 && w.dist (x, z) < -2.5)) continue;
            vine (x, z, w.wl + 6 + ih (s, k, 403) * 3.5, w.wl + .9 + ih (s, k, 404) * 2.6, ih (s, k, 405) * .9);
        }
        if (w.on && w.spring) for (int k = 0; k < 340; ++k)   // springs: water weed on the bottom, boulders round the rim
        {
            const D x = mix (w.box[0], w.box[2], ih (s, k, 1071)), z = mix (w.box[1], w.box[3], ih (s, k, 1072)); if (out (x, z)) continue; const D d = w.dist (x, z);
            if (d < -.5) { if (k % 3) PUSH (TI.grassW[k % 2 ? 1 : 0], { x, height (x, z) - .03, z, .45 + ih (s, k, 1073) * .6, ih (s, k, 1074) * 6.28, 1, .3 + ih (s, k, 1075) * .15, 0, 0, ih (s, k, 1076), 0, ih (s, k, 1077) }); }
            else if (d > .15 && d < 1.4 && k < 70 && std::abs (x - path (z)) > 1.4) { const D sc = .3 + ih (s, k, 1078) * .6; PUSH (TI.rockR[k % 2 ? 1 : 0], { x, height (x, z) - sc * .3, z, sc, ih (s, k, 1079) * 6.28, .8 + ih (s, k, 1080) * .4, 0, 0, 0, ih (s, k, 1081), 0, .75 + ih (s, k, 1082) * .3 }); }
        }
        if (! w.on || ! w.pond || w.spring) continue;
        const bool LK = w.big == 4, GP = w.garden;
        if (GP) for (int k = 0; k < 90; ++k)      // a garden pond: boulders at the rim, flowering shrubs and big leaves standing round it
        {
            const D x = mix (w.box[0] - 3, w.box[2] + 3, ih (s, k, 1411)), z = mix (w.box[1] - 3, w.box[3] + 3, ih (s, k, 1412)); if (out (x, z)) continue;
            const D d = w.dist (x, z), pk = ih (s, k, 1413), a = ih (s, k, 1414); if (d < .3 || d > 2.8 || std::abs (x - path (z)) < 2.3) continue; const D y = height (x, z);
            if (pk < .3) { if (d > 1.3) PUSH (TI.rhod[k % 2], { x, y - .03, z, .7 + a * .6, a * 6.28, 1, ih (s, 7, 1415) + (ih (s, k, 1416) < .3 ? .45 : 0), .25, 0, a, 0, .8 + a * .3 }); }
            else if (pk < .55) { if (d < 1.1) PUSH (TI.rockR[k % 2], { x, y - .08, z, .22 + a * .3, a * 6.28, .8 + a * .4, 0, 0, 0, a, 0, .8 + a * .3 }); }
            else if (pk < .8) PUSH (TI.plants[pk < .68 ? 0 : 8], { x, y, z, .6 + a * .4, a * 6.28, 1, 0, 0, 0, a, 0, .75 + a * .4 });
            else PUSH (TI.grass[3], { x, y, z, .8 + a * .4, a * 6.28, 1, 0, 0, 0, a, 0, .75 + a * .4 });
        }
        for (int k = 0; k < 9 * am; ++k)
        {
            const D x = mix (w.box[0], w.box[2], ih (s, k, 301)), z = mix (w.box[1], w.box[3], ih (s, k, 302)); if (out (x, z) || w.dist (x, z) > -.7) continue;
            const D sc = .2 + .12 * ih (s, k, 303); put (TI.lantern, { x, w.wl - .02, z, sc, 0, 1, 0, 1, 0, ih (s, k, 304), 0 }); LT ({ x, w.wl + sc * .6, z, 2.6, 3, .7, ih (s, k, 304), .15 });
        }
        if (LK) for (int k = 0; k < 900; ++k)
        {
            const D x = mix (w.box[0], w.box[2], ih (s, k, 221)), z = mix (w.box[1], w.box[3], ih (s, k, 222)); if (out (x, z) || w.dist (x, z) > -.5 || std::abs (x - path (z)) < 1.1) continue;
            const D fs = .16 + .2 * ih (s, k, 223), fh = w.sky ? 8 + ih (s, k, 224) * .1 : ih (s, k, 224); put (TI.lily, { x, w.wl + .012, z, fs, 0, 1, fh, 1, 0, ih (s, k, 225), 0 });
            if (ih (s, k, 226) < .22) LT ({ x, w.wl + .14, z, 1.7, fh, .2, ih (s, k, 225), .1 });
        }
        for (int k = 0; k < 70 * (LK ? 18 : GP ? 5 : am); ++k)
        {
            const D x = mix (w.box[0], w.box[2], ih (s, k, 201)), z = mix (w.box[1], w.box[3], ih (s, k, 202)); if (out (x, z)) continue;
            const D d = w.dist (x, z); if (d > -.35 || (LK && std::abs (x - path (z)) < 1.2)) continue;
            const D sc = (.14 + .2 * ih (s, k, 203)) * (LK ? 1.4 : 1); put (TI.pad, { x, w.wl + .004, z, sc, ih (s, k, 204) * 6.28, 1, 0, 0, 0, ih (s, k, 205), ih (s, k, 206) });
            if (sc > .2 && ih (s, k, 209) < .22) put (TI.frog, { x, w.wl + .012, z, .2 + ih (s, k, 210) * .12, ih (s, k, 211) * 6.28, 1, ih (s, k, 212), 1, 0, ih (s, k, 213), ih (s, k, 214) * .8 });
            if (ih (s, k, 207) < (LK ? .5 : GP ? .6 : .3))
            {
                put (TI.lily, { x + sc * .3, w.wl + .01, z, sc * (LK ? 1 : .8), 0, 1, ih (s, k, 208), 1, 0, ih (s, k, 205), 0 });
                if (! LK || ih (s, k, 216) < .3) LT ({ x + sc * .3, w.wl + .12, z, LK ? 1.7 : 1.1, ih (s, k, 208), LK ? .2 : .16, ih (s, k, 205), .1 });
            }
        }
    }
    if (WP.theme > 0)
    {
        auto TH = [&] (D h, D x, D z) { const D* p = placeAt (x, z, .5).th; return h + WP.theme * (p[0] + (h - .5) * p[1] - h); };
        std::vector<int> themed; for (int k = 0; k < 8; ++k) themed.push_back (TI.m[k]); for (int k = 0; k < 4; ++k) themed.push_back (TI.b[k]);
        for (int t : { TI.flower, TI.moth, TI.bfly, TI.lily, TI.plants[1] }) themed.push_back (t);
        for (int t : themed) { auto& a = c.inst[(size_t) t]; for (size_t i = 0; i < a.size(); i += 12) if (a[i + 6] < 7.5f) a[i + 6] = (float) TH (a[i + 6], a[i], a[i + 2]); }
        auto& L = c.lights; for (size_t i = 0; i < L.size(); i += 8) { if (L[i + 4] < 1.5f) L[i + 4] = (float) std::min (1.49, TH (L[i + 4], L[i], L[i + 2])); else if (L[i + 4] >= 10.f && L[i + 4] < 10.9995f) { const D h = TH (L[i + 4] - 10, L[i], L[i + 2]); L[i + 4] = (float) (10 + (h - std::floor (h)) * .999); } }
        if (WP.theme > .25)      // what glows in the village glows amber to yellow
        {
            auto VW = [&] (D x, D z) { return &placeAt (x, z, .5) == &PLACES[7]; };
            auto wh = [] (D h) { D f = std::fmod (h * 7.31, 1.0); if (f < 0) f += 1; return 8.065 + f * .085; };
            std::vector<int> warmT; for (int k = 0; k < 8; ++k) warmT.push_back (TI.m[k]); for (int k = 0; k < 4; ++k) warmT.push_back (TI.b[k]); warmT.push_back (TI.flower); warmT.push_back (TI.plants[1]);
            for (int t : warmT) { auto& a = c.inst[(size_t) t]; for (size_t i = 0; i < a.size(); i += 12) if (a[i + 6] < 7.5f && VW (a[i], a[i + 2])) a[i + 6] = (float) wh (a[i + 6]); }
            for (size_t i = 0; i < L.size(); i += 8)
            {
                if (L[i + 4] < 1.5f) { if (VW (L[i], L[i + 2])) { L[i + 4] = (float) wh (L[i + 4]); L[i + 7] = -L[i + 7]; } }
                else if (L[i + 4] >= 4.9995f && L[i + 4] < 7.9995f && VW (L[i], L[i + 2])) { const float k = L[i + 4]; if (k < 5.5f) L[i + 4] = 3; else if (k < 6.5f) L[i + 5] = 0; else { L[i + 4] = (float) wh (k - 7); L[i + 5] *= .5f; } }
                else if (L[i + 4] >= 10.f && L[i + 4] < 10.9995f && VW (L[i], L[i + 2])) { L[i + 4] = (float) wh (L[i + 4] - 10); L[i + 5] *= .7f; }
            }
        }
    }
    return cp;
}

std::vector<std::pair<int, int>> chunkSet (D camZ)
{
    std::vector<std::pair<int, int>> keys;
    for (int cz = (int) std::floor ((camZ - 12) / CS); cz <= (int) std::floor ((camZ + 110) / CS); ++cz)
    {
        const D px = path (cz * CS + CS / 2.0); D hw = 27 * wideK;
        {
            const D zm = cz * CS + CS / 2.0; const int s5 = (int) std::floor (zm / SEG);
            for (int q = s5 - 3; q <= s5 + 3; ++q) { if (q < 1) continue; const Water& w = *waterSeg (q); if (w.on && (w.big == 4 || w.fest || w.vlk) && std::abs (zm - w.zc) < w.rz + 16) hw = (w.isd ? 94 : w.fest ? 50 : 46) * wideK; }
        }
        for (int cx = (int) std::floor ((px - hw) / CS); cx <= (int) std::floor ((px + hw) / CS); ++cx) keys.push_back ({ cx, cz });
    }
    return keys;
}
