"""옛 영웅 성전 1분 원정 어림 계산(v664): 솜씨별 도착 층·영웅 조각. 규칙은 src의 tmHP/tmAuto/tmDown/tmStep"""
import random
SK={'안 누름':(0,0),'초보':(2.5,.45),'보통':(4.5,.75),'잘함':(6.5,.93)}
hp=lambda f:(10+1.8*f)*(1.8 if f%10==0 else 1)
def run(tps,orb,auto=3.1):
    t=60;f=1;h=hp(1);c=0;no=1;sh=0;dt=.05
    while t>0:
        t-=dt;d=auto*dt+tps*.9*dt;no-=dt
        if no<=0:
            if random.random()<orb:c=min(10,c+1);d+=8*(1+.1*c);no=.75+.5
            else:c=0;no=.8+1.2
        h-=d
        if h<=0:
            t-=.34
            if f in(10,30):sh+=1
            elif f>10 and random.random()<(.3 if f==20 else .04):sh+=1
            f+=1;h=hp(f);no=max(no,.35)
    return f-1,min(3,sh)
random.seed(3)
for k,(a,b) in SK.items():
    r=[run(a,b) for _ in range(3000)];F=sorted(x[0] for x in r);s=sum(x[1] for x in r)/len(r);print(f'{k}: 평균 {sum(F)/len(F):.1f}층 (하위10% {F[300]} · 상위10% {F[2700]}) · 판당 조각 {s:.2f} · 하루 5번 {5*s:.1f}개')
