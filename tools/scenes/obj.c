/* 3D 물건 그리기: 거리 함수(SDF) 모양 + 광선 추적 조명. ./obj <물건> <폭> <높이> <표본> <출력.pam> [yaw도] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef struct{float x,y,z;}V;
#define I static inline
I V v3(float x,float y,float z){V r={x,y,z};return r;} I V add(V a,V b){return v3(a.x+b.x,a.y+b.y,a.z+b.z);} I V sub(V a,V b){return v3(a.x-b.x,a.y-b.y,a.z-b.z);}
I V mul(V a,float k){return v3(a.x*k,a.y*k,a.z*k);} I V had(V a,V b){return v3(a.x*b.x,a.y*b.y,a.z*b.z);} I float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} I V nrm(V a){return mul(a,1/sqrtf(dot(a,a)+1e-14f));} I V crs(V a,V b){return v3(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
I V mixv(V a,V b,float t){return add(mul(a,1-t),mul(b,t));} I float cl(float x){return x<0?0:x>1?1:x;} I float mx(float a,float b){return a>b?a:b;} I float mn(float a,float b){return a<b?a:b;} I float ss(float a,float b,float x){float t=cl((x-a)/(b-a));return t*t*(3-2*t);} I float mixf(float a,float b,float t){return a+(b-a)*t;} I float fr(float x){return x-floorf(x);} I float sq(float x){return x*x;}
I float smin(float a,float b,float k){float h=cl(.5f+.5f*(b-a)/k);return b+(a-b)*h-k*h*(1-h);}
static V rgb(int h){return v3(powf(((h>>16)&255)/255.f,2.2f),powf(((h>>8)&255)/255.f,2.2f),powf((h&255)/255.f,2.2f));}
I uint32_t hs(int x,int y,int s){uint32_t h=(uint32_t)x*374761393u+(uint32_t)y*668265263u+(uint32_t)s*2147483647u;h=(h^(h>>13))*1274126177u;return h^(h>>16);} I float hf(int x,int y,int s){return (hs(x,y,s)&0xffffff)/16777216.f;}
I float n2(float x,float y,int s){int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);return mixf(mixf(hf(i,j,s),hf(i+1,j,s),u),mixf(hf(i,j+1,s),hf(i+1,j+1,s),u),v);}
I float n3(V p,int s){int k=floorf(p.z);float f=p.z-k;f=f*f*(3-2*f);return mixf(n2(p.x+k*17.13f,p.y+k*5.7f,s),n2(p.x+(k+1)*17.13f,p.y+(k+1)*5.7f,s),f);}
static float fb(V p,int o,int s){float v=0,a=.5f,t=0;for(int i=0;i<o;i++){v+=a*n3(p,s+i);t+=a;a*=.5f;p=mul(p,2.03f);}return v/t;}
static float vor(float x,float y,int s,float*id){int i=floorf(x),j=floorf(y);float b=9,b2=9;for(int q=-1;q<=1;q++)for(int r=-1;r<=1;r++){float a=i+r+.5f+(hf(i+r,j+q,s)-.5f)*.9f-x,c=j+q+.5f+(hf(i+r,j+q,s+1)-.5f)*.9f-y,d=a*a+c*c;if(d<b){b2=b;b=d;if(id)*id=hf(i+r,j+q,s+2);}else if(d<b2)b2=d;}return sqrtf(b2)-sqrtf(b);}
/* ---- 모양 ---- */
I float box(V p,float a,float b,float c){V q=v3(fabsf(p.x)-a,fabsf(p.y)-b,fabsf(p.z)-c);V m=v3(mx(q.x,0),mx(q.y,0),mx(q.z,0));return sqrtf(dot(m,m))+mn(mx(q.x,mx(q.y,q.z)),0);}
I float bx2(float x,float y,float a,float b){float u=fabsf(x)-a,v=fabsf(y)-b;return sqrtf(sq(mx(u,0))+sq(mx(v,0)))+mn(mx(u,v),0);}
I float cyl(V p,float r,float h){float d=sqrtf(p.x*p.x+p.z*p.z)-r,e=fabsf(p.y)-h;return mn(mx(d,e),0)+sqrtf(sq(mx(d,0))+sq(mx(e,0)));}
I float sph(V p,float r){return sqrtf(dot(p,p))-r;}
I float ell(V p,float a,float b,float c){V q=v3(p.x/a,p.y/b,p.z/c);float k=sqrtf(dot(q,q));V w=v3(q.x/a,q.y/b,q.z/c);return k*(k-1)/(sqrtf(dot(w,w))+1e-6f);}
I float cap(V p,V a,V b,float r){V pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba));V d=sub(pa,mul(ba,h));return sqrtf(dot(d,d))-r;}
typedef struct{float d;int m;}R;
I void un(R*r,float d,int m){if(d<r->d){r->d=d;r->m=m;}}
static int SC;static float FIT=1;static V CT;
/* ===== 근정전 ===== */
enum{M_STONE=1,M_STONE2,M_COL,M_WALL,M_TILE,M_RIDGE,M_UND,M_BEAM,M_BRK,M_GAB,M_PLAQ,M_GOLDB,M_GRASS};
static const float CX[6]={-2.95f,-1.8f,-.62f,.62f,1.8f,2.95f},CZ[6]={-2.1f,-1.25f,-.45f,.45f,1.25f,2.1f};
I float slope(float t){return .62f*t+.38f*t*t;}
/* 지붕 윗면 높이. w: 0 앞뒤 경사, 1 옆 경사. 기왓골 포함 여부 */
static float roofh(float x,float z,float ex,float ez,float ix,float iz,float H,float lift,int gable,float gx,int*w,float*hip,float*tt){
  float ax=fabsf(x),az=fabsf(z);float qx=ax/ex,qz=az/ez;float EX=ex*(1+.035f*qz*qz*qz),EZ=ez*(1+.05f*qx*qx*qx);
  float tz=(EZ-az)/(EZ-iz),tx=(EX-ax)/(EX-ix);float hz=H*slope(cl(tz)),hx;
  if(gable){float Hs=.40f;tx=(EX-ax)/(EX-gx);hx=ax<gx?1e9f:H*slope(cl(tx*Hs))+(tx<0?tx*.2f:0);if(tz<0)hz+=tz*.2f;*hip=ax<gx?9:fabsf(tx*Hs-tz)*(EZ-iz)*.72f;}
  else{hx=H*slope(cl(tx));*hip=fabsf(tx-tz)*(EZ-iz)*.7f;if(tz<0)hz+=tz*.3f;if(tx<0)hx+=tx*.3f;}
  *w=hx<hz;float h=mn(hx,hz);*tt=*w?(gable?tx*.40f:tx):tz;float c=mn(1.1f,qx)*mn(1.1f,qz);h+=lift*powf(c,3.2f)+lift*.12f*(qx*qx*qx);return h;}
static R roof(V p,float y0,float ex,float ez,float ix,float iz,float H,float lift,int gable,float gx){R r={1e9f,0};float bound=box(v3(p.x,p.y-(y0+H*.5f+.1f),p.z),ex*1.06f,H*.5f+.45f,ez*1.08f);if(bound>.35f){r.d=bound;r.m=M_TILE;return r;}
  int w;float hip,t;float h=y0+roofh(p.x,p.z,ex,ez,ix,iz,H,lift,gable,gx,&w,&hip,&t);float qx=fabsf(p.x)/ex,qz=fabsf(p.z)/ez;float EX=ex*(1+.035f*qz*qz*qz),EZ=ez*(1+.05f*qx*qx*qx);
  float out=mx(fabsf(p.x)-EX,fabsf(p.z)-EZ);if(!gable)out=mx(out,-mx(fabsf(p.x)-ix+.02f,fabsf(p.z)-iz+.02f));
  float sp=.150f,u=(w?p.z:p.x)/sp,f=(fr(u)-.5f)*2;float tile=.034f*sqrtf(mx(0,1-sq(f/.62f)));tile-=.008f*fr(t*11);
  float top=p.y-h-tile,bot=h-.105f-p.y;float un_=.016f*fabsf(cosf(u*6.2832f));bot+=0*un_;
  float d=mx(mx(top,bot)*.62f,out);if(d<r.d){r.d=d;r.m=(bot>top&&bot>out-.02f)||p.y<h-.045f?M_UND:M_TILE;}
  /* 마루 */
  float rd=mx(mx(fabsf(hip)-.055f,mx(p.y-h-.135f,h-.05f-p.y)),out+.04f);un(&r,rd*.7f,M_RIDGE);
  if(gable){float hg=y0+roofh(gx*.98f,p.z,ex,ez,ix,iz,H,lift,1,gx,&w,&hip,&t);float a=mx(mx(fabsf(fabsf(p.x)-gx)-.06f,mx(p.y-hg-.14f,hg-.12f-p.y)),fabsf(p.z)-ez*.62f);un(&r,a*.7f,M_RIDGE);
    float yr=y0+H+.05f*sq(p.x/gx)*1.6f;un(&r,box(v3(p.x,p.y-yr-.10f,p.z),gx+.06f,.125f,.062f)*.9f,M_RIDGE);
    /* 합각 벽 */float gb=mx(fabsf(fabsf(p.x)-gx+.22f)-.12f,mx(p.y-(hg-.03f),y0+.3f-p.y));gb=mx(gb,fabsf(p.z)-ez*.66f);un(&r,gb*.7f,M_GAB);
    /* 취두 */V q=v3(fabsf(p.x)-gx+.02f,p.y-yr-.30f,p.z);un(&r,smin(box(q,.07f,.13f,.045f)-.02f,sph(sub(q,v3(-.07f,.12f,0)),.065f),.05f),M_RIDGE);}
  /* 잡상 */{float ax=fabsf(p.x),az=fabsf(p.z);for(int i=0;i<5;i++){float k=.05f+.055f*i,hx=EX-(ex-(gable?gx:ix))*k*(gable?1.f:1.f),hz=EZ-(gable?(ez-iz)*k*.40f:(ez-iz)*k);int w2;float hp,t2;float yy=y0+roofh(hx,hz,ex,ez,ix,iz,H,lift,gable,gx,&w2,&hp,&t2);un(&r,ell(v3(ax-hx,p.y-yy-.185f,az-hz),.028f,.062f,.028f)*.8f,M_RIDGE);}}
  return r;}
