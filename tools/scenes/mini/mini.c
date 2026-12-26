/* 미니게임 판 그리기(v679~): 일본 파친코(pk*) · 한국 윷놀이(yut) · 중국 사천성 마작(mj*). 쓰는 법: ./mini <이름> 폭 높이 표본 나갈파일.pam
   판 좌표는 화면 390x793 과 똑같이 맞음(X·Y). 못 위치는 게임 코드(PKN)에서 뽑은 pkn.h */
#include "../story/pt.h"
#include "../story/core.h"
#include "pkn.h"
#define X(a) (((a)-195)/100.f)
#define Y(b) ((793-(b))/100.f)
#define HP 1.5707963f
static int wood,dwood,rwood,gold,brass,dgold,black,red,green,blue,cream,white,chrome;
static void com(void){wood=texd(mat(0xa8713e,.45,.04),TWOOD,0x6e4220,1);dwood=texd(mat(0x4a2c1a,.35,.05),TWOOD,0x2a1810,1);rwood=texd(mat(0x7a2a1c,.28,.06),TWOOD,0x4a140e,1);gold=metal(0xffc64a,.20);brass=metal(0xe0a848,.26);dgold=metal(0xb8862a,.32);black=mat(0x100c0e,.18,.06);red=mat(0x98140f,.24,.06);green=mat(0x1c7a5a,.32,.05);blue=mat(0x1f4a9a,.32,.05);cream=mat(0xf4ead2,.5,.04);white=mat(0xf2efe6,.4,.05);chrome=metal(0xe4eaf2,.06);}
/* z축으로 누운 원통 */
static void DZ(float x,float y,float z,float h,float r0,float r1,int m){rot(HP,0,0);C(x,y,z,h,r0,r1,m);rot0();}
static void ringz(float x,float y,float z,float R,float r,int n,int m){for(int i=0;i<n;i++){float a=i*6.2831853f/n,b=(i+1)*6.2831853f/n;L(v(x+cosf(a)*R,y+sinf(a)*R,z),v(x+cosf(b)*R,y+sinf(b)*R,z),r,m);S(x+cosf(a)*R,y+sinf(a)*R,z,r,m);}}
static void fr(float x,float y,float z,float a,float b,float t,float d,float r,int m){B(x,y+b+t,z,a+2*t,t,d,r,m);B(x,y-b-t,z,a+2*t,t,d,r,m);B(x-a-t,y,z,t,b+t,d,r,m);B(x+a+t,y,z,t,b+t,d,r,m);}
/* 볼록 단추 */
static void dome(float x,float y,float z,float R,float h,int m){rot(HP,0,0);for(int q=0;q<10;q++){float a=q/10.f*1.5f,b=(q+1)/10.f*1.5f;C(x,y,z+h*sinf(a),h*(sinf(b)-sinf(a))+.002f,R*cosf(a),R*cosf(b),m);}rot0();}
/* ===== 일본: 파친코 ===== */
static void nail(float x,float y){DZ(x,y,-.30,.32,.013,.013,brass);DZ(x,y,.0,.035,.032,.030,brass);S(x,y,.03,.026,gold);}
static void tulip(float px,float py,int c){float x=X(px),y=Y(py);for(int s=-1;s<=1;s+=2){rot(0,0,-s*.32f);G(x+s*.165f,y-.10f,.02,.06,.05,.025,.04,.27,c);rot0();S(x+s*.225f,y+.17f,.03,.032,gold);}B(x,y-.13f,-.02,.17,.09,.10,.04,c);DZ(x,y-.12f,.07,.03,.06,.055,gold);for(int k=0;k<5;k++){float a=k*1.2566f+1.57f;S(x+cosf(a)*.045f,y-.12f+sinf(a)*.045f,.09,.022,white);}}
static void rail(float r,int m){V p=v(X(195.5f-r),Y(618),.0);for(int s=-1;s<=1;s+=2){V a=v(X(195.5f+s*r),Y(618),0),b=v(X(195.5f+s*r),Y(261),0);L(a,b,.016,m);}p=v(X(195.5f+r),Y(261),0);for(int i=1;i<=44;i++){float a=i/44.f*3.14159f;V q=v(X(195.5f+cosf(a)*r),Y(261-sinf(a)*r),0);L(p,q,.016,m);S(q.x,q.y,q.z,.016,m);p=q;}}
static void lights(float k){lamp(-2.2,7.6,5.4,.7,0xfff0e0,22*k);lamp(2.4,4.2,5.0,.6,0xc8d8ff,12*k);lamp(0,1.0,4.0,.6,0xffd8b0,8*k);}
static void s_pk(void){int lac=mat(0x86090f,.12,.08),lac2=mat(0x40060a,.13,.07);
 float y0=Y(640),y1=Y(92),cy=(y0+y1)/2,hh=(y1-y0)/2;fr(0,cy,.02,1.70,hh-.05f,.125,.20,.06,lac);fr(0,cy,.20,1.69,hh-.06f,.022,.04,.012,gold);fr(0,cy,.16,1.90,hh+.15f,.016,.03,.008,dgold);
 for(int i=0;i<26;i++)for(int s=-1;s<=1;s+=2)S(s*1.835f,y0+.1f+i*(y1-y0-.2f)/25,.215,.034,mat(0x5a1a10,.15,.08));
 rail(149.5f,gold);rail(158.f,dgold);
 /* 가운데 장식: 액정 틀 + 지붕 + 초롱 */
 float gx=.005f,gy=Y(262);fr(gx,gy,.03,.70,.40,.06,.12,.03,lac);fr(gx,gy,.15,.69,.39,.02,.03,.008,gold);B(gx,gy,-.12,.72,.42,.03,.01,mat(0x080a16,.1,.06));
 for(int k=-12;k<=12;k++){float x=gx+k*.082f,t=fabsf(k)/12.f,y=Y(180.f+20.f*powf(t,1.7f));float a=-(k<0?-1:1)*.24f*powf(t,.7f);rot(0,0,a);B(x,y-.045f,.06,.046,.050,.17,.02,lac2);B(x,y+.010f,.06,.046,.022,.20,.010,gold);B(x,y-.125f,.06,.046,.022,.13,.008,lac);if(!(k&1))DZ(x,y-.05f,.22,.03,.030,.030,gold);rot0();}
 B(gx,gy+.47f,.02,.78,.05,.13,.02,lac);
 B(gx,Y(201),.27,.16,.115,.02,.01,black);fr(gx,Y(201),.29,.145,.10,.012,.012,.005,gold);
 for(int s=-1;s<=1;s+=2){B(gx+s*.80f,gy-.05f,.10,.045,.45,.10,.02,lac);float lx=gx+s*.925f,ly=Y(238);for(int k=0;k<7;k++){float t=(k+.5f)/7*2-1;C(lx,ly-.19f+k*.054f,.10,.050,.088f*sqrtf(1-t*t*.62f)+.008f,.088f*sqrtf(1-t*t*.62f)+.008f,k&1?emit(0xff4a26,1.3):emit(0xff6a3a,1.7));}C(lx,ly+.19f,.10,.03,.05,.05,black);C(lx,ly-.22f,.10,.03,.05,.05,black);L(v(lx,ly+.2f,.10),v(lx,Y(200),.10),.007,black);}
 B(gx,gy-.53f,.08,.82,.030,.16,.012,gold);
 for(int i=0;i<PKNN;i++)nail(X(PKN_[i][0]),Y(PKN_[i][1]));
 /* 풍차 축 */for(int s=-1;s<=1;s+=2)DZ(X(195.5f+s*112.5f),Y(352),-.3,.30,.02,.02,brass);
 /* 시작 구멍 */
 {float x=gx,y=Y(428);B(x,y-.05f,.02,.19,.10,.12,.05,lac);B(x-.155f,y+.07f,.06,.018,.05,.12,.01,gold);B(x+.155f,y+.07f,.06,.018,.05,.12,.01,gold);for(int k=0;k<5;k++){float a=k*1.2566f+1.57f;S(x+cosf(a)*.055f,y-.06f+sinf(a)*.055f,.145,.034,mat(0xffb8d0,.3,.05));}S(x,y-.06f,.165,.028,gold);}
 tulip(104.5,488,mat(0xd23a6e,.2,.06));tulip(286.5,488,mat(0x6a3ed0,.2,.06));
 /* 대박 문(뚜껑은 따로) */
 {float x=gx,y=Y(556);B(x,y,-.10,.60,.17,.10,.03,lac);fr(x,y,.02,.54,.125,.018,.05,.006,gold);B(x,y,.01,.53,.115,.006,.002,mat(0x120406,.3,.04));}
 /* 아래 받침 접시 · 손잡이 받침 */
 B(0,Y(706),-.10,1.95,.62,.14,.10,lac2);fr(0,Y(706),.05,1.84,.52,.014,.014,.004,dgold);
 {float x=X(120),y=Y(700);B(x,y-.16f,.18,.98,.07,.22,.05,gold);B(x,y+.02f,.06,.92,.17,.03,.03,black);B(x-.95f,y,.20,.05,.17,.20,.04,gold);B(x+.95f,y,.20,.05,.17,.20,.04,gold);}
 {float x=X(318),y=Y(702);DZ(x,y,-.02,.20,.50,.48,black);ringz(x,y,.17,.47,.022,40,gold);}
 lights(1);}
