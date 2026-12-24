"""지옥 보스 전투 어림 계산(v663): python3 tools/hell-boss-sim.py  — 규칙은 src의 hlTap/hlEvTick/hlAdvance 를 옮김. 사람 솜씨 3단계."""
import random,math
OLD=dict(hp=[1.2,1.8,2.5,3.4],ev=[.05,.08,.12,.16],sp=[1,1.1,1.2,1.3],tr=[0,.2,.3,.35],g=[12,11,10,9],dc=[1.5]*4);NEW=dict(dc=[1.5,1.4,1.35,1.3],hp=[1.2,1.8,2.1,2.4],ev=[.05,.08,.08,.12],sp=[1,1.1,1.1,1.2],tr=[0,.2,.2,.3],g=[12,11,11,10])
T=[60,75,90,110];K=[['armor','spot'],['spot','armor','eye'],['eye','seq','armor','spot'],['seq','eye','armor','spot']];ED=dict(armor=3,spot=3.6,eye=3.6,seq=5)
SK={'초보':dict(tps=3.0,perf=.15,good=.55,pat=.55,trap=.45),'보통':dict(tps=4.5,perf=.35,good=.50,pat=.75,trap=.25),'잘함':dict(tps=6.5,perf=.60,good=.35,pat=.92,trap=.08)}
def fight(C,t,s,bk,buf=0,left=180,sweak=4.9,dur=1.5):
    hp=mx=2*C['hp'][t]*(80+t*22+random.random()*25)*min(C['dc'][t],1.015**max(0,bk-9));el=0;ta=0;rush=0;combo=0;stone=0;dt=.1;cyc=sweak/C['sp'][t];nx=cyc;lim=min(T[t],left);evk=-1
    while el<lim:
        el+=dt;m=2 if rush>0 else 1;rush-=dt;stone-=dt
        e=el-8;ph=None
        if e>=0:
            k=int(e//C['g'][t]);kind=K[t][k%len(K[t])]
            if e-k*C['g'][t]<ED[kind]:
                ph=kind
                if k!=evk:
                    evk=k;ok=random.random()<s['pat']
                    if kind=='armor':hp+=(-30*m*(1+buf) if ok else mx*.05)
                    elif kind=='spot':
                        for _ in range(3):hp+=(-10*m*(1+buf) if random.random()<s['pat'] else mx*.015)
                    elif kind=='eye':
                        if ok:hp-=25*(1+buf)
                        else:hp+=mx*.04;stone=1.5
                    else:hp+=(-40*m*(1+buf) if ok else mx*.06)
        if stone<=0:
            if ph!='armor':hp-=1.7*m*(1-C['ev'][t])*dt
            if ph is None:
                n=s['tps']*dt;hp-=.48*m*n*(1-C['ev'][t]);ta+=n
                if ta>=50 and rush<=0:ta=0;rush=10
        nx-=dt
        if nx<=0:
                nx=cyc
                if ph is not None:pass  # 특수 패턴 중에 열린 약점은 못 침
                elif random.random()<C['tr'][t]:
                    if random.random()<s['trap']:hp+=mx*.03;stone=1.5;combo=0
                elif stone<=0:
                    r=random.random()
                    if r<s['perf']:combo+=1;hp-=21*min(1.5,1+.1*(combo-1))*m*(1+buf)
                    elif r<s['perf']+s['good']:
                        combo=0
                        if random.random()>=C['ev'][t]:hp-=14*m*(1+buf)
                    else:combo=0;hp+=mx*.02
        hp=min(hp,mx)
        if hp<=0:return el
    return None
if __name__=='__main__':
    random.seed(4)
    for bk,buf in((5,.0),(40,.2)):
        print(f'보스층 {bk}, 강타 효과 +{int(buf*100)}%')
        for n,s in SK.items():
            for nm,C in(('전',OLD),('후',NEW)):
                o=[]
                for t in range(4):
                    r=[fight(C,t,s,bk,buf) for _ in range(1500)];w=[x for x in r if x];o.append(f"{'하중상왕'[t]} {len(w)/15:.0f}%"+(f"({sum(w)/len(w):.0f}초)" if w else ''))
                print(' ',n,nm,' · '.join(o))
    # 영웅 조각: 균열(3분, 10분마다) 한 번에 몇 마리 잡고 조각이 몇 개 나오나 (층 내려가는 시간 어림 8초·문 5초)
    P=[.03,.05,.10,.25]
    for bk in(5,20,40):
        for n in('보통','잘함'):
            for nm,C in(('전',OLD),('후',NEW)):
                k=f=0;pity=0;N=4000
                for _ in range(N):
                    left=180
                    while left>15:
                        left-=13;m=min(40,bk);w=[60-1.2*m,25+.4*m,12+.5*m,3+.3*m];t=random.choices(range(4),w)[0]
                        x=fight(C,t,SK[n],bk,.1,left)
                        if x is None:left-=min(T[t],left);continue
                        left-=x;k+=1
                        if pity>=50 or random.random()<P[t]:f+=1;pity=0
                        else:pity+=1
                print(f'보스층 {bk} {n} {nm}: 균열당 {k/N:.1f}마리 · 조각 {f/N:.2f}개 · 하루 10번이면 {f/N*10:.1f}개')
