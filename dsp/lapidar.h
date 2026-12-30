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
/* the old record all of it is on: one microphone in front of all, a machine that gives in when it gets loud, a groove that ends below 5 kHz, a motor that does not run quite evenly, some dust */
struct Record {
    static constexpr int M = 256; float d[2][M] = {}; int w = 0; double p1 = 0, p2 = 0; Biq lp[2][2], hp[2]; LP1 hiss; Rng dice { 99 }; float e = 0, gate = 0, tick = 0, g = 1;
    void prepare() { for (auto &x : d) std::fill(x, x + M, 0.f); w = 0; p1 = p2 = 0; for (int c = 0; c < 2; c++) { lp[c][0].set(Biq::LOW, 4700, .56); lp[c][1].set(Biq::LOW, 5200, 1.2); hp[c].set(Biq::HIGH, 42, .7); for (auto &b : lp[c]) b.clear(); hp[c].clear(); } hiss.f(3200); hiss.z = 0; e = gate = tick = 0; g = 1; }
    void run(float &l, float &r)
    {
        const float mid = .5f * (l + r), a = std::abs(mid); e += (a - e) * (a > e ? .0035f : .00011f); const float over = std::max(1.f, e / .20f); g = 1 / std::pow(over, .52f); gate += ((a > .004f ? 1.f : 0.f) - gate) * (a > .004f ? .002f : .00002f);
        const float side = .5f * (l - r) * .75f; float x[2] = { mid + side, mid - side }; p1 += .55 / SR; if (p1 >= 1) p1 -= 1; p2 += 4.6 / SR; if (p2 >= 1) p2 -= 1; const double at = w - (36 + 16 * std::sin(2 * PI * p1) + 1.1 * std::sin(2 * PI * p2)) + M; const int i = (int)at; const float f = (float)(at - i);
        if (dice.u() < 1.1f / (float)SR) tick = (.5f + dice.u()) * (dice.u() < .5f ? 1.f : -1.f); tick *= .86f; const float dust = (hiss.p(dice.b()) * .0032f + tick * .006f) * gate;
        for (int c = 0; c < 2; c++) { float y = x[c] * g * 1.25f; y = .92f * std::tanh(1.05f * (y + .07f)) - .0675f; d[c][w] = y + dust; const float A = d[c][(i - 1) & (M - 1)], B = d[c][i & (M - 1)], C = d[c][(i + 1) & (M - 1)], D = d[c][(i + 2) & (M - 1)]; const float c1 = .5f * (C - A), c2 = A - 2.5f * B + 2 * C - .5f * D, c3 = .5f * (D - A) + 1.5f * (B - C); y = ((c3 * f + c2) * f + c1) * f + B; for (auto &b : lp[c]) y = b.p(y); x[c] = hp[c].p(y); }
        w = (w + 1) & (M - 1); l = x[0]; r = x[1];
    }
};
/* the console and the tape of the time: soft shoulders, no dust */
struct Tape { Biq lp[2], hp[2]; float e = 0; void prepare() { for (int c = 0; c < 2; c++) { lp[c].set(Biq::LOW, 7600, .62); hp[c].set(Biq::HIGH, 38, .7); lp[c].clear(); hp[c].clear(); } e = 0; }
    void run(float &l, float &r) { const float a = std::max(std::abs(l), std::abs(r)); e += (a - e) * (a > e ? .002f : .00008f); const float g = 1 / std::pow(std::max(1.f, e / .30f), .35f); auto f = [&](float x, int c) { x = lp[c].p(hp[c].p(x * g)); return .95f * std::tanh(x / .95f); }; l = f(l, 0); r = f(r, 1); } };
