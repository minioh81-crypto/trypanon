/* 3D 물건 그리기 공통: 거리 함수(SDF) 모양 + 광선 추적 조명 (유물·재료·랜드마크가 같이 씀) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef struct{float x,y,z;}V;
#define I static inline
#define PI 3.14159265f
I V v3(float x,float y,float z){V r={x,y,z};return r;} I V add(V a,V b){return v3(a.x+b.x,a.y+b.y,a.z+b.z);} I V sub(V a,V b){return v3(a.x-b.x,a.y-b.y,a.z-b.z);}
I V mul(V a,float k){return v3(a.x*k,a.y*k,a.z*k);} I V had(V a,V b){return v3(a.x*b.x,a.y*b.y,a.z*b.z);} I float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} I V nrm(V a){return mul(a,1/sqrtf(dot(a,a)+1e-14f));} I V crs(V a,V b){return v3(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
I V mixv(V a,V b,float t){return add(mul(a,1-t),mul(b,t));} I float cl(float x){return x<0?0:x>1?1:x;} I float mx(float a,float b){return a>b?a:b;} I float mn(float a,float b){return a<b?a:b;} I float ss(float a,float b,float x){float t=cl((x-a)/(b-a));return t*t*(3-2*t);} I float mixf(float a,float b,float t){return a+(b-a)*t;} I float fr(float x){return x-floorf(x);} I float sq(float x){return x*x;} I float len2(float x,float y){return sqrtf(x*x+y*y);}
I float smin(float a,float b,float k){float h=cl(.5f+.5f*(b-a)/k);return b+(a-b)*h-k*h*(1-h);} I float smax(float a,float b,float k){return -smin(-a,-b,k);}
static V rgb(int h){return v3(powf(((h>>16)&255)/255.f,2.2f),powf(((h>>8)&255)/255.f,2.2f),powf((h&255)/255.f,2.2f));}
I uint32_t hs(int x,int y,int s){uint32_t h=(uint32_t)x*374761393u+(uint32_t)y*668265263u+(uint32_t)s*2147483647u;h=(h^(h>>13))*1274126177u;return h^(h>>16);} I float hf(int x,int y,int s){return (hs(x,y,s)&0xffffff)/16777216.f;}
I float n2(float x,float y,int s){int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);return mixf(mixf(hf(i,j,s),hf(i+1,j,s),u),mixf(hf(i,j+1,s),hf(i+1,j+1,s),u),v);}
I float n3(V p,int s){int k=floorf(p.z);float f=p.z-k;f=f*f*(3-2*f);return mixf(n2(p.x+k*17.13f,p.y+k*5.7f,s),n2(p.x+(k+1)*17.13f,p.y+(k+1)*5.7f,s),f);}
static float fb(V p,int o,int s){float v=0,a=.5f,t=0;p=v3(.36f*p.x+.48f*p.y-.80f*p.z,-.80f*p.x+.60f*p.y,.48f*p.x+.64f*p.y+.60f*p.z);for(int i=0;i<o;i++){v+=a*n3(p,s+i);t+=a;a*=.5f;/* 옥타브마다 돌려서 네모 무늬가 안 보이게 */p=mul(v3(.36f*p.x+.48f*p.y-.80f*p.z,-.80f*p.x+.60f*p.y,.48f*p.x+.64f*p.y+.60f*p.z),2.03f);}return v/t;}
static float vor(float x,float y,int s,float*id){int i=floorf(x),j=floorf(y);float b=9,b2=9;for(int q=-1;q<=1;q++)for(int r=-1;r<=1;r++){float a=i+r+.5f+(hf(i+r,j+q,s)-.5f)*.9f-x,c=j+q+.5f+(hf(i+r,j+q,s+1)-.5f)*.9f-y,d=a*a+c*c;if(d<b){b2=b;b=d;if(id)*id=hf(i+r,j+q,s+2);}else if(d<b2)b2=d;}return sqrtf(b2)-sqrtf(b);}
/* 기본 모양 */
I V rx(V p,float a){float c=cosf(a),s=sinf(a);return v3(p.x,p.y*c-p.z*s,p.y*s+p.z*c);} I V ry(V p,float a){float c=cosf(a),s=sinf(a);return v3(p.x*c+p.z*s,p.y,-p.x*s+p.z*c);} I V rz(V p,float a){float c=cosf(a),s=sinf(a);return v3(p.x*c-p.y*s,p.x*s+p.y*c,p.z);} I V tr(V p,float x,float y,float z){return v3(p.x-x,p.y-y,p.z-z);}
I float box(V p,float a,float b,float c){V q=v3(fabsf(p.x)-a,fabsf(p.y)-b,fabsf(p.z)-c);V m=v3(mx(q.x,0),mx(q.y,0),mx(q.z,0));return sqrtf(dot(m,m))+mn(mx(q.x,mx(q.y,q.z)),0);} I float rbox(V p,float a,float b,float c,float r){return box(p,a-r,b-r,c-r)-r;}
I float bx2(float x,float y,float a,float b){float u=fabsf(x)-a,v=fabsf(y)-b;return sqrtf(sq(mx(u,0))+sq(mx(v,0)))+mn(mx(u,v),0);}
I float cyl(V p,float r,float h){float d=len2(p.x,p.z)-r,e=fabsf(p.y)-h;return mn(mx(d,e),0)+sqrtf(sq(mx(d,0))+sq(mx(e,0)));} I float rcyl(V p,float r,float h,float k){return cyl(p,r-k,h-k)-k;}
I float cone(V p,float r0,float r1,float h){/* y -h..h, 아래 r0 위 r1 */float t=(p.y+h)/(2*h),r=mixf(r0,r1,cl(t));float k=1/sqrtf(1+sq((r1-r0)/(2*h)));float d=(len2(p.x,p.z)-r)*k,e=fabsf(p.y)-h;return mx(d,e);}
I float sph(V p,float r){return sqrtf(dot(p,p))-r;} I float tor(V p,float R_,float r){/* y축 고리 */return len2(len2(p.x,p.z)-R_,p.y)-r;} I float torz(V p,float R_,float r){return len2(len2(p.x,p.y)-R_,p.z)-r;}
I float ell(V p,float a,float b,float c){V q=v3(p.x/a,p.y/b,p.z/c);float k=sqrtf(dot(q,q));V w=v3(q.x/a,q.y/b,q.z/c);return k*(k-1)/(sqrtf(dot(w,w))+1e-6f);}
I float cap(V p,V a,V b,float r){V pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba));V d=sub(pa,mul(ba,h));return sqrtf(dot(d,d))-r;}
I float cap2(V p,V a,V b,float r0,float r1){V pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba));V d=sub(pa,mul(ba,h));return (sqrtf(dot(d,d))-mixf(r0,r1,h))*.92f;}
I float seg2(float x,float y,float ax,float ay,float bx,float by){float px=x-ax,py=y-ay,ex=bx-ax,ey=by-ay,t=cl((px*ex+py*ey)/(ex*ex+ey*ey));return len2(px-ex*t,py-ey*t);}
static float pl2(float x,float y,const float(*k)[2],int n){/* 다각형 */float d=1e9f,s=1;for(int i=0,j=n-1;i<n;j=i,i++){float ex=k[j][0]-k[i][0],ey=k[j][1]-k[i][1],wx=x-k[i][0],wy=y-k[i][1],t=cl((wx*ex+wy*ey)/(ex*ex+ey*ey+1e-9f));float bx=wx-ex*t,by=wy-ey*t;d=mn(d,bx*bx+by*by);int c1=y>=k[i][1],c2=y<k[j][1],c3=ex*wy>ey*wx;if((c1&&c2&&c3)||(!c1&&!c2&&!c3))s=-s;}return s*sqrtf(d);}
I float ext(float d2,float z,float h){/* 2D 모양을 두께 h로 */float e=fabsf(z)-h;return mn(mx(d2,e),0)+len2(mx(d2,0),mx(e,0));}
typedef struct{float k[220][2];int n;}PF;
static void smooth(PF*P,const float(*c)[2],int n,int closed,int st){P->n=0;int m=closed?n:n-1;for(int i=0;i<m;i++)for(int j=0;j<st;j++){float t=j/(float)st;const float*a=c[closed?(i+n-1)%n:(i?i-1:0)],*b=c[i],*d=c[(i+1)%n],*e=c[closed?(i+2)%n:(i+2<n?i+2:n-1)];for(int q=0;q<2;q++)P->k[P->n][q]=.5f*(2*b[q]+(d[q]-a[q])*t+(2*a[q]-5*b[q]+4*d[q]-e[q])*t*t+(3*b[q]-a[q]-3*d[q]+e[q])*t*t*t);P->n++;}if(!closed){P->k[P->n][0]=c[n-1][0];P->k[P->n++][1]=c[n-1][1];}}
static void prof(PF*P,const float(*c)[2],int n,float th,float from){/* 그릇 단면: 바깥 → 안쪽(from 비율까지 파냄) */PF O;smooth(&O,c,n,0,7);int m=O.n;P->n=0;
#define PP(a,b) (P->k[P->n][0]=(a),P->k[P->n++][1]=(b))
  PP(0,O.k[0][1]);for(int i=0;i<m;i++)PP(mx(0,O.k[i][0]),O.k[i][1]);if(th>0){for(int i=m-1;i>m*from;i-=2)PP(mx(.01f,O.k[i][0]-th),O.k[i][1]);PP(0,O.k[(int)(m*from)][1]);}else PP(0,O.k[m-1][1]);}
