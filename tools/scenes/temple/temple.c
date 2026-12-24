/* 옛 영웅 성전 그림(v664): ./temple wall|slab|gate|icon 폭 높이 표본 출력.pam
   wall = 위아래로 이어지는 성전 벽(기둥·영웅 석상·푸른 불), slab = 봉인석, gate = 10층마다 영웅의 문, icon = 지도 성전 */
#include "../obj/sdf.h"
#define D static
D R R0(void){R r={1e9f,0};return r;}
#define PER 3.0f
enum{S_WALL=1,S_REC,S_PIL,S_GOLD,S_STAT,S_FLAME,S_NICHE,S_BLUE,S_DARK};
D void i_t(void){mt(S_WALL,K_STONE,0x66707e,0x424a5c,1);mt(S_REC,K_ROCK,0x3c4454,0x262c3a,1);mt(S_PIL,K_STONE,0x9aa0a8,0x70788a,1);mt(S_GOLD,K_GOLD,0xffc850,0xd89020,1);mt(S_STAT,K_STONE,0xc8c4b8,0x98968e,1);mt(S_FLAME,K_EMIT,0x4ad0ff,0,2.2f);mt(S_NICHE,K_STONE,0x3a4460,0x283048,1);mt(S_BLUE,K_LACQ,0x2a9ad8,0x0c4a90,1);mt(S_DARK,K_ROCK,0x20242e,0x14161e,1);}
/* 갑옷 입은 이름 없는 옛 용사 석상(높이 약 1) */
D float hero(V p,int k){float ax=fabsf(p.x);V q=v3(ax,p.y,p.z);float d=cone(tr(p,0,.17f,0),.140f,.098f,.17f);d=smax(d,-(sph(tr(p,0,.02f,.25f),.12f)),.03f);
  {float a=atan2f(p.x,p.z);d+=.007f*sinf(a*14)*ss(.36f,.05f,p.y);}
  d=smin(d,ell(tr(p,0,.48f,0),.128f,.15f,.090f),.03f);d=mn(d,tor(tr(p,0,.35f,0),.108f,.018f));d=smin(d,ell(rz(tr(q,.158f,.575f,0),-.35f),.070f,.045f,.072f),.006f);d=mn(d,ell(rz(tr(q,.172f,.535f,0),-.25f),.058f,.032f,.064f));{float g=fabsf(fr(p.y*26)-.5f);if(p.y>.36f&&p.y<.55f&&p.z>0)d+=.006f*ss(.2f,.5f,g);}
  d=mn(d,cap2(q,v3(.165f,.55f,0),v3(.14f,.40f,.06f),.040f,.034f));d=mn(d,cap2(q,v3(.14f,.40f,.06f),v3(.02f,.37f,.135f),.034f,.028f));d=mn(d,sph(tr(q,.0f,.37f,.14f),.042f));
  d=smin(d,cyl(tr(p,0,.64f,0),.04f,.04f),.02f);d=mn(d,ell(tr(p,0,.73f,.005f),.062f,.075f,.068f));
  /* 투구 */{V h=tr(p,0,.755f,-.004f);float c=mx(ell(h,.080f,.085f,.086f),-h.y-.012f);d=mn(d,c);d=mn(d,tor(tr(h,0,-.012f,0),.084f,.012f));d=mn(d,cone(tr(h,0,.115f,0),.020f,.004f,.045f));if(k)d=mn(d,mx(torz(tr(h,0,.075f,.05f),.075f,.012f),-(h.y-.075f)));else d=mn(d,ell(tr(h,0,.09f,-.03f),.012f,.05f,.07f));
   d=mn(d,mx(ell(tr(h,0,-.05f,-.03f),.088f,.09f,.075f),h.z));}
  /* 앞에 짚은 칼 */d=mn(d,mx(bx2(p.x,p.z-.165f,.030f*cl((p.y+.01f)*7+.15f),.009f),fabsf(p.y-.17f)-.18f));d=mn(d,box(tr(p,0,.345f,.165f),.078f,.013f,.017f)-.004f);d=mn(d,cap(p,v3(0,.34f,.15f),v3(0,.45f,.15f),.013f));d=mn(d,sph(tr(p,0,.46f,.15f),.020f));
  return d*.75f;}
