// Forest: the land. One height function, and a water body for each stretch of the walk (port of 02_world.js).
// This file is included inside the body of Forest::Engine.

struct WorldParams { D pud = 0, wbig = .5, theme = .7, hills = .45, mounds = .6, wind = .5, wfreq = .6, wmix = .5, tmush = .5, clog = .5, treeD = 1, plen = .4, lm = .5; int place = 0, wpick = 0, ench = 0, pgeo = 1; } WP;
int SEG = 56;

D path (D z)   { return (std::sin (z * .045) * 3.2 + std::sin (z * .019 + 1.3) * 5.5 + std::sin (z * .083 + 2.1) * 1.5) * WP.wind * 1.4 + fwig (z); }
// the light festival: its path winds more and rolls over low hills
D fwig (D z)  { const D f = placeW (z, 14), b = placeW (z, 15), v = placeW (z, 7); return (v > 0 ? v * ((std::sin (z * .15 + .9) * 2.1 + std::sin (z * .33 + .2) * .8) * .6 + 9 * std::sin (3.14159265 * z / SEG)) : 0) + (f > 0 ? f * ((std::sin (z * .17 + .6) * 2.3 + std::sin (z * .31) * .9) * .55 + 13 * std::sin (3.14159265 * z / SEG) + fisT (z) + ftwT (z)) : 0) + (b > 0 ? b * (std::sin (z * .12 + 1.1) * 3.6 + std::sin (z * .27 + .4) * 1.4) : 0); }
// the festival path swings from side to side, once round each pond
D fweave (D z) { const D f = placeW (z, 14); return f > 0 ? f * 13 * std::sin (3.14159265 * z / SEG) : 0; }
D fhill (D z) { const D f = placeW (z, 14); return f > 0 ? f * (std::sin (z * .047 + 1.3) * 2.4 + std::sin (z * .085 + 2) * 1.3 + std::sin (z * .21 + .5) * .45) : 0; }
// festival hills beside the path: mounds and high ground rise a few metres off the way, never on the pond's side, so the path runs in gullies and round hills
// the leafy trail: how far into it z is (0 outside, 1 well inside), and the banks that roll gently up from both sides of its path
D flfW (D z) { const int s = (int) std::floor (z / SEG); if (! fleafSeg (s)) return 0; const D zl = z - s * SEG; return sstep (0, 6, zl) * (1 - sstep (SEG - 6, SEG, zl)); }
D fbank (D x, D z) { const D w = flfW (z); return w > 0 ? w * 1.25 * sstep (.9, 4.8, std::abs (x - path (z))) : 0; }
D fmound (D x, D z)
{
    const D f = placeW (z, 14); if (f <= 0) return 0;
    const int s = (int) std::floor (z / SEG), sL = flakeSeg (s) ? s : flakeSeg (s - 1) ? s - 1 : -1; const D sdF = sL >= 0 ? (ih (sL + 7000, 3, 1701) < .5 ? 1 : -1) : s % 2 ? -1 : 1, X = x - path (z), zl = z - s * SEG; const bool im = fimmSeg (s), cross = sL < 0 && (ih (s, 38, 77) < .45 || fcpSeg (s) || fdrSeg (s));
    const D one = cross ? (fisSeg (s) ? sstep (50, 60, std::abs (X)) : sstep (26, 36, std::abs (X))) : std::max (sstep (4, 14, X * sdF), sstep (36, 46, -X * sdF)), a = fisAt (s) >= 0 ? mix (sstep (4, 14, std::abs (X)), sstep (92, 102, std::abs (X)), sstep (2, 8, fisAt (s) == s ? zl : SEG - zl)) : (fdrA (s) || fdrSeg (s)) ? mix (sstep (4, 14, std::abs (X)), sstep (36, 48, std::abs (X)), sstep (2, 8, fdrA (s) ? zl : SEG - zl)) : mix (sstep (4, 14, std::abs (X)), one, sstep (2, 8, std::min (zl, SEG - zl))), n0 = vnoise (x * .04, z * .04, 61), n = im ? .42 + .58 * n0 : n0;
    return f * (im ? sstep (3.4, 11, std::abs (X)) : a) * n * std::sqrt (n) * 10 * .95;
}
// the village: its way swings round its ponds and rolls over low hills; hills and gullies lie a few metres off the way, so some houses stand high and others sit down in a hollow
D vweave (D z) { const D f = placeW (z, 7); return f > 0 ? f * 9 * std::sin (3.14159265 * z / SEG) : 0; }
D vhill (D z) { const D f = placeW (z, 7); return f > 0 ? f * (std::sin (z * .052 + .4) * 2.1 + std::sin (z * .097 + 1.7) * 1.1 + std::sin (z * .19 + .8) * .4) : 0; }
D vmound (D x, D z) { const D f = placeW (z, 7); if (f <= 0) return 0; return f * sstep (4.5, 15, std::abs (x - path (z))) * (vnoise (x * .045, z * .045, 71) - .4) * 9; }
// places that shape their own ground (village, gardens, light festival) keep to their own hills: the Hills and Mounds faders do not act there
D ownW (D z)
{
    auto o = [this] (D q) { const int p = placeId (q); return (p == 7 || p == 13 || p == 14) ? 1.0 : 0.0; };
    const D L = placeLen(), f = z / L, i = std::floor (f), u = (f - i) * L, B = 11, c = o (i);
    if (u < B) return mix (o (i - 1), c, sstep (-B, B, u));
    if (u > L - B) return mix (c, o (i + 1), sstep (-B, B, u - L));
    return c;
}
D hillsAt (D z) { const D o = ownW (z); return o > 0 ? mix (WP.hills, .45, o) : WP.hills; }
D moundsAt (D z) { const D o = ownW (z); return o > 0 ? mix (WP.mounds, .5, o) : WP.mounds; }
D baseH (D x, D z)
{
    return ((vnoise (x * .035, z * .035, 1) - .5) * 4.2 + (vnoise (x * .09, z * .09, 2) - .5) * 1.4 + (vnoise (z * .0065, .5, 3) - .5) * 5.5) * hillsAt (z) * 1.6 - gdip (x, z) + fhill (z) - 3.6 * ftwW (z) + fmound (x, z) * (1 - .7 * ftwW (z)) + fbank (x, z) + vhill (z) + vmound (x, z);
}
// the gardens step down in terraces of 8 m: a flat, then a flight of 4 to 10 timber steps on the path and planted walls beside it; the ground keeps its lower level afterwards
static constexpr D GTL = 8, GSR = .45, GSH = .18;
struct GardT { bool ok = false; int i = 0, k = 0, key = 0, kmax = 0, n = 4, T = 1; D u = 0, z0 = 0, e = 0, fl = 8; };
int gsteps (int i, int k) const { return 4 + (int) std::floor (ih (i * 64 + k, 3, 1305) * 7); }
GardT gardT (D z)
{
    GardT t; const D L = placeLen(), i = std::floor (z / L); if (i < 1 || placeId (i) != 13) return t;
    const D zl = z - i * L, k = std::floor (zl / GTL);
    t.ok = true; t.i = (int) i; t.k = (int) k; t.u = zl - k * GTL; t.z0 = i * L + k * GTL; t.key = t.i * 64 + t.k; t.kmax = (int) std::floor (.8 * L / GTL); t.e = zl / L;
    t.n = gsteps (t.i, t.k); t.fl = t.k < t.kmax ? GTL - t.n * GSR : GTL; t.T = (int) std::ceil (t.n / 4.0); return t;
}
std::unordered_map<int, std::vector<D>> gcumC; std::vector<D> gcum { 0.0 };
const std::vector<D>& gcumT (int i)
{
    auto it = gcumC.find (i); if (it != gcumC.end()) return it->second;
    const int kmax = (int) std::floor (.8 * placeLen() / GTL); std::vector<D> c { 0.0 }; for (int k = 0; k < kmax; ++k) c.push_back (c[(size_t) k] + gsteps (i, k) * GSH);
    return gcumC.emplace (i, std::move (c)).first->second;
}
D gdrop (int i)      // the drops of all the gardens before this place
{
    while ((int) gcum.size() <= i) { const int n = (int) gcum.size(); D add = 0; if (n - 1 >= 1 && placeId (n - 1) == 13) add = gcumT (n - 1).back(); gcum.push_back (gcum[(size_t) n - 1] + add); }
    return gcum[(size_t) std::max (0, i)];
}
D gtierU (const GardT& t, int j) const { return t.fl + (j + .5) / t.T * t.n * GSR; }      // where the j-th retaining wall of a flight stands
D gdip (D x, D z)
{
    const D base = gdrop ((int) std::floor (z / placeLen())); const GardT t = gardT (z); if (! t.ok) return base;
    const std::vector<D>& c = gcumT (t.i); if (t.k >= t.kmax) return base + c[(size_t) t.kmax];
    const D onp = 1 - sstep (1.3, 1.8, std::abs (x - path (z))), fp = sat ((t.u - t.fl) / (t.n * GSR)); D ft = 0;
    for (int j = 0; j < t.T; ++j) { const D uj = gtierU (t, j); ft += sstep (uj - .15, uj + .15, t.u); }
    return base + c[(size_t) t.k] + t.n * GSH * mix (ft / t.T, fp, onp);
}
// each terrace is one kind of garden, never the same twice running, with its own beds
struct GBed { D off, z, rx, rz; int st, ed, sq, id; D hue; };
int gkind (const GardT& t) { return ih (t.key, 2, 1301) < .22 ? 3 : ((int) std::floor (ih (t.i, 7, 1301) * 8) + t.k * 3 + (ih (t.key, 1, 1301) < .3 ? 1 : 0)) % 8; }
std::unordered_map<int, std::vector<GBed>> gbCache;
const std::vector<GBed>& gbeds (const GardT& t)
{
    auto it = gbCache.find (t.key); if (it != gbCache.end()) return it->second;
    std::vector<GBed> b; auto r = [&] (int n) { return ih (t.key, n, 1310); }; const int gk = gkind (t);
    const D fs = t.fl / 7; auto add = [&] (D off, D u, D rx, D rz0, int st, int ed, int sq) { const int id = (int) b.size(); const D rz = rz0 * std::max (.6, fs); b.push_back ({ off, t.z0 + u * fs, rx, rz, st, ed, sq, id, r (40 + id) }); };
    if (gk == 0) { for (int sd : { -1, 1 }) { const D rx = 1 + r (sd + 2) * .7; add (sd * (1.65 + rx), 3.5, rx, 3.1, 0, r (sd + 5) < .5 ? 0 : 1, 1); add (sd * (7 + r (sd + 8) * 2.5), 2 + r (sd + 11) * 3, 1.3 + r (sd + 14) * .7, 1.3 + r (sd + 17) * .6, r (sd + 20) < .5 ? 3 : 2, 0, 0); } }
    else if (gk == 1) { const D sd = r (1) < .5 ? -1 : 1; add (sd * (8.5 + r (2) * 2), 3.5, 1.8, 1.6, 1, 1, 0); add (-sd * (9 + r (3) * 2), 3.5, 1.5, 1.5, (int) std::floor (r (4) * 4), 0, 0); }
    else if (gk == 2) { for (int sd : { -1, 1 }) { add (sd * 5.4, 3.5, 1.6, 1.6, 1, 1, 0); add (sd * (9.6 + r (sd + 2)), 3.5, 1.4, 1.7, (int) std::floor (r (sd + 5) * 4), (int) std::floor (r (sd + 8) * 2), 0); } }
    else if (gk == 3) { for (int sd : { -1, 1 }) { add (sd * 2.6, 3.5, .75, 3.2, 1, 0, 1); add (sd * (6.5 + r (sd + 2) * 2.5), 3.5, 1.5, 1.7, (int) std::floor (r (sd + 5) * 4), (int) std::floor (r (sd + 8) * 2), 0); } }
    else if (gk == 4) { const D sd = r (1) < .5 ? -1 : 1; add (sd * (7 + r (2) * 2), 3.5, 1.9, 1.9, 2, 0, 0); add (-sd * (5 + r (3) * 2), 2 + r (4) * 3, 1.6, 1.3, 0, 1, 0); }
    else if (gk == 5) { for (int q = 0; q < 6; ++q) { const D sd = q % 2 ? 1 : -1; add (sd * (3.7 + ((q * 5 + (int) std::floor (r (6) * 3)) % 3) * 2.7 + r (q + 7) * .5), 1.5 + (q >> 1) * 2.1 + r (q + 13) * .5, 1 + r (q + 19) * .8, .9 + r (q + 25) * .6, (int) std::floor (r (q + 31) * 4), (int) std::floor (r (q + 37) * 3), 0); } }
    else if (gk == 6) { const D sd = r (1) < .5 ? -1 : 1; add (sd * 6.2, 3.5, 3.6, 3, 9, 0, 0); add (-sd * (4.6 + r (2)), 3.5, 1.9, 2.6, 3, 0, 0); }
    else { for (int sd : { -1, 1 }) add (sd * (6.3 + r (sd + 2)), 3.5, 3.6, 3.2, 4, 2, 1); }
    return gbCache.emplace (t.key, std::move (b)).first->second;
}
// how much of a bed lies under a spot: mulch and gravel
D GB_m = 0, GB_g = 0;
void gbedAt (D x, D z)
{
    GB_m = 0; GB_g = 0; const GardT t = gardT (z); if (! t.ok) return;
    const D dp = std::abs (x - path (z)); if (t.k < t.kmax && dp > 1.75 && dp < 13) { const D ul = gtierU (t, t.T - 1); GB_m = sstep (t.fl - .9, t.fl - .7, t.u) * (1 - sstep (ul - .3, ul - .1, t.u)); }
    for (const GBed& b : gbeds (t))
    {
        const D dx = (x - path (b.z) - b.off) / b.rx, dz = (z - b.z) / b.rz, e = b.sq ? std::sqrt (std::sqrt (dx * dx * dx * dx + dz * dz * dz * dz)) : std::hypot (dx, dz), v = 1 - sstep (.92, 1.06, e);
        if (b.st == 9) GB_g = std::max (GB_g, v); else GB_m = std::max (GB_m, v);
    }
}

