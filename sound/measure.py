import librosa,numpy as np,soundfile as sf,sys
from scipy.signal import butter,sosfiltfilt
fn=sys.argv[1]; x,s=sf.read(fn); m=x.mean(1); y=librosa.resample(m,orig_sr=s,target_sr=22050); sr=22050; H=128
o=librosa.onset.onset_strength(y=y,sr=sr,hop_length=H); T,b=librosa.beat.beat_track(onset_envelope=o,sr=sr,hop_length=H,tightness=300); bt=librosa.frames_to_time(b,sr=sr,hop_length=H)
def env(sig,lo,hi): z=sosfiltfilt(butter(3,(lo,hi),'bp',fs=s,output='sos'),sig); k=int(.01*s); return np.sqrt(np.convolve(z*z,np.ones(k)/k,'same'))
E={'60-130':env(m,60,130),'130-260':env(m,130,260),'260-520':env(m,260,520),'520-1k':env(m,520,1000),'1-2k':env(m,1000,2000),'2-4k':env(m,2000,4000),'4-8k':env(m,4000,8000)}
P=np.median(np.diff(bt)); g=np.linspace(-.05,1.95,41)
par=[np.mean([E['60-130'][int((t+.1)*s)] for t in bt[i:-3:2]]) for i in (0,1)]; st=int(np.argmax(par)); print(fn,'beat',P.round(3),'bass beats start at',st,'ratio',np.round(par,3))
for k,e in E.items(): # median over all 2-beat groups
    A=np.array([e[((t+g*P)*s).astype(int)] for t in bt[st:-3:2] if (t+2*P)*s<len(m) and t>P]); q=np.median(A,0); print(f'{k:8}',' '.join(f'{v:4.0f}' for v in 20*np.log10(q+1e-9)))
print('phase   ',' '.join(f'{v:4.2f}' for v in g))
sd=(x[:,0]-x[:,1])/2; print('side dB by band',{k:round(20*np.log10(env(sd,*map(lambda v:float(v),r)).mean()/E[k].mean()),0) for k,r in {'60-130':(60,130),'130-260':(130,260),'260-520':(260,520),'520-1k':(520,1000),'1-2k':(1000,2000)}.items()})
# what is struck: spectrum just after minus just before, on each of the two beats
N=8192
def rise(ts,d0=.03,d1=.17):
    R=[]
    for t in ts:
        a=int((t+d0)*s); n=int((d1-d0)*s); q=int((t-.02)*s)-n
        if q<0 or a+n>len(m): continue
        w=np.hanning(n); R.append(np.maximum(abs(np.fft.rfft(m[a:a+n]*w,N))**2-abs(np.fft.rfft(m[q:q+n]*w,N))**2,0))
    return np.median(R,0),np.mean(R,0)
f=np.fft.rfftfreq(N,1/s); C=60*2**(np.arange(0,20)/3); print('third oct ',' '.join(f'{int(c):4}' for c in C))
for i,n in ((st,'bass beat '),((st+1)%2,'chord beat')): _,r=rise(bt[i::2]); print(n,' '.join(f'{10*np.log10(r[(f>=c/1.122)&(f<c*1.122)].mean()+1e-9):4.0f}' for c in C))
np.save('bt.npy',bt[st:])