D R m_wall(V p){R r=R0();float yy=p.y-PER*floorf(p.y/PER+.5f);float ax=fabsf(p.x);int sd_=p.x>0;
  /* 벽돌 */{float rh=.25f,ry_=yy/rh;int j=(int)floorf(ry_);float fy=(ry_-j-.5f)*rh;float w=.21f+.10f*hf(((j%12)+12)%12,sd_,4);float X=p.x/w+.5f*(j&1);int i=(int)floorf(X);float fx=(X-i-.5f)*w;float dep=.045f*hf(i,((j%12)+12)%12,7);float b=box(v3(fx,fy,p.z+.10f-dep),w*.5f-.022f,rh*.5f-.022f,.10f)-.012f;un(&r,b*.8f,S_WALL);un(&r,p.z+.035f,S_DARK);}
  /* 가운데 갱 */{float o=.385f-ax;/* >0 안쪽 */r.d=mx(r.d,o*.9f);float bk=p.z+.55f-.05f*(fb(v3(p.x*5,p.y*5,0),3,9)-.5f);un(&r,mx(bk*.8f,-1),S_REC);{V c=v3(ax-.40f,0,p.z+.28f);un(&r,bx2(c.x,c.z,.03f,.33f)-.01f,S_WALL);}
   /* 갱 안쪽 층 띠 */{float k=yy/.5f;float f=(k-floorf(k)-.5f)*.5f;un(&r,box(v3(p.x,f,p.z+.53f),.36f,.018f,.05f)-.008f,S_REC);}}
  /* 기둥 */{V q=v3(ax-.475f,0,p.z-.03f);float a=atan2f(q.z,q.x),l=len2(q.x,q.z);un(&r,(l-.088f+.007f*fabsf(sinf(a*8)))*.8f,S_PIL);float k=yy/1.5f;float f=(k-floorf(k+.5f))*1.5f;un(&r,len2(l-.090f,fabsf(f)-.055f)-.016f,S_GOLD);un(&r,mx(l-.112f,fabsf(f)-.048f)*.9f-.004f,S_PIL);V g=v3(q.x,f,q.z-.112f);un(&r,ell(g,.034f,.034f,.018f),S_BLUE);un(&r,torz(g,.036f,.009f),S_GOLD);}
  /* 석상 칸: 왼쪽 +.70 / 오른쪽 -.80 (엇갈림) */{float yc=sd_?-.80f:.70f;float f=yy-yc;f=f-PER*floorf(f/PER+.5f);V q=v3(ax-.775f,f,p.z);float ar=q.y<.12f?bx2(q.x,q.y+.24f,.165f,.36f):mx(len2(q.x,q.y-.12f)-.165f,-9);float ins=ar;
    if(fabsf(f)<.95f){float carve=mx(ins,-(p.z+.31f));if(-carve>r.d&&p.z<.3f)r.d=-carve;if(ins<.05f)un(&r,mx(p.z+.29f,ins-.03f),S_NICHE);
     un(&r,box(v3(ins-.026f,0,p.z-.0f),.018f,1,.066f)-.008f,S_GOLD);un(&r,box(tr(q,0,-.645f,.05f),.215f,.036f,.13f)-.010f,S_PIL);un(&r,box(tr(q,0,-.70f,.03f),.17f,.022f,.10f)-.006f,S_GOLD);
     un(&r,rbox(tr(q,0,-.575f,-.06f),.140f,.030f,.13f,.01f),S_PIL);un(&r,box(tr(q,0,-.545f,.055f),.12f,.006f,.012f)-.004f,S_FLAME);un(&r,hero(mul(tr(q,0,-.545f,-.075f),1/.93f),sd_)*.93f,S_STAT);
     un(&r,ell(tr(q,0,.335f,.03f),.04f,.045f,.025f),S_BLUE);un(&r,torz(tr(q,0,.335f,.02f),.046f,.012f),S_GOLD);}
    /* 불 그릇 */float g=yy-(yc+1.5f);g=g-PER*floorf(g/PER+.5f);if(fabsf(g)<.7f){V b=v3(ax-.775f,g,p.z-.16f);float bowl=mx(ell(b,.115f,.085f,.115f),b.y-.012f);bowl=mx(bowl,-ell(tr(b,0,.02f,0),.095f,.07f,.095f));un(&r,bowl*.8f,S_GOLD);un(&r,tor(tr(b,0,.010f,0),.108f,.013f),S_GOLD);un(&r,cap2(b,v3(0,-.07f,0),v3(0,-.20f,-.14f),.022f,.03f),S_GOLD);un(&r,rbox(tr(b,0,-.21f,-.15f),.07f,.09f,.03f,.012f),S_PIL);
      float fl=smin(ell(tr(b,0,.045f,0),.070f,.06f,.06f),ell(rz(tr(b,.012f,.125f,0),.12f),.040f,.085f,.04f),.05f);fl=smin(fl,ell(rz(tr(b,-.030f,.10f,.01f),-.2f),.022f,.055f,.022f),.03f);un(&r,fl*.7f,S_FLAME);}}
  return r;}
