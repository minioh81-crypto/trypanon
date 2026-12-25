/* 이야기 장면 배경 그리기. 쓰는 법: ./story <장면> 폭 높이 표본수 나갈파일.pam
   좌표: 인물이 서는 면(z=0)에서 x=(그림x-160)/100, y=(200-그림y)/100 (320x200 그림과 똑같이 맞음) */
#include "pt.h"
#include "core.h"
#define X(a) (((a)-160)/100.f)
#define Y(a) ((200-(a))/100.f)
static int wood,dwood,white,black,steel,dark,gold,red,glass;
static void common(void){wood=texd(mat(0x9a6a3e,.5,.04),TWOOD,0x6a4222,1);dwood=texd(mat(0x5a3a24,.45,.04),TWOOD,0x3a2416,1);white=mat(0xe8e4da,.5,.04);black=mat(0x14161a,.35,.05);steel=metal(0xb8bec6,.28);dark=metal(0x4a5058,.4);gold=metal(0xffc64a,.16);red=mat(0xb82a22,.4,.05);glass=mat(0x0a1018,.05,.06);}
static void goldbar(float x,float y,float z,float ry){rot(0,ry,0);G(x,y,z,.15,.066,.12,.045,.07,gold);rot0();}
/* 벽과 바닥 */
static void room(int wall,int floor,float zb,float w,float h){B(0,-.1,-1,w+1,.1,6,0,floor);B(0,h/2,zb-.1,w+1,h/2+.2,.1,0,wall);B(-w-.1,h/2,0,.1,h,6,0,wall);B(w+.1,h/2,0,.1,h,6,0,wall);}
static void frame(float x,float y,float z,float a,float b,float t,float d,int m){B(x,y+b,z,a+t,t,d,.012,m);B(x,y-b,z,a+t,t,d,.012,m);B(x-a,y,z,t,b,d,.012,m);B(x+a,y,z,t,b,d,.012,m);}
static void book(float x,float y,float z,int n,unsigned seed){for(int i=0;i<n;i++){static const unsigned c[]={0x9a3a32,0x2f5a86,0xc8963a,0x3f6a4a,0x6a4a7a,0xd8cfb8,0x2a2f3a};float w=.022f+.02f*h3(i,seed,1),h=.13f+.07f*h3(i,seed,2);int m=mat(c[(int)(h3(i,seed,3)*7)%7],.6,.04);B(x+w,y+h,z,w,h,.1,.008,m);x+=2*w+.004f;}}
static void plant(float x,float y,float z,float s){int pot=mat(0xb8643a,.6,.04),lf=mat(0x3f7a3a,.55,.04),so=mat(0x3a2a1e,.9,.02);C(x,y,z,.2*s,.09*s,.13*s,pot);C(x,y+.18*s,z,.02*s,.125*s,.125*s,so);for(int i=0;i<13;i++){float a=i*2.4f,t=.35f+.5f*h3(i,3,5),l=(.28f+.22f*h3(i,2,2))*s;V o=v(x,y+.2f*s,z),d=v(cosf(a)*sinf(t),cosf(t),sinf(a)*sinf(t));V p=add(o,mul(d,l));L(o,p,.007*s,lf);rot(t*sinf(a)+.5f,-a,0);Pr*q=B(p.x,p.y,p.z,.055*s,.008*s,.10*s,.007*s,lf);(void)q;rot0();}}
/* ---- 1 바다 위 인양선(노을) ---- */
static V skSea(V d){float y=d.y/.09f;/* 화면에 보이는 하늘은 y 0~0.09 */V c=mixv(hex(0xffc070),mixv(hex(0xe8604a),hex(0x3a3a7a),sst(.45,1.1,y)),sst(0,.6,y));if(d.y>.2f)c=mul(hex(0xffb478),1.5f);if(d.y<0)c=hex(0x6a3a48);V s=nrm(v(.168,.0125,-1));float k=dot(nrm(d),s);c=add(c,mul(hex(0xffd060),powf(fmaxf(k,0),900)*1.0f+powf(fmaxf(k,0),60)*.35f));if(k>.99990f)c=v(5,3.6,1.9);float cl=fbm(v(d.x*9,d.y*70,3),5);c=mixv(c,y<.5f?hex(0xff7a50):hex(0xc05a78),sst(.46,.66,cl)*sst(.05,.3,y)*(d.y<.3f)*.75f);return mul(c,.62f);}
static void s_ship(void){SKY=skSea;SUN=nrm(v(.30,.16,-1));B(-2.2,2.6,7.6,1.6,1.2,.02,0,emit(0xffc890,1.6));SUNC=mul(hex(0xffa060),1.5);lamp(-2.2,3.2,4.2,.5,0xffe0c8,9);
 int sea=texd(mat(0x0e3a52,.09,.05),TSEA,0,1);B(0,-.3,-60,120,.3,90,0,sea);
 int hull=mat(0x2a3440,.4,.05),deck=texd(mat(0xa87a4c,.55,.04),TPLANK,0x7a5230,1.6),rim=mat(0xe8e2d4,.4,.05),rd=mat(0xb8382a,.4,.05);
 B(0,.22,-.55,1.52,.23,.75,.05,hull);B(0,.08,-.55,1.54,.07,.77,.03,rd);B(0,.455,-.55,1.5,.02,.74,.01,deck);B(0,.49,.2,1.53,.035,.03,.012,rim);
 for(int i=0;i<4;i++){float x=-1.38f+i*.27f;C(x,.47,-1.2,.42,.014,.014,rim);}for(int k=0;k<2;k++)L(v(-1.38,.66+k*.2,-1.2),v(-.57,.66+k*.2,-1.2),.011,rim);
 /* 조타실 */int cab=mat(0xe6e2d8,.45,.05);B(-1.0,.86,-.95,.34,.38,.22,.03,cab);B(-1.0,1.26,-.93,.40,.03,.28,.02,rd);B(-1.0,.98,-.725,.27,.12,.012,.006,glass);C(-1.12,1.28,-1,.32,.05,.05,rd);
 /* 기중기 */int cr=mat(0xe0a02a,.4,.05);C(1.12,.47,-.62,.16,.19,.17,dark);rot(0,0,0);V a=v(1.12,.62,-.62),b=v(.72,1.72,-.5);for(int i=0;i<4;i++){float ox=(i&1?.045f:-.045f),oz=(i&2?.045f:-.045f);L(add(a,v(ox*1.5,0,oz*1.5)),add(b,v(ox*.6,0,oz*.6)),.013,cr);}for(int i=0;i<11;i++){float t=i/11.f,q=(i+1)/11.f;V p=add(a,mul(sub(b,a),t)),w=add(a,mul(sub(b,a),q));float s=i&1?1:-1;L(add(p,v(.055*s,0,.05)),add(w,v(-.055*s,0,.05)),.008,cr);}
 L(add(b,v(0,0,0)),v(.72,1.02,-.45),.006,dark);B(.72,1.0,-.45,.04,.03,.03,.01,dark);L(v(1.12,.62,-.62),v(1.42,1.02,-.8),.03,cr);
 /* 보물 상자 + 금괴 */B(.60,.60,-.32,.26,.125,.16,.015,wood);for(int s=-1;s<=1;s+=2)B(.60+s*.2,.60,-.32,.022,.13,.166,.008,dark);
 for(int i=0;i<3;i++)goldbar(.44+i*.16,.725,-.30,.1f*(i-1));goldbar(.52,.795,-.30,.25);goldbar(.70,.795,-.32,-.3);goldbar(.61,.865,-.31,.1);
 rot(0,.5,0);G(.20,.475,-.12,.15,.066,.12,.045,.07,gold);rot(0,-.4,0);G(.98,.475,-.12,.15,.066,.12,.045,.07,gold);rot0();
 int rope=texd(mat(0xc8aa74,.85,.02),TWOOD,0x9a7a48,2);for(int i=0;i<4;i++)for(int k=0;k<14;k++){float t0=k/14.f*6.283f,t1=(k+1)/14.f*6.283f,r=.13f;L(v(-.62+cosf(t0)*r,.49+i*.026,-.35+sinf(t0)*r),v(-.62+cosf(t1)*r,.49+i*.026,-.35+sinf(t1)*r),.015,rope);}EXPO=.85;}
/* ---- 2 방송국 ---- 큰 화면 = 그림(150,22)~(302,118) 에 맞춤 */
static float back(float s,float z){return s*(6.5f-z)/6.5f;}/* z=0 크기 s 를 뒤쪽 z 에서 같은 크기로 보이게 */
static void scr(float x0,float y0,float x1,float y1,float z,int m,float t,int fm){float k=(6.5f-z)/6.5f,cx=(X(x0)+X(x1))/2*k,cy=EYE.y+((Y(y0)+Y(y1))/2-EYE.y)*k,a=(X(x1)-X(x0))/2*k,b=(Y(y0)-Y(y1))/2*k;B(cx,cy,z-.02,a,b,.02,.004,m);if(t>0)frame(cx,cy,z,a+t,b+t,t,.05,fm);}
static void s_studio(void){int wl=mat(0x1a2f52,.5,.05),fl=mat(0x10161f,.09,.06),sc=emit(0x0c3a52,.8);B(0,-.1,-1,6,.1,6,0,fl);B(0,2,-2.9,6,2.4,.1,0,wl);
 for(int i=0;i<13;i++){float x=-3.1f+i*.52f;B(x,1.6,-2.74,.2,1.7,.05,.03,mat(i&1?0x1d3a66:0x16294a,.35,.06));if(i%3==0)B(x+.26,1.7,-2.72,.018,1.6,.02,.006,emit(0x3aa8ff,2.4));}
 scr(150,22,302,118,-2.2,sc,.035,dark);B(.95,.32,-2.2,.05,.4,.05,.01,dark);
 for(int k=0;k<2;k++)B(0,2.62+k*.0,-1.6+k*.9,3,.025,.025,.01,dark);for(int i=0;i<6;i++){float x=-1.5f+i*.6f;C(x,2.42,-1.2,.18,.07,.05,black);S(x,2.42,-1.2,.05,emit(0xfff0d0,5));}
 /* 책상: 둥근 앞판 */int dk=mat(0xe8e4da,.22,.06),st=mat(0xb3261e,.25,.06);for(int i=0;i<9;i++){float a=(i-4)*.17f,x=-.58+sinf(a)*1.25f,z=-1.0+cosf(a)*1.2f;rot(0,a,0);B(x,.28,z,.115,.28,.03,.012,i==4||i==3||i==5?st:dk);rot0();}
 C(-.58,.56,-1.0,.05,1.34,1.38,dk);C(-.58,.545,-1.0,.015,1.30,1.30,emit(0x6ad0ff,2));
 lamp(-1.6,3,2.6,.4,0xfff0dc,8);lamp(1.4,2.7,2.2,.4,0xcfe4ff,5);lamp(-.6,2.5,-1.8,.3,0x4a9aff,5);EXPO=1;}
