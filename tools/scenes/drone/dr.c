/* 무한의 땅 드론 3종(직접 만든 모양, v687): ./dr col|mine|armil 크기 표본 파일 돌림(0~1)
   몸통은 정면 고정, 도는 것만 돎: 수집 = 바깥 고리 구슬 · 공중 채굴 = 큰 자수정과 날개 · 천문 의장 = 혼천의 고리 */
#include "../obj/sdf.h"
#include "../obj/kr.h"
static float PH=0;
/* ===== 수집 드론: 흰 도자기 눈 ===== */
D void i_col(void){mt(1,K_GLAZE,0xfbfaf6,0xe6e9ee,1);mt(2,K_GOLD,0xffcf5a,0xe0a028,1);mt(3,K_LACQ,0x16325e,0x0c1e40,1);mt(4,K_LACQ,0x0a1420,0x060c14,1);mt(5,K_CRYS,0x1a9ad8,0x9af4ff,1);mt(6,K_EMIT,0x8af4ff,0,1.0f);mt(7,K_LACQ,0xd83028,0xa01818,1);mt(8,K_GLAZE,0xffffff,0xffffff,1);}
D R m_col(V p){R r=R0();float s=sph(p,1.f);float g=mn(fabsf(p.y-.62f)-.012f,mx(fabsf(p.x)-.012f,-p.y-.0f));float b=smax(s,-mx(g,-(s+.03f)),.012f);
 V L=tr(p,0,.02f,0);float lr=len2(L.x,L.y);b=smax(b,-mx(lr-.56f,-p.z),.03f);un(&r,b*.8f,1);
 /* 렌즈: 금테 두 겹 → 검은 유리 → 파란 눈 */
 un(&r,(len2(lr-.58f,p.z-.86f)-.085f)*.9f,2);un(&r,(len2(lr-.45f,p.z-.93f)-.045f)*.9f,3);un(&r,ell(tr(p,0,.02f,.66f),.46f,.46f,.36f),5);
 for(int k=0;k<8;k++){float a=k*PI/4+.39f;un(&r,sph(tr(p,cosf(a)*.58f,.02f+sinf(a)*.58f,.945f),.030f),3);}
 /* 옆 귀 · 더듬이 · 아래 흡입구 */
 for(int q=-1;q<2;q+=2){V e=tr(p,q*1.0f,.06f,0);e=rz(e,PI/2);un(&r,rcyl(e,.30f,.11f,.05f),3);un(&r,tor(tr(e,0,q*-.10f,0),.27f,.035f),2);un(&r,cap2(p,v3(q*1.05f,.20f,0),v3(q*1.22f,.86f,-.05f),.045f,.02f),2);un(&r,sph(tr(p,q*1.22f,.90f,-.05f),.07f),7);}
 un(&r,rcyl(tr(p,0,1.03f,0),.20f,.07f,.03f),2);un(&r,sph(tr(p,0,1.14f,0),.10f),6);
 un(&r,cone(tr(p,0,-1.05f,0),.34f,.20f,.14f)-.02f,2);un(&r,rcyl(tr(p,0,-1.20f,0),.22f,.03f,.02f),6);
 /* 기운 바깥 고리 + 도는 구슬 3개 */
 V t=rz(rx(p,-.42f),.10f);float R_=1.36f;un(&r,len2((len2(t.x,t.z)-R_)*1.f,t.y*1.9f)*.7f-.040f,2);
 for(int k=0;k<3;k++){float a=(k+PH)*2*PI/3+.5f;V c=v3(cosf(a)*R_,0,sinf(a)*R_);un(&r,sph(sub(t,c),.125f),2);un(&r,sph(sub(t,mul(c,1.045f)),.095f),6);}
 return r;}
