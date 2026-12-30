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
/* seven notes each, one for every white key, so that every octave is the same and a key plays the note of its own name or one beside it (five notes on seven keys crept upwards) */
constexpr int NSCALE = 8;
inline const Scale SCALES[NSCALE] = { { "OFF", 0xfff, 0 }, { "HAWAII", bits({ 0, 2, 4, 5, 7, 9, 11 }), 0 }, { "HAPA HAOLE", bits({ 0, 2, 4, 5, 7, 9, 10 }), 0 }, { "LYDIAN", bits({ 0, 2, 4, 6, 7, 9, 11 }), 0 }, { "MINOR", bits({ 0, 2, 3, 5, 7, 8, 10 }), 1 }, { "DORIAN", bits({ 0, 2, 3, 5, 7, 9, 10 }), 1 }, { "HARMONIC MINOR", bits({ 0, 2, 3, 5, 7, 8, 11 }), 1 }, { "BLUES", bits({ 0, 3, 5, 6, 7, 9, 10 }), 2 } };
/* the sixties have their own: each one is the plain major of the white keys with one or two notes moved. The sixth and the dominant of the jukebox, the minor fourth chord of every slow dance, the raised fourth of the bamboo bars, the two minors of the night, the harmonic minor of the surfers */
inline const Scale SCALES60[NSCALE] = { { "OFF", 0xfff, 0 }, { "SUNSET", bits({ 0, 2, 4, 5, 7, 9, 11 }), 0 }, { "JUKEBOX", bits({ 0, 2, 4, 5, 7, 9, 10 }), 0 }, { "TEARDROP", bits({ 0, 2, 4, 5, 7, 8, 11 }), 0 }, { "TIKI BAR", bits({ 0, 2, 4, 6, 7, 9, 11 }), 0 }, { "MOONLIGHT", bits({ 0, 2, 3, 5, 7, 9, 10 }), 1 }, { "MIDNIGHT", bits({ 0, 2, 3, 5, 7, 9, 11 }), 1 }, { "SURF", bits({ 0, 1, 4, 5, 7, 8, 10 }), 3 } };      /* kind 3: stands on the third of the key (E in C), its chords are those of the minor */
struct Harmony {
    const Scale &sc(int i) const { return (sixties ? SCALES60 : SCALES)[lim(i, 0, NSCALE - 1)]; }
    bool sixties = false, grips = false; int tune = 0, tonic = -1, root = 0, octave = 0;      /* the chosen scale and its key (-1: heard from the chords), the root of the chord that is held */
    std::atomic<int> home { -1 }; bool dark = false;      /* the song's key, heard: its major root; the first chord was a minor one */
    /* The rule of CHORD RUN and INSERT COIN: every key owns one note of the SONG's scale and keeps it. A new chord only bends a note that bites, by one semitone; so a key that is let go and struck again
     * is the same note, and nothing jumps. The key begins as the white keys (C, A minor) and stays, until the chords of the left hand clearly belong to another: a white key is a white key as long as nobody plays black ones */
    struct Seen { int root = 0; unsigned triad = 0; } seen[8]; int nseen = 0;
    static float fits(int k, const Seen &c) { const unsigned m = major(k); if ((m & c.triad) == c.triad) return 1; if (m >> c.root & 1) return .6f; const int i = (c.root - k + 12) % 12; return i == 10 || i == 8 || i == 3 ? .5f : 0; }      /* (a borrowed chord: the flat seventh, sixth, third) */
    void play(unsigned set, int r, double rest)
    {
        chord = set; root = r; const bool min = (set >> ((r + 3) % 12) & 1) && !(set >> ((r + 4) % 12) & 1); const Seen c { r, set & (1u << r | 1u << ((r + (min ? 3 : 4)) % 12) | 1u << ((r + 7) % 12)) }; if (home < 0) { home = 0; dark = min; }
        if (rest > 6 && fits(home, c) < 1) nseen = 0; if (nseen > 0 && seen[0].triad == c.triad) return; for (int i = 7; i > 0; i--) seen[i] = seen[i - 1]; seen[0] = c; nseen = std::min(8, nseen + 1);
        auto sum = [&](int k) { float a = 0; for (int i = 0; i < nseen; i++) a += fits(k, seen[i]); const int f = k * 7 % 12; return a - .12f * (float)std::min(f, 12 - f); }; int best = home; float w = sum(home) + .6f; for (int k = 0; k < 12; k++) if (const float q = sum(k); q > w + .01f) { w = q; best = k; } if (best != home) { home = best; dark = min; }
    }
    /* what is missing in one or two fingers comes from the key: in C the A is A minor, B (which has no good chord of its own) the G7 it belongs to, a root from outside is major. HARMONIC MINOR brings its own E major */
    unsigned finger(int &r) const
    {
        const bool own = tune > 0 && tune < NSCALE && sc(tune).kind == 1; const int t = tonic < 0 ? std::max(0, home.load()) : own ? (tonic + 3) % 12 : sc(tune).kind == 3 ? (tonic + 8) % 12 : tonic; unsigned m = major(t); auto put = [&](int a, int b) { m &= ~(1u << ((t + a) % 12)); m |= 1u << ((t + b) % 12); }; if (tune == (sixties ? 7 : 6)) put(7, 8); if (sixties && tune == 3) put(9, 8); if (sixties && tune == 6) { put(5, 6); put(7, 8); }
        auto in = [&](int i) { return (m >> ((r + i) % 12) & 1) != 0; }; auto bit = [&](int i) { return 1u << ((r + i) % 12); }; if (!in(0) || in(4)) return bit(0) | bit(4) | bit(7); if (!in(7) && in(6)) { r = (r + (in(8) ? 8 : 5)) % 12; return bit(0) | bit(4) | bit(7) | bit(10); } return bit(0) | bit(3) | bit(7);
    }
    /* two fingers: a third, a sixth, a fifth, a fourth, a seventh; what lies too close together is no chord, then the low one speaks alone */
    unsigned pair(int low, int high, int &r) const
    {
        const int i = (high - low + 12) % 12; const unsigned both = 1u << low | 1u << high; r = low; auto third = [&](int q) { int z = q; const unsigned f = finger(z); return z != q ? 1u << ((q + 3) % 12) : f & (1u << ((q + 3) % 12) | 1u << ((q + 4) % 12)); };
        if (i == 3) { int z = low; const unsigned f = finger(z); if (z != low) { r = z; return f; } return both | 1u << ((low + 7) % 12); } if (i == 4) return both | 1u << ((low + 7) % 12); if (i == 8 || i == 9) { r = high; return both | 1u << ((high + 7) % 12); } if (i == 7 || i == 10 || i == 11) return both | third(low); if (i == 5) { r = high; return both | third(high); } return finger(r);
    }
    int key0() const { const int k = lim(tune, 0, NSCALE - 1); if (tonic >= 0) return tonic; if (home < 0) return sc(k).kind == 3 ? 4 : 0; if (sc(k).kind == 3) return (home + 4) % 12; return sc(k).kind == 1 || (sc(k).kind == 2 && dark) ? (home + 9) % 12 : home.load(); }
    bool has(int i) const { return (chord >> ((root + i) % 12) & 1) != 0; }
    static bool in(unsigned m, int t, int q) { return (m >> (((q - t) % 12 + 12) % 12) & 1) != 0; }
    static int walk(unsigned m, int t, int q, int step) { while (!in(m, t, q)) q++; while (step > 0) { do q++; while (!in(m, t, q)); step--; } while (step < 0) { do q--; while (!in(m, t, q)); step++; } return q; }
    /* how far each of the scale's notes goes for this chord. A note of the chord the scale does not have: the one beside it gives way. Nothing else moves */
    struct Bent { unsigned chord = 0, key = ~0u; signed char d[12] = {}; }; mutable Bent now;
    int bend(int q) const
    {
        if (chord == 0) return q; const int s = lim(tune, 0, NSCALE - 1), t = key0(); const unsigned id = (unsigned)((sixties ? 1 : 0) << 16 | s << 8 | t << 4 | root);
        if (now.chord != chord || now.key != id) {
            now.chord = chord; now.key = id; std::fill(now.d, now.d + 12, (signed char)0); const int kind = sc(s).kind; unsigned m = 0; for (int i = 0; i < 12; i++) if (sc(s).mask >> i & 1) m |= 1u << ((t + i) % 12); int from[12]; for (int i = 0; i < 12; i++) from[i] = i;
            auto on = [&](int i) { return (m >> ((root + i + 24) % 12) & 1) != 0; };
            auto go = [&](int i, int d) { const int a = (root + i + 24) % 12, b = (a + d + 12) % 12; if (!(m >> a & 1) || (m >> b & 1) || from[a] != a) return false; m = (m & ~(1u << a)) | 1u << b; from[b] = a; now.d[a] = (signed char)d; return true; };
            auto need = [&](int i, int first) { if (!has(i) || on(i)) return; if (!has(i - first) && go(i - first, first)) return; if (!has(i + first)) go(i + first, -first); };
            need(0, -1); if (kind != 2) { need(4, 1); need(3, -1); } need(7, has(4) ? -1 : 1); need(6, -1); need(8, 1); need(10, -1); need(11, 1);
            if (kind != 2) { if (on(3) && has(4) && !has(3)) go(3, -1); if (on(4) && has(3) && !has(4)) go(4, 1); } if (on(11) && has(10) && !has(11)) go(11, -1);
        }
        return q + now.d[((q % 12) + 12) % 12];
    }
    /* every white key as near to its own name as the scale allows */
    int white(int step) const
    {
        const auto &s = sc(tune); const int t = key0(); int best = 0; double c = 1e9; for (int k = -3; k <= 3; k++) { double d = 0; for (int i = 0; i < 7; i++) { const double e = walk(s.mask, t, 60, i + k) - walk(0xab5, 0, 60, i); d += e * e; } if (d < c - .01 || (d < c + .01 && std::abs(k) < std::abs(best))) { c = d; best = k; } } return walk(s.mask, t, 60, step + best);
    }
    /* a black key is the semitone in between, always: the blue notes, the leading tones, the ones on the way. Only where the scale has moved a white key onto it are the two the same */
    int black(int step) const { const int o = (step % 7 + 7) % 7; return lim(walk(0xab5, 0, 60, step) + (o == 2 || o == 6 ? 0 : 1), bend(white(step)), bend(white(step + 1))); }
    /* what the melody may rest on now: the white keys' notes and the chord's */
    unsigned allowed() const { if (tune <= 0 || tune >= NSCALE) return 0xfff; unsigned m = chord; const int t = key0(); for (int i = 0; i < 12; i++) if (sc(tune).mask >> i & 1) m |= 1u << ((bend(60 + t + i) + 120) % 12); return m; }
    int fit(int n) const
    {
        n += 12 * octave; if (tune <= 0 || tune >= NSCALE) return lim(n, 0, 127); static const int W[12] = { 0, 0, 1, 1, 2, 3, 3, 4, 4, 5, 5, 6 }; static const bool B[12] = { false, true, false, true, false, false, true, false, true, false, true, false };
        const int step = 7 * (n / 12 - 5) + W[n % 12]; int q = B[n % 12] ? black(step) : bend(white(step)); for (int w = white(step); w > 96; w -= 12) q -= 12; for (int w = white(step); w < 29; w += 12) q += 12; return q;
    }
    unsigned chord = 0; float hist[12] = {}; int key = -1; unsigned scale = 0xfff;
    static unsigned major(int k) { unsigned m = 0; for (int i : { 0, 2, 4, 5, 7, 9, 11 }) m |= 1u << ((k + i) % 12); return m; }
    void hear(int note, float w)
    {
        for (auto &h : hist) h *= .965f; hist[note % 12] += w; float best = -1; int b = 0; for (int k = 0; k < 12; k++) { const unsigned m = major(k); float s = .30f * hist[k] + .14f * hist[(k + 7) % 12]; for (int i = 0; i < 12; i++) if (m >> i & 1) s += hist[i]; if (k == key) s *= 1.04f; if (s > best) { best = s; b = k; } } key = b; scale = major(b);
    }
    void forget() { chord = 0; home = -1; dark = false; nseen = 0; now = {}; key = -1; scale = 0xfff; std::fill(hist, hist + 12, 0.f); }
    /* the k-th voice under a note: from the chord, without one from the key */
    /* The strings under the melody, as one straight bar gives them. Two: the sixth, the sound of the islands, where the chord has it, else the third. Three: the chord. A note of the scale that is not in the chord keeps the
     * grip and takes what the scale has there; a note between the frets takes the whole grip with it, parallel */
    /* the chord as it lies under one bar in C6: with its sixth (a minor one with its seventh), close */
    unsigned own() const { if (tune <= 0 || tune >= NSCALE) return major(std::max(0, home.load())); unsigned m = 0; const int t = key0(); for (int i = 0; i < 12; i++) if (sc(tune).mask >> i & 1) m |= 1u << ((t + i) % 12); return m; }
    unsigned six() const { unsigned m = chord; if (m == 0 || has(10) || has(11)) return m; if (!has(3) || has(4)) return m | 1u << ((root + 9) % 12); const unsigned a = own(); for (int i : { 10, 9 }) if (a >> ((root + i) % 12) & 1) return m | 1u << ((root + i) % 12); return m; }
    /* the grip that leads on: what the scale has beside the chord, on its fifth. Over C it is D F G B; so a melody in steps goes home, away, home, away, and every note of it carries a full, sweet grip */
    unsigned away() const { unsigned m = (tune > 0 ? allowed() : own()) & ~six(); for (int i : { 7, 6, 8 }) if (has(i)) return m | 1u << ((root + i) % 12); return m; }
    static int close(unsigned m, int n, int k, int gap) { int c = 0, last = n; for (int q = n - gap; q >= n - 14; q--) if ((m >> ((q + 120) % 12) & 1) && last - q >= gap) { last = q; if (++c == k) return q; } return -1; }
    unsigned guess(int n) const
    {
        const unsigned a = own(); const int t = std::max(0, home.load()), q = ((n % 12) + 12) % 12; const int k0 = tonic >= 0 && tune <= 0 ? tonic : t; unsigned best = 0; float w = -1;
        for (int c = 0; c < 12; c++) for (int third : { 4, 3 }) { const unsigned m = 1u << c | 1u << ((c + third) % 12) | 1u << ((c + 7) % 12); if ((a & m) != m || !(m >> q & 1)) continue; float s = 0; for (int i = 0; i < 12; i++) if (m >> i & 1) s += hist[i]; const int f = (c - k0 + 12) % 12; s += f == 0 ? .5f : f == 9 ? .3f : f == 7 || f == 5 ? .2f : 0.f; if (s > w) { w = s; best = m; } }
        return best;
    }
    int under(int n, int k, int strings) const
    {
        if (grips && chord == 0 && strings > 2) {
            /* nobody holds a chord: the triad of the key that goes with the last few notes; with four strings home and the fourth carry their sixth, that is the sound of this tuning */
            unsigned m = guess(n); if (m == 0) { const unsigned a = own(); for (int d : { 1, -1 }) if (a >> ((n + d + 120) % 12) & 1) { const int u = under(n + d, k, strings); return u > 0 ? u - d : -1; } return -1; }
            const int t = tonic >= 0 && (tune <= 0 || sc(tune).kind == 0) ? tonic : std::max(0, home.load()); if (strings > 3) for (int c : { t, (t + 5) % 12 }) if (m == (1u << c | 1u << ((c + 4) % 12) | 1u << ((c + 7) % 12)) && (own() >> ((c + 9) % 12) & 1)) return close(m | 1u << ((c + 9) % 12), n, k, 2); return close(m, n, k, 3);
        }
        if (grips && chord == 0 && strings == 2) { const unsigned a = own(); if (a >> ((n + 120) % 12) & 1) for (int d : { 3, 4 }) if (a >> ((n - d + 120) % 12) & 1) return n - d; return -1; }
        if (grips && chord != 0) {
            auto on = [](unsigned m, int q) { return (m >> ((q + 120) % 12) & 1) != 0; }; const unsigned m = six(), a = (tune > 0 ? allowed() : own()) | m;
            if (strings == 2) { if (on(a, n)) { for (int d : { 3, 4, 5 }) if (on(m, n - d)) return n - d; for (int d : { 3, 4 }) if (on(a, n - d)) return n - d; return -1; } }      /* (two strings: thirds) */
            else if (strings == 3 && on(m, n) && close(chord, n, 2, 3) > 0) return close(chord, n, k, 3);      /* (three: the plain chord, as the left hand holds it) */
            else if (on(m, n)) return close(m, n, k, 2);
            else if (on(a, n)) { const unsigned w = away(); const int gap = close(w, n, strings - 1, 3) > 0 ? 3 : 2; return close(w, n, k, gap); }
            for (int d : { 1, -1, 2, -2 }) if (on(a, n + d)) { const int u = under(n + d, k, strings); return u > 0 ? u - d : -1; } return -1;      /* (a note between the frets, to be pushed on: the whole grip lies there) */
        }
        if (chord == 0 && tune <= 0) { if (key < 0) return -1; int seen = 0; for (float h : hist) seen += h > .25f; if (seen < 4) return -1;      /* (too little heard to know the key: one string alone) */ for (int m : { k == 1 && strings > 2 ? n - 3 : n - 8, k == 1 && strings > 2 ? n - 4 : n - 9 }) if (scale >> ((m + 120) % 12) & 1) return m; return -1; }
        auto has = [](unsigned m, int q) { return (m >> ((q + 120) % 12) & 1) != 0; }; const unsigned a = tune > 0 ? allowed() : major(std::max(0, home.load())) | chord;
        if (chord != 0 && has(chord, n)) { if (strings == 2) { for (int d : { 8, 9, 4, 3, 5, 7, 10, 12 }) if (has(chord, n - d)) return n - d; return -1; } int c = 0; for (int m = n - 3; m >= n - 14; m--) if (has(chord, m)) { if (++c == k) return m; m -= 2; } return -1; }
        if (has(a, n)) { const int six = chord != 0 && has(chord, n - 8) && has(a, n - 8) ? 8 : has(a, n - 9) ? 9 : 8; if (strings == 2 || k == 2) return has(a, n - six) ? n - six : -1; for (int d : { 5, 4, 3 }) if (has(a, n - d) && six - d >= 3) return n - d; return -1; }
        for (int d : { 1, -1, 2, -2 }) if (chord != 0 ? has(chord, n + d) : has(a, n + d)) { const int u = under(n + d, k, strings); return u > 0 ? u - d : -1; } return -1;
    }
};
struct Knobs { float slide = .46f, glide = .3f, vib = .55f, sustain = .66f, guitar = .62f, bass = .7f, swing = .55f, loose = .42f, dirt = .74f, tremolo = .18f, spring = .33f, room = .27f, tone = .8f; bool bar = false, magnet = true, solo = false, hold = false, mpe = false, spread = false; bool sixties = false, autos = false;      /* sixties: the sound; autos: KEYS, the 60s way of playing. Without it the right hand plays exactly as on DIRTY */ int strings = 2, rhythm = 0, split = 60; };      /* sixties: the clean steel of the drive-ins, played with a heavy bar */
struct Shown { std::atomic<float> loud { 0 }, fret { -1 }; };
constexpr int OPEN[6] = { 48, 52, 55, 57, 60, 64 };      /* C6, as they tuned them; for the picture */
/* the way of a heavy bar over time: gentle start, one pace, gentle end (seventeen slides measured) */
inline double weigh(double u) { constexpr double r = .24; u = lim(u, 0., 1.); const double v = 1 / (1 - r); auto in = [&](double x) { return v * (x / 2 - r / (2 * PI) * std::sin(PI * x / r)); }; return u < r ? in(u) : u > 1 - r ? 1 - in(1 - u) : v * (u - r / 2); }
struct Steel {
    static constexpr int NV = 12;
    struct Voice {
        Reader rd; bool on = false, held = false, foot = false; int oct = 0; int key = -1, ch = 1, lead = -1, under = 0, str = 0, stroke = -1; int midi = 60; double tuned = 0, re = 0; double base = 0, from = 0, to = 0, at = 0, len = 0, now = 0, r0 = 1; float env = 0, vel = 1, out = 1, let = 0, loud = 0; int wait = 0, age = 0, moved = 1 << 28; float top = 0, hit = 0, in = 1, rise = 1; double speed = 0, v0 = 0; bool flow = false; float swell = 0, dark = 9000, open = 9000, sharp = 0; bool late = false; int gone = 1 << 28; LP1 lift, soft; float pan = 0;
    } v[NV];
    const Tank *tank = nullptr; const Knobs *k = nullptr; Harmony *har = nullptr; const float *semis = nullptr; Rng dice; Shown shown[6]; std::atomic<float> barAt { 7 };
    const Tone *used[3] = {}; struct Held { int key = 0, ch = 1; }; Held held[32]; int nh = 0; int since = 1 << 28, still = 0, stamp = 0; bool foot = false;
    float wheel = 0, press = 0, bend = 0, bendTo = 0, chBend[17] = {}, chNow[17] = {}; double ph = 0, rate = 5.4, walk = 0, walkTo = 0; float roll = 0, vibNow = 0; double ref = 0, raw = 0, off = 0, speed = 0, pull = 0; bool wheeled = false; Biq scr[2]; float rub = 0; double lastBar = 0;
    void prepare(const Tank *t, const Knobs *q, Harmony *h) { tank = t; k = q; har = h; for (auto &x : v) x.on = false; nh = 0; barAt = 7; for (auto &x : shown) { x.loud = 0; x.fret = -1; } since = 1 << 28; count = std::max(1, k->strings); first = lastTop = top = -1; fingers = 0; idle = 1 << 28; opened = true; foot = false; wheel = press = bend = bendTo = roll = vibNow = rub = 0; raw = off = speed = pull = ref = 0; std::fill(chBend, chBend + 17, 0.f); std::fill(chNow, chNow + 17, 0.f); scr[0].set(Biq::HIGH, 900, .7); scr[1].set(Biq::LOW, 2600, .7); for (auto &s : scr) s.clear(); }
    double tune(int n, int oct) const { return semis != nullptr ? (double)semis[(n - 12 * oct) & 127] : 0.; }
    double tune(int n) const { return tune(n, har->octave); }      /* (the tuning is that of the key; OCTAVE moves the sound by true octaves) */
    double pitchOf(int n) const { return n + tune(n); }
    Voice &fresh() { Voice *b = &v[0]; float s = 1e9f; for (auto &x : v) { const float q = !x.on ? -1.f : (x.held || x.foot ? 10.f : 0.f) + x.loud * 5 + 1.f / (1 + (float)x.age); if (q < s) { s = q; b = &x; } } return *b; }
    /* where the bar would lie for this note, near to where it is */
    /* the scale may change while a string sounds: how far this one has to follow */
    double lag(const Voice &x) const { return tune(x.midi, x.oct) - x.tuned; }
    void tunedTo(Voice &x, int midi) { x.midi = midi; x.oct = har->octave; x.tuned = pitchOf(midi) - midi; x.re = 0; }
    int stringFor(double n) const { int b = 5; double s = 1e9; for (int i = 0; i < 6; i++) { const double f = n - OPEN[i]; if (f < 1 || f > 24) continue; double c = .7 * std::abs(f - barAt) + (5 - i) * .8 + (f > 12 ? (f - 12) * 1.1 : 0); for (auto &x : v) if (x.on && x.held && x.str == i) c += 9; if (c < s) { s = c; b = i; } } return b; }
    void pick(int key, float vel, int ch, int lead, int under, double note, int wait, double scoop, int midi)
    {
        for (auto &x : v) if (x.on && x.key == key && x.lead == lead && lead < 0 && x.ch == ch) { x.held = x.foot = false; x.let = std::max(x.let, .0010f); }
        auto &x = fresh(); const int me = (int)(&x - v); for (auto &y : v) if (y.lead == me) y.lead = -2; const int kd = k->sixties ? ROD : STEEL; const auto *t = k->loose > .02f && !k->sixties ? tank->some(kd, note, dice, used, 3) : tank->near(kd, note); if (t == nullptr) return; used[2] = used[1]; used[1] = used[0]; used[0] = t; const float h = k->loose;
        x.rd.start(*tank, t); tunedTo(x, midi); x.on = x.held = true; x.foot = false; x.key = key; x.ch = ch; x.lead = lead; x.under = under; x.stroke = -1; x.base = note; x.from = note - scoop; x.to = note; x.at = (k->autos ? std::abs(scoop) : scoop) > .9 ? k->autos ? -(.03 + .04 * dice.u()) : -(.025 + .05 * dice.u()) : -.012; x.len = (k->autos ? std::abs(scoop) : scoop) > .9 ? k->autos ? count > 2 ? .09 + .055 * std::abs(scoop) : .07 + .02 * std::abs(scoop) : (.12 + .06 * scoop) * (.75 + .6 * k->slide) : .05; x.now = x.from; x.r0 = semi(x.now - t->note); x.env = 1; x.vel = (.30f + .70f * std::pow(vel, 1.25f)) * (1 + .13f * h * dice.b()); x.out = 1; x.let = 0; x.loud = 0; x.top = 0; x.hit = x.vel; x.speed = x.v0 = 0; x.flow = false; x.swell = 0; x.late = false; x.dark = x.open = 1500 + 9500 * vel; x.sharp = k->sixties ? .05f * vel : 0.f; x.in = 0; x.rise = 1.f / (float)(SR * (k->sixties ? .005 : .006 + .034 * (1 - vel)));      /* (a thumb pick rolls over the string, it does not hit it) */ x.wait = wait; x.age = 0; x.moved = 1 << 28; x.lift = {}; x.lift.f(1500); x.soft = {}; x.soft.f((1500 + 9500 * vel) * (1 + .45f * h * dice.b()));      /* (nearer to the bridge, nearer to the neck: no finger lands twice on the same spot) */ x.str = stringFor(note); x.pan = k->spread && k->mpe ? lim(((float)(key % 7) - 3) / 3.f, -1.f, 1.f) * .5f : 0.f;
    }
    void glideTo(Voice &x, int key, double note, int midi) { slid = true; x.now += x.re; tunedTo(x, midi); const double d = std::abs(note - x.now); x.key = key; x.from = x.now; x.to = note; x.base = note; x.at = 0; x.len = k->autos ? std::min((count > 2 ? 2. : 1.) * (.050 + .015 * d + .024 * std::max(0., d - 4)) * std::pow(4., (double)k->glide - .68), std::max(.05, .45 * lastGap / SR)) : std::min(.04 * std::pow(20., (double)k->glide) * (.35 + .65 * std::sqrt(lim(d, .5, 7.) / 2)), std::max(.05, .7 * lastGap / SR)); x.moved = 0; x.flow = false; still = 0; }
    /* fast keys: the bar does not stop on every one of them, it is on its way and keeps its pace; each key only moves the end of the way. One pick at the start, one long slide */
    void flowTo(Voice &x, int key, double note, int midi, double secs) { glideTo(x, key, note, midi); x.flow = true; x.len = secs; const double d = note - x.from, most = 2.6 * std::abs(d) / secs; x.v0 = x.speed * d > 0 ? lim(x.speed, -most, most) : lim(x.speed, -.5 * most, .5 * most); }
    bool running = false;
    /* a player's right hand never rests for long: while the bar slides, the string is struck again. A string that still rings gets a mere brush that melts into it, one that has faded (or a hard key) a real pick. So a bound melody stays as loud and as clear as it began */
    void again(int b, int n, float vel, int ch, double note, int midi)
    {
        slid = true; const Voice was = v[b]; const float want = .30f + .70f * std::pow(vel, 1.25f), left = was.loud / std::max(1e-6f, was.top * want / was.hit), secs = (float)(was.age / SR); const float gone = lim(std::max(-20 * std::log10(std::max(left, 1e-4f)) / 6, (secs - .3f) * .8f), 0.f, 1.f) * lim((float)(lastGap / SR - .16) / .24f, .1f, 1.f);
        v[b].held = false; v[b].let = .0011f + .0008f * gone; for (auto &x : v) if (x.on && x.lead == b) { if (x.held) { x.held = false; x.let = v[b].let; } x.lead = -2; }
        pick(n, vel, ch, -1, 0, note, 0, note - was.now, midi); const int me = voiceOf(n, ch); if (me < 0) return; if (count > 1) harmonise(me, false); glideTo(v[b], v[b].key, note, midi); const double len = v[b].len; v[b].key = -1;
        for (int i = 0; i < NV; i++) { auto &x = v[i]; if (!x.on || !x.held || (i != me && x.lead != me)) continue; x.at = 0; x.len = len; x.in = 0; x.rise = std::min(x.rise, 1.f / (float)(SR * (.006 + .030 * (1 - gone)))); x.env = .86f + .14f * gone; if (i == me && note - OPEN[was.str] >= 1 && note - OPEN[was.str] <= 24) x.str = was.str; }
    }
    int voiceOf(int key, int ch) const { for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == -1 && v[i].key == key && v[i].ch == ch) return i; return -1; }
    /* KEYS (60s): what is played is what sounds, one key one string, two keys two, three keys a chord. Nothing is ever added (it was tried three times: by itself, under a held note, on the mod wheel; nobody can play with that).
     * What the bar does: fingers that come down together are one stroke. A stroke of two or more slides in as a whole, from below after something lower, from above after something higher; played bound, the whole grip moves to the new one */
    int count = 2, idle = 1 << 28; bool opened = true, pending = false; int stroke = 0, fingers = 0, first = -1, strokeGap = 1 << 28, lastTop = -1, top = -1; double way = 0; bool slid = false;
    int decide() { opened = idle > .75 * SR; return k->autos ? 1 : k->strings; }
    /* one more finger of the same stroke */
    void finger(int n, float vel, int ch, double note, int m)
    {
        fingers++; auto mine = [&](const Voice &x) { return x.on && x.lead == -1 && x.stroke == stroke; }; auto &a = v[first]; const double heavy = 2 * std::pow(4., (double)k->glide - .68); auto added = [&] { const int i = voiceOf(n, ch); if (i >= 0) v[i].stroke = stroke; return i; };
        if (slid) {      /* the bar is on its way: this one takes the string that lies nearest, all of them leave now and arrive together */
            const double d = a.to - a.now, len = std::min((.050 + .015 * std::abs(d)) * heavy, std::max(.06, .45 * strokeGap / SR)); int b = -1; double s = 1e9; for (int i = 0; i < NV; i++) { auto &x = v[i]; if (!x.on || x.lead != -1 || x.stroke == stroke || (!x.held && x.gone > .06 * SR)) continue; const double q = note - x.now, c = std::abs(q) + (q * d < 0 ? 3 : 0); if (std::abs(q) < 5.5 && c < s) { s = c; b = i; } }
            for (auto &x : v) if (mine(x)) { x.from = x.now; x.at = 0; x.len = len; x.flow = false; }
            if (b >= 0 && v[b].loud > .33f * v[b].top) { auto &x = v[b]; x.held = true; x.foot = false; x.let = 0; glideTo(x, n, note, m); x.len = len; x.stroke = stroke; return; }
            const double from = b >= 0 ? note - v[b].now : lim(d, -4., 4.); if (b >= 0) { v[b].held = false; v[b].let = .0011f; v[b].key = -1; } pick(n, vel * .85f, ch, -1, 0, note, 0, from, m); if (const int i = added(); i >= 0) { v[i].at = 0; v[i].len = len; v[i].rise = 1.f / (float)(SR * .015); } return;
        }
        if (fingers == 2) { way = k->slide > .001f && strokeGap > .22 * SR ? !opened && lastTop >= 0 && std::max(m, a.midi) < lastTop ? -2 : 2 : 0; if (way != 0) { a.from = a.now = a.to - way; a.at = -.02; a.len = .10 * heavy; a.flow = false; } }
        pick(n, vel * .92f, ch, -1, 0, note, 0, way, m); if (const int i = added(); i >= 0 && way != 0) { v[i].at = a.at; v[i].len = a.len; v[i].from = v[i].now = v[i].to + a.now - a.to; }
    }
    void harmonise(int me, bool slide)      /* the strings under the melody */
    {
        auto &l = v[me]; const int n = l.key, top = l.midi;
        if (k->autos && slide) {
            /* one bar, one breath: every string goes to its own place in the new grip (a fret more or less than its neighbour, as a bar held aslant does), all leave together and all arrive together. None is lost on the way, and one that was missing joins in under way */
            const bool way = l.at < l.len; for (auto &x : v) if (x.on && x.held && x.lead == me && x.under >= count) { x.held = false; x.let = .00012f; x.lead = -2; }
            for (int u = 1; u < count; u++) {
                const int h = har->under(top, u, count); int is = -1; for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == me && v[i].under == u) is = i;
                if (h < 24) { if (is >= 0) { v[is].held = false; v[is].let = .00016f; v[is].lead = -2; } continue; } const double p = pitchOf(h);
                if (is < 0) { pick(n, std::pow(std::max(0.f, (l.vel - .30f) / .70f), .8f) * .6f, l.ch, me, u, p, 0, way ? l.to - l.now : 0, h); for (auto &x : v) if (x.on && x.lead == me && x.under == u && x.age == 0) { x.rise = 1.f / (float)(SR * .06); x.env = l.env; if (way) { x.at = l.at; x.len = l.len; } } continue; }
                auto &x = v[is]; x.key = n; if (std::abs(x.to - p) < .01) continue; if (way && l.flow) flowTo(x, n, p, h, l.len); else { const double own = std::min(.05 + .015 * std::abs(p - x.now), .12); glideTo(x, n, p, h); x.len = way ? l.len : x.age < SR * .09 ? .02 : own;      /* (both hands at once: the chord is known a moment later, the grip was never heard) */
                    x.at = way ? l.at : 0; }
            }
            return;
        }
        /* fingers: mostly the melody's string speaks first, often the thumb is there before it with the low one, now and then all together; never quite the same twice */
        const bool rake = k->autos && count > 2; const double drag = .0035 + .002 * (1 - (double)l.vel);      /* (a full grip: the thumb rakes it, from the lowest string to the melody) */
        const float lo = std::min(1.f, k->loose * 1.6f), w = dice.u(); const int way = rake ? 1 : slide || w > .62f * lo ? 0 : w < .40f * lo ? 1 : 2; if (way == 1 && l.age == 0 && (rake || !k->autos)) l.wait = (int)(SR * (rake ? drag * (count - 1) : .011 + .010 * dice.u())); auto after = [&](int u) { return rake ? (count - 1 - u) * drag * (1 + .2 * dice.b()) : way == 0 ? .034 * u * (1 + .45 * lo * dice.b()) : way == 1 ? (count - 1 - u) * (.005 + .004 * dice.u()) : .004 + .004 * dice.u(); };
        for (int u = 1; u < count; u++) {
            const int h = har->under(top, u, count); int is = -1; for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == me && v[i].under == u) is = i;
            if (h < 24) { if (is >= 0) { v[is].held = false; v[is].let = .0006f; } continue; } const double p = pitchOf(h); if (is >= 0) { if (slide && std::abs(v[is].to - p) > .01) { if (l.flow) flowTo(v[is], n, p, h, l.len); else { glideTo(v[is], n, p, h); v[is].len = l.len; v[is].at = l.at; } } v[is].key = n; } else if (!slide) pick(n, std::pow(std::max(0.f, (l.vel - .30f) / .70f), .8f) * (way == 1 ? .90f : .82f), l.ch, me, u, p, (int)(after(u) * SR), l.to - l.from, h);
            if (k->autos && !slide && l.age == 0) for (auto &x : v) if (x.on && x.lead == me && x.under == u && x.age == 0) { x.at = l.at + (double)(x.wait - l.wait) / SR; x.len = l.len; } }      /* (one bar: all strings stand on it, all are pushed at the same moment) */
    }
    /* the foot on the volume pedal: a breath more under a bound note, never enough to hold it level (that was an organ, not a string) */
    void lift(int me) { if (!k->autos) return; for (int i = 0; i < NV; i++) if (auto &x = v[i]; x.on && x.held && (i == me || x.lead == me) && x.age > 0 && x.loud > 1e-5f) { const float now = 20 * std::log10(std::max(1e-4f, x.loud / std::max(1e-6f, x.top))), room = 3 - 20 * std::log10(std::max(.01f, x.env)); x.swell = lim(.35f * (-3.f - now), 0.f, lim(room, 0.f, 2.5f)); } }
    void unharmonise() { for (auto &x : v) if (x.on && x.lead >= 0) { if (x.age == 0) x.on = false; else { x.held = false; x.let = .0012f; } } }
    void on(int n, float vel, int ch)
    {
        const int gap = since; prior = lastGap; lastGap = gap; since = 0; still = 0; stamp++; const int m = har->fit(n); har->hear(m, 1.f); for (int i = 0; i < nh; i++) if (held[i].key == n && held[i].ch == ch) { for (int j = i; j + 1 < nh; j++) held[j] = held[j + 1]; nh--; break; } if (nh < 32) held[nh++] = { n, ch };       /* (struck twice without letting go: it is held once) */
        bool any = false; for (auto &x : v) any |= x.on && x.held && x.lead == -1; if (!k->bar || !any || gap < 2400) { ref = wheel; raw = off = 0; wheeled = false; }
        const double note = pitchOf(m); if (gap >= 2400 || !any) count = decide();
        const bool keys = k->autos && !(k->mpe && ch > 1); if (keys && gap < 2400 && first >= 0 && v[first].on && v[first].stroke == stroke) {      /* a neighbour a breath later is a grace note, the bar runs on; everything else is one more finger */
            int old = 0; for (auto &x : v) old += x.on && x.held && x.lead == -1 && x.stroke != stroke; if (!(fingers == 1 && old == 0 && gap > .012 * SR && std::abs(v[first].to - note) < (running && prior < 2400 ? 4.5 : 2.5))) { running = false; finger(n, vel, ch, note, m); top = std::max(top, m); return; }
        }
        struct Stroke { Steel &s; int n, ch; ~Stroke() { s.first = s.voiceOf(n, ch); if (s.first >= 0) s.v[s.first].stroke = s.stroke; } } after { *this, n, ch }; stroke++; fingers = 1; strokeGap = gap; lastTop = top; top = m; slid = false;
        /* how fast do the keys come? Under a fifth of a second from one to the next it is a run: whether they overlap or are let go a moment too early. Almost at once is a chord, except for neighbours, one after the other */
        if (!(k->mpe && ch > 1) && !foot && gap < .19 * SR) {
            int b = -1; double s = 1e9; for (int i = 0; i < NV; i++) { const auto &x = v[i]; if (!x.on || x.lead != -1 || (!x.held && x.gone > (k->autos ? .035 : .10) * SR)) continue; const double d = std::abs(x.to - note) + (x.held ? 0 : .5); if (d < s) { s = d; b = i; } } const double step = b >= 0 ? std::abs(v[b].to - note) : 99;
            if (b >= 0 && step > .01 && (gap >= 2400 || (gap > .012 * SR && step < (running ? 4.5 : 2.5)))) {
                const bool first = !running; running = true; auto &x = v[b]; if (k->bar) { ref = wheel; x.now += off; off = raw = 0; } for (int i = 0; i < NV; i++) if (v[i].on && !v[i].held && (i == b || (v[i].lead == b && v[i].gone < (k->autos ? .035 : .10) * SR))) { v[i].held = true; v[i].let = 0; }
                x.wait = 0; const double secs = k->autos && first ? gap < .13 * SR ? (double)gap / SR : .09 : lim(1.7 * gap / SR, .09, .30) * lim(k->glide / .5, .35, 1.); if (x.age < 1.1 * SR) { flowTo(x, n, note, m, secs); lift(b); harmonise(b, true); return; }
                /* a long run: now and then the string is struck afresh under way, so softly that only its strength comes back */
                const double sp = x.speed; again(b, n, vel, ch, note, m); const int me = voiceOf(n, ch); for (int i = 0; i < NV; i++) if (auto &y = v[i]; y.on && (i == b || i == me || (me >= 0 && y.held && y.lead == me))) { y.wait = 0; y.speed = sp; flowTo(y, y.key, y.to, y.midi, secs); } return;
            }
        }
        running = false;
        if (any && gap >= 2400 && !(k->mpe && ch > 1)) {      /* held, and another comes: the bar moves */
            int b = -1; double s = 1e9; for (int i = 0; i < NV; i++) { auto &x = v[i]; if (!x.on || !x.held || x.lead != -1) continue; if (x.moved < 2400) continue; const double d = std::abs(x.to - note); if (d < s) { s = d; b = i; } }
            if (b >= 0) { v[b].from = v[b].now; v[b].now = v[b].now; if (k->bar) { ref = wheel; v[b].now += off; off = raw = 0; } if (k->autos ? v[b].loud < .33f * v[b].top : v[b].age > SR * .12) { again(b, n, vel, ch, note, m); return; } glideTo(v[b], n, note, m); lift(b); harmonise(b, true); return; }      /* (a grace note: too quick for the right hand) */
        }
        const bool together = any && gap < 2400; if (together) unharmonise(); const double calm = lim((gap / SR - .18) / .5, 0., 1.);
        /* the start of a phrase: the bar lies one fret too low (now and then two), rests there for a moment and is pushed up. In the middle of a run it goes straight to its place */
        const double scoop = k->autos ? together ? lastScoop : lastScoop = k->slide > .001f && count > 2 && gap > .22 * SR ? !opened && lastTop >= 0 && m < lastTop ? -2 : 2 : opened && dice.u() < .43 * k->slide ? 1 : 0 : k->slide <= .001f ? 0 : together ? lastScoop : lastScoop = dice.u() < k->slide * 1.6 * calm * (.3 + .7 * calm) ? (dice.u() < .10 + .5 * lim(k->slide - .5, 0., 1.) ? 2 : 1) : .10 * dice.u() * k->slide; pick(n, vel, ch, -1, 0, note, 0, scoop, m);
        if (!together && count > 1 && !(k->mpe && ch > 1)) { const int me = voiceOf(n, ch); if (me >= 0) harmonise(me, false); }
    }
    double lastScoop = 0; int lastGap = 1 << 28, prior = 1 << 28;
    void release(Voice &x) { if (foot) { x.held = false; x.foot = true; } else { x.held = false; x.let = .00036f; x.gone = 0; } }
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
    /* (a note keeps the octave it was struck in: HIGH waits for the next one) */
    void chordChanged() { const int own = har->octave; for (int i = 0; i < NV; i++) if (v[i].on && v[i].held && v[i].lead == -1) { har->octave = v[i].oct; if (const int m = har->fit(v[i].key); har->tune > 0 && m != v[i].midi) { const bool young = v[i].age < SR * .09; glideTo(v[i], v[i].key, pitchOf(m), m); if (young) v[i].len = .03; }      /* (a held note that bites goes along, so the key and what is heard stay one) */ bool has = false; for (auto &x : v) has |= x.on && x.held && x.lead == i; if (has) harmonise(i, true); else if (count > 1 && v[i].age < SR * .09 && !(k->mpe && v[i].ch > 1) && single()) harmonise(i, false); }      /* (both hands at once: the chord is known a moment later) */ har->octave = own; }
    bool busy() const { for (auto &x : v) if (x.on) return true; return false; }
    void hands()      /* every STEP samples */
    {
        idle = nh > 0 ? 0 : std::min(idle + STEP, 1 << 28);
        const double dt = STEP / SR; since = std::min(since + STEP, 1 << 28); still = std::min(still + STEP, 1 << 28); bend += (bendTo - bend) * .12f; for (int i = 0; i < 17; i++) chNow[i] += (chBend[i] - chNow[i]) * .2f;
        /* the wheel as the bar */
        double lead = 60; for (auto &x : v) if (x.on && x.held && x.lead == -1) lead = x.to; const double was = raw; if (k->bar) raw += ((wheel - ref) * 12 - raw) * (1 - std::exp(-dt / .022)); else raw += (0 - raw) * .02; const double sp = std::abs(raw - was) / dt; speed += (sp - speed) * (1 - std::exp(-dt / .045)); if (k->bar && std::abs(wheel - ref) > .012) wheeled = true;
        double want = 0, snap = 0; if (k->bar && k->magnet && wheeled) { const double p = lead + raw; double b = 1e9; for (int n = (int)std::floor(p) - 2; n <= (int)std::ceil(p) + 2; n++) if ((har->tune > 0 ? har->allowed() : har->chord | har->scale) >> ((n + 120) % 12) & 1) { const double q = pitchOf(lim(n, 0, 127)) - p; if (std::abs(q) < std::abs(b)) b = q; } snap = b; want = lim(1.15 - speed / 5., 0., 1.); } pull += (want - pull) * (1 - std::exp(-dt / .09)); off = raw + snap * pull;
        /* the roll of the bar: it stands first, then it sways; no swing is like the other */
        if (dice.u() < dt * 3) { walkTo = dice.b() * .025; rate = (k->sixties ? 5.45 : 5.28) + .25 * dice.b(); } walk += (walkTo - walk) * dt * 4; ph += 2 * PI * rate * dt; if (ph > 2 * PI) ph -= 2 * PI; const float t = (float)(still / SR), g = lim((t - .30f) / .60f, 0.f, 1.f), own = (k->sixties ? .34f : .48f) * k->vib * std::pow(g, 1.2f) * (k->bar && wheeled ? 0.f : 1.f), arm = std::max(k->bar ? 0.f : wheel, press) * .85f, to = std::max(own, arm); roll += (to - roll) * (float)(1 - std::exp(-dt / (to > roll ? .07 : .10))); vibNow = roll * (float)std::sin(ph);
        const double hand = off + vibNow + walk + 2 * bend; double top = -1; float most = 0; float moving = 0;
        for (auto &x : v) {
            if (!x.on) continue; if (x.wait > 0) continue; x.at += dt; x.sharp *= .9955f; x.re += (lag(x) - x.re) * .05; const double u = x.len > 0 ? x.at / x.len : 1; const double b4 = x.now; if (x.at >= x.len) x.now = x.to; else if (x.flow) { const double w = lim(u, 0., 1.), w2 = w * w, w3 = w2 * w; x.now = x.from + (x.to - x.from) * (3 * w2 - 2 * w3) + x.v0 * x.len * (w3 - 2 * w2 + w); } else x.now = x.from + (x.to - x.from) * (k->autos ? weigh(u) : ease(u)); x.speed += ((x.now - b4) / dt - x.speed) * .25; if (!x.held) x.gone = std::min(x.gone + STEP, 1 << 28); moving = std::max(moving, (float)(std::abs(x.now - b4) / dt) * x.loud); x.age += STEP; x.moved = std::min(x.moved + STEP, 1 << 28);
            if (x.swell > 0) { const float q = std::min(x.swell, .03f); x.swell -= q; x.env *= std::pow(10.f, q / 20); }
            if (k->sixties) {      /* the recordings die as strings do; where one ends and goes round, the fall goes on. The strings under the melody are gone a little sooner: the grip blooms, the tune stays */
                const bool round = x.rd.t != nullptr && x.rd.t->round > 0 && x.rd.p >= x.rd.t->len - x.rd.t->round; x.late |= round; x.env *= (float)std::pow(10., -((x.late ? 5.5 : 0.) + (x.lead != -1 ? 2.2 : 0.)) * dt / 20); const float open = x.held ? x.late ? 1500.f : x.open : 500.f; if (std::abs(open - x.dark) > 5) { x.dark += (open - x.dark) * (float)(1 - std::exp(-dt / (!x.held ? .035 : x.late ? 1.4 : .008))); x.soft.f(std::max(x.dark, x.held ? (float)(2.2 * 440 * semi(x.now - 69)) : 0.f)); } }
            x.env *= (float)std::pow(10., -9 * std::pow(.07, (double)k->sustain) * dt / 20); if (x.age > SR * 40) x.env *= .999f; if (x.loud > most && x.lead == -1) { most = x.loud; top = x.now + hand - OPEN[x.str]; } }
        moving += (float)(std::abs(raw - was) / dt) * most; rub += (std::min(1.f, moving / 40) - rub) * .08f; if (top > 0) barAt = (float)lim(top, .3, 25.);
        for (int s = 0; s < 6; s++) { float l = 0, f = -1; for (auto &x : v) if (x.on && x.str == s && x.loud > l) { l = x.loud; f = (float)(x.now + hand - OPEN[s]); } shown[s].loud = l; shown[s].fret = f; }
    }
    void render(float *L, float *R)      /* STEP samples, added */
    {
        const double hand = off + vibNow + walk + 2 * bend;
        for (auto &x : v) {
            if (!x.on) continue; int i = 0; if (x.wait > 0) { i = std::min(x.wait, STEP); x.wait -= i; if (i >= STEP) continue; }
            if (x.rd.t == nullptr) { x.on = false; continue; } const double r = semi(x.now + x.re + x.sharp + hand + 48 * chNow[x.ch] - x.rd.t->note), dr = (r - x.r0) / STEP; double q = x.r0; x.r0 = r; const float g = x.rd.t->gain * x.vel * x.env, more = k->sixties ? 0.f : .25f + .55f * std::min(1.f, (float)(x.age / SR) / 1.2f), pl = x.pan > 0 ? 1 - x.pan : 1, pr = x.pan < 0 ? 1 + x.pan : 1; float e = 0;
            for (; i < STEP; i++) { q += dr; float y = x.rd.next(q); y += (y - x.lift.p(y)) * more; y = x.soft.p(y); x.out += x.let > 0 ? (0 - x.out) * x.let : (1 - x.out) * .002f; if (x.in < 1) x.in = std::min(1.f, x.in + x.rise); y *= g * x.out * x.in; e += y * y; L[i] += y * pl; R[i] += y * pr; }
            x.loud += (std::sqrt(e / STEP) * 1.5f - x.loud) * .02f; x.top = std::max(x.top, x.loud); if (x.out < .0004f || x.env < .0004f) x.on = false;
        }
        if (rub > .002f) for (int i = 0; i < STEP; i++) { const float y = scr[1].p(scr[0].p(dice.b())) * rub * (k->sixties ? .0050f : .010f); L[i] += y; R[i] += y; }
    }
};
}
