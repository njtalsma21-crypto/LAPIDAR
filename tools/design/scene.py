"""The bar: an old steel guitar of cast aluminium on a varnished counter, a neon sign, the titles of a jukebox, and its front of engine-turned metal with the knobs.
   python3 scene.py OUT.exr PERCENT SAMPLES WHAT [x y w h]   places in panel points (1500 x 960)
   WHAT: full (as it looks in use), base (no knobs, no bar of steel, nothing chosen), lit (all keys and titles alight), t1 t2 (the switches the other ways), bar, knob0..2 (alone, clear around them; knobs: every place of the turn, OUT_00.exr ...)"""
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from kit import *
from mathutils import Vector
from scipy.interpolate import splprep,splev
from PIL import Image,ImageDraw,ImageFont
OUT,pct,spp,WHAT=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4]; FULL=WHAT=='full'; LIT=WHAT=='lit'; fine=pct>70; rnd=random.Random(5); HERE=os.path.dirname(os.path.abspath(__file__)); FT=HERE+'/fonts/'
_U=U
def U(px,py,z=0.): return (*_U(px,py,z),z)
NEON=(.030,.80,.70); NEONH=(.20,1.,.90); CREAM=(.86,.76,.54)
WZ,EZ=-.62,.10      # the counter; the front with the knobs
lin=lambda h:tuple((lambda c:c/12.92 if c<=.04045 else ((c+.055)/1.055)**2.4)(int(h[i:i+2],16)/255) for i in(0,2,4))
font=lambda n,s:ImageFont.truetype(FT+n+'.ttf',max(4,int(round(s))))
def words(w,h,k,items,fn='Josefin-Bold'):      # white on black, w x h points, k pixels a point; items: x y text size spacing [font] [anchor l m r]
    im=Image.new('L',(int(w*k),int(h*k)),0); d=ImageDraw.Draw(im)
    for it in items:
        x,y,t,sz,sp=it[:5]; f=font(it[5] if len(it)>5 else fn,sz*k); L=[d.textlength(c,font=f)+sp*k for c in t]; tot=sum(L)-sp*k; an=it[6] if len(it)>6 else 'm'; cx=x*k-(tot/2 if an=='m' else tot if an=='r' else 0)
        for c,l in zip(t,L): d.text((cx,y*k),c,font=f,fill=255,anchor='ls'); cx+=l
    return np.asarray(im,'f4')/255
def sheetpx(x0,y0,x1,y1,z,m,nx=24,ny=6,name='sheet'):      # lies on the panel exactly over these points
    xs,ys=np.linspace(x0,x1,nx),np.linspace(y1,y0,ny); V=np.array([[(*U(x,y,z)[:2],z) for x in xs] for y in ys]); return grid(V,m,name,cu=np.repeat(((xs-x0)/(x1-x0))[None],ny,0),cv=np.repeat(((y1-ys)/(y1-y0))[:,None],nx,1))
def spl(P,n=200,closed=False): P=np.array(P,float); P=np.vstack([P,P[:1]]) if closed else P; t,_=splprep(P.T,s=0,per=closed,k=min(3,len(P)-1)); return np.array(splev(np.linspace(0,1,n,endpoint=not closed),t)).T
def tube(P,r,m,name='tube',closed=False,n=14,par=None,cap=False,**at):
    P=np.asarray(P,'f8'); D=(np.roll(P,-1,0)-np.roll(P,1,0)) if closed else np.gradient(P,axis=0); D/=np.linalg.norm(D,axis=1)[:,None]+1e-9; N=np.zeros_like(P); v=np.array([.01,.02,1.])
    for i in range(len(P)): v=v-D[i]*v.dot(D[i]); v/=np.linalg.norm(v)+1e-9; N[i]=v
    B=np.cross(D,N); a=np.linspace(0,2*pi,n,endpoint=False); r=np.broadcast_to(np.asarray(r,'f8'),len(P)).copy()
    if cap: r[0]=r[-1]=.001
    V=P[:,None]+r[:,None,None]*(N[:,None]*np.cos(a)[None,:,None]+B[:,None]*np.sin(a)[None,:,None]); l=np.concatenate([[0],np.cumsum(np.linalg.norm(np.diff(P,axis=0),axis=1))])
    if closed: V=np.concatenate([V,V[:1]]); l=np.append(l,l[-1]+np.linalg.norm(P[0]-P[-1]))
    return grid(V,m,name,True,par=par,gx=np.repeat(l[:,None],n,1),gy=np.repeat(a[None],len(l),0),**at)
def turn(prof,m,x=0,y=0,z=0,n=64,par=None,rot=(0,0,0),flute=None,name='turned',sharp=35): return link(lathe([(max(a,.0004),b) for a,b in prof],m.m if isinstance(m,M) else m,n,None,sharp,flute),name,None,(x,y,z),rot,par=par)
def bar(x,y,z,w,d,h,m,bev=.01,rot=(0,0,0),par=None): return box(x,y,z,w,d,h,m.m if isinstance(m,M) else m,bev,rot,par)
def cap(x,y,z,r,m,rot=0.,dome=.02,n=40):      # a round face that carries a picture
    q=np.linspace(0,1,8); t=np.linspace(0,2*pi,n,endpoint=False); X=r*q[:,None]*np.cos(t)[None]; Y=r*q[:,None]*np.sin(t)[None]; V=np.stack([X,Y,np.repeat((dome*(1-q**2))[:,None],n,1)],-1)[::-1]; o=grid(V,m,'cap',True,cu=((X/r+1)/2)[::-1],cv=((Y/r+1)/2)[::-1]); o.location=(x,y,z); o.rotation_euler=(0,0,rot); return o
# ================================================================ metals and the rest
def metal(name,base,dark,ro,worn=.5,scr=.06,sc=3.,pits=0.):
    m=M(name); n=m.noise(sc,det=9,ro=.70); w=m.rng(n,.42,.72,0,worn); a=m.noise(34,(1,7,1),det=5,ro=.7); b=m.noise(26,(8,1,1),det=5,ro=.7); h=m.op('ADD',a,b); nr=m.bump(h,scr,.003)
    if pits: nr=m.bump(m.noise(58,det=4,ro=.7),pits,.010,nr)
    c=m.mix(w,base,dark); c=m.mix(m.rng(m.noise(sc*4.5,det=7,ro=.72),.61,.78,0,.5),c,tuple(v*.28 for v in dark)); m.set(Base_Color=c,Metallic=1.,Roughness=m.op('ADD',m.rng(m.noise(sc*2,det=8,ro=.68),.3,.72,*ro),m.op('MULTIPLY',w,.16)),Normal=nr); return m
CHROME=metal('chrome',(.62,.63,.645),(.40,.39,.37),(.04,.16),.35,.05); CHROMEW=metal('chromeworn',(.58,.58,.58),(.34,.32,.29),(.07,.22),.5,.07); NICKEL=metal('nickel',(.66,.62,.55),(.36,.31,.24),(.13,.30),.6,.06); STEEL=metal('steelbar',(.70,.70,.70),(.50,.49,.47),(.03,.11),.25,.045,2.2); BRASS=metal('brass',(.62,.42,.17),(.24,.15,.06),(.16,.34),.6,.05)
CAST=metal('cast',(.56,.55,.525),(.27,.255,.23),(.20,.40),.75,.10,1.5,.22)      # sand-cast aluminium, ninety years old
BLK=M('black'); BLK.set(Base_Color=(.0045,.0045,.0050),Roughness=.4); VOID=M('void'); VOID.set(Base_Color=(.0012,.0012,.0013),Roughness=.8)
BONE=M('bone'); BONE.set(Base_Color=BONE.mix(BONE.rng(BONE.noise(3,det=7),.35,.7),(.62,.53,.36),(.42,.32,.18)),Roughness=.32,Coat_Weight=.3)
def bakelite(name,k,a=(.050,.0105,.0060),b=(.0105,.0035,.0028)):      # oxblood, marbled
    m=M(name); g=m.n('TexCoord').outputs['Object']; mv=m.n('VectorMath',operation='ADD'); mv.inputs[1].default_value=(k*7.1,k*3.3,k); m.L(g,mv.inputs[0]); v=mv.outputs[0]; n=m.noise(2.4,(1,1.7,1),det=8,ro=.62,dist=1.6,vec=v); m.set(Base_Color=m.mix(m.rng(n,.36,.66),a,b),Roughness=m.rng(m.noise(5,det=7,vec=v),.3,.7,.12,.32),Coat_Weight=.5,Coat_Roughness=.07,Normal=m.bump(m.noise(48,(1,6,1),det=4,vec=v),.05,.003)); return m
def lit(name,k=9.,c=NEON): m=M(name); m.set(Base_Color=(.02,.10,.10),Roughness=.1,Emission_Color=c,Emission_Strength=k); return m
# ================================================================ the counter: old mahogany under many coats of varnish
def counter():
    x0,y0,x1,y1=-30,-30,1530,600; k=2 if fine else 1; w,h=(x1-x0)*k,(y1-y0)*k; X,Y=np.meshgrid(np.arange(w,dtype='f4')/k+x0,np.arange(h,dtype='f4')/k+y0); f=lambda a,b,s,o=4,r=.55:Q.field((h,w),a*k,b*k,900+s,o,r); r=np.random.default_rng(3)
    pl=((Y>268).astype('f4')+(Y>505)); wob=Y+13*f(420,110,1,3)+pl*137; g=.5+.5*np.sin(2*pi*(wob/30+1.3*f(560,60,2,4))); fi=f(260,2.0,3,3,.6); po=Q.lines((h,w),int(w*h/k**2/60),26*k,4,.012,1,.1); t=np.clip(.46+.24*(g-.5)+.13*fi+.13*f(400,60,5,3),0,1)
    curl=.5+.5*np.sin(2*pi*(X/23+.9*f(90,150,8,3)+Y/210)); curl=curl*np.clip(.55+.5*f(230,120,9,3),0,1); t=np.clip(t+.095*(curl-.35),0,1); c=Q.ramp(t,[(0,(.026,.0085,.0032)),(.35,(.090,.031,.0100)),(.68,(.205,.080,.0250)),(1,(.360,.170,.058))]); c=Q.lerp(c,(.010,.0035,.002),np.clip(po*.55,0,1)); jo=np.minimum(np.abs(Y-268),np.abs(Y-505)); c*=(1-.85*np.exp(-(jo/1.3)**2))[...,None]
    ring=np.zeros((h,w),'f4')      # where the glasses stood
    for cx,cy,R,s,a in ((610,246,47,2.6,.9),(655,222,47,2.0,.55),(1392,232,44,2.4,.8),(1010,500,52,2.2,.5),(24,500,50,2.4,.7),(1250,214,40,1.6,.4)):
        d=np.hypot(X-cx,Y-cy); an=np.arctan2(Y-cy,X-cx); ring=np.maximum(ring,a*np.exp(-((d-R-1.2*np.sin(3*an+cx))/s)**2)*np.clip(.62+.5*np.sin(an+cx)+.30*np.sin(5*an),0.05,1))
    c=Q.lerp(c,(.21,.135,.080),np.clip(ring*.50,0,1)); sc=Q.lines((h,w),150,60*k,6,1.6,1,.1); c=Q.lerp(c,(.16,.075,.035),sc*.28); sm=np.clip(.5+.32*f(190,120,7,5),0,1)
    m=M('counter'); col,_=m.picture(c,True); _,q=m.picture(np.stack([np.clip(.5+.10*fi-.35*po,0,1),sm,np.clip(ring+.6*sc,0,1)],-1)); m.set(Base_Color=col,Roughness=.36,Normal=m.bump(q[0],.25,.010),Coat_Weight=1.,Coat_Roughness=m.op('ADD',m.rng(q[1],.15,.85,.05,.21),m.op('MULTIPLY',q[2],.22)),Coat_IOR=1.5); m.L(m.bump(m.noise(1.6,det=3),.05,.06),m.b.inputs['Coat Normal']); sheetpx(x0,y0,x1,y1,WZ,m,40,20,'counter')
