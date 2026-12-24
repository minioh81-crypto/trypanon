"""랜드마크 정지 1장 + 회전 24장. 먼저 작게 찍어 화면을 꽉 차게 맞춘다. 있는 건 건너뜀. gen.py [이름,..]"""
import subprocess,sys,os,json,numpy as np
sys.path.insert(0,'/tmp/ob')
from see import load
OUT='/tmp/lmout';os.makedirs(OUT,exist_ok=True)
L=[l.split() for l in subprocess.run(['./lm','list'],capture_output=True,text=True).stdout.strip().split('\n')]
want=sys.argv[1].split(',') if len(sys.argv)>1 else [n for n,_ in L]
L=[n for n,a in L if n in want]
def run(n,h,spp,f,yaw,z,ox,oy,w):subprocess.run(['./lm',n,str(h),str(spp),f,str(yaw),str(z),'%.5f'%ox,'%.5f'%oy,str(w)],check=True)
def box(n,yaws):
    b=[9,9,-9,-9];h,w,z=130,320,1.7
    for y in yaws:
        run(n,h,2,OUT+'/fit.pam',y,z,0,0,w);a=np.array(load(OUT+'/fit.pam'))[...,3]>8;ys,xs=np.where(a)
        b=[min(b[0],(xs.min()/w*2-1)*w/h*z),min(b[1],-(1-ys.min()/h*2)*z),max(b[2],((xs.max()+1)/w*2-1)*w/h*z),max(b[3],-(1-(ys.max()+1)/h*2)*z)]
    return b
def win(b,m,mw,mh):
    x0,y0,x1,y1=b;x0-=m;x1+=m;y0-=m;y1+=m;W,H=x1-x0,y1-y0;k=min(mw/W,mh/H);h=round(H*k);w=round(W*k);z=H/2
    return h,w,z,(x0+x1)/2/z,-(y0+y1)/2/z
for n in L:
    j=f'{OUT}/{n}.json'
    if not os.path.exists(j):json.dump(dict(p=win(box(n,[0]),.025,880,700),r=win(box(n,range(0,-360,-30)),.025,600,440)),open(j,'w'))
    J=json.load(open(j))
    for k in ['p']+list(range(24)):
        f=f'{OUT}/{n}_{k}.pam'
        if os.path.exists(f):continue
        h,w,z,ox,oy=J['p' if k=='p' else 'r'];run(n,h,14 if k=='p' else 5,f+'~',0 if k=='p' else -15*k,z,ox,oy,w);os.rename(f+'~',f)
    print(n,J['p'][:2],J['r'][:2],flush=True)