D M c_t(int m,V p,V n){M r=base(m,p,n);if(m==S_FLAME){float h=n.z;r.c=mixv(rgb(0x1a7aff),rgb(0xc8fbff),ss(.35f,.95f,h));r.em=1.7f;}if(m==S_BLUE){r.em=.55f;}
  if(m==S_WALL||m==S_PIL||m==S_STAT||m==S_NICHE){/* 이끼·때 */float g=ss(.56f,.72f,fb(mul(p,3.1f),4,71));r.c=mixv(r.c,mul(rgb(0x3e6a52),.8f),g*.42f*ss(-.2f,.5f,n.y+.3f));}
  if(m==S_WALL){float c=vor(p.x*2.3f+3,p.y*2.3f,31,0);if(c<.02f)r.c=mul(r.c,.35f);}return r;}
/* 봉인석: 앞면에 금테와 빛나는 문양 */
D int GT;D void i_slab(void){i_t();GT=0;}D void i_gate(void){i_t();GT=1;mt(S_WALL,K_STONE,0x8a7a5a,0x5a4c38,1);}
D R m_slab(V p){R r=R0();float h=GT?.27f:.20f;float d=rbox(p,1.18f,h,.34f,.035f);if(d<.15f)d+=.030f*(fb(mul(p,4),3,3)-.5f);un(&r,d,S_WALL);
  un(&r,rbox(tr(p,0,h-.035f,0),1.215f,.028f,.37f,.012f),S_GOLD);un(&r,rbox(tr(p,0,-h+.035f,0),1.215f,.028f,.37f,.012f),S_GOLD);
  for(int s=-1;s<2;s+=2)un(&r,rbox(tr(p,s*1.13f,0,0),.07f,h+.03f,.385f,.02f),S_GOLD);
  V q=tr(p,0,0,.345f);float R_=GT?.20f:.135f;un(&r,torz(q,R_,.020f),S_GOLD);un(&r,ell(q,R_*.80f,R_*.80f,.035f),S_BLUE);if(GT){for(int i=0;i<8;i++){float a=i*PI/4;V t=tr(q,cosf(a)*.255f,sinf(a)*.215f,0);un(&r,sph(t,.024f),S_GOLD);}for(int s=-1;s<2;s+=2){/* 서로 엇갈린 칼 */V t=rz(tr(q,s*.62f,0,0),0.f);for(int k=-1;k<2;k+=2){V u=rz(t,k*.95f);un(&r,mx(bx2(u.x,u.z,.022f,.022f),fabsf(u.y-.02f)-.20f)*.9f-.004f,S_PIL);un(&r,box(tr(u,0,-.11f,0),.055f,.012f,.026f)-.004f,S_GOLD);}}}
  else for(int s=-1;s<2;s+=2)for(int i=0;i<3;i++){V t=rz(tr(q,s*(.33f+.25f*i),0,0),PI/4);un(&r,box(t,.055f,.055f,.014f)-.006f,i==1?S_GOLD:S_BLUE);}
  return r;}
D void i_icon(void){i_t();mt(S_PIL,K_STONE,0xf0ead8,0xc8bea6,1);mt(S_WALL,K_STONE,0xb8b0a0,0x8a8478,1);mt(S_NICHE,K_LACQ,0x2a6ab8,0x143a78,1);}
D float roof(V p,float a,float b,float h,float lift){/* 처마가 들린 우진각 지붕: 바닥 반폭 a×b */float u=mx(fabsf(p.x)/a,fabsf(p.z)/b),cn=fabsf(p.x)/a*fabsf(p.z)/b;float c=cl(1-u);float y=h*(powf(c,1.45f)*.75f+c*.25f)+lift*powf(cl(cn),2.2f);float top=(p.y-y)*.62f,bot=(y-.085f-p.y)*.62f;float e=(u-1)*mn(a,b);return mx(mx(top,-(p.y+.02f-lift*powf(cl(cn),2.2f)*.8f)),e*.8f)+0*bot;}
D R m_icon(V p){R r=R0();p=ry(p,-.42f);for(int i=0;i<3;i++)un(&r,rbox(tr(p,0,-1.08f+.12f*i,0),1.16f-.12f*i,.06f,.98f-.11f*i,.015f),i==1?S_PIL:S_WALL);
  V q=v3(fabsf(p.x),p.y,fabsf(p.z));for(int i=0;i<2;i++){V c=tr(q,.24f+.44f*i,-.32f,.56f);un(&r,mx(len2(c.x,c.z)-.072f,fabsf(c.y)-.46f)*.9f,S_BLUE+20);un(&r,rbox(tr(c,0,-.44f,0),.10f,.03f,.10f,.01f),S_PIL);}
  un(&r,box(tr(p,0,-.32f,0),.66f,.46f,.44f),S_WALL);{V d=tr(p,0,-.42f,.45f);float w=bx2(d.x,d.y,.19f,.33f);un(&r,ext(w,d.z,.02f),S_FLAME);un(&r,ext(fabsf(w)-.025f,d.z,.04f),S_GOLD);un(&r,box(tr(p,0,.06f,.46f),.22f,.07f,.03f)-.01f,S_NICHE);un(&r,box(tr(p,0,.06f,.49f),.25f,.10f,.012f),S_GOLD);un(&r,box(tr(p,0,.06f,.505f),.21f,.06f,.012f),S_NICHE);}
  un(&r,rbox(tr(p,0,.12f,0),.80f,.05f,.66f,.02f),S_GOLD);V R1=tr(p,0,.20f,0);un(&r,roof(R1,1.20f,1.02f,.42f,.15f),S_NICHE+20);
  un(&r,box(tr(p,0,.60f,0),.44f,.16f,.34f),S_BLUE+20);un(&r,box(tr(p,0,.60f,.34f),.13f,.09f,.012f),S_FLAME);un(&r,rbox(tr(p,0,.755f,0),.52f,.03f,.42f,.01f),S_GOLD);
  V R2=tr(p,0,.80f,0);un(&r,roof(R2,.82f,.70f,.42f,.12f),S_NICHE+20);un(&r,sph(tr(p,0,1.27f,0),.085f),S_GOLD);un(&r,cone(tr(p,0,1.42f,0),.045f,.005f,.10f),S_GOLD);
  /* 추녀 끝 금장식 */for(int k=0;k<2;k++){float a=k?.82f:1.20f,b=k?.70f:1.02f,y=k?.80f+.12f:.20f+.15f;un(&r,sph(tr(q,a-.02f,y+.0f,b-.02f),.045f),S_GOLD);}return r;}