I float lathe(V p,const PF*P){return pl2(len2(p.x,p.z),p.y,P->k,P->n);}
/* 글자 */
static float*GLY;static char GLT[4096];static int GLN;
static void glyload(const char*dir){char f[300];snprintf(f,300,"%s/glyph.bin",dir);FILE*a=fopen(f,"rb");if(!a)return;fseek(a,0,2);long n=ftell(a);rewind(a);GLY=malloc(n);if(fread(GLY,1,n,a)){}fclose(a);GLN=n/4/96/96;snprintf(f,300,"%s/glyph.txt",dir);a=fopen(f,"rb");int k=fread(GLT,1,4000,a);GLT[k]=0;fclose(a);}
static int gi(const char*u){char*q=strstr(GLT,u);if(!q){fprintf(stderr,"글자 없음 %s\n",u);return 0;}return (q-GLT)/3;}
I float glyph(int g,float u,float v){/* u,v -.5..+.5, 위가 + */float x=(u+.5f)*96-.5f,y=(.5f-v)*96-.5f;if(x<0||y<0||x>94||y>94)return .2f;int i=x,j=y;float a=x-i,b=y-j;float*G=GLY+g*96*96+j*96+i;return mixf(mixf(G[0],G[1],a),mixf(G[96],G[97],a),b);}
/* 결과·재질 */
typedef struct{float d;int m;}R; I void un(R*r,float d,int m){if(d<r->d){r->d=d;r->m=m;}} I void cut(R*r,float d){if(-d>r->d)r->d=-d;}
typedef struct{V c;float ro,me,co,bump,em;}M;
enum{K_FLAT,K_STONE,K_CLAY,K_BRONZE,K_IRON,K_GOLD,K_SILVER,K_WOOD,K_JADE,K_GLAZE,K_LACQ,K_BONE,K_CLOTH,K_CRYS,K_EMIT,K_ROCK};
typedef struct{int k,a,b;float s;}MT_;static MT_ MT[40];
static void mt(int i,int k,int a,int b,float s){MT[i].k=k;MT[i].a=a;MT[i].b=b;MT[i].s=s;}
static M base(int m,V p,V n){MT_*t=MT+m;V A=rgb(t->a),B=rgb(t->b);float s=t->s>0?t->s:1;V q=mul(p,s);float a=fb(mul(q,2.6f),4,3),b=fb(mul(q,13),3,9);M r={A,.8f,0,0,0,0};
  switch(t->k){case K_FLAT:r.c=mul(A,.94f+.12f*b);r.ro=.6f;break;
  case K_STONE:r.c=mul(mixv(A,B,cl(a*1.2f-.1f)),.82f+.36f*b);{V w=v3(.36f*q.x+.48f*q.y-.80f*q.z,-.80f*q.x+.60f*q.y,.48f*q.x+.64f*q.y+.60f*q.z);float g=fb(mul(w,21),2,5);r.c=mul(r.c,1-.26f*ss(.60f,.74f,g)+.10f*ss(.36f,.24f,g));}r.ro=.95f;r.bump=.010f;break;
  case K_ROCK:r.c=mul(mixv(A,B,ss(.35f,.65f,a)),.7f+.6f*b);r.ro=.9f;r.bump=.008f;break;
  case K_CLAY:r.c=mul(mixv(A,B,ss(.38f,.72f,fb(mul(q,1.5f),4,23))),.78f+.44f*b);if(n3(mul(q,40),6)>.86f)r.c=mul(r.c,.7f);r.ro=.9f;r.bump=.006f;break;
  case K_BRONZE:{float g=ss(.40f,.62f,fb(add(mul(q,1.4f),v3(5,2,8)),5,31));V c=mixv(A,B,g);c=mixv(c,mul(add(B,v3(.05f,.12f,.09f)),1.35f),ss(.62f,.8f,fb(mul(q,4.2f),4,37))*.7f);r.c=mul(c,.78f+.44f*b);r.ro=.42f;r.me=.55f*(1-g*.75f);r.co=.25f;r.bump=.004f;break;}
  case K_IRON:{float g=.8f*ss(.50f,.78f,fb(add(mul(q,2.6f),v3(3,7,1)),5,41));r.c=mul(mixv(A,B,g),.72f+.55f*b);r.ro=.5f;r.me=.55f*(1-g);r.co=.2f*(1-g);r.bump=.008f;break;}
  case K_GOLD:r.c=mul(mixv(A,B,a),.9f+.2f*b);r.ro=.24f;r.me=1;r.bump=.0035f;break;
  case K_SILVER:r.c=mul(mixv(A,B,ss(.5f,.8f,a)),.88f+.24f*b);r.ro=.26f;r.me=.80f;r.bump=.003f;break;
  case K_WOOD:{float g=fb(v3(q.x*9,q.y*1.1f,q.z*9),3,17),h=fr(g*5);r.c=mul(mixv(A,B,h*.7f+.2f*a),.82f+.36f*b);r.ro=.6f;r.co=.15f;break;}
  case K_JADE:r.c=mul(mixv(A,B,ss(.35f,.7f,a)),.95f+.1f*b);r.ro=.16f;r.co=1;break;
  case K_GLAZE:{r.c=mul(mixv(A,B,a),.96f+.08f*b);r.ro=.18f;r.co=1;break;}
  case K_LACQ:r.c=mul(mixv(A,B,a),.95f+.1f*b);r.ro=.12f;r.co=1;break;
  case K_BONE:r.c=mul(mixv(A,B,ss(.35f,.7f,fb(v3(q.x*3,q.y*3,q.z*3),4,51))),.82f+.32f*b);r.ro=.55f;r.co=.25f;r.bump=.003f;break;
  case K_CLOTH:r.c=mul(A,.8f+.4f*b);r.ro=1;break;
  case K_CRYS:r.c=mixv(A,B,cl(.5f+.5f*n.y+.5f*(a-.5f)));r.ro=.06f;r.co=1;r.em=.22f;break;
  case K_EMIT:r.c=A;r.em=s;break;}
  return r;}