static R mpal(V p){R r={1e9f,0};
  /* 월대 두 단 */float ax=fabsf(p.x),az=fabsf(p.z);
  un(&r,box(v3(p.x,p.y-.24f,p.z),5.1f,.24f,4.15f)-.012f,M_STONE);un(&r,box(v3(p.x,p.y-.72f,p.z),4.25f,.25f,3.35f)-.012f,M_STONE);
  un(&r,box(v3(p.x,p.y-.49f,p.z),5.18f,.030f,4.23f)-.012f,M_STONE2);un(&r,box(v3(p.x,p.y-.97f,p.z),4.33f,.030f,3.43f)-.012f,M_STONE2);
  un(&r,box(v3(p.x,p.y-1.06f,p.z),3.45f,.07f,2.6f)-.01f,M_STONE2);
  /* 난간 */for(int k=0;k<2;k++){float X=k?4.20f:5.05f,Z=k?3.30f:4.10f,y=k?1.0f:.52f;float dx=ax-X,dz=az-Z;float bnd=mx(mx(dx,dz),-mx(ax-X+.2f,az-Z+.2f));bnd=mx(bnd,fabsf(p.y-y-.2f)-.3f);if(bnd>.25f){un(&r,bnd,M_STONE2);continue;}
    /* 변마다 */for(int e=0;e<2;e++){float s=e?p.z:p.x,L=e?Z:X,o=e?ax-X:az-Z;float gate=e?(1e9f):(p.z>0?.66f:.66f);float n=roundf(L*2/.47f),st=L*2/n,c=roundf((s+L)/st);c=mx(0,mn(n,c));float sc=s-(c*st-L);float pc=c*st-L;if(!e&&fabsf(pc)<gate-.12f)continue;
      float post=box(v3(sc,p.y-y-.17f,o),.042f,.19f,.042f)-.006f;post=mn(post,ell(v3(sc,p.y-y-.41f,o),.045f,.062f,.045f)*.8f);un(&r,post,M_STONE2);
      float rl=box(v3(s,p.y-y-.27f,o),L,.022f,.024f)-.008f;float sm=fr((s+L)/st);float lot=mx(ell(v3((sm-.5f)*st,p.y-y-.165f,o),.055f,.085f,.03f)*.8f,fabsf(s)-L);rl=mn(rl,lot);rl=mn(rl,box(v3(s,p.y-y-.055f,o),L,.03f,.03f)-.004f);if(!e)rl=mx(rl,gate-fabsf(s));un(&r,rl,M_STONE2);}}
  /* 계단 */for(int k=0;k<2;k++){float zf=k?3.38f:4.18f,y=k?.5f:0,top=k?1.0f:.52f;float zz=p.z-zf;if(p.z<0)continue;int N=6;float st=.62f/N,sh=(top-y)/N;float i=floorf(zz/st);i=mx(0,mn(N-1,i));float d=1e9f;for(int q=-1;q<=1;q++){float j=mx(0,mn(N-1,i+q)),ht=y+(N-j)*sh;d=mn(d,mx(p.y-ht,zz-(j+1)*st));}d=mx(d,mx(-zz-.05f,ax-.52f));d=mx(d,y-p.y);un(&r,d*.75f,M_STONE2);
    float hh=y+(1-cl(zz/.66f))*(top-y)+.05f;float sd=mx(mx(p.y-hh,-zz-.05f),mx(zz-.68f,fabsf(ax-.58f)-.065f));sd=mx(sd,y-p.y);un(&r,sd*.75f,M_STONE2);
    float mid=mx(mx(p.y-hh+.035f,-zz-.05f),mx(zz-.64f,ax-.15f));mid=mx(mid,y-p.y);un(&r,mid*.75f,M_STONE);}
  float Y=1.13f;
  /* 아래층 */float bd=box(v3(p.x,p.y-Y-.95f,p.z),3.6f,1.05f,2.8f);if(bd<.3f){
    for(int i=0;i<6;i++){float zc=fabsf(p.z)-2.1f;un(&r,cyl(v3(p.x-CX[i],p.y-Y-.68f,zc),.088f,.68f),M_COL);un(&r,cyl(v3(p.x-CX[i],p.y-Y-.03f,zc),.125f,.05f)-.01f,M_STONE2);un(&r,cyl(v3(fabsf(p.x)-2.95f,p.y-Y-.68f,p.z-CZ[i]),.088f,.68f),M_COL);un(&r,cyl(v3(fabsf(p.x)-2.95f,p.y-Y-.03f,p.z-CZ[i]),.125f,.05f)-.01f,M_STONE2);}
    un(&r,box(v3(p.x,p.y-Y-.68f,p.z),2.93f,.68f,2.07f),M_WALL);
    un(&r,box(v3(p.x,p.y-Y-1.25f,p.z),2.98f,.075f,2.13f)-.01f,M_BEAM);un(&r,box(v3(p.x,p.y-Y-1.37f,p.z),3.05f,.032f,2.2f)-.006f,M_BEAM);
    for(int t=0;t<3;t++){float o=.10f+.125f*t,y=Y+1.45f+.092f*t;float n=(ax-2.95f)>(az-2.1f)*1.0f?1:0;float s=n?p.z:p.x,dd=n?ax-2.95f:az-2.1f;float L=n?2.1f:2.95f;float c=roundf(s/.295f);c=mx(-floorf(L/.295f),mn(floorf(L/.295f),c));un(&r,box(v3(s-c*.295f,p.y-y,dd-o*.5f),.036f,.032f,o*.5f+.05f)-.006f,M_BRK);un(&r,box(v3(s-c*.295f,p.y-y-.02f,dd-o),.098f,.022f,.024f)-.005f,M_BRK);}
    un(&r,box(v3(p.x,p.y-Y-1.55f,p.z),3.0f,.18f,2.15f),M_BRK+100);}
  R q=roof(p,2.80f,3.95f,3.08f,2.15f,1.33f,.88f,.27f,0,0);if(q.d<r.d)r=q;
  /* 위층 */float Y2=3.86f;bd=box(v3(p.x,p.y-Y2-.3f,p.z),2.9f,.75f,2.1f);if(bd<.3f){un(&r,box(v3(p.x,p.y-Y2-.10f,p.z),2.20f,.36f,1.38f),M_WALL+100);
    for(int i=0;i<6;i++){un(&r,cyl(v3(p.x-CX[i]*.75f,p.y-Y2-.1f,az-1.40f),.062f,.36f),M_COL);un(&r,cyl(v3(ax-2.21f,p.y-Y2-.1f,p.z-CZ[i]*.66f),.062f,.36f),M_COL);}
    un(&r,box(v3(p.x,p.y-Y2-.30f,p.z),2.26f,.06f,1.44f)-.008f,M_BEAM);un(&r,box(v3(p.x,p.y-Y2-.40f,p.z),2.32f,.028f,1.5f)-.006f,M_BEAM);
    for(int t=0;t<3;t++){float o=.10f+.12f*t,y=Y2+.47f+.085f*t;int n=(ax-2.21f)>(az-1.4f);float s=n?p.z:p.x,dd=n?ax-2.21f:az-1.4f,L=n?1.4f:2.21f;float c=roundf(s/.275f);c=mx(-floorf(L/.275f),mn(floorf(L/.275f),c));un(&r,box(v3(s-c*.275f,p.y-y,dd-o*.5f),.034f,.030f,o*.5f+.05f)-.006f,M_BRK);un(&r,box(v3(s-c*.275f,p.y-y-.02f,dd-o),.09f,.02f,.022f)-.005f,M_BRK);}
    un(&r,box(v3(p.x,p.y-Y2-.56f,p.z),2.26f,.17f,1.44f),M_BRK+100);
    /* 현판 */V w=v3(p.x,p.y-Y2-.44f,p.z-1.90f);w=v3(w.x,w.y*.94f-w.z*.34f,w.y*.34f+w.z*.94f);un(&r,box(w,.36f,.15f,.025f)-.008f,M_PLAQ);}
  q=roof(p,4.56f,3.36f,2.52f,0,0,1.55f,.29f,1,2.05f);if(q.d<r.d)r=q;
  return r;}
/* ===== 유물 ===== */
enum{M_JAR=20,M_CEL,M_GOLD,M_JADE,M_BRONZE,M_WOOD};
static float lathe(V p,const float(*k)[2],int n){/* 윤곽(반지름,높이) 다각선까지 거리: 부드럽게 이은 단면 */float x=sqrtf(p.x*p.x+p.z*p.z),y=p.y,d=1e9f,s=1;for(int i=0,j=n-1;i<n;j=i,i++){float ex=k[j][0]-k[i][0],ey=k[j][1]-k[i][1],wx=x-k[i][0],wy=y-k[i][1],t=cl((wx*ex+wy*ey)/(ex*ex+ey*ey));float bx=wx-ex*t,by=wy-ey*t;d=mn(d,bx*bx+by*by);int c1=y>=k[i][1],c2=y<k[j][1],c3=ex*wy>ey*wx;if((c1&&c2&&c3)||(!c1&&!c2&&!c3))s=-s;}return s*sqrtf(d);}
static float PK[200][2];static int PN;
static void prof(const float(*c)[2],int n,float th){/* 캐트멀롬으로 촘촘히 → 바깥+안쪽 */PN=0;float O[100][2];int m=0;for(int i=0;i<n-1;i++)for(int j=0;j<7;j++){float t=j/7.f;const float*a=c[i?i-1:0],*b=c[i],*d=c[i+1],*e=c[i+2<n?i+2:n-1];for(int q=0;q<2;q++)O[m][q]=.5f*(2*b[q]+(d[q]-a[q])*t+(2*a[q]-5*b[q]+4*d[q]-e[q])*t*t+(3*b[q]-a[q]-3*d[q]+e[q])*t*t*t);m++;}O[m][0]=c[n-1][0];O[m][1]=c[n-1][1];m++;
  PK[PN][0]=0;PK[PN++][1]=O[0][1];for(int i=0;i<m;i++){PK[PN][0]=O[i][0];PK[PN++][1]=O[i][1];}for(int i=m-1;i>m*.55f;i-=2){PK[PN][0]=mx(.01f,O[i][0]-th);PK[PN++][1]=O[i][1]-(i==m-1?0:.0f);}PK[PN][0]=0;PK[PN++][1]=O[(int)(m*.55f)][1];}
