/* 건물 부품: 기와지붕·기둥·공포·돌·난간·나무 (한·일·중 랜드마크 공통) */
#define D static
enum{BLK=1,SMO,COL,WAL,TIL,RID,UND,BEA,BRK,GAB,PLQ,GRS,PAV,LEF,TRK,WTR,GLD,WHT,RCK,DRK,GLS,RED,SOI,WIN,PIN,STP,MET,BRS,EXT=40};
typedef struct{int til1,til2,rid,col,beam,und,brk1,brk2,wal,stone1,stone2,gab;float ts;/*기왓골 간격*/float bw,bh;/*돌 크기*/int ground;}PAL;static PAL C;
D const PAL KR={0x5a6068,0x3a3f46,0xcfcac0,0x8e3a2c,0x3f8c6c,0x3d8468,0x3f8f70,0x3a6aa0,0,0xcfc6b5,0xada28f,0x9a3a28,.15f,.62f,.162f,0};
typedef struct{float hx,hz,y,h;int nx,nz,ty;float r;}FL;static FL F[10];static int NF;
D R R0(void){R r={1e9f,0};return r;}
I float slope(float t){return .62f*t+.38f*t*t;}
/* 지붕: ty 0 치마(가운데 뚫림) 1 팔작 2 우진각(모임) */
D float roofh(float x,float z,float ex,float ez,float ix,float iz,float H,float lift,int ty,float gx,int*w,float*hip){float ax=fabsf(x),az=fabsf(z),qx=ax/ex,qz=az/ez,EX=ex*(1+.035f*qz*qz*qz),EZ=ez*(1+.05f*qx*qx*qx),tz=(EZ-az)/(EZ-iz),tx=(EX-ax)/(EX-ix),hz=H*slope(cl(tz)),hx;if(ty==1){float Hs=.40f;tx=(EX-ax)/(EX-gx);hx=ax<gx?1e9f:H*slope(cl(tx*Hs))+(tx<0?tx*.2f:0);if(tz<0)hz+=tz*.2f;*hip=ax<gx?9:fabsf(tx*Hs-tz)*(EZ-iz)*.72f;}else{hx=H*slope(cl(tx));*hip=fabsf(tx-tz)*(EZ-iz)*.7f;if(tz<0)hz+=tz*.3f;if(tx<0)hx+=tx*.3f;}
  *w=hx<hz;float h=mn(hx,hz),c=mn(1.1f,qx)*mn(1.1f,qz);return h+lift*powf(c,3.2f)+lift*.12f*(qx*qx*qx);}
D void roof(R*r,V p,float y0,float ex,float ez,float ix,float iz,float H,float lift,int ty,float gx,int fig){float k=mx(ex,ez)/3.95f;float bd=box(v3(p.x,p.y-(y0+H*.5f+.1f*k),p.z),ex*1.06f,H*.5f+.40f*k+lift*.5f,ez*1.08f);if(bd>.30f*k){un(r,bd,TIL);return;}
  int w;float hip,h=y0+roofh(p.x,p.z,ex,ez,ix,iz,H,lift,ty,gx,&w,&hip);float qx=fabsf(p.x)/ex,qz=fabsf(p.z)/ez,EX=ex*(1+.035f*qz*qz*qz),EZ=ez*(1+.05f*qx*qx*qx);float out=mx(fabsf(p.x)-EX,fabsf(p.z)-EZ);if(!ty)out=mx(out,-mx(fabsf(p.x)-ix+.02f,fabsf(p.z)-iz+.02f));
  float sp=C.ts,u=(w?p.z:p.x)/sp,f=(fr(u)-.5f)*2,tile=sp*.23f*sqrtf(mx(0,1-sq(f/.62f)));float top=p.y-h-tile,bot=h-.105f*k-p.y,d=mx(mx(top,bot)*.60f,out);un(r,d,(bot>top&&bot>out-.02f)||p.y<h-.045f*k?UND:TIL);
  un(r,mx(mx(fabsf(hip)-.055f*k,mx(p.y-h-.135f*k,h-.05f-p.y)),out+.04f*k)*.65f,RID);
  if(ty==1){float h2;int w2;float hg=y0+roofh(gx*.98f,p.z,ex,ez,ix,iz,H,lift,1,gx,&w2,&h2);un(r,mx(mx(fabsf(fabsf(p.x)-gx)-.06f*k,mx(p.y-hg-.14f*k,hg-.12f*k-p.y)),fabsf(p.z)-ez*.62f)*.65f,RID);float yr=y0+H+.05f*k*sq(p.x/gx)*1.6f;un(r,box(v3(p.x,p.y-yr-.10f*k,p.z),gx+.06f*k,.125f*k,.062f*k)*.9f,RID);float gb=mx(fabsf(fabsf(p.x)-gx+.22f*k)-.12f*k,mx(p.y-(hg-.03f*k),y0+.3f*k-p.y));un(r,mx(gb,fabsf(p.z)-ez*.66f)*.65f,GAB);if(fig){V q=v3(fabsf(p.x)-gx+.02f,p.y-yr-.30f*k,p.z);un(r,smin(box(q,.07f*k,.13f*k,.045f*k)-.02f*k,sph(sub(q,v3(-.07f*k,.12f*k,0)),.065f*k),.05f*k),RID);}}
  if(ty==2&&ix>.05f){float yr=y0+H+.05f*k*sq(p.x/ix);un(r,box(v3(p.x,p.y-yr-.08f*k,p.z),ix+.06f*k,.13f*k,.065f*k)*.9f,RID);if(fig){V q=v3(fabsf(p.x)-ix,p.y-yr-.28f*k,p.z);un(r,smin(box(q,.07f*k,.13f*k,.045f*k)-.02f*k,sph(sub(q,v3(-.07f*k,.12f*k,0)),.065f*k),.05f*k),RID);}}
  if(fig){float ax=fabsf(p.x),az=fabsf(p.z);for(int i=0;i<4;i++){float t=.05f+.06f*i,hx=EX-(ex-(ty==1?gx:ix))*t,hz=EZ-(ty==1?(ez-iz)*t*.40f:(ez-iz)*t);if(ty==0&&(hx<ix||hz<iz))continue;int w2;float hp,yy=y0+roofh(hx,hz,ex,ez,ix,iz,H,lift,ty,gx,&w2,&hp);un(r,ell(v3(ax-hx,p.y-yy-.185f*k,az-hz),.028f*k,.062f*k,.028f*k)*.8f,RID);}}}
