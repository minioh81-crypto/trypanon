#!/usr/bin/env python3
"""드릴 타이밍 지층 그림 굽기(v672): strata.c → assets/item/dt.webp (흙·암석·화강암·맨틀·핵 각 800x440, 맨 아래 쉼터 동굴 800x360)"""
import subprocess,pathlib,tempfile
import numpy as np
from PIL import Image
H=pathlib.Path(__file__).resolve().parent;T=pathlib.Path(tempfile.mkdtemp());O=H.parents[2]/'assets'/'item'/'dt.webp'
subprocess.run(['gcc','-O3','-march=native','-ffast-math','-fopenmp',str(H/'strata.c'),'-o',str(T/'s'),'-lm'],check=True);subprocess.run([str(T/'s'),str(T/'o')],check=True)
im=Image.fromarray(np.frombuffer((T/'o').read_bytes(),np.uint8).reshape(-1,800,4),'RGBA')
# 쉼터 동굴 왼쪽에 텐트(시추 현장 소품 그림을 땅바닥 없이) + 바닥 그림자 + 모닥불 색
from PIL import ImageDraw,ImageFilter
subprocess.run(['gcc','-O3','-march=native','-ffast-math','-fopenmp',str(H.parent/'scenes.c'),'-o',str(T/'c'),'-lm'],check=True);subprocess.run([str(T/'c'),'camp','1000','250','4',str(T/'camp'),'n'],check=True)
b=(T/'camp.pam').read_bytes();k=b.index(b'ENDHDR\n')+7;t=Image.fromarray(np.frombuffer(b[k:],np.uint8).reshape(250,1000,4),'RGBA').crop((0,0,268,250));t=t.crop(t.getbbox());t=t.resize((int(t.width*.95),int(t.height*.95)),Image.LANCZOS)
a=np.asarray(t).astype(float);g=np.linspace(.42,.92,t.width)[None,:,None];a[...,:3]*=g*np.array([1,.80,.62]);t=Image.fromarray(a.clip(0,255).astype(np.uint8),'RGBA')
x,y=72,2200+286-t.height;s=Image.new('RGBA',im.size);ImageDraw.Draw(s).ellipse((x-14,2200+268,x+t.width+6,2200+300),fill=(10,4,2,170));im.alpha_composite(s.filter(ImageFilter.GaussianBlur(7)));im.alpha_composite(t,(x,y));
im.save(O,quality=80,method=6);print(im.size,O.stat().st_size//1024,'KB')
