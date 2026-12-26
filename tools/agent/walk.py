#!/usr/bin/env python3
"""눈으로 보는 점검(v655): 진행 중인 저장으로 켜서 → 화면을 하나씩 열고 → 껐다 켜고 → 두 손가락 확대·끌기까지 한 뒤 한 장에 모아 찍는다.
사용: python3 tools/agent/walk.py [kr jp cn]  →  tools/tests/out/walk_<나라>_<번호>.png (꼭 열어서 눈으로 볼 것)
자동으로 잡는 것: 페이지 오류, 껐다 켠 뒤 저장 유지, 확대했을 때 내 땅·지도 그림이 실제로 바뀌는지"""
import asyncio,sys,json
import pathlib
ROOT=pathlib.Path(__file__).resolve().parents[2];sys.path[:0]=[str(ROOT/'tools'/'tests'),str(ROOT/'tools'/'agent')];OUT=ROOT/'tools'/'tests'/'out'
from playwright.async_api import async_playwright
import _common,shots,sweep
from PIL import Image,ImageChops,ImageStat
KEY={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'}
def moved(a,b):
    """화면 가운데(지도·땅)가 얼마나 달라졌나"""
    f=lambda p:Image.open(p).convert('L').crop((60,420,560,760)).resize((125,85));return ImageStat.Stat(ImageChops.difference(f(a),f(b))).mean[0]
async def main(st):
  key=KEY[st];bad=[]
  async with async_playwright() as p:
    b=await p.chromium.launch(args=_common.GL)
    cx=await b.new_context(viewport={'width':390,'height':793},device_scale_factor=2,has_touch=True,is_mobile=True);pg=await cx.new_page();errs=[];c=await cx.new_cdp_session(pg);await c.send('Emulation.setSafeAreaInsetsOverride',{'insets':{'top':59,'bottom':34}}) # v684 아이폰 홈 화면 앱처럼 노치·아래 여백을 넣고 봄
    pg.on('pageerror',lambda e:errs.append(str(e)[:250]));pg.on('console',lambda m:errs.append('con '+m.text[:200]) if m.type=='error' and 'net::' not in m.text and 'AudioContext' not in m.text else None);await _common.prep(pg)
    sv=json.dumps({'money':9e8,'depth':1.4e6,'dl':62,'story':True,'jstory':1,'wardSeen':1,'mode':'normal'})
    url=_common.page(sweep.J+shots.HOOK+"window.__E=s=>eval(s);",f'walk_{st}.html')
    # 시험용 저장은 처음 한 번만 씀(전엔 켤 때마다 '비었으면 다시 쓰기'라서, 저장소를 잠깐 못 읽으면 진짜 저장을 덮어썼음)
    await pg.goto(url);await pg.evaluate("__E('saveLock=1')");await pg.evaluate("([k,s,st])=>{for(const [a,b] of [['tp-tut','done'],['tp-nathint','9'],['tp-jptest','1'],['tp-cntest','1'],['tp-stage',st],[k,s]])localStorage.setItem(a,b)}",[key,sv,st])
    F=[]
    async def snap(n):
      f=str(OUT/f'walk1_{st}_{len(F):02d}.png');await pg.screenshot(path=f);F.append((n,f))
    async def start():
      await pg.goto(url);await c.send('Emulation.setSafeAreaInsetsOverride',{'insets':{'top':0,'bottom':0}});await c.send('Emulation.setSafeAreaInsetsOverride',{'insets':{'top':59,'bottom':34}});await pg.wait_for_timeout(1300);await pg.dispatch_event('#tStart','click');await pg.wait_for_timeout(1500);await pg.evaluate("document.querySelectorAll('.pickin').forEach(e=>e.parentElement.hidden=true)")
      await pg.evaluate("__E(\"Object.assign(S.own||{},{});S.unl=REG.map(r=>r.id)\")")
    await start();await pg.wait_for_timeout(800);await snap('지도')
    c=await cx.new_cdp_session(pg)
    async def pinch(x,y,a,b_):
      T=lambda d:[{'x':x-d,'y':y,'id':0},{'x':x+d,'y':y,'id':1}]
      await c.send('Input.dispatchTouchEvent',{'type':'touchStart','touchPoints':T(a)})
      for i in range(1,9):
        await c.send('Input.dispatchTouchEvent',{'type':'touchMove','touchPoints':T(a+(b_-a)*i/8)});await pg.wait_for_timeout(30)
      await c.send('Input.dispatchTouchEvent',{'type':'touchEnd','touchPoints':[]})
    async def drag(x,y,dx,dy):
      await c.send('Input.dispatchTouchEvent',{'type':'touchStart','touchPoints':[{'x':x,'y':y,'id':0}]})
      for i in range(1,9):
        await c.send('Input.dispatchTouchEvent',{'type':'touchMove','touchPoints':[{'x':x+dx*i/8,'y':y+dy*i/8,'id':0}]});await pg.wait_for_timeout(30)
      await c.send('Input.dispatchTouchEvent',{'type':'touchEnd','touchPoints':[]})
    await pg.evaluate("document.querySelector('.node.land').dispatchEvent(new MouseEvent('click',{bubbles:true}))");await pg.wait_for_timeout(900);await snap('원정 창');await pg.evaluate("document.getElementById('rClose').click()");await pg.wait_for_timeout(300)
    await pinch(200,400,40,110);await pg.wait_for_timeout(700);await snap('지도 확대');await drag(200,400,60,80);await pg.wait_for_timeout(500);await snap('지도 끌기');await pg.evaluate("document.querySelector('#mzReset')?.click()")
    for v,n in (('bore','본공'),('craft','제작'),('store','창고'),('shop','도감'),('invest','투자')):
      await pg.click(f'[data-tab={v}]');await pg.wait_for_timeout(1300);await snap(n)
    await pg.evaluate("__A.estate(10)");await pg.wait_for_function("()=>!document.getElementById('estWorld').dataset.booting",timeout=90000);await pg.wait_for_timeout(6000);await snap('내 땅');await pg.evaluate("__E('save()')")
    await start();await pg.evaluate("__E(\"show('land')\")");await pg.wait_for_function("()=>!document.getElementById('estWorld').dataset.booting",timeout=90000);await pg.wait_for_timeout(1500);await snap('다시 켜고 내 땅')
    if await pg.evaluate("__E('estateLv(\"base\")')")!=10:
      # 무거운 3D 직후 시험용 브라우저가 저장소를 한 번 못 여는 일이 있음(저장은 살아 있음) → 한 번 더 켜서 그래도 다르면 진짜 문제
      await pg.wait_for_timeout(1500);await start();lv=await pg.evaluate("__E('estateLv(\"base\")')")
      if lv!=10:bad.append('껐다 켜니 내 땅 레벨이 달라짐(저장 확인)')
      else:print('  (저장소를 한 번 못 열었지만 다시 켜니 저장 그대로)')
      await pg.evaluate("__E(\"show('land')\")");await pg.wait_for_function("()=>!document.getElementById('estWorld').dataset.booting",timeout=90000);await pg.wait_for_timeout(1500)
    await pinch(200,350,40,100);await pg.wait_for_timeout(2500);await snap('내 땅 확대');await drag(200,350,-80,60);await pg.wait_for_timeout(2500);await snap('내 땅 끌기')
    await pg.evaluate("__E(\"show('bore')\")");await pg.wait_for_timeout(700);await pg.evaluate("__E(\"show('land')\")");await pg.wait_for_timeout(900);await snap('다시 내 땅')
    await pg.evaluate("__E(\"show('map')\")")
    await pg.evaluate("__A.inf()");await pg.wait_for_timeout(2000);await snap('무한 시추')
    for t in ('up','dr','map','sk'):
      await pg.evaluate(f"__A.itab('{t}')");await pg.wait_for_timeout(1000);await snap('무한 '+t)
    await pg.evaluate("__W.close()");await pg.evaluate("__A.oil()");await pg.wait_for_timeout(700)
    for t in ('sea','drill','wells','ref','up','ct','base'):
      await pg.evaluate(f"__A.otab('{t}')");await pg.wait_for_timeout(900);await snap('유전 '+t)
    await pg.evaluate("__W.close()");await pg.evaluate("__A.hell(1)");await pg.wait_for_timeout(2500);await snap('지옥')
    await pg.evaluate("__W.close()");await pg.evaluate("__W.openWard()");await pg.wait_for_timeout(1500);await snap('옷장');await pg.evaluate("__W.close()");await pg.evaluate("__W.ghOpen()");await pg.wait_for_timeout(1200);await snap('게임장')
    await pg.evaluate("__W.close()");await pg.evaluate("__W.mini()");await pg.wait_for_timeout(3500);await snap('미니게임');await pg.wait_for_timeout(3500)
    if st=='kr':await pg.evaluate("__E('pk=null;ytClose();if(yt)ytClose();ytOpen()')");await pg.wait_for_timeout(1500);await snap('윷놀이')
    await pg.wait_for_timeout(100);await pg.evaluate("__W.mini2()")
    await pg.evaluate("__W.close()");await pg.evaluate("__A.temple(0)");await pg.wait_for_timeout(1200);await snap('성전 알림');await pg.evaluate("__A.temple(19)");await pg.wait_for_timeout(2500);await snap('성전');await pg.evaluate("__A.templeEnd()");await pg.wait_for_timeout(1800);await snap('성전 결과');await pg.evaluate("__A.templeOff()")
    from PIL import ImageDraw,ImageFont
    import subprocess
    ft=ImageFont.truetype(subprocess.run("fc-list :lang=ko file | head -1 | cut -d: -f1",shell=True,capture_output=True,text=True).stdout.strip(),20)
    for q in range(0,len(F),8):
      R=Image.new('RGB',(8*245,540),'#000');d=ImageDraw.Draw(R)
      for i,(n,f) in enumerate(F[q:q+8]):R.paste(Image.open(f).convert('RGB').resize((240,488)),(i*245,40));d.text((i*245+6,6),n,font=ft,fill='#fc6')
      R.save(OUT/f'walk_{st}_{q//8}.png')
    P=dict(F)
    if moved(P['지도'],P['지도 확대'])<4:bad.append('지도를 확대해도 그림이 그대로')
    if moved(P['다시 켜고 내 땅'],P['내 땅 확대'])<4:bad.append('내 땅을 확대해도 그림이 그대로')
    if moved(P['내 땅 확대'],P['내 땅 끌기'])<3:bad.append('내 땅을 끌어도 그림이 그대로')
    for _,f in F:pathlib.Path(f).unlink()
    print(st,'화면',len(F),'· 페이지 오류',errs[:8] or '없음','· 이상',bad or '없음');await b.close()
for st in (sys.argv[1:] or ['kr','jp','cn']):asyncio.run(main(st))
