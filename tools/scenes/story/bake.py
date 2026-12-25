"""이야기 장면·발견 뉴스·세계 투어 배경 굽기 → assets/story/*.webp, found.webp(2x2), tour.webp(2x2)
사용: python3 tools/scenes/story/bake.py [장면 이름...]   (전체 약 25분, 두 코어)
      python3 tools/scenes/story/bake.py --pack          (이미 그린 /tmp/story_out 만 다시 묶기)"""
import os,subprocess,sys
from PIL import Image
D=os.path.dirname(os.path.abspath(__file__));R=os.path.abspath(D+'/../../..');T='/tmp/story_out';os.makedirs(T,exist_ok=True)
SCN=['ship','studio','room','shed','kitchen','hangar','hangar_cn','brief','lab','tatami','teahouse','hall_jp','hall_cn','volcano','dust']
FND=['n_cash','n_coin','n_gold','n_supply'];TOUR=['t_kr','t_jp','t_cn','t_inf']
def pam(f):
    b=open(f,'rb').read();i=b.index(b'ENDHDR\n')+7;h=b[:i].decode().split();return Image.frombytes('RGBA',(int(h[h.index('WIDTH')+1]),int(h[h.index('HEIGHT')+1])),b[i:])
a=[x for x in sys.argv[1:] if x!='--pack']
if '--pack' not in sys.argv:
    subprocess.run(f'gcc -O3 -march=native -ffast-math -fopenmp {D}/story.c -o {T}/story -lm',shell=True,check=True)
    for k in a or ['earth']+TOUR+SCN+FND:
        w,h,s=(700,700,81) if k=='earth' else (640,400,100) if k in TOUR+FND else (960,600,81)
        subprocess.run([f'{T}/story',k,str(w),str(h),str(s),f'{T}/{k}.pam'],check=True)
O=R+'/assets/story';os.makedirs(O,exist_ok=True)
for k in SCN:
    if os.path.exists(f'{T}/{k}.pam'):pam(f'{T}/{k}.pam').convert('RGB').save(f'{O}/{k}.webp',quality=84,method=6)
if os.path.exists(f'{T}/earth.pam'):
    e=pam(f'{T}/earth.pam');e.crop((24,24,676,676)).resize((560,560),Image.LANCZOS).save(f'{O}/earth.webp',quality=86,alpha_quality=95,method=6)
for n,L in(('found',FND),('tour',TOUR)):
    if all(os.path.exists(f'{T}/{k}.pam') for k in L):
        im=[pam(f'{T}/{k}.pam').convert('RGB') for k in L];w,h=im[0].size;S=Image.new('RGB',(w*2,h*2))
        for i,x in enumerate(im):S.paste(x,((i%2)*w,(i//2)*h))
        S.save(f'{O}/{n}.webp',quality=86,method=6)
for f in sorted(os.listdir(O)):print(f,os.path.getsize(f'{O}/{f}')//1024,'KB')
