import numpy as np,sys
from scipy.io import wavfile
from scipy.signal import butter,sosfiltfilt
sr=48000
def load(f): x=wavfile.read(f)[1]; x=x/2**31 if x.dtype==np.int32 else x; return x.mean(1)
def env(m,lo,hi,w=240):
    y=sosfiltfilt(butter(3,[lo,hi],'band',fs=sr,output='sos'),m); k=np.hanning(2*w+1);k/=k.sum(); return 10*np.log10(np.convolve(y*y,k,'same')+1e-12)
def show(name,m,ts):
    B=[(250,1100),(1100,2500),(2500,6000)]; E=[env(m,*b) for b in B]
    for t in ts:
        print(name,t)
        for b,e in zip(B,E): print('   ',b,[int(round(e[int((t+d)*sr)])) for d in (-.04,-.02,0,.01,.02,.03,.04,.06,.08,.12,.16,.24,.4,.7)])
if __name__=='__main__':
    a1=load('a1.wav'); a2=load('a2.wav')
    e=env(a1,250,6000); d=e[960:]-e[:-960]; on=[i for i in range(1,len(d)-1) if d[i]>4 and d[i]==d[max(0,i-4800):i+4800].max()]; ts=[round(i/sr,3) for i in on]; print('ref onsets',ts)
    show('ref1',a1,ts)
    def cen(m,a,b): s=m[int(a*sr):int(b*sr)]; S=abs(np.fft.rfft(s*np.hanning(len(s))))**2; f=np.fft.rfftfreq(len(s),1/sr); T=S[(f>200)].sum(); return 'centroid %d'%((S*f)[f>200].sum()/T),{h:round(10*np.log10(S[(f>=l)&(f<h)].sum()/T),1) for l,h in ((200,400),(400,800),(800,1200),(1200,1800),(1800,2600),(2600,4000),(4000,8000))}
    for a,b in ((.7,1.5),(2.7,3.5),(4.3,5.7),(6.5,8.5)): print('ref1',a,b,cen(a1,a,b))
    print('ref attack',cen(a1,4.10,4.18)); 
