B=60/66; L=[]; T0=.1
def s(t,n,v): L.append((t,1,f'set {n} {v}'))
for n_,v in dict(bpm=66,rhythm=5,strings=1,slide=0,glide=.5,vib=.68,sustain=.62,guitar=.44,bass=.48,swing=.66,loose=.3,dirt=.0,tremolo=.08,spring=.50,room=.22,tone=.86,swell=.0).items(): s(0,n_,v)
def on(b,k,v=.62): L.append((T0+b*B,2,f'on {k} {v}'))
def off(b,k): L.append((T0+b*B,0,f'off {k}'))
def n(b,k,d,v=.62): on(b,k,v); off(b+d,k)
def st(b,x): s(T0+b*B-.03,'strings',x)
# a phrase on one bar: struck once, then moved; the time given is when the bar ARRIVES
def bar(b,k,way,end,v=.64):
    on(b,k,v); last=k
    for t,q in way: d=(.16+.055*abs(q-last)); on(t-d/B,q,v); off(t-d/B+.05,last); last=q
    off(end,last)
for b,c,d in ((2,(48,52,55),4),(6,(45,49,52,55),4),(10,(50,54,57,48),4),(14,(43,47,50,53),4),(18,(41,45,48),4),(22,(41,44,48),4),(26,(48,52,55),4),(30,(43,47,50,53),4),(34,(48,52,55),5.6)):
    for k in c: n(b,k,d-.06,.7)
n(.67,64,.6,.56); n(1.33,67,.6,.58)                      # single
bar(2,75,[(2.75,76)],5.0); n(5.05,72,.85,.56)            # from a fret below
st(6,2); bar(6,73,[(8,76)],9.7,.62)                       # sixths, one bar
st(10,1); n(10,74,.9,.62); n(11,72,.6,.56); n(11.67,69,.6,.56); n(12.33,66,1.5,.6)      # single
bar(14,67,[(15.3,71),(16.67,74)],17.7,.62)                # two bars of way in one breath
st(18,3); bar(18,65,[(19.33,69)],21.7,.66)                # the grip, F6
st(22,3); bar(22,68,[(23.33,65)],25.7,.62)                # and down, F minor
st(26,2); n(26,72,1.9,.6); bar(28,67,[(29,72)],29.75,.62)
st(30,1); n(30,71,.9,.58); n(31,69,.6,.55); bar(31.67,67,[(33,62)],33.8,.6)
st(34,4); bar(34,64,[(36,76)],39.3,.72)                   # the whole grip, one octave
L.sort(key=lambda q:(round(q[0],4),q[1]))
# no key may be let go by an older note
held={}
for t,_,x in L:
    w=x.split()
    if w[0]=='on': assert held.get(w[1],0)==0,(t,x); held[w[1]]=1
    if w[0]=='off': assert held.get(w[1],0)==1,(t,x); held[w[1]]=0
L.append((T0+43*B,9,'end')); open('score.txt','w').write('\n'.join(f'{max(0,t):.4f} {x}' for t,_,x in L))
