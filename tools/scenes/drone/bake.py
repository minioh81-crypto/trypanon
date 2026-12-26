#!/usr/bin/env python3
"""무한의 땅 드론 3종 굽기(v687) → assets/item/drone3.webp (192x192 칸, 12칸 x 4줄: 수집 12장 / 채굴 12장 / 천문 24장). 사용: bake.py [--fast]"""
import os,subprocess,sys,numpy as np,cv2
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..');sys.path.insert(0,D+'/..')
from see import load
from PIL import Image
T='/tmp/dr_out';os.makedirs(T,exist_ok=True);SP='6' if '--fast' in sys.argv else '40';C=192
subprocess.run(['gcc','-O3','-march=native','-ffast-math','-fopenmp',D+'/dr.c','-o',T+'/dr','-lm'],check=True,stderr=subprocess.DEVNULL)
S=Image.new('RGBA',(C*12,C*4),(0,0,0,0))
for n,k,row in(('col',12,0),('mine',12,1),('armil',24,2)):
    for i in range(k):
        f=f'{T}/{n}{i:02d}.pam';subprocess.run([T+'/dr',n,str(C*2),SP,f,str(i/k)],check=True)
        a=np.array(load(f)).copy();a[...,:3]=cv2.bilateralFilter(a[...,:3].copy(),5,18,1.4);a=a.astype('f4');al=a[...,3:]/255
        p=cv2.resize(np.concatenate([a[...,:3]*al,a[...,3:]],2),(C,C),interpolation=cv2.INTER_AREA);q=np.maximum(p[...,3:]/255,1e-3)
        S.paste(Image.fromarray(np.concatenate([p[...,:3]/q,p[...,3:]],2).clip(0,255).astype('u1'),'RGBA'),(i%12*C,(row+i//12)*C))
S.save(T+'/drones.png')
S.save(R+'/assets/item/drone3.webp',quality=86,alpha_quality=92,method=6)
