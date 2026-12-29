import numpy as np,soundfile as sf,struct
from scipy.interpolate import CubicSpline
from scipy.signal import butter,sosfiltfilt,sosfilt,lfilter,fftconvolve,resample_poly
SR=48000; R='../molloch/res/tones/'; rng=np.random.default_rng(7)
pcm,_=sf.read(R+'strokes.ogg'); d=open(R+'bank.bin','rb').read(); n=struct.unpack('<i',d[4:8])[0]
B=[struct.unpack('<iiiiiiiiff',d[12+40*i:52+40*i]) for i in range(n)]
db=lambda v:20*np.log10(max(v,1e-9))
def pick(note,s,soft): return min((b for b in B if b[2]>>1==1 and (b[2]&1)==soft and (s is None or b[1]==s)),key=lambda b:abs(b[0]-note-(b[8]/100)))
def walk(N,cents,sec): # a hand is never quite still
    k=int(N/SR/sec)+4; return CubicSpline(np.arange(k)*sec*SR,rng.normal(0,cents/100,k))(np.arange(N))
def ease(u): return u*u*u*(u*(6*u-15)+10)
L=int(27*SR); dry=np.zeros(L); bar=np.zeros(L)
def play(t,start,moves,dur,v=.8,vib=.22,vt=.45,s=None,swell=0,soft=0,w=None,settle=.0):
    """start: midi; moves: (at,to,takes); w: shared hand (path offset) so that a chord moves as one bar"""
    N=int(dur*SR); T=np.arange(N)/SR; p=np.full(N,float(start)); cur=start
    for a,to,k in moves: u=np.clip((T-a)/k,0,1); p+=(to-cur)*ease(u); cur=to
    if w is None: w=hand(N,vib,vt,moves)
    p=p+w[:N]; b=pick(start,s,soft); y=pcm[b[4]:b[4]+b[5]]; r=2**((p-b[0]-b[8]/100)/12); pos=np.cumsum(r)-r[0]
    M=len(y); ok=pos<M-3; o=np.zeros(N); o[ok]=CubicSpline(np.arange(M),y)(pos[ok]); o*=b[9]
    h=1200; e=np.array([np.sqrt((o[i:i+2400]**2).mean()+1e-14) for i in range(0,N-2400,h)]); tt=np.arange(len(e))*h+1200; ed=20*np.log10(e); i0=int(.30*SR/h)
    if len(ed)>i0+4: # steel under the string: it dies no quicker than 3.2 dB a second
        want=ed[i0:i0+4].mean()-1.7*np.maximum(tt/SR-.35,0); g=np.clip(want-ed,0,22)*np.clip((tt/SR-.35)/.5,0,1); g=np.convolve(np.pad(g,6,'edge'),np.hanning(13)/np.hanning(13).sum(),'valid'); o*=10**(np.interp(np.arange(N),tt,g)/20)
    hi=sosfilt(butter(1,1500,'hp',fs=SR,output='sos'),o); o=o+hi*(.25+.55*np.clip(T/1.2,0,1))
    if swell: o*=np.clip(T/swell,0,1)**1.6
    rel=int(.09*SR); o[-rel:]*=np.cos(np.linspace(0,np.pi/2,rel))**2; o[:48]*=np.linspace(0,1,48); i=int(t*SR); e=min(L,i+N); dry[i:e]+=o[:e-i]*v
    x=648*2**(-(p-(b[0]-0))/12); vel=np.abs(np.gradient(x))*SR; nz=sosfilt(butter(2,(700,2600),'bp',fs=SR,output='sos'),rng.normal(0,1,N)); bar[i:e]+=(nz*np.minimum(vel/900,1)**.8*np.exp(-T/2.5)*.010*v)[:e-i]
    return p
def hand(N,vib,vt,moves):
    T=np.arange(N)/SR; rate=5.4+walk(N,25,.5); ph=2*np.pi*np.cumsum(rate)/SR; g=np.clip((T-vt)/.7,0,1)**1.3
    for a,_,k in moves: g*=1-np.where((T>a-.12)&(T<a+k),1,0)*0+0; g*=1-.8*np.exp(-((T-a-k/2)/(k*.55+.05))**2)
    return vib*g*np.sin(ph)*(1+walk(N,12,.4))+walk(N,3,.35)
def chord(t,notes,moves,dur,v,strum=.035,vib=.2,vt=.6,swell=0,soft=0):
    N=int((dur+.3)*SR); w=hand(N,vib,vt,moves)
    for k,q in enumerate(notes): play(t+k*strum,q,[(a-k*strum,q+dx,z) for a,dx,z in moves],dur-k*strum,v*(.9+.1*rng.random()),s=None,w=w,swell=swell,soft=soft)

