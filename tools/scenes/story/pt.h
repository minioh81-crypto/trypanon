/* 작은 빛 추적기(경로 추적): 둥근 상자·원뿔대·막대·공·볼록 덩어리 + 무늬. 이야기 장면·발견 뉴스·세계 투어 배경용 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef struct{float x,y,z;}V;
static inline V v(float x,float y,float z){V a={x,y,z};return a;}
static inline V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float k){return v(a.x*k,a.y*k,a.z*k);}
static inline V had(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V nrm(V a){float l=len(a);return l>0?mul(a,1/l):a;}
static inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline V mixv(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
static inline float sst(float a,float b,float x){x=clampf((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static V hex(unsigned h){float c[3]={(h>>16&255)/255.f,(h>>8&255)/255.f,(h&255)/255.f};for(int i=0;i<3;i++)c[i]=c[i]<=.04045f?c[i]/12.92f:powf((c[i]+.055f)/1.055f,2.4f);return v(c[0],c[1],c[2]);}
/* 난수·노이즈 */
typedef struct{uint32_t s;}RN;
static inline float rn(RN*r){r->s^=r->s<<13;r->s^=r->s>>17;r->s^=r->s<<5;return (r->s>>8)*(1.f/16777216.f);}
static inline float h3(int x,int y,int z){uint32_t n=x*374761393u+y*668265263u+z*2147483647u;n=(n^(n>>13))*1274126177u;return ((n^(n>>16))&0xffffff)/16777216.f;}
static float ns(V p){int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);float a=p.x-x,b=p.y-y,c=p.z-z;a=a*a*(3-2*a);b=b*b*(3-2*b);c=c*c*(3-2*c);
 #define H(i,j,k) h3(x+i,y+j,z+k)
 return mixf(mixf(mixf(H(0,0,0),H(1,0,0),a),mixf(H(0,1,0),H(1,1,0),a),b),mixf(mixf(H(0,0,1),H(1,0,1),a),mixf(H(0,1,1),H(1,1,1),a),b),c);}
static float fbm(V p,int o){float s=0,a=.5f;for(int i=0;i<o;i++){s+=a*ns(p);p=add(mul(p,2.03f),v(7.1f,3.3f,5.7f));a*=.5f;}return s;}
/* 재질 */
typedef struct{V c;float ro,f0;int metal;V e;int tex;V c2;float ts;}Mat;
static Mat MT[256];static int nM=0;
static int mat(unsigned c,float ro,float f0){Mat m={hex(c),ro,f0,0,{0,0,0},0,{0,0,0},1};MT[nM]=m;return nM++;}
static int metal(unsigned c,float ro){int m=mat(c,ro,1);MT[m].metal=1;return m;}
static int emit(unsigned c,float k){int m=mat(0,1,0);MT[m].e=mul(hex(c),k);return m;}
static int texd(int m,int t,unsigned c2,float s){MT[m].tex=t;MT[m].c2=hex(c2);MT[m].ts=s;return m;}
/* 도형 */
enum{BOX,CON,SPH,PLY,ERT};
typedef struct{int t,m;V c,ax,ay,az;float a,b,d,r;int np;V pn[10];float pd[10];V lo,hi;}Pr;
static Pr *PR;static int nP=0;
static V RX={1,0,0},RY={0,1,0},RZ={0,0,1};/* 지금 회전 */
static void rot(float ax,float ay,float az){float cx=cosf(ax),sx=sinf(ax),cy=cosf(ay),sy=sinf(ay),cz=cosf(az),sz=sinf(az);
 /* Ry*Rx*Rz */V e[3]={{cz,sz,0},{-sz,cz,0},{0,0,1}};V*o[3]={&RX,&RY,&RZ};for(int i=0;i<3;i++){V q=e[i];q=v(q.x,q.y*cx-q.z*sx,q.y*sx+q.z*cx);q=v(q.x*cy+q.z*sy,q.y,-q.x*sy+q.z*cy);*o[i]=q;}}