/* 낱개 그림: 가운데 (0, 높이/2) */
static void s_ball(void){S(0,.5,0,.44,chrome);lights(1);}
static void s_mill(void){for(int k=0;k<6;k++){rot(0,.42f,k*1.0472f+.3f);V o=add(v(0,.5f,.0),mul(RY,.25f));B(o.x,o.y,o.z,.105,.17,.020,.018,k&1?mat(0x1f8ae8,.18,.07):mat(0xf6c022,.18,.07));rot0();}ringz(0,.5,.0,.40,.022,28,gold);DZ(0,.5,.06,.08,.11,.08,gold);S(0,.5,.13,.055,red);lights(.9);}
static void s_lid(void){B(0,.25,0,1.09,.21,.03,.02,gold);fr(0,.25,.03,1.02,.15,.012,.01,.004,dgold);for(int s=-1;s<=1;s+=2)S(s*.96f,.25,.03,.035,red);lights(.9);}
static void s_knob(void){DZ(0,.5,-.10,.22,.33,.29,metal(0xc8ced8,.22));for(int k=0;k<12;k++){float a=k*.5236f;S(cosf(a)*.32f,.5f+sinf(a)*.32f,.0,.045,metal(0xaab2be,.25));}dome(0,.5,.10,.17,.05,mat(0xb01810,.16,.08));rot(0,0,0);B(0,.5f+.36f,.02,.045,.13,.05,.03,gold);rot0();lights(.9);}
/* ===== 한국: 윷놀이 ===== */
static V YP[29];
static void yutpts(void){float a=1.44f,cx=0,cy=Y(300);for(int i=0;i<20;i++){int s=i/5;float t=(i%5)/5.f;V c[5]={v(a,-a,0),v(a,a,0),v(-a,a,0),v(-a,-a,0),v(a,-a,0)};YP[i]=add(mixv(c[s],c[s+1],t),v(cx,cy,0));}
 int k=20;for(int d=0;d<2;d++)for(int i=1;i<6;i++){if(i==3)continue;float t=i/6.f;V p=d?mixv(v(-a,a,0),v(a,-a,0),t):mixv(v(a,a,0),v(-a,-a,0),t);YP[k++]=add(p,v(cx,cy,0));}YP[k]=v(cx,cy,0);}