Bt=60/81.; at=lambda bar,beat: .35+((bar-1)*4+beat-1)*Bt+rng.normal(0,.005)
gtr=np.zeros(L); low=np.zeros(L); chk=np.zeros(L)
DEAD=[q for q in B if q[2]>>1==3]; DEADUP=[q for q in B if q[2]>>1==4]
def tone(note,N,kind,soft): 
    b=min((q for q in B if q[2]>>1==kind and (q[2]&1)==soft),key=lambda q:abs(q[0]-note)); y=pcm[b[4]:b[4]+b[5]]*b[9]; r=2**((note-b[0]-b[8]/100)/12); N=min(N,int(len(y)/r)-4); return CubicSpline(np.arange(len(y)),y)(np.arange(N)*r)
def put(buf,t,o): i=int(t*SR); e=min(L,i+len(o)); buf[i:e]+=o[:e-i]
def bass(t,note,sec,v): # round and long: nearly only its lowest partial, falls 9 dB a second
    o=tone(note,int(sec*SR),1,0); N=len(o); q=440*2**((note-69)/12); o=sosfiltfilt(butter(2,q*1.25,'lp',fs=SR,output='sos'),o)+.11*sosfiltfilt(butter(1,(q*1.6,q*4.5),'bp',fs=SR,output='sos'),o)
    e=np.sqrt(np.convolve(o*o,np.hanning(4801)/np.hanning(4801).sum(),'same')+1e-10); T=np.arange(N)/SR; o=o/np.maximum(e,.02*e.max())*10**(-9*T/20); o*=np.clip(T/.018,0,1)**.7; k=int(.05*SR); o[-k:]*=np.linspace(1,0,k)**1.5; put(low,t,o*v)
def chop(t,notes,v,hold=.185,up=False,ring=False): # all strings at once, then the hand lets go of the pressure: it stops dead
    for k,q in enumerate(notes[::-1] if up else notes):
        o=tone(q,int((hold+.22)*SR) if not ring else int(4*SR),0,0); T=np.arange(len(o))/SR; h=hold+rng.normal(0,.008)-k*.008
        if not ring: o=o*np.where(T<h,1,np.maximum(np.exp(-(T-h)/.022),.045*np.exp(-(T-h)/.10)))
        o*=np.r_[np.ones(len(o)-480),np.linspace(1,0,480)]; put(gtr,t+k*.008,o*v*(1+.10*rng.normal()))
    b=(DEADUP if up else DEAD); b=b[rng.integers(len(b))]; y=pcm[b[4]:b[4]+b[5]]*b[9]; put(chk,t-.002,y*np.exp(-np.arange(len(y))/SR/.045)*v)
CH=[((48,53,57,60),(41,36)),((48,54,57),(38,45)),((46,53,58),(43,38)),((48,52,58),(36,43)),((48,53,57,60),(41,36)),((49,55,58),(37,41)),((48,53,57,60),(36,36)),((50,53,57,60),(41,36))]
for i,(c,ba) in enumerate(CH):
    b=i+1; last=b==8; bass(at(b,1),ba[0],Bt*(4.5 if last else 1.97),1.)
    if not last: bass(at(b,3),ba[1],Bt*2.03,.92)
    for beat in ((1,) if last else (1,2,3,4)):
        cc=(48,52,58) if b==7 and beat>2 else c; chop(at(b,beat),cc,(.86,1.,.84,1.)[beat-1],ring=last)
        if not last and beat in (2,4) and rng.random()<.35: chop(at(b,beat)+Bt*.66,cc[-3:],.16,hold=.07,up=True)
def lead(bar,beat,beats,start,moves,v=.9,vib=.32,vt=.75,two=None,late=.075):
    t=at(bar,beat)+.012; mv=[(a*Bt,to,k) for a,to,k in moves]; dur=beats*Bt+.035; w=hand(int((dur+.3)*SR),vib,vt,mv)
    if two: play(t,start+two,[(a,to+two,k) for a,to,k in mv],dur,v*.85,w=w); play(t+late,start,[(max(a-late,.005),to,k) for a,to,k in mv],dur-late,v,w=w)
    else: play(t,start,mv,dur,v,w=w)