/* ---- 3 밤 방(TV 불빛) ---- */
static V skNight(V d){V c=mixv(hex(0x3a5a9a),hex(0x0c1838),sst(-.02,.09,d.y));float s=ns(v(d.x*420,d.y*420,d.z*420));if(s>.88f)c=add(c,mul(v(1,1,1),(s-.88f)*14));return mul(c,.7f);}
static void s_room(void){SKY=skNight;int wl=texd(mat(0x5a6a8a,.8,.03),TPLAST,0x4c5b7a,1),fl=texd(mat(0x9a6a44,.35,.05),TPLANK,0x6e4628,1);B(0,-.1,-1,4,.1,5,0,fl);
 /* 창 뚫린 뒷벽: 창 (206,20)-(294,90) */float z=-2.0,k=(6.5f-z)/6.5f;float x0=X(206)*k,x1=X(294)*k,y1=EYE.y+(Y(20)-EYE.y)*k,y0=EYE.y+(Y(90)-EYE.y)*k;
 B((x0-4)/2,1.5,z-.1,(x0+4)/2,1.7,.1,0,wl);B((x1+4)/2,1.5,z-.1,(4-x1)/2,1.7,.1,0,wl);B((x0+x1)/2,(y0-.2)/2,z-.1,(x1-x0)/2,(y0+.2)/2,.1,0,wl);B((x0+x1)/2,(y1+3.4)/2,z-.1,(x1-x0)/2,(3.4-y1)/2,.1,0,wl);
 B(-3.3,1.5,0,.1,2,5,0,wl);B(3.3,1.5,0,.1,2,5,0,wl);int fr=mat(0xe8e2d6,.45,.05);frame((x0+x1)/2,(y0+y1)/2,z+.02,(x1-x0)/2,(y1-y0)/2,.035,.05,fr);B((x0+x1)/2,(y0+y1)/2,z,.018,(y1-y0)/2,.025,.006,fr);B((x0+x1)/2,(y0+y1)/2,z,(x1-x0)/2,.016,.025,.006,fr);B((x0+x1)/2,y0-.05,z+.08,(x1-x0)/2+.1,.025,.1,.012,fr);
 S(5.15,3.45,-22,.40,emit(0xfff2cc,3.0));
 int cu=mat(0x3f6a9a,.8,.03);for(int s=0;s<2;s++)for(int i=0;i<6;i++){float x=(s?x1+.08f:x0-.08f)+(s?1:-1)*(-.10f+i*.055f);C(x,y0-.18,z+.12,y1-y0+.3,.034,.03,cu);}L(v(x0-.4,y1+.13,z+.12),v(x1+.4,y1+.13,z+.12),.014,gold);
 B(0,.06,z+.02,3.3,.06,.02,.008,fr);
 /* TV + 장식장: 화면 (26,84)-(110,132) */B(-1.18,.24,-1.35,.66,.16,.24,.02,dwood);for(int i=0;i<3;i++)B(-1.6+i*.42,.24,-1.10,.19,.125,.012,.008,wood);for(int s=-1;s<=1;s+=2)B(-1.18+s*.55,.05,-1.35,.03,.05,.18,.01,dwood);
 {float zz=-1.3,q=(6.5f-zz)/6.5f;float cx=(X(22)+X(114))/2*q,cy=EYE.y+((Y(80)+Y(140))/2-EYE.y)*q;B(cx,cy,zz-.03,.46*q,.30*q,.035,.02,black);}scr(26,84,110,132,-1.24,emit(0x3a9ac8,2.6),0,black);lamp(-1.0,.85,-.85,.18,0x6ac8ff,1.5);
 plant(-1.95,.0,-1.4,1.5);
 /* 협탁·스탠드·액자 */int sh=mat(0xf0dcb0,.8,.03);B(1.62,.22,-1.55,.24,.22,.2,.02,wood);B(1.62,.26,-1.345,.19,.09,.012,.006,dwood);C(1.62,.44,-1.55,.20,.06,.02,gold);C(1.62,.62,-1.55,.24,.17,.11,emit(0xffd08a,1.7));lamp(1.62,.75,-1.3,.12,0xffc070,1.7);
 rot(0,0,0);C(.15,.002,-.35,.012,.95,.95,texd(mat(0x8a4238,.95,.02),TRUG,0xd8b88a,1));
 {float q=(6.5f+1.95f)/6.5f;frame(-.25*q,1.42,-1.95,.2,.15,.02,.02,wood);B(-.25*q,1.42,-1.97,.2,.15,.012,0,mat(0x6aa078,.8,.03));B(-.25*q,1.36,-1.955,.2,.09,.006,0,mat(0x3f6a4a,.8,.03));}
 lamp(.6,2.7,2.8,.5,0xa8bcf0,3.6);EXPO=.95;}
/* ---- 4 할아버지 창고 ---- 빛줄기 */
static void s_shed(void){int pl=texd(mat(0x8a6242,.8,.03),TWOOD,0x5a3c26,1),fl=texd(mat(0x6a5038,.85,.03),TCLAY,0x4a3626,1);B(0,-.1,-1,4,.1,5,0,fl);
 for(int i=0;i<17;i++){float x=-2.8f+i*.35f;rot(0,0,1.5708f);B(x,1.3,-2.02+.02f*h3(i,1,1),1.5,.168,.03,.01,pl);rot0();}for(int i=0;i<2;i++)B(0,.55+i*1.35,-1.97,2.9,.06,.04,.012,dwood);
 for(int s=-1;s<=1;s+=2)for(int i=0;i<12;i++){rot(0,1.5708f,1.5708f);B(s*2.5,1.3,-2+i*.36,1.5,.17,.03,.01,pl);rot0();}
 for(int i=0;i<4;i++)B(0,2.62,-1.8+i*.9,2.9,.07,.06,.015,dwood);for(int i=0;i<18;i++){if(i==11)continue;rot(0,1.5708f,0);B(-2.9+i*.34,2.72,-.2,2.6,.02,.165,.006,pl);rot0();}
 spot(1.5,4.6,-1.3,.10,0xffdc9a,90,v(.35,.1,-.5),.965);FOG=.011;FOGC=hex(0xffe4b0);
 /* 선반·통·연장 */B(-1.35,1.52,-1.78,.62,.025,.17,.008,dwood);for(int s=-1;s<=1;s+=2)L(v(-1.35+s*.45,1.5,-1.62),v(-1.35+s*.45,1.3,-1.94),.018,dwood);
 int j1=mat(0x7a8a6a,.3,.05),j2=mat(0xb8703a,.35,.05),tin=metal(0x9aa0a0,.4);C(-1.8,1.545,-1.76,.2,.08,.08,j1);C(-1.8,1.745,-1.76,.04,.065,.065,tin);C(-1.55,1.545,-1.76,.15,.10,.09,j2);B(-1.25,1.61,-1.76,.12,.065,.1,.012,wood);C(-1.0,1.545,-1.76,.17,.07,.05,tin);S(-.86,1.61,-1.72,.06,j2);
 int rst=texd(metal(0x9a7a64,.55),TRUST,0x6a3018,1);/* 벽에 건 톱·삽·갈퀴 */B(.95,1.72,-1.9,.26,.06,.008,.004,tin);B(1.28,1.72,-1.89,.07,.09,.02,.02,wood);L(v(1.75,.05,-1.7),v(1.68,1.35,-1.9),.022,wood);rot(-.12,.1,0);B(1.76,.17,-1.68,.12,.17,.012,.01,rst);rot0();L(v(2.02,.05,-1.65),v(2.0,1.45,-1.9),.02,wood);L(v(1.88,.1,-1.63),v(2.16,.1,-1.63),.014,rst);for(int i=0;i<5;i++)L(v(1.88+i*.07,.1,-1.63),v(1.88+i*.07,.02,-1.52),.009,rst);
 /* 궤짝·작업대·짚단 */B(1.05,.27,-1.05,.36,.27,.26,.02,wood);B(1.05,.555,-1.05,.38,.025,.28,.012,dwood);for(int s=-1;s<=1;s+=2)B(1.05+s*.26,.28,-1.05,.03,.285,.266,.008,rst);B(1.05,.42,-.775,.05,.06,.012,.008,gold);
 B(1.12,.68,-1.05,.22,.10,.17,.012,texd(mat(0xa8805a,.9,.02),TPAPER,0x8a6440,1));int hay=texd(mat(0xd8b050,.95,.02),TWOOD,0xa87c2c,3);B(-1.55,.2,-1.0,.42,.2,.3,.05,hay);B(-1.45,.56,-1.1,.36,.17,.27,.05,hay);rot(0,.5,0);B(-.9,.15,-1.35,.3,.15,.22,.04,hay);rot0();
 C(.38,0,-1.55,.42,.17,.2,texd(mat(0x7a5030,.7,.03),TWOOD,0x50321c,1));for(int i=0;i<2;i++)C(.38,.08+i*.22,-1.55,.04,.19+i*.012,.193+i*.012,rst);
 L(v(-.35,2.6,-1.0),v(-.35,2.15,-1.0),.006,black);C(-.35,2.05,-1,.1,.09,.03,rst);S(-.35,2.03,-1,.045,emit(0xffc060,3));lamp(-.35,1.98,-.95,.05,0xffb860,1.1);
 for(int i=0;i<260;i++){float a=h3(i,1,9)*4-2,b=h3(i,2,9)*2.4f-1.7f,t=h3(i,3,9)*3.14f;L(v(a,.006,b),v(a+cosf(t)*.06f,.008,b+sinf(t)*.06f),.003,hay);}
 lamp(-.6,2.3,3.0,.5,0xffe0c8,4.5);EXPO=1.0;}