D M c_icon(int m,V p,V n){if(m==S_FLAME){M r=base(m,p,n);r.c=mixv(rgb(0x6ae8ff),rgb(0x1a8af0),ss(-.1f,-.8f,p.y));r.em=.75f;return r;}if(m==S_NICHE+20){M r=c_t(S_NICHE,p,n);V q=ry(p,-.42f);float u=fabsf(q.x)/1.2f>fabsf(q.z)/1.02f?q.z:q.x;float k=fabsf(fr(u*9)-.5f);r.c=mul(mixv(rgb(0x2a7a8a),rgb(0x123a4a),ss(.18f,.42f,k)),1.1f);r.co=.7f;r.ro=.2f;return r;}if(m==S_BLUE+20){M r=c_t(S_WALL,p,n);r.c=mul(rgb(0xc03a24),.85f+.3f*fb(mul(p,8),2,4));r.co=.4f;r.ro=.3f;r.bump=0;return r;}return c_t(m,p,n);}
D const OBJ O[]={{"wall",m_wall,c_t,i_t,0,0,0,2.f,0,0,0},{"slab",m_slab,c_t,i_slab,0,0,0,.45f,0,16,0},{"gate",m_slab,c_t,i_gate,0,0,0,.45f,0,16,0},{"icon",m_icon,c_icon,i_icon,0,.15f,0,1.54f,0,12,0}};
int main(int c,char**v){const OBJ*o=0;for(int i=0;i<4;i++)if(!strcmp(v[1],O[i].n))o=O+i;if(!o)return 1;int W=atoi(v[2]),H=atoi(v[3]),N=atoi(v[4]);if(strcmp(v[1],"wall")){render(o,W,H,N,v[5],0);return 0;}
  /* 벽: 평행 투영 · 세로 한 칸(3) + 겹침 */OB=o;map=o->map;mat=o->mat;DAY=0;o->init();SUNd=nrm(v3(-.45f,.75f,.62f));SUNc=mul(v3(.75f,.88f,1.1f),1.05f);SUNr=.10f;FIT=.55f;TM=8;float*im=calloc(W*H*3,4);float px=2.f/W;
  #pragma omp parallel for schedule(dynamic,2)
  for(int y=0;y<H;y++){sd=(y*7919+13)|1;for(int i=0;i<20;i++)rn();for(int x=0;x<W;x++){float*q=im+(y*W+x)*3;for(int s=0;s<N;s++){V e=v3((x+rn())*px-1,PER*.5f-(y+rn())*px,1.2f);float a;V r=rad(e,nrm(v3(e.x*.0f,-.10f,-1)),0,&a);q[0]+=mn(r.x,4);q[1]+=mn(r.y,4);q[2]+=mn(r.z,4);}for(int k=0;k<3;k++)q[k]/=N;}}
  FILE*f=fopen(v[5],"wb");fprintf(f,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",W,H);for(int i=0;i<W*H;i++){unsigned char b[4]={255*powf(tone(im[i*3]*EXPO),.4545f)+.5f,255*powf(tone(im[i*3+1]*EXPO),.4545f)+.5f,255*powf(tone(im[i*3+2]*EXPO),.4545f)+.5f,255};fwrite(b,1,4,f);}fclose(f);return 0;}
