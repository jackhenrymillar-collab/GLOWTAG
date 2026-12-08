// Forest: the walk, the music and the air (port of the engine half of 09_app.js). Included inside Forest::Engine.

struct Vals {
   #define X(key, def, label, card, drawing) float key = def;
    FOREST_FADERS (X)
   #undef X
} V;
int look = 0, form = 0, quality = 0, qAuto = 2, capKind = 0, treeKind = 0, wpick = 0, placeLock = 0; bool leafSh = true;
int PMV[5] = { 0, 0, 0, 0, 0 }, MG[4] = { 0, 3, 0, 4 };
D scale = 1, t = 0, fpsA = 60, qT = 0;
const Quality& QL() const { return QLV[quality == 0 ? qAuto : std::min (quality - 1, 3)]; }      // 5, native size, is drawn like extra

struct Music { D swell = 0, eLo = 0, eHi = 0, lo = 0, mi = 0, hi = 0, loud = 0, hit = 0, lastHit = 0; } M;
void music (D dt, D lo, D mi, D hi, D hit)
{
    auto sm = [dt] (D a, D b, D up, D dn) { return a + (b - a) * std::min (1.0, dt * (b > a ? up : dn)); };
    const D prevLo = M.lo;
    M.lo = sm (M.lo, lo, 18, 4); M.mi = sm (M.mi, mi, 3, 1); M.hi = sm (M.hi, hi, 14, 3); M.loud = sm (M.loud, (lo + mi + hi) / 3, 2, .6); M.swell = sm (M.swell, std::min (1.0, M.loud * 1.6), .45, .22);
    M.eLo = sm (M.eLo, lo, 5, 1.4); M.eHi = sm (M.eHi, hi, 6, 1.8);
    M.hit = 0;
    if (t - M.lastHit > .25) { if (hit > 0) M.hit = std::min (1.0, hit); else if (lo > .6 && lo - prevLo > .18) M.hit = lo; if (M.hit > 0) M.lastHit = t; }
}

struct Walk
{
    D cz = 12, v = 0, imp = 0, hueK = 0, drift = 0, waves[4][2] = { { 99, 0 }, { 99, 0 }, { 99, 0 }, { 99, 0 } };
    int wi = 0, si = 0, pn = 0;
    struct { D fog = 1, mist = 1, moon = 1, haze = 1, ft[3] = { 1, 1, 1 }; bool init = false; } pe;
    static constexpr int NSH = 24; D sh[NSH][2]; Walk() { for (auto& w : sh) { w[0] = 999; w[1] = 0; } }
    D beat = 0, gy = 0, ty = 0, stv = 0, startle = 0; bool hasGy = false;
} W;
struct Cam { V3 pos { 0, 1, 0 }, tgt { 0, 1, 1 }, up { 0, 1, 0 }, fwd { 0, 0, 1 }; D ground = 0; } CAM;
bool testCam = false; D camT[6] = {};