// places: stretches of the walk that each have their own trees, floor, growth and air
struct Place { const char* n; D th[2], ft[3], bk, haze, tree, mush, fern, shrub, grass, flower, rock, log, ms, rs, tk[7], fog, mist, moon, moss; };
static constexpr int NPR = 10, NP = 16;      // the first ten come up by chance; the last three belong to the enchanted form
const Place PLACES[NP] = {
    { "grove",         { .5, 1 },    { 1, 1, 1 },        1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,    1,   { .12, .08, .26, .34, .1, .04, .06 }, 1,   1,   1,    0 },
    { "pine hollow",   { .12, .3 },  { .75, .9, 1.25 },  0.8, 1,   1.7, .3,  .12, .08, .15, .08, .6,  1.3, .55,  1,   { .04, 0, .86, 0, 0, .1, 0 },         1.5, 1.3, .55,  -.7 },
    { "clearing",      { .88, .35 }, { 1.15, 1.05, .9 }, 0.35, 0.4, .1, .45, .35, .45, 2.2, 3,   .5,  .4,  .55,  .8,  { 0, .1, .15, .35, .3, 0, .1 },       .4,  .4,  1.15, .5 },
    { "fern gully",    { .38, .3 },  { .75, 1.15, .95 }, 1.8, 0.8, .9,  .7,  3,   1.6, 1.2, .5,  .8,  1,   .8,   1,   { .1, .7, 0, .1, 0, .05, .05 },       1,   1.3, .75,  .8 },
    { "giant grove",   { .68, .4 },  { 1.1, .85, 1.25 }, 0.7, 0.42, .28, 1.6, .6, .3,  .8,  1,   .5,  .5,  1.65, 1,   { .25, .1, .1, .35, .1, .05, .05 },   .5,  .6,  .7,   .2 },
    { "boulder field", { .02, .28 }, { .9, .95, 1.12 },  1.4, 0.5, .55, .6,  .8,  .6,  .9,  .6,  4,   .8,  .8,   2.3, { .4, 0, .25, .1, .05, .1, .1 },      .6,  .6,  1,    .5 },
    { "swamp",         { .3, .22 },  { .68, 1.1, .5 },   0.15, 0.65, .85, .8, 1,  .4,  1.9, .3,  .3,  3.2, .7,   .8,  { .2, .15, 0, .05, 0, .4, .2 },       1.4, 2.4, .5,   .6 },
    { "village",       { .06, .3 },  { 1.2, 1, .8 },     .45, .6,  .6,  .45, .5,  .7,  1,   1.8, .3,  .2,  .7,   .7,  { .1, 0, .2, .45, .25, 0, 0 },        .6,  .6,  .9,   .3 },
    { "pools",         { .42, .3 },  { .85, 1.15, .8 },  .6,  .7,  1,   .8,  1.5, .9,  1.3, .8,  .9,  .8,  .9,   1,   { .12, .1, .2, .38, .12, .04, .04 },  .8,  1.1, .9,   .7 },
    { "tree tunnel",   { .2, .25 },  { 1.05, 1.15, .7 }, .3,  .8,  1.5, .5,  1.6, 1,   .9,  .4,  .3,  .5,  .6,   .8,  { .05, 0, 0, .65, .3, 0, 0 },         1.1, .9,  .5,   .9 },
    { "ruins",         { .55, .4 },  { 1, 1.05, 1.1 },   .5,  .7,  .7,  1.1, 1.2, .8,  1.2, 1.4, 1.6, .4,  .9,   1,   { .2, .05, .1, .45, .1, 0, .1 },      .8,  .9,  1.1,  .9 },
    { "root tunnels",  { .78, .35 }, { 1.05, .9, 1.2 },  .6,  .8,  1.3, 1.3, 1.4, .6,  .8,  .8,  .4,  .8,  .8,   .8,  { .45, .05, 0, .2, 0, 0, .3 },        1,   1,   .6,   .8 },
    { "springs",       { .48, .3 },  { .8, 1.15, 1.15 }, .4,  .7,  .5,  .5,  1.6, .8,  1.5, 1.6, 1.2, .4,  .8,   1,   { .1, .3, .05, .4, .15, 0, 0 },       .7,  1.3, 1.1,  .8 },
    // gardens: an open park of beds and lawns on a slow slope, the forest standing well back
    { "gardens",       { .5, 1 },    { 1.05, 1.05, 1 },  .12, .35, 1,   .0001, 1, 1,   1.6, 1,   .2,  .05, .4,   .6,  { .1, 0, .15, .5, .25, 0, 0 },        .35, .4,  1.25, .4 },
    // light festival: a forest park at night, dressed with lights by people: clear gravel paths, placed trees, a large still pond
    { "light festival", { .7, .5 },  { .95, 1, 1.15 },   .5,  .7,  1.1, .0001, .35, .25, 1,  .3,  .3,  .1,  .4,   .7,  { .1, 0, .35, .4, .15, 0, 0 },         .9,  1.1, .45,  .3 },
    // boardwalk: one long lake of coves and headlands, the walk on boards along its shore between the forest and the water
    { "boardwalk", { .45, .35 },  { .85, 1.1, .95 },   .6,  .6,  1.3, .9, 1.5, 1, 1.3,  .8,  .7,  .8,  .9,   1,  { .15, .1, .25, .35, .1, .03, .02 },         .8,  1.2, 1,  .7 } };
