"""안정성 점검: 실제 배포처럼 http로 열어서(파일 주소면 WebGL 그림·소리가 막혀 안 보이는 길이 있음)
1) 전체 훑기(sweep.py 순서)를 돌리며 없는 파일(404)·불러오기 실패·콘솔 경고까지 모음
2) WebGL 3D가 몇 개 남아 있는지(폰은 동시에 쓸 수 있는 수가 적음)
3) 저장값에 NaN·Infinity가 생겼는지
4) 저장이 깨졌을 때(이상한 글자) 게임이 멈추지 않는지
5) 30일 동안 안 켰다가 켰을 때(오프라인 보상) 숫자가 이상하지 않은지
사용: python3 tools/tests/stab.py   · 마지막 줄 'stab problems N'"""
import asyncio,sys,json,re,pathlib,threading,http.server,functools,socketserver
HERE=pathlib.Path(__file__).resolve().parent;ROOT=HERE.parents[1]
sys.path.insert(0,str(HERE));sys.path.insert(0,str(ROOT/'tools'/'agent'))
from playwright.async_api import async_playwright
import _common,sweep,shots
PORT=8799
class Q(http.server.SimpleHTTPRequestHandler):
    def log_message(self,*a):pass
def serve():
    socketserver.TCPServer.allow_reuse_address=True
    s=socketserver.ThreadingTCPServer(('127.0.0.1',PORT),functools.partial(Q,directory=str(ROOT)));threading.Thread(target=s.serve_forever,daemon=True).start();return s
_page=_common.page
def hpage(expose='',name='page.html'):
    u=_page(expose,name);f=pathlib.Path(u[7:]);f.write_text(f.read_text().replace('<base href="'+ROOT.as_uri()+'/">','<base href="http://127.0.0.1:%d/">'%PORT))
    return 'http://127.0.0.1:%d/%s'%(PORT,f.relative_to(ROOT).as_posix())
sweep.page=hpage
ALLGL="__GLS.map(x=>(x.c.isContextLost()?'lost ':'live ')+x.at.replace(/https?:[^ )]*[/][a-z_-]+[.]html:/g,'L').slice(0,110))"
GLHOOK=r"""(()=>{const L=window.__GLS=[];const g=HTMLCanvasElement.prototype.getContext;HTMLCanvasElement.prototype.getContext=function(t,...a){const c=g.call(this,t,...a);if(c&&/webgl/.test(t)&&!L.some(x=>x.c===c)){const n=L.filter(x=>!x.c.isContextLost()).length+1;if(n>(window.__GLPEAK||0))window.__GLPEAK=n;}if(c&&/webgl/.test(t)&&!L.some(x=>x.c===c))L.push({c,cv:this,at:new Error().stack.split('\n').slice(2,9).filter(l=>!/three\.min/.test(l)).slice(0,3).join(' < ')});return c;};
window.__GLLIVE=()=>L.filter(x=>!x.c.isContextLost()).map(x=>({on:x.cv.isConnected,at:x.at.replace(/https?:[^ )]*\/(index|stab_c|sweep_[a-z-]+)\.html:/g,'L').replace(/\s+/g,' ').slice(0,220)}));
window.__BAD=()=>{const out=[];const walk=(o,p,d)=>{if(d>6||!o||typeof o!=='object')return;for(const k in o){const v=o[k];if(typeof v==='number'&&!isFinite(v))out.push(p+'.'+k+'='+v);else if(v&&typeof v==='object')walk(v,p+'.'+k,d+1);}};
 for(let i=0;i<localStorage.length;i++){const k=localStorage.key(i);if(!/^(trypanon|tp-)/.test(k))continue;let v;try{v=JSON.parse(localStorage.getItem(k));}catch(e){continue;}walk(v,k,0);}return out;};})();"""
class B:
    def __init__(s,b,probs,notes):s.b,s.probs,s.notes=b,probs,notes
    async def new_page(s,**kw):
        pg=await s.b.new_page(**kw);s.pg=pg;await pg.add_init_script(GLHOOK)
        def resp(r):
            if r.status>=400 and '127.0.0.1' in r.url:s.probs.append(f'없는 파일 {r.status}: {r.url.split(str(PORT))[-1]}')
        pg.on('response',resp)
        pg.on('requestfailed',lambda r:'127.0.0.1' in r.url and 'favicon' not in r.url and s.probs.append(f'불러오기 실패: {r.url.split(str(PORT))[-1]} {r.failure}'))
        pg.on('console',lambda m:m.type=='warning' and not any(x in m.text for x in ('GPU stall','swiftshader','WebGL','three.module','Automatic fallback','SwiftShader','preload')) and s.notes.append('경고: '+m.text[:160]))
        orig=pg.close
        async def close():
            try:
                live=await pg.evaluate('__GLLIVE()');pk=await pg.evaluate('window.__GLPEAK||0');s.notes.append(f'peak {pk}')
                if pk>=8:s.probs.append(f'WebGL 동시 {pk}개(폰 한도 8 근처)')
                if '--v' in sys.argv:print('peak',pk,await pg.evaluate(ALLGL))
                bad=await pg.evaluate('__BAD()')
                s.notes.append(f'WebGL 살아 있음 {len(live)}개 (화면에 붙은 것 {sum(x["on"] for x in live)})');'--v' in sys.argv and print(live)
                for x in live:
                    if not x['on'] and not re.search(r'Shot|thumb|liveMount',x['at']):s.probs.append('떨어진 WebGL이 안 정리됨: '+x['at'])  # 스냅샷용 화면 밖 렌더러(하나를 계속 다시 씀)는 정상
                for x in bad[:8]:s.probs.append('저장값 이상: '+x)
            except Exception as e:s.probs.append('마무리 검사 실패 '+str(e)[:100])
            await orig()
        pg.close=close;return pg
