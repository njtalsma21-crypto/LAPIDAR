import numpy as np
from att import load
import rec
sr=48000
def partials(m,t0,t1,note,N=8):
    s=m[int(t0*sr):int(t1*sr)]; P=1<<18; S=20*np.log10(abs(np.fft.rfft(s*np.hanning(len(s)),P))*2/len(s)*2+1e-9); f=np.fft.rfftfreq(P,1/sr)
    k0=(f>440*2**((note-.6-69)/12))&(f<440*2**((note+.6-69)/12)); f0=f[k0][S[k0].argmax()]
    return round(69+12*np.log2(f0/440),2),[round(float(S[(f>h*f0*.985)&(f<h*f0*1.015)].max())) for h in range(1,N+1)]
if __name__=='__main__':
    a1,a2=load('a1.wav'),load('a2.wav')
    for m,n,L in ((a1,'vorlage1',((.12,.5,66),(4.3,4.8,63),(5.3,5.7,64),(7.2,8.4,76),(7.2,8.4,74),(9.15,9.4,66))),(a2,'vorlage2',((1.9,2.9,72),(3.4,4.4,67),(6.6,7.0,67),(9.0,10.0,72),(18,19.3,76),(20.85,21.0,79),(21.6,22,64),(31,31.8,72),(38.2,39,72),(39.8,40.8,67),(45.1,45.8,67)))):
        for t0,t1,no in L: f,p=partials(m,t0,t1,no); print(n,t0,f,'rel',[x-p[0] for x in p],'lvl',p[0])
    l=rec.load('long')
    for t0,no in ((1.26,61.5),(8.33,63.7),(18.38,65.6),(27.28,67.7),(35.33,70.4),(41.38,73.4)):
        for a,b in ((.12,.5),(.7,1.6)): f,p=partials(l,t0+a,t0+b,no); print('rohr',f,a,'rel',[x-p[0] for x in p])
    import struct
    d=open('../lapidar/res/tones/lapidar.bin','rb').read(); src=np.fromfile('pcm.s16','<i2')/32768
    for i in range(struct.unpack('<i',d[4:8])[0]):
        t=struct.unpack('<iifiiiif',d[12+32*i:44+32*i])
        if t[0]==0 and t[1] in (55,59,62,64,67,72,75): f,p=partials(src[t[3]:t[3]+t[4]],.7,1.6,t[1]+t[2]/100); print('hals',f,'rel',[x-p[0] for x in p])
    o=np.fromfile('solo.f32','f4').reshape(-1,2).mean(1)
    for t0,t1,no in ((.75,1.2,64),(3,4.4,76),(4.75,5.3,72),(11.4,12.3,66),(17.7,19,69)): f,p=partials(o,t0,t1,no); print('skizze3',f,'rel',[x-p[0] for x in p])