// the festival is set out in sections of 12 m, each one kind of display with its own pair of colours
// some festival stretches are deep forest lit in one colour or two: no pond, hills close on both sides
bool fimmSeg (int s) { return festSeg (s) && ! flakeSeg (s) && ! flakeSeg (s - 1) && (s & 1) == 1 && ! fisSeg (s - 1) && ! ftwSeg (s - 1) && ih (s, 5, 1750) < .5; }
// and some are a misty trail through short leafy trees lit from the ground
bool fleafSeg (int s) { return festSeg (s) && ! flakeSeg (s) && ! flakeSeg (s - 1) && (s & 1) == 1 && ! fisSeg (s - 1) && ! ftwSeg (s - 1) && ih (s, 5, 1750) >= .5 && ih (s, 5, 1750) < .75; }
D fpn (D z) { const int s = (int) std::floor (z / SEG); if (! fleafSeg (s)) return 1; const D zl = z - s * SEG; return 1 - .36 * sstep (0, 5, zl) * (1 - sstep (SEG - 5, SEG, zl)); }     // the leafy trail's path is narrower
bool fleafK (int k) { return fleafSeg ((int) std::floor ((k * 12 + 6) / (D) SEG)); }
bool fimmK (int k) { return fimmSeg ((int) std::floor ((k * 12 + 6) / (D) SEG)); }
int fkind (int k) { return fleafK (k) ? 14 : fimmK (k) ? (k % 2 ? 13 : 0) : (k * 5 + (int) std::floor (ih (std::floor (k / 28.0), 1, 1500) * 14)) % 14; }      // every fourteen sections in a row show all fourteen displays (11 the mist show, 12 the great lit tree, 13 the walk under hanging lights of two colours)
// how much of the festival's mist show is around z (0 to 1): thickens the cloud mist there
D flzW (D z) { D a = 0; for (int k = -2; k <= 4; ++k) { const D q = z + k * 3; if (placeW (q, 14) > .5 && flzSeg ((int) std::floor (q / SEG))) a += 1; } return a / 7.0; }
D fshow (D z) { D a = 0; for (int k = -2; k <= 4; ++k) { const D q = z + k * 3; if (placeW (q, 14) > .5 ) { const int kq = fkind ((int) std::floor (q / 12.0)); a += flzSeg ((int) std::floor (q / SEG)) ? .22 : kq == 11 ? 1 : kq == 14 ? .1 : 0; } } return a / 7.0; }
// runs of three sections share a theme when Place colours is up: one colour only, or two; the hanging lights walk is always two
D fhue (int k, int n)
{
    static const D FH1[7] = { .33, .6, 0, .1, .78, .5, .9 }, FH2[3][2] = { { 0, .62 }, { .33, .85 }, { .1, .6 } };
    if (fleafK (k)) { static const D FLH[6] = { 0, .333, .66, .15, 0, .66 }; return FLH[(int) std::floor (ih (k, n, 1821) * 6) % 6]; }
    if (fimmK (k)) { const int s = (int) std::floor ((k * 12 + 6) / (D) SEG); return ih (s, 6, 1750) < .6 ? FH1[(int) std::floor (ih (s, 7, 1750) * 7) % 7] : FH2[(int) std::floor (ih (s, 8, 1750) * 3) % 3][n & 1]; }
    const int g = (int) std::floor (k / 3.0); const D h = ih (g, 3, 1505); const int m = fkind (k) == 13 ? 2 : WP.theme > .25 ? (h < .3 ? 1 : h < .45 ? 2 : 0) : 0;
    if (m == 1) return FH1[(int) std::floor (ih (g, 4, 1505) * 7) % 7];
    if (m == 2) return FH2[fkind (k) == 13 ? 0 : (int) std::floor (ih (g, 5, 1505) * 3) % 3][n & 1];
    return fhue0 (k, n);
}
D fhue0 (int k, int n) { static const D FHP[8][2] = { { .62, .78 }, { .36, .47 }, { .9, .97 }, { .08, 0 }, { .78, .36 }, { .6, .07 }, { .5, .85 }, { .12, .55 } }; return ih (k, n + 10, 1502) < WP.theme * 1.3 ? FHP[(int) std::floor (ih (k, 1, 1501) * 8) % 8][n & 1] : ih (k, n, 1503); }

std::unordered_map<int, int> placeCache;
D placeLen() const { return 70 + WP.plen * 130; }
int placeId (D id)
{
    const int i = (int) id;
    if (WP.place) return WP.place - 1;
    if (i <= 0) return WP.ench ? 10 : 0;
    if (auto f = placeCache.find (i); f != placeCache.end()) return f->second;
    int lo = i; while (lo > 1 && ! placeCache.count (lo - 1)) --lo;
    int t = 0;
    for (int k = lo; k <= i; ++k)
    {
        const int p = k <= 1 ? 0 : placeCache[k - 1];
        if (WP.ench) { t = 10 + (int) std::floor (ih (k, 3, 556) * 3) % 3; if (t == p) t = 10 + (t - 10 + 1 + (int) std::floor (ih (k, 5, 556) * 2)) % 3; placeCache[k] = t; continue; }
        t = (int) std::floor (ih (k, 3, 555) * (NPR + 3)) % (NPR + 3);
        if (t == (p >= 13 ? p - 13 + NPR : p)) t = (t + 1 + (int) std::floor (ih (k, 5, 555) * (NPR + 1))) % (NPR + 3);
        if (t >= NPR) t = t - NPR + 13;
        placeCache[k] = t;
    }
    return t;
}
const Place& placeAt (D x, D z, D rnd) { return PLACES[placeId (std::floor ((z + (vnoise (x * .04, z * .04, 91) - .5) * 26 + (rnd - .5) * 18) / placeLen()))]; }
// how much of place id there is at z, fading over the border so the land never steps
D placeW (D z, int id)
{
    const D L = placeLen(), f = z / L, i = std::floor (f), u = (f - i) * L, B = 11, c = placeId (i) == id ? 1 : 0;
    if (u < B) return mix (placeId (i - 1) == id ? 1 : 0, c, sstep (-B, B, u));
    if (u > L - B) return mix (c, placeId (i + 1) == id ? 1 : 0, sstep (-B, B, u - L));
    return c;
}

// one water body
struct Water
{
    int s = 0, big = 0, kind = 0;
    bool pool = false, spring = false, garden = false, tight = false, fest = false, vil = false, bw = false, cross = false, flake = false, vlk = false, sky = false, cp = false, lz = false, clear = false, on = false, pond = false, hasG = false;
    D shade = 0, murk = 0, zc = 0, glow = .25, cur = 0, p1 = 0, p2 = 0, depth = 0, bk0 = 0, bk1 = 0, xc = 0, rx = 0, rz = 0, wlFix = 0, wl = 0, g0 = 0, g1 = 0, cu = 0, side = 1;
    D box[4] = { 0, 0, 0, 0 };
    std::vector<V3> isl; std::vector<std::array<D, 8>> isl2; bool isd = false;
    std::function<D (D, D)> dist;
    std::function<D (D)> cx;      // the festival pond: the x of its middle at z
    WaterGL gl;                 // what the drawing side keeps for it
};
using WaterP = std::shared_ptr<Water>;
std::unordered_map<int, WaterP> segCache;