static float chul(float x,float y){/* 出자 세움 장식 (너비 1 기준, 높이 0~2.6) */float d=bx2(x,y-1.25f,.062f,1.28f);for(int i=0;i<3;i++){float b=.62f+i*.66f,w=.31f-.02f*i;d=mn(d,bx2(x,y-b,w,.058f));d=mn(d,bx2(fabsf(x)-w+.02f,y-b-.17f,.058f,.22f));float q=fabsf(fabsf(x)-w+.02f)+fabsf(y-b-.40f);d=mn(d,(q-.115f)*.70f);}float q=fabsf(x)+fabsf(y-2.56f);return mn(d,(q-.19f)*.70f);}
static float seg2(float x,float y,float ax,float ay,float bx,float by){float px=x-ax,py=y-ay,ex=bx-ax,ey=by-ay,t=cl((px*ex+py*ey)/(ex*ex+ey*ey));return sqrtf(sq(px-ex*t)+sq(py-ey*t));}
static float antl(float x,float y){/* 사슴뿔 */float d=1e9f;float P[6][2]={{0,0},{.05f,.7f},{.18f,1.3f},{.2f,1.85f},{.08f,2.35f},{.12f,2.7f}};for(int i=0;i<5;i++)d=mn(d,seg2(x,y,P[i][0],P[i][1],P[i+1][0],P[i+1][1])-.07f);d=mn(d,seg2(x,y,.1f,.95f,-.42f,1.3f)-.06f);d=mn(d,seg2(x,y,-.42f,1.3f,-.46f,1.62f)-.055f);d=mn(d,seg2(x,y,.2f,1.6f,.62f,1.85f)-.06f);d=mn(d,seg2(x,y,.62f,1.85f,.62f,2.15f)-.055f);d=mn(d,(fabsf(x+.46f)+fabsf(y-1.7f)-.12f)*.7f);d=mn(d,(fabsf(x-.62f)+fabsf(y-2.25f)-.12f)*.7f);return mn(d,(fabsf(x-.12f)+fabsf(y-2.8f)-.14f)*.7f);}
static float gogok(V p,float s){/* 곱은옥: 머리 공 + 휘어진 꼬리 */p=mul(p,1/s);float a=atan2f(p.y+.30f,p.x-.36f);float R=.47f;float b=2.42f,e=4.35f;if(a<0)a+=6.2832f;a=mx(b,mn(e,a));float t=(a-b)/(e-b);V c=v3(.36f+R*cosf(a),-.30f+R*sinf(a),0);V d=sub(p,c);float r=.235f-.15f*t;return smin(sqrtf(dot(d,d))-r,sph(v3(p.x-.0f,p.y-.0f,p.z),.255f),.06f)*s;}
static R mcrown(V p){R r={1e9f,0};float rad=sqrtf(p.x*p.x+p.z*p.z),a=atan2f(p.x,p.z);const float RR=1.0f;float th=rad-RR;if(rad<RR-.25f||fabsf(th)>.5f){float d=mx(fabsf(th)-.13f,mx(p.y-3.2f,-.65f-p.y));if(d>.1f){r.d=d*.9f;r.m=M_GOLD;return r;}}
  float u=a*RR,y=p.y;/* 관테 */float band=mx(fabsf(th)-.014f,fabsf(y-.18f)-.20f);un(&r,band,M_GOLD);un(&r,sqrtf(sq(th)+sq(fabsf(y-.18f)-.20f))-.022f,M_GOLD);
  /* 세움 장식 */float S=1.0f;for(int i=-1;i<=1;i++){float c=i*.82f;float d2=chul((u-c)/S,(y-.30f)/S)*S;float w=sqrtf(sq(mx(d2,0))+sq(mx(fabsf(th)-.010f,0)))+mn(mx(d2,fabsf(th)-.010f),0);un(&r,w*.85f-.004f,M_GOLD);
    if(d2<.35f){/* 달개와 곱은옥 */for(int j=0;j<3;j++){float b=.62f+j*.66f+.30f,ww=.31f-.02f*j;for(int q=-1;q<=1;q+=2){V c2=v3(u-c-q*(ww-.02f),y-b+.02f,th-.05f);un(&r,ell(c2,.062f,.062f,.012f)*.7f,M_GOLD+100);un(&r,ell(v3(u-c-q*.16f,y-(b-.30f)+.055f,th-.045f),.05f,.05f,.012f)*.7f,M_GOLD+100);}un(&r,gogok(v3(u-c,y-b+.12f,th-.055f),.15f)*.85f,M_JADE);un(&r,ell(v3(u-c,y-b-.12f,th-.045f),.05f,.05f,.012f)*.7f,M_GOLD+100);}}}
  for(int s=-1;s<=1;s+=2){float c=s*1.98f;float d2=antl((u-c)*s,y-.28f);float w=sqrtf(sq(mx(d2,0))+sq(mx(fabsf(th)-.010f,0)))+mn(mx(d2,fabsf(th)-.010f),0);un(&r,w*.8f-.004f,M_GOLD);if(d2<.3f)for(int j=0;j<5;j++){float hh=.75f+.42f*j;un(&r,ell(v3((u-c)*s-.1f-.02f*j,y-hh-.05f,th-.045f),.05f,.05f,.012f)*.7f,M_GOLD+100);}}
  /* 관테 달개·옥 */{float n=roundf(u/.21f),c=u-n*.21f;int k=(int)n;un(&r,ell(v3(c,y-.27f,th-.045f),.052f,.052f,.012f)*.7f,M_GOLD+100);if(k&1)un(&r,gogok(v3(c,y-.10f,th-.05f),.125f)*.85f,M_JADE);else un(&r,ell(v3(c,y-.07f,th-.045f),.052f,.052f,.012f)*.7f,M_GOLD+100);}
  /* 드리개 */for(int s=-1;s<=1;s+=2){float c=s*1.40f;V q=v3(u-c,0,th-.05f);if(y<.1f&&fabsf(u-c)<.25f){float lk=fr(y/.105f)-.5f;float ch=sqrtf(sq(sqrtf(sq(q.x)+sq(lk*.105f))-.030f)+sq(q.z))-.012f;ch=mx(ch,mx(-.62f-y,y-.0f));un(&r,ch*.8f,M_GOLD);float n=roundf(y/.13f);n=mx(-4,mn(-1,n));un(&r,ell(v3(fabsf(q.x)-.055f,y-n*.13f,q.z),.034f,.044f,.01f)*.65f,M_GOLD+100);un(&r,gogok(v3(q.x+.02f,y+.74f,q.z),.24f)*.85f,M_JADE);un(&r,ell(v3(q.x,y+.665f,q.z),.05f,.03f,.05f)*.8f,M_GOLD);}}
  return r;}
static R mmir(V p){R r={1e9f,0};/* 면이 z+ */float a=sqrtf(p.x*p.x+p.y*p.y);float d=mx(a-1.5f,fabsf(p.z)-.045f);un(&r,d,M_BRONZE);float rim=sqrtf(sq(a-1.45f)+sq(p.z-.045f))-.062f;un(&r,rim,M_BRONZE);
  for(int s=-1;s<=1;s+=2){V q=v3(p.x-s*.20f,p.y-.36f,p.z-.05f);float t=sqrtf(sq(sqrtf(sq(q.y)+sq(q.z))-.085f)+sq(q.x)*.45f)-.038f;un(&r,t*.75f,M_BRONZE);}return r;}
