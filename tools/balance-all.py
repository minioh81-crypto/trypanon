"""v568 전체 진행 시간 시뮬레이터(게임 함수 그대로): 한국 보통·하드(1부→2부), 일본, 중국.
켜 두기만(톡톡·영웅 이벤트·부스터 없음) · 투자 라운드는 조건 되면 받음(IR=0이면 안 받음) · 남는 돈으로 숙련(드릴 Lv)부터 올림 · 원정은 열린 곳 중 가장 높은 곳.
보유 효과: none = 새로 시작 / all = 화석·유물·투자자·특수 영웅·장비·엔딩·칭호·랜드마크 모두 보유(내 땅·옷장·주인공 Lv은 제외).
사용: python3 tools/balance-all.py kr normal none   (나라 kr/jp/cn, 모드 normal/hard, 보유 none/all)"""
import asyncio,sys,json,os
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'tests'))
from playwright.async_api import async_playwright
from _common import page,prep,GL
JS=r"""window.__SIM=(o)=>{const dt=o.dt||60;if(o.set){const mk=isJP?'jp':S.mode;Object.assign(MODES[mk],JSON.parse(JSON.stringify(o.set)));}S.ex={active:null,dig:{}};S.unl=REG.filter(r=>r.un<=0).map(r=>r.id);S.res={};
  S.fos={};S.relic={};S.inv={};S.leg=[];S.own=[];S.ends=[];S.lm={};S.dz=null;S.part=1;S.depth=0;S.dl=1;S.money=0;S.done=false;S.endDone=false;S.parts={};PARTS.forEach(p=>S.parts[p.id]=0);
  if(o.all){FOSSILS.forEach(f=>S.fos[f.id]=[0,1,2,3,4]);RELICS.forEach(r=>S.relic[r.id]=GR.length-1);INV.forEach(v=>S.inv[v.id]=1);
    S.own=o.own.slice();S.leg=o.own.slice();S.ends=Object.keys(ENDS);LANDMARKS.forEach(l=>S.lm[l.id]=[0,1,2,3,4]);}
  applyMode();const k0={bore:boreDps(),exp:(()=>{const r=REG.find(r=>isUnl(r));return r?expDps(r.id):0;})()};
  let t=0,marks=[],lastL=-1,p1=null,irN=0;S.ir={};const upTo=lv=>{PARTS.forEach(p=>{while(S.parts[p.id]<lv)S.parts[p.id]++;});};
  const partCost=lv=>PARTS.reduce((a,p)=>{let c=0;for(let k=S.parts[p.id];k<lv;k++)c+=MONC[k]||0;return a+c;},0);
  const swap=()=>{p1={h:+(t/3600).toFixed(1),dl:S.dl};if(!o.p2)return false;S.depth=CORE;S.part=2;S.done=false;S.endDone=false;applyMode();lastL=-1;return true;};
  while(t<o.maxH*3600){boreAdvance(boreDps()*dt,false);if(!o.noExp){const rs=REG.filter(r=>isUnl(r));const r=rs.sort((a,b)=>b.un-a.un)[0];if(r){S.ex.active=r.id;exDamage(r,expDps(r.id)*dt,false);}}t+=dt;
    for(let g=0;g<5;g++){const nx=S.dl+1;if(nx>DLOPEN)break;const lv=dlPartReq(nx),c=dlCost(nx)+partCost(lv);if(S.money<c)break;S.money-=c;upTo(lv);S.dl=nx;}
    if(o.ir){for(const d of IRND){let g=0;while(g++<3&&irReady(d)){S.money+=irAmt(d);S.ir[d.id]=(S.ir[d.id]||0)+1;irN++;}}}/* v576 투자 라운드도 받음(기본) */
    if(S.part!==2&&(S.done||S.depth>=CORE)){if(!swap())break;continue;}
    if(S.part===2&&S.done)break;
    const li=LAY.indexOf(layerAt(Math.min(S.depth,GOAL()-1)));if(li!==lastL){lastL=li;marks.push([S.part,li,+(t/3600).toFixed(1),S.dl]);}}
  const mk=isJP?'jp':S.mode,MM=MODES[mk];
  return {irN,ir:S.ir,req:[...MM.LREQ,...MM.LREQ2],cur:{Hm:MM.Hm,Hm2:MM.Hm2,vmul:MM.vmul,vmul2:MM.vmul2},nL:LAY.length,h:+(t/3600).toFixed(1),p1,dl:S.dl,done:S.done,depth:Math.round(S.depth),goal:GOAL(),marks,k0,mult:null};};

window.__HELL=(o)=>{const H=hlLoad();Object.assign(H,{intro:1,done:0,got:[],sl:{},sc:{},found:[],depth:0,boss:null,gAt:0,gBroke:0,gHp:0,taps:0,rushEnd:0,ember:0});try{HL_SUMC={};}catch(_){}
  if(o.all){FOSSILS.forEach(f=>S.fos[f.id]=[0,1,2,3,4]);RELICS.forEach(r=>S.relic[r.id]=GR.length-1);INV.forEach(v=>S.inv[v.id]=1);S.own=o.own.slice();S.leg=o.own.slice();S.ends=Object.keys(ENDS);LANDMARKS.forEach(l=>S.lm[l.id]=[0,1,2,3,4]);}
  if(o.dl){S.dl=o.dl;PARTS.forEach(p=>S.parts[p.id]=dlPartReq(o.dl));}
  if(o.hlv){careerProf().xp=CAREER_LEVELS[o.hlv-1]||0;}
  const tps=o.tps||0,ses=[];let T=1e12;
  while(H.got.length<72&&ses.length<o.maxS){const k0=H.got.length;H.inn=1;H.left=HL_SESSION;H.end=0;H.lt=0;H.rushEnd=0;H.taps=0;let now=T;H.end=now+HL_SESSION*1000;H.lt=now;let tacc=0;
    while(H.inn&&now<H.end&&H.got.length<72){now+=250;hlAdvance(H,now,true);try{HL_SUMC={};}catch(_){}tacc+=tps*.25;
      while(tacc>=1){tacc-=1;const at=now,b=hlAtBoss(H);if(!(H.rushEnd>at)){H.taps++;if(H.taps>=HL_TAPS){H.taps=0;H.rushEnd=at+HL_RUSH;}}const mul=H.rushEnd>at?2:1;
        if(b){const p=hlPattern(b.n),per=p==='dash'?4.2:p==='king'?5.6:5,cyc=Math.floor(b.elapsed/per),strong=hlPhase(b)==='weak'&&b.strike!==cyc;if(strong)b.strike=cyc;hlBossDamage(H,b,(strong?14:.48)*mul,[]);}
        else if(hlGateUp(H))hlGateHit(H,1.2*mul);else{H.depth=Math.min(hlNextFloor(),H.depth+hlSpeed()*.6*mul);hlAtBoss(H);}
        if(!hlNext())break;}
      if(!hlNext())break;}
    ses.push(H.got.length-k0);T+=3600e3;}
  const at=n=>{let c=0;for(let i=0;i<ses.length;i++){c+=ses[i];if(c>=n)return i+1;}return null;};
  return {sessions:ses.length,got:H.got.length,b5:at(5),b10:at(10),b18:at(18),b36:at(36),b54:at(54),b72:at(72),hb:+hlBonus().toFixed(2),eff:+hlEff().toFixed(2)};};
window.__MULT=(o)=>{S.fos={};S.relic={};S.inv={};S.leg=[];S.own=[];S.ends=[];S.lm={};applyMode();const r=REG.find(r=>isUnl(r));const a=[boreDps(),expDps(r.id),incomePerSec()];
  FOSSILS.forEach(f=>S.fos[f.id]=[0,1,2,3,4]);RELICS.forEach(r=>S.relic[r.id]=GR.length-1);INV.forEach(v=>S.inv[v.id]=1);S.own=o.own.slice();S.leg=o.own.slice();S.ends=Object.keys(ENDS);LANDMARKS.forEach(l=>S.lm[l.id]=[0,1,2,3,4]);
  const b=[boreDps(),expDps(r.id),incomePerSec()];return a.map((x,i)=>+(b[i]/x).toFixed(2));};"""
