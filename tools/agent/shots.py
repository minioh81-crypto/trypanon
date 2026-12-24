#!/usr/bin/env python3
"""화면 확인용 스크린샷(390×844 폰 화면, 결과는 tools/tests/out/shot_*.png).

  python3 tools/agent/shots.py tour            # 세계 투어(타이틀)
  python3 tools/agent/shots.py inf             # 무한의 땅: 시추·강화·드론·지도 탭
  python3 tools/agent/shots.py oil             # 해양 유전 탐사: 탐사·시추·유전·정유·강화 탭
  python3 tools/agent/shots.py mj              # 중국 사천성 마작 + 힌트
  python3 tools/agent/shots.py hell            # 지옥 시추: 첫 보스·최종 보스
  python3 tools/agent/shots.py estate          # 같은 내 땅 지도의 초반·중반·후반
  python3 tools/agent/shots.py all

3D는 tools/vendor/three.min.js(오프라인)로 그림. 그림을 바꿨으면 꼭 찍어서 눈으로 확인할 것.
"""
import asyncio,sys,json,pathlib
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'tests'))
from playwright.async_api import async_playwright
from _common import page,prep,GL,OUT
HOOK=r"""window.__A={
 estate:(level=10)=>{closeTitle();const e=estateState();e.lv={base:level,farm:Math.min(level,4)};
   if(level>=6)Object.assign(e.lv,{forge:2,stable:2,market:1,lab:2,guards:1,g2:2,care:1});
   if(level===10)for(const k of EST_ZONE)if(estateWorks(k))e.lv[k]=EST_SITE[k][0];
   S.unl=REG.map(r=>r.id);show('land');},
 hell:n=>{closeTitle();const h=hlLoad(),now=Date.now();Object.assign(h,{intro:1,done:0,inn:1,left:600,end:now+600000,lt:now,depth:(73-n)*6,got:Array.from({length:72-n},(_,i)=>72-i),boss:{n,hp:hlBossHP(n)*.66,elapsed:n===1?4.1:3.4,strike:-1},taps:42});hlOpenWin();},
 temple:f=>{try{closeTitle();}catch(e){}tmLoad();TMS.n=0;TMS.left=300;TMS.st='';tmSpot();show('map');tmAlert();tmMark();if(f){tmEnter();if(f>1){TMR.ready=.01;TMR.f=f;TMR.mx=tmHP(f);TMR.hp=TMR.mx*.5;}}},templeEnd:()=>{try{TMR.t=.01;}catch(e){}},templeOff:()=>{try{tmClose();}catch(e){}const a=document.getElementById('tmAl');if(a)a.hidden=true;},
 inf:()=>{infOpenWin();SI.money=5e9;SI.p={bit:30,motor:30,cool:30,coll:30};SI.depth=61*300+120;SI.best=63*300;SI.sk=INF_SK.map(x=>x.k);SI.ws=INF_SK[0].k;SI.dr={mine:1,armil:1};infTab='bore';infRender();},itab:k=>{infTab=k;infRender();},
 oil:()=>{closeTitle();S.money=Math.max(S.money,5e6);olOpenWin();},otab:t=>{olTab=t;olRender();},
 mj:()=>{mjOpen();for(let k=0;k<5;k++){const P=mjPairs();if(!P.length)break;mjTap(P[0][0]);mjTap(P[0][1]);}document.getElementById('mjHint').click();}
};"""
async def shot(pg,name,box=None):
    f=OUT/f'shot_{name}.png'
    if box:await pg.screenshot(path=str(f),clip={'x':box[0],'y':box[1],'width':box[2],'height':box[3]})
    else:await pg.screenshot(path=str(f))
    print('저장',f.name)
async def run(what):
    url=page(HOOK,'shots.html')
    async with async_playwright() as p:
        br=await p.chromium.launch(args=GL);errs=[]
        pg=await br.new_page(viewport={'width':390,'height':844},device_scale_factor=2);pg.on('pageerror',lambda e:errs.append((str(e)+' @ '+(e.stack or ''))[:700]))
        await prep(pg);await pg.add_init_script("localStorage.setItem('tp-jptest','1');localStorage.setItem('tp-cntest','1');")
        await pg.goto(url);await pg.wait_for_timeout(1500)
        if what in('tour','all'):
            e=await pg.query_selector('#tTour');await e.screenshot(path=str(OUT/'shot_tour.png'));print('저장 shot_tour.png')
        if what in('inf','all'):
            await pg.evaluate("__A.inf()");await pg.wait_for_timeout(1500);await shot(pg,'inf_bore')
            for t in ['up','dr','map','sk']:
                await pg.evaluate(f"__A.itab('{t}')");await pg.wait_for_timeout(900);await shot(pg,'inf_'+t)
            await pg.goto(url);await pg.wait_for_timeout(1200)
        if what in('oil','all'):
            await pg.evaluate("__A.oil()");await pg.wait_for_timeout(800)
            for t in ['sea','drill','wells','ref','up','base']:
                await pg.evaluate(f"__A.otab('{t}')");await pg.wait_for_timeout(700);await shot(pg,'oil_'+t)
            await pg.goto(url);await pg.wait_for_timeout(1200)
        if what=='hell':
            for n in (72,1):
                await pg.evaluate(f"__A.hell({n})")
                await pg.wait_for_selector('#hlBossHud')
                await shot(pg,f'hell_boss_{n}')
        if what=='estate':
            for country in ('kr','jp','cn'):
                await pg.evaluate("c=>localStorage.setItem('tp-stage',c)",country)
                await pg.goto(url)
                for level in (1,6,10):
                    await pg.evaluate("lv=>__A.estate(lv)",level)
                    assert f'Lv.{level}' in await pg.locator('#estCityLevel').inner_text()
                    await pg.wait_for_selector('#estWorld[data-city-renderer=three] canvas[data-ready=true]')
                    await pg.locator('[data-est-light=day]').click()
                    await pg.wait_for_selector('#estWorld[data-city-light=day]')
                    await shot(pg,f'estate_city_{country}_{level:02d}')
                    if level==10:
                        await pg.locator('[data-est-light=night]').click()
                        await pg.wait_for_selector('#estWorld[data-city-light=night]')
                        await shot(pg,f'estate_city_{country}_night')
            await pg.evaluate("localStorage.setItem('tp-stage','kr')")
        if what in('mj','all'):
            save={'money':9e5,'depth':2000,'dl':5,'story':True,'jstory':1,'mode':'normal','own':[],'leg':[]}
            await pg.evaluate("localStorage.setItem('tp-stage','cn');localStorage.setItem('trypanon-save-cn',%s)"%json.dumps(json.dumps(save)))
            await pg.goto(url);await pg.wait_for_timeout(1500);await pg.evaluate("document.getElementById('tStart').click()");await pg.wait_for_timeout(1200)
            for _ in range(8):
                if await pg.is_visible('#sSkip'):await pg.dispatch_event('#sSkip','click');await pg.wait_for_timeout(200)
            await pg.evaluate("__A.mj()");await pg.wait_for_timeout(700);await shot(pg,'mj_hint')
        print('페이지 오류:',errs[:6] or '없음');await br.close()
if __name__=='__main__':asyncio.run(run(sys.argv[1] if len(sys.argv)>1 else 'all'))
