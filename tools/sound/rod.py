# the steel's strings from the bar recordings (long.wav), everything else stays as it is in LAPIDAR
import numpy as np,struct
from rec import load,f0track
from scipy.signal import correlate
sr=SR=48000; src=np.fromfile('pcm.s16','<i2').astype('f8')/32768; d=open('../lapidar/res/tones/lapidar.bin','rb').read(); n=struct.unpack('<i',d[4:8])[0]; T=[struct.unpack('<iifiiiif',d[12+32*i:44+32*i]) for i in range(n)]
def env(y,win=2400): k=np.hanning(win*2+1); k/=k.sum(); return np.sqrt(np.convolve(y*y,k,'same')+1e-14)
import sys; GIVE=float(sys.argv[1]) if len(sys.argv)>1 else .42
m=load('long'); rows=[]
# The voice: between the two recordings that set the measure. The first has a strong round fundamental and little else, the second sings: its harmonics two to five are nearly as strong as the string itself.
AIM=np.array([0,-5.5,-7.5,-10.5,-13.5,-19,-26,-31,-37,-42.]); LOWAIM=np.array([0,-3.5,-7.,-6.5,-9.,-13.,-17.,-22.,-28.,-34.])      # (the closing chords: E G A C below middle C, nearly every harmonic up to 1.5 kHz is there, nothing above)
def harms(y,f0):
    g=y[int(.12*sr):int(1.2*sr)]; P=1<<17; S=20*np.log10(abs(np.fft.rfft(g*np.hanning(len(g)),P))+1e-9); f=np.fft.rfftfreq(P,1/sr); return np.array([S[(f>h*f0*.985)&(f<h*f0*1.015)].max() for h in range(1,11)])
def aim(f0):
    h=np.arange(1,11); w=np.clip((69+12*np.log2(f0/440)-59)/7,0,1); return LOWAIM*(1-w)+AIM*w-(7*(1-w)+11*w)*np.maximum(0,np.log2(h*f0/(1500*(1-w)+1500*w)))*(h>1)+2.0*np.clip(np.log2(f0/350),0,1)*(h==2)
def voice(y,f0):
    for go in range(3):
        if go==0:      # a warm valve for every single string: it fills the harmonics the pickup does not hear, and strings never rub against each other in it
            p=np.abs(y[:9600]).max(); u=y/p; q=np.tanh(2.1*u+.45)-np.tanh(.45); q-=q.mean(); y=.55*u+.9*q
        h=harms(y,f0); g=np.clip(aim(f0)-(h-h[0]),-24,16); n=len(y)+9600; F=np.maximum(np.fft.rfftfreq(n,1/sr),1); G=np.interp(np.log(F),np.log(f0*np.arange(1,11)),g); G=np.where(F>f0*10,g[-1]-24*np.log2(F/(f0*10)),G); G=np.where(F<f0*.8,-30*np.log2(f0*.8/F),G); y=np.fft.irfft(np.fft.rfft(y,n)*10**(G/20),n)[:len(y)]
    h=harms(y,f0); print('   ',np.round(h-h[0]).astype(int).tolist(),'aim',np.round(aim(f0)).astype(int).tolist()); return y
