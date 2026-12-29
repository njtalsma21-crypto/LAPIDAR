# The recorded strings for the plugin: res/tones/lapidar.ogg and lapidar.bin
# Source: the strokes of MOLLOCH (its repository beside this one, res/tones), a guitar in C standard, note by note. Here they are held level, so a string rings
# as long as the bar lies on it, and each gets a loop where its waves meet.
#   python3 tools/sound/bank.py ../molloch/res/tones
import numpy as np,soundfile as sf,struct,subprocess,sys,os
from scipy.signal import butter,sosfiltfilt,correlate
SR=48000; R=sys.argv[1]+'/'; pcm,_=sf.read(R+'strokes.ogg'); d=open(R+'bank.bin','rb').read(); n=struct.unpack('<i',d[4:8])[0]; B=[struct.unpack('<iiiiiiiiff',d[12+40*i:52+40*i]) for i in range(n)]
hz=lambda q:440*2**((q-69)/12); rms=lambda y:np.sqrt((y**2).mean()+1e-20); cut=lambda b:pcm[b[4]:b[4]+b[5]]*b[9]
def env(y,win=2400): k=np.hanning(win*2+1); k/=k.sum(); return np.sqrt(np.convolve(y*y,k,'same')+1e-14)
def level(y,t0,most):      # from t0 on as loud as it is there
    e=env(y); a=int(t0*SR); ref=e[a:a+2400].mean(); g=np.ones(len(y)); g[a:]=np.minimum(ref/e[a:],10**(most/20)); r=np.clip((np.arange(len(y))/SR-t0+.10)/.20,0,1); return y*(1-r+r*g)
def loop(y,f0,lo,hi,want):      # the pair of places, about `want` seconds apart, where the waves meet best; the end is faded into the beginning
    x=int(min(.12*SR,want*SR*.3)); b=int(hi*SR)-x; v=y[b-x:b]; lo_=int(lo*SR); s0=max(lo_,b-int(want*1.6*SR)); u=y[s0:b-int(want*.6*SR)]; c=correlate(u,v,'valid'); e=np.convolve(u*u,np.ones(x),'valid'); c=c/np.sqrt(np.maximum(e,1e-9)*(v*v).sum()+1e-12); i=int(np.argmax(c)); best=(c[i],s0+i+x,b)
    c,a,b=best; z=y[:b].copy(); f=np.linspace(0,1,x); p,q=np.cos(f*np.pi/2)**2,np.sin(f*np.pi/2)**2; z[b-x:b]=y[b-x:b]*p+y[a-x:a]*q; return z,a,b-a,c
rows=[]
# kind 0: the steel guitar's strings, from the neck pickup, struck hard; for each note the string whose recording rings longest
seen={}
for b in B:
    if b[2]>>1==1 and not b[2]&1: seen.setdefault(b[0],[]).append(b)
# (some strokes hit a place where the second harmonic is strong, their neighbours one where it is missing: 20 dB apart. In a melody every note is struck, so all of them are led to the curve that the notes around them share)
HN=8; W=[]
def harm(y,f0): S=np.abs(np.fft.rfft(y[int(.15*SR):int(.8*SR)]*np.hanning(int(.8*SR)-int(.15*SR)),65536))**2; F=np.fft.rfftfreq(65536,1/SR); h=np.array([10*np.log10(S[(F>f0*k*.982)&(F<f0*k*1.018)].sum()+1e-14) for k in range(1,HN+1)]); return h-h[0]
def even(y,f0,g): n=len(y)+9600; F=np.maximum(np.fft.rfftfreq(n,1/SR),1); G=np.interp(np.log(F),np.log(f0*np.arange(1,HN+1)),g); return np.fft.irfft(np.fft.rfft(y,n)*10**(G/20),n)[:len(y)]
for note in sorted(seen):
    b=max(seen[note],key=lambda q:min(q[5],5.2*SR)*rms(cut(q)[int(2*SR):int(3*SR)])/rms(cut(q)[int(.2*SR):int(.5*SR)])); y=cut(b); f0=hz(note+b[8]/100); W.append((note,b,y,f0,min(len(y)/SR-.12,4.6),harm(y,f0)))