async def corrupt(b,probs):
    """깨진 저장·아주 오래된 저장으로 켜 보기"""
    cases={'깨진 저장':"for(const k of ['trypanon-save-v1','tp-oil','tp-hell','tp-inf','tp-estate'])localStorage.setItem(k,'{\"money\":');",
           '이상한 값':"localStorage.setItem('trypanon-save-v1',JSON.stringify({money:'abc',depth:null,dl:-5,story:true,last:Date.now()+9e9}));localStorage.setItem('tp-oil','[]');localStorage.setItem('tp-hell','5');",
           '30일 만에':"localStorage.setItem('trypanon-save-v1',JSON.stringify({money:5e6,depth:40000,dl:25,story:true,wardSeen:1,last:Date.now()-30*864e5,t:Date.now()-30*864e5}));"}
    for name,js in cases.items():
        pg=await b.new_page(viewport={'width':390,'height':844});errs=[]
        pg.on('pageerror',lambda e:errs.append(str(e)[:160]));await pg.add_init_script(GLHOOK)
        await _common.prep(pg);await pg.add_init_script("if(!sessionStorage.getItem('x')){sessionStorage.setItem('x',1);localStorage.setItem('tp-tut','done');"+js+"}")
        await pg.goto(hpage(sweep.J,'stab_c.html'));await pg.wait_for_timeout(2500)
        try:await pg.dispatch_event('#tStart','click')
        except Exception:pass
        await pg.wait_for_timeout(800)
        for js2 in ["__W.show('bore')","__W.show('map')","__A.oil()","__W.close()","__A.hell(1)","__W.close()","__A.inf()","__W.close()"]:
            try:await pg.evaluate(js2)
            except Exception as e:errs.append('실행 실패 '+js2+' '+str(e)[:100])
            await pg.wait_for_timeout(400)
        ok=await pg.evaluate("!!document.querySelector('#v-map')&&typeof S==='undefined'?1:1")
        bad=await pg.evaluate('__BAD()')
        for e in errs[:5]:probs.append(f'[{name}] {e}')
        for x in bad[:5]:probs.append(f'[{name}] 저장값 이상: {x}')
        print(f'{name:8} 오류 {len(errs)} · 이상값 {len(bad)}')
        await pg.close()
MONKEY=r"""(n=>{let s=n*7919+13;const R=()=>{s=(s*16807)%2147483647;return s/2147483647;};
 const NO=/초기화|모두|삭제|리셋|reset|로그아웃|내보내|가져오|구매하기|결제|공유|github|http/i;
 const vis=e=>{if(e.disabled||e.offsetParent===null)return false;const r=e.getBoundingClientRect();if(r.width<4||r.height<4||r.bottom<0||r.top>innerHeight)return false;const t=document.elementFromPoint(r.left+r.width/2,r.top+r.height/2);return t&&(t===e||e.contains(t));};
 const c=[...document.querySelectorAll('button,[data-act],[data-hl],[data-ol],[data-inf],[role=button],a[href^="#"],.tab,[onclick]')].filter(e=>vis(e)&&!NO.test((e.textContent||'')+(e.getAttribute('aria-label')||'')+(e.dataset&&JSON.stringify(e.dataset))));
 if(!c.length)return '';const e=c[Math.floor(R()*c.length)];const lbl=(e.id?'#'+e.id+' ':'')+(e.textContent||'').trim().slice(0,18);e.dispatchEvent(new MouseEvent('click',{bubbles:true,cancelable:true,clientX:1,clientY:1}));return lbl;})"""