static void rot0(void){rot(0,0,0);}
static Pr*np(int t,int m,V c){if(!PR)PR=calloc(20000,sizeof(Pr));Pr*p=&PR[nP++];p->t=t;p->m=m;p->c=c;p->ax=RX;p->ay=RY;p->az=RZ;return p;}
static void bb(Pr*p,float a,float b,float d){V e=v(fabsf(p->ax.x)*a+fabsf(p->ay.x)*b+fabsf(p->az.x)*d,fabsf(p->ax.y)*a+fabsf(p->ay.y)*b+fabsf(p->az.y)*d,fabsf(p->ax.z)*a+fabsf(p->ay.z)*b+fabsf(p->az.z)*d);p->lo=sub(p->c,e);p->hi=add(p->c,e);}
/* 둥근 상자: 가운데, 반 크기, 모서리 */
static Pr*B(float x,float y,float z,float a,float b,float d,float r,int m){float k=fminf(a,fminf(b,d));if(r>k*.98f)r=k*.98f;Pr*p=np(BOX,m,v(x,y,z));p->a=a;p->b=b;p->d=d;p->r=r;bb(p,a,b,d);return p;}
/* 세로 원뿔대: 바닥 y0, 높이 h, 아래·위 반지름 */
static Pr*C(float x,float y0,float z,float h,float r0,float r1,int m){Pr*p=np(CON,m,add(v(x,y0,z),mul(RY,h/2)));p->a=r0;p->b=h/2;p->d=r1;float R=fmaxf(r0,r1);bb(p,R,h/2,R);return p;}
/* 두 점 잇는 막대 */
static Pr*L(V A,V Bv,float r,int m){V d=sub(Bv,A);float h=len(d);V sx=RX,sy=RY,sz=RZ;RY=nrm(d);V u=fabsf(RY.y)<.9f?v(0,1,0):v(1,0,0);RX=nrm(cross(u,RY));RZ=cross(RX,RY);Pr*p=np(CON,m,mul(add(A,Bv),.5f));p->a=p->d=r;p->b=h/2;bb(p,r,h/2,r);RX=sx;RY=sy;RZ=sz;return p;}
static Pr*S(float x,float y,float z,float r,int m){Pr*p=np(SPH,m,v(x,y,z));p->r=r;p->lo=sub(p->c,v(r,r,r));p->hi=add(p->c,v(r,r,r));return p;}
/* 위가 좁은 덩어리(금괴·지붕·받침): 아래 반크기 a,d · 위 반크기 a1,d1 · 높이 h */
static Pr*G(float x,float y0,float z,float a,float d,float a1,float d1,float h,int m){Pr*p=np(PLY,m,v(x,y0,z));p->c=add(v(x,y0,z),mul(RY,h/2));float H=h/2;int n=0;
 #define PL(nx,ny,nz,px,py,pz) {V q=nrm(v(nx,ny,nz));p->pn[n]=q;p->pd[n++]=dot(q,v(px,py,pz));}
 PL(0,1,0,0,H,0)PL(0,-1,0,0,-H,0)PL(h,(a-a1),0,a,-H,0)PL(-h,(a-a1),0,-a,-H,0)PL(0,(d-d1),h,0,-H,d)PL(0,(d-d1),-h,0,-H,-d)p->np=n;bb(p,fmaxf(a,a1),H,fmaxf(d,d1));return p;}
