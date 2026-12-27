/* 복고양이(직접 만든 모양, v679): ./nk body|arm|stick|horse|dok|pouch 크기 표본 파일 */
#include "../obj/sdf.h"
#include "../obj/kr.h"
D void i_nk(void){mt(1,K_GLAZE,0xfffaf0,0xf4e8d8,1);mt(2,K_LACQ,0xc01c1c,0x8a1012,1);mt(3,K_GOLD,0xffc84a,0xe09a20,1);mt(4,K_FLAT,0x18100e,0,1);mt(5,K_LACQ,0xe07a22,0xc05a10,1);mt(6,K_LACQ,0xff9a9a,0xf07a80,1);mt(7,K_LACQ,0x2a2024,0x1a1216,1);mt(8,K_LACQ,0x8ad8ff,0x4aa8f0,1);mt(9,K_LACQ,0x9a1420,0x6a0a14,1);}
/* 표정: 고양이(v699) 1 = 만세·활짝 · 2 = 시무룩·눈물 */
static int FACE=0;
D float armd(V p){float b=cap2(p,v3(-.62f,-.42f,.24f),v3(-.98f,.40f,.34f),.24f,.20f);return smin(b,ell(tr(p,-1.00f,.66f,.40f),.25f,.29f,.23f),.07f);}
D R m_arm(V p){R r=R0();un(&r,armd(p)*.85f,1);V q=tr(p,-1.00f,.62f,.40f);for(int k=-1;k<2;k++)un(&r,mx(bx2(q.x-k*.10f,q.y-.16f,.012f,.06f),fabsf(armd(p))-.014f)*.7f,2);return r;}
D R m_nk(V p){R r=R0();
 float b=ell(tr(p,0,-.78f,0),.80f,.78f,.66f);b=smin(b,ell(tr(p,0,.36f,.03f),.86f,.68f,.66f),.16f);
 for(int s=-1;s<2;s+=2){V q=tr(p,s*.54f,.92f,0);q=rz(q,s*.30f);float e=cone(tr(q,0,.02f,0),.30f,.03f,.26f);b=smin(b,mx(e,fabsf(q.z)-.13f),.07f);b=smin(b,ell(tr(p,s*.42f,-1.38f,.42f),.30f,.19f,.32f),.06f);}
 b=smin(b,sph(tr(p,-.60f,-.44f,.22f),.25f),.10f);b=smin(b,cap2(p,v3(.56f,-.40f,.30f),v3(.36f,-.70f,.62f),.22f,.19f),.08f);
 un(&r,b*.85f,1);
 for(int s=-1;s<2;s+=2){V q=tr(p,s*.54f,.92f,.10f);q=rz(q,s*.30f);un(&r,mx(cone(tr(q,0,-.01f,0),.18f,.02f,.17f),fabsf(q.z)-.055f)*.8f,2);
  V e=tr(p,s*.33f,.36f,.0f);float a=len2(e.x,e.y);float d=mx(fabsf(a-.14f)-.028f,-e.y+.02f);if(FACE==1){a=len2(e.x,e.y+.05f);d=mx(fabsf(a-.17f)-.036f,-e.y-.03f);}if(FACE==2){a=len2(e.x,e.y-.08f);d=mx(fabsf(a-.14f)-.030f,e.y-.04f);V t=tr(p,s*.36f,.10f,0);un(&r,mx(bx2(t.x,t.y,.045f,.17f)-.02f,fabsf(b)-.035f)*.7f,8);V w=rz(tr(p,s*.34f,.62f,0),s*.42f);un(&r,mx(bx2(w.x,w.y,.12f,.022f),fabsf(b)-.022f)*.7f,4);}un(&r,mx(d,fabsf(b)-.022f)*.7f,4);
  for(int k=-1;k<2;k++){V w=tr(p,s*.60f,.12f+k*.08f,0);w=rz(w,-s*k*.22f);un(&r,mx(bx2(w.x,w.y,.14f,.011f),fabsf(b)-.016f)*.7f,4);}
  if(FACE!=2)un(&r,mx(ell(tr(p,s*.52f,.13f,.45f),.13f,.085f,.4f),fabsf(b)-.010f)*.7f,6);}
 un(&r,ell(tr(p,0,.215f,.68f),.062f,.045f,.05f),2);
 if(FACE==1){float m=mx(ell(tr(p,0,.12f,.5f),.20f,.25f,.5f),p.y-.12f);un(&r,mx(m,fabsf(b)-.020f)*.6f,9);un(&r,mx(ell(tr(p,0,-.07f,.5f),.11f,.07f,.5f),fabsf(b)-.034f)*.6f,6);V q=v3(-p.x,p.y,p.z);float am=mn(armd(p),armd(q));un(&r,am*.85f,1);for(int z=-1;z<2;z+=2){V h=tr(p,z*1.00f,.62f,.40f);for(int k=-1;k<2;k++)un(&r,mx(bx2(h.x-k*.10f,h.y-.16f,.012f,.06f),fabsf(am)-.014f)*.7f,2);}}
 else if(FACE==2){float a=len2(p.x,p.y);un(&r,mx(mx(fabsf(a-.10f)-.02f,-p.y+.03f),fabsf(b)-.02f)*.7f,4);}
 else for(int s=-1;s<2;s+=2){V e=tr(p,s*.085f,.135f,0);float a=len2(e.x,e.y);un(&r,mx(mx(fabsf(a-.085f)-.018f,e.y),fabsf(b)-.018f)*.7f,4);}
 un(&r,mx(ell(tr(p,.34f,.86f,.15f),.30f,.22f,.7f),fabsf(b)-.008f)*.7f,5);un(&r,mx(ell(tr(p,-.36f,.90f,.15f),.24f,.17f,.7f),fabsf(b)-.008f)*.7f,7);
 {V q=tr(p,0,-.20f,.02f);q=rx(q,.10f);float d=len2(len2(q.x/1.10f,q.z)-.635f,q.y)-.085f;un(&r,d*.8f,2);un(&r,sph(tr(p,0,-.36f,.70f),.17f),3);V g=tr(p,0,-.36f,.70f);un(&r,tor(g,.17f,.018f),3);un(&r,mx(bx2(g.x,g.y+.08f,.016f,.07f),fabsf(sph(g,.17f))-.012f)*.8f,4);}
 {V q=tr(p,.12f,-.86f,.76f);q=rz(q,-.12f);q=rx(q,.12f);float d=bx2(q.x,q.y,.10f,.22f)-.20f;un(&r,ext(d,q.z,.045f)*.8f-.02f,3);un(&r,ext(fabsf(d+.05f)-.012f,q.z-.06f,.03f)*.8f,3);}
 un(&r,rcyl(tr(p,0,-1.62f,0),1.05f,.15f,.13f),2);un(&r,tor(tr(p,0,-1.62f,0),1.05f,.045f),3);return r;}
