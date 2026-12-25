#!/usr/bin/env python3
"""원정지 풍경 굽기(v657, v670 넓은 그림): scenes.c를 컴파일해 모든 장면을 그려 assets/scene/<장면>-<계절>.webp 로 저장.
그림은 1040x900: 원정 창은 그 안의 800x425(왼쪽 0, 위 365)만, 원정 시추 배경은 넓게 씀(게임의 SCN_W…와 같은 값). 바닷속 장면 4개는 창에서만 쓰므로 800x425.
oil_<바다> = 해양 유전 시추 배경 800x1025(가운데는 시추선 자리)
camp = 시추 현장 소품(투명 바탕) assets/scene/camp.webp
사용: python3 tools/scenes/bake.py [장면 …|camp]   (전부: 약 30분) · 필요: gcc, pillow, numpy"""
import subprocess,sys,pathlib,re,tempfile
import numpy as np
from PIL import Image
H=pathlib.Path(__file__).resolve().parent;OUT=H.parents[1]/'assets'/'scene';OUT.mkdir(parents=True,exist_ok=True)
T=pathlib.Path(tempfile.mkdtemp());exe=T/'scenes';UNDER={'okinawa','trench','ecs','scsb'}
subprocess.run(['gcc','-O3','-march=native','-ffast-math','-fopenmp',str(H/'scenes.c'),'-o',str(exe),'-lm'],check=True)
ids=sys.argv[1:] or re.findall(r'"(\w+)"',re.search(r'IDS\[\]=\{(.*?),0\};',(H/'scenes.c').read_text(),re.S)[1])+['camp']
n=0
for i in ids:
    if i=='camp':
        subprocess.run([str(exe),'camp','1000','250','4',str(T/i)],check=True);b=(T/'camp.pam').read_bytes();k=b.index(b'ENDHDR\n')+7
        Image.fromarray(np.frombuffer(b[k:],np.uint8).reshape(250,1000,4),'RGBA').save(OUT/'camp.webp',quality=86,method=6);continue
    subprocess.run([str(exe),i,'800','425','2',str(T/i)]+([] if i in UNDER else ['420','180','0','0'] if i.startswith('oil_') else ['365','110','0','240']),check=True)
    for f in sorted(T.glob(i+'-*.ppm')):
        o=OUT/(f.stem+'.webp');Image.open(f).save(o,quality=80,method=5);n+=o.stat().st_size;f.unlink()
    print(i,flush=True)
print(len(list(OUT.glob('*.webp'))),'장',round(n/1048576,1),'MB')
