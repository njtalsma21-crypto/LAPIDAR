/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 swtdr34mz (LAPIDAR) */
/* The two behind the steel guitar: a rhythm guitar with a hollow body and a bass. They play the chord that is held on the left of the keyboard, in time with the song or, when it stands still, on their own. */
#pragma once
#include "steel.h"
namespace lap {
/* one thing a hand does: at which beat, what (bass: b root, f fifth, t third, x sixth, a the last one again; guitar: c the chord stopped short, u a light stroke upwards, k a stroke over damped strings, no more than a click, d and v an open stroke down and up that sounds until the next one, r a chord that rolls and rings, 1 2 3 4 one string alone, from the lowest),
 * how hard, how long (beats; c, u and k: seconds), and how often it comes (1: always) */
struct Ev { float at; char what; float force, len, often = 1; };
/* home: the tempo a rhythm belongs to. A song at 130 is no beach: from 1.41 times home on, the two count half as fast. feel: how much of SWING goes for it */
struct Rhythm { const char *name, *sub; float beats, home, feel; int n; Ev e[40]; };
inline const Rhythm RHYTHMS[6] = {
    /* the measure for all the others: every beat stopped by the hand, two and four harder, a dragging triplet in between, a long bass that takes a step every second bar. The others are the same two players at the same speed, playing something else */
    { "COCONUT WALK", "two step", 8, 96, 1.1f, 19, { { 0, 'b', 1.f, 1.96f }, { 2, 'f', .94f, 1.96f }, { 4, 'b', 1.f, 1.96f }, { 6, 'f', .92f, .96f }, { 7, 'x', .84f, .96f }, { 0, 'c', .56f, .170f }, { 1, 'c', 1.f, .205f }, { 2, 'c', .56f, .170f }, { 3, 'c', 1.f, .200f }, { 4, 'c', .56f, .170f }, { 5, 'c', 1.f, .205f }, { 6, 'c', .56f, .170f }, { 7, 'c', 1.f, .190f }, { 1.5f, 'u', .36f, .085f, .70f }, { 3.5f, 'u', .38f, .085f, .75f }, { 5.5f, 'u', .36f, .085f, .65f }, { 7.5f, 'u', .42f, .085f, .85f }, { .5f, 'u', .30f, .080f, .30f }, { 4.5f, 'u', .30f, .080f, .30f } } },
    /* the bass alone on one and three, the guitar only answers, a longer chord with a flick behind it. First the bass takes a run-up, then it walks; the last chord rolls over the strings */
    { "LOW TIDE", "slow swing", 8, 96, 1.2f, 15, { { 0, 'b', 1.f, 1.40f }, { 1.5f, 'a', .64f, .30f, .92f }, { 2, 'f', .96f, 1.40f }, { 3.5f, 'a', .60f, .30f, .85f }, { 4, 'b', 1.f, .95f }, { 5, 't', .80f, .95f }, { 6, 'f', .90f, .95f }, { 7, 'x', .82f, .95f }, { 1, 'c', 1.f, .290f }, { 1.5f, 'u', .52f, .110f }, { 3, 'c', .96f, .290f }, { 3.5f, 'u', .54f, .110f }, { 5, 'c', 1.f, .290f }, { 5.5f, 'u', .52f, .110f, .90f }, { 7, 'r', .84f, .78f } } },
    /* the strum of the islands: down, down up, up down up, heavily swung. The third beat belongs to the bass alone, the hand comes up behind it: that is where it sways. Open strings from stroke to stroke, where the first card stops every one; two beats of bass to a note, a step at the end of the second bar */
    { "LAZY PALM", "island strum", 8, 96, 1.2f, 17, { { 0, 'b', 1.f, 1.96f }, { 2, 'f', .94f, 1.96f }, { 4, 'b', 1.f, 1.96f }, { 6, 'f', .92f, .96f }, { 7, 't', .84f, .96f },
        { 0, 'd', .58f, .80f }, { 1, 'd', .88f, .52f }, { 1.5f, 'v', .48f, .55f }, { 2.5f, 'v', .58f, .36f }, { 3, 'd', .86f, .52f }, { 3.5f, 'v', .44f, .36f, .92f },
        { 4, 'd', .58f, .80f }, { 5, 'd', .88f, .52f }, { 5.5f, 'v', .48f, .55f }, { 6.5f, 'v', .58f, .36f }, { 7, 'd', .86f, .52f }, { 7.5f, 'v', .48f, .36f } } },
    /* one, two, three: the bass alone has the one and lets it sing, the guitar answers with two lighter chords, the second one lighter still. Root, fifth, root, and in the fourth bar the bass steps over into the next round; now and then a flick into the one */
    { "WET SAND", "waltz", 12, 96, 1.1f, 19, { { 0, 'b', 1.f, 2.94f }, { 3, 'f', .92f, 2.94f }, { 6, 'b', .98f, 2.94f }, { 9, 'f', .92f, 1.94f }, { 11, 'x', .82f, .94f },
        { 1, 'd', .84f, .50f }, { 2, 'd', .66f, .44f }, { 4, 'd', .84f, .50f }, { 5, 'd', .66f, .44f }, { 7, 'd', .84f, .50f }, { 8, 'd', .66f, .44f }, { 10, 'd', .84f, .50f }, { 11, 'd', .70f, .44f },
        { 2.5f, 'v', .34f, .30f, .35f }, { 5.5f, 'v', .40f, .30f, .75f }, { 8.5f, 'v', .34f, .30f, .35f }, { 11.5f, 'v', .44f, .30f, .92f }, { 4.5f, 'v', .30f, .30f, .20f }, { 10.5f, 'v', .30f, .30f, .20f } } },
    /* a rumba of the ballrooms: eighths as straight as a rule. The bass says long, short, short: one, three, four. The guitar leans against it: a chord on the and of two, one on the four, and between them the hand goes on over damped strings, like a pair of maracas */
    { "PAPER LANTERN", "rumba", 8, 96, 0, 22, { { 0, 'b', 1.f, 1.94f }, { 2, 't', .84f, .94f }, { 3, 'f', .92f, .94f }, { 4, 'b', 1.f, 1.94f }, { 6, 'f', .88f, .94f }, { 7, 't', .86f, .94f },
        { 0, 'd', .62f, .42f }, { 1.5f, 'd', 1.f, .80f }, { 3, 'd', .92f, .46f }, { 4, 'd', .62f, .42f }, { 5.5f, 'd', 1.f, .80f }, { 7, 'd', .92f, .40f }, { 7.5f, 'v', .52f, .34f, .85f },
        { .5f, 'k', .50f, .016f, .85f }, { 1, 'k', .74f, .016f }, { 2.5f, 'k', .60f, .016f }, { 3.5f, 'k', .58f, .016f, .92f }, { 4.5f, 'k', .50f, .016f, .85f }, { 5, 'k', .74f, .016f }, { 6.5f, 'k', .60f, .016f }, { 2, 'k', .40f, .016f, .35f }, { 6, 'k', .40f, .016f, .35f } } },
    /* the last dance. Slow, but never empty: the first card's strokes on two and four, and under them the fingers keep running over ringing strings in triplets, as a player fills the room of a slow song; the bass sings on and leads over */
    { "LAST FERRY", "ballad", 8, 58, 1.f, 36, { { 0, 'b', 1.f, 1.97f }, { 2, 'f', .90f, 1.97f }, { 3.667f, 't', .62f, .32f, .75f }, { 4, 'b', .97f, 1.97f }, { 6, 'f', .90f, .97f }, { 7, 'x', .80f, .97f }, { 7.667f, 'a', .56f, .32f, .70f }, { 0, 'r', .74f, 1.30f }, { 4, 'r', .62f, 1.20f, .80f },
        { 1, 'c', .92f, .260f }, { 3, 'c', .96f, .260f }, { 5, 'c', .92f, .260f }, { 7, 'c', 1.f, .270f }, { 1.667f, 'u', .42f, .120f, .60f }, { 3.667f, 'u', .44f, .120f, .80f }, { 5.667f, 'u', .42f, .120f, .60f }, { 7.667f, 'u', .48f, .120f, .92f },
        { .333f, '2', .48f, .95f }, { .667f, '3', .54f, .95f }, { 1.333f, '3', .68f, .95f }, { 1.667f, '4', .46f, .80f }, { 2, '1', .60f, 1.05f }, { 2.333f, '2', .50f, .95f }, { 2.667f, '4', .56f, .95f }, { 3.333f, '3', .68f, .95f }, { 3.667f, '2', .46f, .80f }, { 4, '1', .56f, 1.05f }, { 4.333f, '2', .48f, .95f }, { 4.667f, '4', .56f, .95f }, { 5.333f, '3', .68f, .95f }, { 5.667f, '4', .46f, .80f }, { 6, '1', .60f, 1.05f }, { 6.333f, '3', .50f, .95f }, { 6.667f, '4', .56f, .95f }, { 7.333f, '2', .68f, .95f }, { 7.667f, '3', .44f, .80f } } } };
/* the drive-in: the same two players, thirty years later, with the records of their own time in their fingers */
inline const Rhythm RHYTHMS60[6] = {
    /* the hula of the hotel bands, light on its feet: the bass in two, then it walks; the guitar only two and four, and a flick behind them */
    { "SUNDAY DRIVE", "easy hula", 8, 112, 1.f, 16, { { 0, 'b', 1.f, 1.90f }, { 2, 'f', .92f, 1.90f }, { 4, 'b', .98f, .95f }, { 5, 't', .82f, .95f }, { 6, 'f', .90f, .95f }, { 7, 'x', .86f, .95f },
        { 1, 'c', .92f, .240f }, { 3, 'c', .96f, .240f }, { 5, 'c', .92f, .240f }, { 7, 'c', .96f, .230f }, { 1.5f, 'u', .42f, .100f, .85f }, { 3.5f, 'u', .46f, .100f, .92f }, { 5.5f, 'u', .42f, .100f, .85f }, { 7.5f, 'u', .48f, .100f, .92f }, { 0, 'd', .44f, .70f }, { 4, 'd', .42f, .70f, .80f } } },
    /* the slow dance of the vocal groups: soft chords in triplets, high and even like the right hand of a piano, two and four a little harder; the bass says one, and steps into three */
    { "SLOW LANE", "doo wop", 8, 72, 0, 31, { { 0, 'b', 1.f, 1.60f }, { 1.667f, 'f', .66f, .30f }, { 2, 'f', .92f, 1.90f }, { 4, 'b', .98f, 1.60f }, { 5.667f, 'f', .66f, .30f }, { 6, 'f', .90f, .95f }, { 7, 'x', .82f, .95f },
        { 0, 'c', .46f, .20f }, { .333f, 'c', .36f, .16f }, { .667f, 'c', .40f, .16f }, { 1, 'c', .86f, .26f }, { 1.333f, 'c', .36f, .16f }, { 1.667f, 'c', .42f, .16f }, { 2, 'c', .46f, .20f }, { 2.333f, 'c', .36f, .16f }, { 2.667f, 'c', .40f, .16f }, { 3, 'c', .90f, .26f }, { 3.333f, 'c', .36f, .16f }, { 3.667f, 'c', .44f, .16f },
        { 4, 'c', .46f, .20f }, { 4.333f, 'c', .36f, .16f }, { 4.667f, 'c', .40f, .16f }, { 5, 'c', .86f, .26f }, { 5.333f, 'c', .36f, .16f }, { 5.667f, 'c', .42f, .16f }, { 6, 'c', .46f, .20f }, { 6.333f, 'c', .36f, .16f }, { 6.667f, 'c', .40f, .16f }, { 7, 'c', .90f, .26f }, { 7.333f, 'c', .38f, .16f }, { 7.667f, 'c', .48f, .16f } } },
    /* the new thing from Rio, quite straight: the thumb goes long, short, long, short, the fingers pinch chords around it over two bars and never twice on the same place */
    { "BOARDWALK", "bossa nova", 8, 126, 0, 16, { { 0, 'b', 1.f, 1.42f }, { 1.5f, 'a', .62f, .42f }, { 2, 'f', .94f, 1.42f }, { 3.5f, 'a', .60f, .42f }, { 4, 'b', 1.f, 1.42f }, { 5.5f, 'a', .62f, .42f }, { 6, 'f', .94f, 1.42f }, { 7.5f, 'a', .60f, .42f },
        { 0, 'd', .66f, .60f }, { 1, 'd', .74f, .60f }, { 2.5f, 'd', .84f, .90f }, { 4, 'd', .62f, .40f }, { 4.5f, 'd', .82f, .90f }, { 6, 'd', .70f, .60f }, { 7, 'd', .78f, .70f }, { 3.5f, 'v', .34f, .30f, .40f } } },
    /* the last waltz in lights: the bass has the one, and the fingers run up and down over ringing strings, two to a beat; the fourth bar rolls into the next round */
    { "LAST WALTZ", "waltz", 12, 100, .35f, 26, { { 0, 'b', 1.f, 2.90f }, { 3, 'f', .90f, 2.90f }, { 6, 'b', .98f, 2.90f }, { 9, 'f', .90f, 1.90f }, { 11, 'x', .78f, .94f },
        { .5f, '1', .50f, 2.4f }, { 1, '2', .70f, 2.0f }, { 1.5f, '3', .54f, 1.5f }, { 2, '4', .66f, 1.2f }, { 2.5f, '3', .46f, .9f }, { 3.5f, '1', .50f, 2.4f }, { 4, '3', .70f, 2.0f }, { 4.5f, '4', .54f, 1.5f }, { 5, '3', .64f, 1.2f }, { 5.5f, '2', .46f, .9f },
        { 6.5f, '1', .50f, 2.4f }, { 7, '2', .70f, 2.0f }, { 7.5f, '3', .54f, 1.5f }, { 8, '4', .66f, 1.2f }, { 8.5f, '3', .46f, .9f }, { 9.5f, '1', .50f, 1.4f }, { 10, 'r', .72f, 1.8f }, { 11.5f, '4', .44f, .5f, .85f }, { 0, '4', .40f, .9f, .70f }, { 3, '2', .40f, .9f, .55f }, { 6, '4', .40f, .9f, .70f } } },
    /* the cha cha beside the pool: a chord on every beat, short and dry, and before every new bar the three steps that gave it the name; the hand scratches in between, the bass leans on the and of two */
    { "POOLSIDE", "cha cha", 8, 118, 0, 23, { { 0, 'b', 1.f, 1.30f }, { 1.5f, 'f', .88f, .90f }, { 3, 'a', .82f, .80f }, { 4, 'b', 1.f, 1.30f }, { 5.5f, 'f', .88f, .90f }, { 7, 't', .84f, .80f },
        { 0, 'c', .62f, .130f }, { 1, 'c', .92f, .170f }, { 2, 'c', .62f, .130f }, { 3, 'c', .86f, .120f }, { 3.5f, 'c', .92f, .130f }, { 4, 'c', .70f, .150f }, { 5, 'c', .92f, .170f }, { 6, 'c', .62f, .130f }, { 7, 'c', .86f, .120f }, { 7.5f, 'c', .96f, .130f },
        { .5f, 'k', .50f, .016f }, { 1.5f, 'k', .56f, .016f }, { 2.5f, 'k', .50f, .016f }, { 4.5f, 'k', .50f, .016f }, { 5.5f, 'k', .56f, .016f }, { 6.5f, 'k', .50f, .016f }, { 2, 'k', .36f, .016f, .40f } } },
    /* two on one glass: nothing but fingers on ringing strings, in triplets up and down again, and a bass that hardly moves */
    { "TWO STRAWS", "ballad", 8, 66, 0, 28, { { 0, 'b', .96f, 2.90f }, { 3, 'f', .74f, .95f }, { 4, 'b', .94f, 1.95f }, { 6, 'f', .84f, 1.60f }, { 7.667f, 'x', .52f, .30f, .70f },
        { 0, '1', .60f, 1.9f }, { .333f, '2', .52f, 1.6f }, { .667f, '3', .56f, 1.3f }, { 1, '4', .72f, 1.2f }, { 1.333f, '3', .50f, 1.0f }, { 1.667f, '2', .46f, .8f }, { 2, '1', .58f, 1.9f }, { 2.333f, '2', .50f, 1.6f }, { 2.667f, '3', .56f, 1.3f }, { 3, '4', .74f, 1.2f }, { 3.333f, '3', .50f, 1.0f }, { 3.667f, '2', .46f, .8f },
        { 4, '1', .60f, 1.9f }, { 4.333f, '2', .52f, 1.6f }, { 4.667f, '3', .56f, 1.3f }, { 5, '4', .72f, 1.2f }, { 5.333f, '3', .50f, 1.0f }, { 5.667f, '2', .46f, .8f }, { 6, 'r', .56f, 1.9f }, { 6.667f, '3', .50f, 1.2f }, { 7, '4', .72f, 1.0f }, { 7.333f, '3', .50f, .8f }, { 7.667f, '2', .46f, .6f } } } };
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
    const Rhythm &song() const { return (k->sixties ? RHYTHMS60 : RHYTHMS)[rhythmFor(k->rhythm)]; }
    static constexpr float PALM = .9f;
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
    void strum(bool up, bool ring, float force, double secs, int wait, bool open = false, bool dead = false)
    {
        for (auto &x : s) if (x.on) x.let = std::max(x.let, .0022f); const int n = nv; const double gap = (ring ? .026 : up ? .0085 : .0125) * (1 + .25 * dice.b()); const int most = up ? 3 : n; /* a hand is no machine: mostly it rakes down, sometimes a finger pulls up through the strings and the high one speaks first, sometimes the thumb and the fingers pinch, one of them a hair early */ const float lo_ = k->loose, w = dice.u(); const int way = up || ring || w > .75f * std::min(1.f, lo_ * 1.6f) ? 0 : w < .28f * std::min(1.f, lo_ * 1.6f) ? 1 : 2; const int loud = (int)(dice.u() * (float)n), early = (int)(dice.u() * (float)n); const double slow = lim(84 / tempo, 1., 1.45); const int skip = !ring && n > 3 && dice.u() < .22f ? 1 + (int)(dice.u() * 2) : -1;      /* (no hand hits every string every time) */ int c_ = 0;
        for (int i = 0; i < n && c_ < most; i++) { if (i == skip) continue; const bool from = up || way == 1; const int at = from ? n - 1 - i : i; const double t = way == 2 ? (i == early ? 0 : .005 + .011 * dice.u()) : (c_ + .18 * dice.b()) * gap * slow; const float f = force * (from ? 1 - (up ? .16f : .07f) * (float)c_ : way == 2 ? .96f : .84f + .08f * (float)c_) * (1 + .18f * dice.b()) * (1 + (i == loud ? .30f : -.06f) * lo_); string(voice[at], up || force < .55f, f, wait + (int)(t * SR) + 40, secs + .012 * dice.u() - (way == 2 ? 0 : c_ * gap * .8), ring || open); if (dead) s[(sn + 27) % 28].let = .0011f; c_++; }
    }
    /* the palm on the strings: wood and skin, no note */
    void palm(float g, int wait, double r)
    {
        const auto *t = tank->near(HAND, 0, &dice); if (t == nullptr) return; auto &h = s[sn]; sn = (sn + 1) % 28; h.midi = -1; h.rd.start(*tank, t); h.r = r; h.g = t->gain * g; h.wait = wait; h.hold = 1 << 28; h.ring = true; h.lifted = true; h.out = 1; h.let = 0; h.dull = 1; h.lp.z = 0; h.on = true;
    }
    void pluck(int at, float force, double secs, int wait)
    {
        if (nv < 1) return; const int n = voice[lim(at, 0, nv - 1)] + (at >= nv ? 12 : 0); for (auto &x : s) if (x.on && x.ring && x.midi == n) x.let = .003f; string(n, force < .6f, force * (1 + .10f * dice.b()), wait, secs, true);
    }
    int lifts = 0; float sway = 0;      /* the two lean back and forward a little, together, over several beats */
    void hit(const Ev &e)
    {
        const float lo = k->loose; if (e.often < 1 && (lo < .02f ? e.often < .5f : dice.u() > e.often)) return; const bool low = e.what == 'b' || e.what == 'f' || e.what == 't' || e.what == 'x' || e.what == 'a'; const double one = 60 / tempo; sway += (.011f * lo * dice.b() - sway) * .35f; const int late = (int)(std::max(0., .004 + lo * (.013 * dice.u() + .006) + sway + (e.what == 'u' || e.what == 'v' ? .010 * lo * dice.b() : 0)) * SR * (low ? .4 : 1)); const float f = e.force * (1 + lo * .22f * dice.b()); sinceHit = 0;
        if (low) { const bool first = turned; turned = false; sinceLow = 0; if (e.what != 'a' || first) step = e.what == 'b' || first ? 0 : e.what == 'f' ? c.fifth() : e.what == 't' ? c.third() : 9; bass(c.root + step, f, e.len, late); } else if (e.what >= '1' && e.what <= '4') pluck(e.what - '1', f, e.len * one, late); else { const bool open = e.what == 'd' || e.what == 'v'; strum(e.what == 'u' || e.what == 'v', e.what == 'r', f, open || e.what == 'r' ? e.len * one : std::min((double)e.len, .42 * one), late, open, e.what == 'k'); if (e.what == 'k') palm(f * PALM, late, 1.1 + .4 * dice.u()); }
        if (e.what != 'u' && e.what != 'v' && e.what != 'k' && e.force > .45f) lamp = lamp + 1;
    }
    /* SWING at two thirds is a true triplet */
    double when(const Ev &e, float feel) const { return e.at + (std::abs(e.at - std::floor(e.at) - .5) < .01 ? k->swing * .25 * feel : 0); }
    /* how many of the song's beats one of theirs lasts */
    static double pace(const Rhythm &r, double bpm) { double d = 1; while (bpm / d > r.home * 1.4143 && d < 8) d *= 2; while (bpm / d < r.home / 1.4143 && d > .25) d /= 2; return d; }
    double tempo = 81, was = 1; int sinceLow = 1 << 28, step = 0; bool turned = false;      /* (a new chord, wherever in the bar: the bass says its root first) */
    long long clock = 0, born[128] = {}; int again = 0;
    void key(int n, bool d)
    {
        if (n < 0 || n > 127 || down[n] == d) return; down[n] = d; nd += d ? 1 : -1; if (d) { born[n] = clock; if (nd == 1 || !playing) gather = (int)(.022 * SR); else gather = std::max(gather, (int)(.022 * SR)); har->hear(n, .8f); }
        else if (nd > 0) { if (gather == 0) again = (int)(.12 * SR); } else if (!k->hold && gather == 0) stop(); else if (gather > 0) quick = true;
    }
    /* A waltz in a song in four (or a rumba in one in three) finds no bar to lie in: then its one is where the hand strikes the first chord, on the nearest beat, and it goes on counting from there, through a loop as well */
    double meter = 4, anchor = 0; int card = 0; bool alien() const { const double b = std::fmod((double)song().beats, 3.) < .01 ? 3 : 4; return std::fmod(meter, b) > .01 && std::fmod(b, meter) > .01; }
    void lay(double at) { anchor = alien() ? std::round(at * was) / was : 0; }
    bool quick = false; double resting = 0;
    /* these keys as a chord; one finger or two are completed from the key */
    Chord read(const bool *q) const
    {
        Chord a = Chord::of(q, 128); int p[3] = {}, n = 0; for (int i = 0; i < 128 && n < 3; i++) if (q[i]) { bool had = false; for (int j = 0; j < n; j++) had |= p[j] == i % 12; if (!had) p[n++] = i % 12; } if (n == 0 || n > 2) return a;
        int r = p[0]; const unsigned m = n == 1 ? har->finger(r) : har->pair(p[0], p[1], r); bool d[128] = {}; for (int i = 0; i < 12; i++) if (m >> i & 1) d[(i - r + 12) % 12 + 24 + r] = true; const int low = a.low; a = Chord::of(d, 128); a.root = r; a.low = low; return a;
    }
    /* played bound, the old finger still lies on its key when the new one comes: then only the new ones count. What is still held together a moment later was meant so */
    void take(bool settled = false)
    {
        if (nd == 0) return; const Chord was = c; Chord now = read(down);
        if (!settled) { bool young[128] = {}; int y = 0, o = 0; for (int i = 0; i < 128; i++) if (down[i]) { if (clock - born[i] < (long long)(.12 * SR)) { young[i] = true; y++; } else o++; } if (y > 0 && o > 0) { if (!(o >= 3 && y == 1 && now.kind >= 0)) now = read(young); again = (int)(.35 * SR); } }
        else if (now.kind < 0 || (now.set == was.set && now.root == was.root)) return;
        c = now; har->play(c.set, c.root, resting / SR); resting = 0; grip(); sinceNew = 0; name = c.root << 8 | (c.kind < 0 ? 255 : c.kind); changed = was.set != c.set; turned |= changed;
        if (!playing) { playing = true; beating = true; fresh = true; if (!rolling) { pos = 0; last = -1e-6; anchor = 0; } else { last = ppq - .13; lay(ppq); if (alien()) last = std::min(last, anchor - 1e-6); } } else if (changed && sinceHit < .10 * SR) { for (auto &x : s) if (x.on && x.hold < 1 << 27) x.let = .003f; strum(false, false, .85f, .19, 0); if (sinceLow < .10 * SR) { bass(c.root, .95f, 1.5, 0); turned = false; } } }
    void stop() { playing = false; beating = false; for (auto &x : s) if (x.on) x.let = std::max(x.let, .0016f); for (auto &x : l) if (x.on) x.let = std::max(x.let, .0006f); beat = 0; }
    void quiet() { std::fill(down, down + 128, false); nd = 0; gather = 0; again = 0; stop(); }
    bool busy() const { if (playing || gather > 0) return true; for (auto &x : s) if (x.on) return true; for (auto &x : l) if (x.on) return true; return false; }
    template <class T> void follow(T &x) { if (!x.on || x.midi < 0) return; const float to = semis ? semis[x.midi] : 0, d = (to - x.was) * .05f; if (std::abs(d) > 1e-6f) { x.was += d; x.r *= semi(d); } }      /* (the scale has changed) */
    void hands(bool roll, double q)
    {
        for (auto &x : s) follow(x); for (auto &x : l) follow(x);
        if (!playing) resting += STEP; sinceNew = std::min(sinceNew + STEP, 1 << 28); sinceHit = std::min(sinceHit + STEP, 1 << 28); sinceLow = std::min(sinceLow + STEP, 1 << 28); const auto &r = song(); const double d = pace(r, bpm); tempo = bpm / d; q /= d; if (d != was) { last = roll ? q - 1e-6 : last; was = d; } if (rolling != roll) { if (!roll && nd == 0 && playing) stop(); if (roll) last = q - 1e-6; else { pos = std::ceil(last - 1e-6); last = pos - 1e-6; } rolling = roll; } ppq = q;
        clock += STEP; if (again > 0 && (again -= STEP) <= 0) { again = 0; if (nd > 0 && gather == 0) take(true); }
        if (gather > 0 && (gather -= STEP) <= 0) { gather = 0; if (nd > 0) take(); if (quick) { quick = false; if (nd == 0 && !k->hold) stop(); } } if (!playing) return; if (nd == 0 && !k->hold) { stop(); return; }
        double now; if (rolling) { now = q; if (card != k->rhythm) lay(std::ceil(q * d - .13) / d); if (now < last - .01 || now > last + 1) { if (alien()) anchor += std::round((now - last) * d) / d; last = now - 1e-6; } } else { pos += STEP / SR * tempo / 60; now = pos; if (card != k->rhythm) anchor = 0; } card = k->rhythm;
        if (now > last) { const double b = r.beats; for (int i = 0; i < r.n; i++) { const double w = when(r.e[i], r.feel) + anchor; const double n0 = std::floor((last - w) / b), n1 = std::floor((now - w) / b); if (n1 > n0) hit(r.e[i]); } last = now; } beat = (float)(now - std::floor(now));
    }
    void render(float *g, float *lo)      /* STEP samples: the guitar, the bass */
    {
        for (auto &x : s) {
            if (!x.on) continue; if (x.hold <= 0 && !x.lifted && x.wait <= 0) { x.lifted = true; if (!x.ring && x.midi >= 0 && lifts++ % 3 == 0) palm(std::abs(x.g) * .16f, 0, .85 + .3 * dice.u()); }
            const bool gone = x.lifted && x.midi >= 0; if (gone) { x.dull += (.030f - x.dull) * (float)(1 - std::exp(-STEP / (SR * (x.ring ? .060 : .016)))); x.lp.f(7000 * x.dull + 90); x.let = std::max(x.let, x.ring ? .00030f : .00052f); }
            for (int i = 0; i < STEP; i++) { if (x.wait > 0) { x.wait--; continue; } float y = x.rd.next(x.r); if (x.hold > 0) x.hold--; if (gone) y = x.lp.p(y); else x.lp.z = y; x.out -= x.out * x.let; g[i] += y * x.g * x.out; }
            if (x.rd.t == nullptr || x.out < .0005f) x.on = false;
        }
        for (auto &x : l) { if (!x.on) continue; for (int i = 0; i < STEP; i++) { if (x.wait > 0) { x.wait--; continue; } x.g *= x.fall; if (x.hold > 0) x.hold--; else x.let = std::max(x.let, .00045f); x.out -= x.out * x.let; lo[i] += x.rd.next(x.r) * x.g * x.out; } if (x.rd.t == nullptr || x.out < .0005f) x.on = false; }
    }
};
}