D groundAt (D z)
{
    const D x = path (z), h = height (x, z);
    return std::max ({ h, H_wl > -90 && H_wd < 0 ? H_wl + (V.walk > .02 ? .14 : 0) : -99, deckY (z) + .04, ftwY (z) + .04 });
}
void applyWorld()
{
    const float* F = FORMS[form].f;
    WP.hills = V.hills * F[5]; WP.mounds = V.mounds; WP.wind = V.wind; WP.wfreq = std::min (1.0, V.wfreq + std::max (0.0, (D) F[4])); WP.wmix = V.wmix; WP.wbig = V.wbig; WP.theme = V.ptheme;
    WQ.mh = V.mheight < .5 ? .5 + V.mheight : 1 + (V.mheight - .5) * 2.4; WQ.th = V.theight < .5 ? .6 + V.theight * .8 : 1 + (V.theight - .5) * 1.6; WQ.size = (.45 + V.size * 1.1) * F[2]; WQ.sizeMax = 1.55 * F[2]; WQ.sizevar = V.sizevar; WP.plen = V.plen; WP.lm = V.lm; WP.place = placeLock; WP.ench = form == 5 ? 1 : 0; { const float cw[8] = { V.capw0, V.capw1, V.capw2, V.capw3, V.capw4, V.capw5, V.capw6, V.capw7 }; for (int k = 0; k < 8; ++k) WQ.capw[k] = cw[k]; } WP.tmush = V.tmush; WP.clog = V.logs > 0 ? V.clog : 0;
    WP.treeD = std::min (1.0, V.trees * 1.25 * F[1]); WP.wpick = wpick; WQ.cap = capKind; WQ.tree = treeKind;
    clearChunks(); W.hasGy = false;
}
void nextWater()
{
    for (int s = (int) std::floor (W.cz / SEG); s < (int) std::floor (W.cz / SEG) + 60; ++s)
    {
        const Water& w = *waterSeg (s);
        if (w.on && w.zc - 12 > W.cz + 2) { W.cz = w.zc - (w.pond ? w.rz + 7 : 9); W.hasGy = false; hasPrev = false; return; }
    }
}
// shockwave speed in metres a second: as it was up to the middle of the fader, then rising fast to 120
static D shockSpeed (D p) { const D q = std::max (p - .5, 0.0); return 5 + p * 30 + q * q * 340; }
void tick (D dt, D lo, D mi, D hi, D hit)
{
    t += dt; music (dt, lo, mi, hi, hit); const D mu = V.music;
    {
        D f = 0, m = 0, mo = 0, hz = 0, ft[3] = { 0, 0, 0 }; int cnt[NP] = {};
        for (int q = 0; q < 8; ++q) { const Place& p = placeAt (path (W.cz + 8), W.cz + 8, (q + .5) / 8); for (int i = 0; i < 3; ++i) ft[i] += p.ft[i] / 8; f += p.fog; m += p.mist; mo += p.moon; hz += p.haze; ++cnt[&p - PLACES]; }
        const D k = W.pe.init ? std::min (1.0, dt * .6) : 1; W.pe.init = true;
        for (int i = 0; i < 3; ++i) W.pe.ft[i] += (1 + (ft[i] - 1) * V.ptheme - W.pe.ft[i]) * k;
        W.pe.haze += (hz / 8 - W.pe.haze) * k; W.pe.fog += (f / 8 - W.pe.fog) * k; W.pe.mist += (m / 8 - W.pe.mist) * k; W.pe.moon += (mo / 8 - W.pe.moon) * k;
        W.pn = (int) (std::max_element (cnt, cnt + NP) - cnt);
    }
    const D want = (.1 + V.speed * V.speed * 5) * (1 - mu * V.mloud * .6 + mu * V.mloud * M.loud * 3.2); W.v += (want - W.v) * std::min (1.0, dt * 1.2);
    if (M.hit > 0)
    {
        W.imp += M.hit * mu * V.mlunge * 1.6; W.waves[W.wi][0] = -3; W.waves[W.wi][1] = M.hit; W.wi = (W.wi + 1) % 4;
        {   // a new shockwave takes the place of the one that has gone furthest, and waits until the last one is 3 m out,
            // so a slow wave is never cut short by the hits that follow it
            int far = 0; D near = 1e9; for (int i = 0; i < Walk::NSH; ++i) { if (W.sh[i][0] > W.sh[far][0]) far = i; near = std::min (near, W.sh[i][0]); }
            if (near > 1) { W.sh[far][0] = -2; W.sh[far][1] = std::min (1.0, .45 + M.hit * .6); }
        } W.beat = 1; W.stv = 1; W.hueK += M.hit * mu * V.mcol * .12;
    }
    W.imp *= std::exp (-dt * 2.6); W.hueK *= std::exp (-dt * 1.2); W.drift += dt * V.hdrift * .05; W.cz += (W.v + W.imp) * dt;
    for (auto& w : W.waves) { w[0] += dt * 4; w[1] *= std::exp (-dt * .5); }
    for (auto& w : W.sh) w[0] += dt * shockSpeed (V.pspd);
    W.beat *= std::exp (-dt / (.03 + V.ptail * V.ptail * 1.96)); W.stv *= std::exp (-dt / 1.4); W.startle += (W.stv - W.startle) * std::min (1.0, dt * 3.5);
    const D z = W.cz, eye = .3 + V.eye * 1.5 + V.eye * V.eye * V.eye * 2.9;
    D g = 0; for (int k = 0; k < 9; ++k) g += groundAt (z - 2 + k * .8); g /= 9;
    D g2 = 0; for (int k = 0; k < 4; ++k) g2 += groundAt (z + 4 + k * 1.2); g2 /= 4;
    D hm = -1e9, hn = -1e9; for (int k = 0; k < 7; ++k) { const D q = groundAt (z - .5 + k * .5); hm = std::max (hm, q); if (k < 4) hn = std::max (hn, q); } g = std::max (g, hm - .25 * eye);   // on a steep climb the eye keeps clear of the rise just ahead
    if (! W.hasGy) { W.hasGy = true; W.gy = g; W.ty = g2; }
    const D kk = std::min (1.0, dt * 1.4); W.gy += (g - W.gy) * (g > W.gy ? std::min (1.0, dt * 3) : kk); W.ty += (g2 - W.ty) * kk;
    const D bob = V.bob * .03 * std::sin (z * 3.1) * eye; CAM.ground = W.gy; CAM.pos = { path (z), std::max (W.gy + eye + bob, hn + std::min (.55, .22 + eye * .3)), z };
    const D tx = path (z + 6), ty2 = W.ty + eye + (V.tilt - .5) * 5 - .25; CAM.tgt = { tx, mix (CAM.pos[1], ty2, .75), z + 6 }; CAM.fwd = v3::norm (v3::sub (CAM.tgt, CAM.pos));
    const D roll = V.bob * .01 * std::sin (z * 1.55) - (path (z + 3) - path (z)) * .01; CAM.up = { std::sin (roll), std::cos (roll), 0 };
    if (testCam) { CAM.pos = { camT[0], groundAt (camT[2]) + camT[1], camT[2] }; CAM.tgt = { camT[3], CAM.pos[1] + camT[4], camT[5] }; CAM.fwd = v3::norm (v3::sub (CAM.tgt, CAM.pos)); }
}

