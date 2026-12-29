/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* All three together, and what stands between them and the ear: an old valve amp with a tired speaker for the steel, its tremolo, its spring, and the small room they sit in. */
#pragma once
#include "band.h"
namespace lap {
struct Amp {
    Biq in, body, dc, box[4]; LP1 cut, slow; Over ov; float d = -1, drive = 2, bias = .38f, make = 1, dr = 2, mk = 1;
    void prepare() { in.set(Biq::HIGH, 95, .7); body.set(Biq::BELL, 900, .6, 2); dc.set(Biq::HIGH, 70, .7); for (auto *b : { &in, &body, &dc }) b->clear(); for (auto &b : box) b.clear(); slow.f(7); slow.z = 0; cut.z = 0; ov.prepare(); d = -1; }
    void knobs(float dirt, float tone)
    {
        cut.f(380 * std::pow(24., (double)tone)); if (std::abs(dirt - d) < 1e-4f) return; d = dirt; drive = .30f * std::pow(14.8f, dirt); bias = .38f * std::min(1.f, dirt / .5f); const double q = std::min(1.35, dirt / .74); box[0].set(Biq::BELL, 260, .7, 4 * q); box[1].set(Biq::BELL, 520, .8, -3 * q); const double f = 7200 * std::pow(.32, q); box[2].set(Biq::LOW, f, .7); box[3].set(Biq::LOW, f * 1.26, .6); make = .36f * std::pow(drive / 2.2f, drive < 2.2f ? -.80f : -.30f);
    }
    float p(float x)
    {
        x = body.p(in.p(cut.p(x))); const float e = std::sqrt(std::max(0.f, slow.p(x * x)) + 1e-9f); x /= 1 + 1.6f * e; dr += (drive - dr) * .001f; mk += (make - mk) * .001f; const float b = bias, tb = std::tanh(b);
        float y = ov.run(x * dr, [b, tb](float u) { u = std::tanh(u + b) - tb; return std::tanh(1.2f * (u - .10f * u * u)); }); y = dc.p(y); for (auto &q : box) y = q.p(y); return y * mk;
    }
};
/* a tank of two springs. Every trip along a spring smears the highs a little later: a long row of all-passes in a loop. At a quarter of the rate, a spring carries nothing above 4 kHz */
struct Springs {
    static constexpr int NA = 64, M = 1024; struct Coil { float a[NA] = {}, d[M] = {}; int w = 0; float len = 430, g = .7f; LP1 lp; double ph = 0; } c[2]; Biq dn[2], up[2][2], lowcut; int n = 0; float hold[2] = {};
    void prepare() { for (auto &b : dn) { b.set(Biq::LOW, 3900, .7); b.clear(); } for (auto &u : up) for (auto &b : u) { b.set(Biq::LOW, 3700, .7); b.clear(); } lowcut.set(Biq::HIGH, 170, .7); lowcut.clear(); int i = 0; for (auto &x : c) { std::fill(x.a, x.a + NA, 0.f); std::fill(x.d, x.d + M, 0.f); x.w = 0; x.len = i ? 487.f : 401.f; x.g = i ? -.70f : -.74f; x.lp.f(2700, SR / 4); x.lp.z = 0; i++; } n = 0; hold[0] = hold[1] = 0; }
    void run(float x, float &l, float &r)
    {
        x = dn[1].p(dn[0].p(lowcut.p(x))); if ((n++ & 3) == 0) for (int i = 0; i < 2; i++) { auto &q = c[i]; q.ph += .0006 * (1 + i * .3); if (q.ph > 6.2832) q.ph -= 6.2832; const float at = q.len + 1.2f * (float)std::sin(q.ph), p = (float)q.w - at; const int k = (int)std::floor(p); const float f = p - (float)k; float y = q.d[k & (M - 1)] * (1 - f) + q.d[(k + 1) & (M - 1)] * f; float u = x + q.lp.p(y) * q.g; constexpr float A = .62f; for (float &z : q.a) { const float o = z + A * u; z = u - A * o; u = o; } q.d[q.w] = u; q.w = (q.w + 1) & (M - 1); hold[i] = y; }
        const float a = up[0][1].p(up[0][0].p(hold[0])), b = up[1][1].p(up[1][0].p(hold[1])); l += a + .15f * b; r += .15f * a + b;
    }
    float left() const { float m = 0; for (auto &q : c) for (int i = 0; i < M; i += 7) m = std::max(m, std::abs(q.d[i])); return m; }
};
/* a low room with a carpet of smoke: a few early walls, then a short dark tail */
struct Room {
    static constexpr int NL = 6, M = 4096; float t[NL][M] = {}, g[NL]; int w = 0; LP1 lp[NL]; Biq hp; static int len(int k) { static const int n[NL] = { 1117, 1361, 1621, 1867, 2131, 2467 }; return n[k]; }
    void prepare() { for (auto &x : t) std::fill(x, x + M, 0.f); w = 0; hp.set(Biq::HIGH, 160, .7); hp.clear(); for (int k = 0; k < NL; k++) { lp[k].f(2600); lp[k].z = 0; g[k] = (float)std::pow(10., -3. * len(k) / (.48 * SR)); } }
    void run(float x, float &l, float &r) { x = hp.p(x); w = (w + 1) & (M - 1); float o[NL], s = 0; for (int k = 0; k < NL; k++) { o[k] = lp[k].p(t[k][(w - len(k)) & (M - 1)]) * g[k]; s += o[k]; } s *= 2.f / NL; for (int k = 0; k < NL; k++) t[k][w] = x * (k & 1 ? .5f : -.5f) + o[k] - s; l += o[0] - o[2] + o[4] * .8f; r += o[1] - o[3] + o[5] * .8f; }
    float left() const { float m = 0; for (auto &q : t) for (int i = 0; i < M; i += 13) m = std::max(m, std::abs(q[i])); return m; }
};
constexpr float UKE = .52f;      /* the ukulele beside the guitar; GUITAR moves both */
struct Trio {
    Tank *tank = nullptr; Knobs k; Harmony har; Steel steel; Two two; Amp amp, side; Springs springs; Room room; Biq gb[5], cb[3]; float gv = 0, bv = 0, tr = 0, sp = 0, rm = 0; double ph = 0; const float *semis = nullptr; double bpm = 81, ppq = 0; bool rolling = false; std::atomic<float> glow { 0 }; float level = 0; bool wide = false;
    void prepare(Tank *t) { tank = t; steel.prepare(t, &k, &har); two.prepare(t, &k, &har); har.forget(); amp.prepare(); side.prepare(); springs.prepare(); room.prepare(); gb[0].set(Biq::HIGH, 95, .8); gb[1].set(Biq::BELL, 118, 1.6, 3); gb[2].set(Biq::BELL, 205, 1.3, 6); gb[3].set(Biq::BELL, 480, .6, -7); gb[4].set(Biq::LOW, 1500, .55); cb[0].set(Biq::HIGH, 420, .7); cb[1].set(Biq::BELL, 2300, .7, 3); cb[2].set(Biq::LOW, 4300, .7); for (auto &b : gb) b.clear(); for (auto &b : cb) b.clear(); gv = bv = tr = sp = rm = 0; ph = 0; level = 0; }
    /* which hand a key belongs to */
    bool left(int n) const { return !k.solo && n < k.split; }
    void on(int n, float v, int ch) { if (left(n)) { two.key(n, true); } else steel.on(n, v, ch); }
    void off(int n, int ch) { two.key(n, false); steel.off_(n, ch); }
    void quiet() { steel.quiet(); two.quiet(); }
    bool busy() const { return steel.busy() || two.busy(); }
    float rest() const { return std::max(springs.left(), room.left()); }
    void render(float *L, float *R)
    {
        steel.semis = two.semis = semis; two.bpm = bpm; amp.knobs(k.dirt, k.tone); wide = k.spread && k.mpe; if (wide) side.knobs(k.dirt, k.tone); if (k.solo && (two.playing || two.nd > 0)) two.quiet(); if (k.solo) har.chord = 0;
        const float gt = k.guitar * k.guitar * 1.15f, bt = k.bass * k.bass * 2.55f, tt = k.tremolo, st = k.spring * k.spring * 1.8f, rt = k.room * k.room * 4.4f;
        for (int at = 0; at < Q; at += STEP) {
            float a[STEP] = {}, b[STEP] = {}, g[STEP] = {}, c[STEP] = {}, lo[STEP] = {}, uk[STEP] = {}; two.hands(rolling, ppq + at / SR * bpm / 60); if (two.changed) { two.changed = false; steel.chordChanged(); } steel.hands(); steel.render(a, b); two.render(g, c, lo); if (two.uke.busy()) two.uke.render(uk); float e = 0;
            for (int i = 0; i < STEP; i++) {
                gv += (gt - gv) * .001f; bv += (bt - bv) * .001f; tr += (tt - tr) * .001f; sp += (st - sp) * .001f; rm += (rt - rm) * .001f; ph += 4.9 / SR; if (ph >= 1) ph -= 1; const float s = .5f - .5f * (float)std::cos(2 * PI * ph), m = 1 - tr * .85f * s;
                float x = amp.p(a[i]) * m, y = wide ? side.p(b[i]) * m : x; e += x * x; float u = g[i], v = c[i]; for (auto &q : gb) u = q.p(u); for (auto &q : cb) v = q.p(v); u = (u + v) * gv; const float w = lo[i] * bv, z = uk[i] * gv * UKE, mid = .5f * (x + y); float l = x + u * 1.05f + w + z * .72f, r = y + u * .95f + w + z * 1.18f; float wl = 0, wr = 0; if (sp > 1e-4f) { springs.run(mid, wl, wr); l += wl * sp; r += wr * sp; } if (rm > 1e-4f) { wl = wr = 0; room.run(.8f * mid + u + z, wl, wr); l += wl * rm; r += wr * rm; } L[at + i] = l; R[at + i] = r; }
            const float n = std::sqrt(e / STEP); level += (n - level) * (n > level ? .05f : .006f);
        }
        glow = std::min(1.f, level * 3.2f);
    }
};
}
