# orthographic normal-shaded software views w/ grid
import numpy as np,sys
from PIL import Image,ImageDraw
def view(P,I,ax,S=700,box=None):
    # ax: (right,up,toward) as (index,sign)
    R=P[:,ax[0][0]]*ax[0][1];U=P[:,1];D=P[:,ax[2][0]]*ax[2][1]
    x0,x1,y0,y1=box;W=int(S*(x1-x0)/(y1-y0));z=np.full((S,W),-9.);c=np.zeros((S,W))
    X=(R-x0)/(x1-x0)*W;Y=(y1-U)/(y1-y0)*S
    T=np.stack([X,Y,D],1)[I];n=np.cross(P[I[:,1]]-P[I[:,0]],P[I[:,2]]-P[I[:,0]]);n/=np.linalg.norm(n,axis=1,keepdims=True)+1e-12
    L=np.zeros(3);L[ax[0][0]]-=.5*ax[0][1];L[1]=.6;L[ax[2][0]]+=.65*ax[2][1];sh=np.clip(n@L,0,1)*.85+.12;fr=n[:,ax[2][0]]*ax[2][1]>0
    for t,s,k in zip(T,sh,fr):
        if not k:continue
        a,b_=np.floor(t[:,:2].min(0)).astype(int),np.ceil(t[:,:2].max(0)).astype(int);a=np.maximum(a,0);bx=min(b_[0],W-1);by=min(b_[1],S-1)
        if a[0]>bx or a[1]>by:continue
        gx,gy=np.meshgrid(np.arange(a[0],bx+1),np.arange(a[1],by+1));d=(t[1,0]-t[0,0])*(t[2,1]-t[0,1])-(t[2,0]-t[0,0])*(t[1,1]-t[0,1])
        if abs(d)<1e-9:continue
        u=((gx-t[0,0])*(t[2,1]-t[0,1])-(t[2,0]-t[0,0])*(gy-t[0,1]))/d;v=((t[1,0]-t[0,0])*(gy-t[0,1])-(gx-t[0,0])*(t[1,1]-t[0,1]))/d
        q=(u>=-.01)&(v>=-.01)&(u+v<=1.01);zz=t[0,2]+u*(t[1,2]-t[0,2])+v*(t[2,2]-t[0,2]);Z=z[a[1]:by+1,a[0]:bx+1];q&=zz>Z;Z[q]=zz[q];c[a[1]:by+1,a[0]:bx+1][q]=s
    im=Image.fromarray((c*255).astype('u1')).convert('RGB');dr=ImageDraw.Draw(im)
    for g in np.arange(-.5,1.01,.05):
        if x0<g<x1:x=(g-x0)/(x1-x0)*W;dr.line([(x,0),(x,S)],fill=(90,40,40));dr.text((x+1,1),f'{g:.2f}',fill=(255,120,120))
        if y0<g<y1:y=(y1-g)/(y1-y0)*S;dr.line([(0,y),(W,y)],fill=(40,80,40));dr.text((1,y),f'{g:.2f}',fill=(120,255,120))
    return im
if __name__=='__main__':
    d=np.load(sys.argv[1]);P,I=d['P'],d['I']
    A=[view(P,I,((2,1),0,(0,-1)),box=(-.36,.36,0,1)),view(P,I,((2,-1),0,(0,1)),box=(-.36,.36,0,1)),view(P,I,((0,1),0,(2,1)),box=(-.36,.36,0,1)),view(P,I,((0,-1),0,(2,-1)),box=(-.36,.36,0,1))]
    W=Image.new('RGB',(sum(a.width for a in A),700));x=0
    for a in A:W.paste(a,(x,0));x+=a.width
    W.save('/tmp/a.png')
