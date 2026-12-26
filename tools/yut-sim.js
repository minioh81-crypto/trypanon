// 한국 윷놀이 밸런스 계산(v680): 게임 코드의 규칙(YT 시작~끝)을 그대로 뽑아 자동으로 둠. node tools/yut-sim.js [판수]
const fs=require('fs'),s=fs.readFileSync(__dirname+'/../src/trypanon.html','utf8'),i=s.indexOf('/* YT 시작 */'),j=s.indexOf('/* YT 끝 */',i);
const {YTV,ytOpts,ytRoll,ytDeal,ytBig}=new Function(s.slice(i,j)+';return {YTV,ytOpts,ytRoll,ytDeal,ytBig};')();
const N=+process.argv[2]||20000,SK={'아무렇게나':[()=>Math.abs(Math.sin(Math.random()*6.283)),0],'보통':[()=>Math.min(1,Math.abs((Math.random()+Math.random()-1)*.8)),1],'잘함':[()=>Math.abs((Math.random()+Math.random()-1)*.3),1]};
function game(acc,smart){const G=ytDeal(),H=[{n:-1,r:'o'},{n:-1,r:'o'}],D=[8,14];let left=YTV.n,m=0,r=0,di=0,lap=0,cat=0,th=0,lost=0;
  const pick=(n,k)=>{const g=G[n];if(!g)return;G[n]=null;if(g.k==='m')m+=YTV.sm*k;else if(g.k==='r')r+=YTV.sr*2.4*k;else if(g.k==='coin')m+=YTV.k5*k;else if(g.k==='gold')m+=YTV.k15*k;else if(g.k==='crown')r+=YTV.k10*4*k;else{const q=Math.random();if(q<.4)left+=2;else if(q<.75)m+=YTV.bag*k;else r+=YTV.k10*4.8*k;}};
  while(left>0){left--;th++;const k=ytRoll(acc());let again=k>=4;if(again)left++;if(k){const O=ytOpts(H,k);let o=O[(Math.random()*O.length)|0];if(smart){const v=q=>{const e=q.p[q.p.length-1];return (D.includes(e)?6:0)+(e==='F'?5:0)+(ytBig(e)&&G[e]?4:0)+q.p.filter(n=>G[n]&&!ytBig(n)).length*.6+q.h.length*.3+(e==='F'?0:e>=20?1:0);};o=O.sort((a,b)=>v(b)-v(a))[0];}
      const e=o.p[o.p.length-1],w=o.h.length;for(const n of o.p)if(n!=='F'&&!ytBig(n))pick(n,w);if(e==='F'){lap+=w;m+=YTV.fin*w;r+=YTV.fr*4*w;for(const i of o.h)H[i]={n:-1,r:'o'};}else{for(const i of o.h)H[i]={n:e,r:e===28?o.r:e===15||e===5||e===10?'o':o.r};if(ytBig(e))pick(e,w);const d=D.indexOf(e);if(d>=0){cat++;m+=YTV.cat*w;left++;again=1;let x;do x=1+((Math.random()*18)|0);while(Math.abs(x-e)<6);D[d]=x;}}}
    if(!again&&left>0){const i=di++%2;let n=D[i],q=1+((Math.random()*3)|0);while(q--)n=n>=19?1:n+1;D[i]=n;for(const h of H)if(h.n===n){h.n=-1;h.r='o';lost++;}}}
  return [m,r,lap,cat,th,lost];}
console.log('비교: 한국 잭팟 머신 무료 1판 = 돈 3.5U · 재료 1.3(기본량 15+레벨/3 배수)');
for(const k in SK){const a=[0,0,0,0,0,0];for(let i=0;i<N;i++)game(...SK[k]).forEach((v,j)=>a[j]+=v/N);console.log(`${k}: 돈 ${a[0].toFixed(1)}U · 재료 ${a[1].toFixed(1)} · 완주 ${a[2].toFixed(2)} · 잡기 ${a[3].toFixed(2)} · 던진 횟수 ${a[4].toFixed(1)} · 잡힘 ${a[5].toFixed(2)}`);}
