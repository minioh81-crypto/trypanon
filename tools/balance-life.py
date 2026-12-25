"""v669 「이것저것 하면서 크는 사람」 진행 시간 시뮬레이터(한국 보통 1부 → 2부 → 하드 1부 → 2부 이어서).
balance-all.py(게임 함수 그대로·켜 두기만)에 다른 콘텐츠의 보유 효과가 시간에 따라 쌓이는 것을 더함.
사용: python3 tools/balance-life.py table            … 콘텐츠마다 다 모았을 때 굴착력·수입 배수
      python3 tools/balance-life.py run none|light|mid|heavy|max [hard만: hard]
쌓이는 속도(켜 둔 시간 T 기준, 아래 PACE)는 게임 확률·시뮬레이터(temple-sim, hell-boss-sim)에서 어림한 값. 톡톡·부스터·영웅 출동은 뺌(실제는 조금 더 빠름)."""
import asyncio,sys,json,os
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'tests'))
from playwright.async_api import async_playwright
from _common import page,prep,GL
# 다 모으는 데 걸리는 켜 둔 시간(h): xp/h, 악마/h, 영웅 조각/h, 화석, 유물, 랜드마크, 옷장, 내 땅 연구, 심해 기지, 업적, 무한 스킨
PACE={'light':dict(xp=200,dem=.7,sh=.15,fos=260,rel=300,lm=420,wd=90,est=160,deep=400,ach=300,inf=300),
      'mid':dict(xp=450,dem=2,sh=.4,fos=140,rel=170,lm=240,wd=45,est=80,deep=200,ach=150,inf=150),
      'heavy':dict(xp=900,dem=4,sh=.8,fos=80,rel=90,lm=140,wd=20,est=40,deep=100,ach=70,inf=70),
      'max':dict(xp=1e9,dem=1e9,sh=1e9,fos=1e-6,rel=1e-6,lm=1e-6,wd=1e-6,est=1e-6,deep=1e-6,ach=1e-6,inf=1e-6)}