/* 지구 단면: 앞쪽 부채꼴(±a)을 잘라 낸 공 + 안쪽 핵은 통째로 */
static Pr*ERTH(float x,float y,float z,float R,float core,float a,int m){Pr*p=np(ERT,m,v(x,y,z));p->r=R;p->b=core;p->a=a;p->lo=sub(p->c,v(R,R,R));p->hi=add(p->c,v(R,R,R));return p;}
/* 돌림판 모양(항아리·산): n개 점(높이, 반지름)을 부드럽게 이어 얇게 쌓음 */
static void lathe(float x,float y,float z,const float(*q)[2],int n,int seg,int m){for(int i=0;i<n-1;i++)for(int k=0;k<seg;k++){float r[2],h[2];for(int e=0;e<2;e++){float t=(k+e)/(float)seg;int a=i>0?i-1:0,d=i+2<n?i+2:n-1;for(int c=0;c<2;c++){float p0=q[a][c],p1=q[i][c],p2=q[i+1][c],p3=q[d][c];float w=.5f*(2*p1+(p2-p0)*t+(2*p0-5*p1+4*p2-p3)*t*t+(3*p1-p0-3*p2+p3)*t*t*t);if(c)r[e]=fmaxf(w,.001f);else h[e]=w;}}if(h[1]-h[0]<1e-4f)continue;C(x,y+h[0],z,h[1]-h[0],r[0],r[1],m);}}
typedef struct{float t;V n,lp;int p;}Hit;
static inline V loc(const Pr*p,V a){return v(dot(a,p->ax),dot(a,p->ay),dot(a,p->az));}
static inline V wld(const Pr*p,V a){return add(add(mul(p->ax,a.x),mul(p->ay,a.y)),mul(p->az,a.z));}
static int isect(const Pr*p,V ro,V rd,float tm,Hit*h){V o=loc(p,sub(ro,p->c)),d=loc(p,rd);const float eps=1e-4f;
 if(p->t==SPH){V oc=sub(ro,p->c);float b=dot(oc,rd),c=dot(oc,oc)-p->r*p->r,q=b*b-c;if(q<0)return 0;q=sqrtf(q);float t=-b-q;if(t<eps)t=-b+q;if(t<eps||t>=tm)return 0;h->t=t;h->n=mul(add(oc,mul(rd,t)),1/p->r);h->lp=loc(p,add(oc,mul(rd,t)));return 1;}
 if(p->t==ERT){float best=tm;V bn={0,0,0};int ok=0;float cs=cosf(p->a),sn=sinf(p->a);
  #define CUT(q) ((q).z>0?((q).z*sn>fabsf((q).x)*cs):0)
  for(int k=0;k<2;k++){float R=k?p->b:p->r,b=dot(o,d),c=dot(o,o)-R*R,D=b*b-c;if(D<0)continue;D=sqrtf(D);for(int s=-1;s<=1;s+=2){float t=-b+s*D;if(t>eps&&t<best){V q=add(o,mul(d,t));if(k||!CUT(q)){best=t;bn=mul(q,1/R);ok=1;}}}}
  for(int s=-1;s<=1;s+=2){/* 자른 면: x=s*z*tan(a) */V n=v(-s*cs,0,sn);float dn=dot(n,d);if(fabsf(dn)<1e-7f)continue;float t=-dot(n,o)/dn;if(t>eps&&t<best){V q=add(o,mul(d,t));if(q.x*s>=0&&q.z>=0&&dot(q,q)<p->r*p->r){best=t;bn=n;ok=1;}}}
  if(!ok)return 0;h->t=best;h->n=wld(p,bn);h->lp=add(o,mul(d,best));return 1;}
 if(p->t==PLY){float a=-1e9,b=1e9;int ia=-1,ib=-1;for(int i=0;i<p->np;i++){float dn=dot(p->pn[i],d),k=p->pd[i]-dot(p->pn[i],o);if(fabsf(dn)<1e-7f){if(k<0)return 0;continue;}float t=k/dn;if(dn<0){if(t>a){a=t;ia=i;}}else if(t<b){b=t;ib=i;}}
  if(a>b)return 0;float t=a;int i=ia;if(t<eps){t=b;i=ib;}if(t<eps||t>=tm||i<0)return 0;h->t=t;h->n=wld(p,p->pn[i]);h->lp=add(o,mul(d,t));return 1;}
 if(p->t==CON){/* 원뿔대 */float H=p->b,ra=p->a,rb=p->d,best=tm;V bn={0,0,0};int ok=0;
  if(fabsf(d.y)>1e-7f)for(int s=-1;s<=1;s+=2){float t=(s*H-o.y)/d.y,R=s<0?ra:rb;if(t>eps&&t<best){float x=o.x+d.x*t,z=o.z+d.z*t;if(x*x+z*z<=R*R){best=t;bn=v(0,s,0);ok=1;}}}
  float k=(rb-ra)/(2*H),r0=(ra+rb)/2,A=d.x*d.x+d.z*d.z-k*k*d.y*d.y,Bq=o.x*d.x+o.z*d.z-k*d.y*(r0+k*o.y),Cq=o.x*o.x+o.z*o.z-(r0+k*o.y)*(r0+k*o.y),D=Bq*Bq-A*Cq;
  if(D>=0&&fabsf(A)>1e-9f){D=sqrtf(D);for(int s=-1;s<=1;s+=2){float t=(-Bq+s*D)/A;if(t>eps&&t<best){float y=o.y+d.y*t;if(fabsf(y)<=H&&r0+k*y>=0){V q=v(o.x+d.x*t,0,o.z+d.z*t);q=nrm(q);best=t;bn=nrm(v(q.x,-k,q.z));ok=1;}}}}
  if(!ok)return 0;h->t=best;h->n=wld(p,bn);h->lp=add(o,mul(d,best));return 1;}
 /* 둥근 상자 */{V m=v(1/(fabsf(d.x)<1e-9f?1e-9f:d.x),1/(fabsf(d.y)<1e-9f?1e-9f:d.y),1/(fabsf(d.z)<1e-9f?1e-9f:d.z)),n=had(m,o),k=had(v(fabsf(m.x),fabsf(m.y),fabsf(m.z)),v(p->a,p->b,p->d));V t1=v(-n.x-k.x,-n.y-k.y,-n.z-k.z),t2=v(-n.x+k.x,-n.y+k.y,-n.z+k.z);
  float tN=fmaxf(t1.x,fmaxf(t1.y,t1.z)),tF=fminf(t2.x,fminf(t2.y,t2.z));if(tN>tF||tF<eps||tN>=tm)return 0;
  float t=tN;if(p->r>1e-4f&&t<eps){V q=o;V e=v(fmaxf(fabsf(q.x)-p->a+p->r,0),fmaxf(fabsf(q.y)-p->b+p->r,0),fmaxf(fabsf(q.z)-p->d+p->r,0));if(len(e)>p->r)t=eps*1.01f;}
  if(t<eps){t=tF;if(t>=tm)return 0;V q=add(o,mul(d,t));V nn=t2.x<=t2.y&&t2.x<=t2.z?v(d.x>0?1:-1,0,0):t2.y<=t2.z?v(0,d.y>0?1:-1,0):v(0,0,d.z>0?1:-1);h->t=t;h->n=wld(p,nn);h->lp=q;return 1;}
  if(p->r<=1e-4f){V q=add(o,mul(d,t));V nn=t1.x>=t1.y&&t1.x>=t1.z?v(d.x>0?-1:1,0,0):t1.y>=t1.z?v(0,d.y>0?-1:1,0):v(0,0,d.z>0?-1:1);h->t=t;h->n=wld(p,nn);h->lp=q;return 1;}
  /* 모서리는 거리장으로 걸어 들어감 */float r=p->r;V in=v(p->a-r,p->b-r,p->d-r);for(int i=0;i<48;i++){V q=add(o,mul(d,t));V e=v(fmaxf(fabsf(q.x)-in.x,0),fmaxf(fabsf(q.y)-in.y,0),fmaxf(fabsf(q.z)-in.z,0));float l=len(e),ds=l-r;if(ds<2e-4f){if(t<eps||t>=tm)return 0;V nn;if(l>1e-6f)nn=v(copysignf(e.x/l,q.x),copysignf(e.y/l,q.y),copysignf(e.z/l,q.z));else nn=v(0,1,0);h->t=t;h->n=wld(p,nn);h->lp=q;return 1;}t+=ds;if(t>tF)return 0;}return 0;}}
