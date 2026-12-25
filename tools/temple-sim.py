"""옛 영웅 성전 1분 원정 어림 계산(v666 바늘 타이밍): 솜씨(누르는 시간 오차)·영웅의 힘별 도착 층과 하루 3번 조각. 규칙은 src의 tmHP/tmPass/tmZone/tmHit/tmHurt · v677 완벽 칸 38%, 완벽 3번(좋음은 유지·빗나가면 -1)마다 1~3층 관통(40/35/25%)"""
import random
SK={'초보':(.085,.65),'보통':(.055,.78),'잘함':(.034,.88),'달인':(.022,.95)}
H=lambda f:(1.9+.26*f)*(2.2 if f%10==0 else 1)
def run(sg,use,pw=1):
    t=60;f=1;h=H(1);c=pip=0
    while t>0:
        P=max(.62,1.25-.018*f);g=max(.055,.12-.0022*f);t-=P*random.uniform(.55,1.35)
        if random.random()>use:continue
        e=abs(random.gauss(0,sg))/P
        if e<g*.38:c=min(6,c+1);d=2*(1+.1*(c-1));pip+=1
        elif e<g:c=0;d=1
        else:c=0;t-=.6;pip=max(0,pip-1);continue
        if pip>=3:
            pip=0
            for _ in range(random.choices((1,2,3),(.4,.35,.25))[0]):
                if f%10==0:t+=5
                f+=1;h=H(f)
            continue
        h-=d*pw
        if h<=0:
            t-=.34
            if f%10==0:t+=5
            f+=1;h=H(f)
    return f-1
if __name__=='__main__':
    random.seed(3)
    for pw in(1,1.3,1.7,2.2):
        print(f'영웅의 힘 ×{pw}')
        for k,(a,b) in SK.items():
            F=[];sh=dry=0
            for _ in range(3000):
                f=run(a,b,pw);F.append(f);g=0
                if f>=10:g+=dry>=5 or random.random()<.1
                if f>=20:g+=random.random()<.2
                sh+=g;dry=0 if g else dry+(f>=10)
            print(f'  {k}: 평균 {sum(F)/len(F):.1f}층 · 10층 {sum(x>=10 for x in F)/30:.0f}% · 20층 {sum(x>=20 for x in F)/30:.0f}% · 30층 {sum(x>=30 for x in F)/30:.0f}% · 하루 3번 조각 {sh/1000:.1f}개')