// the pools place: still pools set lower than the trail, each crossed by a small arched stone bridge
bool poolSeg (int s)  { return s >= 1 && placeId (std::floor ((s + .5) * SEG / placeLen())) == 8; }
bool poolNear (int s) { for (int q = s - 2; q <= s + 2; ++q) if (poolSeg (q)) return true; return false; }
D deckY (D z)
{
    const int s0 = (int) std::floor (z / SEG);
    for (int s = s0 - 1; s <= s0 + 1; ++s)
    {
        if (! poolSeg (s)) continue;
        Water& w = *waterSeg (s); const D t = (z - w.zc) / 7;
        if (std::abs (t) >= 1) continue;
        if (! w.hasG) { w.hasG = true; w.g0 = 0; w.g1 = 0; const D a = height (path (w.zc - 7), w.zc - 7), b = height (path (w.zc + 7), w.zc + 7); w.g0 = a; w.g1 = b; }
        const D q = 1 - t * t;
        return mix (w.g0, w.g1, (t + 1) / 2) + .5 * q * q;
    }
    return -1e9;
}
bool segTun (int s)   { const int p = placeId (std::floor ((s * SEG + SEG / 2.0) / placeLen())); return p == 9 || p == 11; }
// the springs place: every stretch has a clear, deep, steaming spring beside the path
bool gardenSeg (int s) { return s >= 1 && placeId (std::floor ((s + .5) * SEG / placeLen())) == 13; }
bool springSeg (int s) { return s >= 1 && placeId (std::floor ((s + .5) * SEG / placeLen())) == 12; }
bool vilSeg (int s) { return s >= 1 && placeId (std::floor ((s + .5) * SEG / placeLen())) == 7; }
// the middle stretch of most villages is a lake: the way runs along its near shore on boards, the houses crowd the far shore
bool vlakeSeg (int s) { if (! vilSeg (s)) return false; const D L = placeLen(); const int i = (int) std::floor ((s + .5) * SEG / L); return (int) std::floor ((i + .5) * L / SEG) == s && ih (i, 3, 1960) < .7; }
bool festSeg (int s) { return s >= 1 && placeId (std::floor ((s + .5) * SEG / placeLen())) == 14; }
// the boardwalk place has one lake, kept by the stretch at the middle of the place
// one stretch in four of the festival is a long lake: it takes two stretches of path, and the walk follows its shore on boards
bool flakeRaw (int s) { return s >= 3 && s % 4 == 2 && festSeg (s) && festSeg (s + 1); }
bool flakeSeg (int s) { return flakeRaw (s) && ! ftwSeg (s - 2); }
// every second festival lake is a clearing under paper lanterns and a drone display
// some festival ponds are large, lie right across the path and are ringed by trees lit in strong colours
// the islands: a boardwalk winding across wide water between many small islands
bool fdrRaw (int s) { return festSeg (s) && ! flakeSeg (s) && ! flakeSeg (s - 1) && (s & 1) == 1 && ih (s, 5, 1750) >= .75; }
bool fisSeg (int s) { return s % 2 == 0 && festSeg (s) && festSeg (s + 1) && ! flakeSeg (s) && ! flakeSeg (s - 1) && ! fdrRaw (s - 1) && (ih (s, 39, 77) < .7 ? ih (s, 40, 77) >= .5 && ih (s, 42, 77) < .65 : ih (s, 42, 77) < .5) && ! ftwSeg (s - 2); }
int fisAt (int s) { return fisSeg (s) ? s : fisSeg (s - 1) ? s - 1 : -1; }
D fisT (D z) { const int s = fisAt ((int) std::floor (z / SEG)); if (s < 0) return 0; const D zl = z - s * SEG; return 6 * std::sin (zl * .08415) * sstep (3, 10, zl) * (1 - sstep (2 * SEG - 10, 2 * SEG - 3, zl)); }
// tree boardwalks: two stretches where the land falls away and the walk climbs gently onto boards hung among very tall, slim trees
// three stretches (it takes the place of the festival lake that would follow); the walk winds a little more between the trunks; ftwCw marks the middle part where the warm light dies down and every tree has its own coloured lamp
bool drH (int s) { return ih (s, 5, 1750) >= .75; }
bool drB (int s) { return drH (s) && festSeg (s) && ! flakeRaw (s - 1); }
bool fisB (int s) { return s % 2 == 0 && festSeg (s) && festSeg (s + 1) && ! flakeRaw (s) && ! drB (s - 1) && (ih (s, 39, 77) < .7 ? ih (s, 40, 77) >= .5 && ih (s, 42, 77) < .65 : ih (s, 42, 77) < .5); }
bool ftwB (int s) { return s % 2 == 0 && ih (s, 43, 77) < .7 && festSeg (s) && festSeg (s + 1) && festSeg (s + 2) && ! flakeRaw (s) && ! drB (s - 1) && ! fisB (s) && ! (ih (s, 39, 77) < .7 && ih (s, 40, 77) < .5) && ! (ih (s + 1, 5, 1750) >= .5 && ih (s + 1, 5, 1750) < .75) && ! drH (s + 3); }
bool ftwSeg (int s) { return ftwB (s) && ! ftwB (s - 2); }
int ftwAt (int s) { return ftwSeg (s) ? s : ftwSeg (s - 1) ? s - 1 : ftwSeg (s - 2) ? s - 2 : -1; }
D ftwW (D z) { const int s = ftwAt ((int) std::floor (z / SEG)); if (s < 0) return 0; const D zl = z - s * SEG; return sstep (6, 40, zl) * (1 - sstep ((3 * SEG) - 40, (3 * SEG) - 6, zl)); }
D ftwT (D z) { const int s = ftwAt ((int) std::floor (z / SEG)); if (s < 0) return 0; const D zl = z - s * SEG; return 5.5 * std::sin (zl * .1047) * sstep (6, 30, zl) * (1 - sstep ((3 * SEG) - 30, (3 * SEG) - 6, zl)); }
D ftwCw (D z) { const int s = ftwAt ((int) std::floor (z / SEG)); if (s < 0) return 0; const D zl = z - s * SEG; return sstep (62, 76, zl) * (1 - sstep (118, 132, zl)); }
bool twC (D x, D z) { const int s = ftwAt ((int) std::floor (z / SEG)); if (s < 0) return false; const D zl = z - s * SEG; return zl > 2 && zl < (3 * SEG) - 2 && std::abs (x - path (z)) < 70; }
D ftwY (D z)
{
    const int s = ftwAt ((int) std::floor (z / SEG)); if (s < 0) return -1e9;
    const D zl = z - s * SEG; if (zl < 3 || zl > (3 * SEG) - 3) return -1e9;
    Water& w = *waterSeg (s);
    if (! w.hasG) { w.hasG = true; w.g0 = 0; w.g1 = 0; const D za = s * SEG + 3, zb = s * SEG + (3 * SEG) - 3, a = height (path (za), za) - fhill (za), b = height (path (zb), zb) - fhill (zb); w.g0 = a; w.g1 = b; }
    return mix (w.g0, w.g1, (zl - 3) / ((3 * SEG) - 6)) + fhill (z) + 3.4 * sstep (3, 38, zl) * (1 - sstep ((3 * SEG) - 38, (3 * SEG) - 3, zl));
}
bool isC (D x, D z) { const int s = fisAt ((int) std::floor (z / SEG)); if (s < 0) return false; const D zl = z - s * SEG; return zl > 4 && zl < 2 * SEG - 4 && std::abs (x - path (z)) < 90; }
bool flzSeg (int s) { return fcpSeg (s) && ih (s, 39, 77) < .7 && ih (s, 40, 77) < .5; }       // the laser pond: a many-armed pond in thick moving mist, fans of lasers of one deep colour all round it
D flzHue (int s) { static const D H[3] = { 0, .33, .64 }; return H[(int) std::floor (ih (s, 41, 77) * 3) % 3]; }
bool fcpSeg (int s) { return fisSeg (s) || (festSeg (s) && ! ftwSeg (s) && ! ftwSeg (s - 2) && ! fdrSeg (s + 1) && ! flakeSeg (s) && ! flakeSeg (s - 1) && s % 2 == 0 && ! fisSeg (s - 1) && ih (s, 39, 77) < .7); }
bool fdrSeg (int s) { return festSeg (s) && ! flakeSeg (s) && ! flakeSeg (s - 1) && (s & 1) == 1 && ! fisSeg (s - 1) && ! ftwSeg (s - 1) && ih (s, 5, 1750) >= .75; }
bool fdrA (int s) { return festSeg (s) && fdrSeg (s + 1); }
bool drC (D x, D z) { const int s = (int) std::floor (z / SEG); const D zl = z - s * SEG; return ((fdrA (s) && zl > 3) || fdrSeg (s) || (fdrSeg (s - 1) && zl < 50)) && std::abs (x - path (z)) < 34; }
D drW (D z) { const int s = (int) std::floor (z / SEG); const D zl = z - s * SEG; return fdrA (s) ? sstep (0, 10, zl) : fdrSeg (s) ? 1 : fdrSeg (s - 1) ? 1 - sstep (40, 50, zl) : 0; }
bool skySeg (int s) { return flakeSeg (s) && (s >> 2) % 2 == 1; }
bool skyZ (D z) { const int s = (int) std::floor (z / SEG); return skySeg (s) || skySeg (s - 1); }
bool bwPlace (int s) { return s >= 1 && placeId (std::floor ((s + .5) * SEG / placeLen())) == 15; }
bool bwSeg (int s) { if (s < 1) return false; const D L = placeLen(); const int i = (int) std::floor ((s + .5) * SEG / L); return i >= 1 && placeId (i) == 15 && (int) std::floor ((i + .5) * L / SEG) == s; }
bool segSwamp (int s) { return placeId (std::floor ((s * SEG + 28) / placeLen())) == 6; }
bool segOn (int s)    { return WP.wpick ? s >= 0 : (s == 0 || (s > 0 && (ih (s, 1, 77) < WP.wfreq * 1.05 || (WP.wfreq > 0 && segSwamp (s))))); }
// very large waters: 1 lake along the path, 2 marsh of joined pools, 3 river. Never two in a row; their neighbours stay dry
bool great (int s)
{
    if (s < 5 || s % 5 || poolNear (s) || springSeg (s - 1) || springSeg (s) || springSeg (s + 1) || gardenSeg (s - 1) || gardenSeg (s) || gardenSeg (s + 1) || festSeg (s - 1) || festSeg (s) || festSeg (s + 1) || bwPlace (s - 1) || bwPlace (s) || bwPlace (s + 1) || vilSeg (s - 1) || vilSeg (s) || vilSeg (s + 1)) return false;
    if (WP.wpick) return WP.wpick == 16;
    return WP.wfreq > 0 && ih (s, 41, 77) < WP.wbig * .9;
}
bool nearGreat (int s) { const int c = (int) jsRound (s / 5.0) * 5; return c != s && great (c); }
int bigAt (int s)
{
    if (poolSeg (s) || segTun (s) || springSeg (s) || gardenSeg (s) || festSeg (s) || bwPlace (s) || vilSeg (s)) return 0;
    if (great (s)) return 4;
    if (nearGreat (s)) return 0;
    if (s < 2 || ! segOn (s)) return 0;
    const int pick = WP.wpick;
    if (pick) return pick > 12 && pick < 16 && s % 2 == 0 ? pick - 12 : 0;
    if (WP.wbig <= .01) return 0;
    auto f = [this] (int q) { return q >= 2 && segOn (q) && ih (q, 31, 77) < WP.wbig * (segSwamp (q) ? .8 : .36); };
    if (! f (s) || (s % 2 == 1 && (f (s - 1) || f (s + 1)))) return 0;
    return segSwamp (s) ? (ih (s, 32, 77) < .65 ? 2 : 1) : 1 + (int) std::floor (ih (s, 32, 77) * 3) % 3;
}

