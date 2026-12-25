"""v671 무한의 땅 난이도 시뮬레이터(게임 함수 그대로, 시계만 가짜로 빨리 돌림).
하루 = 켜 둔 시간 h(네 번으로 나눔) + 나머지는 꺼 둠(오프라인 8시간까지). 켜 두는 동안 톡톡·폭주·행운 카드·보물·오늘의 목표·원정·강화·교환소·드론·스킨까지 함.
사용: python3 tools/balance-inf.py light|mid|heavy [층마다(.07) 제곱항(.0002) 암반층배수(2.5)]   → 날짜별 도달 층"""
import asyncio,sys,json,os
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'tests'))
from playwright.async_api import async_playwright
from _common import page,prep,GL
# h 하루 켜 둔 시간, tap 켜 둔 동안 톡톡 하는 비율(초당 4번), card 카드 쓰는 비율, tre 보물 줍는 비율
P={'light':dict(h=.5,tap=.15,card=.7,tre=.3),'mid':dict(h=2,tap=.25,card=.8,tre=.5),'heavy':dict(h=5,tap=.35,card=.95,tre=.8)}
JS=r"""window.__INF=(P,days,marks)=>{let T=Date.now();const D0=Date.now;Date.now=()=>T;const seed0=Math.random;let sd=12345;Math.random=()=>{sd=(sd*1664525+1013904223)%4294967296;return sd/4294967296;};
 SI=infFresh();infUs();SI.cdT=T;SI.trT=T;infOD.u=0;infOD.g=0;infMsg=()=>{};
 const out=[];let odT=0;
 const buyMats=c=>{for(let g=0;g<40;g++){const m=c.mats.find(m=>(SI.res[m.k]||0)<m.n);if(!m)return true;const pk=INF_X_PACKS.slice().reverse().find(x=>x[0]<=Math.max(50,m.n-(SI.res[m.k]||0)))||INF_X_PACKS[0],pr=infTradePrice(infXP(m.k),pk);if(SI.money-pr<c.money||!infTradeRows().some(z=>z.k===m.k))return false;SI.money-=pr;SI.res[m.k]=(SI.res[m.k]||0)+pk[0];}return false;};
 const shop=()=>{for(let g=0;g<30;g++){let did=0;
   for(const d of INF_DR)if(!infDrHas(d.k)&&SI.money>d.p*1.2){SI.money-=d.p;SI.dr=SI.dr||{};SI.dr[d.k]=1;did=1;}
   const L=INF_PART.map(p=>({p,c:infCost(p,SI.p[p.k])})).sort((a,b)=>a.c.money-b.c.money);
   for(const {p,c} of L){if(SI.money<c.money)continue;if(infCanPay(c)||(buyMats(c)&&infCanPay(c))){SI.money-=c.money;for(const m of c.mats)SI.res[m.k]-=m.n;SI.p[p.k]++;infDgHit('up');did=1;break;}}
   for(const d of INF_DL){if(!d.own())continue;const lv=infDL(d.k),c=infDlCost(d,lv);if(c.money<SI.money*.25&&infCanPay(c)){SI.money-=c.money;for(const m of c.mats)SI.res[m.k]-=m.n;SI.dl=SI.dl||{};SI.dl[d.k]=lv+1;did=1;}}
   for(const r of INF_REG){if(!infUn(r))continue;const c=infRCost(r.id),k=INF_MAT[r.m].k;if(c.money<SI.money*.15&&(SI.res[k]||0)>c.n*3){SI.money-=c.money;SI.res[k]-=c.n;SI.r[r.id]=(SI.r[r.id]||0)+1;did=1;}}
   if(!did)break;}
  infUs();for(const x of INF_SK){if(!infSkHas(x.k)&&SI.us>=INF_SKN){SI.us-=INF_SKN;SI.sk=(SI.sk||[]).concat(x.k);}}
  for(const x of INF_SK)if(infSkHas(x.k)&&INF_SK.every(y=>infSkHas(y.k))){const l=infSenL(x.k);if(l<INF_SEN_MAX&&SI.us>=INF_SEN_C[l]){SI.us-=INF_SEN_C[l];if(Math.random()<INF_SEN_P[l])SI.sen[x.k]=l+1;}}};
 const exp=m=>{for(const id of Object.keys(SI.ex)){const x=SI.ex[id];if(T-x.s>=x.m*60000)infCollect(id,1);}
   while(infBusy()<infSlots()){const need={};INF_PART.forEach(p=>infCost(p,SI.p[p.k]).mats.forEach(q=>{const d=q.n-(SI.res[q.k]||0);if(d>0)need[q.k]=(need[q.k]||0)+d;}));const r=INF_REG.filter(r=>infUn(r)&&!SI.ex[r.id]).sort((a,b)=>(need[INF_MAT[b.m].k]||0)-(need[INF_MAT[a.m].k]||0)||b.m-a.m)[0];if(!r)break;SI.ex[r.id]={s:T,m};}};
 for(let d=1;d<=days;d++){for(let s=0;s<4;s++){const on=P.h*3600/4,off=6*3600-on;
   {const o=Math.min(INF_OFF,off);T+=off*1000;SI.bu=0;infOD.u=0;infRun(o);infCdTick();exp(5);shop();}
   let tk=0;for(let t=0;t<on;t+=5){T+=5000;infRun(5);infCdTick();
     if(Math.random()<P.tap){const f=infF(SI.depth);infRun(20*(infGate(f)?1.5:.6));if(!infOD()){infOD.g=(infOD.g||0)+40;if(infOD.g>=100){infOD.g=0;infOD.u=T+10000;infDgHit('od');}}}
     if((tk++)%8===0&&Math.random()<.7&&(infDrOn('mine')||Math.random()<P.tre)){SI.tr=1;const f=infF(SI.depth),m=Math.round(infV(f)*infG(f)*90),un=INF_REG.filter(infUn),r=un[Math.floor(Math.random()*un.length)],k=INF_MAT[r.m].k;SI.money+=m;SI.res[k]=(SI.res[k]||0)+Math.ceil(infRate(r.id)*8);infShard(.03);infDgHit('tr');SI.tr=null;}
     if(tk%12===0){if(SI.cd>0&&Math.random()<P.card){const cp=infCdDraw(),pr=['jump','fast','mat','gold','exp','luck','shard'],k=pr.find(x=>cp.includes(x));SI.cd--;INF_CD.find(c=>c.k===k).f();infDgHit('cd');}exp(P.h>1?30:5);shop();
       const g=infDg();for(const x of INF_DG)if(!g.g[x.k]&&(g.c[x.k]||0)>=x.t){g.g[x.k]=1;SI.money+=infMin(10);infMats(1,10);}if(!g.all&&INF_DG.every(x=>g.g[x.k])){g.all=1;infCdAdd(1,1);infShard(1,infLuck());}}}
   exp(480);shop();infFx.length=0;}
  if(marks.includes(d))out.push([d,infF(SI.best)+1,infMk()]);}
 const f=infF(SI.depth);Date.now=D0;Math.random=seed0;return {out,p:SI.p,dl:SI.dl,sk:(SI.sk||[]).length,us:SI.us,next:+(INF_FH/infV(f)/60).toFixed(1)};};"""