D M c_nk(int m,V p,V n){return base(m,p,n);}
/* 원보(중국 금덩이, v699) */
D void i_yb(void){mt(1,K_GOLD,0xffd04a,0xe8a020,1);mt(2,K_LACQ,0xe02a20,0xa01410,1);}
D R m_yb(V p){R r=R0();float h=ell(tr(p,0,.10f,0),1.22f,.78f,.66f);h=mx(h,p.y-(-.02f+.50f*p.x*p.x));h=mx(h,-p.y-.52f)-.05f;un(&r,smin(h*.75f,ell(tr(p,0,.02f,0),.54f,.46f,.46f)*.9f,.05f),1);un(&r,tor(tr(p,0,-.40f,0),.62f,.05f)*.8f,1);return r;}
/* 윷가락: 배(평평·밝은 나무) / 등(둥글고 X 무늬). 세로로 서 있고, 도는 그림은 카메라를 y축으로 돌려 얻음 */
D void i_yt(void){mt(1,K_WOOD,0xe8c07a,0xc8924a,1.1f);mt(2,K_WOOD,0x8a4a22,0x5a2c12,1.1f);}
D R m_yt(V p){R r=R0();float w=.30f*sqrtf(mx(.05f,1-sq(p.y/2.05f)*.42f));float d=len2(p.x,p.z)-w;d=smax(d,p.z-.06f,.03f);d=smax(d,fabsf(p.y)-1.62f,.10f);un(&r,d*.85f,p.z>.0f?1:2);return r;}
D M c_yt(int m,V p,V n){M r=base(n.z>.5f?1:2,p,n);if(n.z<-.2f)for(int k=-1;k<2;k++){V q=tr(p,0,k*.92f,0);float e=mn(seg2(q.x,q.y,-.15f,-.17f,.15f,.17f),seg2(q.x,q.y,-.15f,.17f,.15f,-.17f));if(e<.035f){r.c=rgb(0x140804);r.ro=.7f;}}return r;}
/* 내 말: 말 머리 · 도깨비 말: 뿔 난 둥근 얼굴 */
D void i_hs(void){mt(1,K_LACQ,0xd8281e,0xa01410,1);mt(2,K_GOLD,0xffc84a,0xe09a20,1);mt(3,K_FLAT,0x18100e,0,1);mt(4,K_LACQ,0x7a0c0a,0x5a0808,1);mt(5,K_LACQ,0x2a6ae0,0x123a98,1);mt(6,K_FLAT,0xfffaf0,0,1);mt(7,K_LACQ,0xffb040,0xe08020,1);mt(8,K_LACQ,0xa8e8ff,0x5ab8f0,1);mt(9,K_LACQ,0xff7a8a,0xe04a5a,1);}
D void bs(R*r,V p,int m){un(r,rcyl(tr(p,0,-1.28f,0),.82f,.16f,.08f),m);un(r,tor(tr(p,0,-1.12f,0),.76f,.055f),2);}
D R m_hs(V p){R r=R0();bs(&r,p,1);p.x=-p.x;float d=cone(tr(p,0,-.72f,0),.62f,.40f,.44f);d=smin(d,cap2(p,v3(.05f,-.40f,0),v3(.14f,.52f,0),.46f,.36f),.16f);d=smin(d,cap2(p,v3(.10f,.66f,0),v3(-.62f,.34f,0),.35f,.21f),.12f);
 for(int s=-1;s<2;s+=2)d=smin(d,cap2(p,v3(.20f,.86f,s*.17f),v3(.24f,1.20f,s*.20f),.11f,.03f),.05f);un(&r,d*.85f,1);
 {float a=1e9f;for(int i=0;i<6;i++){float t=i/5.f;a=mn(a,sph(tr(p,mixf(.24f,.52f,sinf(t*2.6f)),mixf(1.02f,-.42f,t),0),.17f));}un(&r,smax(a,fabsf(p.z)-.13f,.05f)*.8f,2);}
 for(int s=-1;s<2;s+=2){un(&r,sph(tr(p,-.12f,.70f,s*.30f),.075f),3);un(&r,sph(tr(p,-.74f,.36f,s*.13f),.045f),4);}un(&r,(len2(len2((p.x+.42f)*1.0f,p.y-.43f)-.0f,0)*0+fabsf(cap2(p,v3(.10f,.66f,0),v3(-.62f,.34f,0),.35f,.21f)-.012f)+mx(0,fabsf((p.x+.36f)*.90f+(p.y-.46f)*.42f)-.035f)*1.f-.012f)*.6f,2);return r;}
