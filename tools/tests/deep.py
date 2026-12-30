"""깊은 점검(v685): 평소 훑기에 없는 상황 — 두 번 누르기, 게임 중간에 화면 내리기·다시 켜기, 자정 넘기기, 시계 되돌리기, 저장 공간 부족, 3D 도구 없이 켜기, 아주 큰 숫자, 오래 켜 두기(메모리).
사용: python3 tools/tests/deep.py [이름 일부 …] [--soak=바퀴수] · 마지막 줄 'deep problems N'"""
import asyncio,sys,json,pathlib
HERE=pathlib.Path(__file__).resolve().parent;sys.path[:0]=[str(HERE),str(HERE.parent/'agent')]
from playwright.async_api import async_playwright
import _common,sweep,shots,stab
KEY={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'}
SV={'money':9e8,'depth':1.4e6,'dl':62,'story':True,'jstory':1,'wardSeen':1,'mode':'normal'}
# 시계를 옮길 수 있는 Date + 화면 내리기 흉내
CLK=r"""(()=>{const D=Date;window.__off=+sessionStorage.getItem('off')||0;class F extends D{constructor(...a){if(a.length)super(...a);else super(D.now()+window.__off);}static now(){return D.now()+window.__off;}}window.Date=F;window.__jump=ms=>{window.__off+=ms;sessionStorage.setItem('off',window.__off);};
let h=false;Object.defineProperty(document,'hidden',{configurable:true,get:()=>h});Object.defineProperty(document,'visibilityState',{configurable:true,get:()=>h?'hidden':'visible'});window.__hide=v=>{h=v;document.dispatchEvent(new Event('visibilitychange'));};})();"""
P=[]
def bad(n,t):P.append(f'[{n}] {t}');print('  문제',n,t,flush=True)
class T:
    def __init__(s,b):s.b=b
    async def open(s,name,st='kr',sv=None,pre='',clean=False,vp=(390,793)):
        s.name=name;s.errs=[];s.cx=await s.b.new_context(viewport={'width':vp[0],'height':vp[1]},has_touch=True,is_mobile=True);s.pg=pg=await s.cx.new_page()
        pg.on('pageerror',lambda e:s.errs.append(str(e)[:220]));pg.on('console',lambda m:m.type=='error' and not any(x in m.text for x in ('net::','Failed to load','404','favicon')) and s.errs.append('con '+m.text[:220]))
        await pg.add_init_script(CLK+pre);await _common.prep(pg,None) if not clean else None
        d={'tp-tut':'done','tp-nathint':'9','tp-jptest':'1','tp-cntest':'1','tp-stage':st,KEY[st]:json.dumps({**SV,**(sv or {})})}
        await pg.add_init_script("if(!sessionStorage.getItem('dd')){sessionStorage.setItem('dd',1);const d=%s;for(const k in d)localStorage.setItem(k,d[k]);}"%json.dumps(d))
        s.url=stab.hpage(sweep.J+shots.HOOK+"window.__E=s=>eval(s);",f'deep.html');await s.go();return s
    async def go(s):
        await s.pg.goto(s.url);await s.pg.wait_for_timeout(1500)
        try:await s.pg.dispatch_event('#tStart','click')
        except Exception:pass
        await s.pg.wait_for_timeout(900)
    async def e(s,js):return await s.pg.evaluate('s=>__E(s)',js)
    async def w(s,ms):await s.pg.wait_for_timeout(ms)
    async def hide(s,ms,gap=600):
        await s.pg.evaluate('__hide(true)');await s.w(gap);await s.pg.evaluate('ms=>__jump(ms)',ms);await s.w(300);await s.pg.evaluate('__hide(false)');await s.w(600)
    async def done(s):
        for x in dict.fromkeys(s.errs):bad(s.name,'오류 '+x)
        nb=await s.pg.evaluate("()=>{const o=[];const w=(v,p,d)=>{if(d>6||!v||typeof v!=='object')return;for(const k in v){if(typeof v[k]==='number'&&!isFinite(v[k]))o.push(p+'.'+k);else w(v[k],p+'.'+k,d+1)}};w(__E('S'),'S',0);return o}")
        for x in nb[:5]:bad(s.name,'이상한 값 '+x)
        await s.cx.close();print('ok ',s.name,flush=True)
async def away(t):
    """v689 무한의 땅·유전 창을 켜 둔 채 2시간 다른 앱에 갔다 오기 · 시계 되돌리기"""
    await t.open('창 켜 두고 자리 비움');await t.pg.evaluate("__A.inf()");await t.w(800);await t.e("SI.depth=SI.best=95*INF_FH+2;for(const k of ['bit','motor','cool','coll'])SI.p[k]=30;0");await t.w(300)
    a=await t.e("[SI.depth,SI.money,(()=>{const o=JSON.stringify(SI);infRun(7200);const r=SI.depth;SI=JSON.parse(o);return r})()]");await t.hide(7200e3);b=await t.e("[SI.depth,SI.money,document.querySelector('#infMsg')?.textContent||'']")
    if b[0]-a[0]<.9*(a[2]-a[0]) or b[0]-a[0]>1.2*(a[2]-a[0]):bad(t.name,f'무한 2시간: {a[0]:.0f} → {b[0]:.0f} (바른 값 {a[2]:.0f})')
    print('   무한의 땅',round(b[0]-a[0]),'m /',round(a[2]-a[0]),'m ·',b[2]);await t.hide(-3600e3);c=await t.e("SI.depth")
    if not(b[0]<=c<b[0]*1.05):bad(t.name,f'시계 되돌림 {b[0]} → {c}')
    await t.e("infClose()");await t.pg.evaluate("__A.oil()");await t.w(600);await t.e("OL.cash=1e7;olSel=0;OL.sea.z[0]={oil:true,sz:'big',dep:10000,h:'hot',sc:1,st:''};olAct('rig');0");await t.hide(7200e3)
    x=await t.e("OL.drill.d");print('   유전 시추',round(x),'m')
    if x<3000:bad(t.name,f'유전 2시간 시추 {x}')
    await t.e("olClose()");await t.done()
async def dbl(t):
    """보상 단추를 같은 순간 여러 번"""
    await t.open('두 번 누르기')
    async def cnt(nm,setup,act,val,lim):
        await t.e(setup);a=await t.e(val);await t.e(f"for(let i=0;i<4;i++){{{act}}}");await t.w(200);b=await t.e(val)
        if b-a>lim:bad(t.name,f'{nm}: {a} → {b}')
    await cnt('출석',"ghOpen()","attClaim()","attS().n",1)
    await cnt('업적',"0","document.querySelectorAll('#ghub [data-achall]')[0]?.click()","0",0)
    await t.e("ghClose()")
    await cnt('캡슐',"ghOpen('games');gh.v='gacha';ghRender()","gcGo()","gcS().paid+(1-gcS().free)",1);await t.w(9000)
    await t.e("gh&&(gh.busy=0);ghClose()")
    await cnt('잭팟',"mgOpen()","mgSpin()","mg.spins+(1-mg.free)+mg.paid",2);await t.w(6500);await t.e("mgClose()")
    await cnt('보물 상자',"chest=null;spawnChest()","openChest()","S.chests||0",1);await t.e("document.querySelector('#nOk')?.click()")
    await t.pg.evaluate("__A.inf()");await t.w(900);await t.e("SI.ex={};SI.ex[INF_REG[0].id]={s:Date.now()-9e8,m:120}")
    a=await t.e("Object.values(SI.res).reduce((x,y)=>x+y,0)");await t.e("infCollect(INF_REG[0].id)");b=await t.e("Object.values(SI.res).reduce((x,y)=>x+y,0)");await t.e("infCollect(INF_REG[0].id);infCollect(INF_REG[0].id)");c=await t.e("Object.values(SI.res).reduce((x,y)=>x+y,0)")
    if c>b:bad(t.name,f'무한 원정 두 번 받음 {a}→{b}→{c}')
    await t.e("infClose()");await t.done()
async def pause(t,st):
    """미니게임 하는 중에 다른 앱 갔다 오기 / 껐다 켜기"""
    await t.open('중간에 나가기 '+st,st)
    # 드릴 타이밍
    await t.e("ghOpen('games');gh.v='drill';ghRender()");await t.w(500);await t.e("dtStart()");await t.w(700);await t.hide(600000)
    ok=await t.e("({on:gh&&gh.dt&&gh.dt.on,over:gh&&gh.dt&&gh.dt.over,busy:gh&&gh.busy,pos:gh&&gh.dt&&gh.dt.pos})")
    if not(ok['on'] or ok['over']) or ok['pos'] is not None and not(-.05<=ok['pos']<=1.05):bad(t.name,'드릴 타이밍 상태 '+str(ok))
    for i in range(30):
        await t.e("gh.dt&&gh.dt.on&&dtStop()");await t.w(620)
        if await t.e("!!(gh.dt&&gh.dt.over)"):break
    await t.w(1500);await t.e("ghClose()")
    if await t.e("!!gh"):bad(t.name,'드릴 타이밍 뒤 창이 안 닫힘')
    # 캡슐: 돌리는 중 내리기
    await t.e("ghOpen('games');gh.v='gacha';ghRender()");await t.w(400);await t.e("gcGo()");await t.w(500);await t.hide(300000);await t.w(9000);await t.e("ghClose()")
    if await t.e("!!gh"):bad(t.name,'캡슐 뒤 창이 안 닫힘(busy 남음)')
    g={'kr':[('mgOpen()','mg','mgSpin()','mgClose()'),('ytOpen()','yt',"ytThrow()",'ytClose()')],'jp':[('pkOpen()','pk','pkShoot(.5)','pkClose()')],'cn':[('mjOpen()','mj',"(()=>{const P=mjPairs();if(P.length){mjTap(P[0][0]);mjTap(P[0][1])}})()",'mjClose()')]}[st]
    for op,v,act,cl in g:
        await t.e(op);await t.w(900);await t.e(act);await t.w(500);await t.hide(600000);await t.w(700);await t.e(act);await t.w(6500);await t.e(cl);await t.e(f"{v}&&{cl}");await t.w(300)
        if await t.e(f"!!{v}||!document.querySelector('#mgame').hidden"):bad(t.name,f'{op} 뒤 창이 안 닫힘')
        # 하는 중에 앱이 꺼짐
        await t.e("S.mgNext=0;S.ytNext=0");m0=await t.e("S.money");await t.e(op);await t.w(700);await t.e(act);await t.w(600);await t.e("save()");await t.go()
        if await t.e(f"!!{v}"):bad(t.name,op+' 다시 켠 뒤 상태 남음')
    # 성전·지옥 하는 중 내리기
    await t.e("tmLoad();TMS.n=0;TMS.left=300;tmSpot();tmEnter()");await t.w(1500);await t.hide(120000);await t.w(1500)
    r=await t.e("TMR?({t:TMR.t,over:!!(TMR.over||TMR.end)}):null")
    if r and not(r['t']<=60):bad(t.name,'성전 시간 '+str(r))
    await t.e("TMR&&(TMR.t=.01)");await t.w(1500);await t.e("tmClose()")
    await t.pg.evaluate("__A.hell(3)");await t.w(900);await t.hide(3600e3);await t.w(1500)
    r=await t.e("({inn:hlLoad().inn,left:hlLoad().left,hid:document.querySelector('#hell')?.hidden})")
    if r['left'] is not None and r['left']<-1:bad(t.name,'지옥 남은 시간 '+str(r))
    await t.pg.evaluate("__W.close()");await t.pg.evaluate("__A.inf()");await t.w(700);await t.hide(3600e3);await t.pg.evaluate("__A.oil&&0");await t.e("infClose()");await t.pg.evaluate("__A.oil()");await t.w(700);await t.hide(3600e3);await t.e("olClose()")
    await t.done()
async def midnight0(t,cc):
    """v705 미션이 모두 0인 채로 해가 바뀌어도 선물 상자의 출석·미션이 새 날 것으로 바뀌는지"""
    await t.open('해넘이 '+cc,cc)
    await t.pg.evaluate('ms=>__jump(ms)',await t.e("new Date(new Date().getFullYear(),11,31,23,59,55).getTime()-Date.now()"))
    await t.e("ghOpen();attClaim()");await t.w(6500)
    if not await t.e("/보상 받기/.test($('#ghBody').innerText.slice(0,500))&&attCan()"):bad(t.name,'선물 상자를 켜 둔 채 해가 바뀌면 출석이 어제 그대로')
    nx="new Date(new Date().setHours(23,59,56,0)).getTime()-Date.now()"
    await t.e("ghClose();show('store')");await t.pg.evaluate('ms=>__jump(ms)',await t.e(nx));await t.w(1500);a=await t.e("S.shopDay.d+$('#v-store .shdeal').innerText")
    await t.w(5000);b_=await t.e("S.shopDay.d+$('#v-store .shdeal').innerText")
    if a==b_ or not await t.e("S.shopDay.d===dayKey()"):bad(t.name,'창고를 켜 둔 채 자정이 지나면 특가가 어제 그대로')
    await t.pg.evaluate("__A.oil()");await t.e("olTab='ct';olRender()");await t.pg.evaluate('ms=>__jump(ms)',await t.e(nx));await t.w(1500);a=await t.e("OL.ct.day")
    await t.w(5000)
    if not await t.e("OL.ct.day===dayKey()"):bad(t.name,'유전 계약 창을 켜 둔 채 자정이 지나면 계약이 어제 그대로')
    await t.done()
async def midnight(t):
    """선물 상자를 켜 둔 채 자정 넘기기 · 시계를 앞으로 갔다가 되돌리기"""
    await t.open('자정·시계')
    await t.e("ghOpen();attClaim()");await t.w(300)
    n=await t.e("new Date(new Date().setHours(23,59,58,0)).getTime()-Date.now()");await t.pg.evaluate('ms=>__jump(ms)',n);await t.w(4500)
    r=await t.pg.evaluate("[...document.querySelectorAll('#ghub button')].filter(b=>/보상 받기/.test(b.textContent)&&!b.disabled).map(b=>b.textContent.trim().slice(0,20))")
    if not await t.e("attCan()"):bad(t.name,'자정 뒤 출석이 안 열림')
    if not r:bad(t.name,'선물 상자를 켜 둔 채 자정이 지나면 출석 단추가 그대로(닫았다 열어야 바뀜)')
    await t.e("attClaim();ghClose()")
    # 시계 +3일에 게임을 하고 되돌림
    await t.pg.evaluate("__jump(3*864e5)");await t.e("mgOpen();mgSpin()");await t.w(6500);await t.e("mgClose();ytOpen();ytThrow()");await t.w(2500);await t.e("ytClose();yt&&ytClose();gcS();S.gc.t=Date.now()+36e5;S.gc.free=0;S.gc.paid=99;localStorage.setItem('tp-dtnext',String(Date.now()+36e5));save()")
    await t.pg.evaluate("__jump(-3*864e5)");await t.e("ghOpen('games')");await t.w(1500)
    for k,js in (('잭팟','mgReady()'),('윷놀이','ytReady()'),('캡슐','gcS().free>0'),('드릴 타이밍','dtReady()')):
        if not await t.e(js):bad(t.name,f'시계를 앞으로 갔다가 되돌리면 {k}이 며칠 잠김')
    await t.e("SI||infLoad();SI.ex[INF_REG[0].id]={s:Date.now()+3*864e5,m:120};S.estate.build={k:'neo',level:2,duration:60000,end:Date.now()+3*864e5};clkFix()")
    if await t.e("SI.ex[INF_REG[0].id].s>Date.now()+9e3||S.estate.build&&S.estate.build.end>Date.now()+70000"):bad(t.name,'시계를 되돌리면 무한 원정·내 땅 공사가 며칠 걸림')
    await t.done()
async def quota(t):
    """저장 공간이 없을 때"""
    await t.open('저장 공간 부족');await t.pg.evaluate("Storage.prototype.setItem=function(){throw new DOMException('full','QuotaExceededError')};0")
    for js in ["save()","ghOpen();attClaim();ghClose()","ghOpen('games');gh.v='drill';ghRender();dtStart()"]:await t.e(js);await t.w(500)
    for i in range(25):
        await t.e("gh&&gh.dt&&gh.dt.on&&dtStop()");await t.w(500)
        if await t.e("!!(gh&&gh.dt&&gh.dt.over)"):break
    await t.e("ghClose()");await t.e("tmLoad();TMS.n=0;TMS.left=300;tmSpot();tmEnter()");await t.w(900);await t.e("tmClose()")
    for js in ["__A.inf()","__W.close()","__A.oil()","__W.close()","__A.hell(2)","__W.close()","__W.openWard()","__W.close()"]:await t.pg.evaluate(js);await t.w(700)
    await t.done()
async def nothree(t):
    """3D 도구를 못 받았을 때(통신 끊김)"""
    await t.open('3D 없이',pre="Object.defineProperty(window,'THREE',{get:()=>undefined,set(){}});")
    for js in ["__W.show('land')","__W.show('bore')","__W.show('craft')","__W.openWard()","__W.close()","__A.inf()","__W.close()","__A.oil()","__E(\"olTab='base';olRender()\")","__W.close()","__A.hell(2)","__W.close()"]:
        await t.pg.evaluate(js);await t.w(1200)
        if 'land' in js:await t.pg.screenshot(path=str(_common.OUT/'deep_nothree_land.png'))
    await t.done()
async def big(t):
    """아주 큰 숫자"""
    await t.open('큰 숫자',sv={'money':3.4e19,'depth':6.0e6,'dl':140,'mode':'hard'})
    print('   돈 표시',await t.e("[1e12,1e15,1e18,1e21,1e25].map(won)"))
    for v in ('map','bore','craft','store','book','invest','shop','land'):await t.e(f"show('{v}')");await t.w(500)
    x=await t.pg.evaluate("()=>[...document.querySelectorAll('body *')].filter(e=>e.children.length===0&&/NaN|Infinity|undefined|null|\\de\\+\\d|\\[object/.test(e.textContent)&&!/SCRIPT|STYLE/.test(e.tagName)).map(e=>e.textContent.slice(0,60)).slice(0,10)")
    for q in x:bad(t.name,'이상한 글씨 '+q)
    await t.e("SI||0");await t.pg.evaluate("__A.inf()");await t.e("SI.money=8e22;SI.best=SI.d=900;infRender()");await t.w(900);await t.pg.screenshot(path=str(_common.OUT/'deep_big_inf.png'))
    x=await t.pg.evaluate("()=>[...document.querySelectorAll('#infWin *')].filter(e=>e.children.length===0&&/NaN|Infinity|undefined|\\de\\+\\d/.test(e.textContent)).map(e=>e.textContent.slice(0,60)).slice(0,10)")
    for q in x:bad(t.name,'무한의 땅 이상한 글씨 '+q)
    await t.done()
async def soak(t,n):
    """모든 창을 여러 바퀴 돌리며 메모리가 계속 느는지"""
    await t.open('오래 켜 두기');c=await t.cx.new_cdp_session(t.pg);await c.send('Performance.enable');R=[]
    for i in range(n):
        for js in ["__W.show('bore')","__W.show('craft')","__W.show('store')","__W.show('book')","__W.show('land')","__W.show('map')","__W.exp()","__W.show('map')","__W.openWard()","__W.close()","__W.ghOpen()","__W.close()","__W.ghOpen('games')","__W.close()","__A.inf()","__A.itab('map')","__A.itab('dr')","__W.close()","__A.oil()","__A.otab('base')","__W.close()","__A.hell(3)","__W.close()","__E(\"ytOpen()\")","__E(\"ytClose();yt&&ytClose()\")","__E(\"mgOpen()\")","__E(\"mgClose()\")","__E(\"tmLoad();TMS.n=0;TMS.left=300;tmSpot();tmEnter()\")","__E(\"tmClose()\")","__E(\"chest=null;spawnChest();openChest()\")","document.querySelector('#nOk')?.click()"]:
            await t.pg.evaluate(js);await t.w(700)
        await c.send('HeapProfiler.collectGarbage');await t.w(300);m={x['name']:x['value'] for x in (await c.send('Performance.getMetrics'))['metrics']};R.append((round(m['JSHeapUsedSize']/1e6,1),int(m['Nodes']),int(m['JSEventListeners'])));print('   바퀴',i+1,'메모리 %sMB · 화면 조각 %d · 이벤트 %d'%R[-1],flush=True)
    k=len(R)//2;g=(R[-1][0]-R[k][0])/max(1,len(R)-1-k);nd=(R[-1][1]-R[k][1])/max(1,len(R)-1-k);ev=(R[-1][2]-R[k][2])/max(1,len(R)-1-k)
    if g>2:bad(t.name,f'한 바퀴마다 메모리 +{g:.1f}MB')
    if nd>400:bad(t.name,f'한 바퀴마다 화면 조각 +{nd:.0f}')
    if ev>25:bad(t.name,f'한 바퀴마다 이벤트 +{ev:.0f}')
    await t.done()
async def main():
    srv=stab.serve();a=[x for x in sys.argv[1:] if not x.startswith('--')];n=int(([x[7:] for x in sys.argv if x.startswith('--soak=')] or [6])[0])
    J=[('dbl',lambda t:dbl(t)),('away',lambda t:away(t)),('pause-kr',lambda t:pause(t,'kr')),('pause-jp',lambda t:pause(t,'jp')),('pause-cn',lambda t:pause(t,'cn')),('midnight',lambda t:midnight(t)),('newyear-kr',lambda t:midnight0(t,'kr')),('newyear-jp',lambda t:midnight0(t,'jp')),('newyear-cn',lambda t:midnight0(t,'cn')),('quota',lambda t:quota(t)),('nothree',lambda t:nothree(t)),('big',lambda t:big(t)),('soak',lambda t:soak(t,n))]
    async with async_playwright() as p:
        b=await p.chromium.launch(args=_common.GL)
        for k,f in J:
            if a and not any(x in k for x in a):continue
            t=T(b)
            try:await f(t)
            except Exception as e:
                bad(k,'검사 멈춤 '+str(e)[:260].replace('\n',' '));[bad(k,'오류 '+x) for x in dict.fromkeys(t.errs)]
                try:await t.cx.close()
                except Exception:pass
        await b.close()
    srv.shutdown();print('deep problems',len(P))
if __name__=='__main__':asyncio.run(main())
