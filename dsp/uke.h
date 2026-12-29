/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* The ukulele: four nylon strings, high G, C, E, A, each a wave that runs up and down and loses a little on every trip; a small wooden box behind them. A new stroke stops what the string
 * was doing, the left hand lets go of the frets when a chord has to be short. */
#pragma once
#include "base.h"
namespace lap {
/* d down, u up, m the hand flat on the strings; r a slow roll that rings */
struct Stroke { float at; char what; float force, len, often = 1; };
struct Strums { int n; bool own; Stroke e[12]; };      /* own: she plays here without being asked */
inline const Strums STRUMS[6] = {
    { 5, false, { { 1, 'd', .80f, .16f }, { 3, 'd', .84f, .16f }, { 1.5f, 'u', .40f, .10f, .70f }, { 3.5f, 'u', .44f, .10f, .80f }, { 0, 'm', .22f, .03f, .50f } } },
    { 6, false, { { 0, 'd', .56f, .26f }, { 1, 'd', .84f, .18f }, { 1.5f, 'u', .46f, .12f, .90f }, { 2, 'd', .54f, .26f }, { 3, 'd', .86f, .18f }, { 3.5f, 'u', .50f, .12f, .90f } } },
    { 12, true, { { 0, 'd', .80f, .48f }, { 1, 'd', .70f, .24f }, { 1.5f, 'u', .56f, .30f }, { 2.5f, 'u', .60f, .20f }, { 3, 'd', .84f, .24f }, { 3.5f, 'u', .54f, .20f }, { 4, 'd', .76f, .48f }, { 5, 'd', .70f, .24f }, { 5.5f, 'u', .56f, .30f }, { 6.5f, 'u', .62f, .20f }, { 7, 'd', .84f, .24f }, { 7.5f, 'u', .58f, .20f, .85f } } },
    { 9, true, { { 0, 'r', .50f, .60f }, { 1, 'd', .78f, .26f }, { 1.5f, 'u', .46f, .16f, .80f }, { 2, 'd', .68f, .22f }, { 2.5f, 'u', .42f, .16f, .60f }, { 4, 'd', .76f, .26f }, { 4.5f, 'u', .46f, .16f, .80f }, { 5, 'd', .66f, .22f }, { 5.5f, 'u', .44f, .16f, .75f } } },
    { 7, true, { { 0, 'd', .78f, .30f }, { .5f, 'm', .40f, .03f }, { 1, 'd', .60f, .14f }, { 1.5f, 'u', .66f, .24f }, { 2.5f, 'u', .60f, .14f }, { 3, 'd', .82f, .18f }, { 3.5f, 'u', .54f, .14f } } },
    { 4, true, { { 1, 'r', .86f, 1.30f }, { 3, 'r', .90f, 1.10f }, { 2.6667f, 'u', .30f, .20f, .40f }, { 3.6667f, 'u', .36f, .24f, .70f } } } };
struct Uke {
    static constexpr int N = 4, M = 1024; static constexpr int NUT[N] = { 67, 60, 64, 69 };
    struct Wire { float d[M] = {}; int w = 0, midi = -1, wait = 0, hold = 0, burst = 0; float was = 0, z = 0, len = 180, g = .99f, dark = .3f, ex = 0, x1 = 0, x2 = 0, force = 0, size = 0; bool dead = false, stop = true; } s[N]; Biq box[5]; Rng dice { 4711 }; const float *semis = nullptr; int fret[N] = { 0, 0, 0, 0 }; float level = 0;
    void prepare() { for (auto &x : s) x = {}; box[0].set(Biq::HIGH, 210, .8); box[1].set(Biq::BELL, 285, 3, 6); box[2].set(Biq::BELL, 480, 2, 3); box[3].set(Biq::BELL, 1050, 1.2, 2.5); box[4].set(Biq::LOW, 3900, .6); for (auto &b : box) b.clear(); level = 0; }
    /* a shape for the left hand: all the chord's notes, low on the neck, no finger where none is needed */
    void grip(unsigned set, int root)
    {
        if (set == 0) return; double best = 1e9; int f[N]; for (int i = 0; i < 6 * 6 * 6 * 6; i++) { int v = i; unsigned got = 0; double c = 0; int lo = 9, hi = 0; bool in = true; for (int j = 0; j < N; j++, v /= 6) { f[j] = v % 6; const int pc = (NUT[j] + f[j]) % 12; if (!(set >> pc & 1)) { in = false; break; } got |= 1u << pc; c += f[j] * .5; if (f[j] > 0) { lo = std::min(lo, f[j]); hi = std::max(hi, f[j]); } } if (!in) continue;
            if (hi - lo > 3) c += 20; for (int p = 0; p < 12; p++) if ((set >> p & 1) && !(got >> p & 1)) c += p == (root + 7) % 12 ? 2.5 : 6; if (c < best) { best = c; std::copy(f, f + N, fret); } }
    }
    void tune(Wire &x) { const double f = hz(x.midi + x.was); x.len = (float)(SR / f); }
    void ringFor(Wire &x, double t60) { x.g = (float)std::pow(10., -3 * x.len / (SR * t60)); }
    void strum(char what, float force, double secs, int wait)
    {
        const bool up = what == 'u', flat = what == 'm'; const double gap = what == 'r' ? .034 : up ? .0075 : .0095; int k = 0;
        for (int i = 0; i < N; i++) { const int j = up ? N - 1 - i : i; if (up && i == N - 1 && dice.u() < .6f) continue; auto &x = s[j]; x.wait = wait + 1 + (int)(k++ * gap * SR * (1 + .15 * dice.b())); x.hold = std::max(200, (int)(secs * SR)); x.force = force * (1 + .12f * dice.b()) * (up && j == 0 ? .6f : 1.f); x.dead = flat; }
    }
    void damp() { for (auto &x : s) { x.wait = 0; x.hold = std::min(x.hold, 1); } }
    bool busy() const { if (level > 1e-5f) return true; for (auto &x : s) if (x.wait > 0) return true; return false; }
    void follow() { if (semis != nullptr) for (auto &x : s) if (x.midi >= 0) { const float d = semis[x.midi] - x.was; if (std::abs(d) > 1e-4f) { x.was += d * .05f; tune(x); } } }
    float wire(int j)
    {
        auto &x = s[j]; if (x.wait > 0 && --x.wait == 0) {      /* the finger is there */
            x.midi = NUT[j] + fret[j]; x.was = semis ? semis[x.midi] : 0; x.dark = .34f - .10f * x.force; tune(x); for (auto &v : x.d) v *= .12f; x.burst = x.size = (float)(int)x.len; x.stop = false; ringFor(x, x.dead ? .035 : 1.15 - .018 * (x.midi - 60)); }
        if (x.midi < 0) return 0; if (x.hold > 0 && x.wait == 0 && --x.hold == 0 && !x.stop) { x.stop = true; ringFor(x, .085); }
        /* pulled aside at a sixth of its length and let go: a step there and back, softened by the skin */
        float e = 0; if (x.burst > 0) { const float u = 1 - (float)x.burst / x.size; e = ((u < .17f ? 1.f : -.205f) + .45f * dice.b()) * x.force; x.burst--; } const float q = .24f + .42f * x.force; x.x1 += (e - x.x1) * q; x.x2 += (x.x1 - x.x2) * q;
        /* the way of the wave, less what the filter below takes in time */
        const float at = (float)x.w - (x.len - x.dark) + M; const int i = (int)at; const float f = at - (float)i, a = x.d[(i - 1) & (M - 1)], b = x.d[i & (M - 1)], c = x.d[(i + 1) & (M - 1)], d = x.d[(i + 2) & (M - 1)], m = .5f * (c - a), n = .5f * (d - b), y = ((2 * (b - c) + m + n) * f + (3 * (c - b) - 2 * m - n)) * f * f + m * f + b;
        const float o = y * (1 - x.dark) + x.z * x.dark; x.z = y; const float v = o * x.g + x.x2; x.d[x.w & (M - 1)] = v; x.w = (x.w + 1) & (M - 1); return v;
    }
    void render(float *o) { float e = 0; for (int i = 0; i < STEP; i++) { float y = 0; for (int j = 0; j < N; j++) y += wire(j); for (auto &b : box) y = b.p(y); y = .8f * std::tanh(1.25f * y); e += y * y;      /* (the old microphone gives in) */ o[i] += y; } level += (std::sqrt(e / STEP) - level) * .05f; }
};
}
