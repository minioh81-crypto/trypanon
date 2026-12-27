#!/usr/bin/env python3
"""전체 화면 자동 점검(v667): 숨은 창까지 하나씩 열어 화면 폭 여러 개에서 잘린 글자(…)·화면 밖으로 나간 것·깨진 그림·빈 화면을 찾는다.
사용: python3 tools/agent/audit.py [폭x높이,…] [언어] [kr|jp|cn]  (기본 360x640,390x793,430x932 ko) → tools/tests/out/audit_<폭>_<번호>.png (6장씩, 눈으로 볼 것) + 목록 출력"""
import asyncio,sys,json,pathlib
ROOT=pathlib.Path(__file__).resolve().parents[2];sys.path[:0]=[str(ROOT/'tools'/'tests'),str(ROOT/'tools'/'agent')];OUT=ROOT/'tools'/'tests'/'out'
from playwright.async_api import async_playwright
import _common,shots,sweep
from PIL import Image,ImageDraw,ImageFont,ImageStat
SZ=[tuple(map(int,s.split('x'))) for s in (sys.argv[1] if len(sys.argv)>1 else '360x640,390x793,430x932').split(',')];LG=sys.argv[2] if len(sys.argv)>2 else 'ko';ST=sys.argv[3] if len(sys.argv)>3 else 'kr';KEY='trypanon-save-'+(ST if ST!='kr' else 'v1') # v693 나라도 고름(jp·cn)
CHK=r"""()=>{const W=innerWidth,H=innerHeight,o=[],seen=new Set();const vis=e=>{const r=e.getBoundingClientRect();if(r.width<2||r.height<2||r.bottom<0||r.top>H)return null;const s=getComputedStyle(e);if(s.visibility==='hidden'||s.display==='none'||+s.opacity<.05)return null;return r;};
 const scr=e=>{for(let p=e.parentElement;p;p=p.parentElement){const s=getComputedStyle(p);if(/(auto|scroll)/.test(s.overflowX)&&p.scrollWidth>p.clientWidth+2)return true;}return false;};
 const top=e=>{const r=e.getBoundingClientRect(),x=Math.min(W-2,Math.max(1,r.left+r.width/2)),y=Math.min(H-2,Math.max(1,r.top+r.height/2)),t=document.elementFromPoint(x,y);return t&&(e===t||e.contains(t)||t.contains(e));};
 for(const e of document.querySelectorAll('body *')){if(e.closest('svg')&&e.tagName!=='svg'||e.classList.contains('ei'))continue;const tx=[...e.childNodes].some(n=>n.nodeType===3&&n.data.trim());const r=vis(e);if(!r)continue;
  if(e.tagName==='IMG'&&e.complete&&!e.naturalWidth&&top(e))o.push('깨진 그림 '+(e.getAttribute('src')||'').slice(-50));
  if(e.tagName==='BUTTON'&&top(e)){const S=window.__SA||[0,0],nm=(e.id?'#'+e.id:'')+' 「'+(e.textContent.trim().replace(/\s+/g,' ')||e.getAttribute('aria-label')||'').slice(0,24)+'」',add=q=>{if(!seen.has(q)){seen.add(q);o.push(q);}};if(S[0]&&r.top<S[0]-14&&r.top>-1&&!e.closest('.scroll'))add('노치에 가린 단추 '+nm);if(r.width<30||r.height<24)add('작은 단추 '+nm+' '+Math.round(r.width)+'x'+Math.round(r.height));}
  if(!tx)continue;if(!top(e))continue;const s=getComputedStyle(e),t=e.textContent.trim().replace(/\s+/g,' ').slice(0,46),id=(e.id?'#'+e.id:e.className&&e.className.baseVal===undefined?'.'+String(e.className).split(' ')[0]:e.tagName)+'<'+((e.parentElement&&(e.parentElement.id?'#'+e.parentElement.id:'.'+String(e.parentElement.className).split(' ')[0]))||'');
  if(window.__LG&&window.__LG!=='ko'&&!/한국어|시추왕/.test(t)){const own=[...e.childNodes].filter(n=>n.nodeType===3).map(n=>n.data).join(' ').trim();if(/[가-힣]/.test(own)&&!seen.has(own)){seen.add(own);o.push('한글 남음 「'+own.replace(/\s+/g,' ').slice(0,150)+'」');}}
  let k='';if(s.overflowX!=='visible'&&!/(auto|scroll)/.test(s.overflowX)&&e.scrollWidth>e.clientWidth+1&&e.clientWidth>0)k='잘린 글자';else if((r.right>W+2||r.left<-2)&&!scr(e))k='화면 밖';else if(s.overflowY==='hidden'&&e.scrollHeight>e.clientHeight+3&&e.clientHeight>0&&s.webkitLineClamp==='none')k='아래 잘림';
  if(k){const q=k+' '+id+' 「'+t+'」';if(!seen.has(q)){seen.add(q);o.push(q);}}}return o;}"""
