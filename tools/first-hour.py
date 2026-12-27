"""새 이용자의 처음 2시간 시뮬(v699, 게임 함수 그대로 · 1초 단위): act = 상자·출석·미니게임도 챙기는 사람 / smart = 부족한 재료가 나는 원정지로 옮겨 다님.
사건 시각표 · 가장 긴 빈틈 · 10분마다 [분,깊이,드릴,돈,수입/초,굴착력]을 찍음. 사용: python3 tools/first-hour.py [kr jp cn]
결과(v699 한국): 챙기는 사람 드릴 6 = 11분·11 = 29분, 켜 두기 위주 27분·51분, 원정지를 한 곳만 두면 90분 넘게 Lv.5(→ 제작 화면 「다음 할 일」 nxTodo)"""
import asyncio,sys,json,pathlib
ROOT=pathlib.Path(__file__).resolve().parents[1];sys.path[:0]=[str(ROOT/'tools'/'tests'),str(ROOT/'tools'/'agent')]
from playwright.async_api import async_playwright
import _common,deep,stab
stab.hpage=lambda j,n:_common.page(j,'first.html')
JS=r"""((o)=>{S=Object.assign(S,fresh());S.parts={};PARTS.forEach(p=>S.parts[p.id]=0);S.story=true;S.mode='normal';applyMode();S.unl=REG.filter(r=>r.un<=0).map(r=>r.id);
 const ev=[],E=(k,s)=>ev.push([t,k,s]);let ch=0,chm=0,nc=150,t=0,un=S.unl.length,inc=[],bored=0;const ln=()=>LAY.indexOf(layerAt(S.depth));let l0=ln();
 for(;t<o.min*60;t++){boreAdvance(boreDps(),false);
  if(o.act&&t===240){const p=attPay(0);ghGive(p);attS().n=1;E('출석',p.money);}
  if(t>=60&&t%10===0&&t>=(o.act?0:600))for(const d of IRND){let g=0;while(g++<3&&irReady(d)){const m=irAmt(d);S.money+=m;S.ir[d.id]=(S.ir[d.id]||0)+1;E('투자',d.n+m);}}
  if(o.act){nc-=1;if(nc<=0){nc=120+Math.random()*120;if(Math.random()<.7){chest={t:Math.random()<.55?'cash':Math.random()<.45?'coin':Math.random()<.9?'supply':'gold',until:30};openChest();const G=newsGive;S.money+=G.money;for(const[k,n]of G.res)S.res[k]=(S.res[k]||0)+n;newsGive=null;$('#news').hidden=true;ch++;chm+=G.money;}}}
  if(t===150&&o.gift){const m=Math.round(mgUnit()*4);S.money+=m;E('선물',m);}
  if(o.mg&&(t===200||t>200&&(t-200)%3600===0)){const m=mgMU()*4.3;S.money+=Math.round(m);E('미니게임',Math.round(m));for(const r of mgMats())S.res[r]=(S.res[r]||0)+10;}
  if(t>=120){const rs=REG.filter(r=>isUnl(r)).sort((a,b)=>b.un-a.un);let r=rs[rs.length-1];
    if(o.smart){const need={};for(const p of PARTS)if(L(p.id)<MAXLV)for(const[k,v]of Object.entries(costOf(p)))if(k!=='money'&&(S.res[k]||0)<v)need[k]=1;const lo=Math.min(...PARTS.map(p=>L(p.id))),q=[];for(const p of PARTS)if(L(p.id)===lo)for(const k of Object.keys(costOf(p)))if(k!=='money'&&(S.res[k]||0)<costOf(p)[k]){const g=REG.find(r=>r.res===k&&isUnl(r));if(g)q.push(g);}q.sort((a,b)=>a.diff-b.diff);if(q.length)r=q[0];}
    if(r){S.ex.active=r.id;exDamage(r,expDps(r.id),false);}}
  if(t%5===0){const nx=S.dl+1;if(nx<=DLOPEN&&S.money>=dlCost(nx)&&!PARTS.some(p=>L(p.id)<dlPartReq(nx))){S.money-=dlCost(nx);S.dl=nx;E('드릴',nx);}
    for(const p of PARTS){const c=costOf(p);if(L(p.id)<MAXLV&&canPay(c)&&(c.money||0)<=S.money*.7+1){for(const[k,v]of Object.entries(c)){if(k==='money')S.money-=v;else S.res[k]-=v;}S.parts[p.id]=L(p.id)+1;E('부품',p.n+L(p.id));break;}}}
  if(S.unl.length>un){un=S.unl.length;E('지역',un);}if(ln()!==l0){l0=ln();E('지층',LAY[l0].n);}
  if(t%600===0)inc.push([t/60,Math.round(S.depth),S.dl,Math.round(S.money),+incomePerSec().toFixed(2),+boreDps().toFixed(1)]);}
 let g=[],p=0;for(const e of ev){g.push([e[0]-p,p,e[1]+' '+e[2]]);p=e[0];}g.push([t-p,p,'끝']);g.sort((a,b)=>b[0]-a[0]);
 return {ch,chm,ex:S.st.exp,ev:ev.slice(0,60),n:ev.length,gap:g.slice(0,5),inc,res:S.res,cost:PARTS.map(p=>[p.n,L(p.id),JSON.stringify(costOf(p))])};})"""
async def main():
    async with async_playwright() as p:
        b=await p.chromium.launch(args=_common.GL)
        for cc in(sys.argv[1:] or ['kr']):
          for o in({'min':120,'gift':1,'mg':1,'act':1,'smart':1},{'min':120,'gift':1,'mg':0,'act':0,'smart':1}):
            t=deep.T(b);await t.open('f'+str(o['mg']),cc,sv={'money':0,'depth':0,'dl':1,'story':True,'jstory':1,'wardSeen':1,'mode':'normal'})
            r=await t.e(JS+f"({json.dumps(o)})")
            print('=====',cc,o,'사건',r['n'],'상자',r['ch'],r['chm'],'블록',r['ex']);print(' '.join(f"{e[0]//60}:{e[0]%60:02d}{e[1]}{e[2]}" for e in r['ev']));print('긴 빈틈(초,시작,다음)',r['gap']);print(r['inc'])
            if 1:print('부품',[(c[0],c[1]) for c in r['cost']],'')
        await b.close()
asyncio.run(main())