/* 기둥 있는 층: ty 0 꽃살문 1 붉은 널문 2 트임(난간) 3 흰 벽 */
D void floor_(R*r,V p,const FL*f,int id){float H=f->h,y=p.y-f->y;float b=box(v3(p.x,y-H*.62f,p.z),f->hx+.25f,H*.78f,f->hz+.25f);if(b>.25f){un(r,b,WAL);return;}float ax=fabsf(p.x),az=fabsf(p.z),rr=f->r;
  for(int e=0;e<2;e++){float s=e?p.z:p.x,L=e?f->hz:f->hx,o=e?ax-f->hx:az-f->hz;int n=e?f->nz:f->nx;float st=2*L/n,c=mx(0,mn(n,roundf((s+L)/st)));V q=v3(s-(c*st-L),y-H*.5f,o);un(r,cyl(q,rr,H*.5f),COL);un(r,rcyl(tr(q,0,-H*.5f+.02f,0),rr*1.45f,.04f,.01f),SMO);}
  if(f->ty!=2)un(r,box(v3(p.x,y-H*.5f,p.z),f->hx-.02f,H*.5f,f->hz-.02f),WAL);else{un(r,box(v3(p.x,y-H*.5f,p.z),f->hx*.72f,H*.5f,f->hz*.62f),WAL);float o=mx(ax-f->hx,az-f->hz);un(r,mx(fabsf(o)-.03f,mx(y-H*.26f,-y)),RED);}
  un(r,box(v3(p.x,y-H*.93f,p.z),f->hx+.03f,H*.065f,f->hz+.03f)-.008f,BEA);un(r,box(v3(p.x,y-H*1.03f,p.z),f->hx+.08f,H*.025f,f->hz+.08f)-.006f,BEA);(void)id;}
