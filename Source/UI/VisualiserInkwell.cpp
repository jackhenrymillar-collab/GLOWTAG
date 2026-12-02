#include "VisualiserRender.h"

using namespace juce::gl;

// Inkwell, a second take on ink, made from the mockup (tools/visualiser/mockup.html: wkRender and its helpers).
// The ink is a real fluid worked out on a small grid 240 rows high: its velocity is stirred by the drops and plumes
// and kept from squashing by twenty pressure passes; the dye rides on it. The picture is then folded through the
// mirrors and lit from inside the ink.
namespace Vis
{
static float clampf (float v, float a = 0.0f, float b = 1.0f) { return juce::jlimit (a, b, v); }
static float tri (float v) { const float m = std::fmod (v, 2.0f); return 1.0f - std::abs (1.0f - (m < 0.0f ? m + 2.0f : m)); }

static juce::Colour hslColour (float degrees, float s, float l)
{
    float h = std::fmod (degrees / 360.0f, 1.0f);
    if (h < 0.0f) h += 1.0f;
    return juce::Colour::fromHSL (h, s, l, 1.0f);
}
static void uniformColour (GLint at, juce::Colour c) { glUniform3f (at, c.getFloatRed(), c.getFloatGreen(), c.getFloatBlue()); }

// The picture look (the sixth) has its own simple mirrors: off, 2, 4, 6 or 8
static bool pictureLook (const Settings& S) { return S.w[C::wsurface] == 5; }
int Renderer::iwPieces (const Settings& S) const
{
    static const int count[] = { 2, 2, 4, 6, 8 };
    return pictureLook (S) ? count[juce::jlimit (0, 4, S.w[C::wpmir])] : juce::roundToInt (2.0f + S.v[F::wpieces] * 14.0f);
}
int Renderer::iwMirror (const Settings& S) const
{
    static const int kind[] = { 0, 1, 2, 3, 3 };      // off, book, cross, wheel, wheel
    return pictureLook (S) ? kind[juce::jlimit (0, 4, S.w[C::wpmir])] : S.w[C::wmtype];
}
float Renderer::iwZoom (const Settings& S) const { return pictureLook (S) ? 1.0f : std::pow (2.0f, (0.5f - S.v[F::wzoom]) * 2.4f); }

void Renderer::ensureInkwell (float aspect)
{
    const int h = 240, w = juce::jmax (8, juce::roundToInt ((float) h * aspect));
    if (iwVel[0].w == w && iwVel[0].h == h) return;
    for (auto* t : { iwVel, iwPr, iwDye }) { t[0].make (w, h); t[1].make (w, h); }
    // The dye's fourth channel is the anywhere plumes' own light, so it starts dark (make() clears alpha to 1)
    glClearColor (0, 0, 0, 0);
    for (auto& d : iwDye) { glBindFramebuffer (GL_FRAMEBUFFER, d.fbo); glClear (GL_COLOR_BUFFER_BIT); }
    iwV = iwP = iwD = 0;
    iw.seed = true;
}

// A drop of ink, or a push with no ink (all channels 0). It lands inside the water: a point past an edge is folded back
void Renderer::iwSplat (float x, float y, float r, float a, const float* ch, float vx, float vy)
{
    const float sw = iwVel[0].h > 0 ? (float) iwVel[0].w / (float) iwVel[0].h : 1.6f;
    iw.q.push_back ({ sw * tri (x / sw), tri (y), r, a, { ch[0], ch[1], ch[2] }, vx, vy, iw.lit });
    if (iw.q.size() > 64) iw.q.erase (iw.q.begin());
}

// Which ink a new drop is: the louder a band, the likelier its ink (lows ink 1, mids ink 2, highs ink 3)
void Renderer::iwChannel (float* ch)
{
    const float b[] = { 0.2f + iw.sb[0], 0.2f + iw.sb[1] * 0.9f, 0.2f + iw.sb[2] * 0.8f }, u = random.nextFloat() * (b[0] + b[1] + b[2]);
    const int k = u < b[0] ? 0 : u < b[0] + b[1] ? 1 : 2;
    ch[0] = k == 0 ? 1.0f : 0.0f; ch[1] = k == 1 ? 1.0f : 0.0f; ch[2] = k == 2 ? 1.0f : 0.0f;
}

void Renderer::iwEmit (float dt, float sw, int fm, const Settings& S)
{
    const auto& V = S.v;
    auto R = [this] { return random.nextFloat(); };
    const float ink = V[F::wink] * 2.0f, lv = 0.35f + level * 0.9f, sz = 0.012f + V[F::wdrop] * 0.05f, spr = V[F::wspread], t = (float) std::fmod (T, 3600.0);
    float ch[3];
    auto one = [] (int i, float* c) { c[0] = i == 0 ? 1.0f : 0.0f; c[1] = i == 1 ? 1.0f : 0.0f; c[2] = i == 2 ? 1.0f : 0.0f; };
    if (iw.seed)
    {
        iw.seed = false;
        iw.q.clear();
        for (int i = 0; i < 6; ++i) { iwChannel (ch); iwSplat (sw * (0.5f + (R() - 0.5f) * 0.7f), 0.25f + R() * 0.55f, 0.05f + R() * 0.05f, 0.7f, ch); }
    }
    if (fm == 0)            // drops fall into dark water
    {
        iw.acc += dt * 2.5f * V[F::wink] * lv;
        while (iw.acc > 1.0f)
        {
            iw.acc -= 1.0f;
            const float x = sw * (0.5f + (R() - 0.5f) * (0.15f + spr * 0.85f));
            iwChannel (ch);
            iwSplat (x, 0.9f + R() * 0.06f, sz * (0.7f + R() * 0.6f), 0.9f * ink, ch, 0.0f, -(0.12f + 0.4f * V[F::wweight]) * V[F::wbillow] * 2.0f);
        }
    }
    else if (fm == 1)       // plumes rise from below
        for (int i = 0; i < 3; ++i)
        {
            const float b = iw.sb[i], x = sw * (0.5f + (float) (i - 1) * (0.1f + spr * 0.3f) + 0.04f * std::sin (t * 0.23f + (float) i * 2.0f));
            one (i, ch);
            iwSplat (x, 0.05f, sz * 1.3f, dt * ink * (0.6f + 2.6f * b), ch, 0.0f, dt * V[F::wbillow] * 2.9f * (0.4f + b));
        }
    else if (fm == 2)       // veils drift across on a current
        for (int i = 0; i < 3; ++i)
        {
            const float b = iw.sb[i], y = 0.5f + (float) (i - 1) * (0.12f + spr * 0.25f) + 0.12f * std::sin (t * 0.17f + (float) i * 2.3f);
            one (i, ch);
            iwSplat (0.03f * sw, y, sz * 1.5f, dt * ink * (0.6f + 2.6f * b), ch, dt * V[F::wbillow] * 3.0f * (0.4f + b), 0.0f);
        }
    else if (fm == 3)       // rings fired out from the middle
    {
        iwChannel (ch);
        iwSplat (sw * 0.5f, 0.5f, sz * 1.1f, dt * ink * 0.7f, ch);
        iw.acc += dt * 0.75f * V[F::wink] * lv;
        if (iw.acc > 1.0f) { iw.acc = 0.0f; iwRing (0.5f, S); }
    }
    else                    // tendrils hang from the top
    {
        const int n = 4 + juce::roundToInt (spr * 4.0f);
        for (int i = 0; i < n; ++i)
        {
            const float x = sw * (0.5f + (((float) i + 0.5f) / (float) n - 0.5f) * (0.4f + spr * 0.55f) + 0.012f * std::sin (t * 0.3f + (float) i * 2.1f)), b = iw.sb[i % 3];
            one (i % 3, ch);
            iwSplat (x, 0.96f, sz * 0.8f, dt * ink * (0.6f + 2.4f * b), ch);
        }
    }
}

void Renderer::iwRing (float str, const Settings& S)
{
    const float a = random.nextFloat() * 6.2832f, sw = iwVel[0].h > 0 ? (float) iwVel[0].w / (float) iwVel[0].h : 1.6f;
    const float sp = S.v[F::wkick] * 1.9f * (0.5f + str) * (0.3f + S.v[F::wbillow] * 1.5f);
    float ch[3];
    iwChannel (ch);
    iwSplat (sw * 0.5f + std::cos (a) * 0.03f, 0.5f + std::sin (a) * 0.03f, 0.03f + S.v[F::wdrop] * 0.04f, 0.9f, ch, std::cos (a) * sp, std::sin (a) * sp);
}

// More sources: plumes that open anywhere on the screen, or shoot out from the middle with each band aimed its own
// way (lows to the sides, highs upward, as set). A plume is a jet: it pushes ink out along its way for its length.
void Renderer::iwPlume (float x, float y, float a, const float* ch, float str, const Settings& S, float lit)
{
    if (iw.plumes.size() >= 6) iw.plumes.erase (iw.plumes.begin());
    iw.plumes.push_back ({ x, y, std::sin (a), std::cos (a), { ch[0], ch[1], ch[2] }, 0.0f, (0.25f + S.v[F::wslen] * 1.8f) * (0.7f + random.nextFloat() * 0.6f), 0.6f + str * 0.6f, lit });
}

void Renderer::iwCentre (int i, float str, const Settings& S)
{
    const float sw = iwVel[0].h > 0 ? (float) iwVel[0].w / (float) iwVel[0].h : 1.6f;
    const float aim[] = { S.v[F::waiml], S.v[F::waimm], S.v[F::waimh] };
    float a = aim[i] * juce::MathConstants<float>::twoPi + (random.nextFloat() - 0.5f) * S.v[F::waims] * 3.2f;
    if (S.w[C::wside] == 1 && random.nextFloat() < 0.5f) a = -a;
    const float ch[] = { i == 0 ? 1.0f : 0.0f, i == 1 ? 1.0f : 0.0f, i == 2 ? 1.0f : 0.0f };
    iwPlume (sw * 0.5f + std::sin (a) * 0.02f, 0.5f + std::cos (a) * 0.02f, a, ch, str, S);
}

void Renderer::iwAnywhere (float str, const Settings& S)
{
    const float sw = iwVel[0].h > 0 ? (float) iwVel[0].w / (float) iwVel[0].h : 1.6f;
    float ch[3];
    iwChannel (ch);
    const float x = sw * (0.08f + random.nextFloat() * 0.84f), y = 0.08f + random.nextFloat() * 0.84f;
    iwPlume (x, y, random.nextFloat() * juce::MathConstants<float>::twoPi, ch, str, S, 1.0f);     // these carry their own light
}

void Renderer::iwSources (float dt, const Settings& S)
{
    const auto& V = S.v;
    const int src = S.w[C::wsrc];
    const bool any = src == 1 || src == 3, ctr = src == 2 || src == 3;
    const float rate = 0.15f + V[F::wsrate] * V[F::wsrate] * 4.0f;
    if (ctr)
        for (int i = 0; i < 3; ++i)
        {
            const float b = iw.sb[i];
            iw.sacc[i] += dt * rate * b * b * 2.2f;
            if (iw.sacc[i] > 1.0f) { iw.sacc[i] = 0.0f; iwCentre (i, b, S); }
        }
    if (any)
    {
        iw.aacc += dt * rate * juce::jmax (0.0f, level - 0.08f) * 1.6f;
        if (iw.aacc > 1.0f) { iw.aacc = 0.0f; iwAnywhere (level, S); }
    }
    const float ink = V[F::wink] * 2.0f, r = 0.012f + V[F::wssize] * 0.05f, push = 0.4f + V[F::wspush] * 4.5f;
    for (auto& pl : iw.plumes)
    {
        pl.t += dt;
        const float k = std::sin (juce::MathConstants<float>::pi * juce::jmin (1.0f, pl.t / pl.life)) * pl.s;
        iw.lit = pl.lit;
        iwSplat (pl.x, pl.y, r * (0.8f + 0.4f * k), dt * ink * 1.6f * k, pl.ch, pl.dx * push * dt * k, pl.dy * push * dt * k);
    }
    iw.lit = 0.0f;
    iw.plumes.erase (std::remove_if (iw.plumes.begin(), iw.plumes.end(), [] (const InkPlume& pl) { return pl.t >= pl.life; }), iw.plumes.end());
}

// The picture's use as the shader knows it, in the picture look only: in front (5), edge flash (6), pools (1), traces (2), casts (4)
int Renderer::iwUse (const Settings& S) const
{
    static const int useOf[] = { 5, 6, 1, 2, 4 };
    return picture != nullptr && pictureLook (S) ? useOf[juce::jlimit (0, 4, S.w[C::wpuse])] : 0;
}

// Edge flash: ink bursts out from points along the picture's outline, lit like the anywhere plumes
void Renderer::iwFlash (float str, const Settings& S)
{
    if (iwUse (S) != 6 || iwVel[0].h == 0) return;
    if (iw.edgesFor != picture.get())
    {
        iw.edgesFor = picture.get();
        iw.edges.clear();
        const int m = Picture::grid;
        const auto& d = picture->distance;
        const float ax = picture->aspect >= 1.0f ? 1.0f : picture->aspect, ay = picture->aspect >= 1.0f ? 1.0f / picture->aspect : 1.0f;
        auto g = [&] (int i) { return d[(size_t) i * 2] - d[(size_t) i * 2 + 1]; };
        for (int yy = 1; yy < m - 1; yy += 2)
            for (int xx = 1; xx < m - 1; xx += 2)
            {
                const int i = yy * m + xx;
                if (g (i) > 0.0f || (g (i + 1) <= 0.0f && g (i - 1) <= 0.0f && g (i + m) <= 0.0f && g (i - m) <= 0.0f)) continue;
                const float gx = (g (i + 1) - g (i - 1)) / ax, gy = (g (i + m) - g (i - m)) / ay, l = juce::jmax (1e-6f, std::hypot (gx, gy));
                iw.edges.push_back ({ ((float) xx + 0.5f) / (float) m, ((float) yy + 0.5f) / (float) m, gx / l, gy / l });
            }
        while (iw.edges.size() > 700) iw.edges.erase (iw.edges.begin() + random.nextInt ((int) iw.edges.size()));
    }
    if (iw.edges.empty()) return;
    const auto& V = S.v;
    const float sw = (float) iwVel[0].w / (float) iwVel[0].h, z = 0.3f + V[F::wpsz] * 0.75f, a = picture->aspect;
    const float ex = a >= 1.0f ? z : z * a, ey = a >= 1.0f ? z / a : z, sp = (0.3f + V[F::wpreach] * 2.4f) * (0.6f + str);
    const int n = 3 + juce::roundToInt (V[F::wpflash] * 12.0f);
    float ch[3];
    iw.lit = 1.0f;
    for (int i = 0; i < n; ++i)
    {
        const auto& e = iw.edges[(size_t) random.nextInt ((int) iw.edges.size())];
        iwChannel (ch);
        iwSplat ((e[0] - 0.5f) * ex + sw * 0.5f + e[2] * 0.012f, (e[1] - 0.5f) * ey + 0.5f + e[3] * 0.012f, 0.01f + V[F::wpflash] * 0.02f,
                 (0.4f + str) * (0.5f + V[F::wpflash]), ch, e[2] * sp, e[3] * sp);
    }
    iw.lit = 0.0f;
}

// A hit (burst on the routing page): a bigger drop, puff or ring depending on what the ink is doing, a plume from
// the extra sources when they are on, and a flash from the picture's edges when that is how it is used
void Renderer::iwBurst (float str, const Settings& S)
{
    if (iwVel[0].h == 0) return;
    const auto& V = S.v;
    auto R = [this] { return random.nextFloat(); };
    const int fm = S.w[C::wform];
    const float sw = (float) iwVel[0].w / (float) iwVel[0].h, k = V[F::wkick] * 1.8f * (0.5f + str);
    if (S.w[C::wpon] == 0) iwFlash (str, S);
    const int src = S.w[C::wsrc];
    if (src == 1 || src == 3) iwAnywhere (str, S);
    if (src == 2 || src == 3) iwCentre (iw.sb[0] >= iw.sb[1] && iw.sb[0] >= iw.sb[2] ? 0 : iw.sb[1] >= iw.sb[2] ? 1 : 2, str, S);
    float ch[3];
    if (fm == 0 || fm == 4) { iwChannel (ch); iwSplat (sw * (0.5f + (R() - 0.5f) * (0.2f + V[F::wspread] * 0.8f)), 0.93f, (0.02f + V[F::wdrop] * 0.055f) * (1.0f + str * 0.5f), 1.2f, ch, 0.0f, -k * 0.8f); }
    else if (fm == 1)
    {
        const int i = juce::jmin (2, (int) (R() * 3.0f));
        ch[0] = i == 0 ? 1.0f : 0.0f; ch[1] = i == 1 ? 1.0f : 0.0f; ch[2] = i == 2 ? 1.0f : 0.0f;
        iwSplat (sw * (0.5f + (float) (i - 1) * (0.1f + V[F::wspread] * 0.3f)), 0.06f, 0.035f + V[F::wdrop] * 0.05f, 1.0f, ch, 0.0f, k * 0.8f);
    }
    else if (fm == 2) { iwChannel (ch); iwSplat (0.04f * sw, 0.3f + R() * 0.4f, 0.045f + V[F::wdrop] * 0.05f, 1.1f, ch, k, (R() - 0.5f) * k * 0.4f); }
    else iwRing (str, S);
    const float a = R() * 6.2832f, none[3] = {};
    iwSplat (sw * (0.3f + R() * 0.4f), 0.3f + R() * 0.4f, 0.12f, 0.0f, none, std::cos (a) * k * 0.3f, std::sin (a) * k * 0.3f);
}

// The loudest lows: they wake the glow, send a wave through it, and give the mirrors a twist that springs back
void Renderer::iwLow (float str, const Settings& S)
{
    if (S.w[C::wpon] == 1) iwFlash (str, S);
    iw.gpk += str * 0.6f;
    iw.lo = juce::jmax (iw.lo, juce::jmin (1.2f, str * 1.15f));
    if (++iw.wn % 4 == 0) iw.wd = -iw.wd;
    iw.tv += str * S.v[F::wmlows] * 2.4f * iw.wd;
}

// The same fold as the shader, so dragging on the screen stirs the ink under the pointer
juce::Point<float> Renderer::iwMap (float x, float y, const Settings& S)
{
    const bool pl = pictureLook (S);     // the picture look keeps only the count of mirrors: the rest sit at rest
    const float mcx = pl ? 0.0f : iw.mc[0], mcy = pl ? 0.0f : iw.mc[1], rot = pl ? 0.0f : theta + S.v[F::wmang] * juce::MathConstants<float>::pi;
    const float bend = pl ? 0.0f : S.v[F::wbend], nest = pl ? 0.0f : S.v[F::wnest], look = pl ? 0.0f : S.v[F::wlook], turn = pl ? 0.0f : iw.turn + iw.tw;
    const int mt = iwMirror (S), n = iwPieces (S);
    const float sw = iwVel[0].h > 0 ? (float) iwVel[0].w / (float) iwVel[0].h : 1.6f, pi = juce::MathConstants<float>::pi;
    if (mt == 0) { const float z = juce::jmin (iwZoom (S), 1.0f); return { x * z + sw * 0.5f, y * z + 0.5f }; }
    x -= mcx; y -= mcy;
    if (mt == 5) y += 0.5f;
    const float a0 = rot, ca = std::cos (a0), sa = std::sin (a0);
    { const float nx = ca * x + sa * y, ny = -sa * x + ca * y; x = nx; y = ny; }
    float r = std::hypot (x, y);
    if (nest > 0.0f)
    {
        const float R2 = 1.5f + (0.16f - 1.5f) * nest, rr = R2 * tri (r / R2), k = rr / juce::jmax (r, 1e-4f);
        x *= k; y *= k; r = rr;
    }
    if (mt == 1) x = std::abs (x);
    else if (mt == 2) { x = std::abs (x); y = std::abs (y); }
    else if (mt == 3 || mt == 5)
    {
        const float a = std::atan2 (x, y) + bend * r * 2.2f, sg = (mt == 5 ? pi : pi * 2.0f) / (float) n, k = std::floor (a / sg + 0.5f);
        float ai = a - k * sg;
        const int flip = pl ? 0 : S.w[C::wflip];
        if (flip == 0 || (flip == 2 && std::fmod (std::fmod (k, 2.0f) + 2.0f, 2.0f) < 0.5f)) ai = std::abs (ai);
        x = r * std::sin (ai); y = r * std::cos (ai);
    }
    else if (mt == 4)
    {
        const float s = 2.2f / (1.0f + (float) n * 0.6f);
        x = (tri (x / s + 0.5f) - 0.5f) * s; y = (tri (y / s + 0.5f) - 0.5f) * s;
    }
    const float b = turn, cb = std::cos (b), sb = std::sin (b);
    { const float nx = cb * x + sb * y, ny = -sb * x + cb * y; x = nx; y = ny; }
    y += look * 0.5f;
    const float z = iwZoom (S);
    return { x * z + sw * 0.5f, y * z + 0.5f };
}

void Renderer::drawInkwell (const Settings& S, float dt, int W, int H, float asp, const Out& o, juce::Point<float> drag)
{
    const auto& V = S.v;
    ensureInkwell (std::round (asp * 20.0f) / 20.0f);
    ensureTrail (W, H);
    const int fm = S.w[C::wform];
    const float pace = 0.08f + 0.92f * V[F::wpace], sw = (float) iwVel[0].w / (float) iwVel[0].h, ds = juce::jmin (dt, 0.033f) * pace, px[2] = { 1.0f / (float) iwVel[0].w, 1.0f / (float) iwVel[0].h };
    const float t = (float) std::fmod (T, 3600.0), pi = juce::MathConstants<float>::pi, twoPi = juce::MathConstants<float>::twoPi;
    auto ex = [dt] (float a, float b, float up, float dn) { return a + (b - a) * (1.0f - std::exp (-dt * (b > a ? up : dn))); };

    for (int i = 0; i < 3; ++i) iw.sb[i] = ex (iw.sb[i], band[i], 3.0f, 0.9f);
    iw.hd += dt * V[F::wdrift] * V[F::wdrift] * 18.0f;
    if (V[F::wdrift] < 0.01f) { const float r0 = std::round (iw.hd / 360.0f) * 360.0f; iw.hd += (r0 - iw.hd) * (1.0f - std::exp (-dt * 0.8f)); }

    // The glow: a steady amount, plus what the loudest lows (or the routing page's light column) wake. An envelope
    // shapes it: whatever wakes it is held for Hold, then lets go over Release; Attack is how fast it swells in
    iw.lo *= std::exp (-dt * 5.0f);
    const float rt = juce::jmin (1.3f, reaction[dLight]), from[] = { iw.lo, rt, juce::jmax (iw.lo, rt) }, src = from[juce::jlimit (0, 2, S.w[C::wlfrom])];
    if (src >= iw.env) { iw.env = src; iw.eh = V[F::wlhold] * V[F::wlhold] * 4.0f; }
    else if (iw.eh > 0.0f) iw.eh -= dt;
    else iw.env = juce::jmax (src, iw.env * std::exp (-dt / (0.08f + V[F::wlinger] * V[F::wlinger] * 8.0f)));
    iw.lev = ex (iw.lev, clampf (V[F::wlight] * 0.7f + V[F::wopen] * iw.env * 1.35f, 0.0f, 1.6f), 1.0f / (0.03f + V[F::wswell] * V[F::wswell] * 1.6f), 12.0f);
    iw.gph += dt * V[F::wtravel] * V[F::wtravel] * 0.8f + iw.gpk * dt * 3.0f;
    iw.gpk *= std::exp (-dt * 3.0f);
    {
        const int wh = S.w[C::wgwho];
        const float mx = juce::jmax (iw.sb[0], iw.sb[1], iw.sb[2], 0.01f);
        for (int i = 0; i < 3; ++i)
        {
            const float tg = wh == 0 ? 1.0f : wh < 4 ? (wh - 1 == i ? 1.0f : 0.0f) : std::pow (iw.sb[i] / mx, 5.0f);
            iw.gw[i] = ex (iw.gw[i], tg, 2.0f, 2.0f);
        }
    }
    const float lev = iw.lev * (1.0f - V[F::wflick] * 0.6f * (0.5f + 0.5f * std::sin (t * 21.0f + 3.0f * std::sin (t * 6.3f))) * (0.25f + band[2]));

    // Mirrors: Turn keeps the ink turning inside them; the lows twist them and they spring back; Wander moves their middle
    iw.turn += dt * V[F::wmturn] * V[F::wmturn] * 0.9f;
    if (V[F::wmturn] < 0.01f) { const float r0 = std::round (iw.turn / twoPi) * twoPi; iw.turn += (r0 - iw.turn) * (1.0f - std::exp (-dt * 0.8f)); }
    { const float w = 4.2f, z = 0.55f; iw.tv += (-w * w * iw.tw - 2.0f * z * w * iw.tv) * ds; iw.tw += iw.tv * ds; }
    const float wa = t * 0.05f, wd = V[F::wmdrift] * (0.06f + 0.2f * iw.sb[1]);
    iw.mc[0] = (V[F::wmx] - 0.5f) * asp + wd * std::sin (wa * 1.3f + 1.0f);
    iw.mc[1] = (V[F::wmy] - 0.5f) + wd * 0.7f * std::sin (wa * 1.7f);
    const float sy = V[F::wsway] * 0.16f;
    const float lp[2] = { (V[F::wlx] - 0.5f) * asp + sy * std::sin (t * 0.11f) + sy * 0.5f * iw.sb[1] * std::sin (t * 0.7f), (V[F::wly] - 0.5f) + sy * 0.7f * std::cos (t * 0.083f) };

    iwEmit (dt * pace, sw, fm, S);
    iwSources (dt * pace, S);
    if (S.w[C::wpon] == 2 && iwUse (S) == 6)
    {
        iw.facc += dt * pace * juce::jmax (0.0f, level - 0.06f) * (0.6f + V[F::wpflash] * 5.0f);
        if (iw.facc > 1.0f) { iw.facc = 0.0f; iwFlash (level, S); }
    }
    if (drag.x >= 0.0f)
    {
        const auto q = iwMap ((drag.x - 0.5f) * asp, drag.y - 0.5f, S);
        float ch[3];
        iwChannel (ch);
        if (iw.dragging)
        {
            const float vx = clampf ((q.x - iw.dq[0]) / ds, -4.0f, 4.0f), vy = clampf ((q.y - iw.dq[1]) / ds, -4.0f, 4.0f);
            iwSplat (q.x, q.y, 0.035f, dt * 2.5f, ch, vx * 0.25f, vy * 0.25f);
        }
        else iwSplat (q.x, q.y, 0.05f, 0.6f, ch);
        iw.dq[0] = q.x; iw.dq[1] = q.y; iw.dragging = true;
    }
    else iw.dragging = false;

    const int ns = juce::jmin (16, (int) iw.q.size());
    float sp[64] = {}, sv[32] = {}, sc[48] = {}, sl[16] = {};
    for (int i = 0; i < ns; ++i)
    {
        const auto& d = iw.q[(size_t) i];
        sp[i * 4] = d.x; sp[i * 4 + 1] = d.y; sp[i * 4 + 2] = d.r; sp[i * 4 + 3] = d.a;
        sv[i * 2] = d.vx; sv[i * 2 + 1] = d.vy;
        sc[i * 3] = d.ch[0]; sc[i * 3 + 1] = d.ch[1]; sc[i * 3 + 2] = d.ch[2];
        sl[i] = d.lit;
    }
    // The anywhere plumes' own light: Plume light, and how much the music (loudness, a band, or the glow's envelope) feeds it
    {
        const float by[] = { level, iw.sb[0], iw.sb[1], iw.sb[2], iw.env }, mu = by[juce::jlimit (0, 4, S.w[C::wplby])];
        iw.plev = ex (iw.plev, V[F::wplit] * 1.8f * ((1.0f - V[F::wplmus]) + V[F::wplmus] * clampf (mu * 1.6f)), 14.0f, 3.0f);
    }
    iw.q.erase (iw.q.begin(), iw.q.begin() + ns);
    static const float gravOf[] = { 1.0f, -1.0f, 0.3f, 0.0f, 1.3f };
    const float grav = gravOf[juce::jlimit (0, 4, fm)] * V[F::wweight] * 0.75f;
    // The current flows the way Direction points (0 is up, a quarter is right), and Meander swings it to and fro
    iw.cph += dt * 0.04f * pace;
    const float ca = V[F::wcdir] * twoPi + V[F::wcsway] * pi * std::sin (iw.cph), cm = V[F::wcurrent] * (fm == 2 ? 0.6f : 0.3f);
    const float cur[2] = { (fm == 2 ? 0.1f : 0.0f) + cm * std::sin (ca), cm * std::cos (ca) };

    auto to = [] (Target& d) { glBindFramebuffer (GL_FRAMEBUFFER, d.fbo); glViewport (0, 0, d.w, d.h); };
    auto bind = [] (Program& p, std::initializer_list<std::pair<const char*, GLuint>> list)
    {
        int i = 0;
        for (auto& [n, tex] : list) { glActiveTexture (GL_TEXTURE0 + (GLenum) i); glBindTexture (GL_TEXTURE_2D, tex); glUniform1i (p.u (n), i); ++i; }
        glActiveTexture (GL_TEXTURE0);
    };
    const float pictureAspect = picture != nullptr ? picture->aspect : 1.0f;
    const int use = iwUse (S);
    auto usePic = [&] (Program& p)
    {
        glUniform1f (p.u ("psz"), 0.3f + V[F::wpsz] * 0.75f);
        glUniform1f (p.u ("pasp"), pictureAspect);
        glUniform1i (p.u ("puse"), use);
    };

    // 1 velocity
    auto* p = &iwVelProg;
    common (*p, S, sw);
    to (iwVel[1 - iwV]);
    bind (*p, { { "vel", iwVel[iwV].tex }, { "dye", iwDye[iwD].tex }, { "pic", picTex }, { "pic2", picDistTex } });
    usePic (*p);
    glUniform2f (p->u ("px"), px[0], px[1]);
    glUniform2f (p->u ("cur"), cur[0], cur[1]);
    glUniform1f (p->u ("dt"), ds);
    glUniform1f (p->u ("grav"), grav);
    glUniform1f (p->u ("curl"), V[F::wcurl] * 1.2f);
    glUniform1f (p->u ("visc"), V[F::wthick]);
    glUniform1f (p->u ("turb"), V[F::wturb] * 1.4f);
    glUniform1f (p->u ("tsc"), 1.2f + (1.0f - V[F::wscale]) * 5.0f);
    glUniform1f (p->u ("tend"), V[F::wtendril] * (fm == 4 ? 1.6f : 1.0f));
    glUniform1f (p->u ("hold"), V[F::wphold]);
    glUniform1f (p->u ("brk"), 0.0f);
    glUniform1f (p->u ("whirl"), V[F::wwhirl] * V[F::wwhirl]);
    glUniform1f (p->u ("shear"), V[F::wshear]);
    glUniform1i (p->u ("ns"), ns);
    glUniform4fv (p->u ("sp"), 16, sp);
    glUniform2fv (p->u ("sv"), 16, sv);
    glDrawArrays (GL_TRIANGLES, 0, 3);
    iwV = 1 - iwV;

    // 2 pressure, 3 keep the water from squashing
    p = &iwJacProg;
    glUseProgram (p->id);
    glUniform2f (p->u ("px"), px[0], px[1]);
    for (int i = 0; i < 20; ++i)
    {
        to (iwPr[1 - iwP]);
        bind (*p, { { "vel", iwVel[iwV].tex }, { "pr", iwPr[iwP].tex } });
        glDrawArrays (GL_TRIANGLES, 0, 3);
        iwP = 1 - iwP;
    }
    p = &iwProjProg;
    glUseProgram (p->id);
    glUniform2f (p->u ("px"), px[0], px[1]);
    to (iwVel[1 - iwV]);
    bind (*p, { { "vel", iwVel[iwV].tex }, { "pr", iwPr[iwP].tex } });
    glDrawArrays (GL_TRIANGLES, 0, 3);
    iwV = 1 - iwV;

    // 4 the ink itself
    p = &iwDyeProg;
    common (*p, S, sw);
    to (iwDye[1 - iwD]);
    bind (*p, { { "dye", iwDye[iwD].tex }, { "vel", iwVel[iwV].tex }, { "pic", picTex }, { "pic2", picDistTex } });
    usePic (*p);
    static const int drainOf[] = { 0, 1, 2, 3, 0 };
    glUniform2f (p->u ("px"), px[0], px[1]);
    glUniform1f (p->u ("dt"), ds);
    glUniform1f (p->u ("fade"), std::exp (-ds * (0.015f + V[F::wdissolve] * V[F::wdissolve] * 0.55f + std::pow (V[F::wdissolve], 5.0f) * 1.5f)));
    glUniform1f (p->u ("bleed"), V[F::wbleed]);
    glUniform1f (p->u ("feed"), 1.0f);
    glUniform1f (p->u ("detail"), 0.6f);
    glUniform1i (p->u ("drain"), drainOf[juce::jlimit (0, 4, fm)]);
    glUniform1i (p->u ("pmatch"), 0);
    glUniform1f (p->u ("hold"), V[F::wphold]);
    glUniform1i (p->u ("ns"), ns);
    glUniform4fv (p->u ("sp"), 16, sp);
    glUniform3fv (p->u ("sc"), 16, sc);
    glUniform1fv (p->u ("sl"), 16, sl);
    glDrawArrays (GL_TRIANGLES, 0, 3);
    iwD = 1 - iwD;

    // 5 the picture: folded through the mirrors and lit from inside the ink
    p = &iwShowProg;
    common (*p, S, asp);
    for (int i = 0; i < 3; ++i)
    {
        static const char* n[] = { "c1", "c2", "c3" };
        uniformColour (p->u (n[i]), S.palette (reaction[dHue] * 90.0f + iw.hd)[(size_t) i]);
    }
    glBindFramebuffer (GL_FRAMEBUFFER, fresh.fbo);
    glViewport (0, 0, W, H);
    bind (*p, { { "dye", iwDye[iwD].tex }, { "pic", picTex }, { "pic2", picDistTex } });
    usePic (*p);
    const float lh = V[F::wlhue] * 360.0f;
    uniformColour (p->u ("lcol"), juce::Colour (0xfffff1df).interpolatedWith (hslColour (lh, 1.0f, 0.6f), V[F::wltint]));
    uniformColour (p->u ("fcol"), hslColour (lh + 180.0f, 0.85f, 0.62f).interpolatedWith (juce::Colours::white, 0.25f));
    const bool pl = pictureLook (S);     // the picture look keeps only the count of mirrors
    glUniform2f (p->u ("mctr"), pl ? 0.0f : iw.mc[0], pl ? 0.0f : iw.mc[1]);
    glUniform2f (p->u ("lpos"), lp[0], lp[1]);
    glUniform1f (p->u ("sasp"), sw);
    glUniform1f (p->u ("rot"), pl ? 0.0f : theta);
    glUniform1f (p->u ("mang"), pl ? 0.0f : V[F::wmang] * pi);
    glUniform1f (p->u ("seam"), pl ? 0.2f : V[F::wseam]);
    glUniform1f (p->u ("bend"), pl ? 0.0f : V[F::wbend]);
    glUniform1f (p->u ("nest"), pl ? 0.0f : V[F::wnest]);
    glUniform1f (p->u ("look"), pl ? 0.0f : V[F::wlook]);
    glUniform1f (p->u ("zm"), iwZoom (S));
    glUniform1f (p->u ("mtw"), pl ? 0.0f : iw.turn + iw.tw);
    glUniform1f (p->u ("npc"), (float) iwPieces (S));
    glUniform1i (p->u ("mt"), iwMirror (S));
    glUniform1i (p->u ("flip"), pl ? 0 : S.w[C::wflip]);
    glUniform1f (p->u ("lev"), lev);
    static const int lightOf[] = { -1, 0, 1, 2, 4 };
    glUniform1i (p->u ("ltype"), lightOf[juce::jlimit (0, 4, S.w[C::wltype])]);
    glUniform1f (p->u ("outl"), lev * V[F::wout] * 1.3f);
    glUniform1i (p->u ("gstyle"), S.w[C::wglow]);
    glUniform3f (p->u ("gw"), juce::jmax (iw.gw[0], 0.02f), juce::jmax (iw.gw[1], 0.02f), juce::jmax (iw.gw[2], 0.02f));
    glUniform1f (p->u ("gph"), iw.gph);
    glUniform1f (p->u ("hi"), iw.sb[2]);
    glUniform1f (p->u ("gtint"), V[F::wltint] * 0.85f);
    glUniform1f (p->u ("spill"), V[F::wspill]);
    glUniform1f (p->u ("depth"), V[F::wdepth]);
    glUniform1f (p->u ("heat"), V[F::wheat]);
    glUniform1f (p->u ("gdet"), V[F::wgdet]);
    glUniform1i (p->u ("gobo"), S.w[C::wgobo]);
    glUniform1f (p->u ("gsz"), V[F::wgsize]);
    const std::pair<const char*, int> plain[] = { { "dark", F::wdark }, { "shad", F::wshadow }, { "soft", F::wsoft }, { "shaft", F::wshaft }, { "haze", F::whaze }, { "rim", F::wrim },
                                                  { "glowin", F::wglowin }, { "sheen", F::wsheen }, { "contr", F::wcontr }, { "beam", F::wbeam }, { "fill", F::wfill }, { "blend", F::wblend },
                                                  { "feather", F::wfeather }, { "lines", F::wlines } };
    for (auto& [n, k] : plain) glUniform1f (p->u (n), V[(size_t) k]);
    glUniform1i (p->u ("mixm"), S.w[C::wmix]);
    glUniform1i (p->u ("surf"), pictureLook (S) ? 0 : S.w[C::wsurface]);
    glUniform1f (p->u ("brk"), 0.0f);
    glUniform1f (p->u ("plev"), S.w[C::wsrc] == 1 || S.w[C::wsrc] == 3 || use == 6 ? iw.plev : 0.0f);
    // The picture in front: how much of it shows, its lift, outline, backlight and shadow, and what the music adds
    glUniform1f (p->u ("pshow"), V[F::wpshow]);
    glUniform1f (p->u ("plift"), V[F::wplift]);
    glUniform1f (p->u ("pglow"), V[F::wpglow]);
    glUniform1f (p->u ("pback"), V[F::wpback]);
    glUniform1f (p->u ("pshad"), V[F::wpshad]);
    glUniform1f (p->u ("pmu"), V[F::wpmus] * juce::jmin (1.2f, iw.env));
    glUniform1f (p->u ("psy"), V[F::wpsy]);
    glDrawArrays (GL_TRIANGLES, 0, 3);

    // Trails: smooth and echo as the other modes have them; rise lifts the afterglow like heat, soak blurs it into the water
    const int tm = S.w[C::wtrail];
    const float amount = V[F::wtrails];
    float cap = 1.0f;
    if (tm == 1) { iw.echo += dt; if (iw.echo >= 0.12f) iw.echo = 0.0f; else cap = 0.0f; }
    auto& a = trails[trailIndex];
    auto& b = trails[1 - trailIndex];
    p = &iwTrailProg;
    glUseProgram (p->id);
    glBindFramebuffer (GL_FRAMEBUFFER, b.fbo);
    glViewport (0, 0, W, H);
    bind (*p, { { "cur", fresh.tex }, { "trail", a.tex } });
    const float k = tm >= 2 ? 0.86f + 0.13f * amount : 0.82f + 0.172f * amount;
    glUniform1f (p->u ("tdec"), amount < 0.02f ? 0.0f : std::pow (k, dt * 60.0f));
    glUniform1f (p->u ("tzoom"), 1.0f - (0.001f + 0.0035f * amount) * (1.0f + reaction[dPulse]) * V[F::wtdrift] * 1.6f);
    glUniform1f (p->u ("psy"), std::abs (V[F::wpsy]));
    glUniform1f (p->u ("cap"), cap);
    glUniform1f (p->u ("asp"), asp);
    glUniform1f (p->u ("t"), t);
    glUniform1f (p->u ("trot"), spinRate * dt * 0.7f);
    glUniform1f (p->u ("drift"), V[F::wtdrift]);
    glUniform1f (p->u ("shift"), V[F::wtshift]);
    glUniform1i (p->u ("tm"), tm);
    glDrawArrays (GL_TRIANGLES, 0, 3);
    trailIndex = 1 - trailIndex;

    glUseProgram (out.id);
    glBindFramebuffer (GL_FRAMEBUFFER, o.framebuffer);
    glViewport (o.x, o.y, o.w, o.h);
    glActiveTexture (GL_TEXTURE1); glBindTexture (GL_TEXTURE_2D, fresh.tex); glUniform1i (out.u ("cur"), 1);
    glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, b.tex);     glUniform1i (out.u ("tex"), 0);
    glUniform1f (out.u ("gain"), o.gain);
    glDrawArrays (GL_TRIANGLES, 0, 3);
}
}
