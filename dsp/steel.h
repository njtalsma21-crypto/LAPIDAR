/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* The steel guitar: strings under one bar of steel. A key struck alone is picked, a key struck while another is held is a slide of the bar without a new pick, keys struck together are strings
 * picked together. The bar rolls when a note is held (vibrato), it slips into a note from below, and with WHEEL on BAR the modulation wheel is the bar itself. */
#pragma once
#include "base.h"
namespace lap {
/* what both hands know: the chord that is held on the left, the key the music seems to be in */
/* what the melody may be made of */
struct Scale { const char *name; unsigned mask; int kind; };      /* kind: 0 major (its root), 1 minor, 2 blues: stands on the root whatever the chord is */
constexpr unsigned bits(std::initializer_list<int> l) { unsigned m = 0; for (int i : l) m |= 1u << i; return m; }
constexpr int NSCALE = 9;
inline const Scale SCALES[NSCALE] = { { "OFF", 0xfff, 0 }, { "HAWAII", bits({ 0, 2, 4, 7, 9 }), 0 }, { "SIXTH", bits({ 0, 4, 7, 9 }), 0 }, { "HAPA HAOLE", bits({ 0, 2, 3, 4, 7, 9 }), 0 }, { "MAJOR", bits({ 0, 2, 4, 5, 7, 9, 11 }), 0 }, { "MIXOLYDIAN", bits({ 0, 2, 4, 5, 7, 9, 10 }), 0 }, { "MINOR", bits({ 0, 2, 3, 5, 7, 8, 10 }), 1 }, { "MINOR PENTA", bits({ 0, 3, 5, 7, 10 }), 1 }, { "BLUES", bits({ 0, 3, 5, 6, 7, 10 }), 2 } };
struct Harmony {
    int tune = 0, tonic = -1, root = 0;      /* the chosen scale and its root (-1: from the chord), the chord's root */
    /* the notes that are allowed now. On its own the root goes with the chord (a major scale over a minor chord: the major beside it, and the other way round), without a chord it is C. Where the chord
     * itself has the other third, seventh or fifth, the chord is right */
    unsigned allowed() const
    {
        if (tune <= 0 || tune >= NSCALE) return 0xfff; const auto &s = SCALES[tune]; auto has = [&](int i) { return (chord >> ((root + i) % 12) & 1) != 0; }; int t = tonic; if (t < 0) { t = chord != 0 ? root : 0; if (chord != 0 && s.kind == 0 && has(3) && !has(4)) t += 3; else if (chord != 0 && s.kind == 1 && has(4)) t += 9; }
        unsigned m = 0; for (int i = 0; i < 12; i++) if (s.mask >> i & 1) m |= 1u << ((t + i) % 12); if (chord != 0 && s.kind != 2) for (int a : { 3, 10, 6 }) { const unsigned lo = 1u << ((root + a) % 12), hi = 1u << ((root + a + 1) % 12); if ((m & lo) && (m & hi)) continue; if (has(a) && !has(a + 1) && (m & hi)) m = (m & ~hi) | lo; else if (has(a + 1) && !has(a) && (m & lo)) m = (m & ~lo) | hi; } return m;
    }
    /* the white keys are the scale, tone by tone, none twice. With a key of its own the root lies on middle C; when the scale goes with the chord, middle C is its first tone from there on up, so
     * the hand stays where it is and the tones move as little as they can. A black key is the white one on its left: nothing on this keyboard is wrong */
    int fit(int n) const
    {
        const unsigned m = allowed(); if (m == 0xfff) return n; static const int W[12] = { 0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6 }; int step = 7 * (n / 12 - 5) + W[n % 12]; int q = 60; if (tonic >= 0) q += tonic > 6 ? tonic - 12 : tonic; auto in = [&](int i) { return (m >> ((i + 120) % 12) & 1) != 0; };
        while (!in(q)) q++; while (step > 0) { do q++; while (!in(q)); step--; } while (step < 0) { do q--; while (!in(q)); step++; } while (q > 98) q -= 12; while (q < 28) q += 12; return q;
    }
    unsigned chord = 0; float hist[12] = {}; int key = -1; unsigned scale = 0xfff;
    static unsigned major(int k) { unsigned m = 0; for (int i : { 0, 2, 4, 5, 7, 9, 11 }) m |= 1u << ((k + i) % 12); return m; }
    void hear(int note, float w)
    {
        for (auto &h : hist) h *= .965f; hist[note % 12] += w; float best = -1; int b = 0; for (int k = 0; k < 12; k++) { const unsigned m = major(k); float s = .30f * hist[k] + .14f * hist[(k + 7) % 12]; for (int i = 0; i < 12; i++) if (m >> i & 1) s += hist[i]; if (k == key) s *= 1.04f; if (s > best) { best = s; b = k; } } key = b; scale = major(b);
    }
    void forget() { chord = 0; key = -1; scale = 0xfff; std::fill(hist, hist + 12, 0.f); }
    /* the k-th voice under a note: from the chord, without one from the key */
    int under(int n, int k) const
    {
        if (chord != 0) { int c = 0; for (int m = n - 3; m >= n - 14; m--) if (chord >> (m % 12) & 1) { if (++c == k) return m; m -= 2; } return -1; }
        if (tune > 0) { const unsigned a = allowed(); int c = 0; for (int m = n - 3; m >= n - 14 && m >= 0; m--) if (a >> (m % 12) & 1) { if (++c == k) return m; m -= 2; } return -1; }
        if (key < 0) return -1; int seen = 0; for (float h : hist) seen += h > .25f; if (seen < 4) return -1;      /* (too little heard to know the key: one string alone) */ for (int m : { k == 1 ? n - 3 : n - 8, k == 1 ? n - 4 : n - 9 }) if (scale >> ((m + 120) % 12) & 1) return m; return -1;
    }
};
struct Knobs { float slide = .46f, glide = .3f, vib = .55f, sustain = .66f, guitar = .62f, bass = .7f, swing = .55f, loose = .42f, dirt = .74f, tremolo = .18f, spring = .33f, room = .27f, tone = .8f; bool bar = false, magnet = true, solo = false, hold = false, mpe = false, spread = false; int strings = 2, rhythm = 0, split = 60; };
struct Shown { std::atomic<float> loud { 0 }, fret { -1 }; };
constexpr int OPEN[6] = { 48, 52, 55, 57, 60, 64 };      /* C6, as they tuned them; for the picture */
struct Steel {
    static constexpr int NV = 12;
    struct Voice {
        Reader rd; bool on = false, held = false, foot = false; int key = -1, ch = 1, lead = -1, under = 0, str = 0; int midi = 60; double tuned = 0, re = 0; double base = 0, from = 0, to = 0, at = 0, len = 0, now = 0, r0 = 1; float env = 0, vel = 1, out = 1, let = 0, loud = 0; int wait = 0, age = 0, moved = 1 << 28; LP1 lift, soft; float pan = 0;
    } v[NV];
    const Tank *tank = nullptr; const Knobs *k = nullptr; Harmony *har = nullptr; const float *semis = nullptr; Rng dice; Shown shown[6]; std::atomic<float> barAt { 7 };
    struct Held { int key = 0, ch = 1; }; Held held[32]; int nh = 0; int since = 1 << 28, still = 0, stamp = 0; bool foot = false;
    float wheel = 0, press = 0, bend = 0, bendTo = 0, chBend[17] = {}, chNow[17] = {}; double ph = 0, rate = 5.4, walk = 0, walkTo = 0; float roll = 0, vibNow = 0; double ref = 0, raw = 0, off = 0, speed = 0, pull = 0; bool wheeled = false; Biq scr[2]; float rub = 0; double lastBar = 0;
    void prepare(const Tank *t, const Knobs *q, Harmony *h) { tank = t; k = q; har = h; for (auto &x : v) x.on = false; nh = 0; barAt = 7; for (auto &x : shown) { x.loud = 0; x.fret = -1; } since = 1 << 28; foot = false; wheel = press = bend = bendTo = roll = vibNow = rub = 0; raw = off = speed = pull = ref = 0; std::fill(chBend, chBend + 17, 0.f); std::fill(chNow, chNow + 17, 0.f); scr[0].set(Biq::HIGH, 900, .7); scr[1].set(Biq::LOW, 2600, .7); for (auto &s : scr) s.clear(); }
    double pitchOf(int n) const { return n + (semis != nullptr ? (double)semis[n & 127] : 0.); }
    Voice &fresh() { Voice *b = &v[0]; float s = 1e9f; for (auto &x : v) { const float q = !x.on ? -1.f : (x.held || x.foot ? 10.f : 0.f) + x.loud * 5 + 1.f / (1 + (float)x.age); if (q < s) { s = q; b = &x; } } return *b; }
    /* where the bar would lie for this note, near to where it is */
    /* the scale may change while a string sounds: how far this one has to follow */
    double lag(const Voice &x) const { return (semis != nullptr ? (double)semis[x.midi & 127] : 0.) - x.tuned; }
    void tunedTo(Voice &x, int midi) { x.midi = midi; x.tuned = pitchOf(midi) - midi; x.re = 0; }
    int stringFor(double n) const { int b = 5; double s = 1e9; for (int i = 0; i < 6; i++) { const double f = n - OPEN[i]; if (f < 1 || f > 24) continue; double c = .7 * std::abs(f - barAt) + (5 - i) * .8 + (f > 12 ? (f - 12) * 1.1 : 0); for (auto &x : v) if (x.on && x.held && x.str == i) c += 9; if (c < s) { s = c; b = i; } } return b; }
    void pick(int key, float vel, int ch, int lead, int under, double note, int wait, double scoop, int midi)
    {
        for (auto &x : v) if (x.on && x.key == key && x.lead == lead && lead < 0 && x.ch == ch) { x.held = x.foot = false; x.let = std::max(x.let, .0010f); }
        auto &x = fresh(); const int me = (int)(&x - v); for (auto &y : v) if (y.lead == me) y.lead = -2; const auto *t = tank->near(STEEL, note); if (t == nullptr) return;
        x.rd.start(*tank, t); tunedTo(x, midi); x.on = x.held = true; x.foot = false; x.key = key; x.ch = ch; x.lead = lead; x.under = under; x.base = note; x.from = note - scoop; x.to = note; x.at = -.012; x.len = .075 + .035 * scoop; x.now = x.from; x.r0 = semi(x.now - t->note); x.env = 1; x.vel = .30f + .70f * std::pow(vel, 1.25f); x.out = 1; x.let = 0; x.loud = 0; x.wait = wait; x.age = 0; x.moved = 1 << 28; x.lift = {}; x.lift.f(1500); x.soft = {}; x.soft.f(1500 + 9500 * vel); x.str = stringFor(note); x.pan = k->spread && k->mpe ? lim(((float)(key % 7) - 3) / 3.f, -1.f, 1.f) * .5f : 0.f;
    }
    void glideTo(Voice &x, int key, double note, int midi) { x.now += x.re; tunedTo(x, midi); const double d = std::abs(note - x.now); x.key = key; x.from = x.now; x.to = note; x.base = note; x.at = 0; x.len = .04 * std::pow(20., (double)k->glide) * (.6 + .4 * std::sqrt(std::max(.25, d) / 2)); x.moved = 0; still = 0; }
    int voiceOf(int key, int ch) const { for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == -1 && v[i].key == key && v[i].ch == ch) return i; return -1; }
    void harmonise(int me, bool slide)      /* the strings under the melody */
    {
        auto &l = v[me]; const int n = l.key, top = l.midi; for (int u = 1; u < k->strings; u++) {
            const int h = har->under(top, u); int is = -1; for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == me && v[i].under == u) is = i;
            if (h < 24) { if (is >= 0) { v[is].held = false; v[is].let = .0006f; } continue; } const double p = pitchOf(h); if (is >= 0) { if (slide && std::abs(v[is].to - p) > .01) glideTo(v[is], n, p, h); v[is].key = n; } else if (!slide) pick(n, std::pow(std::max(0.f, (l.vel - .30f) / .70f), .8f) * .82f, l.ch, me, u, p, (int)((.034 * u) * SR), l.to - l.from, h); }
    }
    void unharmonise() { for (auto &x : v) if (x.on && x.lead >= 0) { if (x.age == 0) x.on = false; else { x.held = false; x.let = .0012f; } } }
    void on(int n, float vel, int ch)
    {
        const int gap = since; since = 0; still = 0; stamp++; const int m = har->fit(n); har->hear(m, 1.f); for (int i = 0; i < nh; i++) if (held[i].key == n && held[i].ch == ch) { for (int j = i; j + 1 < nh; j++) held[j] = held[j + 1]; nh--; break; } if (nh < 32) held[nh++] = { n, ch };      /* (struck twice without letting go: it is held once) */
        bool any = false; for (auto &x : v) any |= x.on && x.held && x.lead == -1; if (!k->bar || !any || gap < 2400) { ref = wheel; raw = off = 0; wheeled = false; }
        const double note = pitchOf(m);
        if (any && gap >= 2400 && !(k->mpe && ch > 1)) {      /* held, and another comes: the bar moves */
            int b = -1; double s = 1e9; for (int i = 0; i < NV; i++) { auto &x = v[i]; if (!x.on || !x.held || x.lead != -1) continue; if (x.moved < 2400) continue; const double d = std::abs(x.to - note); if (d < s) { s = d; b = i; } }
            if (b >= 0) { v[b].from = v[b].now; v[b].now = v[b].now; if (k->bar) { ref = wheel; v[b].now += off; off = raw = 0; } glideTo(v[b], n, note, m); v[b].env = std::min(1.f, v[b].env * 1.06f); harmonise(b, true); return; }
        }
        const bool together = any && gap < 2400; if (together) unharmonise(); const double scoop = k->slide <= .001f ? 0 : together ? lastScoop : lastScoop = k->slide * 2.1 * (.45 + .75 * dice.u()) * lim((gap - 4000) / 14000., .25, 1.); pick(n, vel, ch, -1, 0, note, 0, scoop, m);
        if (!together && k->strings > 1 && !(k->mpe && ch > 1)) { const int me = voiceOf(n, ch); if (me >= 0) harmonise(me, false); }
    }
    double lastScoop = 0;
    void release(Voice &x) { if (foot) { x.held = false; x.foot = true; } else { x.held = false; x.let = .00036f; } }
    void off_(int n, int ch)
    {
        for (int i = 0; i < nh; i++) if (held[i].key == n && held[i].ch == ch) { for (int j = i; j + 1 < nh; j++) held[j] = held[j + 1]; nh--; break; }
        const int b = voiceOf(n, ch); if (b < 0) return;
        for (int i = nh - 1; i >= 0; i--) if (voiceOf(held[i].key, held[i].ch) < 0 && !(k->mpe && ch > 1)) { const int m = har->fit(held[i].key); glideTo(v[b], held[i].key, pitchOf(m), m); harmonise(b, true); return; }      /* an older key still waits: back to it */
        release(v[b]); for (auto &x : v) if (x.on && x.lead == b && x.held) release(x);
    }
    void pedal(bool d) { foot = d; if (!d) for (auto &x : v) if (x.on && x.foot) { x.foot = false; x.let = .00036f; } }
    void quiet() { nh = 0; foot = false; for (auto &x : v) if (x.on) { x.held = x.foot = false; x.let = .001f; } }
    bool single() const { int n = 0; for (auto &x : v) n += x.on && x.held && x.lead == -1; return n == 1; }
    void chordChanged() { for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == -1) { if (v[i].age < SR * .09) if (const int m = har->fit(v[i].key); m != v[i].midi) { glideTo(v[i], v[i].key, pitchOf(m), m); v[i].len = .03; } bool has = false; for (auto &x : v) has |= x.on && x.held && x.lead == i; if (has) harmonise(i, true); else if (k->strings > 1 && v[i].age < SR * .09 && !(k->mpe && v[i].ch > 1) && single()) harmonise(i, false); }      /* (both hands at once: the chord is known a moment later) */ }
    bool busy() const { for (auto &x : v) if (x.on) return true; return false; }
    void hands()      /* every STEP samples */
    {
        const double dt = STEP / SR; since = std::min(since + STEP, 1 << 28); still = std::min(still + STEP, 1 << 28); bend += (bendTo - bend) * .12f; for (int i = 0; i < 17; i++) chNow[i] += (chBend[i] - chNow[i]) * .2f;
        /* the wheel as the bar */
        double lead = 60; for (auto &x : v) if (x.on && x.held && x.lead == -1) lead = x.to; const double was = raw; if (k->bar) raw += ((wheel - ref) * 12 - raw) * (1 - std::exp(-dt / .022)); else raw += (0 - raw) * .02; const double sp = std::abs(raw - was) / dt; speed += (sp - speed) * (1 - std::exp(-dt / .045)); if (k->bar && std::abs(wheel - ref) > .012) wheeled = true;
        double want = 0, snap = 0; if (k->bar && k->magnet && wheeled) { const double p = lead + raw; double b = 1e9; for (int n = (int)std::floor(p) - 2; n <= (int)std::ceil(p) + 2; n++) if ((har->tune > 0 ? har->allowed() : har->chord | har->scale) >> ((n + 120) % 12) & 1) { const double q = pitchOf(lim(n, 0, 127)) - p; if (std::abs(q) < std::abs(b)) b = q; } snap = b; want = lim(1.15 - speed / 5., 0., 1.); } pull += (want - pull) * (1 - std::exp(-dt / .09)); off = raw + snap * pull;
        /* the roll of the bar: it stands first, then it sways; no swing is like the other */
        if (dice.u() < dt * 3) { walkTo = dice.b() * .025; rate = 5.35 + .28 * dice.b(); } walk += (walkTo - walk) * dt * 4; ph += 2 * PI * rate * dt; if (ph > 2 * PI) ph -= 2 * PI; const float t = (float)(still / SR), g = lim((t - .72f) / .75f, 0.f, 1.f), own = .60f * k->vib * std::pow(g, 1.3f) * (k->bar && wheeled ? 0.f : 1.f), arm = std::max(k->bar ? 0.f : wheel, press) * .85f, to = std::max(own, arm); roll += (to - roll) * (float)(1 - std::exp(-dt / (to > roll ? .07 : .10))); vibNow = roll * (float)std::sin(ph);
        const double hand = off + vibNow + walk + 2 * bend; double top = -1; float most = 0; float moving = 0;
        for (auto &x : v) {
            if (!x.on) continue; if (x.wait > 0) continue; x.at += dt; x.re += (lag(x) - x.re) * .05; const double u = x.len > 0 ? x.at / x.len : 1; const double b4 = x.now; x.now = x.at >= x.len ? x.to : x.from + (x.to - x.from) * ease(u); moving = std::max(moving, (float)(std::abs(x.now - b4) / dt) * x.loud); x.age += STEP; x.moved = std::min(x.moved + STEP, 1 << 28);
            x.env *= (float)std::pow(10., -9 * std::pow(.07, (double)k->sustain) * dt / 20); if (x.age > SR * 40) x.env *= .999f; if (x.loud > most && x.lead == -1) { most = x.loud; top = x.now + hand - OPEN[x.str]; } }
        moving += (float)(std::abs(raw - was) / dt) * most; rub += (std::min(1.f, moving / 40) - rub) * .08f; if (top > 0) barAt = (float)lim(top, .3, 25.);
        for (int s = 0; s < 6; s++) { float l = 0, f = -1; for (auto &x : v) if (x.on && x.str == s && x.loud > l) { l = x.loud; f = (float)(x.now + hand - OPEN[s]); } shown[s].loud = l; shown[s].fret = f; }
    }
    void render(float *L, float *R)      /* STEP samples, added */
    {
        const double hand = off + vibNow + walk + 2 * bend;
        for (auto &x : v) {
            if (!x.on) continue; int i = 0; if (x.wait > 0) { i = std::min(x.wait, STEP); x.wait -= i; if (i >= STEP) continue; }
            if (x.rd.t == nullptr) { x.on = false; continue; } const double r = semi(x.now + x.re + hand + 48 * chNow[x.ch] - x.rd.t->note), dr = (r - x.r0) / STEP; double q = x.r0; x.r0 = r; const float g = x.rd.t->gain * x.vel * x.env, more = .25f + .55f * std::min(1.f, (float)(x.age / SR) / 1.2f), pl = x.pan > 0 ? 1 - x.pan : 1, pr = x.pan < 0 ? 1 + x.pan : 1; float e = 0;
            for (; i < STEP; i++) { q += dr; float y = x.rd.next(q); y += (y - x.lift.p(y)) * more; y = x.soft.p(y); x.out += (0 - x.out) * x.let; y *= g * x.out; e += y * y; L[i] += y * pl; R[i] += y * pr; }
            x.loud += (std::sqrt(e / STEP) * 1.5f - x.loud) * .02f; if (x.out < .0004f || x.env < .0004f) x.on = false;
        }
        if (rub > .002f) for (int i = 0; i < STEP; i++) { const float y = scr[1].p(scr[0].p(dice.b())) * rub * .010f; L[i] += y; R[i] += y; }
    }
};
}
