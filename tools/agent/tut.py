#!/usr/bin/env python3
"""처음 안내(튜토리얼)를 새 저장으로 처음부터 끝까지 실제로 눌러 보는 도구(v681). 단계마다 찍어 한 장으로: tools/tests/out/tut_<나라>_<크기>_<말>.png
사용: python3 tools/agent/tut.py [kr jp cn] [390x793 360x640] [ko en ja]"""
import asyncio,sys,json,pathlib
ROOT=pathlib.Path(__file__).resolve().parents[2];sys.path[:0]=[str(ROOT/'tools'/'tests'),str(ROOT/'tools'/'agent')];OUT=ROOT/'tools'/'tests'/'out'
from playwright.async_api import async_playwright
import _common,shots,sweep
from PIL import Image
KEY={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'};A=sys.argv[1:]
ST=[a for a in A if a in KEY] or ['kr'];SZ=[tuple(map(int,a.split('x'))) for a in A if 'x' in a] or [(390,793)];LG=[a for a in A if a in('ko','en','ja')] or ['ko']
async def main():
  async with async_playwright() as p:
    b=await p.chromium.launch(args=_common.GL)
    for st in ST:
     for w,h in SZ:
      for lg in LG:
        cx=await b.new_context(viewport={'width':w,'height':h},device_scale_factor=1.5,has_touch=True,is_mobile=True);pg=await cx.new_page();E=[];F=[]
        pg.on('pageerror',lambda e:E.append(str(e)[:250]));await _common.prep(pg);url=_common.page(sweep.J+shots.HOOK+"window.__E=s=>eval(s);",'tut.html');await pg.goto(url);await pg.evaluate("__E('saveLock=1')")
        sv=json.dumps({'money':300,'depth':120,'dl':1,'story':True,'jstory':1,'wardSeen':1,'mode':'normal'})
        await pg.evaluate("([k,s,st,l])=>{localStorage.clear();for(const [a,b] of [['tp-nathint','9'],['tp-jptest','1'],['tp-cntest','1'],['tp-stage',st],['tp-lang',l],[k,s]])localStorage.setItem(a,b)}",[KEY[st],sv,st,lg])
        await pg.goto(url);await pg.wait_for_timeout(1300);await pg.dispatch_event('#tStart','click');await pg.wait_for_timeout(1500);await pg.evaluate("document.querySelectorAll('.pickin').forEach(e=>e.parentElement.hidden=true)")
        ev=lambda s:pg.evaluate("s=>__E(s)",s);n=await ev("tutStart(true);TUTS.length");last=-1;same=0
        while await ev("!!TUT") and same<14:
          i=await ev("TUT.i");same=same+1 if i==last else 0
          if i!=last:
            await pg.wait_for_timeout(900)
            if await ev("TUT&&TUT.i")!=i:last=i;continue
            f=str(OUT/f'tut1_{len(F):02d}.png');await pg.screenshot(path=f);F.append(f);last=i
            if await ev("$('#tut').classList.contains('off')"):print(f'  {i+1}단계: 말풍선이 숨어 있음')
          if await pg.is_visible('#tut .tutgo'):await pg.tap('#tut .tutgo')
          else:
            r=await ev("(()=>{const e=$('#tut .tutring').getBoundingClientRect();return [e.left+e.width/2,e.top+e.height/2,e.height]})()")
            if r[2]>300:await ev("(document.querySelector('.node.land')||document.querySelector('.node')).dispatchEvent(new MouseEvent('click',{bubbles:true}))")
            else:await pg.touchscreen.tap(r[0],r[1])
          await pg.wait_for_timeout(700)
        done=await ev("!TUT&&tutDone()");print(st,f'{w}x{h}',lg,f'단계 {len(F)}/{n}','끝까지 감' if done else f'★ {last+1}단계에서 멈춤','오류',len(E),E[:2])
        I=[Image.open(f).convert('RGB').resize((w*3//4,h*3//4),Image.LANCZOS) for f in F];c=5;R=Image.new('RGB',(c*(w*3//4+6),((len(I)+c-1)//c)*(h*3//4+6)))
        for k,m in enumerate(I):R.paste(m,(k%c*(m.width+6),k//c*(m.height+6)))
        R.save(OUT/f'tut_{st}_{w}x{h}_{lg}.png');await cx.close()
asyncio.run(main())
