import numpy as np
from scipy.io import wavfile
from scipy.signal import stft
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
sr=48000; o=np.fromfile('o.f32','f4').reshape(-1,2); print('peak',abs(o).max(),'nan',np.isnan(o).sum(),'rms',20*np.log10(o.std()))
g=.72/abs(o).max(); o=o*g; o[-sr:]*=np.linspace(1,0,sr)[:,None]; wavfile.write('sk.wav',sr,(o*8388607*256).astype('i4'))
def th(m): S=np.abs(np.fft.rfft(m))**2;f=np.fft.rfftfreq(len(m),1/sr); return np.array([10*np.log10(S[(f>c/1.122)&(f<c*1.122)].sum()/S.sum()) for c in 50*2**(np.arange(0,24)/3)])
a2=wavfile.read('a2.wav')[1]
print('Hz    ',(50*2**(np.arange(0,24)/3)).astype(int).tolist()); print('ref2  ',th(a2.mean(1)).round().astype(int).tolist()); print('sketch',th(o.mean(1)).round().astype(int).tolist()); print('side/mid',20*np.log10((o[:,0]-o[:,1]).std()/(o[:,0]+o[:,1]).std()))
m=o.mean(1); ff,t,Z=stft(m,sr,nperseg=8192,noverlap=7168); A=20*np.log10(abs(Z)+1e-7); r=int(np.ceil(t[-1]/13)); fig,ax=plt.subplots(r,1,figsize=(22,6*r),squeeze=False)
for i in range(r):
    a=ax[i][0]; k=(t>=i*13)&(t<(i+1)*13); a.pcolormesh(t[k],12*np.log2(np.maximum(ff[5:340],1)/440)+69,A[5:340][:,k],vmin=A.max()-60,vmax=A.max(),cmap='magma',shading='auto'); a.set_ylim(36,100); a.set_yticks(range(36,101,4)); a.grid(alpha=.25)
plt.tight_layout(); plt.savefig('sk.png',dpi=60)