/* 도깨비 FACE(v698): 0 = 화남(말) · 1 = 깔깔 웃음 · 2 = 잡혀서 어질어질(X 눈·눈물) */
D R m_dk(V p){R r=R0();bs(&r,p,5);un(&r,cone(tr(p,0,-.78f,0),.60f,.42f,.36f),5);float d=ell(tr(p,0,.12f,0),.86f,.76f,.76f);for(int s=-1;s<2;s+=2)d=smin(d,ell(tr(p,s*.88f,.10f,0),.16f,.22f,.12f),.06f);un(&r,d*.85f,5);
 un(&r,cap2(p,v3(0,.76f,.05f),v3(.05f,1.34f,.05f),.20f,.03f)*.8f,7);
 if(FACE){float sh=fabsf(d);for(int s=-1;s<2;s+=2){V q=tr(p,s*.34f,.24f,0);float e;
   if(FACE==1){e=fabsf(len2(q.x,q.y+.05f)-.16f)-.048f;e=mx(e,-(q.y-.0f));}
   else{un(&r,mx(ell(tr(p,s*.34f,.24f,.5f),.23f,.23f,.5f),sh-.03f)*.7f,6);e=mn(seg2(q.x,q.y,-.12f,-.12f,.12f,.12f),seg2(q.x,q.y,-.12f,.12f,.12f,-.12f))-.042f;}
   un(&r,mx(mx(e,-p.z),sh-.055f)*.6f,3);
   V b=tr(p,s*.36f,FACE==1?.56f:.58f,0);b=rz(b,s*(FACE==1?.20f:.42f));un(&r,mx(mx(bx2(b.x,b.y,.18f,.042f),-p.z),sh-.055f)*.7f,3);
   if(FACE==2)un(&r,ell(tr(p,s*.50f,-.10f,.60f),.075f,.13f,.07f)*.8f,8);
   else un(&r,cone(tr(p,s*.24f,-.115f,.70f),.07f,.01f,.10f)*.8f,6);}
   if(FACE==1){float mo=mx(ell(tr(p,0,-.10f,.5f),.42f,.36f,.5f),p.y+.06f);un(&r,mx(mo,sh-.025f)*.6f,4);un(&r,mx(ell(tr(p,0,-.40f,.5f),.20f,.12f,.5f),sh-.045f)*.6f,9);}
   else un(&r,mx(ell(tr(p,.02f,-.25f,.5f),.15f,.11f,.5f),sh-.03f)*.7f,4);}
 else{
 for(int s=-1;s<2;s+=2){un(&r,mx(ell(tr(p,s*.33f,.26f,.5f),.20f,.21f,.5f),fabsf(d)-.03f)*.7f,6);un(&r,mx(ell(tr(p,s*.29f,.25f,.5f),.085f,.10f,.5f),fabsf(d)-.05f)*.7f,3);V e=tr(p,s*.36f,.52f,0);e=rz(e,-s*.35f);un(&r,mx(bx2(e.x,e.y,.20f,.045f),fabsf(d)-.055f)*.7f,3);un(&r,cone(tr(p,s*.24f,-.10f,.68f),.07f,.01f,.10f)*.8f,6);}
 un(&r,mx(ell(tr(p,0,-.18f,.5f),.36f,.11f,.5f),fabsf(d)-.025f)*.7f,4);}
 un(&r,ell(tr(p,0,.05f,.76f),.10f,.08f,.08f),5);return r;}