D M c_col(int m,V p,V n){M r=base(m,p,n);if(m==5){float x=p.x,y=p.y-.02f,l=len2(x,y),a=atan2f(y,x);float ir=.5f+.5f*sinf(a*26);r.c=mixv(mixv(rgb(0x7af6ff),rgb(0x1a86d8),ss(.14f,.36f,l)),rgb(0x0a2a68),ss(.34f,.44f,l));r.c=mul(r.c,.82f+.3f*ir*ss(.14f,.2f,l));if(l<.145f)r.c=rgb(0x06101e);r.em=l<.145f?0:.55f;if(len2(x+.17f,y-.18f)<.075f||len2(x-.14f,y+.15f)<.035f){r.c=rgb(0xffffff);r.em=1.2f;}r.ro=.05f;r.co=.8f;}
 if(m==1&&p.y<-.55f&&fabsf(fr(atan2f(p.x,p.z)*4/PI*1.5f)-.5f)<.10f&&p.y>-.80f)r.c=rgb(0x2a5aa8);return r;}
/* ===== 공중 채굴 드론: 남색 옻칠 몸 · 청사초롱 · 큰 자수정 ===== */
D void i_min(void){mt(1,K_LACQ,0x3a3fb8,0x23267e,1);mt(2,K_GOLD,0xffcf5a,0xe0a028,1);mt(3,K_LACQ,0x1a1c50,0x101238,1);mt(4,K_FLAT,0xdfe4f4,0,1);mt(5,K_CRYS,0x7a1ed0,0xf0a8ff,1);mt(6,K_EMIT,0xffb84a,0,1.1f);mt(7,K_CRYS,0xd8201c,0xff6a4a,1);mt(8,K_EMIT,0x7af0ff,0,1.2f);}
static const float RT_[4][3]={{-1.34f,.36f,.42f},{1.34f,.36f,.42f},{-.86f,.66f,-.80f},{.86f,.66f,-.80f}};
D float gem(V p,float w,float h){float a=fabsf(p.x),b=fabsf(p.z),q=mx(a*.866f+b*.5f,b);/* 여섯 모 보석: 위는 짧고 아래는 길게 */float up=(q*.80f+p.y*.60f)-w*.86f,dn=(q*.86f-p.y*.51f)-w*.86f-h*.10f;return mx(mx(q-w,up),dn)-.015f;}
D R m_min(V p){R r=R0();
 float b=ell(tr(p,0,.18f,0),.86f,.40f,.74f);b=smin(b,ell(tr(p,0,.34f,-.05f),.52f,.36f,.48f),.10f);un(&r,b*.8f,1);
 un(&r,(len2(len2(p.x/1.16f,p.z)-.765f,p.y-.16f)-.050f)*.8f,2);un(&r,mx(fabsf(ell(tr(p,0,.18f,0),.86f,.40f,.74f))-.02f,fabsf(p.y+.02f)-.03f)*.7f,2);
 un(&r,ell(tr(p,0,.66f,.0f),.20f,.15f,.20f),6);un(&r,tor(tr(p,0,.60f,0),.21f,.035f),2);
 /* 앞 얼굴: 등불 두 개 */
 for(int q=-1;q<2;q+=2){un(&r,ell(tr(p,q*.30f,.26f,.66f),.115f,.095f,.10f),8);V e=tr(p,q*.30f,.26f,.655f);un(&r,torz(v3(e.x,e.y*1.18f,e.z),.125f,.026f)*.8f,2);}
 un(&r,rbox(tr(p,0,.10f,.74f),.10f,.035f,.04f,.015f),2);
 for(int k=0;k<4;k++){V c=v3(RT_[k][0],RT_[k][1],RT_[k][2]);un(&r,cap2(p,v3(c.x*.42f,.22f,c.z*.5f),sub(c,v3(0,.12f,0)),.105f,.065f),3);V q=sub(p,c);un(&r,rcyl(tr(q,0,-.07f,0),.135f,.13f,.04f),1);un(&r,tor(tr(q,0,-.12f,0),.13f,.026f),2);un(&r,sph(tr(q,0,.12f,0),.055f),2);
  float R_=.50f;un(&r,(len2(len2(q.x,q.z)-R_,q.y-.06f)-.028f)*.9f,2);/* 날개 두 장 + 보호 고리 */V w=ry(tr(q,0,.075f,0),PH*PI*5+k*.8f);un(&r,ell(v3(fabsf(w.x)-.24f,w.y+w.z*.18f,w.z),.23f,.012f,.055f)*.6f,4);un(&r,mx(bx2(q.x,q.y-.06f,R_,.010f),fabsf(q.z)-.014f),2);}
 /* 청사초롱(앞 두 개) */
 for(int q=-1;q<2;q+=2){V l=tr(p,q*.88f,-.42f,.42f);un(&r,cap(p,v3(q*.95f,.16f,.42f),v3(q*.88f,-.22f,.42f),.014f),2);float d=ell(l,.17f,.20f,.17f)+.010f*cosf(atan2f(l.x,l.z)*10);un(&r,mx(d,fabsf(l.y)-.17f)*.8f,7);un(&r,rcyl(tr(l,0,.18f,0),.095f,.028f,.012f),2);un(&r,rcyl(tr(l,0,-.18f,0),.095f,.028f,.012f),2);un(&r,cap2(p,v3(q*.88f,-.62f,.42f),v3(q*.88f,-.84f,.42f),.030f,.012f),7);}
 /* 집게와 큰 자수정(돎) */
 un(&r,rcyl(tr(p,0,-.24f,.06f),.21f,.10f,.03f),3);un(&r,tor(tr(p,0,-.31f,.06f),.21f,.040f),2);
 for(int k=0;k<4;k++){float a=k*PI/2+PI/4;V d=v3(sinf(a),0,cosf(a));V c=v3(0,0,.06f);V A=add(c,add(mul(d,.20f),v3(0,-.33f,0))),B=add(c,add(mul(d,.63f),v3(0,-.60f,0))),C=add(c,add(mul(d,.56f),v3(0,-1.04f,0))),E=add(c,add(mul(d,.32f),v3(0,-1.32f,0)));float z=cap2(p,A,B,.052f,.062f);z=smin(z,cap2(p,B,C,.062f,.050f),.03f);z=smin(z,cap2(p,C,E,.050f,.018f),.03f);un(&r,z*.9f,2);un(&r,sph(sub(p,B),.082f),3);}
 V g=ry(tr(p,0,-.84f,.06f),PH*PI/3);un(&r,gem(g,.46f,.5f)*.9f,5);
 return r;}