/* BVH */
typedef struct{V lo,hi;int l,r,s,n;}Nd;static Nd*ND;static int nN=0,*IX;
static int bld(int s,int n){int id=nN++;Nd*q=&ND[id];q->lo=v(1e9,1e9,1e9);q->hi=v(-1e9,-1e9,-1e9);V cl=q->lo,ch=q->hi;for(int i=s;i<s+n;i++){Pr*p=&PR[IX[i]];q->lo=v(fminf(q->lo.x,p->lo.x),fminf(q->lo.y,p->lo.y),fminf(q->lo.z,p->lo.z));q->hi=v(fmaxf(q->hi.x,p->hi.x),fmaxf(q->hi.y,p->hi.y),fmaxf(q->hi.z,p->hi.z));V c=mul(add(p->lo,p->hi),.5f);cl=v(fminf(cl.x,c.x),fminf(cl.y,c.y),fminf(cl.z,c.z));ch=v(fmaxf(ch.x,c.x),fmaxf(ch.y,c.y),fmaxf(ch.z,c.z));}
 q->s=s;q->n=n;q->l=q->r=-1;if(n<=3)return id;V e=sub(ch,cl);int ax=e.x>e.y&&e.x>e.z?0:e.y>e.z?1:2;
 #define CC(i) (ax==0?PR[i].lo.x+PR[i].hi.x:ax==1?PR[i].lo.y+PR[i].hi.y:PR[i].lo.z+PR[i].hi.z)
 float md=ax==0?cl.x+ch.x:ax==1?cl.y+ch.y:cl.z+ch.z;int i=s,j=s+n-1;while(i<=j){if(CC(IX[i])<md)i++;else{int t=IX[i];IX[i]=IX[j];IX[j]=t;j--;}}int k=i-s;if(k==0||k==n)k=n/2;int l=bld(s,k),r=bld(s+k,n-k);ND[id].l=l;ND[id].r=r;return id;}
