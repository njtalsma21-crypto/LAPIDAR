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
for note in sorted(seen):
    b=max(seen[note],key=lambda q:min(q[5],5.2*SR)*rms(cut(q)[int(2*SR):int(3*SR)])/rms(cut(q)[int(.2*SR):int(.5*SR)])); y=cut(b); f0=hz(note+b[8]/100); hi=min(len(y)/SR-.12,4.6); y=level(y,.35,30); z,a,l,c=loop(y,f0,min(1.4,hi*.4),hi,min(1.5,hi*.42)); rows.append((0,note,b[8],z,a,l,.25/rms(z[int(.1*SR):int(.5*SR)]))); print('steel',note,'str',b[1],round(len(z)/SR,2),'s loop',round(l/SR,2),'match',round(c,3))
# kind 1: the rhythm guitar, bridge pickup, for one short beat or a chord that rings; of the takes near a note the one with the most body (its lowest partial)
def body(q): x=cut(q)[:9600]; X=np.abs(np.fft.rfft(x*np.hanning(len(x)),48000)); f=hz(q[0]+q[8]/100); return 20*np.log10(X[int(f)-4:int(f)+5].max()/np.sqrt((X**2).sum()))
for note in range(44,68,2):
    b=max((q for q in B if q[2]>>1==0 and not q[2]&1 and abs(q[0]-note)<=1),key=lambda q:body(q)-1.5*abs(q[0]-note)); y=cut(b)[:int(1.9*SR)]; k=int(.25*SR); y[-k:]*=np.linspace(1,0,k)**2; rows.append((1,b[0],b[8],y,0,0,.25/rms(y[:int(.18*SR)])))
# kind 2: the bass, almost only the lowest partial, level
for note in (36,38,40,41,43,45,46):
    b=min((q for q in B if q[2]>>1==1 and not q[2]&1),key=lambda q:abs(q[0]-note)*3+q[1]); f0=hz(b[0]+b[8]/100); y=cut(b); y=sosfiltfilt(butter(2,f0*1.25,'lp',fs=SR,output='sos'),y)+.13*sosfiltfilt(butter(1,(f0*1.6,f0*4.5),'bp',fs=SR,output='sos'),y); T=np.arange(len(y))/SR; y*=np.clip(T/.018,0,1)**.7; hi=min(len(y)/SR-.12,3.4); y=level(y,.12,30); z,a,l,c=loop(y,f0,1.,hi,.9); rows.append((2,b[0],b[8],z,a,l,.25/rms(z[int(.05*SR):int(.5*SR)]))); print('bass',b[0],round(len(z)/SR,2),'loop',round(l/SR,2),'match',round(c,3))
# kinds 3, 4: the pick over dead strings, down and up
for b in B:
    if b[2]>>1 in (3,4) and b[3]<7: y=cut(b)[:int(.16*SR)]*np.exp(-np.arange(min(b[5],int(.16*SR)))/SR/.045); rows.append((b[2]>>1,0,0.,y,0,0,.25/rms(y[:int(.05*SR)])))
rows=[r for i,r in enumerate(rows) if not any(q[0]==r[0] in (1,2) and q[1]==r[1] for q in rows[:i])]
out=[];P=[np.zeros(64)];at=64
for k,note,cent,y,a,l,g in rows: p=abs(y).max(); y=y.copy(); y[:48]*=np.linspace(0,1,48); (y.__setitem__(slice(-48,None),y[-48:]*np.linspace(1,0,48)) if not l else None); out.append((k,note,cent,at,len(y),a,l,g*p/.92)); P+=[y/p*.92,np.zeros(192)]; at+=len(y)+192
a=np.concatenate(P+[np.zeros(4096)]).astype('f4'); os.makedirs('res/tones',exist_ok=True); a.tofile('/tmp/s.f32'); subprocess.run('ffmpeg -v error -y -f f32le -ar 48000 -ac 1 -i /tmp/s.f32 -c:a libvorbis -q:a 6 -map_metadata -1 -fflags +bitexact -flags:a +bitexact res/tones/lapidar.ogg',shell=True,check=True)
with open('res/tones/lapidar.bin','wb') as h: h.write(struct.pack('<4sii',b'LAP1',len(out),len(a))); [h.write(struct.pack('<iifiiiif',k,n,c,a_,l_,s,q,g)) for k,n,c,a_,l_,s,q,g in out]
print(len(out),'tones',{k:sum(o[0]==k for o in out) for k in range(5)},round(len(a)/SR),'s',os.path.getsize('res/tones/lapidar.ogg')//1000,'kB; gains',np.percentile([o[7] for o in out],[0,50,100]).round(2))
