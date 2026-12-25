/* v672 드릴 타이밍 지층 그림: 다섯 지층(흙·암석·화강암·맨틀·핵) + 쉼터 동굴을 높이 지도로 만들어 빛·그림자·빛나는 금을 계산해 그림
   사용: python3 bake.py  → assets/item/dt.webp (한 장: 800x(5*440+360))  좌표 1 = 1px, 게임 1칸 = 2.667px */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define W 800
#define LIP 40
#define TH 440
#define CH 360
typedef struct{float x,y,z;}V;
static V v3(float a,float b,float c){V r={a,b,c};return r;}static V add(V a,V b){return v3(a.x+b.x,a.y+b.y,a.z+b.z);}static V mul(V a,float k){return v3(a.x*k,a.y*k,a.z*k);}static V had(V a,V b){return v3(a.x*b.x,a.y*b.y,a.z*b.z);}
static V mix(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}static V nrm(V a){return mul(a,1/sqrtf(dot(a,a)+1e-12f));}
static float cl(float x){return x<0?0:x>1?1:x;}static float mn(float a,float b){return a<b?a:b;}static float mx(float a,float b){return a>b?a:b;}static float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static float lin(int c){return powf(c/255.f,2.2f);}static V rgb(int h){return v3(lin(h>>16),lin((h>>8)&255),lin(h&255));}
static unsigned hs(int x,int y,int s){unsigned h=x*374761393u+y*668265263u+s*2246822519u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}static float hf(int x,int y,int s){return (hs(x,y,s)&0xffffff)/16777216.f;}
static float ns(float x,float y,int s){int i=floorf(x),j=floorf(y);float u=x-i,v=y-j;u=u*u*(3-2*u);v=v*v*(3-2*v);return ((hf(i,j,s)*(1-u)+hf(i+1,j,s)*u)*(1-v)+(hf(i,j+1,s)*(1-u)+hf(i+1,j+1,s)*u)*v)*2-1;}
static float fbm(float x,float y,int o,int s){float a=.5f,r=0;for(int i=0;i<o;i++){r+=a*ns(x,y,s+i*7);x=x*2.03f+3.1f;y=y*2.03f+1.7f;a*=.5f;}return r;}
typedef struct{float d,e;int ix,iy;float cx,cy;}C;/* 보로노이: d 가운데까지, e 경계까지 */
static C cel(float x,float y,float sz,int s,float asp){float X=x/sz,Y=y/sz*asp;int i0=floorf(X),j0=floorf(Y);C c={9,9,0,0,0,0};float bx=0,by=0;for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){float px=i0+i+.12f+.76f*hf(i0+i,j0+j,s),py=j0+j+.12f+.76f*hf(i0+i,j0+j,s+1),d=(px-X)*(px-X)+(py-Y)*(py-Y);if(d<c.d){c.d=d;c.ix=i0+i;c.iy=j0+j;bx=px;by=py;}}
  c.cx=bx*sz;c.cy=by*sz/asp;for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++){int a=c.ix+i,b=c.iy+j;if(!i&&!j)continue;float px=a+.12f+.76f*hf(a,b,s),py=b+.12f+.76f*hf(a,b,s+1),nx=px-bx,ny=py-by,l=sqrtf(nx*nx+ny*ny);if(l<1e-4f)continue;float q=(((px+bx)*.5f-X)*nx+((py+by)*.5f-Y)*ny)/l;c.e=mn(c.e,q);}c.d=sqrtf(c.d);return c;}
