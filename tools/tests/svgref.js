/* 색이 빠진 그림 찾기(v682): 보이는 SVG가 쓰는 색(url(#이름))이 없거나 숨은 창 안에 있으면 그 칸이 까맣게·투명하게 나옴 → 이름 겹침을 잡아냄 */
()=>{const M=new Map(),vis=e=>{if(!e||e.nodeType!==1)return true;if(M.has(e))return M.get(e);const v=getComputedStyle(e).display!=='none'&&vis(e.parentElement);M.set(e,v);return v;},D=new Map(),bad={};
for(const e of document.querySelectorAll('svg [fill^="url("],svg [stroke^="url("],svg [filter^="url("],svg [clip-path^="url("],svg [mask^="url("]'))for(const a of ['fill','stroke','filter','clip-path','mask']){const m=/^url\(["']?#([^"')]+)/.exec(e.getAttribute(a)||'');if(!m)continue;const id=m[1];if(!D.has(id)){const d=document.getElementById(id);D.set(id,!d?' 없음':vis(d)?'':' 숨은 창('+((d.closest('section[id]')||{}).id||'?')+')에 있음');}
 const w=D.get(id);if(w&&!bad[id]&&vis(e)&&e.getBoundingClientRect().width>0)bad[id]='#'+id+w+' ← '+((e.closest('section[id],[id]:not(svg *)')||{}).id||'?');}
return Object.values(bad);}