counter()
# ================================================================ the sign
SB=(462,12,1490,176); TZ=WZ+.42
def sign():
    a,b=U(SB[0],SB[1],WZ+.2),U(SB[2],SB[3],WZ+.2); cx,cy,w,h=(a[0]+b[0])/2,(a[1]+b[1])/2,b[0]-a[0],a[1]-b[1]
    k=2 if fine else 1; W,H=int(w*100*k),int(h*100*k); fd=lambda p,q,s:Q.field((H,W),p*k,q*k,300+s,4); yy,xx=np.mgrid[0:H,0:W].astype('f4'); e=np.minimum(np.minimum(xx,W-xx),np.minimum(yy,H-yy))/k; ch=np.clip((np.exp(-e/6)*1.3+.30*fd(46,40,1)+.18*fd(9,8,2)-1.02)*6,0,1); c=np.ones((H,W,3),'f4')*np.array((.0060,.0085,.0105),'f4')*(1+.25*fd(200,120,3))[...,None]; c=Q.lerp(c,(.085,.032,.014),ch)
    m=M('enamel sign'); col,_=m.picture(c,True); _,q=m.picture(np.stack([ch,np.clip(.5+.3*fd(120,90,5),0,1),ch],-1)); m.set(Base_Color=col,Roughness=m.op('ADD',m.rng(q[1],.1,.9,.08,.24),m.op('MULTIPLY',q[0],.5)),Coat_Weight=m.op('SUBTRACT',1.,q[0]),Coat_Roughness=.07,Normal=m.bump(q[0],-.35,.02))
    o=flat([rrect(-w/2,-h/2,w/2,h/2,.12)],.20,.03,BLK,'signbox',seg=5); o.location=(cx,cy,WZ+.10); xs,ys=np.linspace(-w/2+.05,w/2-.05,30),np.linspace(-h/2+.05,h/2-.05,6); V=np.array([[(cx+x,cy+y,WZ+.203) for x in xs] for y in ys]); grid(V,m,'signface',cu=np.repeat(((xs+w/2)/w)[None],6,0),cv=np.repeat(((ys+h/2)/h)[:,None],30,1))
    o=flat([rrect(-w/2-.03,-h/2-.03,w/2+.03,h/2+.03,.15),rrect(-w/2+.05,-h/2+.05,w/2-.05,h/2-.05,.08)[::-1]],.10,.035,CHROMEW,'signrim',seg=6); o.location=(cx,cy,WZ+.20)
    for sx in (-1,1):
        for sy in (-1,1): screw(cx+sx*(w/2-.14),cy+sy*(h/2-.14),WZ+.205,.055)
def screw(x,y,z,r,m=None):
    a=np.linspace(.12,1.42,8); turn([(r,0),(r,.12*r)]+[(r*math.cos(q)**.8,.12*r+.38*r*math.sin(q)) for q in a],m or CHROMEW,x,y,z,32); bar(x,y,z+.50*r,r*1.7,r*.24,r*.12,VOID,0,(0,0,rnd.uniform(0,3)))
sign()
TUBE=M('neontube'); TUBE.set(Base_Color=(.6,.9,.9),Roughness=.06,Emission_Color=TUBE.mix(TUBE.at('co'),NEON,NEONH),Emission_Strength=TUBE.op('MULTIPLY',TUBE.at('co'),7.6)); GOFF=M('neonoff'); GOFF.set(Base_Color=(.10,.17,.165),Roughness=.08,Coat_Weight=1.,Coat_Roughness=.03,Alpha=.75); PAINT=M('blockout'); PAINT.set(Base_Color=(.007,.007,.0075),Roughness=.45); GLAS=M('standoff'); GLAS.set(Base_Color=(.20,.26,.25),Roughness=.08,Coat_Weight=1.)
def rounded(P,r,n=9,closed=False):      # a line with round bends, as the glass is bent
    P=[np.array(p,float) for p in P]; o=[]
    for i,p in enumerate(P):
        if not closed and i in (0,len(P)-1): o.append(p); continue
        a,b=P[i-1],P[(i+1)%len(P)]; u=(a-p); v=(b-p); lu,lv=np.linalg.norm(u),np.linalg.norm(v); q=min(r,lu*.48,lv*.48); s_,e=p+u/lu*q,p+v/lv*q; t=np.linspace(0,1,n)[:,None]; o+=list((1-t)**2*s_+2*t*(1-t)*p+t*t*e)
    return np.array(o)
def dense(P,step=1.6,closed=False):
    P=np.vstack([P,P[:1]]) if closed else P; l=np.concatenate([[0],np.cumsum(np.linalg.norm(np.diff(P,axis=0),axis=1))]); n=max(4,int(l[-1]/step)); t=np.linspace(0,l[-1],n,endpoint=not closed); return np.stack([np.interp(t,l,P[:,i]) for i in (0,1)],1)
def neon(P,r=.036,on=True,ends=True,hold=(.2,.8)):      # P in panel points
    P=dense(np.asarray(P,float),1.3); n=len(P); z=TZ+.012*np.sin(np.arange(n)/n*5+rnd.random()*6); W3=np.array([(*U(p[0],p[1],q)[:2],q) for p,q in zip(P,z)]); e=np.minimum(np.arange(n),n-1-np.arange(n))/ (7. if ends else .5); co=np.clip(e-.6,0,1)
    if ends:      # it dives to the board where it ends, painted black there
        for s_ in (0,-1):
            d=W3[0]-W3[3] if s_==0 else W3[-1]-W3[-4]; d/=np.linalg.norm(d)+1e-9; q=np.linspace(0,1,8)[:,None]; T=W3[s_]+d*.05*np.sin(q*pi/2)+np.array((0,0,-1.))*q**1.6*.24; tube(T,r*1.03,PAINT,'dive',n=12)
    tube(W3,r,TUBE if on else GOFF,'neon',n=12,cap=False,co=np.repeat((.05+.95*co)[:,None],12,1))
    for h in hold: i=int(h*(n-1)); p=W3[i]; turn([(.030,0),(.017,.02),(.015,.17),(.026,.20)],GLAS,p[0],p[1],WZ+.205,14); tube(np.stack([np.stack([p[0]+.046*np.cos(t),p[1]+.046*np.sin(t),0*t+p[2]-.028],-1) for t in [np.linspace(0,2*pi,18,endpoint=False)]][0]),.0045,CHROMEW,'clip',True,6)
def letter(c,x,y,w,h):      # x,y = upper left
    r=w*.46; L,R,T,B,Mi=x,x+w,y,y+h,y+h*.49
    if c=='S': return [rounded([(R,T+h*.17),(R,T),(L,T),(L,Mi),(R,Mi),(R,B),(L,B),(L,B-h*.17)],r)]
    if c=='C': return [rounded([(R,T+h*.20),(R,T),(L,T),(L,B),(R,B),(R,B-h*.20)],r)]
    if c=='O': return [rounded([(L+w*.62,T),(L,T),(L,B),(R,B),(R,T),(L+w*.80,T)],r)]
    if c=='H': return [np.array([(L,T),(L,B)]),np.array([(R,T),(R,B)]),np.array([(L+w*.17,Mi),(R-w*.17,Mi)])]
    if c=='U': return [rounded([(L,T),(L,B),(R,B),(R,T)],r)]
    if c=='L': return [rounded([(L,T),(L,B),(R,B)],w*.16)]
    if c=='P': return [rounded([(L,B),(L,T),(R,T),(R,T+h*.53),(L+w*.20,T+h*.53)],r*.92)]
    if c=='A': return [rounded([(L,B),(L,T),(R,T),(R,B)],r),np.array([(L+w*.17,T+h*.60),(R-w*.17,T+h*.60)])]
    if c=='I': return [np.array([(L+2.5,T),(L+2.5,B)])]
    if c=='E': return [rounded([(R,T),(L,T),(L,B),(R,B)],w*.16),np.array([(L+w*.17,Mi),(R-w*.16,Mi)])]
    if c=='J': return [rounded([(R,T),(R,B),(L,B),(L,B-h*.22)],r)]
    if c=='M': return [rounded([(L,B),(L,T),(L+w*.5,Mi+h*.12),(R,T),(R,B)],w*.13)]
    if c=='R': return [rounded([(L,B),(L,T),(R,T),(R,T+h*.50),(L+w*.20,T+h*.50)],r*.92),np.array([(L+w*.50,T+h*.60),(R,B)])]
    if c=='N': return [rounded([(L,B),(L,T),(R,B),(R,T)],w*.16)]
    if c=='D': return [np.vstack([rounded([(L,B),(L,T),(L+w*.45,T)],w*.10),rounded([(L+w*.46,T),(R,T),(R,B),(L+w*.20,B)],w*.50)])]      # (a straight stem and a bow: with round corners on the left it read as a U)
NAME='LAPIDAR'; NY,NW,NH,GAP=50,59,88,33; adv=lambda c:(5 if c=='I' else NW)+GAP; tot=sum(adv(c) for c in NAME)-GAP; x_=498+(626-tot)/2
for c in NAME:
    for P in letter(c,x_,NY,NW,NH): neon(P,hold=(.22,.80) if len(P)>2 else (.5,))
    x_+=adv(c)