WaterP waterSeg (int s)
{
    if (auto f = segCache.find (s); f != segCache.end()) return f->second;
    auto r = [s] (int n) { return ih (s, n, 77); };
    const bool fl = flakeSeg (s), fl2 = flakeSeg (s - 1), bw = bwSeg (s) || fl; const int pick = WP.wpick, big = bw ? 4 : bigAt (s);
    auto wp = std::make_shared<Water>(); Water& w = *wp;
    w.s = s; w.big = big; w.pool = poolSeg (s); w.spring = springSeg (s); w.garden = gardenSeg (s); w.fest = festSeg (s) && ! fl && ! fl2; w.vil = vilSeg (s); w.bw = bw; w.flake = fl; w.sky = fl && skySeg (s); w.murk = segSwamp (s) ? 1 : big == 2 ? .6 : 0;
    w.on = (fl2 || fisSeg (s - 1) || ftwAt (s) >= 0 || fimmSeg (s) || fleafSeg (s) || fdrSeg (s) || fdrA (s)) ? false : fl ? true : (bwPlace (s) && ! bw) ? false : (w.pool || w.spring || w.garden || w.fest || w.vil || big == 4) ? true
         : (! big && (bigAt (s - 1) || bigAt (s + 1) || nearGreat (s) || segTun (s) || pick > 12)) ? false
         : pick ? s >= 0
         : (s == 0 || (s > 0 && (r (1) < WP.wfreq * 1.05 || (WP.wfreq > 0 && placeId (std::floor ((s * SEG + 28) / placeLen())) == 6))));
    if (w.on)
    {
        bool pond; int kind;
        if (big) { pond = big != 3; kind = 0; }
        else if (pick) { pond = pick <= 6; kind = (pick - 1) % 6; }
        else { pond = s == 0 || r (2) > WP.wmix * .9; kind = (int) std::floor (r (12) * 6) % 6; if (s == 0) kind = 0; }
        const D side = r (3) < .5 ? -1 : 1;
        w.zc = s * SEG + (s == 0 ? 30 : 16 + r (4) * (SEG - 32)); w.pond = pond; w.kind = kind; w.glow = .25; w.cur = 0; w.p1 = r (8) * 6.28; w.p2 = r (9) * 6.28;
        const D p1 = w.p1, p2 = w.p2;
        auto ell = [p1, p2] (D x, D z, D cx, D cz, D rx, D rz)
        {
            const D dx = (x - cx) / rx, dz = (z - cz) / rz, a = std::atan2 (dz, dx), l = std::hypot (dx, dz);
            const D k = 1 + .17 * std::sin (3 * a + p1) + .09 * std::sin (5 * a + p2);
            return l > k ? (1 - k / l) * std::hypot (x - cx, z - cz) : (l / k - 1) * std::min (rx, rz);
        };
        Engine* E = this;
        if (w.pool)
        {
            w.pond = true; w.kind = 0; w.depth = .7; w.bk0 = .6; w.bk1 = 5.5;
            const D zc0 = w.zc; w.xc = path (zc0); w.rx = 9; w.rz = 6;
            const D xm = w.xc, sl = (r (9) - .5) * .5;
            auto zc = [=] (D x) { return zc0 + sl * (x - xm) + 1.3 * std::sin ((x - xm) * .21 + p1) * sat (std::abs (x - xm) / 4); };
            const std::array<std::array<D, 4>, 2> P { { { side * (6 + r (5) * 3), r (6) * 2 - 1, 3.6 + r (7) * 1.8, 3 + r (8) * 1.5 }, { -side * (7 + r (10) * 4), r (11) * 2 - 1, 3 + r (13) * 2, 2.6 + r (14) * 1.6 } } };
            w.dist = [=] (D x, D z)
            {
                const D X = x - xm; D d = std::abs (z - zc (x)) * .9 - (2 + .5 * std::sin (X * .3 + p2) * sat (std::abs (X) / 3));
                for (auto& q : P) d = std::min (d, ell (x, z, xm + q[0], zc (xm + q[0]) + q[1], q[2], q[3]));
                const D e = std::abs (X) - 17; return d + (e > 0 ? e * .6 : 0);
            };
            w.box[0] = xm - 24; w.box[1] = zc0 - 14; w.box[2] = xm + 24; w.box[3] = zc0 + 14; w.wlFix = baseH (xm, zc0) - 1;
        }
        else if (w.spring)
        {
            w.pond = true; w.kind = 0; w.depth = 1.5; w.clear = true; w.glow = 1; const D zc = w.zc, zm = std::min (zc - s * SEG, (s + 1) * SEG - zc) - 1;      // zm: room to the ends of this stretch, so two springs never share ground
            // every pool is set out from the path's own line; in most springs one or two pools lie across the path, which crosses them on a boardwalk
            std::vector<std::array<D, 4>> P; D rx = 12, rz = 16, off = 0; w.shade = r (15);
            if (r (11) < .38)   // a cluster of many small springs on both sides of the path
            {
                for (int k = 0; k < 12; ++k) { const bool cr = r (16) < .85 && (k == 0 || k == 7); const D sd = k % 2 ? 1 : -1, rr = (1.3 + ih (s, k, 623) * 1.5) * (cr ? 1.3 : 1); P.push_back ({ cr ? sd * rr * .3 : sd * (rr * 1.27 + 1.2 + ih (s, k, 621) * 8), zc + (ih (s, k, 622) - .5) * std::min (34.0, 2 * (zm - 4.5)), rr, rr * (.85 + ih (s, k, 624) * .4) }); }
                w.depth = 1.1;
            }
            else            // one large spring, a smaller one across the path and a few little ones along the stretch
            {
                rx = 8 + r (5) * 4; rz = std::min (11 + r (6) * 6, zm / 1.3); off = side * (rx * 1.27 + 1.2); P.push_back ({ off, zc, rx, rz });
                const D r2 = 2.4 + r (10) * 1.6; const bool cr = r (16) < .85; P.push_back ({ cr ? -side * r2 * .3 : -side * (r2 * 1.27 + 1.3 + r (7) * 1.4), zc + std::min (rz * .7, zm - r2 * 1.6), r2, r2 * 1.2 });
                for (int k = 0; k < 5; ++k)
                {
                    const D rr = 1.2 + ih (s, k, 633) * 1.4, Z = zc + (ih (s, k, 632) - .5) * 2 * (zm - 4.5); D sd = k % 2 ? 1 : -1; if (sd == side && std::abs (Z - zc) < rz * 1.3 + rr + 1) sd = -side;
                    P.push_back ({ sd * (rr * 1.27 + 1.2 + ih (s, k, 631) * 7), Z, rr, rr * (.85 + ih (s, k, 634) * .4) });
                }
            }
            w.rx = rx; w.rz = rz; w.xc = path (zc) + off;
            {
                D a = 1e9, b = -1e9, mx = 0; for (D z = zc - zm; z <= zc + zm + .01; z += 4) { const D p = path (z); a = std::min (a, p); b = std::max (b, p); }
                for (auto& q : P) mx = std::max (mx, std::abs (q[0]) + q[2] * 1.3);
                w.box[0] = a - mx - 1.5; w.box[1] = zc - zm; w.box[2] = b + mx + 1.5; w.box[3] = zc + zm;
            }
            w.dist = [=] (D x, D z) { const D X = x - E->path (z); D d = 99; for (auto& q : P) { const D e = ell (X, z, q[0], q[1], q[2], q[3]); if (e < d) d = e; } return d; };
        }
        else if (w.garden)      // a small lily pond beside the garden path
        {
            w.pond = true; w.kind = 0; w.depth = .5; w.bk0 = .3; w.bk1 = 2; w.tight = true; D rzm = 9;
            // the pond lies on the flat of one terrace, the longest one near by, and never reaches its steps or walls
            if (const GardT t = gardT (w.zc); t.ok && t.k < t.kmax) { int kb = t.k; D fb = t.fl; for (const int k : { t.k - 1, t.k + 1 }) { if (k < 0 || k >= t.kmax) continue; const D f = GTL - gsteps (t.i, k) * GSR; if (f > fb) { fb = f; kb = k; } } w.zc = t.z0 + (kb - t.k) * GTL + fb / 2; rzm = fb / 2 - .5; }
            const D rx = 3 + r (5) * 2, rz = std::min (rx * (.8 + r (6) * .5), rzm / 1.27), xc = path (w.zc) + side * (rx + 2.4 + r (7) * 2), zc = w.zc; w.rx = rx; w.rz = rz; w.xc = xc; w.wlFix = baseH (xc, zc) - .25;
            w.dist = [=] (D x, D z) { return ell (x, z, xc, zc, rx, rz); };
            w.box[0] = xc - rx * 1.35 - 1.5; w.box[1] = zc - rz * 1.35; w.box[2] = xc + rx * 1.35 + 1.5; w.box[3] = zc + rz * 1.35;
        }
        else if (w.vil)      // the village pond: the way swings round it; an arm and a creek of it run under the way to smaller pools on the other side, crossed on boards
        {
            w.pond = true; w.kind = 0; w.depth = .9; w.bk0 = .6; w.bk1 = 6.5; const D zc = s * SEG + SEG / 2.0; w.zc = zc;
            const bool lk = vlakeSeg (s); w.vlk = lk;
            const D sdF = s % 2 ? -1 : 1, rz = lk ? (SEG / 2.0 - 3) / 1.3 : std::min (11 + r (5) * 5, (SEG / 2.0 - 3) / 1.3), rx = lk ? 15 + r (6) * 3 : 7 + r (6) * 3.5, c0 = vweave (zc) - sdF * (lk ? rx - 1.8 : rx + 3.2), b1 = zc - rz * (.35 + r (7) * .3), b2 = zc + rz * (.4 + r (34) * .3), q1 = 3.2 + r (35) * 1.2, q2 = 2.2 + r (36) * .9;
            auto cx = [E, c0] (D z) { return E->path (z) - E->vweave (z) + c0; };
            w.rx = rx; w.rz = rz; w.side = sdF; w.xc = cx (zc); w.cx = cx;
            w.dist = [=] (D x, D z)
            {
                const D X = x - E->path (z); if (lk) return ell (X + E->vweave (z) - c0, z, 0, zc, rx, rz);
                return std::min ({ ell (X + E->vweave (z) - c0, z, 0, zc, rx, rz), ell (X, z, sdF * 1.5, b1, 8, 2.1), ell (X, z, sdF * (6.5 + q1), b1 + 1, q1, q1 * .85), ell (X, z, sdF * 2.5, b2, 9.5, 1.25), ell (X, z, sdF * (9.5 + q2), b2 - .6, q2, q2 * .9) });
            };
            D a = 1e9, b = -1e9;
            for (D z = zc - rz * 1.3; z <= zc + rz * 1.3 + .01; z += 4) { const D p = cx (z); a = std::min (a, p); b = std::max (b, p); }
            w.box[0] = a - (sdF < 0 ? rx + 22 : rx * 1.3 + 2.5); w.box[1] = zc - rz * 1.3 - 1; w.box[2] = b + (sdF > 0 ? rx + 22 : rx * 1.3 + 2.5); w.box[3] = zc + rz * 1.3 + 1;
        }
        else if (w.fest)      // a large still pond along the path, an arm of it crossed by a bridge, built up with brick
        {
            w.pond = true; w.kind = 0; w.depth = 1; w.glow = 0; const D zc = s * SEG + (fisSeg (s) ? SEG : SEG / 2.0); w.zc = zc;
            // the path swings out round the pond and back, so the pond is seen from its end, along its side and from behind
            const bool cp = fcpSeg (s), cross = cp || r (38) < .45; w.cp = cp;   // 45% of ponds lie across the path, so the boardwalk runs over the middle
            const bool isd = cp && fisSeg (s); w.isd = isd;
            const D sdF = s % 2 ? -1 : 1, rz = isd ? 50 : std::min (17 + r (5) * 4, (SEG / 2.0 - 2) / 1.3), rx = isd ? 84 : (11 + r (6) * 3.5) * (cp ? 1.5 : 1.2 + r (37) * .22), c0 = isd ? fweave (zc) : cross ? fweave (zc) + sdF * rx * .12 : fweave (zc) - sdF * (rx + 3.9), bz = zc + (r (7) - .5) * rz * .9, iz = zc + rz * (r (34) < .5 ? -1 : 1) * (.35 + r (35) * .3);
            std::vector<V3> isl { { c0 - fweave (iz) + sdF * rx * (r (33) - .4) * .5, iz, 1.8 + r (36) * 1.2 } };
            if (cp) isl.clear();
            std::vector<std::array<D, 8>> isl2;
            if (isd)
            {
                for (int k = 0; k < 4; ++k) { const D rr = 6 + ih (s, k, 2261) * 2.5; isl2.push_back ({ (k % 2 ? 1 : -1) * (1.7 * rr + 7 + ih (s, k, 2262) * 30), zc + ((k + .5) / 4.0 - .5) * 2 * rz * .7, rr, .8 + ih (s, k, 2263) * .4, 2 + std::floor (ih (s, k, 2264) * 3), .08 + ih (s, k, 2265) * .12, ih (s, k, 2266) * 6.28, 1 }); }
                for (int k = 0; k < 3; ++k) { const D rr = 2.4 + ih (s, k, 2211) * 1.4; isl2.push_back ({ (k % 2 ? 1 : -1) * (1.7 * rr + 3.6 + ih (s, k, 2212)), s * SEG + 18.667 + 37.333 * k, rr, .75 + ih (s, k, 2213) * .65, 2 + std::floor (ih (s, k, 2214) * 3), .08 + ih (s, k, 2215) * .14, ih (s, k, 2216) * 6.28 }); }
                for (int k = 0; k < 46; ++k) { const D h = ih (s, k, 2221), rr = 1.2 + h * h * 2.8; isl2.push_back ({ (k % 2 ? 1 : -1) * (1.7 * rr + 4.5 + ih (s, k, 2222) * (k < 8 ? 10 : 70)), zc + (ih (s, k, 2223) - .5) * 2 * rz * .85, rr, .75 + ih (s, k, 2224) * .65, 2 + std::floor (ih (s, k, 2225) * 3), .08 + ih (s, k, 2226) * .14, ih (s, k, 2227) * 6.28 }); }
            }
            w.isl2 = isl2;
            const bool lz = cp && flzSeg (s); std::vector<std::array<D, 4>> cov; w.lz = lz;
            if (lz) for (int k = 0; k < 5; ++k) cov.push_back ({ (k % 2 ? 1 : -1) * rx * (.7 + ih (s, k, 2101) * .35), zc + ((k + ih (s, k, 2102)) / 5.0 - .5) * rz * 1.5, 5 + ih (s, k, 2103) * 4.5, 4 + ih (s, k, 2104) * 3.5 });
            auto cx = [E, c0] (D z) { return E->path (z) - E->fweave (z) + c0; };
            w.rx = rx; w.rz = rz; w.cross = cross; w.cu = c0 - fweave (zc); w.side = sdF; w.xc = cx (zc); w.cx = cx; w.isl = isl;
            w.dist = [=] (D x, D z)
            {
                const D X = x - E->path (z); D d = std::min (ell (X + E->fweave (z) - c0, z, 0, zc, rx, rz), ell (X, z, -sdF * 2, bz, 6.5, 3.6));
                for (auto& q : cov) d = std::min (d, ell (X + E->fweave (z) - c0, z, q[0], q[1], q[2], q[3]));
                for (auto& q : isl) d = std::max (d, q[2] - std::hypot (X - q[0], z - q[1]) * (1 + .15 * std::sin (std::atan2 (z - q[1], X - q[0]) * 3 + p2)));
                for (auto& q : isl2) { const D dx = (X - q[0]) * q[3], dz = z - q[1]; if (std::abs (dz) > q[2] * 1.4) continue; d = std::max (d, q[2] - std::hypot (dx, dz) * (1 + q[5] * std::sin (std::atan2 (dz, dx) * q[4] + q[6]))); }
                return d;
            };
            D a = 1e9, b = -1e9;
            for (D z = zc - rz * 1.3; z <= zc + rz * 1.3 + .01; z += 4) { const D p = cx (z); a = std::min (a, p); b = std::max (b, p); }
            const D xb = lz ? rx * .35 + 9 : 0;
            w.box[0] = a - (sdF < 0 ? rx + 9.5 : rx * 1.3 + 2.5) - xb; w.box[1] = zc - rz * 1.3; w.box[2] = b + (sdF > 0 ? rx + 9.5 : rx * 1.3 + 2.5) + xb; w.box[3] = zc + rz * 1.3;
        }
        else if (w.bw)      // one long lake beside the walk: coves cut into the forest side, which the boards cross; headlands out in the water
        {
            const D L = placeLen(); const int i = w.flake ? s + 7000 : (int) std::floor ((s + .5) * SEG / L); const D zc = w.flake ? (s + 1.0) * SEG : (i + .5) * L, rz = w.flake ? SEG - 8.0 : L / 2 - 12, sdB = ih (i, 3, 1701) < .5 ? -1 : 1, Wd = 22 + ih (i, 4, 1701) * 8, p3 = ih (i, 5, 1701) * 6.28;
            const int nc = std::max (2, (int) std::floor (rz / 11 + .5));
            std::vector<std::array<D, 4>> cv; std::vector<V3> hl;
            w.zc = zc; w.depth = 1.3; w.rx = 14; w.rz = rz; w.side = sdB; w.xc = path (zc) + sdB * Wd * .5;
            for (int k = 0; k < nc; ++k)
            {
                cv.push_back ({ -(2.5 + ih (i, k, 1703) * 4), zc + ((k + .2 + ih (i, k, 1702) * .6) / nc - .5) * 2 * (rz - 6), 4.5 + ih (i, k, 1704) * 3.5, 3.5 + ih (i, k, 1705) * 3 });
                hl.push_back ({ 7 + ih (i, k, 1707) * 9, zc + ((k + .7 + ih (i, k, 1706) * .5) / nc - .5) * 2 * (rz - 6), 2.5 + ih (i, k, 1708) * 3.5 });
            }
            w.dist = [=] (D x, D z)
            {
                const D X = (x - E->path (z)) * sdB, far = Wd + 5 * std::sin (z * .06 + p3) + 2.5 * std::sin (z * .17 + p3 * 2);
                D d = -std::min ({ X + .35 + .25 * std::sin (z * .4 + p3), far - X, (rz - std::abs (z - zc)) * .8 });
                for (auto& q : cv) d = std::min (d, ell (X, z, q[0], q[1], q[2], q[3]));
                for (auto& q : hl) d = std::max (d, q[2] - std::hypot (X - q[0], z - q[1]) * (1 + .15 * std::sin (std::atan2 (z - q[1], X - q[0]) * 3 + p2)));
                return d;
            };
            D a = 1e9, b = -1e9;
            for (D z = zc - rz - 1; z <= zc + rz + 1.01; z += 4) { const D p = path (z); a = std::min (a, p); b = std::max (b, p); }
            w.box[0] = a - (sdB < 0 ? Wd + 10 : 10) - 3; w.box[1] = zc - rz - 1; w.box[2] = b + (sdB > 0 ? Wd + 10 : 10) + 3; w.box[3] = zc + rz + 1;
        }
        else if (big == 4)
        {
            const D rz = 52 + r (5) * 10, rx = 15.5 + r (6) * 3.5, zc = w.zc;
            w.depth = 1.3; w.rx = rx; w.rz = rz; w.xc = path (zc);
            std::vector<V3> isl;
            for (int k = 0; k < 5; ++k) isl.push_back ({ (k % 2 ? 1 : -1) * (6.5 + ih (s, k, 811) * 6), zc + (ih (s, k, 812) - .5) * rz * 1.5, 2.2 + ih (s, k, 813) * 2.4 });
            w.isl = isl;
            // coves that open off the shore, headlands that reach into the lake, and a shore that wanders
            std::vector<std::array<D, 4>> cv; std::vector<V3> hd;
            for (int k = 0; k < 7; ++k) cv.push_back ({ (k % 2 ? 1 : -1) * rx * (.95 + ih (s, k, 821) * .35), zc + ((k + ih (s, k, 822)) / 7 - .5) * rz * 1.7, 5 + ih (s, k, 823) * 5, 5 + ih (s, k, 824) * 6 });
            for (int k = 0; k < 5; ++k) hd.push_back ({ (k % 2 ? -1 : 1) * rx * (.85 + ih (s, k, 825) * .3), zc + ((k + ih (s, k, 826)) / 5 - .5) * rz * 1.6, 4 + ih (s, k, 827) * 4.5 });
            w.dist = [=] (D x, D z)
            {
                const D X = x - E->path (z); D d = ell (X, z, 0, zc, rx, rz) + (vnoise (x * .09, z * .09, 44) - .5) * 5 * sstep (3, 9, std::abs (X));
                for (auto& q : cv) d = std::min (d, ell (X, z, q[0], q[1], q[2], q[3]));
                for (auto& q : hd) d = std::max (d, q[2] - std::hypot (X - q[0], z - q[1]) * (1 + .15 * std::sin (std::atan2 (z - q[1], X - q[0]) * 3 + p1)));
                for (auto& q : isl) d = std::max (d, q[2] - std::hypot (X - q[0], z - q[1]) * (1 + .15 * std::sin (std::atan2 (z - q[1], X - q[0]) * 3 + p2)));
                return d;
            };
            D a = 1e9, b = -1e9;
            for (D z = zc - rz * 1.3; z <= zc + rz * 1.3; z += 4) { const D p = path (z); a = std::min (a, p); b = std::max (b, p); }
            w.box[0] = a - rx * 1.35 - 12; w.box[1] = zc - rz * 1.3; w.box[2] = b + rx * 1.35 + 12; w.box[3] = zc + rz * 1.3;
        }
        else if (big == 1)
        {
            const D rz = 15 + r (5) * 4, rx = 8.5 + r (6) * 3, cu = side * (rx + 1.2), zc = w.zc, pz = path (zc);
            w.depth = 1.1; w.rx = rx; w.rz = rz; w.xc = pz + cu;
            const D bz = zc + (r (7) - .5) * rz;
            const std::array<V3, 2> isl { { { cu + side * rx * (r (33) - .5) * .7, zc - rz * (.25 + r (34) * .3), 1.6 + r (35) * 1.4 }, { cu + side * rx * (r (36) - .3) * .6, zc + rz * (.2 + r (37) * .35), 1.4 + r (38) * 1.2 } } };
            w.dist = [=] (D x, D z)
            {
                const D X = x - E->path (z); D d = std::min (ell (X, z, cu, zc, rx, rz), ell (X, z, cu - side * rx * .75, bz, rx * .6, rz * .28));
                for (auto& q : isl) d = std::max (d, q[2] - std::hypot (X - q[0], z - q[1]) * (1 + .15 * std::sin (std::atan2 (z - q[1], X - q[0]) * 3 + p2)));
                return d;
            };
            w.box[0] = w.xc - rx * 1.4 - 10; w.box[1] = zc - rz * 1.35; w.box[2] = w.xc + rx * 1.4 + 10; w.box[3] = zc + rz * 1.35;
        }
        else if (big == 2)
        {
            const D zc = w.zc; std::vector<std::array<D, 4>> P;
            for (int k = 0; k < 10; ++k) P.push_back ({ (ih (s, k, 611) - .5) * 24, zc + (ih (s, k, 612) - .5) * 34, 2.4 + ih (s, k, 613) * 3.4, 2.2 + ih (s, k, 614) * 3 });
            w.depth = .32; w.rx = 13; w.rz = 17; w.xc = path (zc);
            w.dist = [=] (D x, D z) { const D X = x - E->path (z); D d = 99; for (auto& q : P) { const D e = ell (X, z, q[0], q[1], q[2], q[3]); if (e < d) d = e; } return d; };
            w.box[0] = w.xc - 26; w.box[1] = zc - 23; w.box[2] = w.xc + 26; w.box[3] = zc + 23;
        }
        else if (big == 3)
        {
            w.depth = .7; w.cur = .5; w.xc = path (w.zc); w.rz = 6;
            const D sl = (r (9) - .5) * .6, wzc = w.zc, wxc = w.xc;
            auto zc = [=] (D x) { return wzc + sl * (x - wxc) + 3.4 * std::sin (x * .16 + p1) + 1.1 * std::sin (x * .41 + p2); };
            auto zb = [=] (D x) { return wzc + sl * (x - wxc) - 3.2 * std::sin (x * .14 + p1 + .8) + 1.5; };
            const D px = wxc + side * 7.5, pzz = zc (px), xm = wxc;
            w.dist = [=] (D x, D z)
            {
                const D d0 = std::min ({ std::abs (z - zc (x)) * .8 - (1.7 + .8 * std::sin (x * .19 + p1)), std::abs (z - zb (x)) * .84 - (.7 + .3 * std::sin (x * .3 + p2)), ell (x, z, px, pzz, 4.6, 3.7) });
                const D e = std::abs (x - xm) - 22; return d0 + (e > 0 ? e * .6 : 0);
            };
            w.box[0] = wxc - 29; w.box[1] = wzc - 24; w.box[2] = wxc + 29; w.box[3] = wzc + 24;
        }
        else if (pond)
        {
            w.depth = .5 + r (10) * .5; D rx, rz;
            if (kind == 0) { rx = 3.6 + r (5) * 1.6; rz = rx * (.9 + r (6) * .3); }
            else if (kind == 1) { rx = 2.2 + r (5); rz = 8 + r (6) * 3; }
            else if (kind == 2) { rx = 6 + r (5) * 1.5; rz = rx; }
            else if (kind == 3) { rx = 3.3; rz = 7.2; }
            else if (kind == 4) { rx = 9 + r (5) * 2; rz = 4 + r (6); }
            else { rx = 2.3 + r (5) * .6; rz = rx; w.glow = 1; w.depth = .8; }
            w.rx = rx; w.rz = rz; w.xc = path (w.zc) + (kind == 4 ? side * 2 : side * rx * (.3 + .75 * r (7)));
            const D xc = w.xc, zc = w.zc;
            if (kind == 2) { const D ri = 1.5 + r (11); w.dist = [=] (D x, D z) { return std::max (ell (x, z, xc, zc, rx, rz), ri - std::hypot (x - xc, z - zc) * (1 + .15 * std::sin (std::atan2 (z - zc, x - xc) * 3 + p2))); }; }
            else if (kind == 3) { const D ox = side * 1.4; w.dist = [=] (D x, D z) { return std::min (ell (x, z, xc - ox, zc - 3.4, 3.2, 3.5), ell (x, z, xc + ox, zc + 3.7, 2.6, 3)); }; }
            else w.dist = [=] (D x, D z) { return ell (x, z, xc, zc, rx, rz); };
            w.box[0] = xc - rx * 1.35 - 1.5; w.box[1] = zc - rz * 1.35; w.box[2] = xc + rx * 1.35 + 1.5; w.box[3] = zc + rz * 1.35;
        }
        else
        {
            w.depth = .3 + r (10) * .25; w.cur = .35; w.xc = path (w.zc); w.rz = 3;
            const D wzc = w.zc, wxc = w.xc; const int SEGn = SEG;
            if (kind == 2 || kind == 3)
            {
                const D sd = kind == 2 ? -1 : 1;
                auto xc = [=] (D z) { return E->path (z) + sd * (3.4 + 1.6 * std::sin (z * .13 + p1)); };
                w.dist = [=] (D x, D z) { const D e = std::abs (z - wzc) - 19.0 * SEGn / 56; return std::abs (x - xc (z)) - (.8 + .35 * std::sin (z * .31 + p1)) + (e > 0 ? e * .5 : 0); };
                w.box[0] = wxc - 14; w.box[1] = wzc - 22; w.box[2] = wxc + 14; w.box[3] = wzc + 22;
            }
            else
            {
                const D sl = kind == 1 ? -.4 : kind == 0 ? .4 : (r (9) - .5) * .5;
                auto zc = [=] (D x) { return wzc + sl * (x - wxc) + 1.8 * std::sin (x * .23 + p1); };
                std::function<D (D, D)> d0;
                if (kind == 4)
                {
                    auto zb = [=] (D x) { return wzc + sl * (x - wxc) - 1.9 * std::sin (x * .23 + p1 + .6) + .6; };
                    d0 = [=] (D x, D z) { return std::min (std::abs (z - zc (x)) * .86 - (.5 + .2 * std::sin (x * .37 + p1 * 2)), std::abs (z - zb (x)) * .86 - (.42 + .18 * std::sin (x * .41 + p2))); };
                }
                else if (kind == 5) d0 = [=] (D x, D z) { return std::abs (z - zc (x)) * .86 - (.6 + 2.6 * sstep (-10, 9, (x - wxc) * side) + .3 * std::sin (x * .37 + p1 * 2)); };
                else d0 = [=] (D x, D z) { return std::abs (z - zc (x)) * .86 - (.75 + .4 * std::sin (x * .37 + p1 * 2)); };
                const D xm = wxc;
                w.dist = [=] (D x, D z) { const D e = std::abs (x - xm) - 17; return d0 (x, z) + (e > 0 ? e * .5 : 0); };
                w.box[0] = wxc - 23; w.box[1] = wzc - 22; w.box[2] = wxc + 23; w.box[3] = wzc + 22;
            }
        }
        {
            D lo = std::min (baseH (w.xc, w.zc), baseH (path (w.zc), w.zc));
            const D rx = w.pond ? w.rx + 2 : 12, rz = w.pond ? w.rz + 2 : 5;
            for (int k = 0; k < 10; ++k) { const D a = k / 10.0 * 6.283; lo = std::min (lo, baseH (w.xc + std::cos (a) * rx, w.zc + std::sin (a) * rz)); }
            w.wl = lo - .3;
        }
        if (big == 4)
        {
            D lo = 1e9;
            for (D z = w.zc - w.rz - 2; z <= w.zc + w.rz + 2; z += 4) for (D a : { -1.15, -.5, 0.0, .5, 1.15 }) lo = std::min (lo, baseH (path (z) + a * w.rx, z));
            w.wl = lo - .3;
        }
        if (w.pool || w.tight) w.wl = w.wlFix;
    }
    segCache[s] = wp;
    return wp;
}

