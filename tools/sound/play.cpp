// play BIN S16 SCORE OUT.f32 : lines "t on n v", "t off n", "t set name value", "t end"
#include "../../dsp/lapidar.h"
#include <cstdio>
#include <memory>
#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>
using namespace lap; static Tank tank;
int main(int, char **a)
{
    { std::ifstream f(a[1], std::ios::binary); std::vector<char> d((std::istreambuf_iterator<char>(f)), {}); if (!tank.parse(d.data(), d.size())) return 2; FILE *g = fopen(a[2], "rb"); tank.pcm.resize((size_t)tank.total + 4096); if (fread(tank.pcm.data(), 2, tank.pcm.size(), g) < 1) return 2; fclose(g); tank.ready = true; }
    auto b = std::make_unique<Trio>(); b->prepare(&tank); auto &k = b->k; std::map<std::string, float *> K { { "slide", &k.slide }, { "glide", &k.glide }, { "vib", &k.vib }, { "sustain", &k.sustain }, { "guitar", &k.guitar }, { "bass", &k.bass }, { "swing", &k.swing }, { "loose", &k.loose }, { "dirt", &k.dirt }, { "tremolo", &k.tremolo }, { "spring", &k.spring }, { "room", &k.room }, { "tone", &k.tone }, { "wheel", &b->steel.wheel }, { "bend", &b->steel.bendTo } }; std::map<std::string, bool *> F { { "bar", &k.bar }, { "sixties", &k.sixties }, { "autos", &k.autos }, { "magnet", &k.magnet }, { "solo", &k.solo }, { "hold", &k.hold } };
    std::ifstream s(a[3]); std::string line; struct E { double t; std::string w, x; float v; }; std::vector<E> e; double end = 0; while (std::getline(s, line)) { std::istringstream q(line); E z; z.v = 0; if (!(q >> z.t >> z.w)) continue; if (z.w != "end") q >> z.x; q >> z.v; end = std::max(end, z.t); e.push_back(z); } std::stable_sort(e.begin(), e.end(), [](auto &p, auto &q) { return p.t < q.t; });
    FILE *o = fopen(a[4], "wb"), *p = a[5] ? fopen(a[5], "wb") : nullptr; size_t i = 0; const auto t0 = std::chrono::steady_clock::now(); for (long long n = 0; n * Q < end * SR; n++) { while (i < e.size() && e[i].t * SR <= (double)n * Q) { auto &z = e[i++]; if (z.w == "on") b->on(std::stoi(z.x), z.v, 1); else if (z.w == "off") b->off(std::stoi(z.x), 1); else if (z.w == "set") { if (z.x == "bpm") b->bpm = z.v; else if (z.x == "strings") k.strings = (int)z.v; else if (z.x == "scale") b->har.tune = (int)z.v; else if (z.x == "tonic") b->har.tonic = (int)z.v; else if (z.x == "octave") b->har.octave = (int)z.v; else if (z.x == "rhythm") k.rhythm = (int)z.v; else if (F.count(z.x)) *F[z.x] = z.v > 0; else *K[z.x] = z.v; } }
        float L[Q], R[Q]; b->render(L, R); for (int j = 0; j < Q; j++) { fwrite(&L[j], 4, 1, o); fwrite(&R[j], 4, 1, o); } if (p) { float f = -1; for (auto &v : b->steel.v) if (v.on && v.held && v.lead == -1) f = (float)(v.now + b->steel.off + b->steel.vibNow + b->steel.walk); fwrite(&f, 4, 1, p); } }
    fclose(o); if (p) fclose(p); fprintf(stderr, "%.1f s in %.2f s\n", end, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count()); return 0;
}
