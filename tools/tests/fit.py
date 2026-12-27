"""창이 화면에 맞는지(v684): 노치 여백까지 흉내 낸 폰 크기에서 미니게임 창을 열어 단추가 잘리거나 가려지지 않는지 봄.
사용: python3 tools/tests/fit.py [kr jp cn] [--all] · 그림 tools/tests/out/fit_<나라>_<크기>.jpg · 마지막 줄 'fit problems N' (check.py가 부름)"""
import asyncio,sys,json,pathlib
R0=pathlib.Path(__file__).resolve().parents[2];sys.path[:0]=[str(R0/'tools'/'tests'),str(R0/'tools'/'agent')];OUT=R0/'tools'/'tests'/'out'

from playwright.async_api import async_playwright
import _common,shots,sweep
from PIL import Image
KEY={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'}
SZ=[(393,793,59,34),(360,640,0,0)]+([(393,852,59,34),(375,667,20,0),(430,873,59,34),(412,860,24,0)] if '--all' in sys.argv else [])
BAD=[]
CH="""()=>{const o=[];for(const q of ['#ghub','#mgame']){const e=document.querySelector(q);if(!e||e.hidden)continue;const s=e.querySelector('.dsheet'),r=s.getBoundingClientRect();o.push(q+' 넘침 '+(s.scrollHeight-s.clientHeight)+' 카드 '+Math.round(r.top)+'~'+Math.round(r.bottom));for(const b of e.querySelectorAll('button')){if(b.offsetParent===null)continue;const c=b.getBoundingClientRect();if(!c.height)continue;const p=document.elementFromPoint(c.left+c.width/2,c.top+c.height/2);if(c.bottom>r.bottom+(e.classList.contains('full')?1:-2)||c.top<r.top||!(p&&(p===b||b.contains(p))))o.push('  잘림: '+(b.id||b.textContent.slice(0,14))+' '+Math.round(c.top)+'~'+Math.round(c.bottom));}}return o.join(' | ')}"""
async def main():
  async with async_playwright() as p:
    b=await p.chromium.launch(args=_common.GL)
    for st,(w,h,t,bt) in [(s,z) for s in ([a for a in sys.argv[1:] if a in KEY] or list(KEY)) for z in SZ]:
      cx=await b.new_context(viewport={'width':w,'height':h},device_scale_factor=2,has_touch=True,is_mobile=True);pg=await cx.new_page();E=[];pg.on('pageerror',lambda e:E.append(str(e)[:200]))
      c=await cx.new_cdp_session(pg)
      await c.send('Emulation.setSafeAreaInsetsOverride',{'insets':{'top':t,'bottom':bt}})
      await _common.prep(pg);sv=json.dumps({'money':9e9,'depth':1.4e6,'dl':62,'story':True,'jstory':1,'wardSeen':1,'mode':'normal'})
      url=_common.page(sweep.J+shots.HOOK+"window.__E=s=>eval(s);",f'fit_{st}.html');await pg.goto(url);await pg.evaluate("__E('saveLock=1')")
      await pg.evaluate("([k,s,st])=>{for(const [a,b] of [['tp-tut','done'],['tp-nathint','9'],['tp-jptest','1'],['tp-cntest','1'],['tp-stage',st],[k,s]])localStorage.setItem(a,b)}",[KEY[st],sv,st])
      await pg.goto(url);await pg.wait_for_timeout(1200);await pg.dispatch_event('#tStart','click');await pg.wait_for_timeout(1300)
      F=[];ev=lambda s:pg.evaluate("s=>__E(s)",s)
      async def snap(n):
        q=await pg.evaluate(CH);bad='잘림' in q or int(q.split('넘침 ')[1].split()[0])>6;bad and BAD.append(1);print('  문제' if bad else '  ',st,f'{w}x{h}',n,q,flush=True);f=str(OUT/f'fit_{len(F)}.png');await pg.screenshot(path=f);F.append(f)
      await ev("ghOpen('games')");await pg.wait_for_timeout(600);await snap('목록')
      await pg.click('[data-g=drill]');await pg.wait_for_timeout(900);await snap('드릴 시작 전')
      await ev('dtStart()');await pg.wait_for_timeout(900);await snap('드릴 하는 중')
      await ev("dtOver?dtOver():0") if await ev("typeof dtOver!=='undefined'") else None
      if not await ev('gh.dt.over'):
        for i in range(40):
          await ev('dtStop()');await pg.wait_for_timeout(700)
          if await ev('!!gh.dt.over'):break
      await pg.wait_for_timeout(1500);await snap('드릴 끝')
      await ev('gh.busy=0');await pg.evaluate("document.querySelector('#ghBack').click()");await pg.wait_for_timeout(400);await pg.click('[data-g=gacha]');await pg.wait_for_timeout(900);await snap('캡슐')
      await ev("ghClose()");await ev({'kr':'mgOpen()','jp':'pkOpen()','cn':'mjOpen()'}[st]);await pg.wait_for_timeout(1200);await snap({'kr':'발굴기','jp':'파친코','cn':'마작'}[st])
      if st=='kr':await ev('mgClose()');await ev('ytOpen()');await pg.wait_for_timeout(1000);await snap('윷놀이')
      I=[Image.open(f).convert('RGB').resize((w,h)) for f in F];R=Image.new('RGB',(len(I)*(w+8),h));[R.paste(i,(k*(w+8),0)) for k,i in enumerate(I)];R.save(OUT/f'fit_{st}_{w}x{h}.jpg',quality=85);BAD.extend(E);E and print('  문제 오류',E);await cx.close()
  print('fit problems',len(BAD))
if __name__=='__main__':asyncio.run(main())