JS=r"""
window.__CL=()=>{S.fos={};S.relic={};S.inv={};S.ir={};S.leg=[];S.own=[];S.ends=[];S.lm={};S.dz=null;S.hen={};S.estate=S.estate||{lv:{},tech:{}};S.estate.lv={};S.estate.tech={};careerProf().xp=0;const H=hlLoad();H.sl={};H.sc={};H.ct=[];H.ess=0;H.got=[];H.hfU=0;const O=OL||olLoad();O.base=0;O.deep={};O.build=null;O.lv.pave=0;HL_SUMC={};W_COLC=null;HENC.t=0;HENC.bore=HENC.inc=HENC.exp=HENC.mat=null;heroOwn.t=Date.now()+1e12;heroOwn.c=[];window.__ach=0;applyMode();};
window.__RF=()=>{HL_SUMC={};W_COLC=null;HENC.t=0;HENC.bore=HENC.inc=HENC.exp=HENC.mat=null;};
window.__PUT={
 fos:f=>{const a=[];for(const x of FOSSILS)for(let i=0;i<5;i++)a.push([x.id,i]);S.fos={};for(const [k,i] of a.slice(0,Math.floor(a.length*f)))(S.fos[k]=S.fos[k]||[]).push(i);},
 rel:f=>{S.relic={};const n=RELICS.length,k=f*GR.length*n;RELICS.forEach((r,i)=>{const g=Math.floor(k/n)-1+((k%n)>i?1:0);if(g>=0)S.relic[r.id]=Math.min(GR.length-1,g);});},
 lm:f=>{S.lm={};LANDMARKS.slice(0,Math.floor(LANDMARKS.length*f)).forEach(l=>S.lm[l.id]=[0,1,2,3,4]);},
 wd:f=>{for(const k of W_CATS)S.own=S.own.filter(x=>!x.startsWith(k+':'));const L=[];for(const k of W_CATS)for(const o of OPT[k]||[])if(o.p>0)L.push([k+':'+o.v,o.p]);L.sort((a,b)=>a[1]-b[1]);S.own.push(...L.slice(0,Math.floor(L.length*f)).map(x=>x[0]));},
 est:f=>{S.estate.tech={power:Math.floor(15*f),gather:Math.floor(15*f)};S.estate.lv={guards:Math.floor(10*f),ridge:Math.floor(5*f),market:Math.floor(10*f),heritage:Math.floor(5*f),base:Math.floor(10*f),lab:Math.floor(15*f)};},
 deep:f=>{const O=OL;O.base=Math.floor(10*f);O.deep={};for(let i=0;i<O.base;i++)O.deep[i]=Math.max(1,Math.floor(DEEP_CAP[i]*f));O.lv.pave=Math.floor((typeof OL_PAVE_MAX==='number'?OL_PAVE_MAX:5)*f);},
 xp:x=>{careerProf().xp=Math.min(x,CAREER_LEVELS[CAREER_LEVELS.length-1]);const l=careerLevel();try{const c=careerProf();if(l>=(typeof CJ_LV==='number'?CJ_LV:10))c.job=c.job||'bore';}catch(_){}},
 dem:n=>{const H=hlLoad();H.sl={};H.sc={};H.got=[];let k=Math.min(n,72*5);for(let r=0;r<5&&k>0;r++)for(let i=72;i>=1&&k>0;i--,k--){H.sl[i]=r+1;H.sc[i]=['kr'];if(!H.got.includes(i))H.got.push(i);}H.ct=H.got.filter(i=>hlCtKind(i)==='bore').sort((a,b)=>hlTier(b)-hlTier(a)).slice(0,3);},
 sh:n=>{const V=hlHeroes();S.own=S.own.filter(x=>!x.startsWith('sex:'));S.hen={};let k=n;for(let t=0;t<3;t++)for(const v of V){if(k<HL_HF[t])break;k-=HL_HF[t];S.own.push('sex:'+v+(t?t+1:''));}for(const v of V){if(!S.own.includes('sex:'+v))continue;const cap=henCap(v);let l=0;while(l<cap){const p=HEN_P(l),c=HEN_C(l)/Math.max(.2,p);if(k<c)break;k-=c;l++;}S.hen[v]=l;}},
 ach:f=>{window.__ach=Math.round(1000*f);},
 inf:f=>{heroOwn.c=['kr','jp','cn'].slice(0,Math.floor(3*f+1e-9));},
 gear:()=>{S.own.push('horse:silla','ship:turtle','sword:yi','sword:kim');},
 skin:()=>{for(const x of KRSKIN)S.own.push('dsk:'+x.id);},
 item:()=>{for(const o of OPT.item||[])S.own.push('item:'+o.v);},
 ends:()=>{S.ends=Object.keys(ENDS);},inv:()=>{INV.forEach(v=>S.inv[v.id]=1);},ir:()=>{for(const d of IRND)S.ir[d.id]=20;}};
window.__TAB=mode=>{S.mode=mode;S.part=1;S.dl=50;PARTS.forEach(p=>S.parts[p.id]=dlPartReq(50));S.depth=3e6;__CL();const g=()=>{__RF();return [boreDps(),incomePerSec()];};g();const b=g(),R={};
 const L={'주인공 레벨 100':()=>__PUT.xp(CAREER_LEVELS[99]),'투자자 전부':__PUT.inv,'투자 라운드 20회씩':__PUT.ir,'화석 전부':()=>__PUT.fos(1),'유물 전부':()=>__PUT.rel(1),'랜드마크 전부':()=>__PUT.lm(1),'엔딩·칭호 전부':__PUT.ends,'영웅 전부 ★3 +15':()=>__PUT.sh(1e6),'말·배·검':__PUT.gear,'드릴 스킨(본편)':__PUT.skin,'소품':__PUT.item,'옷장 수집':()=>__PUT.wd(1),'지옥 72마리+계약':()=>__PUT.dem(72),'지옥 72마리 5단계':()=>__PUT.dem(360),'내 땅':()=>__PUT.est(1),'심해 기지':()=>__PUT.deep(1),'무한의 땅 스킨 3':()=>__PUT.inf(1),'업적 +5%':()=>__PUT.ach(1)};
 for(const k in L){__CL();L[k]();const a=g();R[k]=[+(a[0]/b[0]).toFixed(3),+(a[1]/b[1]).toFixed(3)];}
 __CL();for(const k of ['주인공 레벨 100','투자자 전부','투자 라운드 20회씩','화석 전부','유물 전부','랜드마크 전부','엔딩·칭호 전부','영웅 전부 ★3 +15','말·배·검','드릴 스킨(본편)','소품','옷장 수집','지옥 72마리 5단계','내 땅','심해 기지','무한의 땅 스킨 3','업적 +5%'])L[k]();const a=g();R['전부 합쳐']=[+(a[0]/b[0]).toFixed(2),+(a[1]/b[1]).toFixed(2)];return R;};
window.__LIFE=(P,o)=>{const K=P;let T=o.T0||0;const T0=T,f=(d)=>Math.min(1,T/d)/* 세 나라 공통(레벨·지옥·심해·업적·무한) */,fl=d=>Math.min(1,(T-T0)/d)/* 나라마다 따로 */,SK=typeof isCN!=='undefined'&&isCN?CNSKIN:isJP?JPSKIN:KRSKIN;
 const keep={sk:0,it:0,gr:0};const life=()=>{if(!K)return;__PUT.xp(K.xp*T);__PUT.dem(Math.floor(K.dem*T));const ex=S.own.filter(x=>/^(dsk|item|horse|ship|sword)/.test(x));__PUT.sh(Math.floor(K.sh*(T-T0)+(T-T0>20?3:0)));S.own=S.own.filter(x=>!/^(dsk|item|horse|ship|sword)/.test(x)).concat([...new Set(ex)]);__PUT.fos(fl(K.fos));__PUT.rel(fl(K.rel));__PUT.lm(fl(K.lm));__PUT.wd(fl(K.wd));__PUT.est(fl(K.est));__PUT.deep(f(K.deep));__PUT.ach(f(K.ach));__PUT.inf(f(K.inf));
  /* 돈으로 사는 것: 가진 돈의 1/30보다 싸지면 삼 */const M=S.money;const buy=(id,p)=>{if(!S.own.includes(id)&&(M>p*30||o.max)){S.own.push(id);S.money=Math.max(0,S.money-p);}};for(const x of SK)buy('dsk:'+x.id,(DSK[x.id]||{}).p||0);for(const q of OPT.item||[])if(q.p>0)buy('item:'+q.v,q.p);const pr=k=>{for(const g of ['sword','horse','ship']){const q=(OPT[g]||[]).find(z=>g+':'+z.v===k);if(q)return q.p;}return 2e6;};for(const k of isJP?['sword','horse','ship'].flatMap(g=>(OPT[g]||[]).filter(z=>z.p>0&&!z.req).map(z=>g+':'+z.v)):['sword:yi','sword:kim','horse:silla','ship:turtle'])if(!(S.leg||[]).includes(k))buy(k,pr(k));
  for(const v of INV){if(!S.inv[v.id]){try{const c=v.cond();if(c[0]>=c[1]){S.inv[v.id]=1;S.money+=Math.round(v.amt*MD().inv);}}catch(_){}}}__RF();};
 const out=[];
 const run=(mode,part)=>{const t0=T;let mk=[],li0=-1,nx=T;const dt=60/3600;while(T-t0<3000){if(T>=nx){life();nx=T+.5;}HENC.t=performance.now();boreAdvance(boreDps()*60,false);
   {const r=REG.filter(r=>isUnl(r)).sort((a,b)=>b.un-a.un)[0];if(r){S.ex.active=r.id;exDamage(r,expDps(r.id)*60,false);}}T+=dt;
   for(let g=0;g<5;g++){const n=S.dl+1;if(n>DLOPEN)break;const lv=dlPartReq(n),c=dlCost(n)+PARTS.reduce((a,p)=>{let q=0;for(let k=S.parts[p.id]||0;k<lv;k++)q+=MONC[k]||0;return a+q;},0);if(S.money<c)break;S.money-=c;PARTS.forEach(p=>{if((S.parts[p.id]||0)<lv)S.parts[p.id]=lv;});S.dl=n;}
   for(const d of IRND){let g=0;while(g++<3&&irReady(d)){S.money+=irAmt(d);S.ir[d.id]=(S.ir[d.id]||0)+1;}}
   const li=LAY.indexOf(layerAt(Math.min(S.depth,GOAL()-1)));if(li!==li0){li0=li;mk.push([li,+(T-t0).toFixed(1),S.dl]);}
   if(part===1?(S.done||S.depth>=CORE):S.done)break;}
  const b1=boreDps();out.push({mode,part,h:+(T-t0).toFixed(1),dl:S.dl,mk,lv:careerLevel(),dem:hlLoad().got.length,power:+(b1/(dpsOf(levels())*dlMul(S.dl)*lvK())).toFixed(2)});};
 __CL();const start=m=>{S.mode=m;S.part=1;S.depth=0;S.dl=1;S.money=0;S.done=false;S.endDone=false;S.parts={};PARTS.forEach(p=>S.parts[p.id]=0);S.inv={};S.ir={};S.unl=REG.filter(r=>r.un<=0).map(r=>r.id);S.ex={active:null,dig:{}};S.res={};applyMode();};
 const half=(m)=>{start(m);run(m,1);S.depth=CORE;S.part=2;S.done=false;S.endDone=false;if(K)S.ends=[...new Set([...(S.ends||[]),m==='hard'?'fire':'p1true'])];applyMode();run(m,2);if(K&&m==='normal')S.ends=[...new Set([...S.ends,'record'])];};
 if(isJP){start('hard');S.part=1;S.leg=K?o.leg:[];applyMode();run('hard',2);}else{if(o.only!=='hard')half('normal');half('hard');}return {T:+T.toFixed(0),out,leg:[...(S.leg||[]),...S.own.filter(x=>/^(sex|sword|horse|ship):/.test(x))]};};
"""
async def main():
  a=sys.argv[1:] or ['table']
  # 업적 점수만 바꿔치기(효과 식은 게임 것 그대로)
  url=page('window.__K={};'+JS,'ballife.html')
  import pathlib,re
  f=pathlib.Path(url.replace('file://',''));h=f.read_text();h=h.replace('const achM=()=>1+Math.min(.05,Math.floor(achPts()/200)*.01);','const achM=()=>1+Math.min(.05,Math.floor((window.__ach!=null?window.__ach:achPts())/200)*.01);');
  # CAP='4,.5,hard' … 보유 효과 합이 ×4를 넘으면 넘는 부분만 제곱근으로(시험용, 게임에는 없음)
  if os.environ.get('CAP'):
    c,e,m=os.environ['CAP'].split(',');h=h.replace('const boreDps=()=>','const boreDps=()=>{const r=boreDpsR();if(%s&&S.mode!=="%s")return r;const b=dpsOf(levels())*dlMul(S.dl)*lvK(),m=r/b;return m>%s?b*%s*Math.pow(m/%s,%s):r;};const boreDpsR=()=>'%(1 if m!='all' else 0,m,c,c,c,e),1)
  if os.environ.get('HARDX'):h=h.replace("careerSeed();","MODES.hard.Hm=MODES.hard.Hm.map(x=>x*%s);MODES.hard.Hm2=MODES.hard.Hm2.map(x=>x*%s);careerSeed();"%((os.environ['HARDX'],)*2),1)
  if os.environ.get('JPX'):h=h.replace('careerSeed();','MODES.jp.Hm=MODES.jp.Hm.map(x=>x*%s);MODES.jp.Hm2=MODES.jp.Hm2.map(x=>x*%s);careerSeed();'%((os.environ['JPX'],)*2),1)
  f.write_text(h)
  async with async_playwright() as p:
    b=await p.chromium.launch(args=GL);T0=0;leg=[]
    # run … jp / cn / world(한국 보통·하드 → 일본 → 중국 이어서)
    word=a[2] if len(a)>2 else '';stages={'world':['kr','jp','cn'],'jp':['jp'],'cn':['cn']}.get(word,['kr'])
    for st in stages:
      cx=await b.new_context();pg=await cx.new_page();await prep(pg)
      await pg.add_init_script("localStorage.setItem('tp-stage','%s');localStorage.setItem('%s',JSON.stringify({money:0,depth:1,dl:1,story:true,leg:[],mode:'%s'}))"%(st,'trypanon-save-v1' if st=='kr' else 'trypanon-save-'+st,'normal' if st=='kr' else 'hard'))
      pg.on('pageerror',lambda e:print('오류',str(e)[:200]))
      await pg.goto(url);await pg.wait_for_timeout(1200)
      if a[0]=='table':
        for m in ('normal','hard'):
          r=await pg.evaluate('m=>__TAB(m)',m);print(m)
          for k,v in r.items():print(f'  {k:18} 굴착 ×{v[0]:<7} 수입 ×{v[1]}')
      else:
        P=PACE.get(a[1]);o={'only':word,'max':a[1]=='max','T0':T0,'leg':leg}
        r=await pg.evaluate('([P,o])=>__LIFE(P,o)',[P,o]);print(st,a[1],'누적',r['T'],'h')
        for x in r['out']:print(f"  {x['mode']} {x['part'] if st=='kr' else '1·2'}부 {x['h']}h · 드릴 Lv.{x['dl']} · 주인공 Lv.{x['lv']} · 악마 {x['dem']} · 보유 배수 ×{x['power']} · 지층",' '.join(f'{m[0]}층 {m[1]}h(Lv.{m[2]})' for m in x['mk'][1:]))
        T0=r['T'];leg=r['leg']
      await cx.close()
    await b.close()
asyncio.run(main())
