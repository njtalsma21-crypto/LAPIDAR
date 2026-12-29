"""Two of the titles change places in the finished pictures (scene.py has the same order; the next full render needs this no more): python3 swapcards.py 0 2"""
import sys,os,cv2,numpy as np
from PIL import Image
RES=os.path.dirname(os.path.abspath(__file__))+'/../../res/gui/'; a,b=int(sys.argv[1]),int(sys.argv[2])
X=lambda i:round((469.2+i*168.6+5)*2)
for n,ox,oy in (('panel',0,0),('lit0',900,784)):
    im=np.array(Image.open(RES+n+'.jpg')).astype('f4'); w,h=317,152; y=832-oy; r=[im[y:y+h,X(i)-ox:X(i)-ox+w].copy() for i in (a,b)]; soft=[cv2.GaussianBlur(q,(0,0),60) for q in r]
    e=np.minimum(np.minimum(np.arange(w),w-1-np.arange(w))[None],np.minimum(np.arange(h),h-1-np.arange(h))[:,None]); m=np.clip((e-5)/6,0,1)[...,None]
    for i,me,other in ((a,0,1),(b,1,0)): im[y:y+h,X(i)-ox:X(i)-ox+w]=r[me]*(1-m)+r[other]*(1+.6*(soft[me]/np.maximum(soft[other],1)-1))*m
    Image.fromarray(np.clip(im+.5,0,255).astype('u1')).save(RES+n+'.jpg',quality=90,subsampling=0)
