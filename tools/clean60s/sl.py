import numpy as np
from rec import *
q=np.load('t_slides.npy'); nt=np.where(q[:,1]>.75,69+12*np.log2(np.maximum(q[:,0],1)/440),np.nan); lv=q[:,2]; from scipy.signal import medfilt
x=np.arange(len(nt)); ok=~np.isnan(nt); s=medfilt(np.interp(x,x[ok],nt[ok]),5); v=(s[3:]-s[:-3])/.03
i=0; C=[]
while i<len(v):
    if abs(v[i])>2.5 and ok[i]:
        j=i
        while j<len(v) and abs(v[j])>1.2 and v[j]*v[i]>0: j+=1
        a,b=i+1,min(j+2,len(s)-1); d=s[b]-s[a]
        if 1.2<abs(d)<9 and b-a<150 and ok[a:b].mean()>.8:
            u=np.interp(np.linspace(a,b,11),x,s); C.append((d,(b-a)*.01,(u-u[0])/d)); print('t',a/100,'%.1f -> %.1f'%(s[a],s[b]),'dauer',round((b-a)*.01,2),'form',np.round((u-u[0])/d,2).tolist(),'pegel',[int(lv[k]) for k in np.linspace(a-6,b+10,8).astype(int)])
        i=j+1
    else: i+=1
f=np.mean([c[2] for c in C if abs(c[0])>3],0); print('mittel gross',np.round(f,2).tolist()); f=np.mean([c[2] for c in C if abs(c[0])<=3],0); print('mittel klein',np.round(f,2).tolist())
q=np.load('t_vib.npy'); nt=np.where(q[:,1]>.8,69+12*np.log2(np.maximum(q[:,0],1)/440),np.nan)
for a,b in ((2.5,4.8),(5.3,6.8),(9.4,11.3),(11.7,13),(16.2,18.6),(22,25.4),(27.6,31.5),(32.9,34.5)):
    z=nt[int(a*100):int(b*100)]; z=z[~np.isnan(z)]; z=(z-np.polyval(np.polyfit(np.arange(len(z)),z,2),np.arange(len(z))))*100; F=abs(np.fft.rfft(z*np.hanning(len(z)),2048)); fr=np.fft.rfftfreq(2048,.01); k=(fr>1.5)&(fr<9); print('vib',a,round(float(fr[k][F[k].argmax()]),1),'Hz +-',round(float(np.std(z)*1.41)),'cent')
# spectra: his bar tones against the reference
from att import env
m=load('long')
for t0 in (1.26,8.33,18.38,27.28,35.33,41.38):
    g=m[int((t0+.3)*sr):int((t0+1.3)*sr)]; S=abs(np.fft.rfft(g*np.hanning(len(g))))**2; f=np.fft.rfftfreq(len(g),1/sr); T=S[f>200].sum(); e=[env(m[int((t0-.3)*sr):int((t0+4.5)*sr)],*b) for b in ((200,1100),(1100,2500),(2500,6000))]
    print(t0,[round(float(10*np.log10(S[(f>=l)&(f<h)].sum()/T)),1) for l,h in ((200,400),(400,800),(800,1200),(1200,1800),(1800,2600),(2600,4000),(4000,8000))],'att',[[int(w[int((.3+d)*sr)]) for d in (-.02,0,.01,.02,.03,.04,.06,.08,.12,.2,.4,1,2,3,4)] for w in e])