OWN=['horse:silla','ship:tekko','ship:turtle']+['sex:'+h+s for h in ['yi','kim','jys','kuki','oda','ino','qin','zhuge','zheng','zhh'] for s in ['','2','3']]+['sex:guanyu','sex:liubei','sex:lubu','sex:zhangfei','sex:zhaoyun']+['sword:'+w for w in 'azuchi bao bronze chitu compass didong fan glaive greatwall halberd honcheon katana kim nu sgsword shoko snake spear teppo yi'.split()]
async def run(stage,mode,simo):
  url=page('window.__K={};'+JS,'balall.html')
  async with async_playwright() as p:
    b=await p.chromium.launch(args=GL);pg=await b.new_page()
    await prep(pg);setup={'money':0,'depth':1,'dl':1,'story':True,'leg':[],'mode':mode}
    await pg.add_init_script("localStorage.setItem('tp-stage','%s');localStorage.setItem('%s',JSON.stringify(%s));"%(stage,{'kr':'trypanon-save-v1'}.get(stage,'trypanon-save-'+stage),json.dumps(setup)))
    await pg.goto(url);await pg.wait_for_timeout(1200)
    simo['own']=OWN
    if simo.get('hell'):r=await pg.evaluate("o=>window.__HELL(o)",simo);await b.close();return r
    m=await pg.evaluate("o=>window.__MULT(o)",simo)
    r=await pg.evaluate("o=>window.__SIM(o)",simo);r['mult']=m;await b.close();return r
if __name__=='__main__':
  st,md,al=(sys.argv[1:]+['kr','normal','none'])[:3]
  simo={'maxH':float(os.environ.get('MAXH',6000)),'dt':float(os.environ.get('DT',60)),'all':al=='all','p2':True,'hell':os.environ.get('HELL')=='1','tps':float(os.environ.get('TPS',3)),'maxS':int(os.environ.get('MAXS',1500)),'dl':int(os.environ.get('DL',0)),'hlv':int(os.environ.get('HLV',0)),'set':json.loads(os.environ.get('SET','null')),'ir':os.environ.get('IR','1')=='1'}
  print(json.dumps(asyncio.run(run(st,md,simo)),ensure_ascii=False))