/* ---- 5 어머니 부엌 ---- */
static V skDay(V d){return mul(mixv(hex(0xd8ecff),hex(0x6ab0f0),sst(0,.5,d.y)),1.8f);}
static void s_kitchen(void){SKY=skDay;SUN=nrm(v(-.35,.75,-1));SUNC=mul(hex(0xffe8b8),6);int wl=texd(mat(0xf0e4cc,.6,.04),TTILE,0xc8b894,1),fl=texd(mat(0xb88a5c,.35,.05),TPLANK,0x8a6038,1),cb=texd(mat(0xd89a5a,.4,.05),TWOOD,0xb87a40,1),pw=mat(0xf6ecd8,.6,.04),top=texd(mat(0xf2ece0,.2,.06),TPAPER,0xd8d0c0,1);
 B(0,-.1,-1,4,.1,5,0,fl);float z=-1.9,x0=-.46,x1=.46,y0=1.02,y1=1.68;/* 창 */B((x0-3)/2,1.5,z-.1,(x0+3)/2,1.6,.1,0,wl);B((x1+3)/2,1.5,z-.1,(3-x1)/2,1.6,.1,0,wl);B(0,y0/2,z-.1,x1,y0/2,.1,0,wl);B(0,(y1+3.1)/2,z-.1,x1,(3.1-y1)/2,.1,0,wl);B(-3,1.5,0,.1,2,5,0,pw);B(3,1.5,0,.1,2,5,0,pw);
 frame(0,(y0+y1)/2,z+.01,x1,(y1-y0)/2,.035,.05,white);B(0,(y0+y1)/2,z,.016,.33,.02,.006,white);B(0,y0-.03,z+.1,.56,.02,.12,.01,white);plant(.28,y0-.01,z+.12,.75);plant(-.3,y0-.01,z+.12,.6);
 for(int s=-1;s<=1;s+=2)for(int i=0;i<4;i++)C(s*(.36+i*.05),y1-.28,z+.1,.32,.03,.028,mat(i&1?0xf07a6a:0xfbe4d8,.8,.03));
 /* 위·아래 찬장 */for(int i=0;i<7;i++){float x=-2.4f+i*.8f;if(i!=3){B(x,2.28,z+.17,.385,.42,.17,.02,cb);B(x,2.28,z+.345,.31,.34,.012,.01,cb);S(x+(i&1?.26:-.26),2.0,z+.38,.022,gold);}B(x,.42,z+.27,.385,.40,.27,.02,cb);B(x,.36,z+.55,.31,.27,.012,.01,cb);B(x,.74,z+.55,.31,.06,.012,.01,cb);S(x,.74,z+.585,.02,gold);S(x+(i&1?.24:-.24),.56,z+.585,.02,gold);}
 B(0,.87,z+.3,2.9,.035,.34,.015,top);
 /* 가스레인지·냄비·밥솥 */B(1.3,.915,z+.3,.34,.014,.24,.01,black);for(int s=-1;s<=1;s+=2)C(1.3+s*.17,.93,z+.3,.02,.09,.09,dark);int pot=metal(0xd8a878,.2);C(1.47,.95,z+.3,.17,.12,.125,pot);C(1.47,1.12,z+.3,.02,.13,.12,pot);S(1.47,1.16,z+.3,.02,black);L(v(1.33,1.06,z+.3),v(1.29,1.06,z+.36),.012,black);int kt=mat(0xc83a30,.18,.06);S(1.12,1.03,z+.3,.095,kt);C(1.12,1.1,z+.3,.03,.045,.03,black);L(v(1.04,1.05,z+.32),v(.96,1.12,z+.34),.016,kt);
 int rc=mat(0xf6f2ea,.2,.06);B(-1.0,1.03,z+.32,.17,.12,.16,.07,rc);B(-1.0,1.10,z+.32,.172,.012,.162,.01,steel);B(-1.0,.99,z+.485,.06,.035,.006,.004,emit(0x6affa0,1.2));
 for(int i=0;i<5;i++)C(-1.52,.905+i*.022,z+.3,.02,.11,.12,i&1?rc:mat(0x8ab0d0,.3,.05));C(-1.86,.905,z+.32,.18,.05,.055,wood);for(int i=0;i<4;i++)L(v(-1.86,.95,z+.32),v(-1.92+i*.04,1.25,z+.3+.02*i),.008,i&1?wood:steel);
 L(v(.75,1.72,z+.04),v(1.9,1.72,z+.04),.01,steel);for(int i=0;i<4;i++){float x=.86f+i*.24f;L(v(x,1.72,z+.05),v(x,1.42,z+.05),.008,steel);if(i&1)S(x,1.38,z+.06,.05,steel);else B(x,1.36,z+.05,.035,.06,.008,.006,steel);}
 /* 식탁보 없는 둥근 매트 */C(0,.002,-.3,.012,1.15,1.15,texd(mat(0xf0c890,.95,.02),TRUG,0xe07a5a,.85));
 L(v(0,3,-.9),v(0,2.42,-.9),.008,black);C(0,2.28,-.9,.16,.24,.05,mat(0xf0b83a,.35,.05));S(0,2.28,-.9,.07,emit(0xffe8b0,4));
 lamp(-1.2,2.9,3.0,.6,0xffecd4,6.5);lamp(0,2.15,-.9,.08,0xffdca0,1.0);EXPO=.74;}
/* ---- 6 로봇 드릴 격납고 ---- var 0 일본(푸른 빛) · 1 중국(붉은 빛) */
static void s_hangar(int cn){int wl=texd(metal(cn?0x7a5a56:0x5a6a80,.5),TPANEL,cn?0x2a1a18:0x1a222c,1),fl=texd(mat(cn?0x7a6a64:0x6a727c,.42,.05),TCONC,cn?0x5a4a46:0x4c545e,1),be=metal(cn?0x8a4a3a:0x6a7a90,.45),yb=texd(mat(0xf2b82a,.45,.05),TSTRIPE,0x1a1a1c,1);
 B(0,-.1,-1.5,6,.1,6,0,fl);B(0,2,-4.2,6,2.8,.1,0,wl);B(-3.4,2,0,.1,2.8,6,0,wl);B(3.4,2,0,.1,2.8,6,0,wl);
 /* 격자 기둥과 지붕틀 */for(int i=0;i<4;i++){float z=-3.8f+i*1.25f;for(int s=-1;s<=1;s+=2){B(s*3.0,1.8,z,.05,1.9,.05,.01,be);B(s*2.75,1.8,z,.05,1.9,.05,.01,be);for(int k=0;k<9;k++)L(v(s*3.0,.1+k*.42,z),v(s*2.75,.31+k*.42,z),.018,be);}
  B(0,3.35,z,3,.05,.05,.01,be);B(0,3.0,z,3,.04,.05,.01,be);for(int k=0;k<15;k++)L(v(-2.9+k*.4,3.0,z),v(-2.7+k*.4,3.35,z),.018,be);}
 /* 문(뒤) */for(int i=0;i<6;i++)B(-1.5+i*.6,1.35,-4.05,.28,1.35,.05,.02,metal(cn?0xa87060:0x8a98a8,.4));B(0,2.76,-4.02,1.9,.07,.07,.015,yb);
 /* 정비대 */C(0,0,-.75,.10,.95,.9,dark);C(0,.10,-.75,.03,.84,.84,yb);C(0,.13,-.75,.02,.74,.74,metal(0x8a929a,.3));C(0,.135,-.75,.02,.30,.30,black);
 for(int s=-1;s<=1;s+=2){B(s*1.15,1.05,-1.5,.07,1.05,.09,.02,be);B(s*1.15,.06,-1.5,.2,.06,.22,.02,dark);L(v(s*1.15,1.9,-1.5),v(s*.62,1.55,-1.0),.035,mat(0xe08a2a,.4,.05));S(s*1.15,1.9,-1.5,.07,dark);S(s*.62,1.55,-1.0,.055,dark);L(v(s*.62,1.55,-1.0),v(s*.5,1.25,-.85),.024,steel);}
 /* 공구함·상자·모니터 */B(-2.0,.32,-2.2,.38,.32,.25,.02,red);for(int i=0;i<4;i++){B(-2.0,.12+i*.14,-1.94,.33,.055,.01,.006,mat(0xd84a3a,.35,.05));L(v(-2.15,.12+i*.14,-1.92),v(-1.85,.12+i*.14,-1.92),.008,steel);}
 B(2.05,.28,-2.3,.3,.28,.28,.02,wood);B(2.35,.2,-1.75,.22,.2,.2,.02,wood);B(1.95,.72,-2.3,.2,.16,.2,.015,wood);C(1.55,0,-2.7,.5,.18,.18,mat(0x2a6ab0,.4,.05));C(1.18,0,-2.9,.5,.18,.18,mat(0x2a6ab0,.4,.05));
 B(-1.55,.95,-2.6,.03,.95,.03,.01,dark);B(-1.55,1.5,-2.52,.32,.2,.03,.015,black);B(-1.55,1.5,-2.485,.28,.16,.004,.002,emit(cn?0xffb04a:0x4ad0ff,1.8));
 B(0,.004,.42,3.2,.004,.045,0,mat(0xf2c23a,.5,.04));
 if(cn)for(int s=-1;s<=1;s+=2){for(int q=0;q<2;q++){float x=s*(1.42f+q*.75f),z=-1.1f-q*.9f,y=1.95;L(v(x,3,z),v(x,y+.2,z),.006,gold);S(x,y,z,.17,emit(0xff3a24,1.25));C(x,y+.14,z,.04,.09,.07,gold);C(x,y-.18,z,.04,.07,.09,gold);for(int i=0;i<7;i++)C(x+cosf(i*.9f)*.04f,y-.42,z+sinf(i*.9f)*.04f,.25,.005,.007,red);lamp(x,y,z+.2,.1,0xff6a40,.7);}}
 spot(0,3.9,-.4,.16,0xfff2d8,70,v(0,0,-.75),.93);spot(-2.2,3.4,1.0,.2,cn?0xffb080:0x9ac8ff,16,v(-1.4,0,-1.6),.86);spot(2.2,3.4,1.0,.2,cn?0xffb080:0x9ac8ff,16,v(1.4,0,-1.6),.86);FOG=.006;FOGC=cn?hex(0xffe0c0):hex(0xd8e8ff);lamp(0,2.6,3.4,.5,cn?0xffd8c0:0xc8dcff,3);EXPO=.95;}