static void s_yut(void){yutpts();
 /* 멍석: 짚 엮음 */int ST[4]={mat(0xa07c42,.8,.03),mat(0x8a6832,.8,.03),mat(0xb0904e,.8,.03),mat(0x785828,.8,.03)};
 for(int j=0;j<92;j++)for(int i=0;i<46;i++){float x=-2.05f+i*.09f,y=-.05f+j*.088f;float d=(j&1)?.034f:-.034f;V a=v(x-.040f,y-d,-.34f+.01f*h3(i,j,1)),b=v(x+.040f,y+d,-.34f+.01f*h3(i,j,1));L(a,b,.026f,ST[(int)(h3(i,j,3)*3.99f)]);}
 B(0,4,-.45,3,5,.05,0,mat(0x3a2812,.9,.02));
 /* 말판 */float cy=Y(300);B(0,cy,-.18,1.78,1.78,.14,.05,wood);fr(0,cy,-.03,1.66,1.66,.018,.02,.006,dwood);
 for(int s=-1;s<=1;s+=2)for(int t=-1;t<=1;t+=2){B(s*1.68f,cy+t*1.68f,-.03,.12,.12,.012,.006,brass);S(s*1.72f,cy+t*1.72f,-.015,.022,gold);}
 float a=1.44f;for(int d=0;d<2;d++)L(v(d?a:-a,cy-a,-.05),v(d?-a:a,cy+a,-.05),.016,dwood);fr(0,cy,-.05,a-.012f,a-.012f,.012,.012,.004,dwood);
 int pit=mat(0x6a3a1c,.35,.05),pl=mat(0xf0dcae,.4,.05);
 for(int i=0;i<29;i++){int big=i==0||i==5||i==10||i==15||i==28;float r=big?.245f:.165f;DZ(YP[i].x,YP[i].y,-.05,.050,r,r*.96f,big?dwood:pit);DZ(YP[i].x,YP[i].y,-.015,.022,r*.86f,r*.82f,big?rwood:pl);if(big)ringz(YP[i].x,YP[i].y,-.005,r*.90f,.012,24,gold);}
 /* 윷 던지는 담요 · 아래 판 */
 B(0,Y(592),-.24,1.80,.84,.09,.06,mat(0x6a141c,.92,.02));fr(0,Y(592),-.14,1.70,.74,.014,.016,.006,dgold);fr(0,Y(592),-.145,1.64,.68,.005,.012,.004,dgold);
 for(int s=-1;s<=1;s+=2)for(int t=-1;t<=1;t+=2){float x=s*1.56f,y=Y(592)+t*.60f;ringz(x,y,-.14,.085,.010,20,dgold);ringz(x,y,-.14,.045,.008,14,dgold);}
 B(0,Y(727),-.06,1.9,.385,.12,.05,dwood);fr(0,Y(727),.05,1.83,.315,.012,.012,.004,dgold);
 lamp(-2.4,8.0,5.6,.8,0xfff0d4,34);lamp(2.6,3.0,5.6,.8,0xdce6ff,10);}