# a palm, the moon, the sea
def frond(x0,y0,a,l,droop,n=60): t=np.linspace(0,1,n); return np.stack([x0+l*math.cos(a)*t,y0-l*math.sin(a)*t+droop*t**2.1],1)
CXP,CYP=1330,70
t=np.linspace(0,1,60); neon(np.stack([CXP-6-34*t**1.7,CYP+8+74*t],1),.031,hold=(.5,)); neon(np.stack([CXP+7-27*t**1.8,CYP+10+72*t],1),.031,hold=(.5,))
for a,l,d in ((3.02,78,46),(2.55,74,34),(1.95,46,14),(1.10,50,18),(.55,78,38),(.06,80,50)): neon(frond(CXP,CYP,a,l,d),.029,hold=(.55,))
q=np.linspace(-2.25,1.35,60); mo=np.stack([1212+25*np.cos(q),62+25*np.sin(q)],1); q2=np.linspace(1.35,-2.25,50); a0,a1=mo[-1],mo[0]; c2=(a0+a1)/2; neon(np.vstack([mo,spl([a0,(1222,70),(1219,55),a1],40)[2:]]),.027,hold=(.2,.8))
for yy_,x0,x1 in ((152,1176,1284),(152,1326,1462)): xx_=np.linspace(x0,x1,90); neon(np.stack([xx_,yy_-4.2*np.abs(np.sin((xx_-x0)/17.5))],1),.026,hold=(.3,.7))
# ================================================================ the guitar
GA=math.radians(-1.15); GC=(228.,342.)
def G(px,py,z=0.): x,y=px-GC[0],py-GC[1]; return U(GC[0]+x*math.cos(GA)-y*math.sin(GA),GC[1]+x*math.sin(GA)+y*math.cos(GA),z)
XB,LS=121.,1424.; fret=lambda n:XB+LS*2**(-n/12)
cx,cy,_=G(*GC); R=2.06
turn([(R-.02,-.60),(R,-.55),(R,-.13),(R-.02,-.06),(R-.07,-.012),(R-.13,.0),(R-.19,-.008),(R-.225,-.035),(R-.245,-.085),(R-.27,-.105),(R-.30,-.100),(R-.325,-.075),(R-.36,-.075),(R*.5,-.12),(.01,-.12)],CAST,cx,cy,0,160,name='body',sharp=60)
def etched():
    n=1500 if fine else 760; RR=172.; k=n/(2*RR); im=Image.new('L',(n,n),0); d=ImageDraw.Draw(im); im2=Image.new('L',(n,n),0); d2=ImageDraw.Draw(im2); P=lambda x,y:((x+RR)*k,(y+RR)*k); r_=random.Random(4)      # points from the middle of the body
    for i in range(34):      # rays behind the island
        a=pi+pi*(i+.5)/34; x0,y0=30,-62; d.polygon([P(x0+46*math.cos(a),y0+46*math.sin(a)),P(x0+260*math.cos(a-.018),y0+260*math.sin(a-.018)),P(x0+260*math.cos(a+.018),y0+260*math.sin(a+.018))],fill=120)
    d.ellipse([*P(30-34,-62-34),*P(30+34,-62+34)],fill=255)
    d.polygon([P(x,y) for x,y in [(-150,-62),(-150,-150),(-20,-150),(-34,-62)]],fill=0); d.polygon([P(*p) for p in [(-60,-62),(-30,-72),(0,-84),(18,-98),(30,-103),(40,-97),(50,-100),(62,-90),(84,-78),(112,-70),(150,-62)]],fill=0); 
    for i in range(26): x=-50+i*7.4; d.line([P(x,-63),P(x+6-abs(i-12)*.5,-70-max(0,24-abs(i-13)*2.6))],fill=170,width=max(1,int(.9*k)))
    for j,y in enumerate((-58,-52,-45,-37)):
        for i in range(9): x=-170+i*42+(j%2)*21+r_.uniform(-4,4); d.arc([*P(x,y-3),*P(x+36,y+7)],190,345,fill=210,width=max(1,int(1.3*k)))
    for j,y in enumerate((92,101,111,122,134,147,160)):      # the surf at the lower edge
        for i in range(8): x=-176+i*48+(j%2)*24+r_.uniform(-4,4); d.arc([*P(x,y-5),*P(x+44,y+9)],195,345,fill=235,width=max(1,int((1.3+.12*j)*k)))
    def palm(x0,y0,x1,y1,b,L,seed):      # trunk from the ground to the crown, then the fronds
        r2=random.Random(seed); T=[(x0+(x1-x0)*t+b*math.sin(pi*t),y0+(y1-y0)*t) for t in np.linspace(0,1,34)]
        for (a,b_),(c_,d_) in zip(T,T[1:]): w=1.0; q=(b_-y1)/(y0-y1+1e-6); d.line([P(a,b_),P(c_,d_)],fill=0,width=int((9.5+5*q)*k)); d.line([P(a,b_),P(c_,d_)],fill=255,width=int((5.2+4*q)*k))
        for (a,b_) in T[1:-1]: d.line([P(a-6,b_+1.4),P(a+6,b_-1.4)],fill=60,width=max(1,int(1.1*k)))
        for a,l,dr in ((2.95,1.,.62),(2.45,1.05,.42),(1.95,.85,.20),(1.35,.80,.18),(.80,1.02,.38),(.32,1.05,.55),(-.05,.80,.55),(3.25,.80,.6)):
            l*=L; Q_=[(x1+l*math.cos(a)*t,y1-l*math.sin(a)*t+dr*l*t*t) for t in np.linspace(0,1,40)]
            for i in range(3,40,2):
                (u,v),(e,f_)=Q_[i-1],Q_[i]; t=i/39; dx,dy=e-u,f_-v; h=math.hypot(dx,dy)+1e-6; dx/=h; dy/=h; ln=L*.36*math.sin(pi*min(1,t*.9+.08))**.7
                for sg in (-1,1): nx,ny=-dy*sg,dx*sg; ex,ey=u+dx*ln*.62+nx*ln*.62,v+dy*ln*.62+ny*ln*.62+ln*.34; d.polygon([P(u,v),P(u+dx*1.7,v+dy*1.7),P(ex,ey)],fill=255)
            d.line([P(*q) for q in Q_],fill=255,width=max(1,int(1.3*k)))
        for q in ((-4,3),(3,4),(0,7)): d.ellipse([*P(x1+q[0]-3.6,y1+q[1]-3.6),*P(x1+q[0]+3.6,y1+q[1]+3.6)],fill=255,outline=0)
    palm(-122,-46,-84,-112,-8,60,1); palm(108,150,122,-20+0,16,0.01,2) if 0 else None
    for t,x,y in (('TONE',-65,103.5),('VOLUME',77,103.5)):
        f_=font('Josefin-Bold',15.5*k); w_=sum(d.textlength(c_,font=f_)+1.6*k for c_ in t)/k; d.rounded_rectangle([*P(x-w_/2-8,y-16),*P(x+w_/2+7,y+5)],3*k,fill=0,outline=235,width=max(1,int(1.*k))); q_=P(x-w_/2+.8,y)
        d2.rounded_rectangle([*P(x-w_/2-7,y-15),*P(x+w_/2+6,y+4)],3*k,fill=255); u_=q_[0]
        for c_ in t: d.text((u_,q_[1]),c_,font=f_,fill=255,anchor='ls'); u_+=d.textlength(c_,font=f_)+1.6*k
    z=np.asarray(im,'f4')/255; f=lambda a,s_:Q.field((n,n),a*k,a*k,2600+s_,4); yy,xx=np.mgrid[0:n,0:n].astype('f4'); r=np.hypot(xx-n/2,yy-n/2)/k; line=np.clip(1.4-np.abs(r-164.5),0,1)*.9+np.clip(.9-np.abs(r-160),0,1)*.7; z=np.maximum(z*(r<158),line)
    rub=np.clip(.55+.42*f(70,1)+.18*f(9,2),0,1); z=z*(.62+.38*rub); tar=np.clip(.38+.30*f(95,3)+.17*f(12,4),0,1); sc=Q.lines((n,n),190,46*k,9,1.5,1,.1); g=np.clip(f(5,6)-1.5,0,1)
    c=Q.lerp(np.ones((n,n,3),'f4')*np.array((.40,.375,.33),'f4'),(.17,.12,.070),tar*.75); c=Q.lerp(c,(.86,.84,.78),z); c=Q.lerp(c,(.05,.035,.022),g*.8); c=Q.lerp(c,(.70,.69,.66),sc*.25); bl=np.asarray(im2,'f4')/255*(1-np.asarray(im,'f4')/255); tx=np.asarray(im2,'f4')/255*(np.asarray(im,'f4')/255); c=Q.lerp(c,(.0065,.0065,.007),bl); c=Q.lerp(c,CREAM,tx); z=np.maximum(z*(1-bl),tx); mt_=1-np.clip(bl+tx,0,1)
    m=M('etched'); col,_=m.picture(c,True); _,q=m.picture(np.stack([z,tar,mt_],-1)); m.set(Base_Color=col,Metallic=m.op('MULTIPLY',q[2],m.rng(q[0],0,1,1.,.35)),Roughness=m.op('ADD',m.rng(q[1],0,1,.13,.33),m.op('MULTIPLY',q[0],.34)),Normal=m.bump(q[0],-.25,.010)); cap(cx,cy,-.078,1.715,m,-GA,.012,180)