for note,b,y,f0,hi,h in W:      # (the high strings are gone early: the loop lies before that, or it pumps)
    near=np.array([q[5] for q in W if abs(q[0]-note)<=6]); g=np.clip(np.percentile(near,62,0)-h,-16,20)*.9; g[0]=0; y=even(y,f0,g); e=env(y); r0=e[int(.35*SR):int(.40*SR)].mean(); gone=np.where(e[int(.4*SR):]<r0*10**(-27/20))[0]; hi=min(hi,max(1.5,(gone[0]/SR+.38) if len(gone) else 9)); y=level(y,.35,30); z,a,l,c=loop(y,f0,min(1.4,hi*.4),hi,min(1.5,hi*.42)); w=z[int(.4*SR):int(1.4*SR)]; sp=np.abs(np.fft.rfft(w*np.hanning(len(w)),1<<20)); fq=np.fft.rfftfreq(1<<20,1/SR); j=np.where((fq>f0*.97)&(fq<f0*1.03))[0]; off=1200*np.log2(fq[j[np.argmax(sp[j])]]/f0); rows.append((0,note,b[8]+off*.5,z,a,l,.25/rms(z[int(.1*SR):int(.5*SR)]))); print('steel',note,'loop',round(l/SR,2),'match',round(c,3),'H2-5',h[1:5].round().astype(int).tolist(),'->',harm(y,f0)[1:5].round().astype(int).tolist())
# ---- the rhythm guitar and the bass get a wooden body: some hundred resonances of a box, dense and short, as they are in an old guitar with a curved top; after it the
# tone is brought to the curve such a guitar has on a record of the time (third octaves from 63 Hz, dB)
from scipy.signal import fftconvolve,minimum_phase,firwin2
C3=62.996*2**(np.arange(0,21)/3); rng=np.random.default_rng(12)
def body(first,n,lo_t,hi_t,sec):
    f=np.array(first+list(np.exp(np.sort(rng.uniform(np.log(first[-1]*1.12),np.log(6500),n))))); T=np.arange(int(sec*SR))/SR; h=np.zeros(len(T))
    for k,q in enumerate(f): t60=lo_t*(hi_t/lo_t)**(np.log(q/80)/np.log(6000/80)); h+=rng.choice((-1,1))*rng.uniform(.6,1.3)*np.sin(2*np.pi*q*T+rng.uniform(0,.6))*10**(-3*T/t60)*q**.5
    h[0]+=.9*np.abs(h).max(); h[-480:]*=np.linspace(1,0,480); return h/np.sqrt((h**2).sum())
