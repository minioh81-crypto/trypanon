# 트리파논: 코어 버스터 (TRYPANON: CORE BUSTER) — AI 작업 규칙

Claude(CLAUDE.md)와 ChatGPT Codex가 **같이 쓰는 규칙 파일**이다. 규칙을 바꿀 땐 이 파일만 고친다.

모바일 방치형 시추 게임. 한 파일짜리 HTML 게임이고 GitHub Pages(gh-pages 브랜치)로 배포한다.
공개 주소: https://minioh81-crypto.github.io/trypanon/
대화는 한국어로, 짧고 쉽게. 그림·화면을 바꾸면 스크린샷으로 확인하고 보여 준다.

## 파일 구조
- `src/trypanon.html` — **게임 원본(여기만 고친다)**. `<style>` + 마크업 + `<script>` 한 덩어리(약 2만 줄, doctype/head 없음).
- `index.html` — 배포용. 원본에서 만든다(직접 고치지 않음): `python3 tools/build-index.py src/trypanon.html index.html`
- `tools/i18n/` — 영어·일본어 번역. `dict.tsv`(한국어\t영어\t일본어, `{}` = 숫자/이름 자리) → `python3 tools/i18n/build.py`
- `tools/tests/` — Playwright 테스트 `smoke.py`(보통·하드, 오류 0이어야 함), `sweep.py`(모든 화면 훑기), `stab.py`(안정성: http로 열어 훑기 + 없는 파일·WebGL 남음·NaN·깨진 저장·막 누르기), `endings.py`, `perf.py`, `slow.py`(18개 창을 하나씩 열어 여는 순간·그 뒤 속도, 절전은 꺼 둠), `late.py`(느린 통신에서 창을 열 때 늦게 뜨는 그림 찾기 → 새 창 그림은 `scPreload` 목록에 넣을 것). `fit.py`(노치 있는 폰·작은 폰에서 미니게임 창 단추가 잘리는지 · `--all` = 6가지 크기, check.py가 부름). `deep.py`(두 번 누르기·중간에 나가기·자정·시계 되돌리기·저장 공간 부족·3D 없이·큰 숫자·오래 켜 두기 메모리, 약 5분 · 크게 바꾼 뒤나 사용자가 깊은 검사를 부탁할 때). 결과는 `tools/tests/out/`(git 제외)
- `tools/agent/release.py` — 출시 한 번에(버전·번역·스모크·빌드·CHANGELOG·커밋·푸시)
- `tools/agent/check.py` — 출시 뒤 전체 점검(버그·리소스·지연). `--quick`은 스모크·리소스만
- `tools/agent/walk.py` — 눈으로 보는 점검(실제로 눌러 보고 화면 모음 찍기)
- `tools/agent/audit.py` — 숨은 창까지 66화면을 열어 잘린 글자·화면 밖·빈 화면 찾기(`360x640,390x793 ko|en|ja kr|jp|cn`, 결과 `tools/tests/out/audit_*.png`)
- `tools/scenes/` — 원정지 풍경 그리기(C 프로그램 `scenes.c` + `bake.py` → `assets/scene/`) · v670부터 1040x900 넓은 그림: 원정 창은 그 안 (0,365)~800x425만, 원정 시추·본공 땅 위 배경(`ROCK.view`)은 넓게 씀. `camp.webp` = 시추 현장 소품 · `oil_<바다>-all.webp`(800x1025) = 해양 유전 시추 배경(`olBand`)
- `tools/scenes/obj/` — 유물·재료 그림 그리기(SDF 광선 추적 `sdf.h`, 나라별 `kr.h`·`jp.h`·`cn.h`, 재료 `mat.h`, 목록 `list.h`; `glyph.py`→컴파일 `gcc -O3 -march=native -ffast-math -fopenmp relic.c -o relic -lm`→`final.py`) → 낱장, `pack.py`가 `assets/relic_kr|jp|cn.webp`·`assets/mat.webp` 한 장씩으로 묶음(순서표는 `REL_AT`·`MATN`)
- `tools/scenes/lm/` — 랜드마크 그리기(건물 부품 `kit.h`, 나라별 `kr.h`·`jp.h`·`cn.h`, 광안리 `gw.h`, 구도 `list.h`; `gen.py`가 정지 1장+회전 24장 → `pack.py`가 `assets/landmark/<id>.webp`, `life_<id>_a|_b.webp`(6칸×2줄)). 동상 4곳(이순신·세종·석굴암·러산)은 Tripo 그림 유지
- `tools/scenes/dt/` — 드릴 타이밍 지층 5종·쉼터 동굴(`strata.c` + `bake.py` → `assets/item/dt.webp` 한 장)
- `tools/scenes/hell/` — 72악마 그림 오리기·보스 전투 배경(README 참고) → `assets/hell/`(dNN 보스, `mini` 도감 모음, `arena0~3` 등급별 전투 배경)
- `tools/scenes/mini/` — 미니게임 판·낱개 그림(파친코 `pk`·윷놀이 `yut`·마작 `mj`; `mini.c` 판, `nk.c` 고양이·말·도깨비·윷가락·복주머니, `bake.py [pk yut mj]` → `assets/mini/`). **파친코 못(PKN)을 옮기면 `bake.py pk`로 다시 구울 것**(코드에서 자리를 뽑아 그림)
- `tools/agent/mini.py jp|kr|cn [360x640] [en|ja] [--slow] [--hub]` — 미니게임만 켜서 눌러 보고 찍기 · 밸런스 `tools/pachinko-sim.js`·`tools/yut-sim.js`·`tools/mahjong-sim.js`(게임 코드 규칙을 그대로 뽑아 돌림)
- `tools/agent/tut.py [kr jp cn] [360x640] [ko en ja]` — 처음 안내(`TUTS`)를 새 저장으로 끝까지 눌러 봄. 지도·바로 가기·미니게임·선물 상자를 바꾸면 안내 글과 이 점검도 같이
- `tools/scenes/story/` — 이야기(뉴스) 장면 배경·발견 뉴스·세계 투어 카드(빛 추적 C 프로그램 `pt.h`·`core.h`·`story.c` + `bake.py [이름…]`, 약 1.5분/장, `--pack` = 묶기만) → `assets/story/`: 장면 15장(960x600 = 그림 좌표 320x200의 3배), `earth.webp`, `found.webp`(2x2: 현금·엽전·금괴·보급 상자), `tour.webp`(2x2: 한국·일본·중국·무한의 땅). 게임에서는 `stBg`·`stEarth`·`stMap`·`foundArt`·`tourBg`가 쓰고, 사람·글씨는 그 위에 SVG로 얹음
- `tools/scenes/drone/` — 무한의 땅 드론 3종(`dr.c` 모양 + `bake.py`, 약 10분) → `assets/item/drone3.webp`(192칸 12x4: 수집 12장·채굴 12장·천문 24장). 몸은 고정, 보석·날개·고리만 돎. 게임은 `drImg`·`infDrShaft`·`infDrSync`, 자리·크기는 `INF_DV`/`INF_DW`/`DP`
- `tools/scenes/terr-bake.py` — 무한의 땅 원정 섬·유전 바다 8곳 지도 굽기(게임 안 `TERR.bake`를 돌려 `assets/map/isl.webp`·`sea_*.webp`로 저장, v697). `INF_REG` 자리·`PS` 색을 바꾸면 다시 구울 것
- `tools/map-bake.py` — 지도 땅·바다 그림 굽기(`assets/map/`)
- `tools/agent/shots.py` — 화면 스크린샷(tour / inf / oil / mj / hell / estate / all)
- `tools/balance-life.py` — 보유 효과가 쌓이는 한국 보통→하드 이어 달리기 시뮬(`run none|light|mid|heavy`, `table`) · `run mid world` = 한국 → 일본 → 중국까지
- `tools/balance-inf.py` — 무한의 땅 날짜별 도달 층 시뮬(`light|mid|heavy`, 뒤에 층마다·제곱항·암반층 배수를 넣어 시험)
- `tools/balance-*.js`, `hard*.json`, `normal*.json` — 본편 밸런스 시뮬레이터
- `tools/vendor/three.min.js` — three.js r128 오프라인 사본(테스트용; 게임은 cdnjs에서 불러옴)
- `CHANGELOG.md` — 버전별 변경 기록(한국어)