etched()
for q in range(4): a=math.radians((38,142,218,322)[q]); screw(cx+(R-.13)*math.cos(a),cy+(R-.13)*math.sin(a),-.012,.062)
def half(px): return 62-(px-446)*.0072      # half the width of the neck
def neck():
    zf=.045; xs=np.linspace(380,1570,90); P=[]; prof=[(-1.0,-.52),(-1.0,-.05),(-.985,-.005),(-.955,.012),(-.93,.014)]      # the cast rails
    for sg in (-1,1): V=np.array([[(*G(x,GC[1]+sg*half(x)*abs(u)*1.0,0)[:2],z) for x in xs] for u,z in prof]); grid(V if sg<0 else V[::-1],CAST,'rail')
    k=2.4 if fine else 1.2; x0,x1=432,1570; w,h=int((x1-x0)*k),int(116*k); X,F=np.meshgrid(np.linspace(x0,x1,w,dtype='f4'),np.linspace(-1,1,h,dtype='f4')); f=lambda a,b,s,o=4,r=.55:Q.field((h,w),a*k,b*k,500+s,o,r)
    wear=np.zeros((h,w),'f4')      # black paint, gone where the bar has slid for ninety years
    for j in range(6): wear+=np.exp(-((F-(-.76+.304*j))/.085)**2)
    d=np.full((h,w),99.,'f4')
    for n in range(0,26): d=np.minimum(d,np.abs(X-fret(n)))
    mid=.55+.45*np.exp(-((X-900)/330)**2); b=np.clip((.42*wear*mid+.62*np.exp(-d/4.5)+.34*f(70,16,1)+.20*f(9,5,2)+.30*(np.abs(F)>.93)-.60)*3.2,0,1); sc=Q.lines((h,w),420,70*k,7,.03,1,.1); b=np.clip(b+.55*sc*(wear>.4),0,1); g=np.clip(.5+.3*f(60,20,4),0,1)
    c=Q.lerp(np.ones((h,w,3),'f4')*np.array((.0085,.0085,.0090),'f4'),(.46,.45,.42),b); c=Q.lerp(c,(.050,.040,.028),np.clip(np.exp(-np.abs(d-4.6)/1.6)*.55*g,0,1))
    dots=np.zeros((h,w),'f4'); py=F*58
    for n in (3,5,7,9,12,15,17,19,21,24):
        q=(fret(n)+fret(n-1))/2
        for o in ((0,) if n%12 else (-19,19)): dots=np.maximum(dots,np.clip((9.5 if n<20 else 7.)-(np.abs(X-q)*1.25+np.abs(py-o)),0,1))
    dots*=np.clip(1.25-1.1*b*(f(8,8,9)>-.2),0,1); pl_=np.clip(.5+.5*f(7,5,11,2),0,1); c=c*(1-dots[...,None])+Q.lerp(np.ones((h,w,3),'f4')*np.array((.40,.62,.58),'f4'),(.78,.66,.58),pl_)*dots[...,None]; mt=b*(1-dots)
    m=M('fretboard'); col,_=m.picture(c,True); _,q=m.picture(np.stack([mt,g,np.clip(1-mt*.7+dots*.3,0,1)*.8],-1)); m.set(Base_Color=col,Metallic=q[0],Roughness=m.op('ADD',m.rng(q[1],0,1,.20,.42),0.),Normal=m.bump(q[2],.30,.012),Specular_IOR_Level=.4)
    xs=np.linspace(x0,x1,100); us=np.linspace(-.945,.945,9)[::-1]; V=np.array([[(*G(x,GC[1]+u*half(x),zf)[:2],zf) for x in xs] for u in us]); grid(V,m,'fretboard',cu=np.repeat(((xs-x0)/(x1-x0))[None],9,0),cv=np.repeat((.5-us/2)[:,None],100,1))
    a=[G(432,GC[1]+s_*60*.945,0) for s_ in (-1,1)]; grid(np.array([[(p[0],p[1],-.1) for p in a[::-1]],[(p[0],p[1],zf) for p in a[::-1]]]),CAST,'end')
    for n in range(0,25):
        x=fret(n); a,b_=G(x,GC[1]-half(x)*.95,zf),G(x,GC[1]+half(x)*.95,zf); y=np.linspace(0,1,14); P=np.outer(1-y,a)+np.outer(y,b_); P[:,2]=zf+.012; tube(P,.026,CAST if n else BONE,'fret',n=10)
neck()
# ---- the bridge: a cast block, a bar of steel, six ball ends
SY=[-46+18.4*k for k in range(6)]
def block(px0,py0,px1,py1,z0,z1,m,bev=.03,r=.05,name='block'):
    a,b=G(px0,py0,z1),G(px1,py1,z1); w,h=b[0]-a[0],a[1]-b[1]; o=flat([rrect(-w/2,-h/2,w/2,h/2,r)],z1-z0,bev,m,name,seg=5); o.location=((a[0]+b[0])/2,(a[1]+b[1])/2,(z0+z1)/2); o.rotation_euler=(0,0,-GA); return o
block(62,GC[1]-66,142,GC[1]+66,-.06,.13,NICKEL,.035,.10); block(74,GC[1]-60,98,GC[1]+60,.12,.20,NICKEL,.03,.03)
a,b=G(XB,GC[1]-58,.2),G(XB,GC[1]+58,.2); y=np.linspace(0,1,20); P=np.outer(1-y,a)+np.outer(y,b); P[:,2]=.215; tube(P,.062,STEEL,'saddle',n=24,cap=True)
for sg in (-1,1): p=G(131,GC[1]+sg*51,.13); screw(p[0],p[1],.13,.055)
ZS=.300
STR=M('string'); STR.set(Base_Color=(.62,.61,.59),Metallic=1.,Roughness=.18)
def winding(name,pitch):
    m=M(name); w=m.op('SINE',m.op('ADD',m.op('MULTIPLY',m.at('gx'),2*pi/pitch),m.at('gy'))); m.set(Base_Color=m.mix(m.rng(w,-1.,-.1),(.14,.13,.115),m.mix(m.rng(m.noise(5,det=6),.45,.75,0,.7),(.60,.57,.51),(.30,.26,.21))),Metallic=1.,Roughness=.24,Normal=m.bump(w,.9,.012)); return m
WD=winding('wound',.030); rs=(.0270,.0230,.0190,.0150,.0125,.0105)
for k in range(6):
    y0=GC[1]+SY[k]; y1=GC[1]+SY[k]*.93; P=[G(84,y0,.225),G(98,y0,.25),G(112,y0,.285)]; Z=[.225,.25,.283]; xs=np.concatenate([np.linspace(121,440,40),np.linspace(450,1575,140)]); L_=[(*G(x,y0+(y1-y0)*(x-121)/1454,ZS)[:2],ZS+rs[k]) for x in xs]; W3=np.array([(p[0],p[1],z+rs[k]) for p,z in zip(P,Z)]+L_); tube(W3,rs[k],WD if k<4 else STR,'string',n=12); p=G(83,y0,.21); turn([(.030,-.035),(.045,-.02),(.050,0),(.045,.02),(.030,.035)],BRASS,p[0],p[1],.222,20,None,(0,pi/2,0))
# ---- the pickup: a coil on a black block under two horseshoe magnets that reach over the strings
block(262,GC[1]-80,412,GC[1]+80,-.06,.02,BLK,.02,.10); block(322,GC[1]-60,352,GC[1]+60,0,.17,BLK,.03,.10)
for k in range(6): p=G(337,GC[1]+SY[k],.17); turn([(.058,-.05),(.058,.012),(.050,.024),(.002,.026)],STEEL,p[0],p[1],.17,28)
MAG=metal('magnet',(.50,.485,.46),(.20,.165,.13),(.17,.36),.8,.09,2.2)
def shoe(px0,px1):
    t=np.linspace(-1,1,60); yy=np.sign(t)*np.abs(t)**.8*82; hh=.02+.54*(1-np.abs(t)**5.5)**.55; us=[0,.0,.03,.09,.5,.91,.97,1.,1.]; dz=[-.10,-.035,-.012,0,.004,0,-.012,-.035,-.10]; V=np.array([[(*G(px0+(px1-px0)*u,GC[1]+y*(1.),0)[:2],h+d) for y,h in zip(yy,hh)] for u,d in zip(us,dz)]); grid(V[:,::-1],MAG,'magnet')
shoe(266,316); shoe(358,408)
for x in (291,383):
    for sg in (-1,1): p=G(x,GC[1]+sg*92,-.06); 
# ---- two knobs, their names stamped into the metal below
def gknob(x,y,z,R_,m,flutes=30,hh=.34):
    f=lambda u,h:(.050*R_*(.5+.5*math.cos(2*pi*u*flutes))**.7 if .10<h/hh<.86 else 0); pr=[(R_*1.12,0),(R_*1.13,.02),(R_*1.08,.045),(R_,.05),(R_*.98,.3*hh),(R_*.95,.6*hh),(R_*.92,.84*hh),(R_*.86,.95*hh),(R_*.74,hh),(R_*.70,.985*hh),(.01,.97*hh)]; k=[]
    [k.extend([(a[0]+(b[0]-a[0])*t/4,a[1]+(b[1]-a[1])*t/4) for t in range(4)]) for a,b in zip(pr,pr[1:])]; k.append(pr[-1]); return turn(k,m,x,y,z,flutes*8,None,(0,0,rnd.uniform(0,3)),f,'knob',30)
GK=((305,481,'VOLUME',38),(163,484,'TONE',-52))
for i,(x,y_,t,a) in enumerate(GK):
    p=G(x,y_,.0); turn([(.305,-.06),(.305,-.035),(.295,-.022),(.25,-.020)],NICKEL,p[0],p[1],0,64); gknob(p[0],p[1],-.02,.235,bakelite('gk%d'%i,i+30,(.020,.0085,.0060),(.0060,.0040,.0036))); k=6 if fine else 3; z=np.zeros((60*k,60*k),'f4'); yy,xx=np.mgrid[0:60*k,0:60*k].astype('f4')/k-30; z=np.clip((1.2-np.abs(np.hypot(xx,yy)-21))*1.,0,1)*.8; m=M('gcap%d'%i); _,q=m.picture(np.repeat(z[...,None],3,-1)); m.set(Base_Color=m.mix(q[0],(.60,.54,.43),(.010,.008,.007)),Metallic=m.rng(q[0],0,1,1,0),Roughness=.28,Normal=m.bump(m.noise(30,(1,7,1),det=4),.05,.003)); cap(p[0],p[1],.298,.165,m,-GA)
    an=math.radians(a); d=np.array((math.sin(an),math.cos(an))); (bar(p[0]+d[0]*.215,p[1]+d[1]*.215,.30,.018,.085,.02,BONE,.004,(0,0,-an)) if FULL else None)