def thirds(y,a,b): S=np.abs(np.fft.rfft(y[int(a*SR):int(b*SR)]*np.hanning(int(b*SR)-int(a*SR)),32768))**2; F=np.fft.rfftfreq(32768,1/SR); return np.array([S[(F>=c/1.122)&(F<c*1.122)].mean() for c in C3])
def curve(have,want,most=30):      # a filter of least phase that brings the one to the other
    g=want-have; g=np.clip(g-np.median(g[3:7]),-most,most); F=np.linspace(0,SR/2,4097); G=np.interp(np.log(np.maximum(F,20)),np.log(C3),g); G[F>C3[-1]*1.3]-=18; H=10**(G/20); full=np.concatenate([H,H[-2:0:-1]]); c=np.fft.ifft(np.log(np.maximum(full,1e-5))).real; w=np.zeros(len(c)); w[0]=1; w[1:len(c)//2]=2; w[len(c)//2]=1; return np.fft.ifft(np.exp(np.fft.fft(c*w))).real[:2048]*np.r_[np.ones(1536),np.linspace(1,0,512)]
BOX=body([98.,117.,172.,204.,247.,291.,338.],150,.13,.022,.16); BASSBOX=body([62.,98.,141.,196.,263.],60,.16,.03,.2)
GUITAR=np.array([0,5,11,19,27,29,28.5,19.5,14,11.5,10.5,6.5,4.5,2.5,-1,-2.5,-3.5,-9,-15,-26,-38.])      # an old one, from its strokes on two and four
begin=lambda y:max(0,int(np.argmax(np.abs(y)>.12*np.abs(y[:4800]).max()))-96)
# kinds 1 and 3: hard and soft strokes, neck pickup, every string that has the note: no two strokes of a chord come from the same recording
got=[]
for b in B:
    if b[2]>>1==1 and 43<=b[0]<=68: y=sosfiltfilt(butter(2,115,'hp',fs=SR,output='sos'),cut(b)); y=y[begin(y):][:int(1.7*SR)]; got.append((3 if b[2]&1 else 1,b,y))
for soft in (1,3):
    g=[q for q in got if q[0]==soft]; H=10*np.log10(np.mean([thirds(fftconvolve(y,BOX)[:SR],0,.12)/rms(y[:int(.18*SR)])**2 for _,b,y in g if 49<=b[0]<=62],0)); E=fftconvolve(BOX,curve(H,GUITAR-(2.5 if soft==3 else 0)*np.clip(np.log2(C3/400),0,3)))[:int(.18*SR)]; E[-960:]*=np.linspace(1,0,960)
    lift=.25/np.mean([rms(fftconvolve(y,E)[:int(.18*SR)])/rms(y[:int(.18*SR)]) for _,b,y in g if 49<=b[0]<=62])      # (one measure for all: a high string may be softer than a low one)
    for k,b,y in g: z=fftconvolve(y,E)[:int(1.7*SR)]; z[-int(.3*SR):]*=np.linspace(1,0,int(.3*SR))**2; rows.append((k,b[0],b[8],z,0,0,lift/rms(y[:int(.18*SR)])))
    print('guitar',soft,len(g),'tones; third octaves of the result',np.round(10*np.log10(np.mean([thirds(r[3],0,.12)*r[6]**2 for r in rows if r[0]==soft and 49<=r[1]<=62],0))).astype(int).tolist())
# kind 2: an upright bass: it needs a moment to speak, a finger, a big box; level, the plugin lets it fall
for note in (36,37,38,40,41,43,45,46,48,49):
    c=[q for q in B if q[2]>>1==1 and not q[2]&1 and abs(q[0]-note)<=1]
    if not c: continue
    b=min(c,key=lambda q:abs(q[0]-note)*3+q[1]); f0=hz(b[0]+b[8]/100); y=cut(b); y=y[begin(y):]; T=np.arange(len(y))/SR; lowest=sosfiltfilt(butter(2,f0*1.3,'lp',fs=SR,output='sos'),y); over=sosfiltfilt(butter(1,(f0*1.6,f0*5),'bp',fs=SR,output='sos'),y); finger=sosfiltfilt(butter(2,(140,900),'bp',fs=SR,output='sos'),y)*np.exp(-T/.030)
    y=lowest*(1-np.exp(-T/.034))**1.6+.20*over*(1-np.exp(-T/.020))*np.exp(-T/.7)+.16*finger; y=fftconvolve(y,BASSBOX)[:len(y)]; hi=min(len(y)/SR-.12,3.4); y=level(y,.30,30); z,a,l,c=loop(y,f0,1.,hi,.9); rows.append((2,b[0],b[8],z,a,l,.25/rms(z[int(.12*SR):int(.5*SR)]))); print('bass',b[0],round(len(z)/SR,2),'loop',round(l/SR,2),'match',round(c,3))
# kind 4: the hand that comes down on ringing strings
for b in B:
    if b[2]>>1 in (3,4) and b[3]<8: y=cut(b)[:int(.12*SR)]*np.exp(-np.arange(min(b[5],int(.12*SR)))/SR/.028); y=fftconvolve(y,BOX)[:int(.2*SR)]; y=sosfiltfilt(butter(2,900,'lp',fs=SR,output='sos'),y); y[-960:]*=np.linspace(1,0,960); rows.append((4,0,0.,y,0,0,.25/rms(y[:int(.05*SR)])))
rows=[r for i,r in enumerate(rows) if not any(q[0]==r[0]==2 and q[1]==r[1] for q in rows[:i])]
out=[];P=[np.zeros(64)];at=64
for k,note,cent,y,a,l,g in rows: p=abs(y).max(); y=y.copy(); y[:48]*=np.linspace(0,1,48); (y.__setitem__(slice(-48,None),y[-48:]*np.linspace(1,0,48)) if not l else None); out.append((k,note,cent,at,len(y),a,l,g*p/.92)); P+=[y/p*.92,np.zeros(192)]; at+=len(y)+192
a=np.concatenate(P+[np.zeros(4096)]).astype('f4'); os.makedirs('res/tones',exist_ok=True); a.tofile('/tmp/s.f32'); subprocess.run('ffmpeg -v error -y -f f32le -ar 48000 -ac 1 -i /tmp/s.f32 -c:a libvorbis -q:a 6 -map_metadata -1 -fflags +bitexact -flags:a +bitexact res/tones/lapidar.ogg',shell=True,check=True)
with open('res/tones/lapidar.bin','wb') as h: h.write(struct.pack('<4sii',b'LAP1',len(out),len(a))); [h.write(struct.pack('<iifiiiif',k,n,c,a_,l_,s,q,g)) for k,n,c,a_,l_,s,q,g in out]
print(len(out),'tones',{k:sum(o[0]==k for o in out) for k in range(5)},round(len(a)/SR),'s',os.path.getsize('res/tones/lapidar.ogg')//1000,'kB; gains',np.percentile([o[7] for o in out],[0,50,100]).round(2))