/* 복주머니 */
D void i_pk(void){mt(1,K_CLOTH,0xd01c28,0,1);mt(2,K_GOLD,0xffc84a,0xe09a20,1);mt(3,K_LACQ,0x1a8a5a,0x0c6a40,1);mt(4,K_LACQ,0x2a5ad0,0x123a90,1);}
D R m_pk(V p){R r=R0();float a=atan2f(p.x,p.z);float t=ss(.15f,1.0f,p.y);float d=ell(tr(p,0,-.45f,0),1.12f,.95f,.72f)+.03f*sinf(a*14)*t;float n=(len2(p.x/1.12f,p.z/.72f)-(.42f+.26f*ss(.62f,1.25f,p.y))-.045f*sinf(a*12))*.6f;n=mx(n,fabsf(p.y-.75f)-.50f);d=smin(d,n,.16f);un(&r,d*.62f,1);
 {V q=tr(p,0,.56f,0);un(&r,(len2(len2(q.x/1.12f,q.z/.72f)-.47f,q.y)-.06f)*.62f,2);un(&r,(len2(len2(q.x/1.12f,q.z/.72f)-.47f,q.y-.12f)-.045f)*.62f,2);}
 for(int s=-1;s<2;s+=2){V q=tr(p,s*.24f,.42f,.52f);q=rz(q,s*.9f);un(&r,torz(v3(q.x,q.y*.62f,q.z),.15f,.036f)*.7f,2);un(&r,cap(p,v3(s*.06f,.45f,.52f),v3(s*.30f,-.28f,.80f),.032f),2);un(&r,ell(tr(p,s*.32f,-.44f,.80f),.075f,.17f,.075f),s<0?3:4);}un(&r,sph(tr(p,0,.48f,.52f),.095f),2);return r;}
D M c_pk(int m,V p,V n){M r=base(m,p,n);if(m==1){r.ro=.5f;r.co=.35f;float l=len2(p.x,p.y+.62f);if(p.z>.1f&&(fabsf(l-.42f)<.035f||l<.26f*(1+.18f*cosf(5*atan2f(p.x,p.y+.62f)))))r.c=rgb(0xffc84a);}return r;}
static const OBJ L[]={{"body",m_nk,c_nk,i_nk,0,-.34f,0,1.78f,4,6,0},{"arm",m_arm,c_nk,i_nk,0,-.34f,0,1.78f,4,6,0},{"stick",m_yt,c_yt,i_yt,0,0,0,1.75f,0,0,0},{"pouch",m_pk,c_pk,i_pk,0,-.12f,0,1.52f,-10,8,0},{"horse",m_hs,c_nk,i_hs,0,-.10f,0,1.56f,-28,24,0},{"dok",m_dk,c_nk,i_hs,0,-.06f,0,1.56f,-14,20,0},{"catj",m_nk,c_nk,i_nk,0,-.34f,0,1.86f,0,4,0},{"cats",m_nk,c_nk,i_nk,0,-.34f,0,1.78f,0,8,0},{"ybao",m_yb,c_nk,i_yb,0,0,0,1.42f,-18,26,0},{"dokl",m_dk,c_nk,i_hs,0,-.06f,0,1.56f,-10,10,0},{"dokc",m_dk,c_nk,i_hs,0,-.06f,0,1.56f,-10,10,0}};
int main(int c,char**a){FACE=!strcmp(a[1],"dokl")||!strcmp(a[1],"catj")?1:!strcmp(a[1],"dokc")||!strcmp(a[1],"cats")?2:0;for(unsigned i=0;i<sizeof L/sizeof*L;i++)if(!strcmp(a[1],L[i].n))render(L+i,atoi(a[2]),atoi(a[2]),atoi(a[3]),a[4],c>5?atof(a[5]):0);return 0;}
