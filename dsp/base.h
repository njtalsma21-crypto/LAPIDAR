/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* Small tools, the recorded strings, and how one is read. Everything runs at 48 kHz and takes no memory while it plays. */
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
namespace lap {
constexpr double SR = 48000, PI = 3.14159265358979323846;
constexpr int Q = 64, STEP = 16;      /* samples in one call; between two looks at the hands */
inline double hz(double n) { return 440 * std::pow(2., (n - 69) / 12); }
inline double semi(double n) { return std::pow(2., n / 12); }
inline float db(float d) { return std::pow(10.f, d / 20); }
template <class T> T lim(T v, T a, T b) { return v < a ? a : v > b ? b : v; }
inline double ease(double u) { u = lim(u, 0., 1.); return u * u * u * (u * (6 * u - 15) + 10); }
struct Rng { uint32_t s = 1; float u() { s = s * 1664525u + 1013904223u; return (float)(s >> 8) / 16777216.f; } float b() { return 2 * u() - 1; } };
struct LP1 { float z = 0, a = 1; void f(double h, double fs = SR) { a = (float)(1 - std::exp(-2 * PI * h / fs)); } float p(float x) { z += a * (x - z); return z; } };
struct Biq { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    float p(float x) { const double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return (float)y; }
    void clear() { z1 = z2 = 0; }
    enum { LOW, HIGH, BELL };
    void set(int t, double f, double q, double g = 0, double fs = SR)
    {
        const double A = std::pow(10, g / 40), w = 2 * PI * f / fs, c = std::cos(w), al = std::sin(w) / (2 * q); double a0;
        if (t == LOW) { a0 = 1 + al; b0 = (1 - c) / 2; b1 = 1 - c; b2 = b0; a1 = -2 * c; a2 = 1 - al; }
        else if (t == HIGH) { a0 = 1 + al; b0 = (1 + c) / 2; b1 = -(1 + c); b2 = b0; a1 = -2 * c; a2 = 1 - al; }
        else { a0 = 1 + al / A; b0 = 1 + al * A; b1 = -2 * c; b2 = 1 - al * A; a1 = -2 * c; a2 = 1 - al / A; }
        b0 /= a0; b1 /= a0; b2 /= a0; a1 /= a0; a2 /= a0;
    } };
/* 4 x oversampling for the valve */
struct Over { Biq up[2], dn[2]; void prepare() { for (int i = 0; i < 2; i++) { up[i].set(Biq::LOW, 17000, i ? 1.3 : .54, 0, SR * 4); dn[i].set(Biq::LOW, 17000, i ? 1.3 : .54, 0, SR * 4); up[i].clear(); dn[i].clear(); } }
    template <class F> float run(float x, F f) { float o = 0; for (int k = 0; k < 4; k++) { float u = k == 0 ? x * 4 : 0; for (auto &b : up) u = b.p(u); u = f(u); for (auto &b : dn) u = b.p(u); if (k == 3) o = u; } return o; } };
enum Kind { STEEL, CHOP, BASS, SOFT, HAND, ROD };      /* the melody's strings; the guitar's, struck hard; the bass; the guitar's, struck softly; the hand that comes down on them; the strings under a heavy bar of steel, for the sixties */
struct Tone { int kind = 0, at = 0, len = 0, loop = 0, round = 0; double note = 0; float gain = 1; };      /* loop, round: where its loop begins and how long it is; 0: none */
struct Tank {
    std::vector<Tone> t; std::vector<int16_t> pcm; std::atomic<bool> ready { false }; int total = 0;
    bool parse(const char *d, size_t n)      /* lapidar.bin (tools/sound/bank.py) */
    {
        if (n < 12 || std::memcmp(d, "LAP1", 4) != 0) return false;
        int c[2]; std::memcpy(c, d + 4, 8); if (c[0] < 1 || n < 12 + (size_t)c[0] * 32) return false; total = c[1]; t.resize((size_t)c[0]);
        for (int i = 0; i < c[0]; i++) { int a[2], q[4]; float cent, g; const char *p = d + 12 + i * 32; std::memcpy(a, p, 8); std::memcpy(&cent, p + 8, 4); std::memcpy(q, p + 12, 16); std::memcpy(&g, p + 28, 4); t[(size_t)i] = { a[0], q[0], q[1], q[2], q[3], a[1] + cent / 100., g }; }
        return true;
    }
    const Tone *near(int kind, double note, Rng *dice = nullptr) const
    {
        const Tone *b = nullptr; double bs = 1e9; int n = 0; for (auto &q : t) if (q.kind == kind) { const double s = kind == HAND ? (dice != nullptr && dice->u() * (float)++n < 1 ? 0 : 1) : std::abs(q.note - note) + (q.note > note ? .3 : 0); if (kind == HAND ? s < .5 || b == nullptr : s < bs) { b = &q; bs = s; } } return b;
    }
    /* one of the recordings that lie near this note, never the one that was just used */
    const Tone *some(int kind, double note, Rng &dice, const Tone *const *last, int nl) const
    {
        const Tone *b = nullptr; double bs = 1e9; for (auto &q : t) if (q.kind == kind) { double s = std::abs(q.note - note); if (s > 2.2) continue; s = std::max(0., s - .6) + .9 * dice.u(); for (int i = 0; i < nl; i++) if (last[i] == &q) s += 2.5 / (1 + i / 4); if (s < bs) { bs = s; b = &q; } } return b != nullptr ? b : near(kind, note);
    }
};
struct Reader {
    const int16_t *s = nullptr; const Tone *t = nullptr; double p = 0;
    void start(const Tank &k, const Tone *q, double from = 0) { t = q; p = from; s = q != nullptr ? k.pcm.data() + q->at : nullptr; }
    float next(double r)
    {
        if (t == nullptr) return 0; const int i = (int)p; const float f = (float)(p - i); auto at = [&](int k) { if (t->round > 0 && k >= t->len) k -= t->round; return (float)s[k]; };
        const float a = i > 0 ? (float)s[i - 1] : 0.f, b = (float)s[i], c = at(i + 1), d = at(i + 2), c1 = .5f * (c - a), c2 = a - 2.5f * b + 2 * c - .5f * d, c3 = .5f * (d - a) + 1.5f * (b - c); const float y = ((c3 * f + c2) * f + c1) * f + b;
        p += r; if (p >= t->len) { if (t->round > 0) p -= t->round; else t = nullptr; } return y * (1.f / 32768);
    }
};
}