/* ---- 7 회의실(일본 정부) / 연구실(중국) ---- 벽 화면: 0 (20,18)-(140,98) · 1 (18,18)-(168,128) */
static void s_brief(int cn){int wl=texd(mat(cn?0x4a5a66:0x6a5a48,.6,.04),TPLAST,cn?0x3e4d58:0x5c4d3c,1),fl=texd(mat(cn?0x8a949c:0x8a5a3a,cn?.25:.3,.05),cn?TCONC:TPLANK,cn?0x6a747c:0x5e3a22,1);B(0,-.1,-1,4,.1,5,0,fl);B(0,1.6,-2.4,4,1.9,.1,0,wl);B(-3.2,1.6,0,.1,2,5,0,wl);B(3.2,1.6,0,.1,2,5,0,wl);
 if(cn)scr(18,18,168,128,-2.2,emit(0x0c3040,.7),.03,steel);else scr(20,18,140,98,-2.2,emit(0x0c2838,.7),.035,black);
 if(!cn){for(int i=0;i<9;i++)B(-3+i*.75,.40,-2.26,.34,.38,.03,.015,dwood);B(0,.80,-2.24,3.2,.03,.03,.01,wood);
  C(.98,0,-1.8,.05,.16,.14,gold);C(.98,.05,-1.8,2.15,.018,.018,gold);S(.98,2.22,-1.8,.04,gold);
  /* 긴 탁자 */B(-.1,.62,-1.0,1.45,.035,.36,.02,dwood);B(-.1,.32,-.72,1.35,.27,.02,.01,wood);for(int i=0;i<3;i++){B(-.9+i*.8,.665,-1.0,.15,.006,.11,.004,white);C(-.62+i*.8,.655,-.9,.10,.035,.04,mat(0xf4f4f0,.2,.06));}
  B(1.9,.85,-2.05,.34,.85,.18,.02,dwood);for(int k=0;k<4;k++)book(1.62,.22+k*.40,-1.93,8,k+4);plant(2.25,0,-1.2,1.7);plant(-2.0,0,-1.5,1.9);
 }else{B(1.75,.42,-1.85,.62,.42,.28,.02,mat(0xe8ecf0,.3,.05));B(1.75,.86,-1.85,.66,.025,.32,.012,steel);
  for(int i=0;i<4;i++){static const unsigned c[]={0x4ad0ff,0x6aff9a,0xffb04a,0xd08aff};float x=1.3f+i*.17f;C(x,.885,-1.8,.13+.05*(i&1),.05,.03,emit(c[i],.5));C(x,1.02+.05*(i&1),-1.8,.05,.022,.022,mat(0xf0f4f8,.1,.08));}
  B(2.12,1.05,-1.85,.11,.16,.1,.03,white);C(2.12,1.2,-1.80,.16,.03,.03,black);B(.62,.5,-2.0,.2,.5,.2,.02,steel);for(int i=0;i<6;i++){B(.62,.12+i*.15,-1.79,.16,.05,.01,.006,black);for(int k=0;k<4;k++)S(.52+k*.05,.12+i*.15,-1.78,.009,emit(k&1?0x6aff9a:0x4ad0ff,3));}
  /* 지구 단면 모형 */C(-1.35,0,-1.4,.42,.2,.16,dark);S(-1.35,.72,-1.4,.30,mat(0x2f7ab0,.25,.06));C(-1.35,.42,-1.4,.02,.22,.22,gold);plant(-2.25,0,-1.6,1.6);B(.62,1.12,-2.0,.12,.1,.1,.02,texd(mat(0x7a6a5a,.9,.02),TROCK,0x4a3a30,2));}
 for(int i=0;i<3;i++){B(-1.4+i*1.4,2.98,-.9,.5,.02,.18,.01,emit(cn?0xe0f0ff:0xfff0d8,2.2));lamp(-1.4+i*1.4,2.8,-.9,.25,cn?0xd8ecff:0xffe8c8,2.6);}lamp(.4,2.6,3.2,.5,cn?0xdcecff:0xfff0dc,7);EXPO=.95;}
/* ---- 8 다다미방(일본) / 찻집 방(중국) ---- */
static void s_inn(int cn){int fl=cn?texd(mat(0x9a5a3a,.3,.05),TPLANK,0x6a3820,1):texd(mat(0xc8b878,.8,.03),TTATAMI,0xb0a060,1),wl=texd(mat(cn?0xe8d8bc:0xe2d6b8,.85,.03),TPLAST,cn?0xd8c4a0:0xd2c4a0,1),fr=cn?mat(0x8a2a1e,.3,.05):dwood;SKY=skDay;
 B(0,-.1,-1,4,.1,5,0,fl);B(0,2.72,-2,3.4,.7,.06,0,wl);B(0,1.2,-2.12,3.4,1.5,.03,0,fr);B(-3.2,1.5,0,.1,2,5,0,wl);B(3.2,1.5,0,.1,2,5,0,wl);
 int pa=emit(cn?0xffdca8:0xffeccc,.62);MT[pa].tex=TSHOJI;for(int i=0;i<5;i++){float x=-2.36f+i*1.18f,y=1.06;B(x,y,-2.03,.56,.98,.008,0,pa);frame(x,y,-1.98,.55,.97,.03,.03,fr);
  if(!cn){for(int k=1;k<3;k++)B(x-.55+k*.367,y+.12,-1.985,.010,.84,.012,.004,fr);for(int k=1;k<5;k++)B(x,y-.70+k*.42,-1.985,.55,.010,.012,.004,fr);B(x,y-.80,-1.985,.54,.16,.014,.004,wood);}
  else{for(int k=1;k<6;k++){B(x-.55+k*.183,y+.2,-1.985,.009,.74,.012,.003,fr);}for(int k=0;k<7;k++)B(x,y-.5+k*.23,-1.985,.55,.009,.012,.003,fr);frame(x,y+.25,-1.98,.2,.27,.018,.016,fr);B(x,y-.76,-1.985,.54,.2,.016,.006,fr);frame(x,y-.76,-1.965,.42,.12,.012,.01,gold);}}
 B(0,2.08,-1.95,3.3,.05,.06,.012,fr);B(0,.02,-1.95,3.3,.035,.08,.01,fr);for(int i=0;i<2;i++)B(-2.95+i*5.9,1.4,-1.9,.08,1.5,.08,.015,fr);
 if(!cn){C(-1.72,.34,-1.15,.045,.5,.5,dwood);C(-1.72,0,-1.15,.34,.09,.12,dwood);C(-1.85,.385,-1.1,.09,.045,.055,mat(0x5a8a6a,.3,.05));C(-1.55,.385,-1.2,.10,.075,.09,mat(0x3a4a5a,.35,.05));S(-1.55,.52,-1.2,.03,black);
  for(int s=0;s<2;s++)B(-1.25-s*.95,.05,-.75-s*.1,.22,.05,.2,.045,mat(0x8a3a4a,.9,.02));int pap=emit(0xffe0a8,1.5);B(2.2,.38,-1.55,.17,.34,.17,.02,pap);frame(2.2,.38,-1.37,.17,.34,.014,.014,dwood);lamp(2.1,.5,-1.2,.1,0xffc880,1.0);}
 else{for(int s=-1;s<=1;s+=2){float x=s*1.62,z=-1.25,y=1.98;L(v(x,3.3,z),v(x,y+.2,z),.007,gold);S(x,y,z,.20,emit(0xff4a2c,1.1));C(x,y+.16,z,.04,.1,.08,gold);C(x,y-.20,z,.04,.08,.1,gold);for(int i=0;i<8;i++)C(x+cosf(i*.8f)*.05f,y-.48,z+sinf(i*.8f)*.05f,.29,.006,.008,red);lamp(x,y-.1,z+.3,.1,0xff7a50,.8);}
  B(-1.72,.52,-1.2,.42,.03,.32,.02,fr);for(int s=-1;s<=1;s+=2)for(int q=-1;q<=1;q+=2)C(-1.72+s*.34,0,-1.2+q*.24,.5,.03,.035,fr);S(-1.72,.66,-1.2,.10,mat(0x2f6a9a,.15,.06));C(-1.72,.74,-1.2,.03,.05,.03,mat(0xf0f0e8,.2,.06));L(v(-1.63,.68,-1.2),v(-1.53,.75,-1.17),.018,mat(0x2f6a9a,.15,.06));for(int i=0;i<2;i++)C(-1.98+i*.5,.55,-1.05,.05,.03,.04,white);
  plant(2.15,0,-1.45,1.6);}
 lamp(-.4,2.6,3.2,.6,0xfff0d8,7.5);EXPO=.88;}