/* 장면 */
typedef struct{const char*n;R(*map)(V);M(*mat)(int,V,V);void(*init)(void);float cx,cy,cz,rad,yaw,pit;int day;float br,asp;}OBJ;static __thread V gA,gN,gD;static __thread float gT;
static const OBJ*OB;static R(*map)(V);static M(*mat)(int,V,V);
static V SUNd,SUNc;static float SUNr,FIT=.5f,TM=40;static int DAY;
static V env(V d){if(DAY){float y=d.y;V sk=mixv(v3(.92f,.90f,.86f),v3(.42f,.62f,.98f),cl(y*1.2f));return mul(mixv(v3(.36f,.33f,.28f),sk,ss(-.12f,.06f,y)),.92f);}
  V c=mixv(v3(.13f,.135f,.15f),v3(.34f,.35f,.39f),cl(.5f+.6f*d.y));
  #define PANEL(nx,ny,nz,sx,sy,r,g,b) {V n=nrm(v3(nx,ny,nz)),u=nrm(crs(v3(0,1,0),n)),w=crs(n,u);float k=dot(d,n);if(k>0){float a=dot(d,u)/k,e=dot(d,w)/k;float m=ss(sx,sx*.82f,fabsf(a))*ss(sy,sy*.82f,fabsf(e));c=add(c,mul(v3(r,g,b),m));}}
  PANEL(-.9f,.75f,.8f,.55f,.75f,3.6f,3.45f,3.2f) PANEL(1,.15f,.35f,.22f,.9f,1.9f,2.05f,2.4f) PANEL(.1f,1,.1f,.7f,.5f,1.5f,1.5f,1.5f) PANEL(-.2f,-.1f,1,.5f,.10f,.35f,.34f,.32f)
  return c;}
