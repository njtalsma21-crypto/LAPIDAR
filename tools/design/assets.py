"""The rendered shares (jobs.txt) become the plugin's pictures and the table of places: python3 assets.py DIR_WITH_THE_EXR_FILES
   panel.jpg (nothing chosen, no knobs, no bar), lit*.jpg (pieces of it with everything alight; k0 k1 n0 s0 are later shares laid over the first ones), t1.jpg t2.jpg (the switches the other ways), knob0..2 (48 places of the turn in a sheet: colour + cover), bar.png"""
import OpenEXR,cv2,numpy as np,sys,glob,os,math,maps as Q
from PIL import Image
HERE=os.path.dirname(os.path.abspath(__file__)); RES=HERE+'/../../res/gui/'; SRC=sys.argv[1]; os.makedirs(RES,exist_ok=True); K=2; W,H=1500*K,960*K; SIX=os.environ.get('SIXTIES')=='1'; PRE='s60_' if SIX else ''      # SIXTIES=1: the drive-in (jobs s_...)
def exr(n):
    n='s_'+n if SIX else n; f=[p for p in glob.glob(SRC+'/**/*.exr',recursive=True) if os.path.basename(p)==n+'.exr'][0]; ch=OpenEXR.File(f).channels(); a=ch['RGBA'].pixels if 'RGBA' in ch else np.dstack([ch['RGB'].pixels,np.ones(ch['RGB'].pixels.shape[:2])]); return np.nan_to_num(a).astype('f4')
JOBS={l.split()[0]:l.split() for l in open(HERE+'/jobs.txt') if l.strip()}; JOBS={k[2:]:v for k,v in JOBS.items() if k.startswith('s_')} if SIX else JOBS
def lay(z,n,soft=8):      # a share onto the picture, its edges fading into what is there
    j=JOBS[n]; x,y,w,h=[int(float(v)*K) for v in j[4:8]]; a=exr(n)[...,:3]; h,w=min(a.shape[0],H-y),min(a.shape[1],W-x); a=a[:h,:w]; e=soft*K
    rx=np.clip(np.minimum(np.where(x>0,(np.arange(w)+.5)/e,1),np.where(x+w<W-1,(w-np.arange(w)-.5)/e,1)),0,1); ry=np.clip(np.minimum(np.where(y>0,(np.arange(h)+.5)/e,1),np.where(y+h<H-1,(h-np.arange(h)-.5)/e,1)),0,1); m=(ry[:,None]*rx[None])[...,None].astype('f4'); z[y:y+h,x:x+w]=z[y:y+h,x:x+w]*(1-m)+a*m
def base():      # the twelve tiles, weighted over their overlaps
    z=np.zeros((H,W,3),'f4'); s=np.zeros((H,W,1),'f4')
    for r in range(3):
        for c in range(4):
            n='b%d%d'%(r,c); x,y=[int(float(v)*K) for v in JOBS[n][4:6]]; a=exr(n)[...,:3]; h,w=min(a.shape[0],H-y),min(a.shape[1],W-x); f=lambda n_,lo,hi: np.minimum(np.where(lo,(np.arange(n_)+.5)/64,1),np.where(hi,(n_-np.arange(n_)-.5)/64,1)).clip(1e-4,1); m=(f(h,y>0,r<2)[:,None]*f(w,x>0,c<3)[None])[...,None].astype('f4'); z[y:y+h,x:x+w]+=a[:h,:w]*m; s[y:y+h,x:x+w]+=m
    return z/np.maximum(s,1e-6)
yy,xx=np.mgrid[0:H,0:W].astype('f4')/K
def smoke():      # as in post.py
    k=K; w1=Q.field((H,W),420*k,150*k,1,4); w2=Q.field((H,W),300*k,120*k,2,4); mx=((xx+95*w1)*k).astype('f4'); my=((yy+60*w2)*k).astype('f4'); n=Q.field((H,W),330*k,70*k,3,5,.52); n=cv2.remap(n,mx,my,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REFLECT); s=np.clip(.30+.36*n,0,1)**1.7*np.clip(1-(yy-120)/360,0,1)*(1-.75*np.exp(-((yy-94)/70)**2)*(xx>455)); c=np.clip((xx-300)/900,0,1)[...,None]; return s[...,None]*(np.array([.105,.105,.095])*(1-c)+np.array([.030,.105,.105])*c)*.62