/*GW*/static R mgw(V p);static R map(V p){if(SC==5)return mgw(p);R r={1e9f,0};switch(SC){case 0:return mpal(p);case 1:{float w=1+.012f*sinf(atan2f(p.z,p.x)+p.y);V q=v3(p.x*w,p.y,p.z);un(&r,lathe(q,PK,PN)*.96f,M_JAR);return r;}case 2:un(&r,lathe(p,PK,PN),M_CEL);return r;case 3:return mcrown(p);case 4:return mmir(p);}return r;}
/* ---- 재질 ---- */
typedef struct{V c;float ro,me,co;/*코팅*/ float bump;}M;
static float lineT(float x,float w){return 1-ss(w*.6f,w,fabsf(x));}
static float crane(float x,float y,int part){/* 상감 학 -1..1 : part 0 흰색 1 검정 */float d=1e9f;if(!part){float bx=x*.96f-y*.28f,by=x*.28f+y*.96f;d=(sqrtf(sq(bx/.34f)+sq(by/.13f))-1)*.13f;/* 몸 */for(int i=0;i<5;i++){float t=i/4.f;d=mn(d,seg2(x,y,.02f-.06f*i,.05f,-.12f-.10f*i,.62f-.07f*i)-.045f);d=mn(d,seg2(x,y,.10f-.05f*i,-.02f,.18f-.13f*i,-.52f+.05f*i)-.042f);(void)t;}d=mn(d,seg2(x,y,.28f,.08f,.55f,.22f)-.04f);d=mn(d,seg2(x,y,.55f,.22f,.72f,.20f)-.038f);}else{d=seg2(x,y,.72f,.20f,.92f,.15f)-.022f;d=mn(d,seg2(x,y,-.30f,-.10f,-.72f,-.22f)-.018f);d=mn(d,seg2(x,y,-.30f,-.05f,-.74f,-.14f)-.018f);d=mn(d,seg2(x,y,-.52f,.34f,-.60f,.42f)-.05f);d=mn(d,seg2(x,y,-.36f,-.32f,-.44f,-.36f)-.05f);d=mn(d,sqrtf(sq(x-.70f)+sq(y-.215f))-.016f);}return d;}
static M mgwm(int m,V p,V n,float a,float b);static M mat(int m,V p,V n){M r={v3(.5f,.5f,.5f),.8f,0,0,0};float a=fb(mul(p,3.1f),4,3),b=fb(mul(p,14),3,9);if(SC==5)return mgwm(m,p,n,a,b);
  switch(m){
   case M_STONE:case M_STONE2:{V c=mixv(rgb(0xd9d0bf),rgb(0xb9ae9b),a*1.1f-.1f);if(m==M_STONE){float u=fabsf(n.x)>.6f?p.z:p.x,v=p.y;float row=floorf(v/.162f),o=u/.62f+row*.5f,id=hf((int)floorf(o),(int)row,3);if(fabsf(n.y)<.5f){c=mul(c,.84f+.26f*id);float jx=mn(fr(o),1-fr(o))*.62f,jy=mn(fr(v/.162f),1-fr(v/.162f))*.162f;c=mul(c,mixf(.50f,1,ss(.004f,.016f,mn(jx,jy))));}else{float ox=p.x/.5f,oz=p.z/.5f;c=mul(c,.9f+.16f*hf((int)floorf(ox),(int)floorf(oz),5));float j=mn(mn(fr(ox),1-fr(ox)),mn(fr(oz),1-fr(oz)))*.5f;c=mul(c,mixf(.68f,1,ss(.003f,.014f,j)));}}c=mul(c,.86f+.26f*b);r.c=c;r.ro=.9f;break;}
   case M_COL:r.c=mul(mixv(rgb(0x8e3a2c),rgb(0x6c281e),a),.9f+.2f*b);r.ro=.45f;r.co=.35f;break;
   case M_WALL:case M_WALL+100:{int up=m>100;float s=fabsf(n.z)>.5f?p.x:p.z;const float*C=fabsf(n.z)>.5f?CX:CZ;float k=up?(fabsf(n.z)>.5f?.75f:.66f):1;int i=0;while(i<4&&s>C[i+1]*k)i++;float L=C[i]*k,W=(C[i+1]-C[i])*k,u=(s-L)/W;float y0=up?3.60f:1.13f,H=up?.62f:1.16f,v=(p.y-y0)/H;V wood=rgb(0x7e3a2c),gr=rgb(0x3e6f5a),pap=rgb(0xe6d9b4);float nd=4,q=u*nd,fq=fr(q);float ed=mn(fq,1-fq)/nd*W;r.c=wood;r.ro=.6f;
      if(ed<.018f||v<.035f||v>.965f){r.c=mul(wood,.8f);break;}
      float lo=up?.0f:.30f;if(v>.80f&&!up){/* 교창 */float gx=fr(u*22),gy=fr((v-.8f)*24);r.c=(gx<.32f||gy<.30f)?gr:mul(pap,.42f);if(v<.825f)r.c=wood;}
      else if(v>lo){/* 꽃살창 */float X=(s-L)/.062f,Y=(p.y-y0)/.062f;float d1=fabsf(fr(X+Y)-.5f),d2=fabsf(fr(X-Y)-.5f),d3=fabsf(fr(X*1)-.5f);int bar=d1>.36f||d2>.36f||d3>.42f;r.c=bar?gr:mul(pap,.40f);if(v<lo+.03f)r.c=wood;}
      else{float pv=v/.30f;int in=ed>.05f&&pv>.2f&&pv<.88f;r.c=in?mul(rgb(0x3f7f62),1):wood;if(in){float cx=(fq-.5f)/nd*W,cy=(pv-.54f)*.30f*H;float rr=sqrtf(cx*cx+cy*cy);if(rr<.075f)r.c=rgb(0xd8a23a);if(rr<.052f)r.c=rgb(0xb8402c);if(rr<.022f)r.c=rgb(0xe8d080);}}r.c=mul(r.c,.9f+.2f*b);break;}
   case M_TILE:{r.c=mul(mixv(rgb(0x50555b),rgb(0x33373c),a),.78f+.5f*b);r.ro=.62f;r.co=.18f;break;}
   case M_RIDGE:{float f=fr(p.y*18);r.c=mul(mixv(rgb(0xcfcac0),rgb(0x8d8c88),a*.9f),f<.25f?.72f:1);if(n.y>.55f)r.c=rgb(0x4c525a);r.ro=.85f;break;}
   case M_UND:{float s=fabsf(p.x)/3.4f>fabsf(p.z)/2.6f?p.z:p.x;float q=fr(s/.115f);V g=rgb(0x3d8468);if(fabsf(n.y)<.6f){/* 처마 끝 */float dd=sqrtf(sq((q-.5f)*.115f)+0);r.c=dd<.038f?mixv(rgb(0xd9b04a),rgb(0xc8523a),dd<.016f):rgb(0x2f5a4c);}else r.c=q>.22f&&q<.78f?g:mul(rgb(0xb45038),.75f);r.ro=.7f;break;}
   case M_BEAM:{float s=fabsf(n.z)>.5f?p.x:p.z;V g=rgb(0x3f8c6c);float k=fr(s/.60f+.5f);float e=fabsf(k-.5f)*2;r.c=g;if(e>.62f){float q=(e-.62f)/.38f;int z=(int)(q*5);int cs[5]={0xf0e6c8,0xc8482e,0x2e5f9c,0xe0a23a,0xb83a28};r.c=rgb(cs[z>4?4:z]);}else if(fabsf(p.y*20-floorf(p.y*20)-.5f)>.44f)r.c=mul(g,1.35f);r.ro=.6f;break;}
   case M_BRK:{float q=fr(p.y*10.9f);int k=(int)(floorf(p.y*10.9f));r.c=(k&1)?rgb(0x3f8f70):rgb(0x3a6aa0);if(n.y<-.5f)r.c=rgb(0xc4502f);if(fabsf(n.y)<.4f&&q>.72f)r.c=rgb(0xe6c874);r.ro=.6f;break;}
   case M_BRK+100:r.c=rgb(0x7c2c20);if(fr((fabsf(n.z)>.5f?p.x:p.z)/.295f+.5f)>.2f&&fr((fabsf(n.z)>.5f?p.x:p.z)/.295f+.5f)<.8f)r.c=rgb(0x9ac0a0);r.ro=.8f;break;
   case M_GAB:{float q=fr(p.z/.16f);r.c=q<.12f?rgb(0x5a2018):rgb(0x9a3a28);if(p.y>5.2f&&sqrtf(sq(p.z)+sq(p.y-5.42f))<.13f)r.c=rgb(0xd8a840);break;}
   case M_PLAQ:{float y=p.y-4.30f;int ed=fabsf(p.x)>.31f||fabsf(y)>.115f;r.c=ed?rgb(0xb83a28):rgb(0x14161c);if(!ed){float x=fr((p.x+.30f)/.2f)-.5f,v=y/.09f;float d=1;int k=(int)floorf((p.x+.30f)/.2f);/* 세 글자 느낌의 획 */d=mn(d,fabsf(v-.7f)*.09f);d=mn(d,fabsf(v+.1f)*.09f);d=mn(d,fabsf(v+.75f)*.09f);d=mn(d,fabsf(x)*.2f);if(k==1)d=mn(d,fabsf(x-.22f)*.2f);if(k==0)d=mn(d,fabsf(x+.25f)*.2f);if(d<.010f&&fabsf(x)<.36f&&fabsf(v)<.9f)r.c=rgb(0xf0d078);}r.ro=.5f;break;}
   case M_JAR:{V c=mixv(rgb(0xf3efe4),rgb(0xe2dccb),a*1.2f-.2f);float id;float x=atan2f(p.z,p.x)*3.4f,cr=vor(x*1.3f+a*1.5f,p.y*3.6f+b*.3f,3,&id);c=mul(c,mixf(.90f,1,ss(.0f,.022f,cr)));float st=ss(.60f,.80f,fb(add(mul(p,1.1f),v3(3,1,7)),4,21));c=mixv(c,rgb(0xd9c39a),st*.55f);if(p.y<-1.34f)c=mixv(c,rgb(0xb59468),ss(-1.34f,-1.44f,p.y)*.8f);r.c=c;r.ro=.25f;r.co=1;break;}
   case M_CEL:{float an=atan2f(p.x,p.z),rd=sqrtf(p.x*p.x+p.z*p.z);V c=mixv(rgb(0x9cc4b0),rgb(0x77a894),a);float pool=0;V wh=rgb(0xeff0e2),bk=rgb(0x2a322e);float y=p.y;
      /* 구름·학: 칸 반복 */if(y<1.18f&&y>-1.05f){float row=floorf((y+1.05f)/.56f),v=fr((y+1.05f)/.56f)-.5f;float N=6;float u=an/6.2832f*N+((int)row&1)*.5f;float id=floorf(u);u=fr(u)-.5f;float X=u*6.2832f*rd/N,Y=v*.56f;float rr=sqrtf(X*X+Y*Y);
        if((int)row!=9){float d=fabsf(rr-.222f);if(d<.009f)c=wh;d=fabsf(rr-.245f);if(d<.006f)c=bk;if(rr<.21f){float up=((int)id+(int)row)&1?1:-1;float w=crane(X/.20f*(up>0?1:-1),Y/.20f*1.0f,0),k=crane(X/.20f*(up>0?1:-1),Y/.20f,1);if(w<0)c=wh;if(k<0)c=bk;}
          else{/* 사이 구름 */float U=fr(u+1.0f)-.5f,XX=U*6.2832f*rd/N,YY=(fr(v+1.0f)-.5f)*.56f;XX=fabsf(XX)-.5f*6.2832f*rd/N;/* 칸 모서리 */float d1=sqrtf(XX*XX+sq(fabsf(YY)-.0f));float q=mn(mn(sqrtf(sq(XX)+sq(YY-.02f))-.035f,sqrtf(sq(fabsf(XX)-.035f)+sq(YY+.012f))-.026f),bx2(XX+.0f,YY+.045f,.012f,.05f)-.006f);if(rr>.262f&&q<0)c=wh;(void)d1;}}}
      /* 어깨 여의두·아래 연꽃잎 */if(y>1.18f&&y<1.50f){float N=10,u=fr(an/6.2832f*N)-.5f,v=(y-1.18f)/.32f;float e=v-(.18f+.55f*fabsf(cosf(u*3.1416f)));if(fabsf(e)<.05f)c=wh;if(fabsf(e-.13f)<.028f)c=bk;if(e<-.25f&&sqrtf(sq(u*2.2f)+sq(v-.30f))<.14f)c=wh;}
      if(y<-1.05f&&y>-1.72f){float N=14,u=fr(an/6.2832f*N)-.5f,v=(y+1.72f)/.67f;float e=v-(.96f-1.9f*u*u*1.4f);if(fabsf(e)<.045f||fabsf(fabsf(u)-.49f)<.03f)c=wh;if(fabsf(e+.13f)<.022f)c=bk;}if(fabsf(y+1.05f)<.012f||fabsf(y-1.18f)<.012f)c=wh;if(fabsf(y+1.0f)<.008f||fabsf(y-1.14f)<.008f)c=bk;
      float id;float cr=vor(an*rd*8+a,y*8,7,&id);c=mul(c,mixf(.90f,1,ss(0,.03f,cr)));if(y<-1.86f)c=rgb(0x9a6a48);r.c=mul(c,1-pool);r.ro=.2f;r.co=1;break;}
   case M_GOLD:r.c=mul(mixv(rgb(0xf0c668),rgb(0xd9a548),a),.9f+.2f*b);r.ro=.24f;r.me=1;r.bump=.0045f;break;case M_GOLD+100:r.c=rgb(0xfbdc86);r.ro=.16f;r.me=1;break;
   case M_JADE:r.c=mul(mixv(rgb(0x2f9a63),rgb(0x7fd0a0),a*a*1.3f),1);r.ro=.12f;r.co=1;break;
   case M_BRONZE:{float rd=sqrtf(p.x*p.x+p.y*p.y),an=atan2f(p.y,p.x);float g=ss(.42f,.66f,fb(v3(p.x*1.15f+p.y*.7f+9.3f,p.y*1.2f-p.x*.6f+2.6f,4.5f),5,31));V c=mixv(rgb(0x67604a),rgb(0x4a6e5e),g);c=mixv(c,rgb(0x7fa592),ss(.66f,.80f,fb(mul(p,3.4f),4,37))*.7f);/* 잔무늬: 삼각형 안 가는 줄 */float hgt=1;if(p.z>.03f&&rd<1.40f){float R3[4]={0,.62f,1.02f,1.40f};int z=rd<.62f?0:rd<1.02f?1:2;float ln=1;
        if(z==0){float U=(p.x+.0f)/.155f,W=(p.y)/.155f;float fx=fr(U),fy=fr(W);int up=fx>fy;float s=up?fx-fy:fy-fx;ln=fabsf(fr(s*6+.5f)-.5f)*2;if(mn(mn(fx,1-fx),mn(fy,1-fy))<.05f||fabsf(fx-fy)<.045f)ln=0;}
        else{float N=z==1?28:44,q=(rd-R3[z])/(R3[z+1]-R3[z]);float row=2,qq=q*row,fq=fr(qq);float u=an/6.2832f*N+(((int)qq)&1)*.5f,fu=fr(u);float t=1-fabsf(fu-.5f)*2;int in=fq<t;float s=in?(t-fq):(fq-t);ln=in?fabsf(fr(s*5+.5f)-.5f)*2:fabsf(fr((fu*3)+.5f)-.5f)*2;if(fabsf(fq-t)<.09f||fq<.045f||fq>.955f)ln=0;}
        if(fabsf(rd-.62f)<.02f||fabsf(rd-1.02f)<.02f)ln=0;hgt=ss(.25f,.6f,ln);c=mul(c,.42f+.95f*(1-hgt));}r.c=mul(c,.85f+.3f*b);r.ro=.42f;r.me=.45f*(1-g*.6f);r.co=.25f;break;}
  }return r;}

