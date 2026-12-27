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
def nks(n,s,sp,yaw=None):
    subprocess.run([T+'/nk',n,str(s),str(sp),f'{T}/{n}.pam']+([str(yaw)] if yaw is not None else []),check=True);a=np.array(load(f'{T}/{n}.pam')).copy();a[...,:3]=cv2.bilateralFilter(a[...,:3].copy(),5,18,1.4);return Image.fromarray(a)
def yut():
    mini('yut',780,1586).crop((0,176,780,1536)).convert('RGB').save(O+'/yut.webp',quality=80,method=6)
    # 낱개: 윷가락 도는 그림 12장(36x150) · 복주머니 130(시안 그림) · 말 140 · 도깨비 140
    S=Image.new('RGBA',(570,300),(0,0,0,0))
    for i in range(12):
        a=small(nks('stick',450,25,i*30),150,150).crop((57,0,93,150));S.paste(a,(i*36,0))
    S.paste(small(nks('pouch',390,36),130,130),(440,0));S.paste(small(nks('dok',420,36),140,140),(160,160));S.paste(small(nks('horse',420,36),140,140),(300,160))
    S.save(O+'/yutspr.webp',quality=88,alpha_quality=92,method=6)
    yutbig()
    c=Image.new('RGBA',(120,120),(0,0,0,0))
    for i,(f,a) in enumerate(((0,28),(6,4),(0,-22))):
        k=S.crop((f*36,0,f*36+36,150)).resize((26,108),Image.LANCZOS);q=Image.new('RGBA',(120,120),(0,0,0,0));q.paste(k,(47+(i-1)*-22,6));c.alpha_composite(q.rotate(a,Image.BICUBIC,center=(60+(i-1)*-22,60)))
    c.resize((96,96),Image.LANCZOS).save(O+'/yuticon.webp',quality=88)
def yutbig():
    """v698 연출용 큰 그림(320칸 4개): 말 · 도깨비 · 웃는 도깨비 · 어질어질 도깨비"""
    S=Image.new('RGBA',(1280,320),(0,0,0,0))
    for i,n in enumerate(('horse','dok','dokl','dokc')):S.paste(small(nks(n,640,16 if FAST else 30),320,320),(i*320,0))
    S.save(O+'/yutbig.webp',quality=86,alpha_quality=92,method=6)
