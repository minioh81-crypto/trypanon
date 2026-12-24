"""옛 영웅 성전 1분 원정 어림 계산(v665): 솜씨·영웅의 힘별 도착 층과 영웅 조각. 규칙은 src의 tmHP/tmAuto/tmDown/tmStep/tmHurt"""
import random
SK={'안 누름':(0,0),'초보':(2.5,.45),'보통':(4.5,.75),'잘함':(6.5,.93),'완벽':(7.5,1)}
hp=lambda f:(14+2.8*f)*(2.2 if f%10==0 else 1)
def run(tps,orb,pw=1,auto=3.1):
    t=60;f=1;h=hp(1);c=0;no=1;dt=.05
    while t>0:
        t-=dt;d=auto*dt+tps*.9*dt;no-=dt
        if no<=0:
            L=max(.8,1.45-f*.02)
            if random.random()<orb*min(1,(L/1.3)**.7):c=min(10,c+1);d+=8*(1+.1*c);no=1.25
            else:c=0;no=.8+L
        h-=d*pw
        if h<=0:
            t-=.34
            if f%10==0:t+=5
            f+=1;h=hp(f);no=max(no,.35)
    return f-1
random.seed(3)
for pw in(1,1.3,1.7,2.2):
    print(f'영웅의 힘 ×{pw}')
    for k,(a,b) in SK.items():
        F=[];sh=dry=0
        for _ in range(1500):
            f=run(a,b,pw);F.append(f);g=0
            if f>=10:g+=dry>=2 or random.random()<.5
            if f>=20:g+=random.random()<.5
            sh+=g;dry=0 if g else dry+(f>=10)
        G=sorted(F);print(f'  {k}: 평균 {sum(F)/len(F):.1f}층(상위10% {G[1350]}) · 20층 {sum(x>=20 for x in F)/15:.0f}% · 30층 {sum(x>=30 for x in F)/15:.0f}% · 하루 5번 조각 {sh/300:.1f}개')
