import numpy as np; from att import *
m=np.fromfile('solo.f32','f4').reshape(-1,2).mean(1); e=[env(m,*b) for b in ((250,1100),(1100,2500),(2500,6000))]; B=60/66
for b in (.67,2,5,11.05,14.33,18,31.1,34):
    t=.1+b*B; i=int(t*sr); on=i+int(np.argmax(e[0][i:i+9600]>e[0][i:i+14400].max()-12)); print(round(t,2),*[[int(round(q[min(len(q)-1,on+int(d*sr))])) for d in (-.02,0,.01,.02,.04,.08,.16,.4)] for q in e])
def cen(a,b): s=m[int(a*sr):int(b*sr)]; S=abs(np.fft.rfft(s*np.hanning(len(s))))**2; f=np.fft.rfftfreq(len(s),1/sr); T=S[f>200].sum(); return int((S*f)[f>200].sum()/T),[round(float(10*np.log10(S[(f>=l)&(f<h)].sum()/T)),1) for l,h in ((200,400),(400,800),(800,1200),(1200,1800),(1800,2600),(2600,4000))]
for a,b in ((2.2,3.6),(6,6.7),(11.6,12.4),(17.8,19.5),(33,35)): print('steady',a,b,cen(a,b))
