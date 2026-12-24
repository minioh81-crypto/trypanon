#!/usr/bin/env python3
"""원정지 풍경 굽기(v657): scenes.c를 컴파일해 모든 장면을 그려 assets/scene/<장면>-<계절>.webp 로 저장.
사용: python3 tools/scenes/bake.py [장면 …]   (전부: 약 10분) · 필요: gcc, pillow"""
import subprocess,sys,pathlib,re,tempfile
from PIL import Image
H=pathlib.Path(__file__).resolve().parent;OUT=H.parents[1]/'assets'/'scene';OUT.mkdir(parents=True,exist_ok=True)
T=pathlib.Path(tempfile.mkdtemp());exe=T/'scenes'
subprocess.run(['gcc','-O3','-march=native','-ffast-math','-fopenmp',str(H/'scenes.c'),'-o',str(exe),'-lm'],check=True)
ids=sys.argv[1:] or re.findall(r'"(\w+)"',re.search(r'IDS\[\]=\{(.*?),0\};',(H/'scenes.c').read_text(),re.S)[1])
n=0
for i in ids:
    subprocess.run([str(exe),i,'800','425','2',str(T/i)],check=True)
    for f in sorted(T.glob(i+'-*.ppm')):
        o=OUT/(f.stem+'.webp');Image.open(f).save(o,quality=80,method=5);n+=o.stat().st_size;f.unlink()
    print(i,flush=True)
print(len(list(OUT.glob('*.webp'))),'장',round(n/1048576,1),'MB')
