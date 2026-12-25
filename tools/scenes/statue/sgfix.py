import numpy as np
from skimage.measure import marching_cubes
from cu import sheet
from PIL import Image
d=np.load('sg.npz');P,N,U,I=[d[k].copy() for k in 'PNUI']
X0=.046
cut=(P[:,0]>X0)&(P[:,1]>.483)&(P[:,2]>.093)
F=I[~cut[I].all(1)];st_=np.unique(F[cut[F]]);P[st_,0]=np.where(P[st_,0]>X0,X0,P[st_,0])
# snap: triangles that straddled are dropped; new flesh overlaps the rim
# v678 소매 안 → 팔꿈치 → 손목까지 팔 전체를 새로(전엔 옛 팔꿈치가 공처럼 남아 있었음)
K=[(-.080,.600,.150,.036),(-.071,.552,.151,.0475),(-.052,.506,.154,.0535),(-.012,.482,.156,.0505),(.030,.465,.158,.0450),(.062,.451,.160,.0375),(.090,.439,.161,.0335)]
n=140;lo=np.array([-.16,.36,.07]);hi=np.array([.14,.67,.24]);st=(hi-lo).max()/n;ax=[np.arange(lo[i],hi[i],st) for i in range(3)]
G=np.stack(np.meshgrid(*ax,indexing='ij'),-1);D=np.full(G.shape[:3],9.)
sm=lambda a,b,k:(lambda h:b*(1-h)+a*h-k*h*(1-h))(np.clip(.5+.5*(b-a)/k,0,1))
for a,b in zip(K,K[1:]):
    A,B=np.array(a[:3]),np.array(b[:3]);t=np.clip(((G-A)@(B-A))/((B-A)@(B-A)),0,1);s=np.linalg.norm(G-(A+t[...,None]*(B-A)),axis=-1)-(a[3]+(b[3]-a[3])*t);D=sm(D,s,.022)
from scipy.interpolate import RegularGridInterpolator as RG
DI=RG(ax,D,bounds_error=False,fill_value=.1);GI=[RG(ax,g/st,bounds_error=False,fill_value=0) for g in np.gradient(D)]
hem=.49+(P[:,0]+.145)*.669
el=((P[:,0]+.045)/.118)**2+((P[:,1]-.505)/.080)**2
# 옛 팔꿈치 살: 소매 끝선 아래 · 타원 안쪽 → 새 팔 안으로 밀어 넣음(가장자리는 부드럽게)
arm=np.where((P[:,2]>.095)&(P[:,1]<hem-.001)&(P[:,1]>.425)&(el<1)&(P[:,0]<X0))[0]
wa=np.clip((hem[arm]-P[arm,1])/.012,0,1)*np.clip((1-el[arm])/.22,0,1)*np.clip((P[arm,2]-.095)/.02,0,1)
for _ in range(40):
    q=P[arm];dd=DI(q);g=np.stack([k(q) for k in GI],1);g/=np.linalg.norm(g,axis=1,keepdims=True)+1e-9
    P[arm]=q-g*(np.clip(dd+.005,0,.02)*wa*.5)[:,None]
rim=np.where((P[:,0]>.028)&(P[:,0]<X0+1e-4)&(P[:,1]>.5)&(P[:,2]>.093)&(P[:,2]<.2))[0];rim=np.union1d(rim,st_)
for _ in range(12):
    q=P[rim];dd=DI(q);w=np.where(np.isin(rim,st_),1,np.clip((q[:,0]-.028)/.018,0,1));g=np.stack([k(q) for k in GI],1);g/=np.linalg.norm(g,axis=1,keepdims=True)+1e-9
    P[rim]=q-g*(np.clip(dd+.004,0,.03)*w*.5)[:,None]
# 앞쪽에 남은 옛 팔 조각은 지움
q=P;out=(q[:,2]>.098)&(q[:,0]>-.03)&(q[:,0]<.07)&(q[:,1]>.462)&(q[:,1]<.49+(q[:,0]+.145)*.669-.004)&(DI(q)>.0005)
F=F[~(out[F].all(1)&(P[F][:,:,2].min(1)>.112))]
# 남은 조각은 팔 안으로
lf=np.where(out)[0]
for _ in range(60):
    q=P[lf];dd=DI(q);g=np.stack([k(q) for k in GI],1);g/=np.linalg.norm(g,axis=1,keepdims=True)+1e-9;P[lf]=q-g*(np.clip(dd+.004,0,.02)*np.clip((q[:,2]-.098)/.012,0,1)*.5)[:,None]
v,f,nn,_=marching_cubes(D,0,spacing=(st,)*3);v=v+lo;nn=nn/np.linalg.norm(nn,axis=1,keepdims=True)
# orientation
gr=np.stack(np.gradient(D),-1);gi=np.clip(np.round((v-lo)/st).astype(int),0,np.array(D.shape)-1);g=gr[gi[:,0],gi[:,1],gi[:,2]];nn*=np.sign((nn*g).sum(1).mean())
keep_=~((v[:,1]>.49+(v[:,0]+.145)*.669+.030));f=f[keep_[f].all(1)]
e=np.cross(v[f[:,1]]-v[f[:,0]],v[f[:,2]]-v[f[:,0]]);m=(e*nn[f[:,0]]).sum(1).mean()>0;f=f if m else f[:,::-1]
T=Image.open('sg_tex.png').convert('RGB');ta=np.asarray(T).astype(float)
q=np.where((abs(P[:,0]-.09)<.03)&(P[:,1]>.40)&(P[:,1]<.47)&(P[:,2]>.12)&(P[:,2]<.2)&(N[:,1]>.3))[0]
c=ta[np.clip((U[q,1]*T.height).astype(int),0,T.height-1),np.clip((U[q,0]*T.width).astype(int),0,T.width-1)];med=np.median(c,0);j=q[np.argmin(abs(c-med).sum(1))];print('col',med,c[np.argmin(abs(c-med).sum(1))])
P2=np.concatenate([P,v]);N2=np.concatenate([N,nn]);U2=np.concatenate([U,np.repeat(U[j:j+1],len(v),0)]);I2=np.concatenate([F,f+len(P)])
np.savez('sg2.npz',P=P2.astype('f4'),N=N2.astype('f4'),U=U2.astype('f4'),I=I2.astype('u4'));sheet(P2,I2)

import json,base64
from scipy.spatial import cKDTree
keep=np.unique(F);tr=cKDTree(P[keep]);dd,ii=tr.query(v,k=160);ww=1/(dd+.012)**2
# only neighbours whose normal faces the same side
al=np.clip((N[keep][ii]*nn[:,None]).sum(2),0,1)**2+.02;ww=ww*al
cc=ta[np.clip((U[keep,1]*T.height).astype(int),0,T.height-1),np.clip((U[keep,0]*T.width).astype(int),0,T.width-1)]/255;cc=np.where(cc<.04045,cc/12.92,((cc+.055)/1.055)**2.4)
C=(cc[ii]*ww[...,None]).sum(1)/ww.sum(1,keepdims=True)
md=np.median(C,0);C=np.where(C<md,md+(C-md)*.45,C)
b=lambda a:base64.b64encode(np.ascontiguousarray(a).tobytes()).decode()
json.dump({'p':b(P.astype('<f4')),'n':b(N.astype('<f4')),'u':b(U.astype('<f4')),'i':b(F.astype('<u4')),'vp':b(v.astype('<f4')),'vn':b(nn.astype('<f4')),'vc':b(C.astype('<f4')),'vi':b(f.astype('<u4'))},open('sg2.json','w'))
