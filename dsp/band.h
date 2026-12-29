/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* The two behind the steel guitar: a rhythm guitar with a hollow body and a bass. They play the chord that is held on the left of the keyboard, in time with the song or, when it stands still, on their own. */
#pragma once
#include "steel.h"
namespace lap {
/* one thing a hand does: at which beat, what (b root, f fifth, c the chord stopped short, u a light stroke upwards, r a chord that rings), how hard, how long (beats; c: seconds) */
struct Ev { float at; char what; float force, len; };
struct Rhythm { const char *name, *sub; float beats; int n; Ev e[14]; };
inline const Rhythm RHYTHMS[6] = {
    { "LAZY PALM", "four in the bar", 4, 8, { { 0, 'b', 1.f, 2 }, { 2, 'f', .92f, 2 }, { 0, 'c', .86f, .185f }, { 1, 'c', 1.f, .185f }, { 2, 'c', .84f, .185f }, { 3, 'c', 1.f, .185f }, { 1.5f, 'u', .15f, .07f }, { 3.5f, 'u', .20f, .07f } } },
    { "LOW TIDE", "slow swing", 4, 8, { { 0, 'b', 1.f, 1.9f }, { 2, 'f', .92f, 1.4f }, { 3.5f, 'b', .55f, .5f }, { 1, 'c', 1.f, .24f }, { 3, 'c', .95f, .24f }, { 1.5f, 'u', .42f, .09f }, { 2.5f, 'u', .24f, .07f }, { 3.5f, 'u', .46f, .09f } } },
    { "COCONUT WALK", "two step", 4, 10, { { 0, 'b', 1.f, .8f }, { 1, 'f', .9f, .8f }, { 2, 'b', .96f, .8f }, { 3, 'f', .9f, .8f }, { .5f, 'c', .92f, .12f }, { 1.5f, 'c', 1.f, .12f }, { 2.5f, 'c', .92f, .12f }, { 3.5f, 'c', 1.f, .12f }, { 1.75f, 'u', .34f, .07f }, { 3.75f, 'u', .40f, .07f } } },
    { "WET SAND", "waltz", 6, 7, { { 0, 'b', 1.f, 2.9f }, { 3, 'f', .92f, 2.9f }, { 1, 'c', .90f, .23f }, { 2, 'c', .80f, .20f }, { 4, 'c', .94f, .23f }, { 5, 'c', .82f, .20f }, { 5.5f, 'u', .30f, .08f } } },
    { "PAPER LANTERN", "rumba", 4, 11, { { 0, 'b', 1.f, 1.4f }, { 1.5f, 'f', .85f, 1.4f }, { 3, 'b', .92f, .9f }, { 0, 'c', .90f, .16f }, { .5f, 'u', .40f, .08f }, { 1, 'c', .62f, .10f }, { 1.5f, 'c', .96f, .16f }, { 2, 'u', .40f, .08f }, { 2.5f, 'c', .66f, .10f }, { 3, 'c', .94f, .16f }, { 3.5f, 'u', .46f, .08f } } },
    { "LAST FERRY", "ballad", 4, 5, { { 0, 'b', 1.f, 3.9f }, { 0, 'r', .80f, 2.4f }, { 2.5f, 'u', .36f, .30f }, { 3, 'c', .50f, .34f }, { 3.5f, 'f', .42f, .48f } } } };
inline int rhythmFor(int i) { return lim(i, 0, 5); }
/* a chord: which of the twelve, its root, what it is called */
struct Chord {
    unsigned set = 0; int root = 0, low = 48, kind = 0;
    static const char *kindName(int k) { static const char *n[] = { "", "m", "7", "m7", "maj7", "6", "m6", "dim", "dim7", "aug", "sus4", "sus2", "5", "9", "m9", "add9", "m7b5" }; return n[lim(k, 0, 16)]; }
    static Chord of(const bool *down, int split)
    {
        Chord c; int n = 0; for (int i = 0; i < split && i < 128; i++) if (down[i]) { if (n == 0) c.low = i; if (!(c.set >> (i % 12) & 1)) n++; c.set |= 1u << (i % 12); } if (n == 0) return c; const int b = c.low % 12; auto bit = [&](int i) { return 1u << ((b + i) % 12); };
        if (n == 1) c.set |= bit(4) | bit(7); else if (n == 2) { for (int i : { 3, 4, 10, 11, 9 }) if (c.set & bit(i)) { if (i > 4) c.set |= bit(4); else c.set |= bit(7); break; } }      /* one finger: major; with the minor third, the seventh ... beside it: that chord */
        struct T { unsigned m; int k; }; auto m = [](std::initializer_list<int> l) { unsigned u = 0; for (int i : l) u |= 1u << i; return u; };
        static const T all[] = { { m({ 0, 4, 7 }), 0 }, { m({ 0, 3, 7 }), 1 }, { m({ 0, 4, 7, 10 }), 2 }, { m({ 0, 4, 10 }), 2 }, { m({ 0, 3, 7, 10 }), 3 }, { m({ 0, 3, 10 }), 3 }, { m({ 0, 4, 7, 11 }), 4 }, { m({ 0, 4, 11 }), 4 }, { m({ 0, 4, 7, 9 }), 5 }, { m({ 0, 4, 9 }), 5 }, { m({ 0, 3, 7, 9 }), 6 }, { m({ 0, 3, 6 }), 7 }, { m({ 0, 3, 6, 9 }), 8 }, { m({ 0, 4, 8 }), 9 }, { m({ 0, 5, 7 }), 10 }, { m({ 0, 2, 7 }), 11 }, { m({ 0, 7 }), 12 }, { m({ 0, 2, 4, 7, 10 }), 13 }, { m({ 0, 2, 4, 10 }), 13 }, { m({ 0, 2, 3, 7, 10 }), 14 }, { m({ 0, 2, 4, 7 }), 15 }, { m({ 0, 3, 6, 10 }), 16 } };
        c.root = b; c.kind = -1; float best = -1; for (int r = 0; r < 12; r++) { if (!(c.set >> r & 1)) continue; unsigned s = 0; for (int i = 0; i < 12; i++) if (c.set >> ((r + i) % 12) & 1) s |= 1u << i; for (auto &t : all) if (t.m == s) { const float w = (r == b ? 2.f : 0.f) + (t.k <= 4 ? 1.f : t.k == 5 || t.k == 6 ? .2f : .5f); if (w > best) { best = w; c.root = r; c.kind = t.k; } } } return c;
    }
    int third() const { for (int i : { 4, 3, 5, 2 }) if (set >> ((root + i) % 12) & 1) return i; return 4; }
    int fifth() const { for (int i : { 7, 6, 8 }) if (set >> ((root + i) % 12) & 1) return i; return 7; }
};
struct Two {
    struct Str { Reader rd; int midi = -1; float was = 0; double r = 1; float g = 0, out = 1, let = 0, a = 1; int wait = 0, hold = 0; bool on = false, ring = false; float tail = 0; } s[28]; struct Low { Reader rd; int midi = -1; float was = 0; double r = 1; float g = 0, a = 0, fall = 1, out = 1, let = 0; int hold = 0, wait = 0; bool on = false; } l[3]; int ln = 0, sn = 0;
    const Tank *tank = nullptr; const Knobs *k = nullptr; Harmony *har = nullptr; const float *semis = nullptr; Rng dice { 77 }; bool down[128] = {}; int nd = 0; Chord c; bool playing = false, rolling = false, fresh = false; double pos = 0, bpm = 81, ppq = 0, last = 0; int gather = 0, sinceNew = 1 << 28, sinceHit = 1 << 28; int voice[4] = { 48, 53, 57, 60 }, nv = 0; bool walked = false; std::atomic<int> name { -1 }, lamp { 0 }; std::atomic<float> beat { 0 }; bool changed = false; std::atomic<bool> beating { false };
    void prepare(const Tank *t, const Knobs *q, Harmony *h) { tank = t; k = q; har = h; for (auto &x : s) x.on = false; for (auto &x : l) x.on = false; std::fill(down, down + 128, false); nd = 0; playing = false; beating = false; gather = 0; c = {}; nv = 0; name = -1; lamp = 0; }
    /* a grip in the middle of the neck, near to the one before */
    void grip()
    {
        int p[4], n = 0; auto add = [&](int i) { if (i < 0 || !(c.set >> ((c.root + i) % 12) & 1)) return; for (int j = 0; j < n; j++) if (p[j] == (c.root + i) % 12) return; if (n < 4) p[n++] = (c.root + i) % 12; };
        add(c.third()); for (int i : { 10, 11, 9 }) add(i); add(0); add(c.fifth()); for (int i = 0; i < 12; i++) add(i); double best = 1e9; int keep[4] = {}; const double was = nv > 0 ? [&] { double a = 0; for (int i = 0; i < nv; i++) a += voice[i]; return a / nv; }() : 54.0;
        for (int start = 0; start < n; start++) for (int lo = 45; lo <= 53; lo++) if (lo % 12 == p[start]) { int v[4]; v[0] = lo; bool used[4] = {}; used[start] = true; for (int j = 1; j < n; j++) { int nx = 999, w = 0; for (int q = 0; q < n; q++) if (!used[q]) { int z = v[j - 1] + 2; while (z % 12 != p[q]) z++; if (z < nx) { nx = z; w = q; } } v[j] = nx; used[w] = true; } if (v[n - 1] > 64) continue; double a = 0; for (int j = 0; j < n; j++) a += v[j]; a /= n; const double cost = std::abs(a - 54) * .7 + std::abs(a - was) + (n > 1 && v[1] - v[0] < 3 ? 2 : 0); if (cost < best) { best = cost; std::copy(v, v + n, keep); } }
        if (best < 1e8) { nv = n; std::copy(keep, keep + n, voice); }
    }
    void bass(int pc, float force, double beats, int wait)
    {
        int n = 31 + ((pc - 31) % 12 + 12) % 12; if (n > 40) n -= 12; if (n < 28) n += 12; const auto *t = tank->near(BASS, n); if (t == nullptr) return; for (auto &x : l) if (x.on) x.let = .0009f; auto &x = l[ln]; ln = (ln + 1) % 3; x.midi = n; x.was = semis ? semis[n] : 0; x.rd.start(*tank, t); x.r = semi(n + (semis ? (double)semis[n] : 0.) - t->note); x.g = t->gain * force; x.a = 0; x.fall = (float)std::pow(10., -8.5 / 20 / SR); x.out = 1; x.let = 0; x.hold = (int)(beats * 60 / bpm * SR); x.wait = wait; x.on = true;
    }
    void strum(bool up, bool ring, float force, double secs, int wait)
    {
        for (auto &x : s) if (x.on) x.let = std::max(x.let, .004f); const int n = nv; const double gap = ring ? .021 : .0080; int o = up ? std::max(0, n - 3) : 0;
        for (int i = o; i < n; i++) { const int at = up ? n - 1 - (i - o) : i; const auto *t = tank->near(CHOP, voice[at]); if (t == nullptr) continue; auto &x = s[sn]; sn = (sn + 1) % 28; x.midi = voice[at]; x.was = semis ? semis[voice[at]] : 0; x.rd.start(*tank, t); x.r = semi(voice[at] + (semis ? (double)semis[voice[at]] : 0.) - t->note); x.g = t->gain * force * (1 + .10f * dice.b()); x.wait = wait + (int)((i - o) * gap * SR); x.hold = (int)((secs + .008 * dice.b() * k->loose * 2) * SR) - (int)((i - o) * gap * SR); x.ring = ring; x.out = 1; x.let = 0; x.a = 1; x.on = true; x.tail = 0; }
        const auto *t = tank->near(up ? UP : DOWN, 0, &dice); if (t != nullptr) { auto &x = s[sn]; sn = (sn + 1) % 28; x.midi = -1; x.rd.start(*tank, t); x.r = 1; x.g = -t->gain * force * .5f; x.wait = wait; x.hold = 1 << 28; x.ring = true; x.out = 1; x.let = 0; x.on = true; }      /* (a negative gain: the pick's click, it goes its own way) */
    }
    void hit(const Ev &e)
    {
        const float lo = k->loose; const int late = (int)((.004 + lo * .016 * dice.u()) * SR * (e.what == 'b' || e.what == 'f' ? .4 : 1)); const float f = e.force * (1 + lo * .22f * dice.b()); if (e.what == 'u' && dice.u() < lo * .55f) return; sinceHit = 0;
        if (e.what == 'b') bass(c.root, f, e.len, late); else if (e.what == 'f') bass(c.root + c.fifth(), f, e.len, late); else strum(e.what == 'u', e.what == 'r', f, e.what == 'r' ? e.len * 60 / bpm : e.len, late); if (e.what != 'u') lamp = lamp + 1;
    }
    double when(const Ev &e) const { const double f = e.at - std::floor(e.at); return e.at + (std::abs(f - .5) < .01 ? k->swing * .1667 : std::abs(f - .75) < .01 ? k->swing * .08 : 0); }
    void key(int n, bool d)
    {
        if (n < 0 || n > 127 || down[n] == d) return; down[n] = d; nd += d ? 1 : -1; if (d) { if (nd == 1 || !playing) gather = (int)(.022 * SR); else gather = std::max(gather, (int)(.022 * SR)); har->hear(n, .8f); }
        else if (nd > 0 && sinceNew < .16 * SR && gather == 0) gather = 1; else if (nd == 0 && !k->hold && gather == 0) stop(); else if (nd == 0 && gather > 0) quick = true;
    }
    bool quick = false;
    void take() { if (nd == 0) { return; } const Chord was = c; c = Chord::of(down, 128); har->chord = c.set; grip(); sinceNew = 0; name = c.root << 8 | (c.kind < 0 ? 255 : c.kind); changed = was.set != c.set;
        if (!playing) { playing = true; beating = true; fresh = true; if (!rolling) { pos = 0; last = -1e-6; } else { last = ppq - .13; } } else if (changed && sinceHit < .10 * SR) { for (auto &x : s) if (x.on && x.hold < 1 << 27) x.let = .003f; strum(false, false, .85f, .185, 0); bass(c.root, .95f, 1.5, 0); } }
    void stop() { playing = false; beating = false; for (auto &x : s) if (x.on) x.let = std::max(x.let, .0016f); for (auto &x : l) if (x.on) x.let = std::max(x.let, .0006f); beat = 0; }
    void quiet() { std::fill(down, down + 128, false); nd = 0; gather = 0; stop(); }
    bool busy() const { if (playing || gather > 0) return true; for (auto &x : s) if (x.on) return true; for (auto &x : l) if (x.on) return true; return false; }
    template <class T> void follow(T &x) { if (!x.on || x.midi < 0) return; const float to = semis ? semis[x.midi] : 0, d = (to - x.was) * .05f; if (std::abs(d) > 1e-6f) { x.was += d; x.r *= semi(d); } }      /* (the scale has changed) */
    void hands(bool roll, double q)
    {
        for (auto &x : s) follow(x); for (auto &x : l) follow(x);
        sinceNew = std::min(sinceNew + STEP, 1 << 28); sinceHit = std::min(sinceHit + STEP, 1 << 28); if (rolling != roll) { if (!roll && nd == 0 && playing) stop(); if (roll) last = q - 1e-6; else { pos = std::ceil(last - 1e-6); last = pos - 1e-6; } rolling = roll; } ppq = q;
        if (gather > 0 && (gather -= STEP) <= 0) { gather = 0; if (nd > 0) take(); if (quick) { quick = false; if (nd == 0 && !k->hold) stop(); } } if (!playing) return; if (nd == 0 && !k->hold) { stop(); return; }
        const auto &r = RHYTHMS[rhythmFor(k->rhythm)]; double now; if (rolling) { now = q; if (now < last - .01 || now > last + 1) last = now - 1e-6; } else { pos += STEP / SR * bpm / 60; now = pos; }
        if (now > last) { const double b = r.beats; for (int i = 0; i < r.n; i++) { const double w = when(r.e[i]); const double n0 = std::floor((last - w) / b), n1 = std::floor((now - w) / b); if (n1 > n0) hit(r.e[i]); } last = now; } beat = (float)(now - std::floor(now));
    }
    void render(float *g, float *cl, float *lo)      /* STEP samples: the guitar, its pick, the bass */
    {
        for (auto &x : s) { if (!x.on) continue; const bool click = x.g < 0; float *o = click ? cl : g; for (int i = 0; i < STEP; i++) { if (x.wait > 0) { x.wait--; continue; } float y = x.rd.next(x.r); if (x.hold > 0) x.hold--; else if (!x.ring) { x.a += (.045f - x.a) * .00095f; x.tail += 1; if (x.tail > .22f * SR) x.let = std::max(x.let, .0008f); } else if (!click) x.let = std::max(x.let, .0002f); x.out -= x.out * x.let; o[i] += y * std::abs(x.g) * x.out * (x.ring ? 1 : x.a); } if (x.rd.t == nullptr || x.out < .0005f) { x.on = false; } if (!x.on) x.a = 1; }
        for (auto &x : l) { if (!x.on) continue; for (int i = 0; i < STEP; i++) { if (x.wait > 0) { x.wait--; continue; } x.a += (1 - x.a) * .0045f; x.g *= x.fall; if (x.hold > 0) x.hold--; else x.let = std::max(x.let, .0007f); x.out -= x.out * x.let; lo[i] += x.rd.next(x.r) * x.g * x.a * x.out; } if (x.rd.t == nullptr || x.out < .0005f) x.on = false; }
    }
};
}