/* ===== 광안리 ===== */
enum{G_SEA=40,G_SAND,G_PAVE,G_ROAD,G_GRASS,G_SIDE,G_STEEL,G_TRUSS,G_DECK,G_CONC,G_CABLE,G_CAR,G_GLASS,G_APT,G_CAFE,G_TREE,G_TRUNK,G_PARA,G_POLE,G_BODY,G_SKIN,G_HULL,G_SAIL,G_BUOY,G_RED,G_ROOF};
#define SX 6.3f
#define SZB -3.1f
#define SZF 3.35f
#define BZ -1.75f
I float zs(float x){float a=fabsf(x);return 1.50f-.018f*x*x-2.5f*ss(3.9f,5.7f,a)+.05f*sinf(x*2.1f+.6f)*(1-ss(3.5f,4.5f,a));}
I float wav(float x,float z,float f){float a=mn(1,.25f-f*.9f);float w=fb(v3(x*2.6f+z*.5f,z*4.2f,1.3f),3,51)-.5f,u=fb(v3(x*9+z*2,z*14,2.1f),2,57)-.5f;return .055f*w*a+.012f*u*a+.018f*powf(.5f+.5f*sinf((f+.10f*n2(x*1.6f,z,5))*15.f),6)*ss(-1.1f,-.35f,f)*ss(-.02f,-.14f,f);}
I float hill(float x,float z){return .78f*expf(-sq((x-5.75f)/.62f)-sq((z+.05f)/.85f))+.30f*expf(-sq((x-5.6f)/.5f)-sq((z-1.1f)/.5f));}
static float gh(float x,float z,int*m){float f=(z-zs(x))*.85f;if(f<0){*m=G_SEA;return wav(x,z,f);}
  if(z>2.93f){*m=G_ROAD;return .125f;}if(z>2.50f&&fabsf(x)<4.6f){*m=G_PAVE;return .150f;}
  if(x>4.25f+.12f*sinf(z*5)){*m=G_GRASS;return .02f+.12f*cl(f*5)+hill(x,z)*ss(0,.3f,f)+.02f*n2(x*9,z*9,3);}if(x<-4.35f){*m=G_PAVE;return .02f+.125f*cl(f*7);}
  *m=G_SAND;return .012f+.115f*cl(f/.75f)+.014f*(fb(v3(x*8,z*8,0),2,61)-.5f)*cl(f*8);}
