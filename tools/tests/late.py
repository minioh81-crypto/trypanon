"""늦게 뜨는 그림 찾기(v683): 그림마다 0.7초 늦게 오는 느린 통신에서 창을 하나씩 열어, 여는 순간에야 받기 시작한 그림을 적는다.
사용: python3 tools/tests/late.py [kr-normal jp cn …] · 결과 tools/tests/out/late.txt, 보물 상자 화면 late_<나라>.png(연 뒤 0.15초·1.2초)"""
import asyncio,sys,json,pathlib
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
from playwright.async_api import async_playwright
from _common import page,prep,GL,OUT
from sweep import J,SAVES
J=J+r"""
window.__L={chest:t=>{chest=null;const R=Math.random;S.depth=Math.max(S.depth,20000);spawnChest();chest.t=t;},open:()=>openChest(),ok:()=>document.querySelector('#nOk').click(),story:()=>openStory(),
 boot:()=>{const e=document.querySelector('#story');if(e)e.hidden=true;}};"""
DELAY=.7
async def one(b,name):
    save,stage=SAVES[name];pg=await b.new_page(viewport={'width':390,'height':844},has_touch=True);log=[];cur=['켜기']
    await prep(pg,save)
    async def slow(r):
        log.append((cur[0],r.request.url.split('/assets/')[-1]));await asyncio.sleep(DELAY)
        try:await r.continue_()
        except Exception:pass
    await pg.route('**/assets/**/*.webp',slow)
    key={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'}[stage]
    await pg.add_init_script("localStorage.setItem('tp-tut','done');localStorage.setItem('tp-nathint','9');localStorage.setItem('tp-stage',%s);localStorage.setItem(%s,localStorage.getItem('trypanon-save-v1'));"%(json.dumps(stage),json.dumps(key)))
    await pg.goto(page(J,f'late_{name}.html'));await pg.wait_for_timeout(2500)
    try:await pg.dispatch_event('#tStart','click')
    except Exception:pass
    cur[0]='쉬는 동안 미리 받기';await pg.wait_for_timeout(22000)
    async def step(n,js,w=1500):
        cur[0]=n
        try:await pg.evaluate(js)
        except Exception as e:print('   실패',n,str(e)[:90])
        await pg.wait_for_timeout(w)
    for t in ('gold','coin'):
        await step('보물 상자 나타남',f"__L.chest('{t}')",2500);cur[0]='보물 상자 열기'
        await pg.evaluate("__L.open()");await pg.wait_for_timeout(150);await pg.screenshot(path=str(OUT/f'late_{stage}_{t}_0.png'));await pg.wait_for_timeout(1050);await pg.screenshot(path=str(OUT/f'late_{stage}_{t}_1.png'));await step('-',"__L.ok()",200)
    for v in ['map','bore','craft','store','book','invest','shop','land','map']:await step('탭 '+v,f"__W.show('{v}')")
    await step('원정',"__W.exp()",2000);await step('탭 map',"__W.show('map')")
    await step('미니게임 목록',"__W.ghOpen('games')");await step('-',"__W.close()",200);await step('미니게임',"__W.mini()",2500);await step('-',"__W.mini2()",500)
    await step('선물 상자',"__W.ghOpen()");await step('-',"__W.close()",200);await step('옷장',"__W.openWard()");await step('-',"__W.close()",200)
    await step('무한의 땅',"__A.inf()",2000)
    for t in ['up','dr','map','sk','bore']:await step('무한 '+t,f"__A.itab('{t}')")
    await step('-',"__W.close()",200);await step('유전',"__A.oil()",2000)
    for t in ['sea','drill','wells','ref','up','ct','base']:await step('유전 '+t,f"__A.otab('{t}')")
    await step('-',"__W.close()",200);await step('지옥',"__A.hell(3)",2500);await step('-',"__W.close()",200)
    await step('성전 알림',"__A.temple(0)");await step('성전 입구',"__W.clicks('#tmAl .tmgo')");await step('성전 안',"__W.clicks('#tmGate [data-tmin]')",2500)
    await pg.close();d={}
    for s,u in log:d.setdefault(s,[]).append(u)
    out=[f'[{name}]']
    for s,u in d.items():
        if s in('켜기','쉬는 동안 미리 받기','-'):out.append(f'  ({s} {len(u)}개)')
        else:out.append(f'  {s}: '+', '.join(dict.fromkeys(u)))
    return '\n'.join(out)
async def main():
    ns=[a for a in sys.argv[1:] if a in SAVES] or ['kr-normal','jp','cn'];T=[]
    async with async_playwright() as p:
        b=await p.chromium.launch(args=GL)
        for n in ns:t=await one(b,n);print(t,flush=True);T.append(t)
        await b.close()
    (OUT/'late.txt').write_text('\n'.join(T))
if __name__=='__main__':asyncio.run(main())