/* ===== 중국: 사천성 마작 ===== */
static void s_mj(void){B(0,4,-1.2,5,6,.05,0,texd(mat(0x2a1612,.5,.04),TPLANK,0x160a08,.55));int f2=texd(mat(0x12583f,.95,.02),TCLAY,0x104c38,1);
 float cy=Y(374),hy=2.22f;B(0,cy,-.42,1.72,hy,.05,0,f2);
 fr(0,cy,-.12,1.66,hy-.06f,.125,.26,.05,rwood);fr(0,cy,.13,1.64,hy-.08f,.014,.03,.006,gold);fr(0,cy,.13,1.875,hy+.155f,.010,.03,.005,dgold);
 for(int s=-1;s<=1;s+=2){for(int i=0;i<15;i++){float x=-1.54f+i*.22f,y=cy+s*(hy+.065f);fr(x,y,.145,.045,.032,.007,.008,.002,dgold);B(x+.012f,y,.145,.018,.006,.008,.002,dgold);}for(int i=0;i<19;i++){float y=cy-1.98f+i*.22f,x=s*1.785f;fr(x,y,.145,.032,.045,.007,.008,.002,dgold);B(x,y+.012f,.145,.006,.018,.008,.002,dgold);}}
 for(int s=-1;s<=1;s+=2)for(int t=-1;t<=1;t+=2){float x=s*1.72f,y=cy+t*(hy+.0f);B(x,y,.15,.20,.20,.03,.02,brass);ringz(x,y,.19,.12,.016,24,gold);DZ(x,y,.17,.05,.07,.055,mat(0x1fae7a,.08,.08));}
 /* 위: 향 받침(향은 화면에서 그림) */{float y=Y(112);B(0,y-.10f,-.10,1.72,.055,.13,.04,rwood);B(0,y-.03f,-.10,1.66,.018,.09,.012,brass);for(int k=0;k<4;k++)B(-1.2f+k*.8f,y-.01f,-.05,.022,.05,.045,.012,gold);}
 /* 아래: 나무 받침 + 옥 단추 2개 */
 B(0,Y(698),-.16,1.94,.72,.10,.08,rwood);fr(0,Y(698),-.05,1.84,.63,.012,.012,.004,dgold);
 for(int s=-1;s<=1;s+=2){float x=s*.90f,y=Y(733);B(x,y,.0,.80,.22,.08,.07,mat(0x0c6a46,.10,.08));fr(x,y,.075,.735,.155,.012,.014,.005,gold);}
 lamp(-2.4,8.0,5.4,.7,0xfff2dc,36);lamp(2.8,4.0,5.0,.7,0xffd8b0,11);lamp(0,.6,4.2,.6,0xffe8d0,7);}