def yutrel():
    """v699 윷판 유물 세 개(엽전·금관·금괴 112칸): 큰 유물 모음을 안 읽게 따로"""
    import re
    L=re.search(r"const REL_AT=\{kr:'([^']*)'",open(R+'/src/trypanon.html').read()).group(1).split();A=Image.open(R+'/assets/relic_kr.webp').convert('RGBA');S=Image.new('RGBA',(336,112),(0,0,0,0))
    for i,n in enumerate(('yeop','crown','goldbar')):
        j=L.index(n);S.paste(small(A.crop((j%7*224,j//7*224,j%7*224+224,j//7*224+224)),112,112),(i*112,0))
    S.save(O+'/yutrel.webp',quality=88,alpha_quality=92,method=6)
def pkbig():
    """v699 파친코 연출 그림(320칸 2개): 만세 고양이 · 시무룩 고양이"""
    S=Image.new('RGBA',(640,320),(0,0,0,0))
    for i,n in enumerate(('catj','cats')):S.paste(small(nks(n,640,16 if FAST else 36),320,320),(i*320,0))
    S.save(O+'/pkbig.webp',quality=86,alpha_quality=92,method=6)
def mjbig():
    """v699 마작 연출 그림: 큰 패 中·發·梅(240x320) · 금덩이(320x320)"""
    t=gain(small(mini('tile',480,640,100),240,320),1.18);S=Image.new('RGBA',(1040,320),(0,0,0,0))
    for i,k in enumerate(('dz','df','fm')):
        c=t.copy();c.alpha_composite(face(k,2),(32,46));S.paste(c,(i*240,0))
    S.paste(small(nks('ybao',640,16 if FAST else 30),320,320),(720,0));S.save(O+'/mjbig.webp',quality=86,alpha_quality=92,method=6)
KIND=['m1','m2','m3','p1','p2','p3','s1','s2','s3','we','ws','ww','wn','dz','df','db','fm']# 게임 코드 MJK 와 같은 순서
def face(k,sz2=1):
    """패 앞면 새김(88x106 = 화면 44x53 의 2배)을 4배 크기로 그려 줄임: 어두운 새김 + 아래쪽 밝은 턱"""
    from PIL import ImageDraw,ImageFont
    import math
    z=4;W,H=88*z,106*z;I=Image.new('RGBA',(W,H),(0,0,0,0));d=ImageDraw.Draw(I);F=lambda s:ImageFont.truetype('/usr/share/fonts/opentype/noto/NotoSerifCJK-Black.ttc',int(s*z),index=2)
    def tx(t,y,s,c):d.text((W/2,y*z),t,font=F(s),fill=c,anchor='mm')
    def dot(x,y,r):
        x*=z;y*=z;r*=z
        d.ellipse((x-r,y-r,x+r,y+r),fill='#1a4ea8');q=r*.72;d.ellipse((x-q,y-q,x+q,y+q),fill='#f8f2e2')
        for i in range(6):
            a=i*math.pi/3;u=x+math.cos(a)*r*.48;w=y+math.sin(a)*r*.48;e=r*.17;d.ellipse((u-e,w-e,u+e,w+e),fill='#12805a')
        e=r*.28;d.ellipse((x-e,y-e,x+e,y+e),fill='#c4181a')
    t,n=k[0],int(k[1]) if k[1].isdigit() else 0
    if t=='m':tx('一二三'[n-1],30,36,'#1a1a1a');tx('萬',74,42,'#c4181a')
    elif t=='p':
        for x,y in[[(44,53)],[(44,30),(44,76)],[(24,24),(44,53),(64,82)]][n-1]:dot(x,y,25 if n==1 else 17)
    elif t=='s':
        for x in[[44],[28,60],[20,44,68]][n-1]:
            d.rounded_rectangle(((x-7)*z,10*z,(x+7)*z,96*z),7*z,fill='#137a44')
            for y in(10,36,63,90):d.rounded_rectangle(((x-9)*z,y*z,(x+9)*z,(y+6)*z),3*z,fill='#0b5a30')
            for y in(19,45,72):d.rounded_rectangle(((x-4)*z,y*z,(x-1)*z,(y+13)*z),1.5*z,fill='#7ad89a')
    elif t=='w':tx({'e':'東','s':'南','w':'西','n':'北'}[k[1]],52,64,'#161616')
    elif k=='dz':tx('中',52,68,'#cc1418')
    elif k=='df':tx('發',52,64,'#0f7a40')
    elif k=='db':
        for m,w in((14,6),(26,2.6)):d.rounded_rectangle((m*z,(m+1)*z,(88-m)*z,(105-m)*z),4*z,outline='#1a4ea8',width=int(w*z))
    else:
        d.line([(20*z,98*z),(34*z,76*z),(64*z,66*z)],fill='#5a3018',width=5*z,joint='curve')
        for x,y,q in((38,38,1),(66,66,.55)):
            for i in range(5):
                a=i*1.2566-1.57;u=x+math.cos(a)*15*q;v=y+math.sin(a)*15*q;r=11.5*q;d.ellipse(((u-r)*z,(v-r)*z,(u+r)*z,(v+r)*z),fill='#e2467c')
            r=6.5*q;d.ellipse(((x-r)*z,(y-r)*z,(x+r)*z,(y+r)*z),fill='#ffd84a')
    A=I.getchannel('A');lt=Image.new('RGBA',(W,H),(255,255,255,0));lt.putalpha(A.point(lambda v:int(v*.9)));dk=Image.new('RGBA',(W,H),(60,40,20,0));dk.putalpha(A.point(lambda v:int(v*.45)))
    R=Image.new('RGBA',(W,H),(0,0,0,0));R.alpha_composite(lt,(0,5));R.paste(dk.crop((0,3,W,H)),(0,0),dk.crop((0,3,W,H)));R.alpha_composite(I);return R.resize((int(88*sz2),int(106*sz2)),Image.LANCZOS)
def mj():
    mini('mj',780,1586).crop((0,176,780,1536)).convert('RGB').save(O+'/mj.webp',quality=82,method=6)
    t=small(mini('tile',480,640,100),120,160);t=gain(t,1.18);S=Image.new('RGBA',(720,480),(0,0,0,0))
    for i,k in enumerate(KIND):
        c=t.copy();f=face(k);c.alpha_composite(f,(16,23));S.paste(c,(i%6*120,i//6*160))
    S.save(O+'/mjspr.webp',quality=90,alpha_quality=92,method=6)
build()
for w in W:globals()[w]()
for f in sorted(os.listdir(O)):print(f,os.path.getsize(f'{O}/{f}')//1024,'KB',Image.open(f'{O}/{f}').size)
