# the steel's strings from the bar recordings (long.wav), everything else stays as it is in LAPIDAR
import numpy as np,struct
from rec import load,f0track
from scipy.signal import correlate
sr=SR=48000; src=np.fromfile('pcm.s16','<i2').astype('f8')/32768; d=open('../lapidar/res/tones/lapidar.bin','rb').read(); n=struct.unpack('<i',d[4:8])[0]; T=[struct.unpack('<iifiiiif',d[12+32*i:44+32*i]) for i in range(n)]
def env(y,win=2400): k=np.hanning(win*2+1); k/=k.sum(); return np.sqrt(np.convolve(y*y,k,'same')+1e-14)
m=load('long'); rows=[]
for t0 in (1.26,8.33,18.38,27.28,35.33,41.38):
    a=int(t0*sr); w=np.abs(m[a:a+9600]); on=a+int(np.argmax(w>.10*np.abs(m[a:a+14400]).max()))-120; y=m[on:on+int(4.4*sr)].copy(); q=f0track(y[int(.4*sr):int(2.2*sr)]); f0=float(np.median(q[q[:,1]>.9,0])); note=69+12*np.log2(f0/440)
    e=env(y); e0=e[int(.18*sr):int(.24*sr)].mean(); last=int(min(np.argmax(e[4800:]<e0*10**(-21/20))+4800 or len(y),3.6*sr)); r=np.clip((np.arange(len(y))/sr-.10)/.25,0,1); g=np.minimum(e0/e,10**(21/20)); y=(y*(1-r+r*g))[:last]
    # loop: whole periods, best meeting place, faded in equal parts
    best=None
    for x in (int(.16*sr),int(.11*sr),int(.07*sr)):
        for b in range(len(y)-1,int(len(y)*.72),-int(.05*sr)):
            v=y[b-x:b]; lo=int(.40*sr); hi=b-int(.33*sr)
            if hi-lo<x+100: continue
            u=y[lo:hi]; c=correlate(u,v,'valid',method='fft'); E=np.convolve(u*u,np.ones(x),'valid') if False else (lambda q:q[x:]-q[:-x])(np.r_[0,np.cumsum(u*u)]); c=c/np.sqrt(E*(v*v).sum()+1e-12)
            for i in (int(np.argmax(c)),):
                score=c[i]+.012*min((b-lo-i-x)/sr,1.2)+.10*(x/sr)
                if best is None or score>best[0]: best=(score,float(c[i]),lo+i+x,b,x)
    _,mt,s,b,x=best; z=y[:b].copy(); f=np.linspace(0,1,x); z[b-x:b]=y[b-x:b]*np.cos(f*np.pi/2)**2+y[s-x:s]*np.sin(f*np.pi/2)**2
    z[:48]*=np.linspace(0,1,48); rms=np.sqrt((z[int(.12*sr):int(.6*sr)]**2).mean()); rows.append((0,int(np.floor(note+.5)),float((note-np.floor(note+.5))*100),z,s,b-s,.17/rms)); print('note %.2f'%note,'len',round(b/sr,2),'loop',round((b-s)/sr,2),'match',round(mt,4),'attack peak/rms',round(float(abs(z[:4800]).max()/rms),2))
ref=[t[7]*np.sqrt((src[t[3]+6000:t[3]+28800]**2).mean()) for t in T if t[0]==0]; print('old level',np.median(ref)); G=np.median(ref)/.17
out=[];P=[np.zeros(64)];at=64
for t in T:
    if t[0]!=0: L=t[4]; P+=[src[t[3]:t[3]+L],np.zeros(192)]; out.append((t[0],t[1],t[2],at,L,t[5],t[6],t[7])); at+=L+192
for k,no,c,y,a,l,g in rows: p=abs(y).max(); P+=[y/p*.92,np.zeros(192)]; out.append((k,no,c,at,len(y),a,l,g*G*p/.92)); at+=len(y)+192
a=np.concatenate(P+[np.zeros(4096)]); (np.clip(a,-1,1)*32767).astype('<i2').tofile('new.s16'); open('new.bin','wb').write(struct.pack('<4sii',b'LAP1',len(out),len(a))+b''.join(struct.pack('<iifiiiif',*o) for o in out))
