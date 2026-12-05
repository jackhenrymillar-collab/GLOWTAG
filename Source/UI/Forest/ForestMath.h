#pragma once
// Forest: small maths. A straight port of the mockup's 01_math.js: the hashes must give the same numbers,
// so that the app grows the same forest as the mockup did.
#include <cmath>
#include <cstdint>
#include <array>
#include <vector>
#include <functional>
#include <unordered_map>
#include <map>
#include <memory>
#include <string>
#include <algorithm>

namespace Forest
{
using D = double;
using V3 = std::array<D, 3>;
using M4 = std::array<float, 16>;

inline int32_t toInt (D d)            { if (! std::isfinite (d)) return 0; return (int32_t) (uint32_t) (int64_t) d; }
inline D jsRound (D x)                { return std::floor (x + 0.5); }
inline D clampD (D x, D a, D b)       { return x < a ? a : x > b ? b : x; }
inline D sat (D x)                    { return x < 0 ? 0 : x > 1 ? 1 : x; }
inline D mix (D a, D b, D t)          { return a + (b - a) * t; }
inline D sstep (D a, D b, D x)        { const D t = sat ((x - a) / (b - a)); return t * t * (3 - 2 * t); }
inline D sgn (D x)                    { return x > 0 ? 1 : x < 0 ? -1 : 0; }

inline D ih (D x, D y, D s)
{
    uint32_t h = (uint32_t) toInt (x) * 374761393u ^ (uint32_t) toInt (y) * 668265263u ^ (uint32_t) toInt (s) * 1274126177u;
    h = (h ^ (h >> 13)) * 1103515245u;
    h ^= h >> 16;
    return (D) h / 4294967296.0;
}
inline D vnoise (D x, D y, D s)
{
    const D xi = std::floor (x), yi = std::floor (y);
    D fx = x - xi, fy = y - yi;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    const D a = ih (xi, yi, s), b = ih (xi + 1, yi, s), c = ih (xi, yi + 1, s), d = ih (xi + 1, yi + 1, s);
    return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
}
inline D fbm (D x, D y, D s, int o)
{
    D a = .5, f = 1, r = 0;
    for (int i = 0; i < o; ++i) { r += a * vnoise (x * f, y * f, s + i * 17); a *= .5; f *= 2.03; }
    return r;
}
struct Rng
{
    uint32_t s;
    explicit Rng (D seed = 1) { s = (uint32_t) toInt (seed); if (s == 0) s = 1; }
    D operator()() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (D) (s % 1000003u) / 1000003.0; }
};
inline V3 hsv (D h, D s, D v)
{
    h = std::fmod (std::fmod (h, 1.0) + 1.0, 1.0);
    auto f = [&] (D n) { const D k = std::fmod (n + h * 6, 6.0); return v - v * s * std::max (0.0, std::min ({ k, 4 - k, 1.0 })); };
    return { f (5), f (3), f (1) };
}

namespace v3
{
inline V3 sub (const V3& a, const V3& b)   { return { a[0] - b[0], a[1] - b[1], a[2] - b[2] }; }
inline V3 add (const V3& a, const V3& b)   { return { a[0] + b[0], a[1] + b[1], a[2] + b[2] }; }
inline V3 mul (const V3& a, D s)           { return { a[0] * s, a[1] * s, a[2] * s }; }
inline D dot (const V3& a, const V3& b)    { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline V3 cross (const V3& a, const V3& b) { return { a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0] }; }
inline D len (const V3& a)                 { return std::sqrt (dot (a, a)); }
inline V3 norm (const V3& a)               { D l = len (a); if (l == 0) l = 1; return { a[0] / l, a[1] / l, a[2] / l }; }
}

