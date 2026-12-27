"""출시 뒤 전체 점검: 버그·리소스·지연을 한 번에 본다.
사용: python3 tools/agent/check.py            (전체, 약 3~4분)
      python3 tools/agent/check.py --quick    (스모크·리소스만)
결과는 화면에 짧게 출력하고 tools/tests/out/check.txt 에도 남긴다."""
import os, re, subprocess, sys, glob, time
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(R)
quick = '--quick' in sys.argv
out = []
def say(s=''):
    print(s, flush=True); out.append(s)
def run(cmd, t=900):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True, timeout=t)

say(f'== 트리파논 점검 · {time.strftime("%Y-%m-%d %H:%M")} ==')
src = open('src/trypanon.html', encoding='utf-8').read()

# 1) 버그: 스모크(보통·하드) 페이지 오류
r = run('timeout 700 python3 tools/tests/smoke.py')
errs = [l for l in r.stdout.splitlines() if re.search(r'error|오류|Error', l)]
say('[버그] 스모크: ' + (r.stdout.strip().splitlines()[-1] if r.stdout.strip() else '출력 없음'))
for l in errs[:8]: say('   ' + l[:200])

# 1-2) 전체 훑기 + 안정성(stab.py): 실제처럼 http로 열고 세 나라·하드에서 모든 탭·창·안내를 눌러 봄
#      + 없는 파일(404)·WebGL 남음·저장값 NaN·깨진/오래된 저장으로 켜기·막 누르기(4번×260회)
r=run('timeout 1500 python3 tools/tests/stab.py',1600)
lines=[l for l in r.stdout.splitlines() if l.strip()]
say('[버그] 전체 훑기·안정성: '+(lines[-1] if lines else '출력 없음'))
for l in lines[:-1]:
    if re.search(r'문제|오류|막 누르기',l) or l.startswith('   '):say('   '+l.strip()[:200])

# 1-3) 노치 있는 폰·작은 폰에서 미니게임 창의 단추가 잘리지 않는지(v684)
r=run('timeout 600 python3 tools/tests/fit.py',700)
lines=[l for l in r.stdout.splitlines() if l.strip()]
say('[화면] 창 맞춤: '+(lines[-1] if lines else '출력 없음 '+r.stderr[-200:]))
for l in lines[:-1]:
    if '문제' in l:say('   '+l.strip()[:200])

# 2) 코드 위험 패턴
bad = []
for m in re.finditer(r'console\.log\(', src): bad.append('console.log 남음 @' + str(src.count('\n', 0, m.start()) + 1))
for m in re.finditer(r'debugger;', src): bad.append('debugger 남음 @' + str(src.count('\n', 0, m.start()) + 1))
for m in re.finditer(r'data:(image|audio|model)/[a-z0-9+.-]+;base64,[A-Za-z0-9+/]{2000,}', src): bad.append('큰 base64 그림/소리(assets로 옮길 것) @' + str(src.count('\n', 0, m.start()) + 1))
if 'DEVONLY' in open('index.html').read(): bad.append('배포본에 테스트 열기 남음') # v694
say(f'[코드] 위험 패턴 {len(bad)}개' + ('' if not bad else ': ' + ', '.join(bad[:6])))

# 3) 리소스: 파일 크기, 안 쓰는 assets, 없는 assets
def mb(n): return f'{n/1048576:.1f}MB'
files = [f for f in glob.glob('assets/**/*', recursive=True) if os.path.isfile(f)]
tot = sum(os.path.getsize(f) for f in files)
say(f'[리소스] index.html {mb(os.path.getsize("index.html"))} · src {mb(len(src.encode()))} · assets {len(files)}개 {mb(tot)}')
big = sorted(files, key=os.path.getsize, reverse=True)[:5]
say('   큰 파일: ' + ', '.join(f'{os.path.relpath(f,"assets")} {mb(os.path.getsize(f))}' for f in big))
over = [f for f in files if os.path.getsize(f) > 1.6e6 and not f.endswith('.mp3')]
if over: say('   1.6MB 넘는 그림/3D(압축 검토): ' + ', '.join(os.path.relpath(f, 'assets') for f in over[:8]))
refs = set(re.findall(r'assets/([A-Za-z0-9_./${}-]+)', src))
dyn = [r for r in refs if '$' in r or '{' in r]
pref = [re.split(r'\$\{', r)[0] for r in dyn]
unused = [f for f in files if os.path.relpath(f, 'assets').replace('\\', '/') not in refs
          and not any(os.path.relpath(f, 'assets').startswith(p) for p in pref if p)
          and os.path.basename(f) not in src]
say(f'   코드에서 안 보이는 assets 후보 {len(unused)}개' + ('' if not unused else ' (예: ' + ', '.join(os.path.relpath(f,"assets") for f in unused[:5]) + ')'))
rel = [os.path.relpath(f, 'assets').replace('\\', '/') for f in files]
missing = [r for r in refs if '$' not in r and '{' not in r and not r.endswith('/') and not os.path.exists('assets/' + r)
           and not any(x.startswith(os.path.splitext(r)[0].rstrip('NN')) for x in rel)]  # horse.webp → horse_06.webp 처럼 이름 앞부분으로 만드는 것은 통과
say(f'   없는 assets 참조 {len(missing)}개' + ('' if not missing else ': ' + ', '.join(missing[:6])))

# 4) 지연: 휴대폰처럼 CPU 4배 느리게 해서 화면별 fps·긴 작업
if not quick:
    r = run('timeout 600 python3 tools/tests/perf.py 8000')
    say('[지연] 화면별 fps (CPU 4배 느림)')
    slow = []
    for l in r.stdout.splitlines():
        m = re.match(r'(\S+)\s+fps\s+([\d.]+)\s+long tasks\s+(\[.*\])', l)
        if m:
            fps = float(m.group(2)); lt = eval(m.group(3))
            mark = '  ← 느림' if fps < 30 or (lt and lt[0] > 300) else ''
            if m.group(1) == 'land-open': mark = ''; lt = str(lt) + '  (여는 몇 초 · 그래픽 카드 없는 컴퓨터라 폰보다 느리게 나옴)'
            if mark: slow.append(m.group(1))
            say(f'   {m.group(1):9} {fps:5.1f}fps 긴작업 {lt}{mark}')
    if r.returncode: say('   perf 오류: ' + (r.stderr or '')[-300:])
    say('   느린 화면: ' + (', '.join(slow) if slow else '없음'))

os.makedirs('tools/tests/out', exist_ok=True)
open('tools/tests/out/check.txt', 'w', encoding='utf-8').write('\n'.join(out) + '\n')