/* ---- 9 영웅의 전당 ---- 왼쪽 푸른 빛(먼 나라) · 오른쪽 금빛 */
static void s_hall(float split){int fl=mat(0x1c1820,.1,.07),wl=texd(mat(0x4a3a40,.7,.04),TPLAST,0x3a2c32,1),pl=mat(0x8a2018,.3,.05),st=texd(mat(0x8a8078,.6,.04),TCLAY,0x6a625c,1);B(0,-.1,-1,5,.1,6,0,fl);B(0,1.8,-3.2,5,2.2,.1,0,wl);
 for(int i=0;i<8;i++){float x=-3.15f+i*.9f;int l=x<X(split)*1.45f;int m=l?mat(0x2a4a7a,.35,.05):pl;C(x,.16,-2.6,2.9,.13,.12,m);C(x,0,-2.6,.16,.2,.15,st);C(x,.16,-2.6,.05,.15,.14,gold);C(x,2.55,-2.6,.05,.14,.15,gold);B(x+.45,1.55,-3.05,.27,.78,.02,.01,mat(l?0x24406a:0x6a1a16,.7,.03));frame(x+.45,1.55,-3.02,.27,.78,.014,.012,gold);S(x+.45,1.62,-3.0,.09,gold);}
 B(0,2.72,-2.5,4,.10,.16,.02,dwood);B(0,2.9,-2.5,4,.05,.2,.02,gold);
 B(0,.05,-.95,2.6,.05,1.0,.02,st);B(0,.10,-1.2,2.4,.05,.8,.02,st);B(0,.152,-1.2,2.3,.004,.72,0,mat(0x6a1a1a,.9,.02));
 for(int s=-1;s<=1;s+=2){float x=s*2.35,z=-1.4;C(x,0,z,.75,.09,.06,dark);C(x,.75,z,.12,.08,.2,gold);S(x,.95,z,.12,emit(s<0?0x5ab0ff:0xffb040,5));lamp(x,1.1,z+.1,.12,s<0?0x5ab0ff:0xffa840,3);}
 spot(X(split)-1.0,3.8,.4,.2,0x7ab8ff,30,v(X(split)-.75,0,-.7),.90);spot(X(split)+1.1,3.8,.6,.2,0xffd488,46,v(X(split)+.95,0,-.7),.87);FOG=.005;FOGC=v(1,1,1);lamp(.6,2.6,3.4,.5,0xffe8d0,4);EXPO=1.05;}
/* ---- 11 화산 분화(일본 속보) ---- */
static V skVol(V d){float y=d.y/.09f;V c=mixv(hex(0xff7a3a),mixv(hex(0x8a2a2a),hex(0x1c1424),sst(.3,1.0,y)),sst(-.05,.5,y));float cl=fbm(v(d.x*8,d.y*50,3),5);c=mixv(c,hex(0x2a1a22),sst(.45,.7,cl)*sst(.2,.8,y)*.8f);return mul(c,.55f);}
static void mtn(float x,float y,float z,float r,float h,int m,int seed){for(int i=0;i<9;i++){float a=i*2.4f+seed,q=i?r*(.25f+.42f*h3(i,seed,1)):0,hh=h*(i?.42f+.42f*h3(i,seed,2):1),rr=r*(i?.42f+.25f*h3(i,seed,3):.72f);float p[6][2]={{0,rr},{hh*.28f,rr*.66f},{hh*.58f,rr*.36f},{hh*.82f,rr*.16f},{hh*.96f,rr*.06f},{hh,rr*.01f}};lathe(x+cosf(a)*q,y,z+sinf(a)*q*.6f,(const float(*)[2])p,6,8,m);}}
static void tree(float x,float y,float z,float s,int leaf,int tr,int seed){C(x,y,z,s*.7f,s*.10f,s*.06f,tr);for(int i=0;i<7;i++){float a=i*2.4f,r=i?s*.30f:0;S(x+cosf(a)*r,y+s*(.95f+.22f*h3(i,seed,1))+(i?0:s*.18f),z+sinf(a)*r,s*(.30f+.12f*h3(i,seed,2)),leaf);}}
static void s_volcano(void){SKY=skVol;SUN=nrm(v(.8,.4,.35));SUNC=mul(hex(0xff9a80),.9);const float Q=.50f,Z=-11;int mt=texd(mat(0x5a4a58,.9,.02),TSNOW,0xe8dfe8,1.25),lava=emit(0xff6a14,5),ash=texd(mat(0x6a5860,.95,.01),TLEAF,0x3a2f36,1),fo=texd(mat(0x34463a,.9,.02),TLEAF,0x1e2c24,1),sea=texd(mat(0x141c2c,.08,.05),TSEA,0,1);
 float q[6][2]={{0,8.4},{.8,5.4},{1.9,3.1},{3.1,1.65},{4.1,.92},{4.6,.66}};for(int i=0;i<6;i++){q[i][0]*=Q;q[i][1]*=Q;}lathe(0,-.4,Z,(const float(*)[2])q,6,16,mt);float top=-.4f+q[5][0];C(0,top-.03,Z,.05,q[5][1]*.86f,q[5][1]*.80f,lava);
 for(int k=0;k<4;k++){float a=(k-1.5f)*.46f+.05f,x0=0,y0=0,z0=0;int n=k==1?26:k==2?20:12;for(int i=0;i<n;i++){float h=q[5][0]-i*.058f,r=q[5][1];for(int j=0;j<5;j++)if(h>=q[j][0]&&h<=q[j+1][0]){float t=(h-q[j][0])/(q[j+1][0]-q[j][0]);r=mixf(q[j][1],q[j+1][1],t);r-=.10f*Q*4*t*(1-t)*(q[j][1]-q[j+1][1])/2;}float aa=a+.13f*sinf(i*.55f+k*2);float x=sinf(aa)*r,zz=Z+cosf(aa)*r;if(i)L(v(x0,y0,z0),v(x,h-.4f,zz),.050f-.0014f*i,lava);x0=x;y0=h-.4f;z0=zz;}}
 for(int i=0;i<260;i++){float t=i/260.f,a=h3(i,1,6)*6.283f,r=(.16f+t*.35f+t*t*1.5f)*sqrtf(h3(i,2,6));S(cosf(a)*r+t*t*1.5f,top+.06f+t*1.75f+(h3(i,3,6)-.5f)*.2f,Z+sinf(a)*r*.7f,.13f+t*.42f*(.5f+.6f*h3(i,4,6)),ash);}
 for(int i=0;i<60;i++){float a=(h3(i,1,7)-.5f)*2.0f,t=.2f+h3(i,2,7);S(a*t*.95f,top+t*1.15f*(1-.35f*t)*h3(i,4,7)*1.3f,Z+.5f+h3(i,3,7),.012f+.022f*h3(i,5,7),lava);}
 B(0,-.45,-3.6,30,.05,3.4,0,sea);for(int i=0;i<190;i++){float x=(h3(i,1,8)-.5f)*12,z=-6.9f-h3(i,2,8)*1.2f;S(x,-.32f+.12f*h3(i,3,8),z,.18f+.14f*h3(i,4,8),fo);}
 int hs=mat(0x4a3e48,.7,.03),wn=emit(0xffc060,2.2);for(int i=0;i<30;i++){float x=(i-14.5f)*.36f+h3(i,1,9)*.2f,z=-6.2f-h3(i,2,9)*.4f,h=.10f+.10f*h3(i,3,9);B(x,-.4f+h,z,.11,h,.10,.005,hs);G(x,-.4f+2*h,z,.145,.135,.02,.135,.09,hs);for(int k=0;k<2;k++)B(x-.04f+k*.08f,-.4f+h*1.2f,z+.102f,.018,.026,.004,0,wn);}
 lamp(0,top+.35f,Z+.5f,.25,0xff7a28,16);lamp(0,1.0,Z+3.4f,.3,0xff6a24,3);lamp(3.5,3,-5,.6,0xff9a80,12);HZ=.03;HZC=mul(hex(0xa83c28),.45);EXPO=1.1;}