D H_wd = 9, H_wl = -99, H_m = 0, H_pd = 0;
D height (D x, D z)
{
    D h = baseH (x, z);
    const D dp = std::abs (x - path (z)), trail = 1 - sstep (.5, 2.4, dp);
    { const D fl = std::max (placeW (z, 14), placeW (z, 7)) * (1 - sstep (1.5, 5.5, dp)); if (fl > 0) h = mix (h, baseH (path (z), z), fl); }
    D cw = 0, cyy = 0, cmT = 0, cmW = 0;      // every house of the village stands on a levelled yard
    if (! noCab && placeW (z, 7) > 0)
    {
        const int j0 = (int) jsRound (z / CBP);
        for (int j = j0 - 2; j <= j0 + 2; ++j)
        {
            const Cabin cb = cabin (j); if (! cb.ok) continue;
            const D dx = x - cb.x, dz = z - cb.z, d = std::hypot (dx, dz), r0 = 3.5 * cb.sc;
            if (cb.type == 3)       // the hill a house is dug into is made of the ground itself
            {
                const D lx = (dx * cb.fx + dz * cb.fz) / cb.sc, lz = (-dx * cb.fz + dz * cb.fx) / cb.sc, rr = std::hypot (lx + 2.4, lz) / 7.5;
                if (rr < 1) { const D wm = (1 - sstep (.72, 1, rr)) * sstep (1.8, 3.5, dp); if (wm > cmW) { cmW = wm; cmT = cb.y + 3.5 * cb.sc * (1 - rr * rr) * (1 - rr * rr) * (1 - sstep (.2, 2.4, lx) * (1 - sstep (2.6, 4.6, std::abs (lz)))); } }
            }
            if (d >= r0 + 4.5) continue;
            D wg = 1 - sstep (r0, r0 + 4.5, d); if (cb.type == 3) wg *= sstep (-.5, 2, dx * cb.fx + dz * cb.fz);
            if (wg > cw) { cw = wg; cyy = cb.y; }
        }
    }   // the festival path is level from side to side: it cuts into the slope it crosses
    {
        const D sd = x > path (z) ? 1 : -1, pb = placeAt (x, z, .5).bk;
        h += ((vnoise (z * .02, sd * 3.7 + 10, 11) - .42) * 4.2 * pb + (pb > 1.5 ? .5 : 0)) * sstep (2.2, 10, dp) * (.4 + hillsAt (z) * 1.3);
    }
    const D gw = std::max ({ placeW (z, 13), placeW (z, 14) * .7, placeW (z, 7) * .6 });
    D m = fbm (x * .3, z * .3, 5, 3); m = std::pow (sstep (.36, .72, m), 1.3);
    const D b = (fbm (x * 1.25, z * 1.25, 9, 2) - .5) * .18;
    H_m = m * (1 - trail * .85) * (1 - gw * .85); h += (m * moundsAt (z) * 1.25 + b) * (1 - trail * .85) * (1 - gw * .85) - trail * .05; if (cw > 0) h = mix (h, cyy, cw); if (cmW > 0) h = std::max (h, mix (h, cmT, cmW * (1 - cw)));
    { const D tw = placeW (z, 9); if (tw > 0) h += tw * 2.2 * sstep (1.7, 4.8, dp) * (.8 + .4 * vnoise (x * .15, z * .15, 12)); }
    H_pd = 0;
    H_wd = 9; H_wl = -99;
    const int s0 = (int) std::floor (z / SEG);
    D HD[5]; bool inW = false;
    for (int s = s0 - 2; s <= s0 + 2; ++s)
    {
        const Water& w = *waterSeg (s); if (! w.on) { HD[s - s0 + 2] = 1e9; continue; }
        const D d = w.dist (x, z); HD[s - s0 + 2] = d; if (d <= 0) inW = true;
        if (d < H_wd) { H_wd = d; H_wl = w.wl; }
        if (d <= 0) h = w.wl + std::max (-w.depth, d * .5);
        else if (d < 26) { const D he = h - w.wl - .16; h = w.wl + .16 * sat (d / .8) + (he > 0 ? he * sstep (w.bk0 != 0 ? w.bk0 : 1, w.bk1 != 0 ? w.bk1 : 15, d) : he * (w.tight ? sstep (.6, 1.5, d) : sstep (11, 26, d))); }
    }
    // no ground under a water's sheet may lie below its level outside its outline, or the water would show beyond its banks
    if (! inW) for (int s = s0 - 2; s <= s0 + 2; ++s)
    {
        const D d = HD[s - s0 + 2]; if (d > 1e8) continue;
        const Water& w = *waterSeg (s); const D* B = w.box; const D ob = std::max ({ B[0] - x, x - B[2], B[1] - z, z - B[3], 0.0 }), om = w.tight ? .8 : 6.0; if (ob >= om) continue;
        const D tg = w.wl + .16 * sat (d / .8); if (h < tg) h = mix (tg, h, sstep (0, om, ob));
    }
    return h;
}

