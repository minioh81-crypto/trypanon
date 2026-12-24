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

static void i_gwa(void){}
static R m_gwa(V p){return mgw(p);}
static M c_gwa(int m,V p,V n){return mgwm(m,p,n,fb(mul(p,3.1f),4,3),fb(mul(p,14),3,9));}