async def main():
  a=sys.argv[1:] or ['mid'];url=page(JS,'balinf.html')
  if len(a)>1:
    import pathlib
    f=pathlib.Path(url.replace('file://',''));h=f.read_text();q=(a[1:]+['.07','.0002','2.5'][len(a)-1:])
    b="const infK=f=>f<=10?.03*f:.3+.07*(f-10)+.0002*(f-10)*(f-10)";assert b in h;h=h.replace(b,f"const infK=f=>f<=10?.03*f:.3+{q[0]}*(f-10)+{q[1]}*(f-10)*(f-10)")
    b="(f<10?2:2.5)/Math.pow";assert b in h;h=h.replace(b,f"(f<10?2:{q[2]})/Math.pow");f.write_text(h)
  async with async_playwright() as p:
    b=await p.chromium.launch(args=GL);pg=await b.new_page();await prep(pg);pg.on('pageerror',lambda e:print('오류',str(e)[:200]))
    await pg.add_init_script("localStorage.setItem('trypanon-save-v1',JSON.stringify({money:0,depth:1,dl:1,story:true,mode:'normal'}))")
    await pg.goto(url);await pg.wait_for_timeout(1000)
    D=int(os.environ.get('DAYS',30));r=await pg.evaluate("([P,d,m])=>__INF(P,d,m)",[P[a[0]],D,[1,2,3,5,7,14,21,30,60]])
    print(' '.join(a),'|',' · '.join(f'{d}일 B{f}(Mk{m})' for d,f,m in r['out']),'|',{k:r[k] for k in('p','dl','sk','us','next')});await b.close()
if __name__=='__main__':asyncio.run(main())
