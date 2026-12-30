import numpy as np
from scipy.io import wavfile
from scipy.signal import resample_poly, stft
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
R={}
def load(n):
    sr,x=wavfile.read(f'r_{n}.wav'); m=x.mean(1) if x.ndim>1 else x; 
    if sr!=48000: from math import gcd; g=gcd(sr,48000); m=resample_poly(m,48000//g,sr//g)
    return m.astype('f8')
sr=48000
def f0track(m,lo=80,hi=900,hop=480,n=4096):
    # normalised autocorrelation with parabolic peak, at 24 kHz
    y=resample_poly(m,1,2); s=sr//2; w=n//2; out=[]; a,b=int(s/hi),int(s/lo)
    for i in range(0,len(y)-w-b,hop//2):
        u=y[i:i+w]; v=y[i:i+w+b]; e=(u*u).sum()
        if e<1e-7*w: out.append((0,0,-99)); continue
        N=8192; c=np.fft.irfft(np.conj(np.fft.rfft(u,N))*np.fft.rfft(v,N),N)[:b+1]; cs=np.r_[0,np.cumsum(v*v)]; q=cs[w:w+b+1]-cs[:b+1]; r=c/np.sqrt(e*q+1e-15)
        p=r[a:b]; pk=[k for k in range(1,len(p)-1) if p[k]>p[k-1] and p[k]>=p[k+1]]
        if not pk: out.append((0,0,10*np.log10(e/w))); continue
        mx=max(p[k] for k in pk); k=next(k for k in pk if p[k]>.93*mx); d=.5*(p[k-1]-p[k+1])/(p[k-1]-2*p[k]+p[k+1]); out.append((s/(a+k+d),p[k],10*np.log10(e/w)))
    return np.array(out)
if __name__=='__main__':
    for n in ('long','slides','vib'):
        m=load(n); q=f0track(m); np.save(f't_{n}.npy',q); nt=np.where(q[:,0]>0,69+12*np.log2(np.maximum(q[:,0],1)/440),np.nan); lv=q[:,2]; t=np.arange(len(q))*.01
        # onsets: level jump
        d=lv[4:]-lv[:-4]; on=[i for i in range(5,len(d)-5) if d[i]>6 and lv[i+4]>-55 and d[i]==d[max(0,i-20):i+20].max()]
        print('==',n,'dur',round(len(m)/sr,1),'peak dB',round(20*np.log10(abs(m).max()),1),'noise',round(float(np.percentile(lv,3))),'events',len(on))
        for j,i in enumerate(on):
            e=on[j+1] if j+1<len(on) else len(nt)-1; seg=nt[i+8:e-2]; c=q[i+8:e-2,1]; 
            if len(seg)<10: continue
            g=c>.8; s=np.where(g,seg,np.nan); print(round(t[i],2),'len',round((e-i)/100,2),'lvl',int(lv[i+8]),'path',[None if np.isnan(z) else round(float(z),1) for z in s[::max(1,len(s)//11)]])
        r=int(np.ceil(t[-1]/24)); fig,ax=plt.subplots(r,1,figsize=(24,4.2*r),squeeze=False)
        for k in range(r):
            a=ax[k][0]; w=(t>=24*k)&(t<24*(k+1)); g=q[w,1]>.75; a.plot(t[w][g],nt[w][g],'.',ms=3); a.set_xlim(24*k,24*k+24); a.set_ylim(40,80); a.set_yticks(range(40,81,4)); a.grid(alpha=.3); b=a.twinx(); b.plot(t[w],lv[w],'r',lw=.6); b.set_ylim(-100,0)
        plt.tight_layout(); plt.savefig(f'r_{n}.png',dpi=50); plt.close()