# ---- the bar of steel, where the note is
BF=7; bx=fret(BF)
p=G(bx,GC[1]-8,ZS+.24); RB=.235; pr=[(.004,-.86),(.09,-.855),(.17,-.83),(.215,-.785),(RB,-.72),(RB,.72)]+[(RB*math.cos(a),.72+RB*.95*math.sin(a)) for a in np.linspace(.15,1.50,9)]
turn(pr,STEEL,p[0],p[1],ZS+.045+RB,96,None,(-pi/2,0,-GA),name='bar',sharp=50)
turn([(.12,0),(.105,-.02),(.03,-.022)],STEEL,p[0],p[1]-.86,ZS+.045+RB,40,None,(pi/2,0,-GA),name='barend')
# ---- a cord wrapped in cloth, a thumb pick
CL=M('cord'); v=CL.op('SINE',CL.op('ADD',CL.op('MULTIPLY',CL.at('gx'),60.),CL.op('MULTIPLY',CL.at('gy'),3.))); w=CL.op('SINE',CL.op('SUBTRACT',CL.op('MULTIPLY',CL.at('gx'),60.),CL.op('MULTIPLY',CL.at('gy'),3.))); v=CL.op('MULTIPLY',v,w); CL.set(Base_Color=CL.mix(CL.rng(v,-.4,.6),(.030,.016,.009),(.20,.125,.060)),Roughness=.8,Normal=CL.bump(v,.6,.02),Sheen_Weight=.4)
c3=spl([(92,498),(60,520),(22,512),(-14,470),(-50,450)],80); tube(np.array([(*U(a,b,WZ+.12)[:2],WZ+.12-.0*i) for i,(a,b) in enumerate(c3)]),.075,CL,'cord',n=20); d_=U(100,494,-.3); 
TOR=M('tortoise'); TOR.set(Base_Color=TOR.mix(TOR.rng(TOR.noise(5,det=5,dist=1.4),.42,.60),(.30,.085,.012),(.020,.006,.003)),Roughness=.12,Coat_Weight=1.,Coat_Roughness=.04,Subsurface_Weight=.2)
q=spl([(-.17,.13),(0,.165),(.17,.13),(.13,-.05),(0,-.21),(-.13,-.05)],80,True); q=q if np.sum(q[:,0]*np.roll(q[:,1],-1)-np.roll(q[:,0],-1)*q[:,1])>0 else q[::-1]; o=flat([q*1.05],.035,.014,TOR,'pick',seg=5); a=U(842,226,WZ); o.location=(a[0],a[1],WZ+.022); o.rotation_euler=(0,0,.75)
# ================================================================ the jukebox: titles and keys
CARDS=[('COCONUT WALK','two step'),('LOW TIDE','slow swing'),('LAZY PALM','island strum'),('WET SAND','waltz'),('PAPER LANTERN','rumba'),('LAST FERRY','ballad')]; ON=0; JX0,JW,JY=469.2,168.6,(416,492); KYJ=(504,546); JZ=WZ+.30
def jukebox():
    x0,x1=462,1490; a,b=U(x0,406,JZ),U(x1,555,JZ); w,h=b[0]-a[0],a[1]-b[1]; c=((a[0]+b[0])/2,(a[1]+b[1])/2)
    o=flat([rrect(-w/2,-h/2,w/2,h/2,.20)],.30,.05,BLK,'jukebox',seg=6); o.location=(*c,JZ-.15); o=flat([rrect(-w/2-.02,-h/2-.02,w/2+.02,h/2+.02,.22),rrect(-w/2+.055,-h/2+.055,w/2-.055,h/2-.055,.15)[::-1]],.14,.045,CHROMEW,'jrim',seg=6); o.location=(*c,JZ-.03)
    for i,(t,sub) in enumerate(CARDS):
        u=JX0+i*JW; W,H=JW-10,JY[1]-JY[0]; k=5 if fine else 2.5; ink=words(W,H,k,[(W/2,31,t,18. if len(t)<12 else 16.,.4,'Elite'),(W/2,63,sub,14.6,.2,'Elite')]); fr=np.zeros_like(ink); hh,ww=ink.shape; yy,xx=np.mgrid[0:hh,0:ww].astype('f4')/k; e=np.minimum(np.minimum(xx,W-xx),np.minimum(yy,H-yy)); fr=((e>3.2)&(e<5.4)).astype('f4'); mid=(np.abs(yy-40)<4.2)&(e>5.4); tri=np.where((xx-W/2)*np.sign(W/2-xx)>-200,1,0); arrow=mid&(np.abs(xx-W/2)>0); fr=np.maximum(fr,(np.abs(yy-40)<1.1)&(e>5.4)&(np.abs(np.abs(xx-W/2)-W/4+3)<W/4-13)); fr=np.maximum(fr,(np.abs(yy-40)+np.abs(xx-W/2)<4.6)).astype('f4')
        f=lambda p_,s_:Q.field((hh,ww),p_*k,p_*k,700+i*9+s_,4); pap=np.array((.60,.50,.32),'f4')*(1+.10*f(60,1)+.05*f(5,2))[...,None]; pap=Q.lerp(pap,(.20,.105,.040),np.clip((f(34,3)-.7)*.55+.45*np.exp(-e/5),0,.8)); cc=Q.lerp(pap,(.020,.105,.105),cv2.GaussianBlur(fr,(0,0),.25*k)*(.72+.2*f(6,4))); cc=Q.lerp(cc,(.012,.008,.007),np.clip(cv2.GaussianBlur(ink,(0,0),.28*k)*1.75,0,1)*np.clip(.97+.10*f(4,5),0,1))
        m=M('card%d'%i); col,_=m.picture(cc,True); m.set(Base_Color=col,Roughness=.62,Emission_Color=col,Emission_Strength=(.62 if (i==ON if FULL else LIT) else .10),Coat_Weight=.9,Coat_Roughness=.05); dy=rnd.uniform(-.8,.8); sheetpx(u+5,JY[0]+dy,u+5+W,JY[1]+dy,JZ+.012,m,8,4,'card')
        for q in (0,1): pt=[U(u+5+(W+2)*(-0.0 if q==0 else 1),y_,JZ+.03) for y_ in (JY[0]-1,JY[1]+1)]; P=np.array([(pt[0][0]+(pt[1][0]-pt[0][0])*s_,pt[0][1]+(pt[1][1]-pt[0][1])*s_,JZ+.022) for s_ in np.linspace(0,1,12)]); tube(P,.022,CHROMEW,'cardrim',n=12)
        for y_ in (JY[0]-1,JY[1]+1): A,B_=U(u+4,y_,JZ+.03),U(u+7+W,y_,JZ+.03); P=np.array([(A[0]+(B_[0]-A[0])*s_,A[1],JZ+.022) for s_ in np.linspace(0,1,20)]); tube(P,.022,CHROMEW,'cardrim',n=12)
    names=['1','2','3','4','5','6']; KW=JW
    for i in range(6): key(JX0+i*JW+5+(JW-10)*.5,sum(KYJ)/2,JW-62,KYJ[1]-KYJ[0]-8,names[i],(i==ON if FULL else LIT),i)
def key(px,py,w,h,t,on,i,z=None,sz=19.):
    z=JZ if z is None else z; a=U(px,py,z+.14); W,H=w/200,h/200; k=6 if fine else 3; ink=words(w,h,k,[(w/2,h/2+sz*.33,t,sz,.8)]); hh,ww=ink.shape; yy,xx=np.mgrid[0:hh,0:ww].astype('f4'); f=lambda p_,s_:Q.field((hh,ww),p_*k,p_*k,1700+i*9+s_,4); e=np.minimum(np.minimum(xx,ww-xx),np.minimum(yy,hh-yy))/k; c=np.array((.56,.47,.30),'f4')*(1+.09*f(30,1))[...,None]; c=Q.lerp(c,(.22,.13,.055),np.clip(.42*np.exp(-e/3.5)+.18*(f(12,2)-.6),0,.8)); c=Q.lerp(c,(.018,.012,.010),ink*np.clip(.93+.2*f(5,3),0,1)); core=np.clip(e/(h*.42),0,1)
    m=M('key%s%d'%(t,i)); col,_=m.picture(c,True); _,q=m.picture(np.stack([core,ink,ink],-1)); m.set(Base_Color=(m.mix(q[1],(.04,.30,.27),(.001,.008,.008)) if on else col),Roughness=.20,Coat_Weight=.6,Coat_Roughness=.06,Subsurface_Weight=.1,Subsurface_Radius=(.05,.035,.02))
    if on: m.set(Emission_Color=NEON,Emission_Strength=m.op('MULTIPLY',m.rng(q[0],0,1,.35,1.7),m.rng(q[1],.05,.6,1.,.0)))
    o=flat([rrect(-W-.035,-H-.035,W+.035,H+.035,.09)],.02,.006,VOID,'well'); o.location=(a[0],a[1],z+.006); o=flat([rrect(-W,-H,W,H,.075)],.17,.035,m,'key',seg=6); me=o.data; co=np.zeros(len(me.vertices)*3,'f4'); me.vertices.foreach_get('co',co); co=co.reshape(-1,3); attr(me,'cu',(co[:,0]+W)/(2*W)); attr(me,'cv',(co[:,1]+H)/(2*H)); o.location=(a[0]+rnd.uniform(-.005,.005),a[1],z+(.055 if on else .085)); o.rotation_euler=(math.radians(rnd.uniform(-.7,.7)),math.radians(rnd.uniform(-.5,.5)),math.radians(rnd.uniform(-.3,.3)))
jukebox()
# ================================================================ the front: engine-turned metal, bands of enamel, twelve knobs
PX0,PY0,PX1,PY1=22,584,1478,944; KN=12; KX=[91+119.8*i for i in range(KN)]; KY0=690.
KNOBS=[('SLIDE',.46),('GLIDE',.30),('VIBRATO',.55),('SUSTAIN',.66),('GUITAR',.62),('BASS',.70),('SWING',.35),('LOOSE',.42),('DIRT',.74),('TREMOLO',.18),('SPRING',.33),('ROOM',.27)]
def front():      # mother of pearl out of a tin: flakes of celluloid, each lit its own way
    k=2.6 if fine else 1.4; w,h=int((PX1-PX0)*k),int((PY1-PY0)*k); f=lambda a,b,s,o=4,r=.5:Q.field((h,w),a*k,b*k,40+s,o,r); yy,xx=np.mgrid[0:h,0:w].astype('f4'); X=xx/k; Y=yy/k; r_=np.random.default_rng(3); lay=np.zeros((h,w),'f4'); ed=np.zeros((h,w),'f4')
    for q,(num,am) in enumerate(((1500,1.),(3600,.55))):
        sd=np.ones((h,w),'u1'); px=r_.integers(0,w,num); py=r_.integers(0,h,num); sd[py,px]=0; mx=(xx+(15*f(40,34,1+q*5,3)+5*f(12,12,2+q*5,2))*k).astype('f4'); my=(yy+(13*f(36,40,3+q*5,3)+5*f(12,12,4+q*5,2))*k).astype('f4'); dist,lab=cv2.distanceTransformWithLabels(sd,cv2.DIST_L2,5,labelType=cv2.DIST_LABEL_PIXEL); n_=lab.max()+1; b=r_.random(n_).astype('f4'); a=r_.uniform(0,2*pi,n_).astype('f4'); g=r_.uniform(.010,.034,n_).astype('f4'); cxs=np.zeros(n_,'f4'); cys=np.zeros(n_,'f4'); l0=lab[py,px]; cxs[l0]=px; cys[l0]=py
        v=b[lab]+g[lab]*((xx-cxs[lab])*np.cos(a[lab])+(yy-cys[lab])*np.sin(a[lab]))/k*1.; v=cv2.remap(v,mx,my,cv2.INTER_LINEAR,borderMode=cv2.BORDER_REFLECT); lay+=am*(v-.5)
    t=np.clip(.42+.62*lay+.05*f(6,40,9,3),0,1)**1.45; c=Q.ramp(t,[(0,(.0030,.0130,.0190)),(.30,(.0080,.0440,.0600)),(.60,(.0240,.1200,.1480)),(.85,(.115,.300,.320)),(1,(.36,.54,.52))]); e=np.minimum(np.minimum(X,PX1-PX0-X),np.minimum(Y,PY1-PY0-Y)); c*=(1-.6*np.exp(-e/14))[...,None]; yl=np.clip(.10+.14*f(300,140,11),0,.35); c=Q.lerp(c,c*np.array((1.7,1.0,.55),'f4'),yl); sc=Q.lines((h,w),90,80*k,8,1.2,1,.1); c=Q.lerp(c,(.18,.24,.24),sc*.22)
    m=M('pearloid'); col,_=m.picture(c,True); _,q=m.picture(np.stack([t,sc,np.clip(.5+.25*f(160,90,12),0,1)],-1)); m.set(Base_Color=col,Metallic=m.rng(q[0],.2,.9,.10,.62),Roughness=m.rng(q[0],0,1,.46,.26),Coat_Weight=1.,Coat_Roughness=m.op('ADD',m.rng(q[2],.1,.9,.05,.16),m.op('MULTIPLY',q[1],.2)),Normal=m.bump(q[0],.12,.010)); sheetpx(PX0-8,PY0-8,PX1+8,PY1+8,EZ,m,30,10,'front')