typedef struct{float h;V c;V em;float gl,sp;}M;/* 높이·색·스스로 내는 빛·광택 */
static float seg(float x,float y,float ax,float ay,float bx,float by,float*t){float dx=bx-ax,dy=by-ay,q=cl(((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy));*t=q;x-=ax+dx*q;y-=ay+dy*q;return sqrtf(x*x+y*y);}
/* 결정: 뿌리(cx,cy)에서 뻗는 육각 기둥 묶음 */
static int crystal(float x,float y,float cx,float cy,float s,int sd,float dir,M*m,V a,V b,float em){int hit=0;if(fabsf(x-cx)>s*1.6f||fabsf(y-cy)>s*1.6f)return 0;for(int k=0;k<7;k++){float an=dir+(k-3)*.36f+(hf(k,1,sd)-.5f)*.25f,L=s*(.55f+.75f*hf(k,2,sd))*(1-fabsf(k-3)*.09f),w=s*(.11f+.07f*hf(k,3,sd)),c=cosf(an),n=sinf(an),u=(x-cx)*c+(y-cy)*n,v=-(x-cx)*n+(y-cy)*c;if(u<-s*.08f||u>L)continue;float ww=w*mn(1,(L-u)/(w*1.7f));if(fabsf(v)>ww)continue;float q=v/w,h=(q<-.35f?(1+q)/.65f*.72f:q<.35f?.72f+.28f*(1-fabsf(q)/.35f)*.5f:(1-q)/.65f*.72f)*w*1.15f+s*.10f+k%3*s*.05f;if(h>m->h-0){float t=cl(u/L);m->h=mx(m->h,h+4);m->c=mul(mix(a,b,t),q<-.35f?1.25f:q<.35f?1.0f:.62f);m->em=mul(mix(a,b,t),em*(.25f+.75f*t));m->gl=70;m->sp=1.1f;hit=1;}}return hit;}
static M mat(int k,float x,float y){M m;m.em=v3(0,0,0);m.gl=12;m.sp=.06f;float n=fbm(x*.012f,y*.012f,5,3+k*11),f=fbm(x*.09f,y*.09f,4,9+k*5);
  if(k==0){/* 흙: 덩어리진 흙 + 자갈 + 뿌리 + 암모나이트 */
    m.h=n*22+f*9+fbm(x*.03f,y*.03f,3,5)*10;m.c=mix(rgb(0x7a5432),rgb(0xa57a4c),cl(.5f+n*1.1f+f*.5f));m.c=mul(m.c,1+.25f*ns(x*.5f,y*.5f,8));{float b=ss(.15f,.4f,fbm(x*.004f,y*.02f,3,77));m.c=mix(m.c,rgb(0x5a3c26),b*.6f);}
    C c=cel(x+f*6,y,58,21,1.25f);float r=.20f+.20f*hf(c.ix,c.iy,5);if(hf(c.ix,c.iy,6)>.38f&&c.d<r){float q=c.d/r,h=sqrtf(1-q*q)*r*58*.75f+6;int cs[5]={0xb8a890,0x8d8478,0xcdbb9c,0x9c7a5a,0x75706c};if(h>m.h){m.h=h;m.c=mul(rgb(cs[hs(c.ix,c.iy,7)%5]),.9f+.25f*f+.12f*ns(x*.25f,y*.25f,4));m.sp=.16f;m.gl=22;}}
    for(int i=0;i<9;i++){float px=30+i*92+40*hf(i,1,3),py=LIP-6;for(int j=0;j<7;j++){float qx=px+(hf(i,j,4)-.5f)*46,qy=py+20+24*hf(i,j,5),t,d=seg(x,y,px,py,qx,qy,&t),w=7.5f*(1-(j+t)/7.3f)+.8f;if(d<w){float h=sqrtf(1-d*d/(w*w))*w*1.5f+11;if(h>m.h){m.h=h;m.c=mix(rgb(0x5a3a20),rgb(0xa8794a),.4f+.4f*ns((x+y)*.2f,j*3+t*9,6));m.sp=.05f;}}if(j==2||j==4){float ex=qx+(hf(i,j,8)>.5f?34:-34),ey=qy+26;d=seg(x,y,qx,qy,ex,ey,&t);w=3.2f*(1-t)+.7f;if(d<w){float h=w*1.3f+10;if(h>m.h){m.h=h;m.c=rgb(0x7a5230);}}}px=qx;py=qy;}}
    for(int i=0;i<2;i++){float cx=i?690:112,cy=i?300:335,R=i?40:34,dx=x-cx,dy=y-cy,r2=sqrtf(dx*dx+dy*dy);if(r2<R){float a=atan2f(dy,dx)/6.2832f,lr=logf(mx(r2,1.5f)/R)/logf(.42f),q=lr+a;q-=floorf(q);float rib=.5f+.5f*sinf(a*6.2832f*22);float h=9+R*.42f*sqrtf(sinf(q*3.1416f)+.02f)*(.35f+.65f*r2/R)+rib*2.0f;m.h=mx(m.h,h);m.c=mul(mix(rgb(0xe2cda2),rgb(0xb08a58),1-sinf(q*3.1416f)),.8f+.25f*rib);m.sp=.2f;m.gl=25;}}
  }else if(k==1){/* 암석: 각진 바위 + 금빛 광맥 */
    float wx=x+fbm(x*.02f,y*.02f,3,4)*16,wy=y+fbm(x*.02f,y*.02f,3,14)*16;C c=cel(wx,wy,112,31,1.35f);float tx=hf(c.ix,c.iy,1)-.5f,ty=hf(c.ix,c.iy,2)-.5f,e=c.e*112;m.h=mn(e*1.05f,16+10*hf(c.ix,c.iy,3))+tx*(wx-c.cx)*.55f+ty*(wy-c.cy)*.5f+f*6+n*6;C c2=cel(wx,wy,44,33,1.2f);m.h+=mn(c2.e*44*.45f,3.2f)*(hf(c.ix,c.iy,8)>.45f);
    int cs[4]={0x8f959e,0x767c86,0xa39f98,0x686d78};m.c=mul(rgb(cs[hs(c.ix,c.iy,4)%4]),.92f+.30f*f+.14f*ns(x*.35f,y*.35f,5));m.c=mix(rgb(0x23242a),m.c,ss(0,5,e));m.sp=.16f;m.gl=18;
    float v=fabsf(fbm(x*.007f+4,y*.010f,4,50));if(v<.0075f&&e>4&&fbm(x*.006f+9,y*.006f,2,55)>.04f){m.c=mix(rgb(0xffc848),rgb(0xd8901c),cl(.5f+f*2));m.sp=1.0f;m.gl=40;m.h+=3+4*fabsf(ns(x*.2f,y*.2f,3));}
  }else if(k==2){/* 화강암: 점박이 + 자수정·수정 결정 */
    float wx=x+fbm(x*.015f,y*.015f,3,4)*20,wy=y+fbm(x*.015f,y*.015f,3,14)*20;C c=cel(wx,wy,150,41,1.5f);float e=c.e*150;m.h=mn(e*.9f,18)+(hf(c.ix,c.iy,1)-.5f)*(wx-c.cx)*.3f+(hf(c.ix,c.iy,2)-.5f)*(wy-c.cy)*.3f+n*10+f*4;C g=cel(x,y,5.2f,43,1);float q=hf(g.ix,g.iy,3);m.c=q<.40f?rgb(0xb98684):q<.60f?rgb(0xcdbab4):q<.86f?rgb(0x9c7072):rgb(0x4a3c40);m.c=mul(m.c,(.72f+.3f*hf(c.ix,c.iy,5))*(1+.2f*f));if(q>=.86f)m.h-=.5f;m.c=mix(rgb(0x2a1c22),m.c,ss(0,6,e));m.sp=.22f;m.gl=30;
    float P[6][4]={{104,176,92,-1.0f},{236,352,74,-1.9f},{575,346,78,-1.2f},{700,190,104,-2.2f},{742,380,52,-1.8f},{70,372,48,-.9f}};for(int i=0;i<6;i++){float d=hypotf(x-P[i][0],(y-P[i][1])*1.15f),R=P[i][2]*.72f;if(d<R){m.h=mn(m.h,-6+10*ss(R*.55f,R,d));m.c=mul(m.c,.35f+.65f*ss(R*.6f,R,d));}}
    for(int i=0;i<6;i++)crystal(x,y,P[i][0],P[i][1]+P[i][2]*.30f,P[i][2],60+i,P[i][3],&m,i&1?rgb(0x3f8fd8):rgb(0x7a35c8),i&1?rgb(0xd2f4ff):rgb(0xf0c8ff),.38f);
  }else if(k==3){/* 맨틀: 검붉은 현무암 판 사이로 용암 */
    float wx=x+fbm(x*.012f,y*.012f,4,4)*46,wy=y+fbm(x*.012f,y*.012f,4,14)*46;C c=cel(wx,wy,124,51,1.4f);float e=c.e*124,w=5+10*cl(.5f+1.6f*fbm(x*.008f,y*.008f,3,60));m.h=mn(mx(0,e-w)*1.1f,20)+n*8+f*7;C c2=cel(wx,wy,40,53,1.2f);m.h+=mn(c2.e*40*.5f,3.5f);m.c=mul(mix(rgb(0x4a2a24),rgb(0x7a4030),cl(.5f+n+f)),.8f+.4f*hf(c.ix,c.iy,2));m.sp=.14f;m.gl=16;
    if(e<w){float t=1-e/w,fl=.5f+.5f*fbm(x*.03f,y*.03f,3,70);m.h=-8;V a=mix(rgb(0xd83a08),rgb(0xffb030),cl(t*1.1f*(.6f+fl)));a=mix(a,rgb(0xfff0a0),ss(.72f,1.0f,t*(.62f+.6f*fl)));m.c=mul(a,.3f);m.em=mul(a,1.35f);m.sp=0;}else{float g=expf(-(e-w)/15);m.em=mul(rgb(0xff5a14),g*.36f);float cr=c2.e*40;if(cr<1.8f&&hf(c2.ix,c2.iy,5)>.6f)m.em=add(m.em,mul(rgb(0xff7a1c),.9f*(1-cr/1.8f)));}
  }else{/* 핵: 달아오른 철·니켈 결정판 */
    float wx=x+fbm(x*.010f,y*.010f,3,4)*40,wy=y+fbm(x*.010f,y*.010f,3,14)*40;C c=cel(wx,wy,138,61,1.3f);float e=c.e*138,an=hf(c.ix,c.iy,3)*3.1416f,u=(wx*cosf(an)+wy*sinf(an)),v=(-wx*sinf(an)+wy*cosf(an)),l1=fabsf(fmodf(u*.085f+99,1)-.5f)*2,l2=fabsf(fmodf(v*.055f+99,1)-.5f)*2;m.h=mn(e*1.0f,20)+4.2f*ss(.2f,.45f,l1)*ss(-.35f,.2f,ns(v*.012f,u*.004f,c.ix+80))+0*l2+n*7+(hf(c.ix,c.iy,1)-.5f)*(wx-c.cx)*.35f+(hf(c.ix,c.iy,2)-.5f)*(wy-c.cy)*.35f;m.c=mix(rgb(0x8a4a16),rgb(0xd89a3a),cl(.45f+n*.9f+f*.4f));m.c=mul(m.c,.85f+.3f*hf(c.ix,c.iy,7));m.sp=.75f;m.gl=34;
    float w=8;if(e<w){float t=1-e/w;m.h=-4;m.em=mul(mix(rgb(0xff8a10),rgb(0xffe890),cl(t*1.3f)),1.25f);m.c=v3(0,0,0);m.sp=0;}else m.em=add(mul(rgb(0xff8a14),expf(-(e-w)/16)*.42f),mul(rgb(0xff7a10),.05f));
  }
  return m;}
/* 위쪽 가장자리(다음 지층이 앞 지층을 울퉁불퉁 덮음) */
static float edge(int k,float x){return 16+11*fbm(x*.016f,k*7.3f,3,90+k)*2+5*ns(x*.06f,k*3.1f,95+k)+(k==1||k==2?6*(cel(x,k*50.f,46,97+k,1).d-.5f):0);}
static float tone(float x){x*=.92f;return cl(x*(2.51f*x+.03f)/(x*(2.43f*x+.59f)+.14f));}
static void tile(int k,unsigned char*out){int A=2,w=W*A,h=TH*A;M*m=malloc(sizeof(M)*w*h);
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){float X=(x+.5f)/A,Y=(y+.5f)/A;M q=mat(k,X,Y);float d=Y-edge(k,X);if(d<14&&k!=9)q.h-=(1-ss(0,14,d))*13;m[y*w+x]=q;}
  V L=nrm(v3(-.46f,-.62f,.64f));float*im=calloc(w*h*3,4);
  #pragma omp parallel for schedule(dynamic,8)
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){M*q=&m[y*w+x];int x0=x>0?x-1:x,x1=x<w-1?x+1:x,y0=y>0?y-1:y,y1=y<h-1?y+1:y;V n=nrm(v3(-(m[y*w+x1].h-m[y*w+x0].h)*A/(x1-x0),-(m[y1*w+x].h-m[y0*w+x].h)*A/(y1-y0),1.15f));
    float sh=1,ao=0;for(int i=1;i<=22;i++){float t=i*1.7f*A;int X=x+L.x*t,Y=y+L.y*t;if(X<0||Y<0||X>=w||Y>=h)break;float dh=m[Y*w+X].h-(q->h+i*1.7f*L.z*.95f+.4f);if(dh>0)sh=mn(sh,cl(1-dh/2.6f));}
    for(int a=0;a<8;a++){float mxa=0,ca=cosf(a*.785f+.3f),sa=sinf(a*.785f+.3f);for(int i=1;i<=5;i++){float t=i*i*1.0f+1;int X=x+ca*t*A,Y=y+sa*t*A;if(X<0||Y<0||X>=w||Y>=h)break;mxa=mx(mxa,(m[Y*w+X].h-q->h)/t);}ao+=mxa/sqrtf(1+mxa*mxa);}ao=cl(1-ao/8*1.15f);
    float l=mx(0,dot(n,L))*sh;V hv=nrm(v3(L.x,L.y,L.z+1));float sp=powf(cl(dot(n,hv)),q->gl)*q->sp*sh;V amb=k==3?v3(.42f,.26f,.24f):k==4?v3(.55f,.38f,.20f):v3(.34f,.36f,.44f);V lc=k==0?v3(2.1f,1.85f,1.5f):k==4?v3(2.0f,1.6f,1.0f):v3(1.95f,1.8f,1.65f);V c=had(q->c,add(mul(lc,l),mul(amb,ao*(.7f+.3f*n.z))));c=add(c,mul(lc,sp*.5f));c=add(c,q->em);float*o=im+(y*w+x)*3;o[0]=c.x;o[1]=c.y;o[2]=c.z;}
  #pragma omp parallel for
  for(int y=0;y<TH;y++)for(int x=0;x<W;x++){float c[3]={0},a=0;for(int j=0;j<A;j++)for(int i=0;i<A;i++){float*o=im+((y*A+j)*w+x*A+i)*3;for(int z=0;z<3;z++)c[z]+=o[z];float X=x+(i+.5f)/A,Y=y+(j+.5f)/A;a+=cl((Y-edge(k,X))*1.2f+.5f);}unsigned char*p=out+(y*W+x)*4;for(int z=0;z<3;z++)p[z]=255*powf(tone(c[z]/(A*A)),1/2.2f)+.5f;p[3]=255*a/(A*A)+.5f;}
  free(m);free(im);}