static __thread uint32_t sd;I float rn(void){sd^=sd<<13;sd^=sd>>17;sd^=sd<<5;return (sd&0xffffff)/16777216.f;}
static float march(V o,V d,float tm,int*m,int n){float t=0;for(int i=0;i<n;i++){V p=add(o,mul(d,t));R r=map(p);float e=.0004f*(1+t*.12f)*FIT;if(r.d<e){*m=r.m;return t;}t+=r.d*.92f;if(t>tm)break;}return -1;}
static V nor(V p,float e){V n=v3(0,0,0);static const float k[4][3]={{1,-1,-1},{-1,-1,1},{-1,1,-1},{1,1,1}};for(int i=0;i<4;i++){V d=v3(k[i][0],k[i][1],k[i][2]);n=add(n,mul(d,map(add(p,mul(d,e))).d));}return nrm(n);}
static V jit(V n,float r){V v;do{v=v3(rn()*2-1,rn()*2-1,rn()*2-1);}while(dot(v,v)>1);return nrm(add(n,mul(v,r)));}
static V rad(V o,V d,int dep,float*al){int m=0;float t0=0;if(!dep){/* 물건을 감싼 공까지 건너뜀 */V c=v3(OB->cx,OB->cy,OB->cz);t0=mx(0,dot(sub(c,o),d)-OB->br*1.02f);o=add(o,mul(d,t0));}float t=march(o,d,dep?OB->br*1.6f:OB->br*2.1f,&m,dep?80:380);if(t<0){if(al)*al=0;return env(d);}if(al)*al=1;V p=add(o,mul(d,t));float e=mx(.0012f*FIT,(t+t0)*.00035f);V n=nor(p,e);if(dot(n,d)>0)n=sub(n,mul(d,1.02f*dot(n,d)));n=nrm(n);M k=mat(m,p,n);if(k.bump>0){V q=mul(p,DAY?7:16);n=nrm(add(n,mul(v3(n3(q,1)-.5f,n3(q,2)-.5f,n3(q,5)-.5f),k.bump*70)));}
  V q=add(p,mul(n,e*3+.0012f*FIT));V L=jit(SUNd,SUNr);float nl=dot(n,L);V out;int mm;float vis=0;if(nl>0)vis=march(q,L,OB->br*2,&mm,dep?70:130)<0?1:0;
  V dif=mul(SUNc,mx(0,nl)*vis);V w=jit(n,.999f);V in;if(dep<1)in=rad(q,w,dep+1,0);else{int z;in=march(q,w,OB->br*.7f,&z,26)<0?env(w):v3(.10f,.09f,.08f);}
  if(!dep){gA=k.c;gN=n;gT=t+t0;gD=add(mul(had(k.c,dif),1-k.me),mul(k.c,k.em*1.6f));}dif=add(dif,in);out=mul(had(k.c,dif),1-k.me);float nv=cl(-dot(n,d)),F=powf(1-nv,5);
  if(k.me>0||k.co>0){V r=sub(d,mul(n,2*dot(d,n)));r=jit(r,k.me>0?k.ro*.55f:k.ro*.22f);if(dot(r,n)<.02f)r=nrm(add(r,mul(n,.05f-dot(r,n)+.02f)));V s;if(dep<1)s=rad(q,r,dep+1,0);else{int z;s=march(q,r,OB->br*.7f,&z,26)<0?env(r):mul(k.c,.35f);}float h=powf(cl(dot(nrm(sub(L,d)),n)),2/(sq(k.ro)*sq(k.ro)+.0008f)*.12f);V sp=mul(SUNc,h*vis*.55f);
    if(k.me>0){V f=mixv(k.c,v3(1,1,1),F*.7f);out=add(out,mul(had(f,add(s,sp)),k.me*(DAY?1:1.35f)));}if(k.co>0){float f=(.045f+.95f*F)*k.co;out=add(mul(out,1-f),mul(add(s,sp),f));}}
  if(k.em>0)out=add(out,mul(k.c,k.em*1.6f));return out;}