front()
BAM=M('bamboo'); bn=BAM.noise(9,(1,1,1),det=6); fib=BAM.op('SINE',BAM.op('ADD',BAM.op('MULTIPLY',BAM.at('gy'),46.),BAM.op('MULTIPLY',bn,9.))); BAM.set(Base_Color=BAM.mix(BAM.at('nd'),BAM.mix(BAM.rng(bn,.32,.72),BAM.mix(BAM.rng(fib,-1,1),(.40,.225,.070),(.47,.29,.105)),(.20,.092,.024)),(.060,.026,.009)),Roughness=.30,Coat_Weight=.55,Coat_Roughness=.12,Normal=BAM.bump(fib,.05,.004))
def pole(a,b,r,seed,z):      # a -> b in panel points
    A,B=np.array(U(*a,z)),np.array(U(*b,z)); L=np.linalg.norm(B-A); r2=random.Random(seed); n=int(L*34); t=np.linspace(0,L,n); nodes=[]; q=r2.uniform(.4,1.0)
    while q<L: nodes.append(q); q+=r2.uniform(1.35,1.95)
    rr=np.full(n,r); nd=np.zeros(n)
    for q in nodes: rr+=r*(.17*np.exp(-((t-q)/.035)**2)-.06*np.exp(-((t-q-.07)/.03)**2)); nd=np.maximum(nd,np.exp(-((t-q-.045)/.016)**2)+.35*np.exp(-((t-q)/.12)**2))
    P=A+(B-A)*(t/L)[:,None]+np.column_stack([.012*np.sin(t*.9+seed),.012*np.sin(t*.7+seed*2),0*t]); tube(P,rr,BAM,'pole',n=26,cap=True,nd=np.repeat(np.clip(nd,0,1)[:,None],26,1))
CORD=M('lashing'); CORD.set(Base_Color=CORD.mix(CORD.rng(CORD.op('SINE',CORD.op('MULTIPLY',CORD.at('gx'),90.)),-1,1),(.085,.048,.022),(.30,.20,.10)),Roughness=.85,Normal=CORD.bump(CORD.op('SINE',CORD.op('ADD',CORD.op('MULTIPLY',CORD.at('gx'),90.),CORD.op('MULTIPLY',CORD.at('gy'),2.))),.6,.012))
def lash(px,py,ang,r,z,n=6):
    x,y,_=U(px,py,z); t=np.linspace(0,2*pi*n,n*30); u=(t/(2*pi)-n/2)*.040; ca,sa=math.cos(ang),math.sin(ang); a,b=(r+.016)*np.cos(t),(r+.016)*np.sin(t); tube(np.stack([x+u*ca-a*sa,y+u*sa+a*ca,z+b],-1),.021,CORD,'lashing',n=8)
BZ=EZ+.06; pole((-14,PY0-4),(1514,PY0-4),.098,1,BZ); pole((-14,PY1+7),(1514,PY1+7),.098,2,BZ); pole((PX0-8,PY0-26+20),(PX0-8,PY1+34),.092,3,BZ+.10); pole((PX1+8,PY0-6),(PX1+8,PY1+34),.092,4,BZ+.10)
for px in (PX0-8,PX1+8):
    for py in (PY0-4,PY1+7):
        for sg in (-1,1): lash(px+sg*0,py+sg*0,sg*pi/4,.145,BZ+.05,4)
def band(y0,y1,items,x0=40,x1=1460,lines=()):      # enamel, cream print, chrome bead round it
    k=4. if fine else 2.; ink=words(x1-x0,y1-y0,k,items); h,w=ink.shape; yy,xx=np.mgrid[0:h,0:w].astype('f4'); f=lambda a,s:Q.field((h,w),a*k,a*k,int(y0)*3+int(x0)+s,4)
    for a,b,y in lines: ink=np.maximum(ink,((xx/k>a-x0)&(xx/k<b-x0)&(np.abs(yy/k-(y-y0))<.75)).astype('f4')*.62)
    chip=np.clip((f(7,1)-1.55)*4,0,1); c=np.array((.0052,.0058,.0066),'f4')*(1+.2*f(90,2))[...,None]; c=Q.lerp(c,CREAM,ink*np.clip(.90+.10*f(5,4),0,1)); m=M('enamel%d_%d'%(y0,x0)); col,_=m.picture(c,True); m.set(Base_Color=col,Roughness=.42,Coat_Weight=.25,Coat_Roughness=.2,Specular_IOR_Level=.3); a,b=U(x0,y0,EZ+.03),U(x1,y1,EZ+.03); W,H=b[0]-a[0],a[1]-b[1]; c_=((a[0]+b[0])/2,(a[1]+b[1])/2)
    sheetpx(x0,y0,x1,y1,EZ+.022,m,24,3,'band'); r=min(.10,H*.45); P=np.array(rrect(-W/2,-H/2,W/2,H/2,.03,5)); tube(np.column_stack([P+np.array(c_),np.full(len(P),EZ+.024)]),.026,CHROMEW,'bead',True,12)
SEC=(('BAR',0,3),('BAND',4,7),('AMP',8,11)); it=[];ln=[]
for t,a,b in SEC: m_=(KX[a]+KX[b])/2; it.append((m_-40,17.2,t,15.5,5.)); hw=len(t)*9+20; ln+=[(KX[a]-44,m_-hw,610.),(m_+hw,KX[b]+44,610.)]
band(598,622,it,lines=ln); band(761,787,[(x-40,18.6,n,16.2,1.0) for x,(n,_) in zip(KX,KNOBS)])
def dial(i,px,py,v):
    x,y,_=U(px,py,EZ); k=6 if fine else 3; S=126; n=int(S*k); yy,xx=np.mgrid[0:n,0:n].astype('f4'); dx,dy=(xx/k-S/2),(yy/k-S/2); r=np.hypot(dx,dy); an=np.degrees(np.arctan2(dx,-dy)); ink=np.zeros((n,n),'f4')
    for q in range(0,51):
        a=-135+270*q/50; big=q%5==0; r0,r1=(43.5,52.) if big else (47.5,51.); da=np.radians((an-a+180)%360-180)*r; ink=np.maximum(ink,np.clip(((1.05 if big else .55)-np.abs(da))*k*.7+.5,0,1)*((r>r0)&(r<r1))*(1 if big else .7))
    f=lambda a_,s:Q.field((n,n),a_*k,a_*k,2000+i*7+s,4); c=np.array((.0052,.0058,.0066),'f4')*np.ones((n,n,1),'f4'); c=Q.lerp(c,CREAM,ink*np.clip(.9+.12*f(6,1),0,1)); c=Q.lerp(c,(.085,.075,.060),np.clip(np.exp(-np.abs(r-39)/3.)*(.40+.25*f(20,2)),0,.6)); m=M('dial%d'%i); col,_=m.picture(c,True); m.set(Base_Color=col,Roughness=.36,Coat_Weight=.12,Coat_Roughness=.3,Specular_IOR_Level=.25); cap(x,y,EZ+.030,.63*(S/2-6)/ (S/2)*1.0,None or m,0,0.,96); 
    turn([(.585,.0),(.60,.012),(.605,.030),(.592,.050),(.572,.050),(.560,.034),(.558,.02)],CHROMEW,x,y,EZ,96)
    # the pointer knob: a skirt, a grip like a beak
    m=bakelite('kn%d'%i,i+1); e=bpy.data.objects.new('kn%d'%i,None); s.collection.objects.link(e); e.location=(x,y,EZ+.036); e.rotation_euler=(0,0,-math.radians(-135+270*v)); turn([(.335,0),(.345,.012),(.345,.05),(.332,.070),(.30,.088),(.20,.105),(.01,.11)],m,0,0,0,72,e)
    P=[(0,.415),(.030,.385),(.062,.28),(.098,.12),(.112,-.04),(.104,-.20),(.066,-.300),(0,-.330)]; P=P+[(-a,b) for a,b in P[-2:0:-1]]; q=spl(P,130,True); q=q if np.sum(q[:,0]*np.roll(q[:,1],-1)-np.roll(q[:,0],-1)*q[:,1])>0 else q[::-1]; o=flat([q*1.06],.36,.050,m,'grip',e,7); me=o.data; co=np.zeros(len(me.vertices)*3,'f4'); me.vertices.foreach_get('co',co); co=co.reshape(-1,3); t=np.clip((co[:,2]+.18)/.36,0,1); co[:,0]*=1.10-.34*t; co[:,1]*=1.0-.10*t; me.vertices.foreach_set('co',co.ravel()); me.update(); o.location=(0,0,.235)
    bar(0,.245,.4165,.020,.24,.010,BONE,.003,(0,0,0),e); KN_.append(e)
