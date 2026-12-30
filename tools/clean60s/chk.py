import numpy as np; from att import *; from rec import f0track
m=np.fromfile('solo.f32','f4').reshape(-1,2).mean(1).astype('f8'); e=[env(m,*b) for b in ((200,1100),(1100,2500),(2500,6000))]; B=60/66
for b in (.67,2,6,10,11.67,18,26,34):
    t=.1+b*B; i=int(t*sr); on=i+int(np.argmax(e[0][i:i+9600]>e[0][i:i+14400].max()-12)); print(b,*[[int(round(q[on+int(d*sr)])) for d in (0,.01,.02,.04,.08,.16,.4,1)] for q in e])
q=f0track(m); nt=np.where(q[:,1]>.8,69+12*np.log2(np.maximum(q[:,0],1)/440),np.nan); lv=q[:,2]
for a,b in ((1.9,2.9),(12.8,15.4)): k=slice(int(a*100),int(b*100),5); print('weg',np.round(nt[k],1).tolist(),'pegel',lv[k].astype(int).tolist())
print('chord slide level',[int(v) for v in lv[int(31.4*100):int(34.5*100):10]])
