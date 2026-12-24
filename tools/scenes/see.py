import sys,subprocess,time,numpy as np
from PIL import Image
def load(f):
    b=open(f,'rb').read();i=b.index(b'ENDHDR\n')+7;h=dict(l.split()[:2] for l in b[:i].decode().split('\n')[1:5]);w,hh=int(h['WIDTH']),int(h['HEIGHT']);return Image.fromarray(np.frombuffer(b[i:],np.uint8).reshape(hh,w,4),'RGBA')
if __name__=='__main__':
    n=int(sys.argv[1]);R=Image.new('RGB',(1500,560),'#2a3238');x=0
    for a in sys.argv[2:]:
        nm,w,h=a.split(',');t=time.time();subprocess.run(['./obj',nm,w,h,str(n),nm+'.pam'],check=True);i=load(nm+'.pam');print(nm,round(time.time()-t,1));R.paste(i,(x,5),i);x+=i.width+4
    R.save('/tmp/a.png')