VIG=(1-.30*np.clip(np.hypot((xx-750)/900,(yy-480)/640)-.45,0,1)**1.5)[...,None].astype('f4'); SMOKE=smoke().astype('f4'); GRAIN=np.random.default_rng(1).normal(0,.006,(H,W,1)).astype('f4')
def curve(z): A,B,C,D,E=2.51,.03,2.43,.59,.14; z=np.maximum(z,0); o=np.clip((z*(A*z+B))/(z*(C*z+D)+E),0,1); return np.where(o<=.0031308,o*12.92,1.055*np.maximum(o,1e-9)**(1/2.4)-.055)
def film(z): br=np.clip(z-.85,0,6); z=z+sum(cv2.GaussianBlur(br,(0,0),s*K)*a for s,a in ((3,.16),(11,.13),(38,.10),(100,.06)))+(0 if SIX else SMOKE); return (np.clip(curve(z*VIG)+GRAIN,0,1)*255+.5).astype('u1')
def jpg(a,n,q=90): Image.fromarray(a).save(RES+PRE+n+'.jpg',quality=q,subsampling=0 if q>88 else 2)
def cut(a,n,x,y,w,h,q=90): jpg(a[y*K:(y+h)*K,x*K:(x+w)*K],n,q)
PLATES=[(41,601,1458,621),(41,763,1458,784),(43,808,201,920),(219,808,331,920),(353,808,467,920)]
def leather(z):      # the drive-in: where the rolls of the leather come up through a green plate, the plate is painted over it
    m=np.zeros(z.shape[:2],'u1'); a=z.astype('f4'); red=((a[...,0]>1.25*a[...,1]+6)&(a[...,0]>1.25*a[...,2]+6)&(a[...,0]>45)).astype('u1')
    for x0,y0,x1,y1 in PLATES: m[y0*K:y1*K,x0*K:x1*K]=red[y0*K:y1*K,x0*K:x1*K]
    n,l,st,_=cv2.connectedComponentsWithStats(m); keep=np.zeros(n,bool); keep[1:]=st[1:,4]>14; m=cv2.dilate(keep[l].astype('u1')*255,np.ones((5,5),'u1')); print('leather over plates:',[(int(q[0]//K),int(q[1]//K),int(q[4])) for q in st[1:] if q[4]>14]); return cv2.inpaint(z,m,5,cv2.INPAINT_TELEA)
ONLY=sys.argv[2:]      # knobs, bar: only these
def clean(z): m=np.zeros(z.shape[:2],'u1'); cv2.circle(m,(18,1127),9,255,-1); return cv2.inpaint(z,m,5,cv2.INPAINT_TELEA)      # (the end of a rope, a black dot on the flower)
if ONLY==['corner']:
    old=np.asarray(Image.open(RES+'panel.jpg').convert('RGB')).astype('f4'); out=[]
    for n in ('n0','n1'):
        z=np.zeros((H,W,3),'f4'); x,y,w,h=1086*K,796*K,394*K,140*K; a=exr(n)[...,:3]; z[:]=a.mean((0,1)); z[y:y+h,x:x+w]=a[:h,:w]; q=film(z).astype('f4'); e=np.minimum(np.minimum(np.arange(w),w-1-np.arange(w))[None],np.minimum(np.arange(h),h-1-np.arange(h))[:,None])/(16*K); m=np.clip(e,0,1)[...,None]; o=old.copy(); o[y:y+h,x:x+w]=old[y:y+h,x:x+w]*(1-m)+q[y:y+h,x:x+w]*m; out.append((o+.5).astype('u1'))
    jpg(out[0],'panel',90); cut(out[1],'lit2',1092,812,330,120); sys.exit()
if ONLY==['strings']:      # only the plate of STRINGS (q0, t1, t2), laid over the finished panel
    def part(n,x,y,w,h):
        z=np.zeros((H,W,3),'f4'); a=exr(n)[...,:3]; z[:]=a.mean((0,1)); z[y*K:(y+h)*K,x*K:(x+w)*K]=a[:h*K,:w*K]; return film(z)
    x,y,w,h=336*K,796*K,150*K,140*K; o=np.asarray(Image.open(RES+'panel.jpg').convert('RGB')).astype('f4'); q=part('q0',336,796,150,140).astype('f4'); e=np.minimum(np.minimum(np.arange(w),w-1-np.arange(w))[None],np.minimum(np.arange(h),h-1-np.arange(h))[:,None])/(8*K); m=np.clip(e,0,1)[...,None]; print('beside the old panel:',np.abs(o[y:y+h,x:x+w]-q[y:y+h,x:x+w]).mean((0,1)).round(1)); o[y:y+h,x:x+w]=o[y:y+h,x:x+w]*(1-m)+q[y:y+h,x:x+w]*m; jpg((o+.5).astype('u1'),'panel',90)
    cut(part('t1',30,796,450,140),'t1',30,796,450,140); cut(part('t2',336,796,150,140),'t2',336,796,150,140); sys.exit()
if not ONLY: b=base(); [lay(b,n) for n in ('k0','k1','n0','s0') if glob.glob(SRC+'/**/%s.exr'%(('s_' if SIX else '')+n),recursive=True)]; p=leather(film(b)) if SIX else clean(film(b)); jpg(p,'panel',89)
if not ONLY: l=b.copy(); [lay(l,n) for n in ('j0','j1','l0','n1')+(() if SIX else ('t1',))]; q=leather(film(l)) if SIX else film(l); cut(q,'lit0',450,392,1050,180); cut(q,'lit1',480,870,568,74); cut(q,'lit2',1092,812,330,120); SIX or cut(q,'t1',30,796,450,140)
if not ONLY and not SIX: l=b.copy(); lay(l,'t2'); q=leather(film(l)) if SIX else film(l); cut(q,'t2',336,796,150,140)
def sprite(a,c,v):      # premultiplied colour and cover; what is not the thing itself is its shadow
    c=np.clip(c[...,3:4],0,1); s=np.clip((a[...,3:4]-c)/np.maximum(1-c,1e-3),0,1)*(c<.995); col=curve(a[...,:3]/np.maximum(c,.02)*v)*c; return np.clip(col,0,1),np.clip(c+(1-c)*(1-(1-s)**.45),0,1)
for k in range(3):
    if not glob.glob(SRC+'/**/%sknob%d_47.exr'%('s_' if SIX else '',k),recursive=True): continue
    S=120*K; C=np.zeros((6*S,8*S,3),'f4'); A=np.zeros((6*S,8*S,1),'f4')
    for f in range(48):
        c,al=sprite(exr('knob%d_%02d'%(k,f))[:S,:S],exr('knob%d_%02d_c'%(k,f))[:S,:S],.97); e=np.minimum(np.arange(S),S-1-np.arange(S)); m=np.clip(np.minimum(e[:,None],e[None])/(5*K),0,1)[...,None]; al=al*m; c=np.minimum(c*m,al); y,x=f//8*S,f%8*S; C[y:y+S,x:x+S]=c; A[y:y+S,x:x+S]=al
    jpg((C*255+.5).astype('u1'),'knob%d'%k,86); al=(A[...,0]*255+.5).astype('u1'); al=np.where(al>250,255,al//3*3).astype('u1'); Image.fromarray(al,'L').save(RES+PRE+'cover%d.png'%k,optimize=True)
a,c=exr('bar'),exr('bar_c'); a,c=a[:,:240],c[:,:240]; col,al=sprite(a,c,.97); hard=np.clip(c[...,3:4],0,1); yy_=np.arange(430)/K+205; f=np.clip(np.minimum((yy_-268)/6,(390-yy_)/6),0,1)[:,None]*np.clip((236-np.arange(240))/60,0,1)[None]; al=np.maximum(hard,np.clip((al-.14)/.86,0,1)*(1-hard)*f[...,None]*1.1+hard).clip(0,1); col=np.minimum(col,al); e=np.minimum(np.arange(240),239-np.arange(240)); v=np.minimum(np.arange(430),429-np.arange(430)); m=np.clip(np.minimum(v[:,None],e[None])/12,0,1)[...,None]; al=al*np.maximum(m,(c[...,3:4]>.5)); col=np.where(al>0,col/np.maximum(al,1e-3),0); Image.fromarray((np.clip(np.dstack([col,al]),0,1)*255+.5).astype('u1'),'RGBA').save(RES+PRE+'bar.png',optimize=True)