D M c_min(int m,V p,V n){M r=base(m,p,n);if(m==5){V g=ry(tr(p,0,-.84f,.06f),PH*PI/3);V u=ry(n,PH*PI/3);float f=.5f+.5f*dot(n,nrm(v3(-.5f,.55f,.65f)));r.c=mixv(rgb(0x4a08a8),rgb(0xd868ff),f*f);r.c=mul(r.c,.8f+.45f*fb(add(mul(g,5),mul(u,2)),3,4));r.c=mixv(r.c,rgb(0xffe8ff),.45f*ss(.84f,.98f,f));r.em=.30f;r.ro=.04f;}
 if(m==7){r.em=.55f;r.ro=.3f;}return r;}
/* ===== 천문 의장 드론: 혼천의 ===== */
D void i_arm(void){mt(1,K_CRYS,0x1a5ae8,0xb0f4ff,1);mt(2,K_GOLD,0xffd060,0xd89420,1);mt(3,K_LACQ,0x1a4ac8,0x0c2a88,1);mt(4,K_GOLD,0xffe9a8,0xf0c050,1);mt(5,K_CRYS,0xd8201c,0xff7a4a,1);mt(6,K_EMIT,0xbff4ff,0,1.2f);mt(7,K_CLOTH,0xd01c28,0,1);}
D void hoop(R*r,V q,float R_,float w,float t,int bead){/* q의 y가 고리 축 */float l=len2(q.x,q.z)-R_;un(r,(bx2(l,q.y,t,w)-.012f)*.9f,2);un(r,(bx2(l,q.y,t+.010f,w*.42f)-.004f)*.9f,3);if(bead){float a=atan2f(q.x,q.z),k=roundf(a*bead/(2*PI))*2*PI/bead;un(r,sph(sub(q,v3(sinf(k)*R_,0,cosf(k)*R_)),w*1.10f),4);}}
D R m_arm2(V p){R r=R0();un(&r,sph(p,.52f),1);
 /* 도는 고리 셋: 180도 돌면 같은 모양이라 끊김 없이 이어짐 */
 float a=PH*PI;hoop(&r,rx(ry(p,a),PI/2),1.16f,.060f,.030f,0);hoop(&r,rx(ry(rz(p,.42f),-a+1.1f),PI/2),.96f,.050f,.026f,0);hoop(&r,rz(rx(ry(p,.5f),a+.6f),PI/2),.78f,.042f,.022f,0);
 /* 세로 축 */un(&r,cap(p,v3(0,-1.26f,0),v3(0,-.52f,0),.032f),2);un(&r,cap(p,v3(0,.52f,0),v3(0,1.26f,0),.032f),2);
 /* 눕힌 큰 고리(고정) + 별 구슬 */{V q=rx(p,-.26f);q.y+=.10f;hoop(&r,q,1.36f,.085f,.040f,16);}
 /* 꼭대기 장식 · 받침 */un(&r,sph(tr(p,0,1.33f,0),.10f),4);un(&r,cone(tr(p,0,1.50f,0),.06f,.01f,.10f),2);un(&r,tor(tr(p,0,1.24f,0),.12f,.030f),2);
 un(&r,ell(tr(p,0,-1.30f,0),.30f,.10f,.30f),2);un(&r,tor(tr(p,0,-1.27f,0),.29f,.035f),4);un(&r,sph(tr(p,0,-1.42f,0),.085f),6);
 for(int q=-1;q<2;q+=2){V l=tr(p,q*1.18f,-.72f,.52f);un(&r,cap(p,v3(q*1.18f,-.26f,.60f),v3(q*1.18f,-.54f,.52f),.014f),2);float d=ell(l,.15f,.18f,.15f)+.008f*cosf(atan2f(l.x,l.z)*10);un(&r,mx(d,fabsf(l.y)-.15f)*.8f,5);un(&r,rcyl(tr(l,0,.16f,0),.085f,.025f,.012f),2);un(&r,rcyl(tr(l,0,-.16f,0),.085f,.025f,.012f),2);un(&r,cap2(p,v3(q*1.18f,-.90f,.52f),v3(q*1.18f,-1.10f,.52f),.028f,.012f),7);}
 return r;}
