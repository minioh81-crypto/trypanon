# 게임 코드(tuRun)를 그대로 돌리는 터널 브레이커 시뮬레이터(v401). 남는 돈으로 부족한 자재 공장 → 커터·추진 잭 순으로 자동 강화.
# 실행: python3 tools/agent/tunnel-sim-game.py  → 현장별 걸린 시간 · 굴진(digH) · 자재 대기(waitH) · 구간별 대기(분)
import asyncio,sys,json,pathlib  # 게임 코드(tuRun) 그대로 돌리는 터널 시뮬: python3 tools/agent/tunnel-sim-game.py → 현장별 굴진/자재 대기 시간
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'tests'))
import _common
from playwright.async_api import async_playwright
from _common import page,prep,GL
if len(sys.argv)>1 and sys.argv[1].endswith('.html'):_common.SRC=pathlib.Path(sys.argv[1])
JS="""(maxT)=>{TU=tuFresh();const out=[];let time=0;const fmap={concrete:['mix','cem','agg'],cement:['cem'],sand:['agg'],gravel:['agg'],rebar:['steel'],hbeam:['steel'],bolt:['boltf'],sheet:['wp'],acc:['wp']};
 for(let i=0;i<TU_T.length&&i<6;i++){TU.cur=TU_T[i].k;const t0=time;let dig=0,wait=0,secW=[];let w0=0;
  while(!TU.done.includes(TU.cur)&&time<maxT){const st=tuRun(10,true);time+=10;if(st==='wait'){wait+=10;w0+=10;}else{dig+=10;if(w0){secW.push(Math.round(w0/60));w0=0;}}
   const n=tuNeed(),lack=Object.keys(n).filter(k=>(TU.m[k]||0)<n[k]);let buy=[];for(const k of lack)buy.push(...fmap[k]);if(!lack.length||st==='dig'&&!buy.length)buy=['cut','jack','pump','conv'];
   if(st==='dig')buy=buy.concat(['cut','jack']);
   for(const b of buy){const isF=b in TU.f;const c=isF?tuFC(b):tuPC(b);if(TU.money>=c){TU.money-=c;if(isF)TU.f[b]=(TU.f[b]||0)+1;else TU.p[b]++;break;}}}
  out.push({k:TU.cur,h:+((time-t0)/3600).toFixed(1),digH:+(dig/3600).toFixed(1),waitH:+(wait/3600).toFixed(1),secWaitMin:secW,f:Object.assign({},TU.f),PL:tuPL()});}
 return out;}"""
async def main():
    url=page("window.__SIM="+JS+";",'tusim.html')
    async with async_playwright() as p:
        b=await p.chromium.launch(args=GL);pg=await b.new_page()
        await prep(pg);await pg.goto(url);await pg.wait_for_timeout(1500)
        r=await pg.evaluate('m=>__SIM(m)',3600*2000)
        for x in r:print(x)
        await b.close()
asyncio.run(main())