/* ---- 12 황사에 덮인 도시(중국 속보) ---- */
static V skDust(V d){float y=d.y/.09f;V c=mixv(hex(0xf0b468),hex(0xb87034),sst(0,1,y));float k=dot(d,nrm(v(-.10,.055,-1)));c=add(c,mul(hex(0xffe0a0),powf(fmaxf(k,0),500)*.9f));float cl=fbm(v(d.x*7,d.y*40,5),5);return mul(mixv(c,hex(0x9a6030),sst(.4,.7,cl)*.6f),.75f);}
static void roof(float x,float y,float z,float w,float d,float h,int m){G(x,y,z,w,d,w*.62f,d*.45f,h,m);for(int s=-1;s<=1;s+=2){L(v(x+s*w,y,z+d),v(x+s*w*1.1f,y+.06f*w,z+d*1.06f),.02f*w+.006f,m);}}
static void s_dust(void){SKY=skDust;SUN=nrm(v(-.35,.5,.25));SUNC=mul(hex(0xffc888),2.2);int gr=texd(mat(0x9a7a56,.95,.02),TCLAY,0x7a5c3e,1),rd=mat(0x9a2a1e,.45,.05),rf=mat(0x5a6a5a,.5,.05),st=texd(mat(0xb0a090,.8,.03),TCLAY,0x8a7a68,1),bk=mat(0x140c08,1,0);B(0,-.1,-8,40,.1,16,0,gr);
 for(int i=0;i<34;i++){float x=(h3(i,1,3)-.5f)*15,z=-7-h3(i,2,3)*7,h=.7f+1.9f*h3(i,3,3);if(z>-10){if(fabsf(x)<3.2f)continue;}int m=texd(mat(0x8a8078,.6,.04),TWIN,0x3a4650,1.6f+h3(i,4,3));rot(0,(h3(i,5,3)-.5f)*.3f,(h3(i,6,3)>.75f)?.07f:0);B(x,h,z,.36f+.22f*h3(i,7,3),h,.36,.01,m);rot0();}
 /* 성문(지어낸 2층 누각) */float z=-7.6;G(0,0,z,1.9,.6,1.78,.52,.86,st);B(0,.32,z+.50,.24,.33,.12,.1,bk);B(0,.88,z,1.84,.04,.58,.01,st);for(int i=0;i<15;i++)B(-1.75+i*.25,.97,z+.53,.07,.06,.04,.005,st);
 for(int k=0;k<2;k++){float w=1.25f-k*.28f,y=.93f+k*.62f;B(0,y+.2f,z,w*.86f,.2,.3f-k*.05f,.005,rd);for(int i=0;i<9-k*2;i++){float x=-w*.95f+i*(w*1.9f/(8-k*2));C(x,y,z+.40f-k*.06f,.40,.030,.028,rd);}B(0,y+.40f,z,w,.025,.42f-k*.05f,.005,mat(0x2f5a6a,.5,.04));roof(0,y+.42f,z,w*1.22f,.62f-k*.08f,.22,rf);}
 /* 갈라진 땅 */float x0=-.1,z0=1.2;for(int i=0;i<16;i++){float x=x0+(h3(i,1,4)-.42f)*.55f,zz=z0-.34f,w=.075f*(1-i/20.f);V a=v(x0,.001,z0),b=v(x,.001,zz);V u=nrm(sub(b,a));rot(0,atan2f(u.x,u.z),0);V c=mul(add(a,b),.5f);B(c.x,.002,c.z,w,.004,len(sub(b,a))/2+w*.7f,.0,bk);rot0();if(i%3==1){float s=i&1?1:-1;rot(0,s*1.0f,0);B(x+s*.22f,.002,zz-.05f,.03,.004,.28,0,bk);rot0();}x0=x;z0=zz;}
 for(int i=0;i<90;i++){float a=h3(i,1,5),b=h3(i,2,5),c=h3(i,3,5);rot(a*6,b*6,c*6);float s=.025f+.09f*c*c;G((a-.5f)*4.4f,s*.4f,.9f-b*4.2f,s,s*.9f,s*.6f,s*.5f,s,st);rot0();}
 for(int s=-1;s<=1;s+=2){rot(.0,0,s*.13f);C(s*1.42f,0,-.9,1.75,.028,.02,mat(0x3a3430,.5,.05));rot0();}
 lamp(0,3.2,4,.6,0xffd8a8,8);HZ=.055;HZC=mul(hex(0xd89a58),.58);EXPO=.95;}
/* ---- 세계 투어 카드 배경 ---- (가운데 아래에 랜드마크 그림이 놓임) */
static V skT1(V d){float y=d.y/.12f;V c=mixv(hex(0xffb48a),mixv(hex(0x9a5a9a),hex(0x1a2458),sst(.35,1.05,y)),sst(0,.5,y));float s=ns(v(d.x*300,d.y*300,d.z*300));if(s>.87f&&y>.4f)c=add(c,mul(v(1,1,1),(s-.87f)*12));float cl=fbm(v(d.x*7,d.y*55,4),5);c=mixv(c,hex(0xff9aa0),sst(.5,.72,cl)*(1-sst(.5,.9,y))*.6f);return mul(c,.62f);}
static void s_tkr(void){SKY=skT1;SUN=nrm(v(-.6,.55,.55));SUNC=mul(hex(0xffd0a0),1.9);int pv=texd(mat(0xb8aa98,.75,.03),TTILE,0x7a6e60,2.6),wl=mat(0xe8dcc4,.7,.03),br=texd(mat(0xa86848,.8,.03),TTILE,0xd8c8b0,.9),tl=mat(0x39424c,.5,.05),rd=mat(0xa8362a,.45,.05),gn=mat(0x2f7a68,.45,.05),mt=texd(mat(0x9a90a0,.9,.02),TSNOW,0xc8bcc8,9),pk=texd(mat(0xf6a8c0,.8,.03),TLEAF,0xffd8e2,1),pn=texd(mat(0x3a6a46,.8,.03),TLEAF,0x24482f,1),tr=mat(0x5a3a28,.8,.03);
 B(0,-.1,-2,30,.1,14,0,pv);
 mtn(-1.2,-.3,-15,4.6,3.3,mt,3);mtn(4.4,-.3,-17,4.2,2.5,mt,5);mtn(-7,-.3,-17,4.4,2.5,mt,8);
 for(int s=-1;s<=1;s+=2)for(int k=0;k<2;k++){float x=s*(2.35f+k*2.1f),z=-3.3f;B(x,.42,z,1.05,.42,.14,.01,k==0?wl:br);B(x,.18,z+.145,1.05,.18,.012,0,br);G(x,.84,z,1.12,.34,1.12,.03,.24,tl);for(int i=0;i<15;i++)L(v(x-1.05f+i*.15f,.86,z+.33),v(x-1.05f+i*.15f,1.08,z+.03),.022,tl);L(v(x-1.12,1.09,z),v(x+1.12,1.09,z),.045,tl);for(int i=0;i<4;i++)C(x-.9f+i*.6f,.36,z+.17,.48,.035,.035,rd);B(x,.80,z+.16,1.05,.035,.02,.004,gn);}
 for(int s=-1;s<=1;s+=2){tree(s*1.75f,0,-1.7,.62,pk,tr,s+3);tree(s*1.32f,0,-2.7,.72,s>0?pn:pk,tr,s+6);tree(s*2.4f,0,-2.5,.8,pn,tr,s+9);tree(s*1.55f,0,.15,.34,s>0?pk:pn,tr,s+12);C(s*.98f,0,-.35,.40,.05,.035,mat(0xb0a698,.7,.03));B(s*.98f,.48,-.35,.085,.08,.085,.012,emit(0xffc070,1.6));G(s*.98f,.56,-.35,.13,.13,.02,.02,.10,mat(0x8a8078,.7,.03));lamp(s*.98f,.48,-.12,.06,0xffb060,.5);}
 lamp(1.6,2.8,4.5,.6,0xffe0d0,8);HZ=.038;HZC=mul(hex(0xc88aa8),.42);EXPO=.95;}
static V skT2(V d){float y=d.y/.12f;V c=mixv(hex(0xffd8a8),mixv(hex(0xf08a7a),hex(0x5a5aa8),sst(.4,1.1,y)),sst(0,.55,y));float k=dot(d,nrm(v(-.105,.055,-1)));if(k>.99962f)c=v(3.4,.9,.5);c=add(c,mul(hex(0xff9060),powf(fmaxf(k,0),260)*.5f));float cl=fbm(v(d.x*6,d.y*60,9),5);c=mixv(c,hex(0xffe8dc),sst(.48,.7,cl)*(1-sst(.6,1,y))*.6f);return mul(c,.66f);}
static void s_tjp(void){SKY=skT2;SUN=nrm(v(.55,.6,.5));SUNC=mul(hex(0xffdcb8),1.9);int gr=texd(mat(0x7aa456,.9,.02),TCLAY,0x5c8840,1),fj=texd(mat(0x5a6a94,.9,.02),TSNOW,0xf2f2fa,3.1),pk=texd(mat(0xf49ab8,.8,.03),TLEAF,0xffd4e2,1),pn=texd(mat(0x3f6e48,.8,.03),TLEAF,0x28502f,1),tr=mat(0x4a3028,.8,.03),wt=texd(mat(0x2a6a8a,.06,.06),TSEA,0,1),st=texd(mat(0x9a948c,.85,.03),TROCK,0x6e6860,1.4),vm=mat(0xd03a26,.35,.05);
 B(0,-.12,-1.6,30,.1,2.6,0,gr);B(0,-.2,-10,40,.1,6.4,0,wt);{static const float a[][2]={{0,8.2},{.9,5.6},{2.0,3.5},{3.2,1.9},{4.2,.95},{4.75,.62},{4.8,.5}};lathe(3.1,-.4,-18,a,7,14,fj);}
 for(int i=0;i<60;i++){float x=(h3(i,1,3)-.5f)*18;S(x,-.05+.1*h3(i,2,3),-13.5f-h3(i,3,3)*1.5f,.25f+.3f*h3(i,4,3),i&1?pn:texd(mat(0x4a7a5a,.8,.03),TLEAF,0x30583c,1));}
 for(int s=-1;s<=1;s+=2){tree(s*1.5f,0,-1.3,.72,pk,tr,s+2);tree(s*2.1f,0,-2.2,.85,pk,tr,s+5);tree(s*1.2f,0,-2.8,.6,pn,tr,s+8);tree(s*1.62f,0,.2,.36,pk,tr,s+11);}
 for(int i=0;i<30;i++){float a=(h3(i,1,8)-.5f)*3.6f;rot(a,a*3,a*2);float r=.06f+.09f*h3(i,2,8);G(a,.02,.35f+.3f*h3(i,3,8),r,r*.9f,r*.6f,r*.6f,r,st);rot0();}
 {float x=-1.02,z=-.35;for(int s=-1;s<=1;s+=2)C(x+s*.19f,0,z,.60,.026,.022,vm);B(x,.63,z,.33,.028,.04,.01,vm);B(x,.675,z,.36,.018,.05,.008,mat(0x1e1a1e,.4,.05));B(x,.52,z,.25,.018,.024,.006,vm);}
 for(int i=0;i<90;i++){rot(h3(i,1,9)*6,h3(i,2,9)*6,0);B((h3(i,3,9)-.5f)*3.6f,h3(i,4,9)*2.0f,-1.2f+h3(i,5,9)*1.8f,.016,.002,.012,.001,pk);rot0();}
 lamp(-1.6,2.8,4.5,.6,0xffe8dc,8);HZ=.042;HZC=mul(hex(0xf0a89a),.42);EXPO=.92;}