- 회전 그림(화석·유물·랜드마크): 24장을 `<이름>_a.webp`·`_b.webp`(6칸×2줄 = 12장씩) 두 파일로 둠(v673). `ttLive`가 읽음. 정지 그림은 `_00`·`_06`·`_c`
- 내 땅 3D(`estateCapital3D`): 동물·사람은 모형 두 벌(`FK[k].geo` [멀리, 가까이], 바뀌는 기준 `FKNEAR`), 땅·건물은 `bakeSteps`가 꼭짓점 24바이트로 묶음(법선 Int8, 색 Uint16). 속도는 `perf.py`의 `land-open`(여는 중)·`land`(다 열린 뒤)로 봄
- 저장 덮어쓰기 막기(v674): 켤 때 저장을 못 읽으면(`saveSeen=false`) `saveGuard`가 첫 저장 전에 다시 확인해 진짜 저장이 있으면 덮어쓰지 않고 다시 켬. `save()`를 우회해 `localStorage.setItem(KEY…)`를 직접 쓰지 말 것
- 속도: 드릴 스킨 작은 그림·빛 지도는 쉬는 틈에 미리 만듦(`warmDig`, `DRLX.warm`) · 안 보이는 탭·시작 화면의 움직이는 SVG는 멈춤(`svgRest`) · 드릴 윤곽선·음영은 느린 폰에서만 꺼짐(`RBQ`)
- 본공·원정 시추 화면(`Shaft.draw`)은 캔버스 두 겹(v676): 뒤 `.shbg`(하늘·지층·굴, 내려가는 중이거나 0.2초마다만 다시 그림) + 앞 `#bCv`/`#eCv`(드릴·조각·글씨, 투명). 드릴 외곽선은 3장면마다 새로 만듦(`o.oc`), 쓰는 드릴의 빛 지도는 `pin`으로 안 지움, 날씨 아이콘은 초당 11장, 글씨는 `hudT_`로 바뀔 때만 씀
- 성전 화면도 세 겹(v677): `#tmBg` 벽·불(초당 12장) · `#tmCv` 드릴·효과(30장) · `#tmBar` 바늘(매 장면). 성전·지옥이 덮으면 `bgCover`가 뒤 본편을 쉬게 함(`body.bgOff`)
- 관통(v677, 성전·드릴 타이밍 공통): 완벽 3번 모으면 `pierceN()`으로 1~3층(40·35·25%). 성전 `tmHit`→`R.bz`→`tmBreak`, 드릴 타이밍 `dtStop`→`dtAdv`/`dtPierce`. 좋음은 게이지 유지, 빗나가면 −1
- 무한 원정 섬·유전 바다 그림은 구워 둔 파일(v697) · 심해 기지 `deepScene`은 나눠 짓는 generator. v678 기지 화면 = 위 3D(`#odmap`, 시설 표시 `.odp`) + 카드 줄(`#odlist .odc`) + 고른 시설(`.odfoot`). 카메라는 `render` 안 `cur`가 목표를 따라감, 강화는 `site(i)` 하나만 다시 지음
- 자주 바뀌는 글씨에 이모지가 있으면 `icTx(칸, 아이콘, 글씨)`를 쓸 것(v687): `textContent`에 이모지를 계속 다시 쓰면 아이콘이 한 장면씩 원래 모양으로 돌아가 파다닥 깜빡임
- 아이콘 떨림(v704): 작은 아이콘 몸통에 돌기·좌우 밀기를 계속 걸지 말 것(여러 개가 한꺼번에 움직이면 폰에서 떨려 보임). 움직이려면 빛(opacity)만. 이모지→아이콘 바꾸기는 `queueMicrotask`로 화면에 그리기 전에 끝냄(번역 관찰자보다 뒤). 지진 흔들림은 지도·시추 그림에만
- 하루 초기화(v705): 날짜는 꼭 `dayKey()`(폰 시간 자정)로. `toISOString()`은 세계 표준시라 한국에선 아침 9시에 바뀜. 날마다 바뀌는 창은 켜 둔 채 자정이 지나도 새로 그려져야 함(`deep.py newyear`가 검사). 점검 그림은 저장소 밖(`/tmp`)이나 `tools/tests/out/`에 둘 것
- 메모리(v685): 다시 그리는 요소 때문에 `window`/`document`에 이벤트를 걸면 옛 요소가 안 지워짐 → 쓰는 동안만 걸고 뺄 것. 3D 화면을 닫을 때 Sprite가 있었으면 Sprite 도형(three.js 공용)도 `dispose()`. 번역 값에 `{2}`처럼 번호를 쓰면 어순을 바꿀 수 있음
- 아티팩트 파일은 최대 512개. 지운 그림은 아티팩트에서도 `remove`로 뺄 것

