#!/usr/bin/env python3
"""미니게임만 켜서 눌러 보는 도구(v679). 사용: python3 tools/agent/mini.py jp|kr|cn [가로x세로] [ko|en|ja] [--slow] [--hub]  →  tools/tests/out/mini_<나라>_<번호>.png + 한 장으로 mini_<나라>.png"""
import asyncio,sys,json,pathlib
ROOT=pathlib.Path(__file__).resolve().parents[2];sys.path[:0]=[str(ROOT/'tools'/'tests'),str(ROOT/'tools'/'agent')];OUT=ROOT/'tools'/'tests'/'out'
from playwright.async_api import async_playwright
import _common,shots,sweep
from PIL import Image
KEY={'kr':'trypanon-save-v1','jp':'trypanon-save-jp','cn':'trypanon-save-cn'}
A=sys.argv[1:];st=A[0];SZ=[tuple(map(int,a.split('x'))) for a in A if 'x' in a] or [(390,793)];LG=[a for a in A if a in('ko','en','ja')] or ['ko'];SLOW='--slow' in A
FPS="(ms)=>new Promise(r=>{let n=0,m=0,t0=performance.now(),l=t0;const f=t=>{n++;m=Math.max(m,t-l);l=t;t-t0<ms?requestAnimationFrame(f):r([+(n/(t-t0)*1000).toFixed(1),Math.round(m)])};requestAnimationFrame(f)})"
async def main():
  async with async_playwright() as p:
    b=await p.chromium.launch(args=_common.GL)
    for w,h in SZ:
     for lg in LG:
      cx=await b.new_context(viewport={'width':w,'height':h},device_scale_factor=2,has_touch=True,is_mobile=True);pg=await cx.new_page();E=[]
      pg.on('pageerror',lambda e:E.append(str(e)[:300]+' '+(e.stack or '')[:300]));await _common.prep(pg)
      sv=json.dumps({'money':9e9,'depth':1.4e6,'dl':62,'story':True,'jstory':1,'wardSeen':1,'mode':'normal'})
      url=_common.page(sweep.J+shots.HOOK+"window.__E=s=>eval(s);",f'mini_{st}.html');await pg.goto(url);await pg.evaluate("__E('saveLock=1')")
      await pg.evaluate("([k,s,st,l])=>{for(const [a,b] of [['tp-tut','done'],['tp-nathint','9'],['tp-jptest','1'],['tp-cntest','1'],['tp-stage',st],['tp-lang',l],[k,s]])localStorage.setItem(a,b)}",[KEY[st],sv,st,lg])
      await pg.goto(url);await pg.wait_for_timeout(1300);await pg.dispatch_event('#tStart','click');await pg.wait_for_timeout(1500);await pg.evaluate("document.querySelectorAll('.pickin').forEach(e=>e.parentElement.hidden=true)");await pg.evaluate("__E('S.unl=REG.map(r=>r.id)')")
      F=[]
      async def snap():
        f=str(OUT/f'mini_{st}_{len(F)}.png');await pg.screenshot(path=f);F.append(f)
      ev=lambda s:pg.evaluate("s=>__E(s)",s)
      async def hold(sel,ms):
        q=await pg.locator(sel).bounding_box();await pg.mouse.move(q['x']+q['width']/2,q['y']+q['height']/2);await pg.mouse.down();await pg.wait_for_timeout(ms);await pg.mouse.up()
      if SLOW:c=await cx.new_cdp_session(pg);await c.send('Emulation.setCPUThrottlingRate',{'rate':4})
      if '--hub' in A:  # v681 지도 바로 가기 → 미니게임 창 → 게임 → 목록
        await hub(pg,ev,snap,st)
      else:await globals()[st](pg,ev,snap,hold)
      if SLOW:print('느린 폰 fps·가장 긴 멈춤:',await pg.evaluate(FPS,3000))
      ims=[Image.open(f).convert('RGB') for f in F];R=Image.new('RGB',(len(ims)*(w+8),h));[R.paste(i.resize((w,h)),(k*(w+8),0)) for k,i in enumerate(ims)];o=OUT/(f'mini_{st}.png' if (w,h)==(390,793) and lg=='ko' else f'mini_{st}_{w}x{h}_{lg}.png');R.save(o);print(o,'오류',len(E),E[:3]);await cx.close()
