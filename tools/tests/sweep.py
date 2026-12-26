"""전체 버그 훑기: 세 나라(보통·하드·일본·중국)에서 모든 탭·창·안내를 열고 누르며 페이지 오류·콘솔 오류를 모은다.
사용: python3 tools/tests/sweep.py   (check.py가 자동으로 부름) · 결과 마지막 줄 'sweep errors N'"""
import asyncio,sys,json,pathlib
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent));sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'agent'))
from playwright.async_api import async_playwright
from _common import page,prep,GL
import shots
J=shots.HOOK+r"""
window.__W={show,openWard:typeof openWard!=='undefined'?openWard:null,ghOpen,openStats,tutStart,closeTitle,
 close:()=>{try{const H=hlLoad();if(H.inn){H.inn=0;H.open=0;H.charge=0;H.end=0;hlSave();hlExit(false);}}catch(e){}for(const q of ['#infWin','#olWin','#ward','#ghub','#statDlg','#menu','#hell','#deal','#gal']){const e=document.querySelector(q);if(e&&!e.hidden){const b=e.querySelector('[data-close],.close,#olClose,#infClose,#wardClose,#ghClose,#stClose');if(b)b.click();e.hidden=true;}}try{if(window.__infOn)infClose();}catch(e){}try{if(window.__oilOn)olClose();}catch(e){}window.__infOn=0;window.__oilOn=0;try{document.body.classList.remove('olOn');olBgPause(0);}catch(e){}},
 exp:()=>{const r=REG.find(x=>!x.un)||REG[0];openExp(r);startHere();},
 mini:()=>{/* v679 미니게임도 실제로 해 봄 */(isCN?mjOpen:isJP?pkOpen:mgOpen)();if(isJP&&!isCN){for(let i=0;i<5;i++)pkShoot(.1+i*.2);pk.q.push({k:'jack',r:[7,7,7]});}else if(isCN){for(let k=0;k<4;k++){const P=mjPairs();if(P.length){mjTap(P[0][0]);mjTap(P[0][1]);}}}else{mgSpin();setTimeout(()=>{mgClose();/* v680 윷놀이 한 판을 빠르게 끝까지 */ytOpen();for(let i=0;i<6000&&yt.st!=='over';i++){yt.t+=.05;if(yt.st==='aim'&&yt.left>0)ytThrow();if(yt.st==='pick'&&yt.opt)ytGo(yt.opt[(Math.random()*yt.opt.length)|0]);ytStep(.05);}if(yt.st!=='over')throw new Error('윷놀이가 안 끝남 '+yt.st);},5200);}},
 mini2:()=>{if(isJP&&!isCN){for(let i=0;i<30;i++)pkStep(.05);pkClose();if(pk)pkClose();}else if(isCN)mjClose();else if(yt){ytClose();if(yt)ytClose();}else mgClose();},
 clicks:sel=>{let n=0;for(const b of [...document.querySelectorAll(sel)].slice(0,14)){if(b.offsetParent===null||b.disabled)continue;try{b.click();n++;}catch(e){}}return n;}};"""
SAVES={
 'kr-normal':({'money':5e6,'depth':40000,'dl':25,'story':True,'wardSeen':1},'kr'),
 'kr-hard':({'money':9e9,'mode':'hard','dl':80,'depth':3000000,'story':1,'rv':4,'bv5':1,'wardSeen':1},'kr'),
 'jp':({'money':9e8,'depth':200000,'dl':50,'story':True,'jstory':1,'wardSeen':1},'jp'),
 'cn':({'money':9e8,'depth':200000,'dl':50,'story':True,'jstory':1,'wardSeen':1},'cn')}
