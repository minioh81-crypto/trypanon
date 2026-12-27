"""번역 빠짐 찾기(v693): 영어(en)나 일본어(ja)로 네 저장(한국 보통·하드·일본·중국)의 모든 화면을 열어, 번역한 뒤에도 한글이 남은 문구를 모두 찾는다(잠깐 뜨는 알림·캔버스 글씨 포함).
사용: python3 tools/tests/lang.py [en|ja] [kr-normal kr-hard jp cn] · 약 2분 반 · 마지막 줄 'lang problems N'"""
import asyncio,sys,json,re,pathlib
H=pathlib.Path(__file__).resolve().parent;sys.path[:0]=[str(H),str(H.parent/'agent')]
from playwright.async_api import async_playwright
import _common
s=_common.SRC.read_text();a="C.set(t,o);return o;};";assert s.count(a)==1
s=s.replace(a,"C.set(t,o);if(depth===0)(window.__ALL=window.__ALL||{})[t]=1;if(depth===0&&HG.test(o))(window.__KO=window.__KO||{})[t]=o;return o;};")
P=_common.OUT/'src_lang.html';P.write_text(s);_common.SRC=P
import sweep,stab
AL=set();LG=sys.argv[1] if len(sys.argv)>1 else 'en';ST=sys.argv[2:] or ['kr-normal','kr-hard','jp','cn'];ALL={}
MORE=r"""(()=>{const E=s=>{try{return __E(s)}catch(e){console.log('EE '+s.slice(0,40)+' '+e.message)}};window.__STEP=[
 "S.unl=REG.map(r=>r.id);for(const r of REG)S.res[r.res]=123456;for(const r of RELICS)S.relic[r.id]=S.relic[r.id]||3;for(const l of LANDMARKS)S.lm&&(S.lm[l.id]=[0,1,2,3,4]);show('shop')",
 "for(const r of REG){openRegion(r.id);document.querySelectorAll('#region details').forEach(e=>e.open=true);}","$('#rClose')?.click();$('#region').hidden=true",
 "for(const k of ['sex','hero','dskin','hair','hat','outfit','item']){$('#ward').hidden&&__W.openWard();wTab=k;renderWard();}","$('#ward').hidden=true;openStats()","document.querySelectorAll('#statDlg .st-tabs button').forEach(b=>b.click())","$('#statDlg').hidden=true;$('#menuBtn').click()","$('#menu').hidden=true;$('#careerStrip .crs-main').click()","careerTreeOpen()","$('#crTree').hidden=true;$('#careerDlg').hidden=true;__W.ghOpen()","$('#ghub [data-g=ach]').click()","gh.v='gacha';ghRender()","gh.v='drill';gh.dt=null;ghRender()","ghOpen('games')","$('#ghub').hidden=true;renderGal();$('#gal').hidden=false","$('#gal').hidden=true;window.__tourOpen()","(document.querySelector('#stgSheet').closest('section')||document.querySelector('#stgSheet')).hidden=true;$('#mRec').click()","openStory()","document.querySelectorAll('#story,#recDlg,#menu').forEach(e=>e.hidden=true)",
 "__A.inf();$('#ifStgPop').hidden=false;infPopR('card')","infPopR('goal')","$('#ifStgB').click()","$('#ifTtlB').click()","for(const k in INF_TK){infTtk=k;$('#ifStg').innerHTML=infTtlHTML()}","for(const t of ['up','dr','map','sk']){infTab=t;infRender()}","infClose();__A.hell(3)","for(const t of ['sum','stat','uniq','ct'])hlFxOpen(t)","$('#hlFxDlg').hidden=true;hlCodex()","__W.close()"];window.__RUN=i=>E(window.__STEP[i]);return window.__STEP.length})()"""
async def main():
    async with async_playwright() as p:
        b=await p.chromium.launch(args=_common.GL)
        real=b.new_page
        for name in ST:
            pgs=[]
            async def np(**k):
                pg=await real(**k);pgs.append(pg);await pg.add_init_script(f"localStorage.setItem('tp-lang','{LG}');localStorage.setItem('tp-jptest','1');localStorage.setItem('tp-cntest','1')");oc=pg.close
                async def cl():
                    try:
                        n=await pg.evaluate(MORE)
                        for i in range(n):
                            await pg.evaluate("i=>__RUN(i)",i);await pg.wait_for_timeout(450)
                    except Exception as e:print('more',str(e)[:200])
                    d=await pg.evaluate("window.__KO||{}");AL.update(await pg.evaluate("Object.keys(window.__ALL||{})"))
                    for k,v in d.items():ALL.setdefault(k,(v,name))
                    await oc()
                pg.close=cl;return pg
            class B:new_page=staticmethod(np)
            er=[];sv,st=sweep.SAVES[name];J0=sweep.J
            sweep.page=lambda j,n:_common.page(j+"window.__E=s=>eval(s);",'dyn_'+n)
            await sweep.one(B,name,sv,st,er);print(name,len(ALL),len(er),flush=True)
        await b.close()
    R=[(v[1],k,v[0]) for k,v in ALL.items() if k!='한국어']
    for r in R[:60]:print('  ','\t'.join(r).replace('\n','⏎')[:220])
    print('lang problems',len(R))
asyncio.run(main())
