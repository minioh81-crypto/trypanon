#!/usr/bin/env python3
"""미니게임 그림 굽기(v679~) → assets/mini/. 사용: python3 tools/scenes/mini/bake.py [pk yut mj] [--fast]
못 위치(pkn.h)는 게임 코드의 PKN 을 그대로 뽑아 씀 → 못을 옮기면 다시 구울 것"""
import os,re,subprocess,sys,numpy as np,cv2
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..');sys.path.insert(0,D+'/..')
from see import load
from PIL import Image,ImageFilter
T='/tmp/mini_out';os.makedirs(T,exist_ok=True);O=R+'/assets/mini';os.makedirs(O,exist_ok=True)
FAST='--fast' in sys.argv;W=[a for a in sys.argv[1:] if a[0]!='-'] or ['pk','yut','mj']
SP=16 if FAST else 64
def build():
    s=open(R+'/src/trypanon.html').read();i=s.find('/* PKN 시작 */');js=s[i:s.index('/* PKN 끝 */')] if i>0 else open(D+'/phys.js').read().split('/* 막대')[0]
    subprocess.run(['node','-e',js+";require('fs').writeFileSync(%r,'static const float PKN_[][2]={'+PKN.map(n=>'{'+n[0].toFixed(1)+'f,'+n[1].toFixed(1)+'f}').join(',')+'};\\n#define PKNN '+PKN.length)"%(D+'/pkn.h')],check=True)
    for n in('mini','nk'):subprocess.run(['gcc','-O3','-march=native','-ffast-math','-fopenmp',f'{D}/{n}.c','-o',f'{T}/{n}','-lm'],check=True)
def mini(n,w,h,sp=None):
    subprocess.run([T+'/mini',n,str(w),str(h),str(sp or SP),f'{T}/{n}.pam'],check=True,stderr=subprocess.DEVNULL);return load(f'{T}/{n}.pam').copy()
def nk(n,s,o):
    subprocess.run([T+'/nk',n,str(s),'36',f'{T}/{n}.pam'],check=True);a=np.array(load(f'{T}/{n}.pam')).copy();a[...,:3]=cv2.bilateralFilter(a[...,:3].copy(),5,16,1.3);return small(Image.fromarray(a),o,o)
def small(im,w,h):
    a=np.array(im).astype('f4');al=a[...,3:]/255;p=cv2.resize(np.concatenate([a[...,:3]*al,a[...,3:]],2),(w,h),interpolation=cv2.INTER_AREA);k=np.maximum(p[...,3:]/255,1e-3);return Image.fromarray(np.concatenate([p[...,:3]/k,p[...,3:]],2).clip(0,255).astype('u1'),'RGBA')
def gain(im,g):
    a=np.array(im).astype('f4');a[...,:3]=255*(1-(1-a[...,:3]/255)**g);return Image.fromarray(a.clip(0,255).astype('u1'),'RGBA')
def pk():
    bd=mini('pk',780,1586)
    # 판 뒤 그림: 게임 안 겨울 후지산을 밤으로
    f=Image.open(R+'/assets/scene/fuji-winter.webp').convert('RGB');k=1100/f.height;f=f.resize((int(f.width*k),1100),Image.LANCZOS).crop((330,0,330+700,1100))
    a=np.array(f).astype('f4')/255;y=np.linspace(0,1,1100)[:,None,None];n=a**1.25*np.array([.44,.40,.62])*(.50+.42*np.sin(np.pi*np.clip(y*1.25,0,1)));n+=np.array([.05,.02,.12])*(1-y);n=n*(1-.45*np.clip((y-.62)/.38,0,1))
    bg=Image.fromarray((n.clip(0,1)*255).astype('u1'));P=Image.new('RGBA',bd.size,(0,0,0,0));P.paste(bg.crop((0,0,692,1086)),(44,196))
    sh=Image.new('RGBA',bd.size,(0,0,0,0));al=bd.getchannel('A');m=Image.new('L',bd.size,0);m.paste(al,(5,9));m=m.filter(ImageFilter.GaussianBlur(5)).point(lambda v:int(v*.62));sh.putalpha(m);cl=Image.new('L',bd.size,0);cl.paste(255,(44,196,736,1282));sh.putalpha(Image.fromarray(np.minimum(np.array(m),np.array(cl))))
    P.alpha_composite(sh);P.alpha_composite(bd);P.crop((0,176,780,1586)).save(O+'/pk.webp',quality=84,alpha_quality=90,method=6)
    # 낱개: 공 64 · 풍차 96 · 손잡이 220 · 뚜껑 460x100 · 고양이 몸 260 · 팔 260
    S=Image.new('RGBA',(740,360),(0,0,0,0))
    S.paste(gain(small(mini('ball',192,192),52,52),2.1),(0,0));S.paste(small(mini('mill',288,288),96,96),(60,0));S.paste(small(mini('knob',440,440),220,220),(0,104));S.paste(small(mini('lid',920,200),460,100),(230,0));S.paste(nk('body',620,250),(230,104));S.paste(nk('arm',620,250),(486,104))
    S.save(O+'/pkspr.webp',quality=88,alpha_quality=92,method=6)
build()
for w in W:globals()[w]()
for f in sorted(os.listdir(O)):print(f,os.path.getsize(f'{O}/{f}')//1024,'KB',Image.open(f'{O}/{f}').size)