REF=(pathlib.Path(__file__).resolve().parent/'svgref.js').read_text()
async def one(b,name,save,stage,errs):
    pg=await b.new_page(viewport={'width':390,'height':844},has_touch=True)
    pg.on('pageerror',lambda e:errs.append(f'[{name}] {str(e)[:200]}'))
    pg.on('console',lambda m:m.type=='error' and not any(x in m.text for x in ('net::','Failed to load resource','favicon','three.min','404')) and errs.append(f'[{name}] console: {m.text[:200]}'))
    await prep(pg,save)
    key={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'}[stage]
    await pg.add_init_script("localStorage.setItem('tp-tut','done');localStorage.setItem('tp-nathint','9');localStorage.setItem('tp-stage',%s);localStorage.setItem(%s,localStorage.getItem('trypanon-save-v1'));"%(json.dumps(stage),json.dumps(key)))
    await pg.goto(page(J,f'sweep_{name}.html'));await pg.wait_for_timeout(1500)
    try:await pg.dispatch_event('#tStart','click')
    except Exception:pass
    await pg.wait_for_timeout(900)
    ev=lambda s:pg.evaluate(s);seen=set()
    async def step(js,wait=500):
        if '--v' in sys.argv:
            try:print('   ',js[:40],await ev("(performance.memory?Math.round(performance.memory.usedJSHeapSize/1048576):0)+'MB gl='+document.querySelectorAll('canvas').length"),flush=True)
            except Exception as e:print('    (dead)',js[:40]);raise
        try:await ev(js)
        except Exception as e:errs.append(f'[{name}] 실행 실패 {js[:60]}: {str(e)[:150]}')
        await pg.wait_for_timeout(wait)
        try: # v682 색 이름이 겹쳐 그림 색이 빠지는 것
            for q in await ev(REF):
                if q not in seen:seen.add(q);errs.append(f'[{name}] 색 빠진 그림 {js[:40]}: {q}')
        except Exception:pass
    for v in ['map','bore','craft','store','book','invest','shop','land','map']:
        await step(f"__W.show('{v}')",600)
    await step("__W.clicks('#jpSkins [data-skin]')");await step("__W.clicks('#mapQuick .mqt')");await step("__W.exp()",1200);await step("__W.show('map')")
    await step("__W.ghOpen('games')");await step("__W.close()");await step("__W.mini()",7000);await step("__W.mini2()")
    await step("__W.openStats()");await step("__W.clicks('#statDlg .st-tabs button')");await step("__W.close()")
    await step("__W.ghOpen()",700);await step("__W.close()")
    await step("__W.openWard&&__W.openWard()",700);await step("__W.clicks('#ward [data-wt],#ward .wtab button')");await step("__W.close()")
    await step("__A.inf()",1000)
    for t in ['up','dr','map','sk','bore']:await step(f"__A.itab('{t}')",500)
    await step("__W.close()");await step("__A.oil()",1000)
    for t in ['sea','drill','wells','ref','up','ct','base']:await step(f"__A.otab('{t}')",700)
    await step("__W.close()");await step("__A.estate(6)",1500);await step("__W.show('map')")
    await step("__A.hell(3)",1200);await step("__W.close()")
    await step("__A.temple(0)",700);await step("__W.clicks('#tmAl .tmgo')",500);await step("__W.clicks('#tmGate [data-tmin]')",2400);await step("__W.clicks('#tmWin [data-tm=exit]')");await step("__W.clicks('#tmWin [data-tm=exit]')",1300);await step("__W.clicks('#tmWin [data-tm=close]')",400);await step("__A.templeOff()")
    await step("__W.tutStart(true)",500)
    for _ in range(14):
        try:
            if await pg.is_visible('#tut .tutgo'):await pg.click('#tut .tutgo',timeout=800)
            else:await ev("(()=>{const e=document.querySelector('#tut .tutring');})()")
        except Exception:pass
        await pg.wait_for_timeout(250)
    await pg.close()
async def main():
    errs=[]
    async with async_playwright() as p:
        b=await p.chromium.launch(args=GL)
        for name,(save,stage) in [x for x in SAVES.items() if not [a for a in sys.argv[1:] if not a.startswith('--')] or x[0] in sys.argv[1:]]:
            n0=len(errs);await one(b,name,save,stage,errs);print(f'{name:10} 오류 {len(errs)-n0}')
        await b.close()
    seen=[];[seen.append(e) for e in errs if e not in seen]
    for e in seen[:20]:print('  ',e)
    print('sweep errors',len(seen))
if __name__=="__main__":asyncio.run(main())
