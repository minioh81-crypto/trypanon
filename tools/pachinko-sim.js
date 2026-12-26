// 일본 파친코 밸런스 계산(v679): 게임 코드의 못·물리(PKN~pkSim)·보상(PKV)을 그대로 뽑아 돌림. node tools/pachinko-sim.js [판수] [power]
const fs=require('fs'),s=fs.readFileSync(__dirname+'/../src/trypanon.html','utf8'),i=s.indexOf('/* PKN 시작 */'),j=s.indexOf('const pkI={}',i);
const {PKS,pkV0,pkSim,PKV}=new Function(s.slice(i,j)+';return {PKS,pkV0,pkSim,PKV};')();
const drop=(p,open)=>{const b={x:PKS[0],y:PKS[1],vx:pkV0(p)*(1+(Math.random()-.5)*.05),vy:0};let n=0;while(!b.in&&n<3600){pkSim(b,1/240,open);n++;}return b.in||'out';};
const N=+process.argv[2]||300;
if(process.argv[3]==='power'){for(let p=.15;p<1.01;p+=.05){const C={},O={};for(let k=0;k<N;k++){const a=drop(p,0),b=drop(p,1);C[a]=(C[a]||0)+1;O[b]=(O[b]||0)+1;}const f=x=>(x||0)/N*100|0;console.log(p.toFixed(2),'가운데',f(C.start),'재료',f(C.mat),'돈',f(C.money),'· 문 열림:',f(O.gate));}process.exit();}
// 솜씨: 노리는 세기와 오차
const SK={'아무렇게나':()=>.15+Math.random()*.85,'보통':()=>.8+(Math.random()+Math.random()-1)*.3,'잘함':()=>.8+(Math.random()+Math.random()-1)*.09,'돈만':()=>.25+(Math.random()-.5)*.1};
const clamp=p=>Math.max(.15,Math.min(1,p<=1?p:2-p));
function round(balls,sk){let m=0,r=0,q=0,jk=0,n=balls;const pay=()=>{const x=Math.random();if(x<PKV.pj){jk++;m+=PKV.jm;r+=PKV.jr*4;let g=0,fb=PKV.fb,t=0;while(g<PKV.fn&&t<13&&fb+n>0){t++;fb>0?fb--:n--;const k=drop(clamp(sk()),1);if(k==='gate'){g++;m+=PKV.fm;}else hit(k);}n+=fb;}else if(x<PKV.pj+PKV.pt)m+=PKV.tm;};
 const hit=k=>{if(k==='mat')r+=PKV.mat;else if(k==='money')m+=PKV.money;else if(k==='start')q++;};while(n>0){n--;hit(drop(clamp(sk()),0));while(q){q--;pay();}}return [m,r,jk];}
console.log('옛 기계(구슬마다 재료 49%·돈 24%·대박 5.7%): 무료 3구 = 돈 6.6U · 재료 3.5 · 대박 16% / 유료 10구 = 돈 22U · 재료 11.7 (값 8U)');
for(const k in SK){let o=k+':';for(const b of[PKV.free,PKV.buy]){let a=[0,0,0],w=0;for(let i=0;i<N;i++){const x=round(b,SK[k]);x.forEach((v,j)=>a[j]+=v/N);w+=x[2]>0;}o+=` ${b}구 = 돈 ${a[0].toFixed(1)}U · 재료 ${a[1].toFixed(1)} · 대박 ${(w/N*100).toFixed(0)}% |`;}console.log(o);}
