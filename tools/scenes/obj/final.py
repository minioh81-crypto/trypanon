import subprocess,sys,os,time,numpy as np,cv2
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))+'/..')
from see import load
from PIL import Image
OUT='/home/claude/trypanon/assets'
os.makedirs(OUT+'/relic',exist_ok=True);os.makedirs(OUT+'/mat',exist_ok=True)
L=subprocess.run(['./relic','list'],capture_output=True,text=True).stdout.split()
if len(sys.argv)>1:L=[n for n in L if any(n==a or (a.endswith('_') and n.startswith(a)) for a in sys.argv[1].split(','))]
L.sort(key=lambda n:not n.startswith('m_'))
for n in L:
    m=n.startswith('m_');S,N,o=(232,30,116) if m else (336,30,224)
    subprocess.run(['./relic',n,str(S),str(N),'f.pam'],check=True);i=np.array(load('f.pam')).copy()
    c=cv2.bilateralFilter(i[...,:3].copy(),5,16,1.3);a=i[...,3:].astype('f4')/255
    pm=np.concatenate([c*a,a*255],2);k=cv2.resize(pm,(o,o),interpolation=cv2.INTER_AREA);al=np.maximum(k[...,3:]/255,1e-3)
    q=np.concatenate([np.clip(k[...,:3]/al,0,255),k[...,3:]],2);b=cv2.GaussianBlur(q[...,:3],(0,0),.8);q[...,:3]=np.clip(q[...,:3]*1.45-b*.45,0,255)
    Image.fromarray(q.astype('u1'),'RGBA').save(f'{OUT}/{"mat" if m else "relic"}/{n[2:] if m else n}.webp',quality=86,alpha_quality=90,method=6);print(n,flush=True)