static float cabY(float ax){if(ax<2.5f)return .87f+1.17f*sq(ax/2.5f);float t=(ax-2.5f)/2.1f;return 2.04f-1.22f*t-.42f*t*(1-t);}
typedef struct{float x,z,w,d,h;int m,c;}B_;
static const B_ BL[]={{-5.80f,-.62f,.27f,.27f,2.45f,G_GLASS,0},{-5.18f,-.28f,.20f,.21f,2.00f,G_GLASS,1},{-5.82f,.12f,.21f,.21f,2.12f,G_GLASS,2},{-5.22f,.42f,.20f,.19f,1.55f,G_GLASS,3},{-5.82f,.78f,.27f,.16f,1.25f,G_APT,0},{-5.16f,1.02f,.25f,.15f,1.02f,G_APT,1},{-5.80f,1.36f,.28f,.15f,.92f,G_APT,2},{-5.10f,1.62f,.22f,.16f,.62f,G_CAFE,0},{-5.75f,1.95f,.27f,.17f,.55f,G_CAFE,1},{-5.05f,2.22f,.24f,.17f,.42f,G_CAFE,2},{-5.72f,2.55f,.27f,.18f,.40f,G_CAFE,3},{5.72f,1.92f,.27f,.18f,.50f,G_CAFE,4},{5.02f,2.12f,.23f,.17f,.36f,G_CAFE,1},{5.72f,2.52f,.27f,.18f,.40f,G_CAFE,0}};
#define NB 14
static const float YT[3][3]={{-1.6f,-.35f,.5f},{2.9f,-.75f,-.35f},{-3.1f,-2.55f,.2f}};
static R mgw(V p){R r={1e9f,0};float ax=fabsf(p.x);int m;
  /* 받침 + 땅·바다 */{float bz=(SZF+SZB)*.5f,hz=(SZF-SZB)*.5f;float e=bx2(p.x,p.z-bz,SX,hz);if(p.y>1.35f){un(&r,mx(p.y-1.0f,e),G_SEA);}else{float h=gh(mx(-SX,mn(SX,p.x)),mx(SZB,mn(SZF,p.z)),&m);float top=(p.y-h)*.72f,d=mx(mx(top,-.62f-p.y),e);if(e>0&&top>0)d=sqrtf(top*top+e*e);un(&r,d,(e>top)?G_SIDE:m);}}
  /* 다리 */{float zz=p.z-BZ,az=fabsf(zz);float b=box(v3(p.x,p.y-1.05f,zz),SX,1.12f,.40f);if(b>.25f)un(&r,b,G_STEEL);else if(ax<SX){
    float y=p.y;/* 트러스 상판 */float qz=az-.165f;float ch=mn(sqrtf(sq(qz)+sq(y-.745f)),sqrtf(sq(qz)+sq(y-.565f)))-.015f;un(&r,ch,G_TRUSS);
    float t=fabsf(fr(p.x/.18f)-.5f)*2,dg=(y-.565f-.18f*t)*.447f;dg=sqrtf(dg*dg+qz*qz)-.0095f;un(&r,mx(dg,fabsf(y-.655f)-.09f),G_TRUSS);
    float vx=(fr(p.x/.18f+.5f)-.5f)*.18f;un(&r,mx(sqrtf(vx*vx+qz*qz)-.007f,fabsf(y-.655f)-.09f),G_TRUSS);
    un(&r,box(v3(0,y-.768f,zz),1,.012f,.195f)-.003f,G_DECK);un(&r,box(v3(0,y-.572f,zz),1,.010f,.165f),G_DECK);
    un(&r,sqrtf(sq(az-.192f)+sq(y-.822f))-.0065f,G_STEEL);{float px=(fr(p.x/.09f)-.5f)*.09f;un(&r,mx(sqrtf(sq(px)+sq(az-.192f))-.005f,fabsf(y-.80f)-.025f),G_STEEL);}
    /* 자동차 */for(int l=-1;l<=1;l+=2){float u=p.x/.40f+l*.23f,k=floorf(u);if(hf((int)k,l,71)<.72f&&fabsf((k+.5f-l*.23f)*.40f)<6.18f){V q=v3((u-k-.5f)*.40f,y-.808f,zz-l*.085f);float c=mn(box(q,.055f,.014f,.026f)-.006f,box(v3(q.x,q.y-.022f,q.z),.030f,.012f,.022f)-.005f);un(&r,c*.9f,G_CAR);}}
    /* 주탑 */{float tx=ax-2.5f;if(fabsf(tx)<.7f){float th=mixf(1.15f,.88f,cl(y/2.1f));un(&r,box(v3(tx,y-1.04f,az-.232f),.068f*th,1.05f,.050f*th)-.014f,G_STEEL);
        const float BY[4]={1.98f,1.42f,1.06f,.46f},BH[4]={.055f,.040f,.0f,.050f};for(int i=0;i<4;i++)if(BH[i]>0)un(&r,box(v3(tx,y-BY[i],zz),.044f,BH[i],.22f)-.008f,G_STEEL);
        /* 둥근 문 모양 보강 */{float a=mx(-(sqrtf(sq(zz)+sq(y-1.74f))-.196f),mx(fabsf(zz)-.21f,mx(1.74f-y,y-1.95f)));un(&r,mx(a,fabsf(tx)-.036f),G_STEEL);}
        un(&r,box(v3(tx,y-.10f,zz),.17f,.13f,.36f)-.03f,G_CONC);un(&r,box(v3(tx,y-.25f,az-.232f),.095f,.06f,.08f)-.01f,G_CONC);un(&r,sph(v3(tx,y-2.135f,az-.232f),.024f),G_RED);}}
    /* 주 케이블·행어 */if(ax<4.62f){float c=cabY(ax),s=(cabY(ax+.02f)-c)/.02f,k=1/sqrtf(1+s*s);un(&r,(sqrtf(sq((y-c)*k)+sq(az-.225f))-.021f)*.95f,G_CABLE);float hx=(fr(p.x/.165f)-.5f)*.165f;float xh=fabsf(p.x-hx);if(fabsf(xh-2.5f)>.10f&&cabY(xh)>.86f){float d=sqrtf(hx*hx+sq(az-.215f))-.0062f;un(&r,mx(d,mx(y-cabY(xh),.76f-y)),G_CABLE);}}
    /* 앵커리지·접속교 다리 */{float tx=ax-4.62f;V q=v3(tx,y-.25f,zz);float a=box(q,.27f,.30f,.27f)-.02f;a=mx(a,(q.x*-.0f+fabsf(q.x)+q.y*.35f-.33f));un(&r,a,G_CONC);un(&r,box(v3(tx+.02f,y-.62f,az-.225f),.16f,.20f,.035f)-.012f,G_CONC);un(&r,box(v3(ax-5.55f,y-.25f,az-.12f),.05f,.31f,.035f)-.01f,G_CONC);un(&r,box(v3(ax-5.55f,y-.03f,zz),.12f,.06f,.24f)-.02f,G_CONC);un(&r,box(v3(ax-5.55f,y-.53f,zz),.05f,.022f,.19f)-.008f,G_CONC);}
  }}
  /* 건물 */for(int s=0;s<2;s++){float b=box(v3(p.x-(s?5.4f:-5.45f),p.y-(s?.35f:1.25f),p.z-(s?2.2f:.95f)),s?.68f:.72f,s?.42f:1.36f,s?.6f:1.95f);if(b>.2f){un(&r,b,G_APT);continue;}for(int i=s?11:0;i<(s?NB:11);i++){const B_*B=BL+i;V q=v3(p.x-B->x,p.y-.12f,p.z-B->z);float d;if(B->m==G_GLASS){float k=B->c;float tw=1-.10f*cl(q.y/B->h)*((int)k&1);float rr=.10f;d=bx2(q.x,q.z,B->w*tw-rr,B->d*tw-rr)-rr;float tp=q.y-B->h+(k==0||k==2?.45f*(q.x*(k==0?1:-1)+.15f):0);d=mx(d,mx(tp*.9f,-q.y));un(&r,d*.95f,G_GLASS);un(&r,box(v3(q.x,q.y-.05f,q.z),B->w+.05f,.07f,B->d+.05f)-.01f,G_CONC);}
      else if(B->m==G_APT){d=box(v3(q.x,q.y-B->h*.5f,q.z),B->w,B->h*.5f,B->d)-.006f;un(&r,d,G_APT);un(&r,box(v3(q.x,q.y-B->h-.03f,q.z),B->w*.35f,.05f,B->d*.6f)-.006f,G_ROOF);}
      else{d=box(v3(q.x,q.y-B->h*.5f,q.z),B->w,B->h*.5f,B->d)-.008f;un(&r,d,G_CAFE);un(&r,mx(box(v3(q.x,q.y-B->h-.02f,q.z),B->w+.012f,.035f,B->d+.012f),-box(v3(q.x,q.y-B->h-.04f,q.z),B->w-.02f,.05f,B->d-.02f)),G_ROOF);un(&r,box(v3(q.x+.08f,q.y-B->h-.03f,q.z),.05f,.04f,.04f)-.004f,G_CONC);}}}
  /* 백사장: 파라솔·사람 */if(p.y<.62f){float s=zs(p.x);float b=mx(mx(p.y-.42f,fabsf(p.x)-4.2f),mx(s+.02f-p.z,p.z-2.95f));if(b>.2f)un(&r,b,G_SAND);else{
    for(int k=0;k<2;k++){float u=p.x/.44f+k*.5f,i=floorf(u);float cx=(i+.5f-k*.5f)*.44f+(hf((int)i,k,81)-.5f)*.10f,cz=zs(cx)+.42f+k*.32f+(hf((int)i,k,82)-.5f)*.05f;float d=1e9f;if(hf((int)i,k,83)<.74f&&fabsf(cx)<3.9f&&cz<2.42f){V q=v3(p.x-cx,p.y-.10f,p.z-cz);float R_=sqrtf(q.x*q.x+q.z*q.z);float cone=mx(q.y-.235f+R_*.42f,mx(.150f-q.y,R_-.135f));cone=mx(cone,-(q.y-.222f+R_*.42f))*.8f;un(&r,cone,G_PARA+100*(k+1));un(&r,mx(R_-.006f,fabsf(q.y-.11f)-.13f),G_POLE);un(&r,box(v3(q.x-.09f,q.y-.022f,q.z-.03f),.022f,.008f,.055f)-.004f,G_PARA+100*(k+1));}
      d=mx(.02f,(.5f-fabsf(u-i-.5f))*.44f+.04f);if(d<r.d)r.d=d;}
    for(int k=0;k<4;k++){float w=.31f,u=p.x/w+k*.37f,i=floorf(u);float cx=(i+.5f-k*.37f)*w+(hf((int)i,k,91)-.5f)*.12f,j=(hf((int)i,k,92)-.5f)*.10f;float cz=k==3?2.66f+j:zs(cx)+(k==0?.10f:k==1?.26f:.60f)+j;if(hf((int)i,k,93)<(k==3?.6f:.5f)&&fabsf(cx)<4.1f){int mm;float g=k==3?.15f:gh(cx,cz,&mm);V q=v3(p.x-cx,p.y-g,p.z-cz);float lg=mn(cap(q,v3(-.010f,.0f,0),v3(-.007f,.045f,0),.0075f),cap(q,v3(.012f,.0f,.006f),v3(.007f,.045f,0),.0075f));un(&r,lg,G_SKIN);un(&r,cap(q,v3(0,.050f,0),v3(0,.082f,0),.0165f),G_BODY+100*(k+1));un(&r,sph(sub(q,v3(0,.118f,0)),.0165f),G_SKIN);}
      float d=mx(.015f,(.5f-fabsf(u-i-.5f))*w+.05f);if(d<r.d)r.d=d;}}}
  /* 길 나무·차 */{float b=mx(mx(p.y-.60f,fabsf(p.x)-6.25f),mx(2.65f-p.z,p.z-3.35f));if(b>.15f)un(&r,b,G_ROAD);else{float w=.62f,u=p.x/w,i=floorf(u);V q=v3((u-i-.5f)*w,p.y-.13f,p.z-2.885f);if(fabsf((i+.5f)*w)<4.4f){un(&r,cap(q,v3(0,0,0),v3(0,.2f,0),.014f),G_TRUNK);float n=(fb(mul(v3(p.x,p.y,p.z),16),2,33)-.5f)*.05f;un(&r,(ell(sub(q,v3(0,.29f,0)),.105f,.115f,.10f)+n)*.7f,G_TREE);float d=(.5f-fabsf(u-i-.5f))*w+.03f;if(d<r.d)r.d=d;}
    for(int l=0;l<2;l++){float u2=p.x/.56f+l*.4f,k=floorf(u2);if(hf((int)k,l,75)<.6f&&fabsf((k+.5f-l*.4f)*.56f)<6.15f){V c=v3((u2-k-.5f)*.56f,p.y-.158f,p.z-3.06f-l*.17f);un(&r,mn(box(c,.075f,.018f,.034f)-.008f,box(v3(c.x,c.y-.03f,c.z),.042f,.018f,.029f)-.006f)*.9f,G_CAR);}float d=(.5f-fabsf(u2-k-.5f))*.56f+.05f;if(d<r.d)r.d=d;}}}
  /* 언덕 숲 */if(p.x>3.9f&&p.z<2.0f){float b=mx(mx(p.y-1.30f,4.2f-p.x),mx(p.x-6.3f,mx(-1.3f-p.z,p.z-1.8f)));if(b>.2f)un(&r,b,G_TREE);else{float w=.235f;for(int a=-1;a<=1;a++)for(int c=-1;c<=1;c++){int i=(int)floorf(p.x/w)+a,j=(int)floorf(p.z/w)+c;float cx=(i+.5f+(hf(i,j,41)-.5f)*.5f)*w,cz=(j+.5f+(hf(i,j,42)-.5f)*.5f)*w;if(cx>6.14f||cx<4.5f||cz>1.62f||(cz-zs(cx))<.24f||hf(i,j,43)>.86f)continue;int mm;float g=gh(cx,cz,&mm),R_=.095f+.05f*hf(i,j,44);V q=v3(p.x-cx,p.y-g-R_*1.15f,p.z-cz);float n0=ell(q,R_,R_*1.2f,R_);if(n0<.08f)n0=(n0+(fb(mul(p,15),2,34)-.5f)*.07f)*.65f;un(&r,n0,G_TREE);un(&r,cap(q,v3(0,-R_*1.2f,0),v3(0,0,0),.014f),G_TRUNK);}float lim=.22f;if(r.d>lim)r.d=lim;}}
  /* 배 */for(int i=0;i<3;i++){V q=v3(p.x-YT[i][0],p.y-.02f,p.z-YT[i][1]);float b=sph(v3(q.x,q.y-.25f,q.z),.42f);if(b>.15f){un(&r,b,G_SAIL);continue;}float c=cosf(YT[i][2]),s=sinf(YT[i][2]);q=v3(q.x*c-q.z*s,q.y,q.x*s+q.z*c);float h=mx(ell(v3(q.x,q.y-.05f,q.z),.19f,.075f,.055f),q.y-.055f);un(&r,h*.8f,G_HULL);un(&r,cap(q,v3(.02f,.05f,0),v3(.02f,.56f,0),.006f),G_POLE);
    {float bz=q.z-.10f*(q.x)*(q.x);float t1=mx(mx(.09f-q.y,.03f-q.x),(q.x-.03f)*.93f+(q.y-.53f)*.37f)-.0f;un(&r,mx(t1,fabsf(bz)-.005f)*.8f,G_SAIL);float t2=mx(mx(.08f-q.y,q.x-.0f),(-q.x)*.95f+(q.y-.45f)*.42f);un(&r,mx(t2,fabsf(q.z)-.005f)*.8f,G_SAIL+100);}}
  {V q=v3(p.x-1.15f,p.y-.03f,p.z-.45f);float b=sph(q,.24f);if(b>.12f)un(&r,b,G_HULL);else{un(&r,mx(ell(v3(q.x,q.y-.03f,q.z),.17f,.06f,.052f),q.y-.045f)*.8f,G_HULL);un(&r,box(v3(q.x+.01f,q.y-.07f,q.z),.045f,.026f,.03f)-.008f,G_GLASS+100);}}
  /* 부표 */{float bz=zs(p.x)-.62f;if(ax<3.9f&&fabsf(p.z-bz)<.3f&&p.y<.3f){float c=(fr(p.x/.30f)-.5f)*.30f;un(&r,sqrtf(sq(c)+sq(p.y-.025f)+sq((p.z-bz)*.95f))-.024f,G_BUOY);}else if(p.y<.6f&&r.d>.2f&&ax<4.2f&&fabsf(p.z-bz)<.6f)r.d=.2f;}
  return r;}