KN_=[]
for i,(n_,v) in enumerate(KNOBS): dial(i,KX[i],KY0,v)
# ================================================================ below: switches, the window with the sound's name, buttons
def plate(x0,y0,x1,y1,items,lines=()): band(y0,y1,items,x0,x1,lines)
def toggle(px,py,ang,sideways=0.):
    x,y,_=U(px,py,EZ); turn([(.205,.022),(.205,.034),(.185,.040),(.150,.040)],CHROMEW,x,y,EZ,48); turn([(.165,.03),(.165,.105),(.150,.120),(.105,.122)],NICKEL,x,y,EZ,6,None,(0,0,rnd.uniform(0,1)),None,'nut',20); turn([(.105,.05),(.105,.170),(.092,.185),(.070,.188),(.060,.15)],CHROMEW,x,y,EZ,40); turn([(.066,.0),(.002,.001)],VOID,x,y,EZ+.165,24)
    t=math.radians(ang); d=Vector((math.sin(sideways)*math.sin(t),math.cos(sideways)*math.sin(t),math.cos(t))); e=d.to_track_quat('Z','Y').to_euler(); turn([(.034,.05),(.036,.16),(.044,.30),(.058,.44),(.070,.52),(.074,.575),(.066,.625),(.044,.658),(.002,.668)],NICKEL,x,y,EZ+.03,40,None,e)
LY=(806,924)
plate(40,LY[0],200,LY[1],[(80,20,'WHEEL',16.,1.2),(112,56,'VIBRATO',14.,.4),(112,96,'BAR',14.,.4)]); toggle(88,881,-33 if WHAT=='t1' else 33)
plate(216,LY[0],334,LY[1],[(59,20,'MAGNET',16.,1.2),(88,56,'ON',14.,.4),(88,96,'OFF',14.,.4)]); toggle(256,881,-33 if WHAT=='t1' else 33)
plate(350,LY[0],468,LY[1],[(59,20,'STRINGS',16.,1.2),(86,50,'KEYS',14.,.4),(86,76,'3',15.,0),(86,102,'2',15.,0)]); toggle(390,879,{'t1':33,'t2':-33}.get(WHAT,0))
def window(x0,y0,x1,y1):
    k=5 if fine else 2.5; w,h=x1-x0,y1-y0; ink=words(w,h,k,[(w/2,h/2+9.5,'BLUE SMOKE' if FULL else '',28,3.2,'Josefin-Semi')]); im=Image.fromarray((ink*255).astype('u1')); d=ImageDraw.Draw(im)
    for sx,xx_ in (((-1,34),(1,w-34)) if FULL else ()): d.polygon([((xx_+sx*8)*k,h/2*k),((xx_-sx*5)*k,(h/2-9)*k),((xx_-sx*5)*k,(h/2+9)*k)],fill=255)
    ink=np.asarray(im,'f4')/255; gl=np.clip(cv2.GaussianBlur(ink,(0,0),4*k)*1.6,0,1); m=M('display'); _,q=m.picture(np.stack([ink,gl,ink],-1)); m.set(Base_Color=(.0016,.0030,.0032),Roughness=.12,Coat_Weight=1.,Coat_Roughness=.03,Emission_Color=m.mix(q[0],NEON,NEONH),Emission_Strength=m.op('ADD',m.op('MULTIPLY',q[0],2.6),m.op('ADD',m.op('MULTIPLY',q[1],.10),.006))); sheetpx(x0,y0,x1,y1,EZ+.03,m,12,4,'glass'); a,b=U(x0,y0,EZ),U(x1,y1,EZ); W,H=(b[0]-a[0])/2,(a[1]-b[1])/2; o=flat([rrect(-W-.10,-H-.10,W+.10,H+.10,.16),rrect(-W+.02,-H+.02,W-.02,H-.02,.06)[::-1]],.13,.045,CHROMEW,'glassrim',seg=7); o.location=((a[0]+b[0])/2,(a[1]+b[1])/2,EZ+.045)
window(500,812,1000,870)
def lampkey(px,t,on,i): key(px,905,74,27,t,on,20+i,EZ,14.8 if len(t)<6 else 13.)
for i,(t,on) in enumerate((('HOLD',1),('SOLO',0),('MPE',0),('SPREAD',0),('SAVE',0),('INIT',0))): lampkey(535+86*i,t,(on if FULL else LIT),i)
def button(px,py,kind,i):
    x,y,_=U(px,py,EZ); k=8 if fine else 4; S=40; im=Image.new('L',(S*k,S*k),0); d=ImageDraw.Draw(im)
    if kind=='?': d.text((S*k/2,S*k/2+1.5*k),'?',font=font('Josefin-Bold',26*k),fill=255,anchor='mm')
    else: d.rounded_rectangle([11*k,14*k,25*k,28*k],3*k,fill=255); d.arc([21*k,16*k,31*k,25*k],-95,95,fill=255,width=int(2.2*k)); d.polygon([(18*k,25.2*k),(13.6*k,20.6*k),(14.2*k,18.2*k),(16.6*k,18.*k),(18*k,19.4*k),(19.4*k,18.*k),(21.8*k,18.2*k),(22.4*k,20.6*k)],fill=0)
    ink=np.asarray(im,'f4')/255; m=M('but%d'%i); _,q=m.picture(np.repeat(ink[...,None],3,-1)); m.set(Base_Color=m.mix(q[0],m.mix(m.rng(m.noise(4,det=6),.35,.7),(.58,.49,.32),(.36,.26,.14)),(.018,.012,.010)),Roughness=.22,Coat_Weight=.6,Coat_Roughness=.06); turn([(.245,0),(.25,.02),(.235,.045),(.205,.045),(.200,.02)],CHROMEW,x,y,EZ,56); cap(x,y,EZ+.075,.180,m,0,.03,48); turn([(.186,0),(.186,.06),(.180,.077)],BONE,x,y,EZ,48)
