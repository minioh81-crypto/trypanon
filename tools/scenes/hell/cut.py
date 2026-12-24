import sys,cv2,numpy as np,os
from upscale import cell
from PIL import Image
P={4:{'nos':1,'fx':1},7:{'sdc':15},20:{'fill':.95,'ng':1},26:{'fill':.95,'ng':1,'keep':1},34:{'fill':.95,'ng':1,'keep':1},30:{'keep':1,'b0':1,'b1':3.5,'t0':4,'fx':1},24:{'fill':.96},31:{'fill':.96},22:{'fill':.97},62:{'nos':1},19:{'ng':1},21:{'ng':1},23:{'ng':1},31:{'ng':1,'fill':.96},33:{'ng':1},24:{'ng':1,'fill':.96},41:{'fx':1},49:{'fx':1},53:{'fx':1},58:{'fx':1},37:{'fx':1}}  #
def ss(x,a,b):t=np.clip((x-a)/(b-a),0,1);return t*t*(3-2*t)
def cut(n,out,sz=760,q=84):
    o=P.get(n,{});U=cv2.imread(f'u{n}.png');H,W=U.shape[:2]
    O=cv2.resize(cv2.cvtColor(np.array(cell(n)),cv2.COLOR_RGB2BGR),(W,H),interpolation=cv2.INTER_LANCZOS4)
    I=cv2.addWeighted(U,.8,O,.2,0);m=12;I=I[m:H-m,m:W-m];H,W=I.shape[:2]
    L=cv2.cvtColor(I.astype(np.float32)/255,cv2.COLOR_BGR2Lab)
    y,x=np.mgrid[0:H,0:W].astype(np.float32);x=x/W*2-1;y=y/H*2-1
    T=np.stack([x**i*y**j for i in range(5) for j in range(5-i)],-1)
    gs=L[::8,::8].reshape(-1,3);tt=T[::8,::8].reshape(len(gs),-1)
    e=np.zeros((H,W),bool);b=44;e[:b]=e[-b:]=e[:,:b]=e[:,-b:]=True;w=e[::8,::8].ravel()
    med=np.median(gs[w],0);ok=w&(np.linalg.norm(gs-med,axis=1)<16)
    for it in range(14):
        c,*_=np.linalg.lstsq(tt[ok],gs[ok],rcond=None);d=np.linalg.norm(gs-tt@c,axis=1);ok=d<(9 if it<5 else 5)
    B=(T@c).astype(np.float32);wt=np.float32([.9,1.25,1.25])
    gl=cv2.GaussianBlur(L[...,0],(0,0),2);gx=np.hypot(cv2.Sobel(gl,cv2.CV_32F,1,0),cv2.Sobel(gl,cv2.CV_32F,0,1));flat=cv2.blur(gx,(9,9))<o.get('fl',2.2)
    # 가까운 배경색으로 한 번 더 맞춤
    for s in (90,45):
        D=np.linalg.norm((L-B)*wt,axis=2);k=((D<7)&flat).astype(np.float32);sm=lambda z:cv2.resize(cv2.GaussianBlur(cv2.resize(z,None,fx=.125,fy=.125,interpolation=cv2.INTER_AREA),(0,0),s/8),(W,H))
        ww=sm(k)[...,None];R=sm((L-B)*k[...,None]);B=B+R/(ww+.02)
    D=cv2.GaussianBlur(np.linalg.norm((L-B)*wt,axis=2),(0,0),.8);t0=o.get('t0',5.5)
    a=ss(D,t0,t0+9)
    k,lab,st,_=cv2.connectedComponentsWithStats((a<.5).astype(np.uint8),connectivity=4)
    for i in range(1,k):
        x0,y0,w0,h0,ar=st[i];mk=lab[y0:y0+h0,x0:x0+w0]==i
        if ar<200 or (np.median(D[y0:y0+h0,x0:x0+w0][mk])>4.2 and ar<30000):a[y0:y0+h0,x0:x0+w0][mk]=1
    # 배경에 붙은 그림자·빛 번짐(결이 없고 색이 비슷한 곳)은 옅게
    if not o.get('keep'):
        dc=np.hypot(L[...,1]-B[...,1],L[...,2]-B[...,2]);ps=((D<t0+4)|(flat&(D<o.get('sh',30))&(dc<o.get('dc',9)))).astype(np.uint8);ps=cv2.morphologyEx(ps,cv2.MORPH_OPEN,np.ones((5,5)))
        bg=(D<t0)&flat;k,lab,st,_=cv2.connectedComponentsWithStats(ps,connectivity=4);cnt=np.bincount(lab[bg],minlength=k);good=np.zeros(k,bool);good[1:]=cnt[1:]>400
        r=good[lab];a=np.where(r,np.minimum(a,ss(D,t0+6,60)*.55),a)
    M=cv2.imread(f'ma{n}.png',0).astype(np.float32)/255;M=M[m:-m,m:-m];K=lambda r:cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(r,r))
    body=cv2.erode((M>.96).astype(np.uint8),K(9));body=cv2.GaussianBlur(body.astype(np.float32),(0,0),2)
    a=np.maximum(a,body*ss(D,o.get('b0',2),o.get('b1',5)))
    if 1:a=np.maximum(a,cv2.GaussianBlur(cv2.erode((M>o.get('fill',.975)).astype(np.uint8),K(13)).astype(np.float32),(0,0),2))
    if not o.get('ng'):   # 진짜 빈틈: 배경색과 거의 같고 결이 없는 넓은 곳
        gp=((D<o.get('gd',4.2))).astype(np.uint8);gp=cv2.morphologyEx(gp,cv2.MORPH_OPEN,K(5));k,lab,st,_=cv2.connectedComponentsWithStats(gp,connectivity=4);g=np.zeros(k,bool)
        for i in range(1,k):
            x0,y0,w0,h0,ar=st[i];mk=lab[y0:y0+h0,x0:x0+w0]==i
            g[i]=ar>o.get('ga',1100) and np.median(D[y0:y0+h0,x0:x0+w0][mk])<2.6
        g=cv2.dilate(g[lab].astype(np.uint8),K(7))>0;a=np.where(g,np.minimum(a,ss(D,4,12)),a)
    if not o.get('fx'):
        out_=1-cv2.GaussianBlur(cv2.dilate((M>.4).astype(np.uint8),K(9)).astype(np.float32),(0,0),2);a=a*(1-out_)+out_*np.minimum(a,ss(D,12,32))
    a=cv2.GaussianBlur(a.astype(np.float32),(0,0),.8)
    k,lab,st,ce=cv2.connectedComponentsWithStats((a>.15).astype(np.uint8),connectivity=8);big=1+np.argmax(st[1:,4]);kill=np.zeros(k,bool)
    for i in range(1,k):
        if i==big:continue
        x0,y0,w0,h0,ar=st[i];mxa=a[y0:y0+h0,x0:x0+w0][lab[y0:y0+h0,x0:x0+w0]==i].max()
        kill[i]=ar<120 or mxa<.5 or (ce[i][0]<W*.22 and ce[i][1]<H*.18 and not o.get('tl')) or (min(w0,h0)<16 and (x0<6 or y0<6 or x0+w0>W-6 or y0+h0>H-6))
    a[kill[lab]]=0
    lb=o.get('lab')
    if lb is not None or 37<=n<=72:   # 붙어 있는 번호 글자
        z=np.zeros((H,W),np.uint8);z[int(H*.02):int(H*.125),int(W*.03):int(W*.18)]=1;dk=((L[...,0]<(lb or 22))&(z>0)).astype(np.uint8)
        k,lab,st,_=cv2.connectedComponentsWithStats(dk)
        for i in range(1,k):
            x0,y0,w0,h0,ar=st[i]
            if ar>500 and 60<h0<110 and x0>W*.03+2 and x0+w0<W*.18-2 and y0>H*.02+2:a[cv2.dilate((lab==i).astype(np.uint8),np.ones((13,13)))>0]=0
    if n<=18:   # 붉은 번호표
        z=np.zeros((H,W),np.uint8);r=(L[...,1]>28)&(L[...,2]>8)&(L[...,0]<48)&(y<-.55)&(x<-.55);k,lab,st,_=cv2.connectedComponentsWithStats(r.astype(np.uint8))
        for i in range(1,k):
            x0,y0,w0,h0,ar=st[i]
            if ar>6000:
                w0=min(w0,215);h0=min(h0,230);bt=y0+h0;pts=np.array([[x0-12,0],[x0+w0+9,0],[x0+w0+9,bt-26],[x0+w0//2,bt+14],[x0-12,bt-26]]);cv2.fillPoly(z,[pts],1)
        a[z>0]=0
    shd=None
    if not o.get('nos'):   # 발밑 그림자: 배경보다 어둡고 색이 같은 납작한 조각 → 검은 그림자로
        dc=np.hypot(L[...,1]-B[...,1],L[...,2]-B[...,2]);dl=B[...,0]-L[...,0]
        m1=((y>.5)&(dc<o.get('sdc',10))&(dl>3)&(dl<o.get('sdl',34))&(cv2.blur(gx,(7,7))<4.5)).astype(np.uint8);m1=cv2.morphologyEx(m1,cv2.MORPH_OPEN,np.ones((5,9)));k,lab,st,_=cv2.connectedComponentsWithStats(m1);z=np.zeros((H,W),np.uint8)
        for i in range(1,k):
            x0,y0,w0,h0,ar=st[i]
            if (ar>900 and w0>h0*2) or (ar>160 and w0>h0*4):z[lab==i]=1
        z0=z;z=(cv2.dilate(z0,np.ones((17,61)))&((dc<11)&(dl<30)&(L[...,0]<B[...,0]+4)).astype(np.uint8)&(y>o.get('sy',.72)).astype(np.uint8))|cv2.dilate(z0,np.ones((9,9)))&((dc<14)&(L[...,0]<B[...,0]+6)&(dl<44)).astype(np.uint8)&(y>.45).astype(np.uint8);af=(((a>.12)&(z==0))).astype(np.uint8);vo=cv2.morphologyEx(af,cv2.MORPH_OPEN,np.ones((40,1),np.uint8));th=(af&(1-vo)&((dc<17)&(dl<o.get('tdl',58))).astype(np.uint8)&(y>.7).astype(np.uint8));th=cv2.morphologyEx(cv2.morphologyEx(th,cv2.MORPH_CLOSE,np.ones((3,15))),cv2.MORPH_OPEN,np.ones((1,46),np.uint8));z=np.maximum(z,cv2.dilate(th,np.ones((7,9)))&(1-vo));z=cv2.GaussianBlur(z.astype(np.float32),(0,0),1.5);shd=z
        a=a*(1-z)+z*np.clip(dl/60,0,.4)
    if not o.get('nos'):   # 발밑에 남은 밝은 바닥 조각
        z=((M<.45)&(dc<15)&(y>.62)&(dl<45)).astype(np.float32);z=cv2.GaussianBlur(z,(0,0),1.2)*(1-(shd if shd is not None else 0));a=a*(1-z)
    Bb=np.clip(cv2.cvtColor(B.astype(np.float32),cv2.COLOR_Lab2BGR),0,1)*255;A=a[...,None]
    C=np.clip((I-(1-A)*Bb)/np.maximum(A,.2),0,255);C=C if shd is None else C*(1-shd[...,None]);R=np.dstack([C,a*255]).astype(np.uint8)
    ys,xs=np.where(a>.12);R=R[ys.min():ys.max()+1,xs.min():xs.max()+1]
    f=R.astype(np.float32);f[...,:3]*=f[...,3:]/255;s=min(1,sz/max(R.shape[:2]));f=cv2.resize(f,None,fx=s,fy=s,interpolation=cv2.INTER_AREA);al=f[...,3:];f[...,:3]=np.where(al>1,f[...,:3]*255/np.maximum(al,1),0)
    Image.fromarray(cv2.cvtColor(np.clip(f,0,255).astype(np.uint8),cv2.COLOR_BGRA2RGBA)).save(out,quality=q,method=6)
    return os.path.getsize(out)
def sheet(ns,out,S=430,col=6,bg='#0e6b3a'):
    from PIL import ImageDraw,ImageFont
    ft=ImageFont.load_default(28);R=Image.new('RGB',(col*S,-(-len(ns)//col)*S),bg);d=ImageDraw.Draw(R)
    for i,n in enumerate(ns):
        im=Image.open(f'n/d{n:02d}.webp').convert('RGBA');im.thumbnail((S-6,S-6),Image.LANCZOS);p=(i%col*S+3,i//col*S+3);R.paste(im,p,im);d.text((p[0],p[1]),str(n),font=ft,fill='yellow')
    R.save(out)
if __name__=='__main__':
    os.makedirs('n',exist_ok=True);ns=list(map(int,sys.argv[1].split(',')));t=0
    for n in ns:t+=cut(n,f'n/d{n:02d}.webp')
    print(len(ns),t//1024,'KB');sheet(ns,sys.argv[2])
