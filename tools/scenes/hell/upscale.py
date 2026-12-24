import sys,time,torch,numpy as np
from PIL import Image
from spandrel import ModelLoader
torch.set_num_threads(2)
S={'55':'5c6a6322','37':'54e76511','19':'cc2b39e0','1':'43311204'}
def cell(n):
    b=[55,37,19,1][0 if n>=55 else 1 if n>=37 else 2 if n>=19 else 3]
    im=Image.open(f'/mnt/user-data/uploads/{S[str(b)]}-image.png').convert('RGB')
    k=17-(n-b)
    if b==1:
        X=[1,300,594,895,1191,1483,1773];Y=[(4,283),(300,564),(573,882)];return im.crop((X[k%6]+5,Y[k//6][0],X[k%6+1]-4,Y[k//6][1]))
    w,h=im.width/6,im.height/3
    return im.crop((round(k%6*w),round(k//6*h),round((k%6+1)*w),round((k//6+1)*h)))
if __name__=='__main__':
    m=ModelLoader().load_from_file('RealESRGAN_x4plus_anime_6B.pth').eval()
    for n in map(int,sys.argv[1].split(',')):
        t=time.time();c=cell(n);c.save(f'c{n}.png');x=torch.from_numpy(np.array(c)).permute(2,0,1)[None].float()/255
        with torch.inference_mode():y=m(x)
        Image.fromarray((y[0].clamp(0,1)*255).byte().permute(1,2,0).numpy()).save(f'u{n}.png');print(n,c.size,y.shape,round(time.time()-t,1),flush=True)