- 미니게임 공통 연출(v699): `cx*`(불티 `cxSpk`·고리·흔들림 `cxStep`/`cxDraw`, 큰 장면 `cxCin(O,종류,초)`+표 `CXC`, 소리 `cxSnd`). O = `yt`(윷놀이)·`pk.x`·`mj.x`. `O.hold` 동안 게임 시간이 멈추고 누르면 넘어감(`cxSkip`). 그림 `pkbig`·`mjbig`·`yutrel`(`bake.py` 같은 이름)
- 무한의 땅 시추 화면(`infShaft`)은 초당 20번 통째로 다시 그림 → 그 안에 그림 파일(`matSvg`·`infIc`·`<image>`)을 넣으면 아이폰에서 반짝반짝 깜빡임(v701). 선(path)으로 그리거나 `infDrSync`처럼 안 지우는 겹에 둘 것
- 성전 시추 효과(v701): `tmBore`(달아오른 구멍·보석 빛, 드릴 뒤) + `tmSpray`(불꽃·돌 조각·반짝이·완벽 기둥, 드릴 앞). 금 간 선은 사용자 요청으로 뺌
- 바로 가기 빨간 점(v702): `alInf()`·`alOil()`이 저장값으로 할 일을 셈(상태 안 바꿈). `now` = 안 하면 손해(할 때까지 켜짐) / `opt` = 골라서 할 일(창을 닫으면 본 것으로 3시간 꺼짐, `alSeen`). 유전 탭 점은 `olTabDot`. 할 일을 새로 만들면 여기에 넣을 것
- 지옥 보스전 시간 멈춤(v702): `hlAdvance`가 보스가 살아 있는 동안 `H.end`를 뒤로 밂. 보스마다 있는 제한 시간 `hlBtl`은 그대로
- 미니게임 그림(v699): 새 그림은 `mgKeys()`에 넣을 것(지도에서 미리 받고 `mgEnter`가 준비된 뒤 화면을 바꿈). 큰 모음 그림(`relic_kr` 등)을 미니게임에서 바로 쓰지 말고 필요한 칸만 따로 구울 것 — 누르는 순간 멈추고 검은 화면이 보임
- `tools/first-hour.py` — 새 이용자의 처음 2시간 시뮬(사건 시각표·긴 빈틈)