/* 마작패 한 장: 앞 상아 + 뒤 비취. 가운데 (0,.4) */
static void s_tile(void){B(0,.42,-.10,.222,.262,.10,.045,mat(0xfbf6e6,.16,.05));B(0,.42,-.28,.222,.262,.11,.045,mat(0x14a06c,.10,.06));lamp(-2.4,4.6,5.4,.7,0xfff2dc,36);lamp(2.8,.6,5.0,.7,0xffd8b0,11);lamp(0,-2.8,4.2,.6,0xffe8d0,12);}
static V skd(V d){float t=clampf(.5f+.5f*d.y,0,1);V c=mixv(hex(0x2a2420),hex(0x6a7488),t);float k=dot(d,nrm(v(-.5,.7,.6)));if(k>.86f)c=add(c,mul(hex(0xfff0dc),2.2f*sst(.86f,.93f,k)));k=dot(d,nrm(v(.9,.1,.5)));if(k>.93f)c=add(c,mul(hex(0xd8e6ff),1.0f));return mul(c,.55f);}
int main(int c,char**a){if(c<6)return 1;com();SKY=skd;EXPO=.95f;const char*s=a[1];float W=3.9f,H=7.93f;int al=0;EYE=v(0,3.0,17);
 #define IS(n) !strcmp(s,n)
 if(IS("pk")){s_pk();al=1;EYE=v(0,3.4,18);}
 else if(IS("ball")){s_ball();al=1;W=H=1;}else if(IS("mill")){s_mill();al=1;W=H=1;}else if(IS("knob")){s_knob();al=1;W=H=1.1f;}else if(IS("lid")){s_lid();al=1;W=2.3f;H=.5f;}
 else if(IS("yut")){s_yut();EYE=v(0,2.2,19);}else if(IS("mj")){s_mj();EYE=v(0,-3.6,17);}else if(IS("tile")){s_tile();al=1;W=.60f;H=.80f;EYE=v(0,-7.0,17);}
 else return 2;
 render(atoi(a[2]),atoi(a[3]),atoi(a[4]),a[5],W,H,al);return 0;}