/* a dark chamber behind it: eight lines that feed each other, no spring, nothing that rings like metal */
struct Chamber { static constexpr int N = 8, M = 8192, D = 4; float t[N][M] = {}, ap[D][1024] = {}, g[N] = {}; int w = 0; LP1 lp[N]; Biq hp, in; double ph = 0;
    static int len(int i) { static const int n[N] = { 2311, 2687, 3041, 3463, 3907, 4327, 4793, 5281 }; return n[i]; } static int al(int i) { static const int n[D] = { 142, 277, 379, 601 }; return n[i]; }
    void prepare() { for (auto &x : t) std::fill(x, x + M, 0.f); for (auto &x : ap) std::fill(x, x + 1024, 0.f); hp.set(Biq::HIGH, 200, .7); in.set(Biq::LOW, 2600, .7); hp.clear(); in.clear(); for (int i = 0; i < N; i++) { lp[i].f(2300); lp[i].z = 0; g[i] = (float)std::pow(10., -3. * len(i) / (2.1 * SR)); } w = 0; }
    void run(float x, float &l, float &r) { x = in.p(hp.p(x)); w = (w + 1) & (M - 1); for (int i = 0; i < D; i++) { float &z = ap[i][(w - al(i)) & 1023]; const float v = x + .6f * z, o = z - .6f * v; ap[i][w & 1023] = v; x = o; }
        ph += .37 / SR; if (ph >= 1) ph -= 1; float o[N], s = 0; for (int i = 0; i < N; i++) { const double at = w - len(i) - 5 - 4 * std::sin(2 * PI * (ph + i / 8.)) + M; const int k = (int)at; const float f = (float)(at - k); o[i] = lp[i].p(t[i][k & (M - 1)] * (1 - f) + t[i][(k + 1) & (M - 1)] * f) * g[i]; s += o[i]; } s *= 2.f / N; for (int i = 0; i < N; i++) t[i][w] = (i & 1 ? .35f : -.35f) * x + o[i] - s;
        l += o[0] - o[2] + o[4] - o[6]; r += o[1] - o[3] + o[5] - o[7]; }
    float left() const { float m = 0; for (auto &q : t) for (int i = 0; i < M; i += 13) m = std::max(m, std::abs(q[i])); return m; } };
