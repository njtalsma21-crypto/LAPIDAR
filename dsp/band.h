/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* The two behind the steel guitar: a rhythm guitar with a hollow body and a bass. They play the chord that is held on the left of the keyboard, in time with the song or, when it stands still, on their own. */
#pragma once
#include "steel.h"
namespace lap {
/* one thing a hand does: at which beat, what (bass: b root, f fifth, t third, x sixth, a the last one again; guitar: c the chord stopped short, u a light stroke upwards, r a chord that rings, 1 2 3 4 one string alone, from the lowest),
 * how hard, how long (beats; c and u: seconds), and how often it comes (1: always) */
struct Ev { float at; char what; float force, len, often = 1; };
/* home: the tempo a rhythm belongs to. A song at 130 is no beach: from 1.41 times home on, the two count half as fast. feel: how much of SWING goes for it */
struct Rhythm { const char *name, *sub; float beats, home, feel; int n; Ev e[26]; };
inline const Rhythm RHYTHMS[6] = {
    /* the old records: every beat stopped short, the off beat a dragging triplet, the bass from the root down to the fifth */
    { "LAZY PALM", "four in the bar", 4, 80, 1, 11, { { 0, 'b', 1.f, 1.96f }, { 2, 'f', .94f, 1.96f }, { 0, 'c', .88f, .190f }, { 1, 'c', 1.f, .200f }, { 2, 'c', .86f, .190f }, { 3, 'c', 1.f, .185f }, { .5f, 'u', .36f, .085f, .45f }, { 1.5f, 'u', .36f, .085f, .75f }, { 2.5f, 'u', .26f, .080f, .22f }, { 3.5f, 'u', .34f, .085f, .70f }, { .5f, 'b', .40f, 1.32f, .35f } } },
    /* the other half of the bar: the bass alone on one and three, the guitar only answers, a longer chord with a flick behind it. First the bass takes a run-up, then it walks; the last chord rolls over the strings */
    { "LOW TIDE", "slow swing", 8, 84, 1.35f, 15, { { 0, 'b', 1.f, 1.40f }, { 1.5f, 'a', .64f, .30f, .92f }, { 2, 'f', .96f, 1.40f }, { 3.5f, 'a', .60f, .30f, .85f }, { 4, 'b', 1.f, .95f }, { 5, 't', .80f, .95f }, { 6, 'f', .90f, .95f }, { 7, 'x', .82f, .95f }, { 1, 'c', 1.f, .290f }, { 1.5f, 'u', .52f, .110f }, { 3, 'c', .96f, .290f }, { 3.5f, 'u', .54f, .110f }, { 5, 'c', 1.f, .290f }, { 5.5f, 'u', .52f, .110f, .90f }, { 7, 'r', .84f, .78f } } },
    /* these are children of the first: every beat stopped by the hand, two and four a little harder, a dragging triplet in between, a long bass. What differs is the bass's way and the metre */
    { "COCONUT WALK", "two step", 8, 96, 1.1f, 19, { { 0, 'b', 1.f, 1.96f }, { 2, 'f', .94f, 1.96f }, { 4, 'b', 1.f, 1.96f }, { 6, 'f', .92f, .96f }, { 7, 'x', .84f, .96f }, { 0, 'c', .56f, .170f }, { 1, 'c', 1.f, .205f }, { 2, 'c', .56f, .170f }, { 3, 'c', 1.f, .200f }, { 4, 'c', .56f, .170f }, { 5, 'c', 1.f, .205f }, { 6, 'c', .56f, .170f }, { 7, 'c', 1.f, .190f }, { 1.5f, 'u', .36f, .085f, .70f }, { 3.5f, 'u', .38f, .085f, .75f }, { 5.5f, 'u', .36f, .085f, .65f }, { 7.5f, 'u', .42f, .085f, .85f }, { .5f, 'u', .30f, .080f, .30f }, { 4.5f, 'u', .30f, .080f, .30f } } },
    { "WET SAND", "waltz", 6, 88, 1.05f, 13, { { 0, 'b', 1.f, 2.96f }, { 3, 'f', .94f, 2.96f }, { 0, 'c', .62f, .185f }, { 1, 'c', 1.f, .205f }, { 2, 'c', .84f, .195f }, { 3, 'c', .62f, .185f }, { 4, 'c', 1.f, .205f }, { 5, 'c', .86f, .190f }, { 1.5f, 'u', .32f, .085f, .40f }, { 2.5f, 'u', .38f, .085f, .75f }, { 4.5f, 'u', .32f, .085f, .40f }, { 5.5f, 'u', .42f, .085f, .85f }, { .5f, 'u', .28f, .080f, .20f } } },
    /* long, long, short in the bass, the second of them on the drag */
    { "PAPER LANTERN", "rumba", 4, 92, 1.05f, 11, { { 0, 'b', 1.f, 1.60f }, { 1.5f, 'f', .88f, 1.34f }, { 3, 'b', .90f, .97f }, { 0, 'c', .78f, .185f }, { 1, 'c', 1.f, .200f }, { 2, 'c', .80f, .185f }, { 3, 'c', 1.f, .190f }, { .5f, 'u', .34f, .085f, .40f }, { 1.5f, 'u', .38f, .085f, .80f }, { 2.5f, 'u', .38f, .085f, .70f }, { 3.5f, 'u', .36f, .085f, .70f } } },
    /* the last dance: slow, the first chord of every second bar rolls over the strings */
    { "LAST FERRY", "ballad", 8, 66, 1.1f, 17, { { 0, 'b', 1.f, 1.97f }, { 2, 'f', .90f, 1.97f }, { 4, 'b', .97f, 1.97f }, { 6, 'f', .90f, 1.97f }, { 0, 'r', .80f, .62f }, { 1, 'c', .96f, .230f }, { 2, 'c', .72f, .215f }, { 3, 'c', .98f, .225f }, { 4, 'c', .74f, .215f }, { 5, 'c', .96f, .230f }, { 6, 'c', .72f, .215f }, { 7, 'c', 1.f, .215f }, { 1.5f, 'u', .34f, .095f, .65f }, { 3.5f, 'u', .38f, .095f, .75f }, { 5.5f, 'u', .34f, .095f, .65f }, { 7.5f, 'u', .42f, .095f, .90f }, { 2.5f, 'u', .28f, .090f, .25f } } } };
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
    struct Str { Reader rd; int midi = -1; float was = 0; double r = 1; float g = 0, out = 1, let = 0, dull = 1; LP1 lp; int wait = 0, hold = 0; bool on = false, ring = false, lifted = false; } s[28]; const Tone *used[16] = {}; int un = 0; struct Low { Reader rd; int midi = -1; float was = 0; double r = 1; float g = 0, a = 0, fall = 1, out = 1, let = 0; int hold = 0, wait = 0; bool on = false; } l[3]; int ln = 0, sn = 0;
    const Tank *tank = nullptr; const Knobs *k = nullptr; Harmony *har = nullptr; const float *semis = nullptr; Rng dice { 77 }; bool down[128] = {}; int nd = 0; Chord c; bool playing = false, rolling = false, fresh = false; double pos = 0, bpm = 81, ppq = 0, last = 0; int gather = 0, sinceNew = 1 << 28, sinceHit = 1 << 28; int voice[4] = { 48, 53, 57, 60 }, nv = 0; bool walked = false; std::atomic<int> name { -1 }, lamp { 0 }; std::atomic<float> beat { 0 }; bool changed = false; std::atomic<bool> beating { false };
    void prepare(const Tank *t, const Knobs *q, Harmony *h) { tank = t; k = q; har = h; for (auto &x : s) x.on = false; for (auto &x : l) x.on = false; std::fill(down, down + 128, false); nd = 0; playing = false; beating = false; gather = 0; c = {}; nv = 0; name = -1; lamp = 0; }
    /* a grip in the middle of the neck, near to the one before */
    void grip()
    {
        int p[4], n = 0; auto add = [&](int i) { if (i < 0 || !(c.set >> ((c.root + i) % 12) & 1)) return; for (int j = 0; j < n; j++) if (p[j] == (c.root + i) % 12) return; if (n < 4) p[n++] = (c.root + i) % 12; };
        add(c.third()); for (int i : { 10, 11, 9 }) add(i); add(0); add(c.fifth()); for (int i = 0; i < 12; i++) add(i); double best = 1e9; int keep[4] = {}; const double was = nv > 0 ? [&] { double a = 0; for (int i = 0; i < nv; i++) a += voice[i]; return a / nv; }() : 54.0;
        for (int start = 0; start < n; start++) for (int lo = 45; lo <= 53; lo++) if (lo % 12 == p[start]) { int v[4]; v[0] = lo; bool used[4] = {}; used[start] = true; for (int j = 1; j < n; j++) { int nx = 999, w = 0; for (int q = 0; q < n; q++) if (!used[q]) { int z = v[j - 1] + 2; while (z % 12 != p[q]) z++; if (z < nx) { nx = z; w = q; } } v[j] = nx; used[w] = true; } if (v[n - 1] > 64) continue; double a = 0; for (int j = 0; j < n; j++) a += v[j]; a /= n; const double cost = std::abs(a - 54) * .7 + std::abs(a - was) + (n > 1 && v[1] - v[0] < 3 ? 2 : 0); if (cost < best) { best = cost; std::copy(v, v + n, keep); } }
        if (best < 1e8) { nv = n; std::copy(keep, keep + n, voice); if (nv == 3 && voice[0] + 12 <= 64) voice[nv++] = voice[0] + 12; }      /* (three notes on four strings: the lowest once more on top) */
    }
    void bass(int pc, float force, double beats, int wait)
    {
        const int root = 36 + ((c.root - 36) % 12 + 12) % 12; int n = root + ((pc - c.root) % 12 + 12) % 12; const int up = (n - root) % 12; if ((up >= 5 && up <= 8 && n - 12 >= 35) || n > 48) n -= 12;      /* (the root between C and B, the fifth below it wherever the neck goes that far) */ const auto *t = tank->near(BASS, n); if (t == nullptr) return; for (auto &x : l) if (x.on) x.let = .00045f; auto &x = l[ln]; ln = (ln + 1) % 3; x.midi = n; x.was = semis ? semis[n] : 0; x.rd.start(*tank, t); x.r = semi(n + (semis ? (double)semis[n] : 0.) - t->note); x.g = t->gain * force * (1 + .12f * dice.b()); x.a = 1; x.fall = (float)std::pow(10., -9.5 / 20 / SR); x.out = 1; x.let = 0; x.hold = (int)(beats * 60 / tempo * SR); x.wait = wait + (int)(SR * (.010 + .010 * dice.u())); x.on = true;
    }
    void string(int n, bool soft, float force, int wait, double secs, bool ring)
    {
        const auto *t = tank->some(soft ? SOFT : CHOP, n, dice, used, 16); if (t == nullptr) return; std::copy_backward(used, used + 15, used + 16); used[0] = t; auto &x = s[sn]; sn = (sn + 1) % 28;
        x.midi = n; x.was = semis ? semis[n] : 0; x.rd.start(*tank, t); x.r = semi(n + (semis ? (double)semis[n] : 0.) - t->note + .035 * dice.b()); x.g = t->gain * force; x.wait = wait; x.hold = (int)(secs * SR); x.ring = ring; x.lifted = false; x.out = 1; x.let = 0; x.dull = 1; x.lp.z = 0; x.on = true;
    }
    void strum(bool up, bool ring, float force, double secs, int wait)
    {
        for (auto &x : s) if (x.on) x.let = std::max(x.let, .0022f); const int n = nv; const double gap = (ring ? .026 : up ? .0085 : .0125) * (1 + .25 * dice.b()); const int most = up ? 3 : n; const int skip = !ring && n > 3 && dice.u() < .22f ? 1 + (int)(dice.u() * 2) : -1;      /* (no hand hits every string every time) */ int k = 0;
        for (int i = 0; i < n && k < most; i++) { if (i == skip) continue; const int at = up ? n - 1 - i : i; string(voice[at], up || force < .55f, force * (up ? 1 - .16f * (float)k : .84f + .08f * (float)k) * (1 + .18f * dice.b()), wait + (int)((k + .18 * dice.b()) * gap * SR) + 40, secs + .012 * dice.u() - k * gap * .8, ring); k++; }
    }
    void pluck(int at, float force, double secs, int wait)
    {
        if (nv < 1) return; const int n = voice[lim(at, 0, nv - 1)] + (at >= nv ? 12 : 0); for (auto &x : s) if (x.on && x.ring && x.midi == n) x.let = .003f; string(n, force < .6f, force * (1 + .10f * dice.b()), wait, secs, true);
    }
    int lifts = 0;
    void hit(const Ev &e)
    {
        const float lo = k->loose; if (e.often < 1 && (lo < .02f ? e.often < .5f : dice.u() > e.often)) return; const bool low = e.what == 'b' || e.what == 'f' || e.what == 't' || e.what == 'x' || e.what == 'a'; const double one = 60 / tempo; const int late = (int)((.004 + lo * .016 * dice.u()) * SR * (low ? .4 : 1)); const float f = e.force * (1 + lo * .22f * dice.b()); sinceHit = 0;
        if (low) { const bool first = turned; turned = false; sinceLow = 0; if (e.what != 'a' || first) step = e.what == 'b' || first ? 0 : e.what == 'f' ? c.fifth() : e.what == 't' ? c.third() : 9; bass(c.root + step, f, e.len, late); } else if (e.what >= '1' && e.what <= '4') pluck(e.what - '1', f, e.len * one, late); else strum(e.what == 'u', e.what == 'r', f, e.what == 'r' ? e.len * one : std::min((double)e.len, .42 * one), late);
        if (e.what != 'u' && e.force > .45f) lamp = lamp + 1;
    }
    /* SWING at two thirds is a true triplet */
    double when(const Ev &e, float feel) const { return e.at + (std::abs(e.at - std::floor(e.at) - .5) < .01 ? k->swing * .25 * feel : 0); }
    /* how many of the song's beats one of theirs lasts */
    static double pace(const Rhythm &r, double bpm) { double d = 1; while (bpm / d > r.home * 1.4143 && d < 8) d *= 2; while (bpm / d < r.home / 1.4143 && d > .25) d /= 2; return d; }
    double tempo = 81, was = 1; int sinceLow = 1 << 28, step = 0; bool turned = false;      /* (a new chord, wherever in the bar: the bass says its root first) */
    void key(int n, bool d)
    {
        if (n < 0 || n > 127 || down[n] == d) return; down[n] = d; nd += d ? 1 : -1; if (d) { if (nd == 1 || !playing) gather = (int)(.022 * SR); else gather = std::max(gather, (int)(.022 * SR)); har->hear(n, .8f); }
        else if (nd > 0 && sinceNew < .16 * SR && gather == 0) gather = 1; else if (nd == 0 && !k->hold && gather == 0) stop(); else if (nd == 0 && gather > 0) quick = true;
    }
    bool quick = false; double resting = 0;
    void take() { if (nd == 0) { return; } const Chord was = c; c = Chord::of(down, 128); { int one = -1, n = 0; for (int i = 0; i < 128; i++) if (down[i]) { if (one < 0 || i % 12 != one) n++; one = i % 12; } if (n == 1) { const int low = c.low; bool d[12] = {}; const unsigned m = har->finger(one); for (int i = 0; i < 12; i++) d[i] = m >> i & 1; c.set = m; c.root = one; c.low = low; c.kind = !d[(one + 7) % 12] ? 7 : d[(one + 4) % 12] ? 0 : 1; } } har->play(c.set, c.root, resting / SR); resting = 0; grip(); sinceNew = 0; name = c.root << 8 | (c.kind < 0 ? 255 : c.kind); changed = was.set != c.set; turned |= changed;
        if (!playing) { playing = true; beating = true; fresh = true; if (!rolling) { pos = 0; last = -1e-6; } else { last = ppq - .13; } } else if (changed && sinceHit < .10 * SR) { for (auto &x : s) if (x.on && x.hold < 1 << 27) x.let = .003f; strum(false, false, .85f, .19, 0); if (sinceLow < .10 * SR) { bass(c.root, .95f, 1.5, 0); turned = false; } } }
    void stop() { playing = false; beating = false; for (auto &x : s) if (x.on) x.let = std::max(x.let, .0016f); for (auto &x : l) if (x.on) x.let = std::max(x.let, .0006f); beat = 0; }
    void quiet() { std::fill(down, down + 128, false); nd = 0; gather = 0; stop(); }
    bool busy() const { if (playing || gather > 0) return true; for (auto &x : s) if (x.on) return true; for (auto &x : l) if (x.on) return true; return false; }
    template <class T> void follow(T &x) { if (!x.on || x.midi < 0) return; const float to = semis ? semis[x.midi] : 0, d = (to - x.was) * .05f; if (std::abs(d) > 1e-6f) { x.was += d; x.r *= semi(d); } }      /* (the scale has changed) */
    void hands(bool roll, double q)
    {
        for (auto &x : s) follow(x); for (auto &x : l) follow(x);
        if (!playing) resting += STEP; sinceNew = std::min(sinceNew + STEP, 1 << 28); sinceHit = std::min(sinceHit + STEP, 1 << 28); sinceLow = std::min(sinceLow + STEP, 1 << 28); const auto &r = RHYTHMS[rhythmFor(k->rhythm)]; const double d = pace(r, bpm); tempo = bpm / d; q /= d; if (d != was) { last = roll ? q - 1e-6 : last; was = d; } if (rolling != roll) { if (!roll && nd == 0 && playing) stop(); if (roll) last = q - 1e-6; else { pos = std::ceil(last - 1e-6); last = pos - 1e-6; } rolling = roll; } ppq = q;
        if (gather > 0 && (gather -= STEP) <= 0) { gather = 0; if (nd > 0) take(); if (quick) { quick = false; if (nd == 0 && !k->hold) stop(); } } if (!playing) return; if (nd == 0 && !k->hold) { stop(); return; }
        double now; if (rolling) { now = q; if (now < last - .01 || now > last + 1) last = now - 1e-6; } else { pos += STEP / SR * tempo / 60; now = pos; }
        if (now > last) { const double b = r.beats; for (int i = 0; i < r.n; i++) { const double w = when(r.e[i], r.feel); const double n0 = std::floor((last - w) / b), n1 = std::floor((now - w) / b); if (n1 > n0) hit(r.e[i]); } last = now; } beat = (float)(now - std::floor(now));
    }
    void render(float *g, float *lo)      /* STEP samples: the guitar, the bass */
    {
        for (auto &x : s) {
            if (!x.on) continue; if (x.hold <= 0 && !x.lifted && x.wait <= 0) { x.lifted = true; if (!x.ring && x.midi >= 0 && lifts++ % 3 == 0) if (const auto *t = tank->near(HAND, 0, &dice)) { auto &h = s[sn]; sn = (sn + 1) % 28; h.midi = -1; h.rd.start(*tank, t); h.r = .85 + .3 * dice.u(); h.g = t->gain * std::abs(x.g) * .16f; h.wait = 0; h.hold = 1 << 28; h.ring = true; h.lifted = true; h.out = 1; h.let = 0; h.dull = 1; h.lp.z = 0; h.on = true; } }
            const bool gone = x.lifted && x.midi >= 0; if (gone) { x.dull += (.030f - x.dull) * (float)(1 - std::exp(-STEP / (SR * (x.ring ? .060 : .016)))); x.lp.f(7000 * x.dull + 90); x.let = std::max(x.let, x.ring ? .00030f : .00052f); }
            for (int i = 0; i < STEP; i++) { if (x.wait > 0) { x.wait--; continue; } float y = x.rd.next(x.r); if (x.hold > 0) x.hold--; if (gone) y = x.lp.p(y); else x.lp.z = y; x.out -= x.out * x.let; g[i] += y * x.g * x.out; }
            if (x.rd.t == nullptr || x.out < .0005f) x.on = false;
        }
        for (auto &x : l) { if (!x.on) continue; for (int i = 0; i < STEP; i++) { if (x.wait > 0) { x.wait--; continue; } x.g *= x.fall; if (x.hold > 0) x.hold--; else x.let = std::max(x.let, .00045f); x.out -= x.out * x.let; lo[i] += x.rd.next(x.r) * x.g * x.out; } if (x.rd.t == nullptr || x.out < .0005f) x.on = false; }
    }
};
}