static V skT3(V d){float y=d.y/.12f;V c=mixv(hex(0xffd890),mixv(hex(0xf07a4a),hex(0x7a2a4a),sst(.4,1.1,y)),sst(0,.6,y));float k=dot(d,nrm(v(.095,.06,-1)));if(k>.99968f)c=v(4,3.2,1.6);c=add(c,mul(hex(0xffd080),powf(fmaxf(k,0),260)*.7f));float cl=fbm(v(d.x*6,d.y*52,2),5);c=mixv(c,hex(0xffb08a),sst(.48,.7,cl)*.55f);return mul(c,.66f);}
static void s_tcn(void){SKY=skT3;SUN=nrm(v(.5,.45,.6));SUNC=mul(hex(0xffc890),2.0);int mt=texd(mat(0x6a7a56,.9,.02),TSNOW,0x9aa070,30),mf=texd(mat(0x7a6a72,.9,.02),TSNOW,0xa09098,30),st=texd(mat(0xb09a7c,.8,.03),TTILE,0x7a6850,.45),pn=texd(mat(0x3f6a3c,.8,.03),TLEAF,0x2a4a28,1),rd=texd(mat(0xd0602c,.8,.03),TLEAF,0xf0a03a,1),tr=mat(0x4a3426,.8,.03),gr=texd(mat(0x7a8a4a,.9,.02),TCLAY,0x5a6a34,1);
 B(0,-.12,-1.6,30,.1,3,0,gr);
 for(int i=0;i<7;i++)mtn(-9+i*3.0f,-.6,-17-2*h3(i,2,2),2.9f+h3(i,1,2),2.7f+1.0f*h3(i,3,2),mf,i+2);for(int i=0;i<6;i++)mtn(-6+i*2.4f,-.5,-9.5f-1.2f*h3(i,2,4),1.9f,1.15f+.75f*h3(i,3,4),mt,i+20);
 for(int s=-1;s<=1;s+=2){tree(s*1.62f,0,-1.2,.62,s>0?rd:pn,tr,s+3);tree(s*2.2f,0,-2.1,.8,s>0?pn:rd,tr,s+6);tree(s*1.4f,0,-2.9,.7,pn,tr,s+9);tree(s*1.55f,0,.2,.34,s>0?pn:rd,tr,s+12);}
 lamp(-1.6,2.8,4.5,.6,0xffe0c0,8);HZ=.05;HZC=mul(hex(0xf0a070),.46);EXPO=.92;}
/* 무한의 땅: 땅 단면 + 보랏빛 밤 */
static V skT4(V d){float y=(d.y+.0f)/.12f;V c=mixv(hex(0x9a4ad0),hex(0x120a34),sst(-.1,.9,y));float s=ns(v(d.x*260,d.y*260,d.z*260));if(s>.85f)c=add(c,mul(v(1,.95,1),(s-.85f)*14));float a=fbm(v(d.x*5,2,1),4);float cur=expf(-powf((y-.55f-(a-.5f)*1.2f)*3.2f,2));c=add(c,mul(mixv(hex(0x3affc0),hex(0xa060ff),sst(.35,.65,a)),cur*.55f*(d.y>0)));return mul(c,.7f);}
static void s_tinf(void){SKY=skT4;SUN=nrm(v(-.5,.7,.6));SUNC=mul(hex(0xc8b0ff),1.1);static const unsigned c1[]={0x8a5a38,0xb08250,0x8a7c70,0x565a68,0x4a4a8a,0x7a2a1a},c2[]={0x6a4228,0x8a6238,0x6a5e54,0x3c404c,0x34346a,0x4a1810};
 float y=1.22;for(int k=0;k<6;k++){int m=texd(mat(c1[k],.9,.03),TROCK,c2[k],1.4);float h=.205f;for(int s=-1;s<=1;s+=2)for(int i=0;i<5;i++){float w=.37f+.05f*h3(k,i,2),x=s*(.36f+.07f*h3(k,i*7+s,1)+i*.70f);B(x+s*w,y-h/2+.012f*(h3(i,k,2)-.5f),-.62f+.10f*(h3(i,k,3)-.5f),w,h/2+.008f,.42,.03,m);}y-=h;}
 int gr=texd(mat(0x6a5a9a,.9,.02),TCLAY,0x4a3e78,1),mt=texd(mat(0x4a3a7a,.9,.02),TSNOW,0xb090e0,3.4);for(int s=-1;s<=1;s+=2)B(s*2.36f,1.25,-1.9,2,.05,1.75,.02,gr);B(0,1.2,-3.0,3,.05,1.0,.02,gr);
 for(int i=0;i<7;i++)mtn(-6+i*2.0f+h3(i,1,1),.9f,-9.5f-h3(i,2,1)*2,1.7f,1.0f+.7f*h3(i,3,1),mt,i+3);
 int cy=mat(0x40c0ff,.05,.14),am=mat(0xb060ff,.05,.14);MT[cy].e=v(0,0,0);for(int i=0;i<16;i++){float s=i&1?1:-1,x=s*(.50f+h3(i,1,6)*1.1f),yy=.10f+h3(i,2,6)*.95f;for(int k=0;k<5;k++){rot(.75f+.3f*h3(k,i,7),0,(k-2)*-.38f);C(x+(k-2)*.03f,yy,-.24,.13f+.10f*h3(k,i,8),.030,.004,i%3?am:cy);rot0();}}
 B(0,.3,-1.3,.5,1.0,.05,0,mat(0x120a18,.9,.02));S(0,-.34,-.75,.42,emit(0xff6a1c,2.4));lamp(0,.25,-.5,.15,0xff8a38,3);lamp(0,.95,-.3,.1,0xffa050,.8);
 for(int i=0;i<9;i++){float x=(h3(i,1,9)-.5f)*3.2f,yy=1.62f+h3(i,2,9)*.35f;if(fabsf(x)<.4f)x+=x<0?-.4f:.4f;rot(i,i*2,i*3);float r=.05f+.06f*h3(i,3,9);G(x,yy,-1.4,r,r*.9f,r*.6f,r*.55f,r*1.1f,texd(mat(0x6a5a8a,.9,.02),TROCK,0x4a3e68,2));rot0();}
 lamp(-1.4,2.4,3.6,.5,0xe8d8ff,5.5);lamp(1.8,1.2,2.6,.4,0x9a7aff,2);HZ=.06;HZC=mul(hex(0x6a3ab0),.3);EXPO=1.05;}
static void s_earth(void){SUN=nrm(v(-.55,.55,.75));SUNC=v(2.5,2.4,2.3);int m=texd(mat(0xffffff,.7,.04),TEARTH,0,1);rot(.0,0,0);ERTH(0,1.15,0,1.0,.43,.74,m);MT[m].ts=1.0;lamp(0,1.15,2.2,.3,0xffb070,1.2);lamp(1.8,2.0,3.5,.4,0x9ac0ff,4);EYE=v(0,1.40,8);EXPO=.95;}
/* ---- 10 지구 단면(투명 바탕) ---- 앞쪽 90도를 잘라 낸 공. 자른 면의 모서리가 세로 축 = 뚫는 길 */
/* ---- 발견 뉴스: 땅굴 속 ---- */
static void tunnel(void){int rk=texd(mat(0x7a5a42,.9,.03),TROCK,0x4a3426,1),fl=texd(mat(0x6a4e3a,.95,.02),TROCK,0x443024,1.4);B(0,-.12,-1,4,.12,5,0,fl);B(0,1.5,-2.0,4,2.2,.1,0,rk);
 for(int i=0;i<230;i++){float a=h3(i,1,2),b=h3(i,2,2),c=h3(i,3,2);float x=(a-.5f)*5.4f,y=b*2.6f,z=-1.95f+c*.12f+(fabsf(x)>1.5f?(fabsf(x)-1.5f)*1.0f:0)+(y>1.55f?(y-1.55f)*1.1f:0);rot(a*6,b*6,c*6);float s=.10f+.18f*c;G(x,y,z,s,s*.9f,s*.62f,s*.55f,s*1.3f,rk);rot0();}
 for(int i=0;i<150;i++){float a=h3(i,1,5),b=h3(i,2,5),c=h3(i,3,5);float x=(a-.5f)*4.2f,z=-1.8f+b*2.0f;if(fabsf(x)<.85f&&z>-1.1f&&c>.35f)continue;rot(a*6,b*6,c*6);float s=.02f+.07f*c*c;G(x,s*.4f,z,s,s*.9f,s*.6f,s*.6f,s*1.1f,rk);rot0();}
 for(int s=-1;s<=1;s+=2){B(s*1.62,.95,-1.15,.075,1.0,.075,.012,wood);}B(0,1.93,-1.15,1.8,.08,.085,.012,wood);
 L(v(-1.1,1.85,-1.05),v(-1.1,1.62,-1.05),.006,black);C(-1.1,1.52,-1.05,.1,.07,.05,dark);S(-1.1,1.5,-1.05,.055,emit(0xffd890,6));lamp(-1.0,1.45,-.95,.07,0xffc878,1.8);
 spot(1.1,3.0,2.2,.16,0xffecc8,30,v(0,.2,-.55),.90);FOG=.004;B(-1.2,3.6,7.4,2.2,1.6,.02,0,emit(0xffdcaa,4.2));B(2.6,1.4,7.4,.6,1.4,.02,0,emit(0x9ac0ff,1.2));FOGC=hex(0xffe0b0);lamp(-1.5,2.2,2.6,.4,0xffd8a8,1.6);lamp(1.5,.7,1.6,.3,0x9ac0ff,.5);EXPO=.95;}