namespace m4
{
inline M4 zero() { M4 o; o.fill (0.0f); return o; }
inline M4 mul (const M4& a, const M4& b)
{
    M4 o;
    for (int c = 0; c < 4; ++c) for (int r = 0; r < 4; ++r) { float s = 0; for (int k = 0; k < 4; ++k) s += a[(size_t) (k * 4 + r)] * b[(size_t) (c * 4 + k)]; o[(size_t) (c * 4 + r)] = s; }
    return o;
}
inline M4 persp (D fov, D asp, D n, D f, D jx = 0, D jy = 0)
{
    const D t = 1 / std::tan (fov / 2); M4 o = zero();
    o[0] = (float) (t / asp); o[5] = (float) t; o[8] = (float) jx; o[9] = (float) jy; o[10] = (float) ((f + n) / (n - f)); o[11] = -1; o[14] = (float) (2 * f * n / (n - f));
    return o;
}
inline M4 ortho (D l, D r, D b, D t, D n, D f)
{
    M4 o = zero();
    o[0] = (float) (2 / (r - l)); o[5] = (float) (2 / (t - b)); o[10] = (float) (-2 / (f - n));
    o[12] = (float) (-(r + l) / (r - l)); o[13] = (float) (-(t + b) / (t - b)); o[14] = (float) (-(f + n) / (f - n)); o[15] = 1;
    return o;
}
inline M4 look (const V3& e, const V3& c, const V3& u)
{
    const V3 z = v3::norm (v3::sub (e, c)), x = v3::norm (v3::cross (u, z)), y = v3::cross (z, x);
    return { (float) x[0], (float) y[0], (float) z[0], 0, (float) x[1], (float) y[1], (float) z[1], 0, (float) x[2], (float) y[2], (float) z[2], 0,
             (float) -v3::dot (x, e), (float) -v3::dot (y, e), (float) -v3::dot (z, e), 1 };
}
inline M4 inv (const M4& a)
{
    M4 o;
    const float b00 = a[0] * a[5] - a[1] * a[4], b01 = a[0] * a[6] - a[2] * a[4], b02 = a[0] * a[7] - a[3] * a[4], b03 = a[1] * a[6] - a[2] * a[5], b04 = a[1] * a[7] - a[3] * a[5], b05 = a[2] * a[7] - a[3] * a[6],
                b06 = a[8] * a[13] - a[9] * a[12], b07 = a[8] * a[14] - a[10] * a[12], b08 = a[8] * a[15] - a[11] * a[12], b09 = a[9] * a[14] - a[10] * a[13], b10 = a[9] * a[15] - a[11] * a[13], b11 = a[10] * a[15] - a[11] * a[14];
    float d = b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06; d = 1 / d;
    o[0] = (a[5] * b11 - a[6] * b10 + a[7] * b09) * d; o[1] = (a[2] * b10 - a[1] * b11 - a[3] * b09) * d; o[2] = (a[13] * b05 - a[14] * b04 + a[15] * b03) * d; o[3] = (a[10] * b04 - a[9] * b05 - a[11] * b03) * d;
    o[4] = (a[6] * b08 - a[4] * b11 - a[7] * b07) * d; o[5] = (a[0] * b11 - a[2] * b08 + a[3] * b07) * d; o[6] = (a[14] * b02 - a[12] * b05 - a[15] * b01) * d; o[7] = (a[8] * b05 - a[10] * b02 + a[11] * b01) * d;
    o[8] = (a[4] * b10 - a[5] * b08 + a[7] * b06) * d; o[9] = (a[1] * b08 - a[0] * b10 - a[3] * b06) * d; o[10] = (a[12] * b04 - a[13] * b02 + a[15] * b00) * d; o[11] = (a[9] * b02 - a[8] * b04 - a[11] * b00) * d;
    o[12] = (a[5] * b07 - a[4] * b09 - a[6] * b06) * d; o[13] = (a[0] * b09 - a[1] * b07 + a[2] * b06) * d; o[14] = (a[13] * b01 - a[12] * b03 - a[14] * b00) * d; o[15] = (a[8] * b03 - a[9] * b01 + a[10] * b00) * d;
    return o;
}
}
}