struct Env
{
    V3 moonD, moonC, skyA, skyB, ambSky, ambGnd, fogC, fogC2, shaftC;
    D fest = 0, vil = 0, show = 0, pond = 0, pondH = 0, tw = 0, twA = 0, twB = 0, fogD, mistD, capDark, capGlow, exposure, neon, spotK, hue, spread, sat, sway, waveAmt, hiAmt, glowAmt, lightDens, flowerGlow, bloomK;
    float mus[4]; std::vector<float> dens;
};
Env ENV()
{
    const LookDef& L = LOOKS[look]; const float* F = FORMS[form].f; const D mu = V.music; const auto& pe = W.pe; const D twD = 1 - .8 * ftwW (W.cz + 8), lfD = (1 - .86 * flfW (W.cz + 8)) * twD, amb = 1 - V.dark * .9, mk = L.mk * V.moon * 2 * pe.moon * lfD;
    auto sc = [] (const float* c, D k) { return V3 { c[0] * k, c[1] * k, c[2] * k }; };
    const D yaw = std::atan2 (CAM.fwd[0], CAM.fwd[2]), el = L.low ? .24 : .42, az = yaw + (look % 2 ? -.62 : .62);      // the moon stands off to one side and fairly low, so its light rakes across the trunks
    Env E; E.moonD = v3::norm ({ std::sin (az) * std::cos (el), std::sin (el), std::cos (az) * std::cos (el) });
    const D dm0 = V.mush * 1.3 * F[0], dm = dm0 < 1 ? dm0 : 1 + (dm0 - 1) * 4.2, dt = std::min (1.0, V.trees * 1.25 * F[1]), pl = std::min (1.0, (D) F[3]);
    E.dens.assign ((size_t) NT, 1.0f); std::vector<char> scaled ((size_t) NT, 0); auto set = [&] (int ty, D v) { E.dens[(size_t) ty] = (float) v; scaled[(size_t) ty] = 1; };
    const D fern = V.fern * 1.3 * pl, shrub = V.shrub * 1.4 * pl, flower = V.plants * 1.4 * pl;
    set (TI.fern, fern); set (TI.shrub, shrub); for (int k = 0; k < 4; ++k) set (TI.rock[k], V.rocks * 1.6); set (TI.log, V.logs * 1.5); set (TI.stump, V.logs * 1.5); set (TI.pad, V.lily * 1.3); set (TI.lily, V.lily * 1.3);
    set (TI.flower, flower); set (TI.lantern, V.lantern * 1.2); set (TI.bfly, V.bfly * 1.2); set (TI.moth, V.moth * 1.2); set (TI.vine, V.vines * 1.4); set (TI.frog, V.life * 1.5); set (TI.dfly, V.life * 1.5); set (TI.bat, V.life * 1.5);
    set (TI.plank, V.walk * 2); set (TI.stone, V.walk * 2); set (TI.bough[0], V.boughs * 1.5); set (TI.bough[1], V.boughs * 1.5);
    for (int k = 0; k < 8; ++k) set (TI.m[k], dm);
    set (TI.canopy[0], V.canopy * 1.3); set (TI.canopy[1], V.canopy * 1.3);
    for (int k : { 0, 8, 7, 3, 2, 4 }) set (TI.plants[k], fern); set (TI.plants[5], shrub); set (TI.plants[6], shrub); set (TI.plants[1], flower); set (TI.hollow, V.logs * 1.5);
    for (int ty : { TI.bpost, TI.strs[0], TI.strs[1], TI.lamppost, TI.string[0], TI.string[1], TI.hlamp, TI.tubel, TI.fmet[0], TI.fmet[1], TI.fneon[0], TI.fneon[1], TI.fwrap, TI.ffib, TI.fstake, TI.fflwr, TI.fspot, TI.fpic[0], TI.fpic[1], TI.fpic[2], TI.ffount, TI.flaser }) set (ty, V.lantern * 3);
    for (int k = 0; k < NF2; ++k) if (k != BIVY && k != BIVY2 && k != FPAV && k != FCOVER && k != FPERG && k != VFENCE && k != VBARREL && k != VWOOD && k != VWELL && k != VFIRE) set (TI.f2[k], V.lantern * 3);
    for (int ty : { TI.tarch[0], TI.tarch[1], TI.tvault[0], TI.tvault[1] }) set (ty, V.boughs * 2.5);
    for (int ty : { TI.twig, TI.cone, TI.leafpile, TI.proot }) set (ty, V.litter * 1.5);
    for (int k = 0; k < 6; ++k) set (TI.grass[k], V.grass * V.grass * pl); GDENS = V.grass * V.grass * pl;
    for (int k = 0; k < 7; ++k) for (int v = 0; v < 4; ++v) { set (TI.t[k][v], dt); for (int q = 0; q < 2; ++q) set (TI.iv[k][v][q], V.ivyd * 1.25); }
    // the master density: .75 leaves every amount as set, above adds a little, below takes most of it away; built things stay whole
    const D md = V.dens <= .75 ? .03 + .97 * std::pow (V.dens / .75, 1.8) : 1 + (V.dens - .75) * 1.6;
    for (int ty : { TI.plank, TI.stone, TI.bpost, TI.strs[0], TI.strs[1], TI.lamppost, TI.string[0], TI.string[1], TI.hlamp, TI.tubel, TI.tarch[0], TI.tarch[1], TI.tvault[0], TI.tvault[1], TI.fmet[0], TI.fmet[1], TI.fneon[0], TI.fneon[1], TI.fwrap, TI.ffib, TI.fstake, TI.fflwr, TI.fspot, TI.fpic[0], TI.fpic[1], TI.fpic[2], TI.frope, TI.ffount, TI.flaser, TI.kerb }) scaled[(size_t) ty] = 0;
    for (int k = 0; k < NF2; ++k) scaled[(size_t) TI.f2[k]] = 0;
    for (int ty = 0; ty < NT; ++ty) if (scaled[(size_t) ty]) E.dens[(size_t) ty] *= (float) md;
    GDENS *= md;
    E.moonC = sc (L.moon, mk * .5 * (.35 + .65 * amb)); E.skyA = sc (L.skyA, amb * 1.6 * twD); E.skyB = sc (L.skyB, amb * 1.4 * twD); E.ambSky = sc (L.ambS, amb * 3.2 * lfD); E.ambGnd = sc (L.ambG, amb * 3.2 * lfD);
    E.fogC = sc (L.fog, amb * 1.3 * pe.haze * twD); E.fogC2 = sc (L.fog2, amb * 1.3 * pe.haze); for (size_t i = 0; i < 3; ++i) { E.fogC[i] *= pe.ft[i]; E.fogC2[i] *= pe.ft[i]; }
    E.shaftC = sc (L.shaft, mk * .5 * pe.haze);
    E.tw = ftwW (W.cz + 8); E.twA = 0; E.twB = 0; if (WP.pgeo) { const int s0 = (int) std::floor (W.cz / SEG); for (int s = s0 - 3; s <= s0 + 3; ++s) if (ftwSeg (s)) { E.twA = s * SEG + 6; E.twB = s * SEG + 3 * SEG - 6; break; } }
    E.fogD = (.0035 + V.fog * V.fog * .075) * pe.fog * (1 + 1.5 * E.tw); E.fest = std::max (placeW (W.cz + 8, 14) * (1 - .8 * drW (W.cz + 8)) * (1 - .88 * flfW (W.cz + 8)), (D) V.cmist); E.vil = placeW (W.cz + 8, 7); E.show = fshow (W.cz); E.pond = flzW (W.cz); E.pondH = flzHue ((int) std::floor ((W.cz + 6) / SEG)); E.mistD = V.gmist * V.gmist * .22 * pe.mist * (1 - E.fest); E.capDark = L.capDark; E.capGlow = (1 - L.capDark) * .5; E.exposure = L.exp; E.neon = L.neon; E.spotK = L.spotK;
    E.hue = (L.hue + V.hue - .5) + W.hueK + W.drift; E.spread = V.spread; E.sat = V.sat; E.sway = V.sway * 1.6 * (1 + mu * V.mmid * M.mi * 2.5); E.waveAmt = mu * V.mhit * .12;
    for (int k = 0; k < 4; ++k) { const int src = MG[k]; const D e = src == 1 ? M.eLo : src == 2 ? M.mi : src == 3 ? M.eHi : src == 4 ? M.swell : 0; E.mus[k] = (float) (1 + (src == 0 ? 0 : mu * V.mglow * 2.4 * e)); }
    E.hiAmt = mu * V.mhigh; E.glowAmt = .55 + V.gill * .9; E.lightDens = dm * md; E.flowerGlow = V.gflower * 2.2; E.bloomK = 1;
    return E;
}