/* 쉼터 동굴: 바위 벽을 파낸 굴 안을 모닥불 빛으로 */
static float cave(float x,float y){float u=(x-400)/355,v=(y-205)/(y<205?150:120),r=1+.10f*fbm(x*.012f,y*.012f,4,5)+.05f*ns(x*.05f,y*.05f,6);return powf(powf(fabsf(u),2.6f)+powf(fabsf(v),2.6f),1/2.6f)/r;}
static void cav(unsigned char*out){int A=2,w=W*A,h=CH*A;float*H=malloc(4*w*h);V*c=malloc(sizeof(V)*w*h);float fl=268;
  #pragma omp parallel for
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){float X=(x+.5f)/A,Y=(y+.5f)/A,d=cave(X,Y),f=fbm(X*.05f,Y*.05f,4,3);C q=cel(X+f*8,Y,70,7,1.3f);float rk=mn(q.e*70*.8f,10)+f*8+0*q.cx;float in=ss(.80f,1.0f,d);H[y*w+x]=rk*(.4f+.6f*in)+(in-1)*80+18*expf(-powf((d-1.02f)/.06f,2));V a=mix(rgb(0x5a463c),rgb(0x86685a),cl(.5f+f+.4f*(hf(q.ix,q.iy,2)-.5f)));if(Y>fl+4*ns(X*.03f,1,2)&&d<1){a=mix(rgb(0x7a5a3e),rgb(0xa88058),cl(.5f+f));H[y*w+x]=-64+(Y-fl)*.8f+f*5;}c[y*w+x]=a;}
  V F=v3(560,250,20);
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<CH;y++)for(int x=0;x<W;x++){float s[3]={0},al=0;for(int j=0;j<A;j++)for(int i=0;i<A;i++){int X=x*A+i,Y=y*A+j,x0=X>0?X-1:X,x1=X<w-1?X+1:X,y0=Y>0?Y-1:Y,y1=Y<h-1?Y+1:Y;float px=X/(float)A,py=Y/(float)A,hh=H[Y*w+X],d=cave(px,py);V n=nrm(v3(-(H[Y*w+x1]-H[Y*w+x0])*A/(x1-x0),-(H[y1*w+X]-H[y0*w+X])*A/(y1-y0),1.1f));int fr=py>fl&&d<1;if(fr)n=nrm(v3(n.x*.5f,-.75f+n.y*.3f,.65f));
      V l=v3(F.x-px,F.y-py,F.z+38-hh);float q=sqrtf(dot(l,l));l=mul(l,1/q);float at=1/(1+q*q/22000);float sh=1;for(int k=1;k<14;k++){float t=k/14.f;int a=(px+(F.x-px)*t)*A,b=(py+(F.y-py)*t)*A;if(a<0||b<0||a>=w||b>=h)break;float dh=H[b*w+a]-(hh+(F.z+38-hh)*t+3);if(dh>0&&!fr)sh=mn(sh,cl(1-dh/12));}
      V col=mul(had(c[Y*w+X],v3(1,.56f,.24f)),(.16f+1.0f*mx(0,dot(n,l)))*at*3.4f*(.25f+.75f*sh));V L=nrm(v3(-.46f,-.62f,.64f));float in=ss(.84f,1.04f,d);col=add(col,mul(had(c[Y*w+X],v3(.75f,.8f,.95f)),(.10f+(.9f*mx(0,dot(n,L)))*in)));s[0]+=col.x;s[1]+=col.y;s[2]+=col.z;al+=1-ss(1.085f,1.095f,d);}
    unsigned char*p=out+(y*W+x)*4;for(int z=0;z<3;z++)p[z]=255*powf(tone(s[z]/(A*A)),1/2.2f)+.5f;p[3]=255*al/(A*A)+.5f;}
  free(H);free(c);}
int main(int c,char**v){int HH=TH*5+CH;unsigned char*o=calloc(W*HH,4);for(int k=0;k<5;k++)tile(k,o+W*TH*4*k);cav(o+W*TH*4*5);FILE*f=fopen(v[1],"wb");fwrite(o,4,W*HH,f);fclose(f);return 0;}