## 준비(처음 한 번)
`pip install playwright && python3 -m playwright install chromium` (스모크·스크린샷용), Node(시뮬레이터용)

## 고칠 때 규칙
0. 중국은 `isJP`도 참이다(`isJP = jp 또는 cn`). 나라마다 다른 말·이름·목록은 `SN(한국,일본,중국)`이나 `isCN?…:isJP?…:…`로 쓸 것(v693: 중국에 「일본 모드」·일본 투자사·일본 지층 이름이 나오던 사고).
1. 작업 전 `git pull` (Claude와 Codex가 같은 저장소를 번갈아 고친다. **동시에 고치지 않는다**).
2. 새 한국어 화면 문구를 넣으면 `tools/i18n/dict.tsv`에 줄을 추가하고 `python3 tools/i18n/build.py`. 문구를 많이 넣었으면 `python3 tools/tests/lang.py en`(약 2분 반)으로 한글이 남은 곳을 찾는다(v693).
3. 버전은 두 곳이 같이 바뀐다: 화면 문구 `게임 버전 vNNN · YYYY-MM-DD` 와 `const GVER=NNN` (release.py가 해 줌). 번호는 CHANGELOG 마지막 번호 + 1.
4. 밸런스를 바꾸면 시뮬레이터나 게임 함수로 수치를 확인하고 CHANGELOG에 남긴다.
5. 그림(SVG·3D)을 바꿨으면 `python3 tools/agent/shots.py ...`로 찍어서 눈으로 확인한다. 페이지 오류 0.
6. 코드 안 주석은 `/* v383 ... */` 처럼 막힌 주석으로(한 줄 안에 `//`를 넣으면 뒤 코드가 주석이 됨 — 실제 사고 있었음).
7. GitHub 비밀번호·토큰은 채팅에 붙여 넣지 않는다. 로그인은 브라우저/Git Credential Manager로.
8. 이름 규칙(2026-12-27, v695): 실제 회사·건물 상표·방송사·기관 이름을 새로 넣지 않는다(지어낸 이름으로). 문화재·산·바다·도시 이름은 괜찮음. 그림 규칙(2026-12-04 변경):
   - AI 생성 그림(Higgsfield 등)·AI 3D 모델(Meshy 등) **허용**.
   - **금지:** 실제 사진, 남의 작품(그림·캐릭터·로고), 실존 동상·건물 사진을 베끼거나 AI로 바꾼 그림. 사진은 모양 참고만.
   - 이미지·3D 파일은 base64로 넣지 말고 `assets/` 폴더에 파일로 둔다(그림은 압축한 WebP, 3D는 GLB). 게임은 상대 경로로 불러온다.
   - 쓰는 AI 서비스의 상업적 이용 조건을 지킨다.