button(1050,841,'?',0); button(1050,903,'cup',1)
def maker():      # a sticker, worn, a little askew
    tag=Image.open(HERE+'/swtdr34mz-tag.png').split()[3]; k=5 if fine else 3; w,h=330,72; im=Image.new('L',(w*k,h*k),0); tw=int(286*k); tg=tag.resize((tw,int(tag.height*tw/tag.width)),Image.LANCZOS); im.paste(tg,((w*k-tw)//2,(h*k-tg.height)//2)); ink=np.asarray(im,'f4')/255; H_,W_=ink.shape; f=lambda a,s:Q.field((H_,W_),a*k,a*k,3300+s,4); wear=np.clip((f(26,1)*.5+f(4,2)*.55-1.15)*3,0,1); sc=Q.lines((H_,W_),36,70*k,33,.6,1,.2); c=np.array((.0080,.0085,.0092),'f4')*(1+.15*f(60,3))[...,None]; c=Q.lerp(c,(.62,.57,.46),ink*(1-.85*wear)*(1-.6*sc)); c=Q.lerp(c,(.10,.095,.085),np.clip(.4*sc,0,1)); m=M('sticker'); col,_=m.picture(c,True); m.set(Base_Color=col,Roughness=.38,Coat_Weight=.35,Coat_Roughness=.2)
    a=U(1330,906,EZ); W,Hh=w/200*.62,h/200*.62; xs=np.linspace(-W,W,40); ys=np.linspace(-Hh,Hh,14); V=np.array([[(x,y,.010+.085*max(0,(x/W+y/Hh-1.62))**1.5*2) for x in xs] for y in ys]); o=grid(V,m,'sticker',cu=np.repeat(((xs+W)/(2*W))[None],14,0),cv=np.repeat(((ys+Hh)/(2*Hh))[:,None],40,1)); o.location=(a[0],a[1],EZ); o.rotation_euler=(0,0,math.radians(1.3))
maker()
# one octave up: a key like its neighbours, a jewel lamp above it
def jewel(px,py,on):
    x,y,_=U(px,py,EZ); turn([(.165,0),(.170,.015),(.165,.035),(.140,.060),(.118,.066),(.108,.050),(.106,.02)],CHROMEW,x,y,EZ,64); m=M('jewel'); m.set(Base_Color=(.010,.115,.100),Roughness=.10,Coat_Weight=1.,Coat_Roughness=.03)
    if on: q=m.n('LayerWeight'); m.set(Emission_Color=NEON,Emission_Strength=m.rng(q.outputs['Facing'],.02,.75,2.5,.30))      # (glowing from within: the middle bright, the edge deep)
    turn([(.108,.03),(.106,.060),(.092,.092),(.066,.114),(.034,.125),(.001,.128)],m,x,y,EZ,24,None,(0,0,.2),(lambda u,h:.006*(.5+.5*math.cos(2*pi*u*12))),'jewel',40)
key(1287,841,74,27,'DIRTY',FULL or LIT,30,EZ,14.); key(1373,841,74,27,'60s',LIT,31,EZ,16.); jewel(1137,841,LIT); lampkey(1137,'HIGH',LIT,6)
# ================================================================ flowers
def petals(x,y,z,R_,n,col,edge,heart,shape,cup,ruff,seed,rot=0.,tilt=(0,0),over=.16,rough=.45):
    r2=np.random.default_rng(seed); e=bpy.data.objects.new('flower',None); s.collection.objects.link(e); e.location=(x,y,z); e.rotation_euler=(tilt[0],tilt[1],rot); m=M('petal%d'%seed); vein=m.op('SINE',m.op('ADD',m.op('MULTIPLY',m.at('pv'),34.),m.op('MULTIPLY',m.noise(4,det=3),3.))); base=m.mix(m.rng(m.at('pu'),.42,.92),col,edge); base=m.mix(m.rng(m.at('pu'),.10,.46),heart,base); base=m.mix(m.op('MULTIPLY',m.rng(vein,.3,1.),.16),base,heart); m.set(Base_Color=base,Roughness=rough,Subsurface_Weight=.25,Subsurface_Radius=(.12,.06,.04),Sheen_Weight=.25,Normal=m.bump(vein,.10,.008))
    U_,V_=np.meshgrid(np.linspace(0,1,34),np.linspace(-1,1,25)); 
    for i in range(n):
        a=2*pi*i/n+r2.normal(0,.05); w=shape(U_)*(1+r2.normal(0,.05)); L=R_*(1+r2.normal(0,.04)); X=U_*L*(1-.10*V_**2*U_); Y=V_*w*L; Z=cup*L*np.sin(U_*pi*.62)*1.-.18*cup*L*U_**3+over*L*V_*np.sin(U_*pi*.8)*.55+ruff*L*U_**2*(np.sin(V_*7+r2.uniform(0,6))*np.abs(V_)**.7+.6*np.sin(V_*13+r2.uniform(0,6))*U_*np.abs(V_)); A=np.stack([X*math.cos(a)-Y*math.sin(a),X*math.sin(a)+Y*math.cos(a),Z],-1); grid(A,m,'petal',par=e,pu=U_,pv=V_)
    return e
plum=lambda U_:.40*np.sin(np.clip(U_*.93+.05,0,1)**1.25*pi)**.72+.02; hib=lambda U_:.62*np.sin(np.clip(U_*.90+.06,0,1)**1.35*pi)**.62+.03
def plumeria(px,py,z,R_,seed,tilt=(0,0)): p=U(px,py,z); r2=random.Random(seed); return petals(p[0],p[1],z,R_,5,(.83,.76,.62),(.86,.83,.76),(.82,.42,.030),plum,.30,.015,seed,r2.uniform(0,6),tilt,.30)
def hibiscus(px,py,z,R_,seed,tilt,rot):
    p=U(px,py,z); e=petals(p[0],p[1],z,R_,5,(.34,.0085,.014),(.46,.030,.026),(.050,.001,.004),hib,.34,.050,seed,rot,tilt,.22,.5); t=np.linspace(0,1,40); P=np.stack([.30*R_*t**1.6,.10*R_*t**2,.02+1.0*R_*t],-1); PM=M('pistil'); PM.set(Base_Color=(.60,.10,.050),Roughness=.45,Subsurface_Weight=.2); tube(P,.035*R_*(1-.35*t),PM,'pistil',par=e,n=10); YE=M('pollen'); YE.set(Base_Color=(.85,.48,.05),Roughness=.7); r2=random.Random(seed)
    for i in range(46): q=r2.uniform(.42,.97); b=P[int(q*39)]; a=r2.uniform(0,6.28); d=np.array((math.cos(a),math.sin(a),r2.uniform(-.1,.5)))*.13*R_; tube(np.array([b,b+d*.6,b+d]),.006*R_,PM,'stamen',par=e,n=5); turn([(.001,-.022*R_),(.022*R_,0),(.001,.022*R_)],YE,*(b+d),8,e)
    return e
GRE=M('leaf'); GRE.set(Base_Color=GRE.mix(GRE.rng(GRE.noise(3,det=5),.35,.7),(.018,.060,.020),(.045,.115,.035)),Roughness=.32,Coat_Weight=.4,Coat_Roughness=.15)
def leaf(px,py,z,L,w,a,seed): p=U(px,py,z); U_,V_=np.meshgrid(np.linspace(0,1,30),np.linspace(-1,1,11)); X=U_*L; Y=V_*w*L*np.sin(np.clip(U_,0,1)**.8*pi)**.8; Z=.22*L*np.sin(U_*2.4)+.06*L*np.abs(V_)*np.sin(U_*pi)-.03*L*np.cos(V_*3)*U_; A=np.stack([X*math.cos(a)-Y*math.sin(a),X*math.sin(a)+Y*math.cos(a),Z],-1); o=grid(A,GRE,'leaf'); o.location=(p[0],p[1],z)
# a lei over the corner of the counter
lei=spl([(-30,196),(6,120),(66,66),(150,38),(240,30),(330,46),(382,88),(404,138),(409,190)],400); L_=np.concatenate([[0],np.cumsum(np.linalg.norm(np.diff(lei,axis=0),axis=1))]); r3=random.Random(8)
for i,q in enumerate(np.arange(6,L_[-1],25.)):
    j_=int(np.searchsorted(L_,q)); a,b=lei[min(j_,399)]; plumeria(a+r3.uniform(-7,7),b+r3.uniform(-7,7),WZ+.13+.07*(i%3),.40+r3.uniform(-.03,.04),100+i,(r3.uniform(-.40,.40),r3.uniform(-.40,.40)))
leaf(52,520,WZ+.10,1.25,.30,.35,1); leaf(40,520,WZ+.10,1.1,.30,1.75,2); hibiscus(26,512,WZ+.16,.92,60,(.20,.25),.4)
hibiscus(1412,226,WZ+.12,.60,61,(-.18,.12),1.3); leaf(1392,232,WZ+.05,.75,.28,2.9,3); plumeria(1330,226,WZ+.09,.34,71,(.1,-.15)); plumeria(642,226,WZ+.09,.34,72,(-.1,.12))
# ================================================================ light: a lamp behind palm leaves, the sign, a room that is nearly dark
SH=M('shade'); SH.set(Base_Color=(0,0,0))
def shadowfrond(base,tip,droop,L,seed):
    base=(base[0]-1.7,base[1]+2.6,2.); tip=(tip[0]-1.7,tip[1]+2.6,2.)      # hangs between the lamp and the counter; only its shadow is seen
    r2=random.Random(seed); A,B=np.array(base,float),np.array(tip,float); t=np.linspace(0,1,46); C_=A+(B-A)*t[:,None]; nrm=np.array((-(B-A)[1],(B-A)[0],0)); nrm/=np.linalg.norm(nrm); C_+=nrm*droop*(t**2)[:,None]; V=[];F=[]
    for i in range(3,46):
        d=C_[i]-C_[i-1]; d/=np.linalg.norm(d)+1e-9; n_=np.array((-d[1],d[0],0)); l=L*math.sin(pi*min(1,t[i]*.86+.10))**.75
        for sg in (-1,1): e=C_[i]+d*l*.72+n_*sg*l*(.62+r2.uniform(-.08,.08)); k=len(V); V+=[tuple(C_[i]-d*.055),tuple((C_[i]+e)/2+d*.05),tuple(e),tuple((C_[i]+e)/2-d*.06)]; F.append((k,k+1,k+2,k+3))
    me=bpy.data.meshes.new('shade'); me.from_pydata(V,[],F); me.materials.append(SH.m); o=put(me,'shade'); o.visible_camera=o.visible_glossy=o.visible_diffuse=False; return o
shadowfrond((-1.0,6.6,2.6),(-4.6,1.6,2.6),.9,1.5,1); shadowfrond((3.6,6.8,2.6),(.2,1.9,2.6),-1.0,1.6,2); shadowfrond((8.2,5.6,2.6),(3.8,1.7,2.6),.7,1.5,3)
KL=area((-5.5,11.5,11.),(0.,1.6,0),.60,.60,4300,(1.,.70,.40),False); area((-7.5,7.,8.),(-3.,1.2,0),3.2,1.0,170,(1.,.74,.46)); area((5.,12.,7.),(4.,1.2,0),5.,.8,150,(1.,.74,.48))
area((-3.,-13.,11.),(0,-3.,0),8.,2.4,1050,(1.,.84,.64),False); area((-9.,4.,8.),(-1.,-3.,0),1.2,1.2,560,(1.,.80,.56),False); area((0.,3.,12.),(0,-3,0),17.,1.4,150,(.72,.90,1.))
SIDE=[area((-9.5,-1.,5.),(-3.,-2.,0),.6,7.,130,(1.,.75,.48)),area((10.,0.,5.),(4.,-1.,0),.6,7.,130,(.30,.85,.95))]
bpy.context.view_layer.update(); yl_=U(0,570,0)[1]; CT_=bpy.data.collections.new('top')
for o in s.objects:
    if o.type=='MESH':
        c_=sum((o.matrix_world@Vector(b) for b in o.bound_box),Vector())/8
        if c_.y>yl_: CT_.objects.link(o)
for l in SIDE: l.light_linking.receiver_collection=CT_
world((.012,.014,.018),1.)
cam=bpy.data.cameras.new('c'); cam.sensor_width=36; cam.lens=36*DIST/15.; co=bpy.data.objects.new('c',cam); s.collection.objects.link(co); s.camera=co; co.location=(0,-math.sin(TILT)*DIST,math.cos(TILT)*DIST); co.rotation_euler=(TILT,0,0)
r=s.render; r.resolution_x=1500; r.resolution_y=960; r.resolution_percentage=pct; s.cycles.max_bounces=6; s.cycles.glossy_bounces=4; s.cycles.diffuse_bounces=3; s.cycles.blur_glossy=.4; s.cycles.sample_clamp_indirect=5; s.cycles.use_adaptive_sampling=True; s.cycles.adaptive_threshold=.018; s.cycles.denoising_prefilter='ACCURATE'; s.cycles.denoising_input_passes='RGB_ALBEDO_NORMAL'
BARS=[o for o in s.objects if o.name.split('.')[0]=='bar' or o.name=='barend']; KIDS=[[c for c in e.children] for e in KN_]
if not FULL:
    [bpy.data.objects.remove(c) for k,K in enumerate(KIDS) if not (WHAT.startswith('knob') and k==4+int(WHAT[4:])) for c in K]
    if WHAT!='bar': [bpy.data.objects.remove(o) for o in BARS]
def catcher(x0,y0,x1,y1,z): m=M('catcher'); m.set(Base_Color=(.2,.2,.2),Roughness=.8); o=sheetpx(x0,y0,x1,y1,z,m,2,2,'catcher'); o.is_shadow_catcher=True; return o
box_=list(map(float,sys.argv[5:9])) if len(sys.argv)>8 else None
if WHAT=='bar' or WHAT.startswith('knob'):
    keep=set(BARS if WHAT=='bar' else KIDS[4+int(WHAT[4:])]); r.film_transparent=True; r.image_settings.color_mode='RGBA'
    for o in list(s.objects):
        if o.type=='MESH' and o not in keep:
            if WHAT=='bar': o.visible_camera=False; o.visible_shadow=False
            else: bpy.data.objects.remove(o)
    if WHAT=='bar': box_=box_ or [1012,205,120,215]; ct=catcher(960,266,1180,392,.05)
    else: x_=KX[4+int(WHAT[4:])]; box_=[x_-60,KY0-60,120,120]; ct=catcher(x_-58,KY0-58,x_+58,KY0+58,EZ+.034)
if box_: x,y,w,h=box_; r.use_border=True; r.use_crop_to_border=True; r.border_min_x=x/1500; r.border_max_x=(x+w)/1500; r.border_min_y=1-(y+h)/960; r.border_max_y=1-y/960
r.image_settings.file_format='OPEN_EXR'; r.image_settings.color_depth='16'
def cover(path): ct.hide_render=True; go(path,12); ct.hide_render=False
if WHAT=='bar': go(os.path.abspath(OUT),spp); cover(os.path.abspath(OUT)[:-4]+'_c.exr')
elif WHAT.startswith('knob'):
    e=KN_[4+int(WHAT[4:])]
    for f in range(0,48,int(os.environ.get('STEP','1'))): e.rotation_euler=(0,0,math.radians(135-270*f/47)); q='%s_%02d'%(os.path.abspath(OUT)[:-4],f); go(q+'.exr',spp); cover(q+'_c.exr')
else: go(os.path.abspath(OUT),spp)