static M mgwm(int m0,V p,V n,float a,float b){M r={v3(.5f,.5f,.5f),.8f,0,0,0};int m=m0,k=0;while(m>=100){m-=100;k++;}
  switch(m){
  case G_SEA:{float f=(p.z-zs(p.x))*.85f,d=-f;V c=mixv(rgb(0x7fdccb),rgb(0x2fb0c0),ss(0,.55f,d));c=mixv(c,rgb(0x1b7fb0),ss(.45f,1.5f,d));c=mixv(c,rgb(0x12588f),ss(1.4f,3.4f,d));c=mul(c,.88f+.24f*fb(v3(p.x*1.3f,p.z*3,0),3,11));
    float nn=fb(v3(p.x*3.2f,p.z*3.2f,0),3,12),n4=fb(v3(p.x*13,p.z*17,0),2,14);float foam=ss(.085f+.05f*nn,.02f,d)*ss(.25f,.5f,n4+.25f);float cr=powf(.5f+.5f*sinf((f+.10f*n2(p.x*1.6f,p.z,5))*15.f),9)*ss(-1.0f,-.4f,f)*ss(-.03f,-.16f,f);foam=mx(foam,cr*ss(.42f,.60f,nn*.55f+n4*.5f));foam=mx(foam,.55f*ss(.70f,.78f,n4)*ss(.52f,.62f,nn)*ss(1.0f,2.0f,d));
    /* 뱃길 */{float bx=1.15f-.12f-p.x,dz=fabsf(p.z-.45f);if(bx>0&&bx<1.6f){float w=fabsf(dz-.05f-.17f*bx);foam=mx(foam,ss(.045f,.0f,w)*(1-bx/1.6f)*(.5f+n4));foam=mx(foam,ss(.05f,.0f,dz)*(1-bx/1.0f)*(.4f+n4));}}
    /* 교각 물거품 */{float q=box(v3(fabsf(p.x)-2.5f,0,p.z-BZ),.20f,1,.39f);foam=mx(foam,ss(.07f,.0f,q)*(.35f+.8f*n4));}
    foam=cl(foam);r.c=mixv(c,rgb(0xf6fbfb),foam);r.ro=.10f+.5f*foam;r.co=.85f*(1-foam);break;}
  case G_SAND:{float f=(p.z-zs(p.x))*.85f;V c=mixv(rgb(0xf0dcae),rgb(0xdfc48e),a);c=mul(c,.88f+.24f*b);c=mixv(c,rgb(0xb0935f),ss(.17f,.05f,f+.05f*(a-.5f))*.75f);r.c=c;r.ro=.9f;if(f<.09f)r.co=.35f;break;}
  case G_PAVE:{float u=p.x/.10f,v=p.z/.10f;int q=((int)floorf(u)+(int)floorf(v))&1;r.c=mul(q?rgb(0xd8c8b0):rgb(0xc4a98c),.9f+.2f*b);if(p.x<-4.35f)r.c=mul(rgb(0xb9b9b4),.85f+.25f*b);float w=fabsf(p.z-2.72f-.05f*sinf(p.x*3));if(p.x>-4.35f&&w<.03f)r.c=rgb(0x5f97a8);break;}
  case G_ROAD:{r.c=mul(rgb(0x565a60),.85f+.3f*b);if(fabsf(p.z-3.145f)<.007f&&fr(p.x/.22f)<.55f)r.c=rgb(0xe8e4d0);if(p.z<2.965f||p.z>3.325f)r.c=rgb(0xc9c5bb);break;}
  case G_GRASS:{float s=1-n.y;r.c=mul(mixv(rgb(0x6f9a4a),rgb(0x4f7c38),a),.8f+.4f*b);float f=(p.z-zs(p.x))*.85f;if(f<.16f)r.c=mul(mixv(rgb(0xa39684),rgb(0x7f7567),b),.8f+.5f*a);(void)s;break;}
  case G_SIDE:{float x=mx(-SX,mn(SX,p.x)),z=mx(SZB,mn(SZF,p.z));float f=(z-zs(x))*.85f;float s=fabsf(n.x)>.5f?p.z:p.x;float bed=f<0?mx(-.46f,.02f+f*.42f)+.025f*(n2(s*3,1,4)-.5f):9;if(p.y<bed||f>=0){float y=p.y+.03f*(n2(s*2.2f,0,6)-.5f);V c=y>-.02f?rgb(0xe2c997):y>-.20f?rgb(0xcaa873):y>-.36f?rgb(0xa67f56):rgb(0x7d6249);if(f>=0&&x>4.3f&&y>.03f&&z<2.9f)c=rgb(0x5a8240);float id;float st=vor(s*7,p.y*9,8,&id);if(id>.72f&&st>.10f)c=mul(c,.72f);c=mul(c,.82f+.36f*b);r.c=c;r.ro=.9f;}
    else{float d=-p.y;V c=mixv(rgb(0x4fc3d4),rgb(0x135a94),cl(d/.42f));c=mul(c,.92f+.16f*n2(s*2,p.y*7,3));if(d<.012f)c=rgb(0xc8f0f0);r.c=c;r.ro=.08f;r.co=.8f;}break;}
  case G_STEEL:r.c=mul(rgb(0xe9ecec),.93f+.1f*b);r.ro=.4f;r.co=.4f;break;case G_TRUSS:r.c=mul(rgb(0xb9c6cc),.92f+.12f*b);r.ro=.45f;r.co=.3f;break;
  case G_DECK:{float zz=p.z-BZ;r.c=rgb(0x9aa4a8);if(n.y>.6f){r.c=mul(rgb(0x4c5056),.9f+.2f*b);if(fabsf(zz)<.007f)r.c=rgb(0xe6b83a);if(fabsf(fabsf(zz)-.085f)<.004f&&0)r.c=rgb(0xe8e8e0);if(fabsf(zz)>.165f)r.c=rgb(0xb8bfc0);}break;}
  case G_CONC:{r.c=mul(mixv(rgb(0xcfccc3),rgb(0xaaa69b),a),.85f+.28f*b);if(p.y<.07f&&fabsf(p.x)<6.2f&&p.z<-1)r.c=mul(r.c,.62f);r.ro=.9f;break;}
  case G_CABLE:r.c=rgb(0xeef1f0);r.ro=.4f;r.co=.35f;break;
  case G_CAR:{int cs[7]={0xf2f2f0,0xd23b30,0x2f63b8,0x25282c,0xe8b02c,0xb9bec4,0x3f9a78};int l=p.z>0?2+(p.z>3.145f):(p.z>BZ);float u=l>1?p.x/.56f+(l-2)*.4f:p.x/.40f+(l?1:-1)*.23f;float y=l>1?p.y-.158f:p.y-.808f,q=l>1?1.3f:1;r.c=rgb(cs[hs((int)floorf(u),l,77)%7]);if(y>.012f*q&&y<.034f*q&&fabsf(n.y)<.6f)r.c=rgb(0x20303c);if(y<-.012f*q)r.c=rgb(0x18191b);r.ro=.25f;r.co=1;break;}
  case G_GLASS:{if(k){r.c=rgb(0x26475c);r.ro=.1f;r.co=1;break;}int i=0;float bd=9;for(int j=0;j<4;j++){float d=box(v3(p.x-BL[j].x,0,p.z-BL[j].z),BL[j].w,1,BL[j].d);if(d<bd){bd=d;i=j;}}int cs[4]={0x5c93b4,0x86a7b6,0x4a7f9f,0x7c9cae};float fl=fr(p.y/.062f),u=fabsf(n.x)>.7f?p.z:p.x;r.c=mul(rgb(cs[i]),.80f+.35f*hf((int)floorf(p.y/.062f),(int)floorf(u/.07f),i));if(fl<.20f)r.c=rgb(0xdfe6e8);if(i&1?fr(u/.07f)<.14f:0)r.c=rgb(0xe6ebec);if(n.y>.5f)r.c=rgb(0xb4bcc0);r.ro=.10f;r.co=1;break;}
  case G_APT:{float u=fabsf(n.x)>.7f?p.z:p.x;int i=p.z<.95f?0:p.z<1.19f?1:2;int cs[3]={0xf0ece2,0xe6dccb,0xe9e6e0},ac[3]={0x4f86a8,0xc77a4a,0x5f9a80};r.c=rgb(cs[i]);float fx=fr(u/.092f),fy=fr((p.y-.12f)/.078f);if(fabsf(n.y)<.5f){if(fx>.18f&&fx<.82f&&fy>.28f&&fy<.80f){r.c=rgb(0x4a6474);r.co=.8f;r.ro=.1f;}else if(fy<.12f)r.c=mul(r.c,.82f);if(fabsf(n.x)>.7f&&fabsf(p.z-BL[4+i].z)<.03f)r.c=rgb(ac[i]);if(fabsf(n.z)>.7f&&fabsf(p.x-BL[4+i].x)<.028f)r.c=rgb(ac[i]);}else r.c=rgb(0xb4ada0);break;}
  case G_CAFE:{int i=7;float bd=9;for(int j=7;j<NB;j++){float d=box(v3(p.x-BL[j].x,0,p.z-BL[j].z),BL[j].w,1,BL[j].d);if(d<bd){bd=d;i=j;}}int cs[6]={0xe88f5a,0x5fb0b8,0xf0d9a0,0xd96f6a,0x8fb878,0xf3efe6};r.c=rgb(cs[BL[i].c]);float u=fabsf(n.x)>.7f?p.z-BL[i].z:p.x-BL[i].x;float fy=(p.y-.12f)/.13f,q=fr(fy),fx=fr(u/.13f+.5f);if(fabsf(n.y)<.5f){if(fx>.16f&&fx<.84f&&q>.24f&&q<.78f){r.c=hf((int)floorf(u/.13f+.5f),(int)fy,i)>.6f?rgb(0xf4d58a):rgb(0x3f6272);r.co=.8f;r.ro=.1f;}else if(q>.86f)r.c=mul(r.c,.8f);if(fy<1&&q>.80f)r.c=fr(u/.05f)<.5f?rgb(0xf6f2ea):rgb(0xd0483a);}else r.c=rgb(0xc0b6a4);r.c=mul(r.c,.92f+.14f*b);break;}
  case G_ROOF:r.c=rgb(0xf2efe8);break;
  case G_TREE:{float q=n2(p.x*2.7f,p.z*2.7f,4);r.c=mul(mixv(mixv(rgb(0x4d8a3c),rgb(0x2f6a3a),q),rgb(0x86ad48),ss(.5f,.8f,n2(p.x*4.1f+7,p.z*4.1f,8))*.6f),.6f+.8f*b);r.ro=.9f;break;}
  case G_TRUNK:r.c=rgb(0x6d4d35);break;
  case G_PARA:{int cs[6]={0xe2463a,0x2f86c8,0xf2b42e,0x35a47c,0xe86f9a,0xf07a34};k-=1;float u=p.x/.44f+k*.5f,i=floorf(u);float cx=(i+.5f-k*.5f)*.44f+(hf((int)i,k,81)-.5f)*.10f,cz=zs(cx)+.42f+k*.32f+(hf((int)i,k,82)-.5f)*.05f;float an=atan2f(p.z-cz,p.x-cx)/6.2832f*8;V c=rgb(cs[hs((int)i,k,85)%6]);r.c=((int)floorf(an+8)&1)?rgb(0xfaf6ec):c;if(p.y<.18f)r.c=c;r.ro=.7f;break;}
  case G_POLE:r.c=rgb(0xe8e6e0);break;
  case G_BODY:{int cs[8]={0xe2463a,0x2f6fc0,0xf6f3ea,0xf2b42e,0x2f8f6c,0x7a4fa0,0x31363c,0xf08aa0};k-=1;float u=p.x/.31f+k*.37f;r.c=rgb(cs[hs((int)floorf(u),k,95)%8]);break;}
  case G_SKIN:r.c=rgb(0xd9a27c);if(n.y>.25f&&p.y>.2f)r.c=rgb(0x2a201c);break;
  case G_HULL:r.c=p.y<.035f?rgb(0x2a5f9c):rgb(0xf6f6f2);r.ro=.2f;r.co=.8f;break;
  case G_SAIL:r.c=k?rgb(0xe8573f):rgb(0xfaf8f0);if(!k&&fr(p.y/.13f)<.06f)r.c=rgb(0xd9d6ca);r.ro=.8f;break;
  case G_BUOY:r.c=((int)floorf(p.x/.30f)&1)?rgb(0xf0a020):rgb(0xe8502e);r.co=.6f;r.ro=.3f;break;
  case G_RED:r.c=rgb(0xe03428);r.co=.5f;break;}
  return r;}
