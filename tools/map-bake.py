#!/usr/bin/env python3
"""지도 땅·바다 그림 굽기(v655). 게임 안 지역 모양(PROV)을 읽어 산맥 음영이 있는 땅(투명 배경)과 바다를 WebP로 만든다.
사용: python3 tools/map-bake.py [kr jp cn]  →  assets/map/<나라>-land.webp · <나라>-sea.webp
지역 모양·색을 바꿨으면 다시 구울 것. 필요: playwright, opencv-python-headless, numpy"""
import asyncio,sys,re,pathlib,json
import numpy as np,cv2
ROOT=pathlib.Path(__file__).resolve().parents[1];sys.path.insert(0,str(ROOT/'tools'/'tests'))
RIDGE={ # [높이, 폭(지도 칸), 점들(경도·위도)]
'kr':[[1,24,[[128.35,38.45],[128.45,38.1],[128.62,37.75],[128.75,37.45],[128.85,37.15],[129.0,36.7],[129.1,36.2],[129.0,35.7]]],[.95,22,[[128.85,37.15],[128.4,36.9],[128.0,36.7],[127.87,36.4],[127.8,35.9],[127.7,35.45],[127.4,35.25]]],[.7,16,[[128.2,38.35],[127.7,38.05],[127.2,37.8]]],[.5,14,[[127.9,36.5],[127.4,36.4],[127.0,36.6]]],[.6,16,[[127.75,35.85],[127.35,35.6],[127.05,35.2]]],[1.1,9,[[126.45,33.36],[126.6,33.36]]]],
'jp':[[.85,11,[[142.6,44.6],[142.9,43.6],[142.8,42.5]]],[.8,8,[[143.2,43.5],[144.4,43.7]]],[.85,10,[[140.9,40.8],[140.8,39.5],[140.5,38.3],[140.0,37.2],[139.4,36.9]]],[1.15,12,[[137.6,36.8],[137.6,36.0],[138.2,35.4]]],[.9,9,[[139.0,37.0],[138.5,36.4]]],[1.5,4.5,[[138.72,35.37],[138.74,35.35]]],[.85,8,[[136.1,34.5],[135.8,33.9]]],[.7,8,[[134.6,35.2],[133.4,35.1],[132.2,34.7]]],[.85,7,[[134.1,33.9],[132.9,33.7]]],[.85,9,[[131.2,33.1],[131.1,32.4],[130.9,31.7]]],[.7,8,[[136.8,36.3],[136.3,35.6]]]],
'cn':[[1.25,13,[[79,31],[83,29],[88,28.2],[95,29.3]]],[1.1,15,[[76,37],[82,36],[90,36],[97,35.5],[103,34]]],[.95,17,[[82,33],[90,32.5],[96,32]]],[1.0,9,[[76,41],[82,42.5],[88,43.3],[94,43]]],[.9,7,[[95,39.2],[101,38]]],[1.0,10,[[98.5,31],[100,28],[100.5,25.5]]],[.75,7,[[105,33.8],[111,33.8]]],[.65,7,[[113.4,35.8],[114.6,40]]],[.65,9,[[119,43.5],[121.5,47],[122.5,51]]],[.6,8,[[116,26],[118.5,28.2]]],[.6,7,[[110.5,25],[115,25]]],[.6,8,[[127.8,42.2],[129,44.5]]],[.55,7,[[88,47.5],[91,46]]]]}
JS="""st=>{const e=s=>window.__E(s);const PV=e(st==='cn'?'PROV_CN':st==='jp'?'PROV_JP':'PROV');
 const f=st==='kr'?e('(p=>[+PX(p[0]),+PY(p[1])])'):st==='jp'?e('(p=>JPP(p[0],p[1]))'):e('(p=>CNP(p[0],p[1]))');
 const o={p:PV.map(p=>({d:p.d,c:e('softC')(p.col)}))};
 if(st==='kr'){const a=e('[PX(130.87)+EDX,PY(37.5),PX(130.87)]').map(Number);o.ull={d:e('ULLD'),x:a[0],y:a[1],x0:a[2],c:e("softC('#f07a64')")};}
 window.__pt=f;return o;}"""
def polys(d):
    out=[]
    for sub in re.findall(r'M[^M]*',d):
        n=[float(v) for v in re.findall(r'-?\d+(?:\.\d+)?',sub)]
        assert not re.search(r'[a-yCcQqSsTtAaHhVv]',sub.replace('Z','')),sub[:80]
        out.append(np.array(n).reshape(-1,2))
    return out
rs=np.random.RandomState
def grid(shape,x0,y0,q):
    h,w=shape;return (np.arange(w)+.5)/q+x0,(np.arange(h)+.5)/q+y0
