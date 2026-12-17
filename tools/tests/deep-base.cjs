/* node tools/tests/deep-base.cjs */
const assert=require('node:assert/strict'),src=require('node:fs').readFileSync(__dirname+'/../../src/trypanon.html','utf8');
const part=(a,b)=>src.slice(src.indexOf(a),src.indexOf(b,src.indexOf(a)));
const code=part('const olBaseCost=', 'function deepProducts(')+part('function deepProducts(', '/* ④ 사건');
const run=new Function('assert',`
let OL,isJP=false,S={mode:'normal'};
const OL_PR=['gas','die','nap','asp'].map((k,i)=>({k,y:i===3?1:2})),olRefT=()=>60,olSave=()=>{},olWinOn=()=>false,achCnt=()=>{};
const fresh=base=>({base,oil:1e7,med:1e6,pr:{gas:1e6,die:1e6,nap:1e6,asp:1e6}});
${code}
for(let stage=0;stage<=10;stage++){
 OL=fresh(stage);
 for(let i=0;i<10;i++)assert.equal(deepLv(i),i<stage?1:0);
 for(isJP of [true,false])for(S.mode of ['hard','normal'])assert.equal(olBaseM(),1+.02*stage*(isJP||S.mode==='hard'?.6:1));
 assert.equal(deepBegin(stage+1),false);
}
let o=fresh(0);OL=o;
for(const key of ['oil','med','gas','die','nap','asp']){
 const bag=key in o?o:o.pr,val=bag[key];bag[key]=0;
 const before=JSON.stringify(o);assert.equal(deepBegin(0),false);assert.equal(JSON.stringify(o),before);bag[key]=val;
}
let first=0,extra=0,totals=[];
function build(i){
 const c=deepCost(i),before=JSON.parse(JSON.stringify(OL));
 assert(deepBegin(i));assert.equal(deepBegin(i),false);
 assert.equal(OL.oil,before.oil-c.oil);assert.equal(OL.med,before.med-c.med);
 OL_PR.forEach((x,j)=>assert.equal(OL.pr[x.k],before.pr[x.k]-c.pr[j]));
 OL=JSON.parse(JSON.stringify(OL));
 assert(!deepSettle(OL.build.end-1));assert(deepSettle(OL.build.end));assert(!deepSettle());
 assert.equal(deepLv(i),c.n);
 const cost=c.oil+10*c.pr[3];if(c.n===1)first+=cost;else extra+=cost;
}
for(let i=0;i<10;i++)build(i);
assert.equal(OL.base,10);assert.equal(OL.med,1e6-110);
assert.equal(deepLv(9),1);
build(1);build(1);assert(!deepBegin(1));
for(let i=0;i<10;i++){while(deepLv(i)<DEEP_CAP[i])build(i);assert(!deepBegin(i))}
assert.equal(OL.base,10);assert(Math.abs(olBaseM()-1.238)<1e-9);
OL.rf={q:100,t:0};let oil=OL.oil,g=OL.pr.gas;deepProducts(6000);
assert.equal(OL.pr.gas-g,238);assert.equal(OL.oil-oil,63);
console.log({first,extra,extraMed:1e6-110-OL.med,levels:DEEP_CAP.reduce((a,b)=>a+b),hoursAt3Wells:extra/(3*60),hoursAt6WellsPump5:extra/(6*150)});
`);
run(assert);