// landmarks: one-off sights beside or across the path
struct Landmark { bool ok = false; D z = 0, x = 0; int type = 0; D seed = 0; };
std::unordered_map<int, Landmark> lmCache;
D landSpan() const { return 440 - WP.lm * 320; }
Landmark landmark (int i)
{
    if (i < 1 || WP.lm <= .02) return {};
    if (auto f = lmCache.find (i); f != lmCache.end()) return f->second;
    const D L = landSpan(); D z = i * L + (ih (i, 2, 321) - .5) * L * .4; Landmark m;
    if (placeId (std::floor (z / placeLen())) >= 13) { lmCache[i] = m; return m; }
    for (int t = 0; t < 4; ++t)
    {
        height (path (z), z);
        if (H_wd >= 8.9) { m.ok = true; m.z = z; m.x = path (z); m.type = (int) std::floor (ih (i, 7, 321) * 5) % 5; m.seed = std::floor (ih (i, 9, 321) * 1e9) + 7; break; }
        z += 26;
    }
    lmCache[i] = m; return m;
}

// cabins of the village: set back in the woods, each with its own side path
struct Cabin { bool ok = false; D x = 0, z = 0, y = 0, yaw = 0, sd = 0; int type = 0; D sc = 0, hue = 0, dx = 0, dz = 0, px = 0, pz = 0, fx = 0, fz = 0; bool far = false, lake = false; };
std::unordered_map<int, Cabin> cabCache; bool noCab = false; static constexpr D CBP = 5.6;
Cabin cabin (int j)
{
    if (auto f = cabCache.find (j); f != cabCache.end()) return f->second;
    Cabin c; const D z = j * CBP + (ih (j, 1, 871) - .5) * 2.4, L = placeLen();
    if (j > 0 && placeId (std::floor ((z - 4) / L)) == 7 && placeId (std::floor ((z + 4) / L)) == 7)
    {
        const int sS = (int) std::floor (z / SEG); const bool lkS = vlakeSeg (sS);
        const D sd = lkS && j % 3 ? -waterSeg (sS)->side : (j % 2 ? 1 : -1) * (ih (j, 2, 871) < .25 ? -1 : 1); D dist = 6.5 + ih (j, 3, 871) * 7, x = path (z) + sd * dist; bool far = false;
        cabCache[j] = {}; const bool sv = noCab; noCab = true;
        D y = height (x, z);
        if (H_wd <= 5.5) { far = true; for (int k = 0; k < (lkS ? 17 : 12) && H_wd <= 5.5; ++k) { dist += 2.5; x = path (z) + sd * dist; y = height (x, z); } }   // where the pond lies in the way the house stands on its far bank, and boards cross the water to it
        if (H_wd > 5.5)
        {
            const D yaw = (sd > 0 ? 3.14159 : 0) + (ih (j, 4, 871) - .5) * (far ? .6 : 1.5), fx = std::cos (yaw), fz = -std::sin (yaw), yb = height (x - fx * 4.5, z - fz * 4.5), yf = height (x + fx * 4, z + fz * 4);
            const bool hill = (yb - yf > .8 && ih (j, 9, 871) < .62) || ih (j, 9, 871) < .2; static const int TY[14] = { 0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 5, 6, 7, 9 };
            const int type = hill ? 3 : TY[(int) std::floor (ih (j, 6, 871) * 14) % 14];
            const D sc = type == 4 ? .6 + ih (j, 7, 871) * .2 : type == 3 ? .82 + ih (j, 7, 871) * .28 : .72 + ih (j, 7, 871) * .4, zp = z + fz * dist * .9 + (ih (j, 5, 871) - .5) * 3;
            y = hill ? std::min (y, yf + .15) : (y + yb + yf) / 3;
            c.ok = true; c.x = x; c.z = z; c.y = y; c.yaw = yaw; c.sd = sd; c.type = type; c.sc = sc; c.hue = ih (j, 8, 871);
            c.dx = x + fx * 3.6 * sc; c.dz = z + fz * 3.6 * sc; c.px = path (zp) + sd * 1.2; c.pz = zp; c.fx = fx; c.fz = fz; c.far = far; c.lake = far && lkS;
        }
        noCab = sv;
    }
    cabCache[j] = c; return c;
}
void worldReset()
{
    cabCache.clear(); gbCache.clear(); gcum.assign (1, 0.0); gcumC.clear(); SEG = (int) jsRound (56 - 14 * std::min (1.0, std::max (0.0, (WP.wfreq - .6) / .4)));
    releaseWaters(); segCache.clear(); placeCache.clear(); lmCache.clear();
}