def noise(shape,q,cell,seed,oc=1,ridge=False,stretch=1.):
    """cell: 첫 무늬 크기(지도 칸)"""
    h,w=shape;out=np.zeros(shape,np.float32);t=0;m=.5
    for o in range(oc):
        c=cell/(2.05**o);cx=c*stretch;gw,gh=int(w/q/cx)+5,int(h/q/c)+5
        g=rs(seed+o).rand(gh,gw).astype(np.float32)
        X=(np.arange(w,dtype=np.float32)/(q*cx)+1.5);Y=(np.arange(h,dtype=np.float32)/(q*c)+1.5)
        v=cv2.remap(cv2.resize(g,(gw*4,gh*4),interpolation=cv2.INTER_CUBIC),np.broadcast_to(X*4,shape).copy(),np.broadcast_to(Y[:,None]*4,shape).copy(),cv2.INTER_LINEAR)
        if ridge:v=1-np.abs(v*2-1)
        out+=m*v;t+=m;m*=.52
    return np.clip(out/t,0,1)
mix=lambda a,b,t:a+(b-a)*t[...,None]
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(np.clip((x-a)/(b-a),0,1))
def bake(st,D,R):
    box=(-2,-4,324,330) if st=='kr' else (-4,40,328,500) if st=='jp' else (-4,60,328,440)
    pp=[(polys(p['d']),p['c']) for p in D['p']]
    if 'ull' in D:
        u=D['ull'];pp.append(([np.stack([(a[:,0]-u['x0'])*2+u['x'],(a[:,1]-u['y'])*2+u['y']],1) for a in polys(u['d'])],u['c']))
    allp=np.concatenate([a for P,_ in pp for a in P]);lo,hi=allp.min(0)-3,allp.max(0)+3
    x0,y0=np.floor(lo);x1,y1=np.ceil(hi);q=4.4 if st=='kr' else 4.0
    w,h=int((x1-x0)*q),int((y1-y0)*q)
    S=4;idm=np.zeros((h,w),np.uint8);alpha=np.zeros((h,w),np.uint8)
    for i,(P,_) in enumerate(pp):
        pts=[np.round((a-[x0,y0])*q*256-128).astype(np.int32) for a in P]
        cv2.fillPoly(idm,pts,i+1,cv2.LINE_8,8);cv2.fillPoly(alpha,pts,255,cv2.LINE_8,8)
    # 지역 사이 틈 메우기
    clo=cv2.morphologyEx(alpha,cv2.MORPH_CLOSE,np.ones((3,3),np.uint8))
    _,lab=cv2.distanceTransformWithLabels((idm==0).astype(np.uint8),cv2.DIST_L2,5,labelType=cv2.DIST_LABEL_PIXEL)
    ids=np.zeros(lab.max()+1,np.uint8);ids[lab[idm>0]]=idm[idm>0];full=ids[lab]
    land=clo>0
    A=cv2.GaussianBlur(land.astype(np.float32),(0,0),.75)
    dl=cv2.distanceTransform(land.astype(np.uint8),cv2.DIST_L2,5)/q
    gx,gy=grid((h,w),x0,y0,q);X,Y=np.meshgrid(gx.astype(np.float32),gy.astype(np.float32))
    ridge=np.zeros((h,w),np.float32)
    wx=(noise((h,w),q,22,71,2)-.5)*9;wy=(noise((h,w),q,22,81,2)-.5)*9
    for ht,wd,pl in R:
        d=np.full((h,w),1e9,np.float32)
        for a,b in zip(pl,pl[1:]):
            dx,dy=b[0]-a[0],b[1]-a[1];t=np.clip(((X+wx-a[0])*dx+(Y+wy-a[1])*dy)/(dx*dx+dy*dy+1e-6),0,1)
            d=np.minimum(d,np.hypot(X+wx-a[0]-dx*t,Y+wy-a[1]-dy*t))
        ridge=np.maximum(ridge,ht*np.exp(-(d/wd)**2))
    fine=8.5 if st=='cn' else 10 if st=='jp' else 13
    r=noise((h,w),q,fine,3,5,True);f=noise((h,w),q,20,9,3)
    c=ss(0,5 if st=='jp' else 7,dl)
    H=c*(.05+f*.10+r**2.2*(.13+ridge*.95))
    Hs=cv2.GaussianBlur(H,(0,0),.7)
    k=q*(2.5 if st=='kr' else 2.2)
    sx=cv2.Sobel(Hs,cv2.CV_32F,1,0,ksize=3)/8*k;sy=cv2.Sobel(Hs,cv2.CV_32F,0,1,ksize=3)/8*k
    li=1+np.clip(-( -sx*.8 - sy*1.05)*-1.0,-.5,.5)*1.0
    li=1+np.clip(sx*.8+sy*1.05,-.46,.46)*1.15
    ao=np.clip((Hs-cv2.GaussianBlur(H,(0,0),q*2.2))*1.3,-.16,.12)
    cols=np.zeros((len(pp)+1,3),np.float32)
    for i,(_,cc) in enumerate(pp):cols[i+1]=[int(cc[j:j+2],16) for j in (1,3,5)]
    base=cv2.GaussianBlur(cols[full],(0,0),q*.35)
    n=noise((h,w),q,2.6,31,3)-.5
    hi_=np.clip(H*1.25+n*.22,0,1)
    col=mix(base,base*.52+np.array([58,92,56],np.float32)*.42,np.clip(hi_*1.15,0,.85))
    col=mix(col,np.array([150,134,118],np.float32),ss(.52,.85,H)*.55)
    col=mix(col,np.array([250,251,254],np.float32),ss(.68,.95,H+n*.12)*.92)
    col=col*(li+ao)[...,None]+(n*16)[...,None]
    # 해변·지역 경계
    beach=1-ss(.25,1.25,dl);tiny=ss(.6,2.2,cv2.dilate(dl,np.ones((int(q*3)|1,)*2)))
    col=mix(col,np.array([248,236,200],np.float32),beach*(.35+.5*tiny))
    e=np.zeros((h,w),np.float32)
    for s in (1,2):
        e=np.maximum(e,(full!=np.roll(full,s,1)).astype(np.float32));e=np.maximum(e,(full!=np.roll(full,s,0)).astype(np.float32))
    e=cv2.GaussianBlur(e,(0,0),.9)*land
    col=mix(col,col*.62,np.clip(cv2.GaussianBlur(e,(0,0),2.2)*1.1,0,.5));col=mix(col,np.array([255,252,238],np.float32),np.clip(e*1.15,0,.82))
    rgba=np.dstack([np.clip(col[...,::-1],0,255),A*255]).astype(np.uint8)
    out=ROOT/'assets'/'map';out.mkdir(exist_ok=True)
    cv2.imwrite(str(out/f'{st}-land.webp'),rgba,[cv2.IMWRITE_WEBP_QUALITY,86])
    # 바다: 520x840칸, 얕은 바다 → 깊은 바다, 해저 지형·물결 무늬, 가장자리는 한 색
    Q=2.0;SX,SY,SW,SH=-100,-260,520,840;W2,H2=int(SW*Q),int(SH*Q)
    L=np.zeros((H2,W2),np.uint8);off=np.array([SX,SY])
    for P,_ in pp:cv2.fillPoly(L,[np.round((a-off)*Q*256-128).astype(np.int32) for a in P],255,cv2.LINE_8,8)
    ds=cv2.distanceTransform((L==0).astype(np.uint8),cv2.DIST_L2,5)/Q
    # 작은 섬 하나하나가 등불처럼 보이지 않게: 둘레 땅 넓이에 따라 얕은 바다 폭을 정함
    big=cv2.GaussianBlur((L>0).astype(np.float32),(0,0),Q*16);wid=.35+.65*ss(.0,.14,big)
    m=noise((H2,W2),Q,34,51,4);d=ds*(.55+.95*m)/wid
    C=[np.array(v,np.float32) for v in ([104,214,216],[44,154,206],[20,92,160],[13,64,124])]
    s=mix(mix(np.broadcast_to(C[0],(H2,W2,3)),C[1],ss(0,9,d)),C[2],ss(7,40,d));s=mix(s,C[3],ss(36,130,ds))
    b=noise((H2,W2),Q,40,61,5,True);bx=cv2.Sobel(b,cv2.CV_32F,1,0,ksize=3)/8+cv2.Sobel(b,cv2.CV_32F,0,1,ksize=3)/8
    wv=noise((H2,W2),Q,1.7,91,2,False,3.4)-.5;wb=noise((H2,W2),Q,7,95,2,False,2.4)-.5
    s=s*(1+np.clip(bx*3.4,-.16,.16)+wv*.10+wb*.07)[...,None]
    sh=cv2.GaussianBlur(np.roll((L>0).astype(np.float32),(int(3.2*Q),int(1.6*Q)),(0,1)),(0,0),Q*1.5);s=s*(1-.34*sh)[...,None]
    s=mix(s,np.array([240,252,255],np.float32),(1-ss(.0,1.15,ds))*.8*wid)
    yy,xx=np.mgrid[0:H2,0:W2];ed=np.minimum(np.minimum(xx,W2-1-xx),np.minimum(yy,H2-1-yy))/Q
    s=mix(s,C[3],1-ss(0,34,ed.astype(np.float32)))
    cv2.imwrite(str(out/f'{st}-sea.webp'),np.clip(s[...,::-1],0,255).astype(np.uint8),[cv2.IMWRITE_WEBP_QUALITY,80])
    print(st,'land',[float(x0),float(y0),float((w)/q),float(h/q)],(w,h),[ (out/f'{st}-{k}.webp').stat().st_size//1024 for k in ('land','sea')],'KB')
async def main():
    from playwright.async_api import async_playwright
    import _common
    async with async_playwright() as p:
        b=await p.chromium.launch(args=_common.GL)
        for st in (sys.argv[1:] or ['kr','jp','cn']):
            pg=await b.new_page(viewport={'width':390,'height':844});await _common.prep(pg)
            await pg.add_init_script(f"localStorage.setItem('tp-jptest','1');localStorage.setItem('tp-cntest','1');localStorage.setItem('tp-stage','{st}')")
            await pg.goto(_common.page("window.__E=s=>eval(s);",'bake.html'));await pg.wait_for_timeout(1500)
            D=await pg.evaluate(JS,st);R=[]
            for ht,wd,pl in RIDGE[st]:R.append((ht,wd,await pg.evaluate("a=>a.map(p=>window.__pt(p).map(Number))",pl)))
            bake(st,D,R);await pg.close()
        await b.close()
asyncio.run(main())