9. **업데이트(출시)할 때마다 전체 점검**(2026-12-16 추가): `python3 tools/agent/check.py` 를 돌린다.
   - 버그: 스모크(보통·하드) 페이지 오류 0, **전체 훑기·안정성(`tools/tests/stab.py`가 sweep.py 순서를 http로 돌림 + 없는 파일 0·떨어진 WebGL 0·저장값 NaN 0·깨진/30일 묵은 저장으로 켜도 오류 0·막 누르기 4×260회 오류 0 / 한국 보통·하드·일본·중국에서 모든 탭·창·무한의 땅·해양 유전·지옥·내 땅·안내를 열고 눌러 봄) 오류 0**, 남은 `console.log`/`debugger`/큰 base64 없음.
   - 3D(WebGL)를 새로 만들면 창을 닫거나 실패할 때 꼭 정리(`loseContext`/`dispose`). 폰은 동시에 쓸 수 있는 3D 수가 적다.
   - 리소스: index.html·assets 크기, 큰 파일, 없는 assets 참조 0, 안 쓰는 assets 후보.
   - 지연: CPU 4배 느린 휴대폰 조건에서 화면별 fps·긴 작업(30fps 미만 또는 300ms 넘는 긴 작업 = 느림).
   - 결과를 사용자에게 짧게 알려 주고, 새로 생긴 문제는 그 자리에서 고치거나 할 일로 남긴다. 결과 파일: `tools/tests/out/check.txt`.

10. **출시 전에 화면을 눈으로도 점검**(2026-12-24 추가, 사용자 요청): `python3 tools/agent/walk.py` 를 돌려 세 나라 화면 모음(`tools/tests/out/walk_*.png`)을 **직접 열어 본다**. 오류 0이어도 가려진 글씨·안 움직이는 화면·빈 화면이 없는지 확인. 새로 넣은 기능은 "껐다 켠 뒤 두 번째로 열었을 때"도 꼭 본다(v650 내 땅 그림이 화면을 덮은 사고).

## 출시 순서
```
# changelog 한 섹션을 파일로 써 두고
python3 tools/agent/release.py 383 "제목" /tmp/cl.md            # Claude
python3 tools/agent/release.py 383 "제목" /tmp/cl.md --agent "ChatGPT Codex <noreply@openai.com>"   # Codex가 직접 배포할 때
```
release.py: 버전 올림 → 번역 → 스모크(보통·하드 오류 0) → index.html → CHANGELOG 추가(`## 383 — 제목 (v383)`) → 커밋(작성자 minioh81-crypto) → `git push origin main` + `main:gh-pages`.
Claude 세션만: 이어서 아티팩트 https://claude.ai/artifact/BycMex7TzF2SLMuDvvPWBi 도 `tools/tests/out/artifact-index.html`로 다시 게시.