async def jp(pg,ev,snap,hold):
  await ev('pkOpen()');await pg.wait_for_timeout(900);await snap()
  for i in range(4):await hold('#pkHold',700);await pg.wait_for_timeout(300)
  await pg.mouse.down();await pg.wait_for_timeout(500);await snap();await pg.mouse.up()
  await ev("pk.sp=null;pk.q=[{k:'jack',r:[7,7,7]}]");await pg.wait_for_timeout(2300);await snap();await pg.wait_for_timeout(2300);await snap()
  await pg.wait_for_timeout(2200);await hold('#pkHold',600);await pg.wait_for_timeout(1200);await snap()
  if SLOW:return
  await ev("pk.balls=0;pk.fev=null;pk.q=[];pk.sp=null;pk.fly=[]");await pg.wait_for_timeout(2500);await snap()
async def kr(pg,ev,snap,hold):
  await ev('ytOpen()');await pg.wait_for_timeout(900);await snap()
  await ev("yt.H[0]={n:8,r:'o'};yt.H[1]={n:5,r:'o'};yt.D[0].n=11;ytRoll=()=>3;Math.random_=0");await pg.click('#ytGo');await pg.wait_for_timeout(560);await snap();await pg.wait_for_timeout(1000);await snap()
  await ev("ytGo(yt.opt.find(o=>o.p[o.p.length-1]===11))");await pg.wait_for_timeout(950);await snap();await pg.wait_for_timeout(1500);await snap()
  if SLOW:return
  await ev("yt.left=0;yt.st='aim';yt.at=yt.t-2");await pg.wait_for_timeout(900);await snap()
async def cn(pg,ev,snap,hold):
  await ev('mjOpen()');await pg.wait_for_timeout(420);await snap();await pg.wait_for_timeout(900);await snap()
  for k in range(5):await ev("(()=>{const P=mjPairs()[0];if(P){mjTap(P[0]);mjTap(P[1]);}})()");await pg.wait_for_timeout(250)
  await snap();await ev("(()=>{const P=mjPairs()[0];mjTap(P[0]);})()");await pg.click('#mjHint');await pg.wait_for_timeout(350);await snap()
  if SLOW:return
  await pg.click('#mjShuf');await pg.wait_for_timeout(180);await snap();await ev("mj.left=15");await pg.wait_for_timeout(700)
  await ev("mj.t=mj.t.map(()=>null);mj.pairs=18;mj.left=31;mjEnd(true)");await pg.wait_for_timeout(700);await snap();await pg.wait_for_timeout(2400);await snap()
async def hub(pg,ev,snap,st):
  await pg.wait_for_timeout(1500);await snap();await pg.click('#mapQuick [data-mqt]');await pg.wait_for_timeout(500);await snap()
  await pg.click('#mapQuick [data-mq=game]');await pg.wait_for_timeout(700);await snap();await pg.click('[data-g=slot]');await pg.wait_for_timeout(700);await snap()
  for i in range(2):
    if not await ev("$('#mgame').hidden"):await pg.click('#mgBack');await pg.wait_for_timeout(300)
  await snap();await pg.click('[data-g=drill]');await pg.wait_for_timeout(1200);await snap();await pg.click('#ghBack');await pg.wait_for_timeout(300);await pg.click('[data-g=gacha]');await pg.wait_for_timeout(900);await snap();await pg.click('#ghBack');await pg.wait_for_timeout(300)
  print('드릴 타이밍에서 뒤로 →',await ev("gh.v"),'· 뒤로 단추 숨김',await ev("$('#ghBack').hidden"));await pg.click('#ghClose');await pg.click('#gameBtn');await pg.wait_for_timeout(500);await snap()
  await ev("(()=>{const e=$('#ghub .dsheet');e.scrollTop=e.scrollHeight;})()");await pg.wait_for_timeout(300);await snap();print('선물 상자에 게임 줄',await ev("document.querySelectorAll('#ghBody [data-g=games],#ghBody [data-g=slot],#ghBody [data-g=drill]').length"),'개')
if __name__=='__main__':asyncio.run(main())