static void build(void){IX=malloc(nP*sizeof(int));for(int i=0;i<nP;i++)IX[i]=i;ND=malloc(sizeof(Nd)*(2*nP+2));bld(0,nP);}
static inline int bx(const Nd*n,V o,V id,float tm){float a=(n->lo.x-o.x)*id.x,b=(n->hi.x-o.x)*id.x,t0=fminf(a,b),t1=fmaxf(a,b);a=(n->lo.y-o.y)*id.y;b=(n->hi.y-o.y)*id.y;t0=fmaxf(t0,fminf(a,b));t1=fminf(t1,fmaxf(a,b));a=(n->lo.z-o.z)*id.z;b=(n->hi.z-o.z)*id.z;t0=fmaxf(t0,fminf(a,b));t1=fminf(t1,fmaxf(a,b));return t1>=fmaxf(t0,0)&&t0<tm;}
static int trace(V o,V d,float tm,Hit*h,int any){int st[64],sp=0,ok=0;st[sp++]=0;V id=v(1/(d.x==0?1e-9f:d.x),1/(d.y==0?1e-9f:d.y),1/(d.z==0?1e-9f:d.z));h->t=tm;while(sp){Nd*n=&ND[st[--sp]];if(!bx(n,o,id,h->t))continue;if(n->l<0){for(int i=n->s;i<n->s+n->n;i++){Hit q;if(isect(&PR[IX[i]],o,d,h->t,&q)){if(any){if(MT[PR[IX[i]].m].e.x+MT[PR[IX[i]].m].e.y>0)continue;return 1;}*h=q;h->p=IX[i];ok=1;}}}else{st[sp++]=n->l;st[sp++]=n->r;}}return any?0:ok;}
/* 불빛: 공 모양(방향이 있으면 스포트) */
typedef struct{V p,c;float r;V dir;float cs;}Lt;static Lt LT[32];static int nL=0;
static void lamp(float x,float y,float z,float r,unsigned c,float k){Lt l={v(x,y,z),mul(hex(c),k),r,{0,0,0},-2};LT[nL++]=l;}
static void spot(float x,float y,float z,float r,unsigned c,float k,V to,float cs){lamp(x,y,z,r,c,k);LT[nL-1].dir=nrm(sub(to,v(x,y,z)));LT[nL-1].cs=cs;}
/* 해 + 하늘 */
static V SUN={0,1,0},SUNC={0,0,0};static float SUNR=.02f;static V(*SKY)(V d)=0;
static float HZ=0;static V HZC={1,1,1};/* 먼 곳 안개 */
static float FOG=0;static V FOGC={1,1,1};/* 빛줄기 먼지 */
static V EYE={0,1.45f,6.5f};static float EXPO=1;