## Claude ↔ Codex 이어 달리기
- **작업 표시판 `NOW.md`:** 시작하자마자 `git pull` → `NOW.md`에 「작업 중: Claude(또는 Codex) · 시작 시각 · 할 일 한 줄」을 적어 커밋·푸시. 끝나면 「비어 있음」으로 되돌리고 「마지막 작업」 줄을 갱신해 커밋·푸시. 다른 쪽 이름이 「작업 중」이면 그 일을 건드리지 말고 사용자에게 먼저 묻는다(사용자가 이미 끝났다고 하면 비워도 됨).
- **커밋은 작게, 자주:** 한 가지 바뀜 = 한 커밋. 메시지 첫 줄은 `vNNN: 한국어 요약` 또는 `대기: 한국어 요약 (Codex)`. 끝나면 반드시 `main`까지 푸시(또는 PR)해서 다음 사람이 받을 수 있게 한다.
- **Codex(ChatGPT)가 작업할 때:** 고치고 → 스모크·스크린샷 확인 → CHANGELOG 맨 끝에 `## 대기 — 제목 (Codex)` 섹션으로 바뀐 점 기록 → PR. 버전 번호와 배포는 하지 않는다(사용자가 급하다고 하면 release.py로 직접 해도 됨).
- **Claude가 이어받을 때:** PR이 합쳐진 뒤 `git pull` → `대기` 섹션 읽기 → shots.py로 확인·다듬기 → 그 섹션을 새 버전 번호로 바꿔 release.py로 출시 + 아티팩트 게시.