struct Trio {
    Tank *tank = nullptr; Knobs k; Harmony har; Steel steel; Two two; Amp amp, side; Springs springs; Room room; Record record; Tape tape; Chamber hall; Biq deep, wrist[2], dark[2], old[2], cone[2]; int now = -1; float gv = 0, bv = 0, tr = 0, sp = 0, rm = 0; double ph = 0; const float *semis = nullptr; double bpm = 81, ppq = 0, meter = 4; bool rolling = false, awake = false; std::atomic<float> glow { 0 }; float level = 0; bool wide = false;
    void prepare(Tank *t) { tank = t; steel.prepare(t, &k, &har); two.prepare(t, &k, &har); har.forget(); amp.prepare(); side.prepare(); springs.prepare(); room.prepare(); record.prepare(); deep.set(Biq::BELL, 70, .8, 4); deep.clear(); tape.prepare(); hall.prepare(); for (int i = 0; i < 2; i++) { dark[i].set(Biq::LOW, 3100, i ? .95 : .55); old[i].set(Biq::LOW, 7000, i ? 1.0 : .55); dark[i].clear(); old[i].clear(); cone[i].clear(); } wrist[0].set(Biq::BELL, 620, .7, 6); wrist[1].set(Biq::BELL, 7500, .6, 12); for (auto &b : wrist) b.clear();      /* (the guitar of the sixties: nearer to the microphone, one hears the hand brush over the strings) */ cone[0].set(Biq::BELL, 290, .7, 2.5); cone[1].set(Biq::BELL, 820, .6, 2.5); now = -1; gv = bv = tr = sp = rm = 0; ph = 0; level = 0; }
    /* which hand a key belongs to */
    bool left(int n) const { return !k.solo && n < k.split; }
    void on(int n, float v, int ch) { if (left(n)) { two.key(n, true); } else { steel.pending = two.gather > 0; steel.on(n, v, ch); } }
    void off(int n, int ch) { two.key(n, false); steel.off_(n, ch); }
    void quiet() { steel.quiet(); two.quiet(); }
    bool busy() const { return steel.busy() || two.busy(); }
    float rest() const { return std::max({ springs.left(), room.left(), hall.left() }); }
    void render(float *L, float *R)
    {
        /* from one style to the other: one short fade, then everything begins anew */
        const bool want = k.sixties; if (now < 0) now = want; const bool leave = (now > 0) != want; k.sixties = now > 0; har.sixties = now > 0; play(L, R);
        if (leave) { for (int i = 0; i < Q; i++) { const float f = 1 - (float)(i + 1) / Q; L[i] *= f; R[i] *= f; } steel.quiet(); for (auto &x : steel.v) x.on = false; for (auto &x : two.s) x.on = false; for (auto &x : two.l) x.on = false; springs.prepare(); room.prepare(); hall.prepare(); record.prepare(); tape.prepare(); now = want; } k.sixties = want;
    }
    void play(float *L, float *R)
    {
        steel.semis = two.semis = semis; two.bpm = bpm; two.meter = meter; amp.knobs(k.dirt, k.tone); const bool six = k.sixties; wide = k.spread && k.mpe; if (wide) side.knobs(k.dirt, k.tone); if (k.solo && (two.playing || two.nd > 0)) two.quiet(); if (k.solo || (k.autos && !two.playing && two.gather == 0)) har.chord = 0;      /* (no chord is held any more: none is played) */
        const float gt = k.guitar * k.guitar * 1.15f, bt = k.bass * k.bass * 2.55f, tt = k.tremolo, st = k.spring * k.spring * 1.8f, rt = k.room * k.room * 4.4f; if (awake) { awake = false; gv = gt; bv = bt; tr = tt; sp = st; rm = rt; for (auto *q : { &amp, &side }) { q->dr = q->drive; q->mk = q->make; } }      /* (it slept: the knobs were turned meanwhile, the first note must not wait for them) */
        for (int at = 0; at < Q; at += STEP) {
            float a[STEP] = {}, b[STEP] = {}, g[STEP] = {}, lo[STEP] = {}; two.hands(rolling, ppq + at / SR * bpm / 60); if (two.changed) { two.changed = false; steel.chordChanged(); } steel.hands(); steel.render(a, b); two.render(g, lo); float e = 0;
            for (int i = 0; i < STEP; i++) {
                gv += (gt - gv) * .001f; bv += (bt - bv) * .001f; tr += (tt - tr) * .001f; sp += (st - sp) * .001f; rm += (rt - rm) * .001f; ph += (six ? 4.0 : 4.9) / SR; if (ph >= 1) ph -= 1; const float s = .5f - .5f * (float)std::cos(2 * PI * ph), m = 1 - tr * .85f * s;
                float x = amp.p(a[i]) * m, y = wide ? side.p(b[i]) * m : x; if (six) { x = cone[1].p(cone[0].p(dark[1].p(dark[0].p(x)))); if (!wide) y = x; } e += x * x; const float u = (six ? wrist[1].p(wrist[0].p(old[1].p(old[0].p(g[i])))) : g[i]) * gv, w = deep.p(lo[i]) * bv, mid = .5f * (x + y); float l = x + u * 1.05f + w, r = y + u * .95f + w; float wl = 0, wr = 0; if (sp > 1e-4f) { if (six) hall.run(1.45f * mid + .3f * u, wl, wr); else springs.run(mid, wl, wr); l += wl * sp; r += wr * sp; } if (rm > 1e-4f) { wl = wr = 0; room.run(.8f * mid + 1.3f * u + .25f * w, wl, wr); l += wl * rm; r += wr * rm; } if (six) tape.run(l, r); else record.run(l, r); L[at + i] = l; R[at + i] = r; }
            const float n = std::sqrt(e / STEP); level += (n - level) * (n > level ? .05f : .006f);
        }
        glow = std::min(1.f, level * 3.2f);
    }
};
}