# the tune: written for this sketch
lead(1,1,2.0,68,[(.16,69,.11)],.9,two=-4); lead(1,3,1,72,[],.8); lead(1,4,1,74,[(.42,72,.12)],.85)
lead(2,1,3.0,72,[],1.,two=-6); lead(2,4,1,69,[],.75)
lead(3,1,2,69,[(.14,70,.10)],.9,two=-3); lead(3,3,2,74,[(1.0,77,.20)],.95)
lead(4,1,3.0,75,[(.14,76,.10)],.95,two=-6); lead(4,4,1,74,[(.45,72,.12)],.8)
lead(5,1,2.5,76,[(.14,77,.11)],.95,two=-8); lead(5,3.5,.5,74,[],.7); lead(5,4,1,72,[(.40,74,.14)],.85)
lead(6,1,3.5,74,[(.35,73,.45)],1.,two=-6); lead(6,4.5,.5,72,[],.7)
lead(7,1,1,72,[],.85,two=-3); lead(7,2,1,68,[(.04,69,.11)],.85); lead(7,3,2,67,[(.95,70,.24)],.9,two=-3)
lead(8,1,7,63,[(.20,65,.45)],.85,.30,1.3); lead(8,1.1,7,67,[(.10,69,.45)],.75,.30,1.3); lead(8,1.2,7,72,[(.02,74,.45)],.7,.30,1.3)
def bq(t,f,q,g=0):
    A=10**(g/40); w=2*np.pi*f/SR; c,s=np.cos(w),np.sin(w); al=s/(2*q)
    if t=='l': b,a=[(1-c)/2,1-c,(1-c)/2],[1+al,-2*c,1-al]
    elif t=='h': b,a=[(1+c)/2,-(1+c),(1+c)/2],[1+al,-2*c,1-al]
    elif t=='b': b,a=[1+al*A,-2*c,1-al*A],[1+al/A,-2*c,1-al/A]
    return np.array(b)/a[0],np.array(a)/a[0]
def eq(x,*Q):
    for q in Q: b,a=bq(*q); x=lfilter(b,a,x)
    return x
def spring(sec,seed,delays):
    r=np.random.default_rng(seed); n=1<<18; f=np.fft.rfftfreq(n,1/SR); H=np.zeros(len(f),complex); fc=4300.; u=np.minimum(f/fc,.985); disp=1/np.sqrt(1-u**2)
    for D in delays:
        ph0=2*np.pi*np.cumsum(D*disp)*(f[1]); K=int(sec*1.3/(2*D))
        for k in range(K): t=(2*k+1)*D; H+=10**(-3*t/sec)*np.exp(-1j*ph0*(2*k+1))*np.exp(1j*np.cumsum(r.normal(0,.010*np.sqrt(k+1),len(f)))*.35)*(1 if k%2==0 else -1)
    H*=(f<fc*.985)/np.sqrt(1+(f/2900)**6)*(1/np.sqrt(1+(180/np.maximum(f,1))**4)); h=np.fft.irfft(H,n)[:int(sec*1.4*SR)]; return h/np.sqrt((h**2).sum())
def room(sec,seed): r=np.random.default_rng(seed); n=int(sec*SR); t=np.arange(n)/SR; h=r.normal(0,1,n)*np.exp(-6.9*t/sec); h=sosfilt(butter(1,(150,2600),'bp',fs=SR,output='sos'),h); h=np.r_[np.zeros(int(.011*SR)),h]; return h/np.sqrt((h**2).sum())

T3=63*2**(np.arange(0,21)/3); DRV=2.2
LPL=(('b',260,.7,4),('b',520,.8,-3),('l',2300,.7),('l',2900,.6))
LV=(.94,.86,.085,1.42)

def valve(x,drive,bias,lp):
    x=x/np.percentile(np.abs(x),99.5); e=np.sqrt(sosfilt(butter(1,7,'lp',fs=SR,output='sos'),x*x).clip(0)+1e-9); x=x/(1+1.6*e)
    u=resample_poly(x,4,1)*drive; u=np.tanh(u+bias)-np.tanh(bias); u=u-.10*u*u; u=np.tanh(1.2*u); x=resample_poly(u,1,4)[:L]
    return eq(x,('h',70,.7),*lp)
n1=lambda v:v/np.sqrt((v**2).mean())
ld=n1(valve(eq(dry+bar*1.6,('h',95,.7),('b',900,.6,3)),DRV,.38,LPL))
# the rhythm guitar: a hollow box, two resonances of its body, little above 300 Hz but the pick
g=n1(eq(gtr,('h',95,.8),('b',118,1.6,3),('b',205,1.3,6),('b',480,.6,-7),('l',1500,.55))); k=n1(eq(chk,('h',420,.7),('b',2300,.7,3),('l',4300,.7))); bs=n1(np.tanh(n1(low)*.55))
x=ld*LV[0]; z=g*LV[1]+k*LV[2]; w=bs*LV[3]
D=(.0331,.0374,.0413); out=[]
for c in (0,1): out.append(x+z*(1.05,.95)[c]+w+.09*fftconvolve(x,spring(1.5,3,D))[:L]+.03*fftconvolve(x,spring(1.5,11+c,D))[:L]+.15*fftconvolve(.8*x+z,room(.38,21+c))[:L])
o=np.stack(out,1); o=np.tanh(o/np.abs(o).max()*1.1); fade=int(2*SR); o[-fade:]*=np.linspace(1,0,fade)[:,None]**2; o*=10**(-3.5/20)/np.abs(o).max(); sf.write('sketch.wav',o,SR,subtype='PCM_24')
