import re
def sub(f,prs):
    s=open(f).read()
    for a,b in prs:
        assert s.count(a)>=1,(f,a[:70]); s=s.replace(a,b,1)
    open(f,'w').write(s)
sub('p/dsp/steel.h',[
 ('bool bar = false, magnet = true','float swell = .35f, width = .8f; bool chime = false; bool bar = false, magnet = true'),
 # the sixth chord under one straight bar: close, the way C6 lies on the strings
 ("    int under(int n, int k, int strings) const\n    {\n","""    int under(int n, int k, int strings) const
    {
        if (chord != 0 && strings >= 3) {
            auto in = [&](unsigned m, int i) { return (m >> ((root + i) % 12) & 1) != 0; }; unsigned m = chord; const bool minor = in(m, 3) && !in(m, 4), seven = in(m, 10) || in(m, 11); if (!seven) m |= 1u << ((root + (minor ? 10 : 9)) % 12);
            if (m >> ((n + 120) % 12) & 1) { int c = 0, last = n; for (int q = n - 2; q >= n - 14; q--) if (m >> ((q + 120) % 12) & 1 && last - q >= 2) { last = q; if (++c == k) return q; } return -1; }
        }
"""),
 ('struct Voice {\n        Reader rd;','struct Voice {\n        Reader rd, half; bool bell = false;'),
 ('x.rd.start(*tank, t); tunedTo(x, midi);','''x.bell = k->chime; if (x.bell) if (const auto *o = tank->near(STEEL, note - 12); o != nullptr) t = o; x.rd.start(*tank, t); if (x.bell) x.half.start(*tank, t, SR / (2 * hz(t->note))); tunedTo(x, midi);'''),
 ('x.r0 = semi(x.now - t->note);','x.r0 = semi(x.now - (x.bell ? 12 : 0) - t->note);'),
 ('x.rise = 1.f / (float)(SR * (.006 + .034 * (1 - vel)));','x.rise = 1.f / (float)(SR * (x.bell ? .003 : .008 + .040 * (1 - vel) + .14 * k->swell * lim(1.1 - vel, 0.1, 1.)));'),
 ('const double r = semi(x.now + x.re + hand + 48 * chNow[x.ch] - x.rd.t->note)','const double r = semi(x.now + x.re + hand + 48 * chNow[x.ch] - (x.bell ? 12 : 0) - x.rd.t->note)'),
 ('float y = x.rd.next(q); y +=','float y = x.rd.next(q); if (x.bell) y = .85f * (y + x.half.next(q)); y +='),
 ('rate = 5.28 + .25 * dice.b();','rate = 3.75 + .25 * dice.b();'),('rate = 5.4, walk','rate = 3.75, walk'),
 ('lim((t - .30f) / .60f, 0.f, 1.f), own = .48f','lim((t - .22f) / .70f, 0.f, 1.f), own = .50f'),
])
sub('p/dsp/lapidar.h',[
 ('struct Trio {','''/* the console and the tape of the time: soft shoulders, no dust */
struct Tape { Biq lp[2], hp[2]; float e = 0; void prepare() { for (int c = 0; c < 2; c++) { lp[c].set(Biq::LOW, 7600, .62); hp[c].set(Biq::HIGH, 38, .7); lp[c].clear(); hp[c].clear(); } e = 0; }
    void run(float &l, float &r) { const float a = std::max(std::abs(l), std::abs(r)); e += (a - e) * (a > e ? .002f : .00008f); const float g = 1 / std::pow(std::max(1.f, e / .30f), .35f); auto f = [&](float x, int c) { x = lp[c].p(hp[c].p(x * g)); return .95f * std::tanh(x / .95f); }; l = f(l, 0); r = f(r, 1); } };
struct Trio {'''),
 ('Record record;','Tape record;'),('springs.run(mid, wl, wr);','springs.run(mid + .10f * u, wl, wr);'),
 ('ph += 4.9 / SR','ph += 4.0 / SR'),
])
s=open('p/tools/sound/play.cpp').read()
s=s.replace('{ "tone", &k.tone }','{ "tone", &k.tone }, { "swell", &k.swell }').replace('{ "bar", &k.bar }','{ "bar", &k.bar }, { "chime", &k.chime }')
open('p/tools/sound/play.cpp','w').write(s)