/* 공포: 처마 밑 받침 */
D void brk(R*r,V p,float hx,float hz,float y0,float h,float out,float sp){float y=p.y-y0;float b=box(v3(p.x,y-h*.5f,p.z),hx+out,h*.6f,hz+out);if(b>.2f){un(r,b,BRK);return;}float ax=fabsf(p.x),az=fabsf(p.z);int n=(ax-hx)>(az-hz);float s=n?p.z:p.x,dd=n?ax-hx:az-hz,L=n?hz:hx;for(int t=0;t<3;t++){float o=out*(.28f+.34f*t),yy=h*(.18f+.30f*t);float m=floorf(L/sp),c=mx(-m,mn(m,roundf(s/sp)));un(r,box(v3(s-c*sp,y-yy,dd-o*.5f),sp*.12f,h*.10f,o*.5f+.04f)-.005f,BRK);un(r,box(v3(s-c*sp,y-yy-.01f,dd-o),sp*.33f,h*.075f,.024f)-.005f,BRK);}un(r,box(v3(p.x,y-h*.5f,p.z),hx+.02f,h*.5f,hz+.02f),BRK+100);}
/* 난간 */
D void rail(R*r,V p,float X,float Z,float y,float s0,float gate,int m){float ax=fabsf(p.x),az=fabsf(p.z),k=s0/.47f;float o_=mx(ax-X,az-Z);float bd=mx(fabsf(o_)-.1f*k,fabsf(p.y-y-.22f*k)-.30f*k);if(bd>.2f*k){un(r,bd,m);return;}for(int e=0;e<2;e++){float s=e?p.z:p.x,L=e?Z:X,o=e?ax-X:az-Z,g=e?0:gate,n=roundf(L*2/s0),st=L*2/n,c=mx(0,mn(n,roundf((s+L)/st))),pc=c*st-L;if(g>0&&fabsf(pc)<g-.12f*k)continue;V q=v3(s-pc,p.y-y,o);un(r,mn(box(tr(q,0,.17f*k,0),.042f*k,.19f*k,.042f*k)-.006f*k,ell(tr(q,0,.41f*k,0),.045f*k,.062f*k,.045f*k)*.8f),m);float sm=fr((s+L)/st);float rl=box(v3(s,p.y-y-.27f*k,o),L,.022f*k,.024f*k)-.008f*k;rl=mn(rl,mx(ell(v3((sm-.5f)*st,p.y-y-.165f*k,o),.055f*k,.085f*k,.03f*k)*.8f,fabsf(s)-L));rl=mn(rl,box(v3(s,p.y-y-.055f*k,o),L,.03f*k,.03f*k)-.004f);if(g>0)rl=mx(rl,g-fabsf(s));un(r,rl,m);}}
/* 앞 계단 z+ 쪽 */
D void stair(R*r,V p,float z0,float y0,float y1,float w,float run,int N,int m){float zz=p.z-z0,ax=fabsf(p.x);float b=box(v3(p.x,p.y-(y0+y1)*.5f,zz-run*.5f),w+.2f,(y1-y0)*.5f+.15f,run*.5f+.1f);if(b>.2f){un(r,b,m);return;}float st=run/N,sh=(y1-y0)/N,i=mx(0,mn(N-1,floorf(zz/st))),d=1e9f;for(int q=-1;q<=1;q++){float j=mx(0,mn(N-1,i+q));d=mn(d,mx(p.y-(y0+(N-j)*sh),zz-(j+1)*st));}d=mx(mx(d,mx(-zz-.05f,ax-w)),y0-p.y);un(r,d*.75f,m);float hh=y0+(1-cl(zz/run))*(y1-y0)+.05f;un(r,mx(mx(mx(p.y-hh,-zz-.05f),mx(zz-run-.03f,fabsf(ax-w-.05f)-.06f)),y0-p.y)*.75f,m);}
D void tree(R*r,V p,float x,float y,float z,float s,int kind){V q=tr(p,x,y,z);float b=sqrtf(q.x*q.x+q.z*q.z+sq(q.y-s*.6f))-s*.85f;if(b>.25f){un(r,b,LEF);return;}if(kind==1){/* 소나무 */float d=1e9f;for(int i=0;i<4;i++){float w=s*(.42f-.09f*i),yy=s*(.42f+.24f*i);d=mn(d,cone(tr(q,0,yy,0),w,w*.12f,s*.17f));}d+=.05f*s*(fb(mul(p,9/s*.5f),2,3)-.5f);un(r,d*.7f,PIN);}else{float d=ell(tr(q,0,s*.78f,0),s*.40f,s*.42f,s*.40f);d=smin(d,ell(tr(q,s*.2f,s*.6f,s*.1f),s*.28f,s*.24f,s*.28f),.08f*s);d+=.16f*s*(fb(mul(p,5.5f/s*.8f),2,5)-.5f);un(r,d*.62f,LEF);}un(r,cap(q,v3(0,0,0),v3(0,s*.5f,0),.045f*s),TRK);}
/* 받침 땅 */
D void plate(R*r,V p,float X,float Z,float rr,int m){float d=smax(bx2(p.x,p.z,X-rr,Z-rr)-rr,fabsf(p.y+.14f)-.14f,.03f);un(r,d,d>-.01f&&p.y<-.035f?SOI:m);}
D void disc(R*r,V p,float R_,int m){float d=smax(len2(p.x,p.z)-R_,fabsf(p.y+.14f)-.14f,.03f);un(r,d,p.y<-.035f?SOI:m);}
D float arch(float x,float y,float w,float h){/* 홍예문 구멍 */return y>h-w?len2(x,y-(h-w))-w:mx(fabsf(x)-w,-y-1);}
/* ---- 재질 ---- */
D V blocks(float u,float v,float bw,float bh,V c,float b,float jt){float row=floorf(v/bh),o=u/bw+row*.5f+.17f*hf((int)row,0,9),id=hf((int)floorf(o),(int)row,3);c=mul(c,.80f+.34f*id);float jx=mn(fr(o),1-fr(o))*bw,jy=mn(fr(v/bh),1-fr(v/bh))*bh;return mul(c,mixf(.50f,1,ss(jt*.3f,jt,mn(jx,jy)))*(.88f+.24f*b));}
D M mat_(int m,V p,V n){M r={v3(.5f,.5f,.5f),.8f,0,0,0,0};float a=fb(mul(p,3.1f),4,3),b=fb(mul(p,14),3,9);
  switch(m){
   case BLK:{V c=mixv(rgb(C.stone1),rgb(C.stone2),a*1.1f-.1f);float u=fabsf(n.x)>.6f?p.z:p.x;if(fabsf(n.y)<.6f)r.c=blocks(u,p.y,C.bw,C.bh,c,b,.016f*C.bh/.162f);else r.c=mul(blocks(p.x,p.z,.5f,.5f,c,b,.014f),.98f);r.ro=.9f;break;}
   case SMO:case STP:r.c=mul(mixv(rgb(C.stone1),rgb(C.stone2),a*1.1f-.2f),.88f+.24f*b);r.ro=.9f;break;
   case COL:r.c=mul(rgb(C.col),.86f+.28f*b);r.ro=.45f;r.co=.35f;break;
   case RED:r.c=mul(rgb(C.col),.8f+.3f*b);r.ro=.5f;r.co=.25f;break;
   case WAL:{int k=0;float bd=9;for(int i=0;i<NF;i++){float e=fabsf(p.y-(F[i].y+F[i].h*.5f))/F[i].h;if(e<bd){bd=e;k=i;}}FL*f=F+k;int e=fabsf(n.x)>.5f;float s=e?p.z:p.x,L=e?f->hz:f->hx;int nb=e?f->nz:f->nx;float W=2*L/nb,u=fr((s+L)/W),v=(p.y-f->y)/f->h;V wood=mul(rgb(C.col),.82f),gr=rgb(0x3e6f5a),pap=rgb(0xe6d9b4);if(f->ty==3){r.c=mul(rgb(C.wal),.92f+.16f*b);float x=fabsf(u-.5f);if(v>.34f&&v<.72f&&x<.26f)r.c=fr(u*W/.05f)<.4f?mul(wood,.7f):rgb(0x201c1a);break;}if(f->ty==1){float q=fr(u*2);r.c=mul(rgb(C.col),.9f+.2f*b);float ed=mn(q,1-q);if(ed<.05f||v<.06f)r.c=mul(r.c,.55f);if(fabsf(fr(u*8)-.5f)>.44f)r.c=mul(r.c,.75f);if(v>.80f)r.c=fr(u*W/.045f)<.4f?gr:rgb(0x3a2c20);break;}
     float q=u*(W>.9f?4:3),nd=W>.9f?4:3,fq=fr(q),ed=mn(fq,1-fq)/nd*W;r.c=wood;r.ro=.6f;if(ed<.018f||v<.035f||v>.965f){r.c=mul(wood,.8f);break;}float lo=f->h>.8f?.30f:.0f;if(v>.80f&&f->h>.8f){float gx=fr(u*W/.053f),gy=fr((v-.8f)*24);r.c=(gx<.32f||gy<.30f)?gr:mul(pap,.42f);if(v<.825f)r.c=wood;}else if(v>lo){float X=s/.062f,Y=(p.y-f->y)/.062f;int bar=fabsf(fr(X+Y)-.5f)>.36f||fabsf(fr(X-Y)-.5f)>.36f||fabsf(fr(X)-.5f)>.42f;r.c=bar?gr:mul(pap,.40f);if(v<lo+.03f)r.c=wood;}else{float pv=v/.30f;if(ed>.05f&&pv>.2f&&pv<.88f)r.c=rgb(0x3f7f62);}r.c=mul(r.c,.9f+.2f*b);break;}
   case TIL:r.c=mul(mixv(rgb(C.til1),rgb(C.til2),a),.80f+.45f*b);r.ro=.5f;r.co=.28f;break;
   case RID:r.c=mul(rgb(C.rid),.78f+.36f*b);if(C.rid==0xcfcac0){if(fr(p.y*18)<.25f)r.c=mul(r.c,.74f);if(n.y>.55f)r.c=rgb(0x4c525a);}r.ro=.6f;r.co=.15f;break;
   case UND:{float s=fabsf(n.x)>fabsf(n.z)?p.z:p.x;float q=fr(s/.115f);if(fabsf(n.y)<.6f){float dd=fabsf(q-.5f)*.115f;r.c=dd<.036f?mixv(rgb(0xd9b04a),rgb(0xc8523a),dd<.015f):mul(rgb(C.und),.7f);}else r.c=q>.22f&&q<.78f?rgb(C.und):mul(rgb(C.col),.8f);r.ro=.7f;break;}
   case BEA:{float s=fabsf(n.z)>.5f?p.x:p.z,k=fr(s/.60f+.5f),e=fabsf(k-.5f)*2;r.c=rgb(C.beam);if(e>.62f&&C.til1!=0x4a4a4c){float q=(e-.62f)/.38f;int z=(int)(q*5);static const int cs[5]={0xf0e6c8,0xc8482e,0x2e5f9c,0xe0a23a,0xb83a28};r.c=rgb(cs[z>4?4:z]);}r.ro=.6f;break;}
   case BRK:{float q=fr(p.y*10.9f);int k=(int)floorf(p.y*10.9f);r.c=rgb(k&1?C.brk1:C.brk2);if(n.y<-.5f)r.c=mul(rgb(C.col),1.1f);if(fabsf(n.y)<.4f&&q>.72f)r.c=rgb(0xe6c874);r.ro=.6f;break;}
   case BRK+100:r.c=mul(rgb(C.col),.75f);if(fr((fabsf(n.z)>.5f?p.x:p.z)/.295f+.5f)>.2f&&fr((fabsf(n.z)>.5f?p.x:p.z)/.295f+.5f)<.8f)r.c=mul(rgb(C.brk1),1.2f);break;
   case GAB:r.c=mul(rgb(C.gab),fr(p.z/.16f)<.12f?.6f:1);break;
   case GRS:r.c=mul(mixv(rgb(0x7fa850),rgb(0x5a863c),a),.8f+.4f*b);r.ro=1;break;
   case PAV:r.c=mul(blocks(p.x,p.z,.44f,.44f,mixv(rgb(0xcdc4b2),rgb(0xb0a692),a),b,.016f),1);r.ro=.9f;break;
   case SOI:{float y=p.y;r.c=mul(y>-.10f?rgb(0xc9a873):y>-.19f?rgb(0xa67f56):rgb(0x7d6249),.82f+.36f*b);if(y>-.055f)r.c=rgb(0x5a8240);break;}
   case LEF:{float q=n2(p.x*2.7f,p.z*2.7f,4);r.c=mul(mixv(mixv(rgb(0x4d8a3c),rgb(0x2f6a3a),q),rgb(0x86ad48),ss(.5f,.8f,n2(p.x*4.1f+7,p.z*4.1f,8))*.6f),.6f+.8f*b);r.ro=.9f;break;}
   case PIN:r.c=mul(mixv(rgb(0x3a7040),rgb(0x25543a),a),.6f+.8f*b);break;
   case TRK:r.c=rgb(0x6d4d35);break;
   case WTR:{r.c=mul(mixv(rgb(0x3f9fb8),rgb(0x1f6f98),a),.9f+.2f*b);r.ro=.08f;r.co=.9f;r.bump=.0015f;break;}
   case GLD:r.c=mul(mixv(rgb(0xf2c04a),rgb(0xd99a2c),a),.92f+.16f*b);r.ro=.3f;r.me=.75f;break;
   case BRS:r.c=mul(rgb(0xc08a3a),.9f+.2f*b);r.ro=.35f;r.me=.7f;break;
   case WHT:r.c=mul(rgb(0xf2eee4),.92f+.14f*b);r.ro=.7f;break;
   case RCK:r.c=mul(mixv(rgb(C.stone1),rgb(C.stone2),a),.62f+.75f*b);r.ro=.95f;break;
   case DRK:r.c=rgb(0x1c1a1a);r.ro=.5f;r.co=.3f;break;
   case GLS:r.c=fr(p.y/.09f)<.2f?rgb(0xdfe6e8):rgb(0x3f6f8c);r.ro=.1f;r.co=1;break;
   case WIN:r.c=rgb(0x2a3a48);r.ro=.1f;r.co=1;break;
   case MET:r.c=mul(rgb(0xdfe4e6),.93f+.12f*b);r.ro=.35f;r.co=.5f;break;}
  return r;}
