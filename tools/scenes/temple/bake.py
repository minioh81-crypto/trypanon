"""옛 영웅 성전 그림 굽기 → assets/temple/ (wall.webp 720×1080 위아래로 이어짐, slab·gate.webp, icon.webp)
gcc -O3 -march=native -ffast-math -fopenmp temple.c -o /tmp/tmp_art/temple -lm && cd /tmp/tmp_art && python3 <이 파일> [wall|slab|gate|icon]"""
import subprocess,sys,os,numpy as np,cv2
H=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,H+'/..');OUT=H+'/../../../assets/temple/';os.makedirs(OUT,exist_ok=True)
from see import load
from PIL import Image
def sharp(b,k=.45):return np.clip(b*(1+k)-cv2.GaussianBlur(b,(0,0),.9)*k,0,255)
def run(n,w,h,s):
    f=n+'.pam';subprocess.run(['./temple',n,str(w),str(h),str(s),f],check=True);return np.array(load(f)).copy()
W=sys.argv[1:] or ['slab','gate','icon','wall']
for n in W:
    if n=='wall':
        a=run(n,720,1160,30)[...,:3];a=cv2.bilateralFilter(a,5,22,1.6).astype('f4');k=np.linspace(0,1,80)[:,None,None].astype('f4');t=a[:1080].copy();t[:80]=a[1080:]*(1-k)+a[:80]*k
        t=sharp(t);Image.fromarray(t.astype('u1')).save(OUT+'wall.webp',quality=82,method=6)
    else:
        w,h,o=(1440,480,(720,240)) if n!='icon' else (512,512,(256,256));i=run(n,w,h,16 if n!='icon' else 30);c=cv2.bilateralFilter(i[...,:3].copy(),5,22,1.6);al=i[...,3:].astype('f4')/255
        m=cv2.resize(np.concatenate([c*al,al*255],2),o,interpolation=cv2.INTER_AREA);A=np.maximum(m[...,3:]/255,1e-3);b=sharp(np.clip(m[...,:3]/A,0,255).astype('f4'))
        Image.fromarray(np.concatenate([b,m[...,3:]],2).astype('u1'),'RGBA').save(OUT+n+'.webp',quality=88,alpha_quality=92,method=6)
    print(n,os.path.getsize(OUT+n+'.webp')//1024,'KB',flush=True)