from fractions import Fraction
from scipy.signal import resample_poly
for t0,up in ((8.33,-14),(1.26,-9),(8.33,-8),(1.26,-3),(1.26,0),(8.33,0),(18.38,0),(27.28,0),(18.38,4),(27.28,5),(18.38,10),(27.28,11)):
    a=int(t0*sr); w=np.abs(m[a:a+9600]); on=a+int(np.argmax(w>.10*np.abs(m[a:a+14400]).max()))-120; y=m[on:on+int(4.4*sr)].copy(); q=f0track(y[int(.4*sr):int(2.2*sr)]); f0=float(np.median(q[q[:,1]>.9,0])); note=69+12*np.log2(f0/440)
    if up: q_=Fraction(2**(-up/12)).limit_denominator(160); y=resample_poly(y,q_.numerator,q_.denominator); f0*=q_.denominator/q_.numerator; note=69+12*np.log2(f0/440)
    y=voice(y,f0); e=env(y); e0=e[int(.18*sr):int(.24*sr)].mean(); last=int(min(np.argmax(e[4800:]<e0*10**(-21/20))+4800 or len(y),3.6*sr)); r=np.clip((np.arange(len(y))/sr-.10)/.25,0,1); e=np.maximum(e,1e-7)
    # the string dies as it did: half of its fall is given back (an amplifier leans on it), nothing more. Only the last piece, which goes round, is held level: there the plugin goes on with the fall
    d=20*np.log10(e/e0); d=np.minimum.accumulate(d); give=-GIVE*d; end=int(min(np.argmax(d<-27) or len(y),len(y)-200,3.7*sr)); y=y*10**((r*give)/20); tail=int(end-.85*sr); lvl=np.sqrt(np.convolve(y*y,np.hanning(4801)/np.hanning(4801).sum(),'same')+1e-14); y[tail:]*=(lvl[tail]/lvl[tail:]); y=y[:end]
    # loop: whole periods, best meeting place, faded in equal parts
    best=None
    for x in (int(.12*sr),int(.08*sr),int(.05*sr)):
        for b in range(len(y)-1,tail+int(.5*sr),-int(.02*sr)):
            v=y[b-x:b]; lo=max(int(.38*sr),tail); hi=b-int(.30*sr)
            if hi-lo<x+100: continue
            u=y[lo:hi]; c=correlate(u,v,'valid',method='fft'); E=np.convolve(u*u,np.ones(x),'valid') if False else (lambda q:q[x:]-q[:-x])(np.r_[0,np.cumsum(u*u)]); c=c/np.sqrt(E*(v*v).sum()+1e-12)
            for i in (int(np.argmax(c)),):
                score=3*c[i]+.012*min((b-lo-i-x)/sr,1.2)+.10*(x/sr)
                if best is None or score>best[0]: best=(score,float(c[i]),lo+i+x,b,x)
    _,mt,s,b,x=best; z=y[:b].copy(); f=np.linspace(0,1,x); z[b-x:b]=y[b-x:b]*np.cos(f*np.pi/2)**2+y[s-x:s]*np.sin(f*np.pi/2)**2
    r0=np.sqrt((z[int(.12*sr):int(.6*sr)]**2).mean()); pk=np.array([np.abs(z[max(0,i-240):i+241]).max() for i in range(0,len(z),24)]); gg=np.minimum(1,2.7*r0/np.maximum(pk,1e-9)); gg=np.convolve(np.pad(gg,20,'edge'),np.hanning(41)/np.hanning(41).sum(),'valid'); gg[int(.35*sr/24):]=1; z=z*np.interp(np.arange(len(z)),np.arange(len(gg))*24,gg)
    z[:48]*=np.linspace(0,1,48); rms=np.sqrt((z[int(.10*sr):int(.35*sr)]**2).mean())*.93; rows.append((5,int(np.floor(note+.5)),float((note-np.floor(note+.5))*100),z,s,b-s,.17/rms*10**(np.clip(note-67,0,14)*.20/20))); print('note %.2f'%note,'len',round(b/sr,2),'loop',round((b-s)/sr,2),'match',round(mt,4),'attack peak/rms',round(float(abs(z[:4800]).max()/rms),2))
ref=[t[7]*np.sqrt((src[t[3]+6000:t[3]+28800]**2).mean()) for t in T if t[0]==0]; print('old level',np.median(ref)); G=np.median(ref)/.17
out=[];P=[np.zeros(64)];at=64
for t in T:
    if t[0]!=5: L=t[4]; P+=[src[t[3]:t[3]+L],np.zeros(192)]; out.append((t[0],t[1],t[2],at,L,t[5],t[6],t[7])); at+=L+192
for k,no,c,y,a,l,g in rows: p=abs(y).max(); P+=[y/p*.92,np.zeros(192)]; out.append((k,no,c,at,len(y),a,l,g*G*p/.92)); at+=len(y)+192
a=np.concatenate(P+[np.zeros(4096)]); (np.clip(a,-1,1)*32767).astype('<i2').tofile('new.s16'); open('new.bin','wb').write(struct.pack('<4sii',b'LAP1',len(out),len(a))+b''.join(struct.pack('<iifiiiif',*o) for o in out))
