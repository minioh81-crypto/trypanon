"""모든 창 지연 재기(CPU 4배 느림): 여는 1.5초 / 그 뒤 fps·가장 길게 멈춘 시간·긴 작업. 절전은 꺼 둠. python3 tools/tests/slow.py [다른 원본.html]"""
import asyncio,sys,pathlib
import _common as C
if len(sys.argv)>1:C.SRC=pathlib.Path(sys.argv[1])
from playwright.async_api import async_playwright
T=[('지도','show("map")'),('본공','show("bore")'),('원정시추','openExp(REG[0]);$("#eGo").click()'),('제작','$("#exp").hidden=true;exp=null;show("craft")'),('창고','show("store")'),('도감','show("shop")'),('투자','show("invest")'),('옷장','openWard("hero")'),('옷장 스킨','openWard("dskin")'),('출석·게임','$("#ward").hidden=true;ghOpen()'),('드릴타이밍','gh.v="drill";ghRender()'),('마작','gh.v="mj";ghRender()'),('무한의 땅','$("#ghub").hidden=true;gh=null;show("map");infOpenWin()'),('무한 원정','infTab="map";infRender()'),('해양유전','try{infClose()}catch(e){};olOpenWin()'),('심해기지','olTab="base";olRender()'),('성전','try{olClose()}catch(e){};tmOpenNow();tmEnter()'),('지옥','tmClose();const H=hlLoad();H.open=1;hlSave();hlGate&&0;hlEnter()')]
async def main():
    url=C.page("window.__K={show,E:s=>eval(s)};",'page_slow.html')
    async with async_playwright() as p:
        b=await p.chromium.launch(args=C.GL);pg=await b.new_page(viewport={'width':390,'height':844},device_scale_factor=1)
        pg.on('pageerror',lambda e:print('  ERR',str(e)[:100]))
        await C.prep(pg,{'money':9e9,'mode':'hard','dl':80,'depth':3000000,'story':1,'rv':4,'bv5':1,'last':0,'name':'a','wardSeen':1,'pwrAuto':0,'own':['sex:kim','horse:silla'],'char':{'sex':'kim'}})
        await pg.add_init_script("window.__lt=[];new PerformanceObserver(l=>{for(const e of l.getEntries())window.__lt.push(Math.round(e.duration))}).observe({type:'longtask',buffered:true});window.__f=ms=>new Promise(r=>{let n=0,mx=0,l=performance.now();const a=l;const f=()=>{const t=performance.now();n++;mx=Math.max(mx,t-l);l=t;if(t-a<ms)requestAnimationFrame(f);else r([+(n*1000/(t-a)).toFixed(1),Math.round(mx)])};requestAnimationFrame(f)})")
        cdp=await pg.context.new_cdp_session(pg);await pg.goto(url);await pg.wait_for_timeout(1000);await pg.dispatch_event('#tStart','click');await pg.wait_for_timeout(12000)
        await cdp.send('Emulation.setCPUThrottlingRate',{'rate':4})
        for i,(n,js) in enumerate(T):
            await pg.evaluate("window.__lt=[]");
            try:await pg.evaluate("s=>{__K.E(s)}",js)
            except Exception as e:print(n,'실패',str(e).split('\n')[0][:120])
            o=await pg.evaluate("__f(1500)");await pg.wait_for_timeout(1500);z=await pg.evaluate("__f(2500)");lt=sorted(await pg.evaluate("__lt"),reverse=True)[:3]
            print(f'{n:8} 여는 중 {o[0]:5}fps 최대멈춤 {o[1]:4}ms · 그 뒤 {z[0]:5}fps {z[1]:4}ms · 긴작업 {lt}',flush=True);await pg.screenshot(path=str(C.OUT/f'slow_{i:02d}.png'))
        await b.close()
asyncio.run(main())