## 코드 지도 (src/trypanon.html 안에서 이름으로 검색)
- **공통 상태·저장:** `S`(나라별 저장, localStorage `trypanon-save-kr/jp/cn`), `save()`, `isJP`/`isCN`, `GVER`, `won()`, `fmtD()`, `toast()`, `$()`
- **본편 시추(캔버스):** `drawDrill`, `TIERS`(드릴 단계), `view`('bore' 등), 엔딩 `playStab` 외
- **테스트 열기(v694):** `JPTEST`/`CNTEST`(localStorage `tp-jptest`·`tp-cntest`)는 점검 도구만 씀. 줄 끝 `/*DEVONLY*/` 표시를 보고 `tools/build-index.py`가 배포본에서 false로 바꿈. 화면에서 켜는 단추는 다시 만들지 말 것(앱으로 포장하면 주소가 localhost라 주소로는 못 가림)
- **나라 영웅 이벤트:** `playYi`(이순신), `playKim`(김유신), `playJpGen`, `playCnGen`, `playSup`; 음성 `yiVoice`/`kimVoice`/`jpVoice`/`cnVoice`; 창이 열려 있으면 미루는 `evBlock()`
- **미니게임:** 창 `ghOpen('games')`(카드 `mgHub`, 지도 `#mapQuick [data-mq=game]`, 빨간 점 `#mqDot`·`mgN()`, 창은 `#ghub.fl` 떠 있는 카드. 같은 SVG를 두 창에 쓰면 색 이름(id)이 겹쳐 색이 빠짐 → 이름을 바꿔 쓸 것, `svgref.js`가 찾음), 선물 상자는 `ghOpen()`, 드릴 타이밍 `gh.dt`(`dtStart`/`dtStop`). v679~ 한국 잭팟 머신 `mg*`(v696: 한 시간에 무료 1판 + 베팅 `MG_BETS`판(×1~×3)·확률 `mgRoll`·당첨 축하 `mgParty`·보유/베팅/획득 숫자판·획득 숫자 오름 `mgCount`·창 `.slm-wrap`. 나이 등급 때문에 CASINO 글씨·카드·칩은 다시 넣지 말 것. 잭팟·파친코는 게임 속 돈만 씀: 진짜 돈으로 산 재화로 베팅하기, 환전, 경품은 절대 넣지 말 것(그러면 「모의 도박」이 아니라 진짜 도박·사행성게임물이 됨)), (모든 미니게임 돈의 기본 금액은 `mgMU`(v697, 수입 10초치·최소 15). 출석·미션·업적은 `mgUnit`), 파친코 `pk*`(물리 `pkSim`·보상 `PKV`), 윷놀이 `yt*`(v691 도깨비와 2분 경주: 규칙·도깨비 수 고르기 `YT 시작~끝`(`ytVal`/`ytBest`, 솜씨 `YTD`)·보상 `YTV`, 말 고르기 직접/자동 `S.ytAuto`, 쉬는 시간 `S.ytNext`. v698 빽도 = `ytRoll`이 −1(도의 `YTV.bk`, 3번 가락만 뒤집힘)·`ytPrev`로 한 칸 뒤·칸 0 = 완주 직전. 연출은 `ytCin(종류)`+표 `YTC`: 멈춘 동안(`yt.hold`) 시간도 멈춤, 누르면 넘어감. 큰 그림 `yutbig.webp`(`bake.py yutbig`)), 사천성 마작 `mj*`(`mjPath` 길 찾기, `mjDeal`, `mjTap`, `mjDraw`)는 모두 `#mgame.full` 안 캔버스 한 장(좌표 390x793, 위 88은 잘림 = `PKOY`) · 창을 켜 둔 채 쉬는 시간이 지나면 새 판 `mgStale` · 공통 효과 `fxBurst`/`fxRain`/`fxDraw`, 글씨 `pkText`/`pkGold`(번역 `cvT`)
- **세계 투어(타이틀):** `tourHTML`, 그림 `TOURART.kr/jp/cn`, `INFANIM`, `TUART`, `tStart`(숨김 버튼)
- **무한의 땅:** 상태 `SI`, `infOpenWin`, `infRender`, `infTab`(bore/up/dr/map/sk), 단계 `INF_STG`(30단계·10층마다, 휘장 `infStgEm`, 보상 `infStgClaim`), 드론 `INF_DL`, 지도 `infMapSVG`, 드릴 SVG의 배기 불꽃 `motorF`
- **무한의 땅 칭호(v692):** 갈래 `INF_TK`(깊이·원정·보물·폭주·카드·정비·목표·비밀), 전체 목록 `INF_TLS`, 등급 `INF_GR`, 효과 합 `infTsum()`(→`infE`), 단 칭호 `SI.eq`(효과 2배), 횟수 `SI.tc`, 비밀 `infSp(k)`→`SI.sp`, 얻은 목록 `SI.tk`, 창 `infTtlHTML`, 시추 화면 명패 `infTpR`(#ifTp). 새 CSS 이름은 기존과 겹치지 않는지 먼저 검색할 것(`.ttop`은 시작 화면이 씀)
- **옛 영웅 성전(v664~):** 지도에 무작위로 나타나는 1분 원정(영웅 조각). 저장 `tp-temple-kr|jp|cn`(나라마다 따로, 하루 `TM_DAY`번), 나타남·사라짐 `tmTick`(본편 화면일 때만 `tmMain`), 알림 `tmAlert`, 지도 표시 `tmMark`(#mTmp), 입장 `tmGate`→`tmEnter`, 진행 `tmStep`/`tmDraw`, 바늘 타이밍 `tmDown`→`tmHit`(`tmPass` 속도·`tmZone` 칸 너비), 조각 `tmShard`. 그림 `tools/scenes/temple/` → `assets/temple/`, 밸런스 `tools/temple-sim.py`
- **해양 유전 탐사(v466~, 터널 브레이커는 v474에 삭제):** 상태 `OL`(localStorage `tp-oil`, 세 나라 공통), `olLoad`/`olSave`, 바다 `OL_SEAS`, 땅층 `OL_LAY`
  - 탐사: 구획 12개 `olNewSea`(유전 2~3곳·힌트 hot/warm/cold), 탐사선 `OL_SCAN`/`OL_SCANT`, 시간 진행 `olRun`, 결과 `olFinish`
  - 시추 화면(캔버스): `olDraw`(위 시추선 고정 + 드릴 따라가는 깊이 창), 톡톡 `olTapDrill`, 속도 `olSpd`/`olTap`
  - 유전·정유: `olRate`/`olCap`, 정유 `OL_PR`·`olRefT`, 유가 `olMk`, 본편 효과 `olBoreM`(boreDps)·`olExpM`(expDps), 아스팔트 = 내 땅 공사 단축
  - v688: 바다 8곳(북극해 `arc`·남극해 `ant`는 심해 기지 중앙 통제 기지 Lv.8·15에 열림 = `OL_SEAS.need`, 얼음층 `OL_ICE`), 다음 바다 판단 `olNx`, 2회차부터 바다 특징 `OL_TR`(`olTrOf(회차,바다순서)`, `OL.sea.tr`), 완주 보상 `olCycMed`
  - 화면: `olOpenWin`/`olClose`, `olRender`(탭 sea/drill/wells/ref/up), `olAct`, 세계 투어 그림 `OILART`
- **소리 공통:** `sndInit`, `tone()`, `noise()`, `sfx()`, `SONGS`, 배경음 스케줄러(`want=` 분기)