/* ---- 빛 ---- */
static V SUNd,SUNc;static float SUNr;
static float TM=0;static V env(V d){if(SC==0||SC==5){float y=d.y;V sk=mixv(v3(.92f,.90f,.86f),v3(.42f,.62f,.98f),cl(y*1.2f));V g=v3(.36f,.33f,.28f);return mul(mixv(g,sk,ss(-.12f,.06f,y)),.92f);}
  /* 스튜디오: 어두운 방 + 큰 조명판 */V c=mixv(v3(.10f,.105f,.12f),v3(.30f,.31f,.34f),cl(.5f+.6f*d.y));
  #define PANEL(nx,ny,nz,sx,sy,r,g,b) {V n=nrm(v3(nx,ny,nz)),u=nrm(crs(v3(0,1,0),n)),w=crs(n,u);float k=dot(d,n);if(k>0){float a=dot(d,u)/k,e=dot(d,w)/k;float m=ss(sx,sx*.82f,fabsf(a))*ss(sy,sy*.82f,fabsf(e));c=add(c,mul(v3(r,g,b),m));}}
  PANEL(-.9f,.75f,.8f,.55f,.75f,3.6f,3.45f,3.2f) PANEL(1,.15f,.35f,.22f,.9f,1.5f,1.65f,1.95f) PANEL(.1f,1,.1f,.7f,.5f,1.5f,1.5f,1.5f) PANEL(-.2f,-.1f,1,.5f,.10f,.35f,.34f,.32f)
  return c;}
static __thread uint32_t sd;I float rn(void){sd^=sd<<13;sd^=sd>>17;sd^=sd<<5;return (sd&0xffffff)/16777216.f;}
static float march(V o,V d,float tm,int*m,int n){float t=0;for(int i=0;i<n;i++){V p=add(o,mul(d,t));R r=map(p);float e=.0004f*(1+t*.12f)*FIT;if(r.d<e){*m=r.m;return t;}t+=r.d*.92f;if(t>tm)break;}return -1;}
static V nor(V p,float e){V n=v3(0,0,0);float k[4][3]={{1,-1,-1},{-1,-1,1},{-1,1,-1},{1,1,1}};for(int i=0;i<4;i++){V d=v3(k[i][0],k[i][1],k[i][2]);n=add(n,mul(d,map(add(p,mul(d,e))).d));}return nrm(n);}
static V jit(V n,float r){V v;do{v=v3(rn()*2-1,rn()*2-1,rn()*2-1);}while(dot(v,v)>1);return nrm(add(n,mul(v,r)));}
static V rad(V o,V d,int dep,float*al){int m=0;float t=march(o,d,TM>0?TM:40*FIT,&m,dep?110:TM>0?420:260);if(t<0){if(al)*al=0;return env(d);}if(al)*al=1;V p=add(o,mul(d,t));float e=mx(.0008f*FIT,t*.00035f);V n=nor(p,e);if(dot(n,d)>0)n=sub(n,mul(d,1.02f*dot(n,d)));n=nrm(n);M k=mat(m,p,n);if(k.bump>0){V q=mul(p,7);n=nrm(add(n,mul(v3(n3(q,1)-.5f,n3(q,2)-.5f,n3(q,5)-.5f),k.bump*70)));}
  V q=add(p,mul(n,e*3+.0012f*FIT));V L=jit(SUNd,SUNr);float nl=dot(n,L);V out=v3(0,0,0);int mm;float vis=0;if(nl>0)vis=march(q,L,24*FIT,&mm,130)<0?1:0;
  V dif=mul(SUNc,mx(0,nl)*vis);V w=jit(n,.999f);V in;if(dep<1)in=rad(q,w,dep+1,0);else{int z;in=march(q,w,4*FIT,&z,34)<0?env(w):v3(.10f,.09f,.08f);}
  dif=add(dif,in);V D=mul(had(k.c,dif),1-k.me);out=D;float nv=cl(-dot(n,d)),F=powf(1-nv,5);
  if(k.me>0||k.co>0){V r=sub(d,mul(n,2*dot(d,n)));r=jit(r,k.me>0?k.ro*.55f:k.ro*.22f);if(dot(r,n)<.02f)r=nrm(add(r,mul(n,.05f-dot(r,n)+.02f)));V s;if(dep<1)s=rad(q,r,dep+1,0);else{int z;s=march(q,r,4*FIT,&z,34)<0?env(r):mul(k.c,.35f);}float h=powf(cl(dot(nrm(sub(L,d)),n)),2/(sq(k.ro)*sq(k.ro)+.0008f)*.12f);V sp=mul(SUNc,h*vis*.55f);
    if(k.me>0){V f=mixv(k.c,v3(1,1,1),F*.7f);out=add(out,mul(had(f,add(s,sp)),k.me));}if(k.co>0){float f=(.045f+.95f*F)*k.co;out=add(mul(out,1-f),mul(add(s,sp),f));}}
  return out;}
static float tone(float x){x=mx(0,x);return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
int main(int c,char**v){const char*nm[]={"palace","moonjar","maebyeong","crown","mirror","gwangalli"};for(int i=0;i<6;i++)if(!strcmp(v[1],nm[i]))SC=i;int W=atoi(v[2]),H=atoi(v[3]),N=atoi(v[4]);float yaw=(c>6?atof(v[6]):SC==0?24:0)*.0174533f,pit,dist,fov;V ct;
  static const float J[][2]={{.62f,-1.5f},{.66f,-1.36f},{1.05f,-1.05f},{1.42f,-.45f},{1.5f,.1f},{1.36f,.68f},{1.0f,1.12f},{.68f,1.32f},{.66f,1.42f},{.71f,1.52f}},B[][2]={{.62f,-2.0f},{.64f,-1.9f},{.60f,-1.55f},{.66f,-1.0f},{.86f,-.2f},{1.1f,.6f},{1.13f,1.05f},{.95f,1.42f},{.50f,1.62f},{.34f,1.70f},{.31f,1.80f},{.42f,1.90f}};
  SUNd=nrm(v3(-.62f,.80f,.70f));SUNc=mul(v3(1,.93f,.82f),2.9f);SUNr=.03f;
  switch(SC){case 5:ct=v3(-.15f,.42f,.05f);pit=.36f;dist=40;fov=.0985f;FIT=1;TM=62;break;case 0:ct=v3(.05f,2.62f,0);pit=.215f;dist=24;fov=.236f;FIT=1;break;case 1:prof(J,10,.07f);ct=v3(0,0,0);pit=.20f;dist=9;fov=.215f;FIT=.5f;SUNc=mul(SUNc,.55f);SUNr=.18f;break;case 2:prof(B,12,.06f);ct=v3(0,-.05f,0);pit=.17f;dist=11;fov=.215f;FIT=.5f;SUNc=mul(SUNc,.55f);SUNr=.18f;break;case 3:ct=v3(0,1.16f,0);pit=.17f;dist=11;fov=.19f;FIT=.5f;SUNc=mul(SUNc,.6f);SUNr=.12f;break;default:ct=v3(0,0,0);pit=.22f;yaw+=.38f;dist=9;fov=.18f;FIT=.5f;SUNc=mul(SUNc,.8f);SUNr=.08f;}
  V f=v3(-sinf(yaw)*cosf(pit),-sinf(pit),-cosf(yaw)*cosf(pit)),rt=nrm(crs(f,v3(0,1,0))),up=crs(rt,f),o=sub(ct,mul(f,dist));/* 조명은 카메라 기준으로 */{V s=SUNd;SUNd=nrm(add(add(mul(rt,s.x),v3(0,s.y,0)),mul(nrm(v3(-f.x,0,-f.z)),s.z)));}
  float*im=calloc(W*H*4,4);
  #pragma omp parallel for schedule(dynamic,2)
  for(int y=0;y<H;y++){sd=(y*7919+13)|1;for(int i=0;i<20;i++)rn();for(int x=0;x<W;x++){float*q=im+(y*W+x)*4;for(int s=0;s<N;s++){float px=((x+rn())/W*2-1)*fov*W/H,py=(1-(y+rn())/H*2)*fov;V d=nrm(add(f,add(mul(rt,px),mul(up,py))));float a;V r=rad(o,d,0,&a);if(a>0){q[0]+=mn(r.x,4);q[1]+=mn(r.y,4);q[2]+=mn(r.z,4);q[3]+=1;}}if(q[3]>0){q[0]/=q[3];q[1]/=q[3];q[2]/=q[3];}q[3]/=N;}}
  FILE*o_=fopen(v[5],"wb");fprintf(o_,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",W,H);for(int i=0;i<W*H;i++){V q=v3(im[i*4],im[i*4+1],im[i*4+2]);q=mul(q,SC==0||SC==5?.60f:SC==1?.46f:.66f);float l=dot(q,v3(.3f,.59f,.11f));q=mixv(v3(l,l,l),q,SC==0||SC==5?1.0f:1.04f);unsigned char b[4]={255*powf(tone(q.x),.4545f)+.5f,255*powf(tone(q.y),.4545f)+.5f,255*powf(tone(q.z),.4545f)+.5f,255*im[i*4+3]+.5f};fwrite(b,1,4,o_);}fclose(o_);return 0;}