static float tone(float x){x=mx(0,x);return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
static float EXPO=.50f,ZM=1,OX=0,OY=0;
static void render(const OBJ*o,int W,int H,int N,const char*out,float yadd){OB=o;map=o->map;mat=o->mat;DAY=o->day;if(o->init)o->init();float yaw=o->yaw*PI/180+yadd*PI/180,pit=o->pit*PI/180;
  SUNd=nrm(v3(-.62f,.80f,.70f));SUNc=mul(v3(1,.93f,.82f),DAY?2.9f:1.25f);SUNr=DAY?.03f:.13f;float dist=o->rad*7.5f,fov=.1335f*ZM;TM=o->rad*8;FIT=mx(.25f,o->rad*(DAY?.2f:.33f));V ct=v3(o->cx,o->cy,o->cz);
  V f=v3(-sinf(yaw)*cosf(pit),-sinf(pit),-cosf(yaw)*cosf(pit)),rt=nrm(crs(f,v3(0,1,0))),up=crs(rt,f),e=sub(ct,mul(f,dist));{V s=SUNd;SUNd=nrm(add(add(mul(rt,s.x),v3(0,s.y,0)),mul(nrm(v3(-f.x,0,-f.z)),s.z)));}
  /* 색 = 직접광(그대로) + 반사율 x 간접광(주변 비슷한 면끼리 섞어 잡음 제거) */
  float*im=calloc((size_t)W*H*14,4);
  #pragma omp parallel for schedule(dynamic,2)
  for(int y=0;y<H;y++){sd=(y*7919+13)|1;for(int i=0;i<20;i++)rn();for(int x=0;x<W;x++){float*q=im+((size_t)y*W+x)*14;int hit=0;for(int s=0;s<N;s++){float jx=((s*.7548777f)-floorf(s*.7548777f)+rn()/N),jy=((s*.5698403f)-floorf(s*.5698403f)+rn()/N);jx-=floorf(jx);jy-=floorf(jy);float px=(((x+jx)/W*2-1)*W/H+OX)*fov,py=(1-(y+jy)/H*2+OY)*fov;V d=nrm(add(f,add(mul(rt,px),mul(up,py))));float a;V r=rad(e,d,0,&a);if(a>0){hit++;V S=sub(r,gD);q[0]+=mn(gD.x,4);q[1]+=mn(gD.y,4);q[2]+=mn(gD.z,4);q[3]+=mn(mx(S.x,0),2);q[4]+=mn(mx(S.y,0),2);q[5]+=mn(mx(S.z,0),2);q[6]+=gA.x;q[7]+=gA.y;q[8]+=gA.z;q[9]+=gN.x;q[10]+=gN.y;q[11]+=gN.z;q[12]+=gT;}else if(s==3&&!hit)break;}if(hit)for(int i=0;i<13;i++)q[i]/=hit;q[13]=hit/(float)N;if(hit)for(int i=0;i<3;i++)q[3+i]/=q[6+i]+.04f;}}
  float*S0=malloc((size_t)W*H*12),*S1=malloc((size_t)W*H*12);for(int i=0;i<W*H;i++)for(int c=0;c<3;c++)S0[i*3+c]=im[(size_t)i*14+3+c];
  int PS=N>=30?1:N>=14?2:3;for(int ps=0;ps<PS;ps++){int st=1<<ps;
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float*q=im+((size_t)y*W+x)*14,*o1=S1+(y*W+x)*3;if(q[13]<=0){o1[0]=o1[1]=o1[2]=0;continue;}float w=0,c[3]={0,0,0};for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++){int X=x+i*st,Y=y+j*st;if(X<0||Y<0||X>=W||Y>=H)continue;float*z=im+((size_t)Y*W+X)*14;if(z[13]<=0)continue;float nd=q[9]*z[9]+q[10]*z[10]+q[11]*z[11];if(nd<.75f)continue;float dz=fabsf(q[12]-z[12])/(OB->rad*.03f*st);float ww=expf(-dz*dz)*powf(cl(nd),24)*(1.f/(1+.35f*(i*i+j*j)));float*k=S0+(Y*W+X)*3;w+=ww;for(int t=0;t<3;t++)c[t]+=ww*k[t];}if(w<=0){o1[0]=S0[(y*W+x)*3];o1[1]=S0[(y*W+x)*3+1];o1[2]=S0[(y*W+x)*3+2];}else for(int t=0;t<3;t++)o1[t]=c[t]/w;}
  float*tm=S0;S0=S1;S1=tm;}
  FILE*o_=fopen(out,"wb");fprintf(o_,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",W,H);for(int i=0;i<W*H;i++){float*z=im+(size_t)i*14;V q=mul(v3(z[0]+S0[i*3]*(z[6]+.04f),z[1]+S0[i*3+1]*(z[7]+.04f),z[2]+S0[i*3+2]*(z[8]+.04f)),DAY?.60f:EXPO);unsigned char b[4]={255*powf(tone(q.x),.4545f)+.5f,255*powf(tone(q.y),.4545f)+.5f,255*powf(tone(q.z),.4545f)+.5f,255*z[13]+.5f};fwrite(b,1,4,o_);}fclose(o_);free(im);free(S0);free(S1);}