// what the world is made from: when any of it changes, the forest is grown again (after a short wait, so a
// fader being dragged does not regrow it at every step)
std::vector<float> worldKey, appliedKey; D regenAt = -1; bool started = false;
std::vector<float> keyNow() const
{
    return { V.ptheme, V.wbig, V.lm, V.plen, V.trees, V.logs, V.hills, V.mounds, V.wind, V.wfreq, V.wmix, V.size, V.sizevar, V.tmush, V.clog, V.mheight, V.theight, V.capw0, V.capw1, V.capw2, V.capw3, V.capw4, V.capw5, V.capw6, V.capw7, (float) form, (float) capKind, (float) treeKind, (float) wpick, (float) placeLock, (float) WP.pgeo };
}
// The forest is drawn at most about 60 times a second. On a faster screen the picture before is shown again in
// between, but only while less than 12 ms have passed since the last one was drawn: as soon as drawing itself takes
// longer than one refresh, every refresh draws again, so a heavy picture is never slowed further by this.
D heldDt = 0; float heldHit = 0; unsigned int lastPic = 0; int lastOutW = 0, lastOutH = 0;
unsigned int step (const Params& p0, D dt, int outW, int outH)
{
    if (lastPic != 0 && heldDt + dt < .012 && outW == lastOutW && outH == lastOutH && started && ! chunks.empty())
    {
        heldDt += dt; heldHit = std::max (heldHit, p0.hit); return lastPic;
    }
    Params p = p0; p.hit = std::max (p.hit, heldHit); dt += heldDt; heldDt = 0; heldHit = 0; lastOutW = outW; lastOutH = outH;
    std::memcpy (&V, p.v, sizeof (V));
    look = std::min (std::max (p.look, 0), numLooks - 1); form = std::min (std::max (p.form, 0), numForms - 1); capKind = std::min (std::max (p.cap, 0), 8); treeKind = std::min (std::max (p.tree, 0), 7);
    const int oldPick = wpick; wpick = std::min (std::max (p.water, 0), 16); placeLock = std::min (std::max (p.place, 0), NP); WP.pgeo = p.placeGeometry ? 1 : 0; leafSh = p.leafShadows;
    if (std::min (std::max (p.quality, 0), 5) != quality) { quality = std::min (std::max (p.quality, 0), 5); scale = 1; qAuto = 2; qT = t + 3; }
    for (int i = 0; i < 5; ++i) PMV[i] = std::min (std::max (p.pulse[i], 0), 3); for (int i = 0; i < 4; ++i) MG[i] = std::min (std::max (p.glowWith[i], 0), 4);
    testCam = p.testCamera; for (int i = 0; i < 6; ++i) camT[i] = p.camera[i];
    const D aspect = (D) outW / std::max (1, outH); wideK = std::max (1.0, aspect / (16.0 / 9.0));
    const auto key = keyNow(); bool regrown = false; (void) oldPick;
    if (! started) { started = true; worldKey = appliedKey = key; applyWorld(); if (p.startAt >= 0) W.cz = p.startAt; regrown = true; }
    else
    {
        if (key != worldKey) { worldKey = key; regenAt = t + .35; }
        if (regenAt >= 0 && t >= regenAt) { regenAt = -1; if (worldKey != appliedKey) { appliedKey = worldKey; applyWorld(); regrown = true; } }
    }
    if (regrown) { if (wpick != 0 && wpick != lastJumpPick) nextWater(); lastJumpPick = wpick; }     // a water kind was picked: walk on to the next one
    tick (dt, p.lo, p.mid, p.hi, p.hit);
    updateChunks (CAM.pos[2], chunks.empty());
    // how fast it is going: on auto, step the quality down when it cannot keep up
    fpsA = fpsA * .95 + (1 / std::max (dt, .001)) * .05;
    if (quality == 0 && t - qT > 2.5) { qT = t; if (fpsA < 34 && qAuto > 0) --qAuto; else if (fpsA < 34 && scale > .5) scale *= .85; }
    // The size it is worked out at: up to 1080 lines times the sharpness chosen, or (native) every pixel it is shown
    // with. Then it is brought to the size it is shown at and sharpened.
    const int ow = std::min (8192, std::max (64, outW)), oh = std::min (8192, std::max (64, outH));
    const D k = scale * QL().s, base = std::min (1080, std::max (540, outH));
    int h = std::max (64, (int) jsRound (base * k)), w = std::min (8192, std::max (64, (int) jsRound (h * aspect)));
    if (quality == 5 || (std::abs (h - oh) <= 2 && std::abs (w - ow) <= 2)) { w = ow; h = oh; }
    draw (w, h);
    return lastPic = present (ow, oh);
}
int lastJumpPick = 0;
