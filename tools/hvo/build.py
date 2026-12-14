"""v564 영웅 출현 음성 묶기.
입력: 폴더 안 kr_yi_1.mp3 … cn_zhh_3.mp3 (나라_영웅_등급, 등급 1~3)
출력: assets/sfx/hvo_kr.mp3·hvo_jp.mp3·hvo_cn.mp3 + src/trypanon.html 의 HVO 구간표
사용: python3 tools/hvo/build.py <입력폴더>"""
import sys,os,re,json,subprocess,tempfile,pathlib
ROOT=pathlib.Path(__file__).resolve().parents[2];SRC=ROOT/'src'/'trypanon.html';OUT=ROOT/'assets'/'sfx'
inp=pathlib.Path(sys.argv[1]);GAP=.3
def dur(f):return float(subprocess.check_output(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',str(f)]).decode().strip())
files={};
for f in sorted(inp.glob('*.mp3')):
    m=re.match(r'(kr|jp|cn)_([a-z]+)_([123])\.mp3$',f.name)
    if m:files.setdefault(m[1],{}).setdefault(m[2],{})[int(m[3])]=f
tab={}
with tempfile.TemporaryDirectory() as td:
    for c,H in files.items():
        parts=[];t=0;tab[c]={}
        sil=pathlib.Path(td)/'sil.wav';subprocess.run(['ffmpeg','-v','error','-y','-f','lavfi','-i',f'anullsrc=r=44100:cl=mono','-t',str(GAP),str(sil)],check=True)
        for h in sorted(H):
            tab[c][h]=[]
            for k in (1,2,3):
                f=H[h].get(k) or H[h].get(1)
                w=pathlib.Path(td)/f'{c}_{h}_{k}.wav'
                # 앞뒤 무음 자르고 소리 크기 맞춤(-16 LUFS 근처)
                subprocess.run(['ffmpeg','-v','error','-y','-i',str(f),'-af','silenceremove=start_periods=1:start_threshold=-45dB,areverse,silenceremove=start_periods=1:start_threshold=-45dB,areverse,loudnorm=I=-16:TP=-1.5:LRA=11','-ac','1','-ar','44100',str(w)],check=True)
                d=dur(w);tab[c][h].append([round(t,3),round(d+.05,3)]);parts+= [w,sil];t+=d+GAP
        lst=pathlib.Path(td)/f'{c}.txt';lst.write_text(''.join(f"file '{p}'\n" for p in parts))
        subprocess.run(['ffmpeg','-v','error','-y','-f','concat','-safe','0','-i',str(lst),'-ac','1','-ar','44100','-c:a','libmp3lame','-b:a','80k',str(OUT/f'hvo_{c}.mp3')],check=True)
        print(c,round(t,2),'s',os.path.getsize(OUT/f'hvo_{c}.mp3')//1024,'KB')
s=SRC.read_text();s2=re.sub(r'const HVO=.*?/\*HVO_TABLE\*/','const HVO='+json.dumps(tab,separators=(',',':'))+'/*HVO_TABLE*/',s,count=1)
assert s2!=s or 'HVO_TABLE' in s;SRC.write_text(s2);print(json.dumps(tab))
