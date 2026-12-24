"""시추사 진급 트리 아이콘 14개 → assets/job.webp (7칸×2줄, 한 칸 128). ./relic 을 만든 폴더에서 실행. 순서 = 화면 코드의 CJ 순서"""
import subprocess,sys,os,numpy as np,cv2
H=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,H+'/..')
from see import load
from PIL import Image
N='bore exp mantle assay march diver crusher appraiser pioneer admiral corelord goldking marshal seaking'.split();o=128;R=Image.new('RGBA',(7*o,2*o))
for k,n in enumerate(N):
    subprocess.run(['./relic','j_'+n,'272','40','f.pam'],check=True);i=np.array(load('f.pam')).copy()
    c=cv2.bilateralFilter(i[...,:3].copy(),5,18,1.4);a=i[...,3:].astype('f4')/255;m=cv2.resize(np.concatenate([c*a,a*255],2),(o-4,o-4),interpolation=cv2.INTER_AREA);al=np.maximum(m[...,3:]/255,1e-3)
    q=np.concatenate([np.clip(m[...,:3]/al,0,255),m[...,3:]],2);b=cv2.GaussianBlur(q[...,:3],(0,0),.8);q[...,:3]=np.clip((q[...,:3]*1.45-b*.45)*1.06,0,255);R.paste(Image.fromarray(q.astype('u1'),'RGBA'),((k%7)*o+2,(k//7)*o+2))
R.save(H+'/../../../assets/job.webp',quality=90,alpha_quality=92,method=6);print(R.size,os.path.getsize(H+'/../../../assets/job.webp'))