D M c_arm(int m,V p,V n){M r=base(m,p,n);if(m==1){V q=ry(p,-PH*PI*2);float f=fb(mul(q,3.4f),4,7),g=.5f+.5f*dot(n,nrm(v3(-.45f,.6f,.66f)));r.c=mixv(mixv(rgb(0x0a36c0),rgb(0x2aa8ff),ss(.35f,.6f,f)),rgb(0xd8fbff),ss(.60f,.74f,f)*.85f);r.c=mixv(r.c,rgb(0xeaffff),.5f*ss(.86f,.99f,g));r.em=.62f;r.ro=.05f;}if(m==5){r.em=.55f;r.ro=.3f;}return r;}
static const OBJ L[]={{"col",m_col,c_col,i_col,0,-.02f,0,1.62f,0,5,0},{"mine",m_min,c_min,i_min,0,-.24f,0,1.96f,0,13,0},{"armil",m_arm2,c_arm,i_arm,0,.03f,0,1.66f,0,8,0}};
int main(int c,char**a){PH=c>5?atof(a[5]):0;for(unsigned i=0;i<sizeof L/sizeof*L;i++)if(!strcmp(a[1],L[i].n))render(L+i,atoi(a[2]),atoi(a[2]),atoi(a[3]),a[4],0);return 0;}