async def monkey(b,probs,seed,clicks=260):
    st=('kr','kr','jp','cn')[seed%4] # v685 일본·중국도
    pg=await b.new_page(viewport={'width':390,'height':844},has_touch=True);errs=[];last=[]
    pg.on('pageerror',lambda e:errs.append(str(e)[:160]+' ← '+' / '.join(last[-4:])))
    pg.on('dialog',lambda d:asyncio.ensure_future(d.dismiss()))
    await pg.add_init_script(GLHOOK);await _common.prep(pg,{'money':9e9,'depth':300000,'dl':60,'story':1,'jstory':1,'wardSeen':1})
    await pg.add_init_script("localStorage.setItem('tp-tut','done');localStorage.setItem('tp-nathint','9');localStorage.setItem('tp-jptest','1');localStorage.setItem('tp-cntest','1');"+("if(!sessionStorage.getItem('st')){sessionStorage.setItem('st',1);localStorage.setItem('tp-stage','%s');localStorage.setItem('trypanon-save-%s',localStorage.getItem('trypanon-save-v1'));}"%(st,st) if st!='kr' else ''))
    await pg.goto(hpage(sweep.J,'stab_m.html'));await pg.wait_for_timeout(1500)
    try:await pg.dispatch_event('#tStart','click')
    except Exception:pass
    for i in range(clicks):
        try:l=await pg.evaluate(MONKEY+"(%d)"%(seed*1000+i));last.append(l)
        except Exception as e:
            if 'context' not in str(e):errs.append('클릭 실패 '+str(e)[:100]);break
            await pg.wait_for_timeout(2500) # v685 나라 이동·언어 바꾸기로 다시 켜진 것: 이어서 누름
            try:await pg.evaluate("document.querySelector('#tStart').click()")
            except Exception:pass
        await pg.wait_for_timeout(120)
        if i%60==59:
            try:await pg.evaluate("__W.close();__W.show(['map','bore','craft','store','land'][%d%%5])"%(i//60))
            except Exception:pass
    await pg.wait_for_timeout(2500);pk=await pg.evaluate('window.__GLPEAK||0');bad=await pg.evaluate('__BAD()')
    for e in errs[:8]:probs.append(f'[막 누르기 {seed}] {e}')
    for x in bad[:5]:probs.append(f'[막 누르기 {seed}] 저장값 이상: {x}')
    if pk>=8:probs.append(f'[막 누르기 {seed}] WebGL 동시 {pk}개')
    print(f'막 누르기 {seed}({st}): 오류 {len(errs)} · WebGL 최대 {pk} · 누른 것 {len(set(last))}종',flush=True)
    if '--v' in sys.argv:print(sorted(set(last))[:80])
    await pg.close()
async def landsnap(b,probs):
    """v654: 지난번 내 땅 그림이 저장돼 있어도 3D 화면이 가려지지 않는지, 다시 열 때 도시를 새로 짓지 않는지"""
    pg=await b.new_page(viewport={'width':390,'height':844});await _common.prep(pg)
    await pg.add_init_script("localStorage.setItem('tp-tut','done');for(const k of ['kr','jp','cn'])localStorage.setItem('tp-estshot-'+k,'data:image/gif;base64,R0lGODlhAQABAIAAAAAAAP///ywAAAAAAQABAAACAUwAOw==')")
    try:
        await pg.goto(hpage(sweep.J+shots.HOOK,'stab_l.html'));await pg.wait_for_timeout(1500);await pg.evaluate("__A.estate(10)")
        await pg.wait_for_function("()=>{const h=document.getElementById('estWorld');return h&&!h.dataset.booting&&h.querySelector('canvas')}",timeout=90000);await pg.wait_for_timeout(2500)
        if await pg.evaluate("!!document.querySelector('.est-snap')"):probs.append('[내 땅] 지난번 그림이 3D 화면 위에 남아 있음')
        await pg.evaluate("window.__c=document.querySelector('#estWorld canvas');__W.show('map')");await pg.wait_for_timeout(500);await pg.evaluate("__W.show('land')");await pg.wait_for_timeout(500)
        if not await pg.evaluate("window.__c===document.querySelector('#estWorld canvas')"):probs.append('[내 땅] 다시 열 때 도시를 새로 지음(느림)')
    except Exception as e:probs.append('[내 땅] 검사 실패 '+str(e)[:120])
    await pg.close()
async def main():
    srv=serve();probs=[];notes=[]
    async with async_playwright() as p:
        b=await p.chromium.launch(args=_common.GL);bw=B(b,probs,notes)
        for name,(save,stage) in [x for x in sweep.SAVES.items() if not [a for a in sys.argv[1:] if not a.startswith('--')] or x[0] in sys.argv[1:]]:
            errs=[];n0=len(probs);await sweep.one(bw,name,save,stage,errs);probs+=errs
            print(f'{name:10} 문제 {len(probs)-n0} · {notes[-1] if notes else ""}',flush=True)
        if '--nc' not in sys.argv:await corrupt(b,probs);await landsnap(b,probs)
        if '--nm' not in sys.argv:
            for sd in ([int(a[7:]) for a in sys.argv if a.startswith('--seed=')] or (1,2,3,4)):await monkey(b,probs,sd)
        await b.close()
    srv.shutdown()
    seen=[];[seen.append(e) for e in probs if e not in seen]
    ns=[];[ns.append(e) for e in notes if e not in ns and e.startswith('경고')]
    for e in seen[:30]:print('  ',e)
    for e in ns[:10]:print('   (참고)',e)
    print('stab problems',len(seen))
if __name__=="__main__":asyncio.run(main())
