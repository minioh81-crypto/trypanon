// 한국 윷놀이 밸런스 계산(v691 도깨비와 경주): 게임 코드의 규칙(YT 시작~끝)을 그대로 뽑아 자동으로 둠. node tools/yut-sim.js [판수] [도깨비 막대 .62] [도깨비 솜씨 .8]
const fs=require('fs'),s=fs.readFileSync(process.env.YT||__dirname+'/../src/trypanon.html','utf8'),i=s.indexOf('/* YT 시작 */'),j=s.indexOf('/* YT 끝 */',i);
const {YTV,YTD,YTE,ytOpts,ytRoll,ytRollD,ytBest,ytDeal,ytBig}=new Function(s.slice(i,j)+';return {YTV,YTD,YTE,ytOpts,ytRoll,ytRollD,ytBest,ytDeal,ytBig};')();
const N=+process.argv[2]||20000;if(process.argv[3])YTD.aim=+process.argv[3];if(process.argv[4])YTD.skill=+process.argv[4];
const SK={'아무렇게나':[()=>Math.abs(Math.sin(Math.random()*6.283)),0],'보통':[()=>Math.min(1,Math.abs((Math.random()+Math.random()-1)*.8)),.7],'잘함':[()=>Math.abs((Math.random()+Math.random()-1)*.3),1]};
function game(acc,skill){const G=ytDeal(),P=[0,1].map(()=>[{n:-1,r:'o'},{n:-1,r:'o'}]);let T=YTV.T,m=0,r=0,cat=0,lost=0,who=0,win=2,th=0,used=0;
  const pick=(n,k)=>{const g=G[n];if(!g)return;G[n]=null;if(g.k==='m')m+=YTV.sm*k;else if(g.k==='r')r+=YTV.sr*2.4*k;else if(g.k==='coin')m+=YTV.k5*k;else if(g.k==='gold')m+=YTV.k15*k;else if(g.k==='crown')r+=YTV.k10*4*k;else{const q=Math.random();if(q<.4)T+=YTV.bt;else if(q<.75)m+=YTV.bag*k;else r+=YTV.k10*4.8*k;}};
  while(T>0){const me=P[who],fo=P[1-who],k0=who?ytRollD():ytRoll(acc()),k=k0<0&&!ytOpts(me,-1).length?1:k0;th+=!who;let dt=who?1.6:3.6,again=k>=4;if(k){const o=ytBest(ytOpts(me,k),me,fo,who?null:G,who?YTD.skill:skill),e=o.p[o.p.length-1],w=o.h.length;dt+=.21*o.p.length;
      if(!who)for(const n of o.p)if(n!=='F'&&!ytBig(n))pick(n,w);
      if(e==='F'){for(const i of o.h)me[i]={n:YTE,r:'o'};if(!who){m+=YTV.fin*w;r+=YTV.fr*4*w;}if(me.every(h=>h.n===YTE)){win=who;used+=dt;break;}}
      else{for(const i of o.h)me[i]={n:e,r:e===28?o.r:e===15||e===5||e===10?'o':o.r};if(!who&&ytBig(e))pick(e,w);const c=fo.filter(f=>f.n===e);if(c.length){for(const f of c){f.n=-1;f.r='o';}again=1;if(who)lost++;else{cat++;m+=YTV.cat*c.length;}}}}
    T-=dt;used+=dt;if(!again)who=1-who;}
  if(win===0){m+=YTV.win;r+=YTV.wr*4;}return [m,r,win===0?100:0,win===1?100:0,win===2?100:0,cat,lost,th,used];}
console.log('비교: 한국 잭팟 머신 무료 1판 = 돈 3.5U · 재료 1.1 / v680 윷놀이 보통 = 돈 4.3U · 재료 1.6');
for(const k in SK){const a=Array(9).fill(0);for(let i=0;i<N;i++)game(...SK[k]).forEach((v,j)=>a[j]+=v/N);console.log(`${k}: 이김 ${a[2].toFixed(0)}% · 짐 ${a[3].toFixed(0)}% · 시간 끝 ${a[4].toFixed(0)}% · 돈 ${a[0].toFixed(1)}U · 재료 ${a[1].toFixed(1)} · 잡기 ${a[5].toFixed(1)} · 잡힘 ${a[6].toFixed(1)} · 던진 횟수 ${a[7].toFixed(1)} · ${a[8].toFixed(0)}초`);}
