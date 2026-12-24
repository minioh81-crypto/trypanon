"""/tmp/lmout → assets/landmark: 정지 <id>.webp, 회전 life_<id>_a/_b.webp(6칸 x 2줄, 12장씩)"""
import sys,os,glob,json
import numpy as np,cv2
sys.path.insert(0,'/tmp/ob')
from see import load
from PIL import Image
A='/home/claude/trypanon/assets/landmark/'
def soft(i,s=.35):
    a=np.array(i).astype('f4');b=cv2.GaussianBlur(a[...,:3],(0,0),.8);a[...,:3]=np.clip(a[...,:3]*(1+s)-b*s,0,255);return Image.fromarray(a.astype('u1'),'RGBA')
out={}
for j in sorted(glob.glob('/tmp/lmout/*.json')):
    n=os.path.basename(j)[:-5]
    if not os.path.exists(f'/tmp/lmout/{n}_23.pam'):continue
    p=soft(load(f'/tmp/lmout/{n}_p.pam'));p.save(A+n+'.webp',quality=88,method=6);sz=os.path.getsize(A+n+'.webp')
    for c,o in (('a',0),('b',12)):
        I=[soft(load(f'/tmp/lmout/{n}_{o+k}.pam')) for k in range(12)];w,h=I[0].size;R=Image.new('RGBA',(w*6,h*2))
        for k,i in enumerate(I):R.paste(i,((k%6)*w,(k//6)*h))
        R.save(f'{A}life_{n}_{c}.webp',quality=82,method=5);sz+=os.path.getsize(f'{A}life_{n}_{c}.webp')
    for r in range(4):
        q=f'{A}life_{n}_r{r}.webp'
        if os.path.exists(q):os.remove(q)
    out[n]=p.size;print(n,p.size,(w,h),sz//1024,'KB',flush=True)
# 동상 4곳(Tripo)은 그림은 그대로, 묶음만 새 형식으로
for n in ('yisunsin','sejong','seokgul','leshan'):
    if not os.path.exists(f'{A}life_{n}_r0.webp'):continue
    for c,o in (('a',0),('b',2)):
        I=[Image.open(f'{A}life_{n}_r{o+k}.webp').convert('RGBA') for k in range(2)];R=Image.new('RGBA',(I[0].width,I[0].height*2));R.paste(I[0],(0,0));R.paste(I[1],(0,I[0].height));R.save(f'{A}life_{n}_{c}.webp',quality=88,method=5)
    for r in range(4):os.remove(f'{A}life_{n}_r{r}.webp')
    print(n,R.size)
json.dump(out,open('/tmp/lmsize.json','w'))
