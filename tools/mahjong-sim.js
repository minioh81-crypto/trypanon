// 중국 사천성 마작 보상 계산(v681): 게임 코드의 패 깔기·길 찾기·보상(MJV)을 그대로 뽑아 솜씨별로 둠. node tools/mahjong-sim.js [판수]
const fs=require('fs'),s=fs.readFileSync(__dirname+'/../src/trypanon.html','utf8');
const fn=n=>{const i=s.indexOf('function '+n+'(');let d=0,j=s.indexOf('{',i);for(let k=j;;k++){if(s[k]==='{')d++;else if(s[k]==='}'&&!--d)return s.slice(i,k+1);}};
const MJV=eval('('+/MJV=(\{[^}]*\})/.exec(s)[1]+')'),MJK=eval(/const MJK=(\[[^\]]*\])/.exec(s)[1]),MJC=6,MJR=6,MJT=60;
const G=new Function('MJC','MJR','MJT','MJK','let mj=null;'+fn('mjPath')+fn('mjPairs')+fn('mjDeal')+';return {mjPairs,mjDeal};')(MJC,MJR,MJT,MJK);
const N=+process.argv[2]||1500;
for(const [k,mean] of [['느림(짝마다 4초)',4],['보통(2.8초)',2.8],['잘함(1.9초)',1.9],['달인(1.3초)',1.3]]){let M=0,R=0,C=0,P=0;for(let g=0;g<N;g++){let T=G.mjDeal(),left=MJT,p=0,m=0,r=0,cb=0,lt=0;
  while(p<18){let L=G.mjPairs(T);if(!L.length){const id=T.map((x,i)=>x?i:-1).filter(i=>i>=0),ks=id.map(i=>T[i]);for(let t=0;t<60;t++){ks.sort(()=>Math.random()-.5);id.forEach((i,j)=>T[i]=ks[j]);if((L=G.mjPairs(T)).length)break;}if(!L.length)break;}
    let t=mean*(.5+Math.random())*(L.length<3?1.5:1);while(t>0){const d=Math.min(t,.1);left-=d*(left<=20?1.6:1);t-=d;}if(left<=0)break;const [a,b]=L[(Math.random()*L.length)|0],x=T[a];T[a]=T[b]=null;p++;cb=lt&&lt-left<4?cb+1:0;lt=left;
    let v=MJV.pair*(1+cb*.3);if(x==='dz')v=MJV.dz;else if(x==='df')r+=MJV.df;else if(x==='fm'){left=Math.min(MJT,left+8);lt=left;}m+=v;}
  if(p>=18){C++;m+=MJV.clr+left*MJV.sec;r+=MJV.cm*4;}M+=m/N;R+=r/N;P+=p/N;}console.log(`${k}: 돈 ${M.toFixed(1)}U · 재료 ${R.toFixed(1)} · 다 비움 ${(C/N*100).toFixed(0)}% · ${P.toFixed(1)}쌍`);}
