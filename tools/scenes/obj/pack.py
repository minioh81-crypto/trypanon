"""낱장 유물·재료 그림을 큰 그림 한 장씩으로 묶는다(요청 수·파일 수 줄이기). 칸 순서표는 화면 코드(REL_AT, MATF)에 넣는다."""
import glob,os,sys,json
from PIL import Image
SRC=sys.argv[1];OUT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../../assets')
def pack(files,cell,cols,out):
    R=Image.new('RGBA',(cols*cell,-(-len(files)//cols)*cell));L=[]
    for k,f in enumerate(files):R.paste(Image.open(f).convert('RGBA'),((k%cols)*cell,(k//cols)*cell));L.append(os.path.basename(f)[:-5])
    R.save(out,quality=90,alpha_quality=92,method=6);print(out,R.size,os.path.getsize(out)//1024,'KB');return L
T={c:[n[3:] for n in pack(sorted(glob.glob(f'{SRC}/relic/{c}_*.webp')),224,7,f'{OUT}/relic_{c}.webp')] for c in ('kr','jp','cn')}
T['mat']=pack(sorted(glob.glob(f'{SRC}/mat/*.webp')),116,7,f'{OUT}/mat.webp');json.dump(T,open('/tmp/pack.json','w'))