async def one(b,W,H,all_):
  cx=await b.new_context(viewport={'width':W,'height':H},device_scale_factor=2,has_touch=True,is_mobile=True);pg=await cx.new_page();errs=[];pg.on('pageerror',lambda e:errs.append(str(e)[:200]));await _common.prep(pg);T,B=(59,34) if W>=390 else (0,0);cd=await cx.new_cdp_session(pg) # v685 노치·아래 여백
  sv=json.dumps({'money':8.8e9,'depth':3.2e6,'dl':88,'story':True,'jstory':1,'wardSeen':1,'storySeen':1,'mode':'hard','own':['sex:yi','sex:yi2','sex:kim'],'name':'시추왕'})
  await pg.add_init_script(f"if(!localStorage.getItem('{KEY}')){{localStorage.setItem('tp-tut','done');localStorage.setItem('tp-lang','{LG}');localStorage.setItem('tp-stage','{ST}');localStorage.setItem('tp-nathint','9');localStorage.setItem('tp-jptest','1');localStorage.setItem('tp-cntest','1');localStorage.setItem('{KEY}',{json.dumps(sv)})}}")
  await pg.goto(_common.page(sweep.J+shots.HOOK+"window.__E=s=>eval(s);",f'audit_{W}.html'));await cd.send('Emulation.setSafeAreaInsetsOverride',{'insets':{'top':T,'bottom':B}});await pg.evaluate('([t,l])=>{window.__SA=t;window.__LG=l}',[[T,B],LG]);await pg.wait_for_timeout(1300);F=[]
  E=lambda s:pg.evaluate('s=>{try{return __E(s)}catch(e){return "ERR "+e.message}}',s)
  async def snap(n,ms=700,js=None):
    await E("PWR.act=performance.now();PWR.auto=false")
    if js:
      r=await E(js)
      if isinstance(r,str) and r.startswith('ERR'):print(f'  [{n}] 열기 실패 {r[:90]}')
    await pg.wait_for_timeout(ms);f=str(OUT/f'aud1_{W}_{len(F):02d}.png');await pg.screenshot(path=f);F.append((n,f))
    for q in await pg.evaluate(CHK):all_.setdefault(q,{}).setdefault(W,n)
    if ImageStat.Stat(Image.open(f).convert('L').resize((60,120))).stddev[0]<3:all_.setdefault('빈 화면 '+n,{})[W]=n
  CL="__W.close();for(const q of ['#careerDlg','#crTree','#recDlg','#nameDlg','#story','#news','#pick','#tmGate','#tmAl','#hlFxDlg','#hlCodex','#region','#gal','#deal'])$(q)&&($(q).hidden=true);$('#rClose')?.click()"
  await snap('타이틀',500);await pg.dispatch_event('#tStart','click');await pg.wait_for_timeout(1500)
  await E("S.unl=REG.map(r=>r.id);for(const r of REG)S.res[r.res]=123456;for(const r of RELICS)S.relic[r.id]=S.relic[r.id]||3;for(const l of LANDMARKS)S.lm&&(S.lm[l.id]=[0,1,2,3,4]);const h=hlLoad();h.hfU=1234;h.got=Array.from({length:40},(_,i)=>72-i);for(const n of h.got)h.sl[n]=3;h.ct=[72,40,30];hlSave();save()")
  await snap('지도',900,"show('map')");await snap('성전 알림',500,"tmLoad();TMS.n=0;TMS.left=300;tmSpot();tmAlert();tmMark()");await snap('성전 안내',500,"$('#tmAl').hidden=true;tmGate()")
  await snap('성전 시추',2300,"tmEnter()");await snap('성전 결과',1500,"tmShard(3);TMR.t=.01");await E("tmClose()")
  await snap('원정 창',800,"openRegion(REG[0].id)");await pg.evaluate("document.querySelectorAll('#region details,#rCard details').forEach(e=>e.open=true)");await snap('원정 창 펼침',400);await E(CL)
  await snap('원정 시추',1800,"openExp(REG[0]);startHere()");await E("show('map')")
  NAV=lambda v:f"document.querySelector('nav.tabs [data-tab={v}]').click()";await snap('본공',1400,NAV('bore'))
  for v,n in (('craft','제작'),('store','창고'),('shop','도감'),('invest','투자')):await snap(n,900,NAV(v));await snap(n+' 아래',500,"document.querySelectorAll('.view:not([hidden]) .scroll,.scroll').forEach(e=>{if(e.offsetParent)e.scrollTop=e.scrollHeight})")
  await snap('능력치',700,"openStats()");await snap('능력치 아래',400,"$('#statDlg .dsheet').scrollTop=9999;document.querySelectorAll('#statBody *').forEach(e=>{if(e.scrollHeight>e.clientHeight+20)e.scrollTop=9999})");await E(CL)
  await snap('메뉴',600,"$('#menuBtn').click()");await snap('메뉴 아래',400,"document.querySelectorAll('#menu .dsheet').forEach(e=>e.scrollTop=9999)");await E(CL)
  await snap('시추사 수첩',600,"careerProf().xp=300000;careerProf().job='bore';$('#careerStrip .crs-main').click()");await snap('수첩 아래',400,"$('#careerDlg .dsheet').scrollTop=9999");await snap('진급 트리',500,"careerTreeOpen()");await E("$('#crTree').hidden=true");await E(CL)
  for k,n in (('sex','옷장 주인공'),('hero','옷장 영웅'),('dskin','옷장 드릴'),('hair','옷장 헤어'),('hat','옷장 모자'),('outfit','옷장 의상'),('item','옷장 소품')):await snap(n,700,f"$('#ward').hidden&&__W.openWard();wTab='{k}';renderWard()")
  await E(CL);await snap('게임장',700,"__W.ghOpen()");await snap('게임장 아래',400,"document.querySelectorAll('#ghub .dsheet,#ghub .scroll,#ghBody').forEach(e=>e.scrollTop=9999)");await snap('업적',600,"$('#ghub [data-g=ach]').click()");await E(CL)
  await snap('캡슐',900,"__W.ghOpen();gh.v='gacha';ghRender()");await snap('드릴 타이밍',900,"gh.v='drill';gh.dt=null;ghRender()");await E(CL)
  await snap('미니게임 고르기',700,"ghOpen('games')");await E("$('#ghub').hidden=true")
  for o,c,n in {'jp':[('pkOpen()','pkClose();pk&&pkClose()','파친코')],'cn':[('mjOpen()','mjClose()','마작')]}.get(ST,[('ytOpen()','ytClose();yt&&ytClose()','윷놀이'),('mgOpen()','mgClose()','발굴기')]):await snap(n,1500,o);await E(c)
  await snap('박물관',1500,"window.__hm=1;renderGal();$('#gal').hidden=false");await E(CL);await snap('세계 투어',900,"window.__tourOpen()");await E("(document.querySelector('#stgSheet').closest('section')||document.querySelector('#stgSheet')).hidden=true");await E(CL)
  await snap('기록실',600,"$('#mRec').click()");await E(CL);await snap('이야기',900,"openStory()");await E(CL)
  await pg.evaluate("__A.inf()");await snap('무한 시추',1300)
  for m,n in (('card','행운 카드'),('goal','오늘의 목표')):await snap(n,500,f"$('#ifStgPop').hidden=false;infPopR('{m}')")
  await snap('무한 단계',600,"$('#ifStgPop').hidden=true;$('#ifStgB').click()");await snap('무한 칭호',600,"$('#ifStgPop').hidden=true;$('#ifTtlB').click()")
  await E("$('#ifStgPop').hidden=true")
  for t,n in (('up','무한 강화'),('dr','무한 드론'),('map','무한 원정'),('sk','무한 스킨')):await snap(n,700,f"infTab='{t}';infRender()");await snap(n+' 아래',400,"document.querySelectorAll('#infWin *').forEach(e=>{if(e.scrollHeight>e.clientHeight+40&&/auto|scroll/.test(getComputedStyle(e).overflowY))e.scrollTop=9999})")
  await E("infClose()");await pg.evaluate("__A.oil()");await E("OL.sea.z.forEach((z,i)=>{if(i<3){z.st='well';z.oil=1}else if(i<5)z.sc=1});OL.oil=98765;OL.cash=1.2e9;for(const k in OL.pr)OL.pr[k]=12345;olSel=4;olRender()")
  for t,n in (('sea','유전 탐사'),('drill','유전 시추'),('wells','유전 목록'),('ref','정유'),('up','유전 강화'),('ct','계약'),('base','심해 기지')):await snap(n,900,f"olTab='{t}';olRender()")
  await E("olClose()");await pg.evaluate("__A.hell(3)");await snap('지옥 보스',1500)
  for t in ('sum','stat','uniq','ct'):await snap('지옥 효과 '+t,400,f"hlFxOpen('{t}')")
  await E("$('#hlFxDlg').hidden=true");await snap('악마 도감',600,"hlCodex()");await E(CL)
  await pg.evaluate("__A.estate(10)")
  try:await pg.wait_for_function("()=>!document.getElementById('estWorld').dataset.booting",timeout=90000)
  except Exception:print('  내 땅 로딩 늦음')
  await snap('내 땅',5000)
  ft=ImageFont.load_default(30)
  import subprocess
  try:ft=ImageFont.truetype(subprocess.run("fc-list :lang=ko file | head -1 | cut -d: -f1",shell=True,capture_output=True,text=True).stdout.strip(),26)
  except Exception:pass
  w=430;h=round(H*w/W)
  for g in range(0,len(F),6):
    R=Image.new('RGB',(w*6+30,h+44),'#000');d=ImageDraw.Draw(R)
    for k,(n,f) in enumerate(F[g:g+6]):d.text((k*(w+6)+6,4),n,font=ft,fill='#ffd257');R.paste(Image.open(f).convert('RGB').resize((w,h),Image.LANCZOS),(k*(w+6),40))
    R.save(OUT/f'audit_{W}_{g//6:02d}.png')
  for _,f in F:pathlib.Path(f).unlink()
  print(f'{W}x{H} 화면 {len(F)} · 페이지 오류 {len(errs)}',errs[:5],flush=True);await cx.close()
async def main():
  A={}
  async with async_playwright() as p:
    b=await p.chromium.launch(args=_common.GL)
    for W,H in SZ:await one(b,W,H,A)
    await b.close()
  print('의심 목록',len(A))
  for q,v in A.items():print(' ',' '.join(f'{w}:{n}' for w,n in v.items())[:60],'|',q)
if __name__=='__main__':asyncio.run(main())