static void bundle(float x,float y,float z,float ry,int m){rot(0,ry,0);B(x,y+.045,z,.24,.045,.115,.008,m);rot0();}
static void s_cash(void){tunnel();int nt=texd(mat(0xd8bc72,.7,.03),TNOTE,0xb87a20,1);/* 황토빛 지어낸 지폐 */int jar=mat(0x6a3a22,.22,.06),lid=mat(0x7a4428,.25,.06);
 {static const float q[][2]={{0,.22},{.06,.28},{.24,.365},{.42,.35},{.53,.275},{.56,.27}};lathe(-.42,0,-.72,q,6,10,jar);C(-.42,.55,-.72,.045,.295,.295,jar);C(-.42,.44,-.72,.018,.352,.348,lid);}rot(1.15,.5,0);C(-.98,.24,-.48,.05,.30,.27,lid);C(-.98,.29,-.46,.06,.09,.07,lid);rot0();
 for(int i=0;i<4;i++)bundle(-.42+.10f*(h3(i,1,1)-.5f),.60+i*.075f,-.72+.06f*(h3(i,2,1)-.5f),i*.8f,nt);
 for(int k=0;k<3;k++)for(int i=0;i<4-k;i++)bundle(.22+k*.24f+i*.50f-(i>1?.02f:0),k*.092f,-.62-.03f*k,.06f*(i-1)+.03f*k,nt);for(int i=0;i<3;i++)bundle(.35+i*.5f,0,-.28,-.12f*(i-1),nt);bundle(.62,.092,-.30,.25,nt);bundle(-.25,0,-.12,.5,nt);bundle(.14,0,.02,-.7,nt);
 for(int i=0;i<14;i++){float a=h3(i,1,8),b=h3(i,2,8);rot((a-.5f)*.4f,a*6,(b-.5f)*.4f);B(-.9+a*2.2,.012+.03*b,-.35+b*.55,.115,.0015,.055,0,nt);rot0();}}
static void s_coin(void){tunnel();int br=texd(metal(0xf0b04a,.24),TBRASS,0xa87a34,1.2),hole=black;int jar=texd(mat(0x8a5a3a,.55,.04),TCLAY,0x6a4028,1.5);
 {static const float q[][2]={{0,.24},{.08,.32},{.28,.43},{.44,.41},{.56,.315},{.60,.31}};lathe(-.05,0,-.75,q,6,10,jar);C(-.05,.59,-.75,.05,.335,.345,jar);}C(-.05,.60,-.75,.055,.295,.30,br);
 for(int i=0;i<900;i++){float a=h3(i,1,4)*6.283f,q=h3(i,2,4),r,y,x,z,tx,tz;if(i<250){r=.31f*sqrtf(q);x=-.05+cosf(a)*r;z=-.75+sinf(a)*r;y=.66f+(.31f-r)*.55f*h3(i,5,4);}else{r=.36f+1.0f*q*q;x=-.05+cosf(a)*r*1.35f;z=-.52+fabsf(sinf(a))*r*.72f;y=.012f+fmaxf(0,.17f*(1-(r-.36f)/.45f))*h3(i,6,4);if(z>.35f)continue;}tx=(h3(i,3,4)-.5f)*1.0f;tz=(h3(i,4,4)-.5f)*1.0f;rot(tx,a,tz);C(x,y,z,.013,.052,.052,br);C(x,y-.0012,z,.0155,.013,.013,hole);rot0();}
 L(v(.75,.03,-.25),v(1.02,.06,-.15),.012,texd(mat(0xc8a878,.9,.02),TWOOD,0x9a7848,2));for(int i=0;i<16;i++){rot(0,0,1.4);C(.62+i*.021f,.055,-.30+i*.008f,.014,.052,.052,br);rot0();}}
static void s_goldn(void){tunnel();int ru=texd(metal(0x8a8a86,.45),TRUST,0x7a3a1c,1.4),in=mat(0x2a1a14,.9,.02);
 B(0,.30,-1.02,.72,.30,.025,.012,ru);B(0,.26,-.40,.72,.26,.025,.012,ru);for(int s=-1;s<=1;s+=2)B(s*.70,.28,-.71,.025,.28,.33,.012,ru);B(0,.05,-.71,.70,.04,.31,0,in);rot(-1.05,0,0);B(0,.86,-1.22,.72,.30,.03,.012,ru);rot0();
 for(int s=-1;s<=1;s+=2)for(int k=0;k<4;k++){S(s*.66,.08+k*.13,-.372,.016,dark);}B(0,.42,-.365,.09,.09,.02,.012,dark);rot(.3,.4,.5);B(.12,.05,-.14,.075,.06,.03,.02,ru);rot0();frame(.10,.13,-.13,.04,.04,.012,.012,ru);
 for(int k=0;k<4;k++)for(int j=0;j<2;j++)for(int i=0;i<4-(k>2);i++)goldbar(-.48+i*.32+(k>2?.16:0),.12+k*.115,-.88+j*.26,0);
 #define GBG(x,y,z,r) rot(0,r,0);G(x,y,z,.185,.085,.15,.06,.09,gold);rot0();
 for(int j=0;j<2;j++)for(int i=0;i<3;i++){GBG(-.42+i*.42,.50,-.86+j*.24,.03*(i-1))}for(int i=0;i<2;i++){GBG(-.2+i*.4,.592,-.75,.1*(i?1:-1))}GBG(0,.684,-.74,.35)GBG(-.92,0,-.22,.5)GBG(.95,0,-.30,-.6)GBG(.98,.092,-.28,.2)GBG(-.62,0,.05,-.25)GBG(.55,0,.0,.3)}
static void s_supply(void){tunnel();int cr=texd(mat(0x5a7a4a,.6,.04),TWOOD,0x4a663c,1),ye=mat(0xf2c23a,.45,.05);
 B(-.05,.27,-.75,.62,.27,.36,.02,cr);for(int s=-1;s<=1;s+=2){B(-.05+s*.58,.28,-.75,.045,.285,.372,.01,dwood);B(-.05,.27+s*.22,-.385,.62,.035,.014,.006,dwood);}B(-.05,.27,-.382,.17,.10,.008,.004,ye);rot(0,.5,0);for(int k=0;k<3;k++)(void)0;rot0();G(-.05,.22,-.370,.06,.004,.004,.003,.11,black);
 rot(.12,.05,.35);B(-.98,.42,-.95,.03,.36,.62,.012,cr);rot0();B(-.05,.50,-.75,.55,.05,.30,0,mat(0xd8c08a,.95,.02));
 int cry=mat(0x4ab8ff,.05,.14),am=mat(0xa050ff,.05,.14),ro=texd(mat(0x9a9088,.85,.03),TROCK,0x6a625c,2),cu=metal(0xe08a50,.25);
 for(int i=0;i<11;i++){float a=h3(i,1,3),b=h3(i,2,3);float x=-.05+(a-.5f)*.9f,z=-.75+(b-.5f)*.45f;rot((b-.5f)*.7f,a*3,(a-.5f)*.9f);if(i%3==0)C(x,.52,z,.26,.055,.02,cry);else if(i%3==1){G(x,.53,z,.11,.10,.07,.065,.13,ro);}else C(x,.52,z,.22,.05,.015,am);rot0();}
 for(int i=0;i<3;i++){C(.42+i*.0f,.0+i*.0f,-.32,.0001,.0001,.0001,cu);}rot(0,.3,0);C(.85,0,-.60,.42,.17,.17,mat(0xc83a2a,.35,.05));rot0();for(int k=0;k<2;k++)C(.85,.10+k*.2,-.60,.02,.178,.178,mat(0xe86a50,.35,.05));C(.85,.42,-.6,.015,.15,.15,steel);C(.91,.43,-.56,.03,.03,.03,dark);
 for(int i=0;i<5;i++){float x=.34+i*.13,z=-.10-.05*(i&1);rot(h3(i,1,1)*6,h3(i,2,1)*6,0);G(x,.06,z,.09,.08,.055,.05,.11,i&1?ro:cu);rot0();}
 rot(1.5708,0,.4);C(-.62,.07,-.10,.40,.07,.07,mat(0xf0a030,.35,.05));rot0();for(int i=0;i<4;i++){rot(-.4+.2*i,i,.3);C(-1.0+i*.10,.0,-.15,.16+.05*(i&1),.035,.012,i&1?am:cry);rot0();}}
int main(int c,char**a){if(c<6){fprintf(stderr,"장면 폭 높이 표본 파일\n");return 1;}common();const char*s=a[1];
 #define IS(n) !strcmp(s,n)
 if(IS("ship"))s_ship();else if(IS("studio"))s_studio();else if(IS("room"))s_room();else if(IS("shed"))s_shed();else if(IS("kitchen"))s_kitchen();else if(IS("hangar"))s_hangar(0);else if(IS("hangar_cn"))s_hangar(1);else if(IS("brief"))s_brief(0);else if(IS("lab"))s_brief(1);else if(IS("tatami"))s_inn(0);else if(IS("teahouse"))s_inn(1);else if(IS("hall_jp"))s_hall(160);else if(IS("hall_cn"))s_hall(120);
 else if(IS("n_cash"))s_cash();else if(IS("n_coin"))s_coin();else if(IS("n_gold"))s_goldn();else if(IS("n_supply"))s_supply();else if(IS("volcano"))s_volcano();else if(IS("dust"))s_dust();else if(IS("t_kr"))s_tkr();else if(IS("t_jp"))s_tjp();else if(IS("t_cn"))s_tcn();else if(IS("t_inf"))s_tinf();
 else if(IS("earth")){s_earth();render(atoi(a[2]),atoi(a[3]),atoi(a[4]),a[5],2.3f,2.3f,1);return 0;}else return 2;
 render(atoi(a[2]),atoi(a[3]),atoi(a[4]),a[5],3.2f,2.0f,0);return 0;}
