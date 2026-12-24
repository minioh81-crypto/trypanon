/* ===== 한국 유물 (+ 세 나라가 같이 쓰는 석기·화석) ===== */
#define D static
D PF P0,P1,P2; D int G4[8];
D R R0(void){R r={1e9f,0};return r;}
D float scoop(V p,float d,int s,int n,float R_,float in,float yk){/* 뗀석기: 큰 공으로 얕게 떠낸 자국 */for(int i=0;i<n;i++){float a=i*2.399f+hf(i,s,1)*.8f,y=(hf(i,s,2)*2-1)*yk,z=hf(i,s,3)>.5f?1:-1;V q=v3(cosf(a)*(1),y,z*(.35f+.5f*hf(i,s,4)));q=nrm(q);V c=mul(q,R_+in*(.75f+.5f*hf(i,s,5)));d=smax(d,-(sph(sub(p,c),R_)),.012f);}return d;}
/* 달항아리 */
D void i_moon(void){static const float J[][2]={{.62f,-1.5f},{.66f,-1.36f},{1.05f,-1.05f},{1.42f,-.45f},{1.5f,.1f},{1.36f,.68f},{1.0f,1.12f},{.68f,1.32f},{.66f,1.42f},{.71f,1.52f}};prof(&P0,J,10,.07f,.55f);}
D R m_moon(V p){R r=R0();float w=1+.012f*sinf(atan2f(p.z,p.x)+p.y);un(&r,lathe(v3(p.x*w,p.y,p.z),&P0)*.95f,1);return r;}
D M c_moon(int m,V p,V n){M r={v3(1,1,1),.2f,0,1,0,0};float a=fb(mul(p,3.1f),4,3),b=fb(mul(p,14),3,9);V c=mixv(rgb(0xf3efe4),rgb(0xe2dccb),a*1.2f-.2f);float id,x=atan2f(p.z,p.x)*3.4f,cr=vor(x*1.3f+a*1.5f,p.y*3.6f+b*.3f,3,&id);c=mul(c,mixf(.90f,1,ss(0,.022f,cr)));c=mixv(c,rgb(0xd9c39a),ss(.58f,.80f,fb(add(mul(p,1.1f),v3(3,1,7)),4,21))*.5f);if(p.y<-1.34f)c=mixv(c,rgb(0xb59468),.7f);r.c=c;return r;}
/* 동전 */
D float coin(V p,float R_,const int*g,float*rel){/* 면 z+, 네모 구멍, 글자 위·아래·오른·왼 */float a=len2(p.x,p.y),sqh=mx(fabsf(p.x),fabsf(p.y));float h=.050f;float rim=ss(R_*.86f,R_*.885f,a)+ss(R_*.30f,R_*.28f,sqh);float gl=.2f;if(g){float s=R_*.40f,o=R_*.575f;gl=mn(glyph(g[0],p.x/s,(p.y-o)/s),mn(glyph(g[1],p.x/s,(p.y+o)/s),mn(glyph(g[2],(p.x-o)/s,p.y/s),glyph(g[3],(p.x+o)/s,p.y/s))));}
  float e=mx(cl(rim),ss(.018f,-.012f,gl));*rel=e;h+=.032f*e;float d=mx(fabsf(p.z)-h,a-R_);d=mx(d,R_*.235f-sqh);return d*.75f-.006f;}
D V CQ[2];D V cpos(V p,int k){V q=k?tr(p,.42f,.40f,-.05f):tr(p,-.55f,-.42f,.25f);q=ry(q,k?-.25f:.35f);return rx(q,k?.12f:.30f);}
D void i_yeop(void){G4[0]=gi("常");G4[1]=gi("平");G4[2]=gi("通");G4[3]=gi("寶");mt(1,K_BRONZE,0xa9803f,0x6d6a42,1);}
D void i_kanei(void){G4[0]=gi("寬");G4[1]=gi("永");G4[2]=gi("通");G4[3]=gi("寶");mt(1,K_BRONZE,0x9c7444,0x5f6a4a,1);}
D void i_kangxi(void){G4[0]=gi("康");G4[1]=gi("熙");G4[2]=gi("通");G4[3]=gi("寶");mt(1,K_BRONZE,0xc09a4a,0x7a7040,1);}
D R m_yeop(V p){R r=R0();float e;for(int k=0;k<2;k++)un(&r,coin(cpos(p,k),1.02f,G4,&e),1);return r;}
D M c_yeop(int m,V p,V n){M r=base(1,p,n);float e0,e1;float a=coin(cpos(p,0),1.02f,G4,&e0),b=coin(cpos(p,1),1.02f,G4,&e1);float e=a<b?e0:e1;r.c=mul(r.c,mixf(.42f,1.15f,e));return r;}
/* 놋그릇 + 숟가락·젓가락 */
D void i_yugi(void){static const float J[][2]={{.52f,-.78f},{.50f,-.70f},{.56f,-.62f},{.98f,-.36f},{1.24f,.08f},{1.30f,.42f},{1.34f,.50f}};prof(&P0,J,7,.055f,.35f);mt(1,K_GOLD,0xd9a94c,0xb98434,1);MT[1].k=K_GOLD;}
D R m_yugi(V p){R r=R0();un(&r,lathe(p,&P0)*.95f,1);un(&r,tor(tr(p,0,.24f,0),1.275f,.018f),1);
  V q=rz(ry(tr(p,.35f,.45f,.25f),.5f),-.98f);un(&r,cap2(q,v3(0,-.35f,0),v3(0,1.55f,0),.042f,.055f),1);{V s=rx(tr(q,0,-.62f,0),.12f);float e=ell(s,.24f,.34f,.09f);e=smax(e,-ell(tr(s,0,0,.10f),.22f,.32f,.11f),.02f);un(&r,e*.7f,1);}
  for(int k=0;k<2;k++){V s=rz(ry(tr(p,.10f+.10f*k,.40f,-.20f-.06f*k),-.35f),-.80f+.07f*k);un(&r,cap2(s,v3(0,-.9f,0),v3(0,1.75f,0),.022f,.040f),1);}return r;}
D M c_yugi(int m,V p,V n){M r=base(1,p,n);float a=len2(p.x,p.z);r.c=mul(r.c,.88f+.2f*fr(p.y*13+.1f*sinf(atan2f(p.z,p.x)*3)));r.ro=.20f;(void)a;return r;}
/* 측우기 */
D void i_rain(void){G4[0]=gi("測");G4[1]=gi("雨");G4[2]=gi("臺");mt(1,K_BRONZE,0x5d6a72,0x4c5b58,1);mt(2,K_STONE,0xc2bcae,0x9a958a,1);mt(3,K_CRYS,0x2f7fb8,0x7fd0f0,1);mt(4,K_WOOD,0xb98a4a,0x8a5f30,1);}
D R m_rain(V p){R r=R0();float g=1;if(p.z>.7f)for(int i=0;i<3;i++)g=mn(g,glyph(G4[i],(p.x+.42f-i*.42f)/.36f,(p.y+.98f)/.36f)*.36f);
  un(&r,rbox(tr(p,0,-1.0f,0),1.02f,.42f,.92f,.05f)+(p.z>.7f?.03f*ss(.01f,-.012f,g):0),2);un(&r,rbox(tr(p,0,-1.42f,0),1.14f,.10f,1.04f,.04f),2);
  V q=tr(p,0,.42f,0);float a=len2(q.x,q.z);float t=mx(a-.52f,fabsf(q.y)-1.02f);t=mx(t,-mx(a-.46f,.6f-q.y));un(&r,t,1);for(int i=0;i<3;i++)un(&r,tor(tr(q,0,-.96f+.94f*i+(i==2?.06f:0),0),.53f,.045f),1);un(&r,mx(a-.47f,fabsf(q.y-.72f)-.02f),3);
  un(&r,rbox(rz(tr(p,.72f,.05f,.45f),.10f),.075f,.68f,.03f,.012f),4);return r;}
D M c_rain(int m,V p,V n){M r=base(m,p,n);if(m==4){V q=rz(tr(p,.72f,.05f,.45f),.10f);float k=fr(q.y/.098f);if(k<.14f&&q.x>-.005f-.04f*((int)floorf(q.y/.098f+20)%5==0))r.c=rgb(0x2a1a10);}if(m==2&&p.z>.8f){float g=1;for(int i=0;i<3;i++)g=mn(g,glyph(G4[i],(p.x+.42f-i*.42f)/.36f,(p.y+.98f)/.36f));if(g<0)r.c=mul(r.c,.35f);}return r;}
/* 상감청자 매병 */
D void i_maeb(void){static const float B[][2]={{.62f,-2.0f},{.64f,-1.9f},{.60f,-1.55f},{.66f,-1.0f},{.86f,-.2f},{1.1f,.6f},{1.13f,1.05f},{.95f,1.42f},{.50f,1.62f},{.34f,1.70f},{.31f,1.80f},{.42f,1.90f}};prof(&P0,B,12,.06f,.8f);}
D R m_maeb(V p){R r=R0();un(&r,lathe(p,&P0)*.97f,1);return r;}
D float crane(float x,float y,int part){float d=1e9f;if(!part){float bx=x*.96f-y*.28f,by=x*.28f+y*.96f;d=(sqrtf(sq(bx/.34f)+sq(by/.13f))-1)*.13f;for(int i=0;i<5;i++){d=mn(d,seg2(x,y,.02f-.06f*i,.05f,-.12f-.10f*i,.62f-.07f*i)-.045f);d=mn(d,seg2(x,y,.10f-.05f*i,-.02f,.18f-.13f*i,-.52f+.05f*i)-.042f);}d=mn(d,seg2(x,y,.28f,.08f,.55f,.22f)-.04f);d=mn(d,seg2(x,y,.55f,.22f,.72f,.20f)-.038f);}else{d=seg2(x,y,.72f,.20f,.92f,.15f)-.022f;d=mn(d,seg2(x,y,-.30f,-.10f,-.72f,-.22f)-.018f);d=mn(d,seg2(x,y,-.30f,-.05f,-.74f,-.14f)-.018f);d=mn(d,seg2(x,y,-.52f,.34f,-.60f,.42f)-.05f);d=mn(d,seg2(x,y,-.36f,-.32f,-.44f,-.36f)-.05f);}return d;}
D M c_maeb(int m,V p,V n){M r={v3(1,1,1),.2f,0,1,0,0};float a=fb(mul(p,3.1f),4,3);float an=atan2f(p.x,p.z),rd=len2(p.x,p.z);V c=mixv(rgb(0x9cc8b2),rgb(0x74a892),a);V wh=rgb(0xf2f3e6),bk=rgb(0x26302c);float y=p.y;
  if(y<1.18f&&y>-1.05f){float row=floorf((y+1.05f)/.74f),v=fr((y+1.05f)/.74f)-.5f;float N=5,u=an/6.2832f*N+((int)row&1)*.5f,id=floorf(u);u=fr(u)-.5f;float X=u*6.2832f*rd/N,Y=v*.74f,rr=len2(X,Y);float d=fabsf(rr-.300f);if(d<.016f)c=wh;d=fabsf(rr-.334f);if(d<.010f)c=bk;if(rr<.285f){float s=((int)id+(int)row)&1?-1:1;float w=crane(X/.27f*s,Y/.27f,0),k=crane(X/.27f*s,Y/.27f,1);if(w<0)c=wh;if(k<0)c=bk;}
    else{float XX=fabsf(X)-.5f*6.2832f*rd/N,q=mn(mn(len2(XX,Y-.02f)-.045f,len2(fabsf(XX)-.05f,Y+.018f)-.034f),bx2(XX,Y+.07f,.014f,.07f)-.006f);if(rr>.36f&&q<0)c=wh;}}
  if(y>1.18f&&y<1.50f){float N=8,u=fr(an/6.2832f*N)-.5f,v=(y-1.18f)/.32f,e=v-(.18f+.55f*fabsf(cosf(u*PI)));if(fabsf(e)<.08f)c=wh;if(fabsf(e-.17f)<.04f)c=bk;}
  if(y<-1.05f&&y>-1.72f){float N=12,u=fr(an/6.2832f*N)-.5f,v=(y+1.72f)/.67f,e=v-(.96f-2.66f*u*u);if(fabsf(e)<.06f||fabsf(fabsf(u)-.49f)<.04f)c=wh;if(fabsf(e+.17f)<.035f)c=bk;}if(fabsf(y+1.05f)<.02f||fabsf(y-1.18f)<.02f)c=wh;
  float id,cr=vor(an*rd*8+a,y*8,7,&id);c=mul(c,mixf(.92f,1,ss(0,.03f,cr)));if(y<-1.90f)c=rgb(0x9a6a48);r.c=c;return r;}
/* 금속활자 */
D const float TB[5][5]={{-.72f,-.62f,.35f,.18f,0},{.10f,-.62f,.55f,-.22f,1},{.92f,-.62f,.10f,.30f,2},{-.30f,.12f,.20f,-.12f,3},{.52f,.12f,.25f,.35f,4}};
D void i_type(void){G4[0]=gi("天");G4[1]=gi("地");G4[2]=gi("人");G4[3]=gi("文");G4[4]=gi("印");mt(1,K_BRONZE,0x7a6a4a,0x4d5a4c,1);mt(2,K_FLAT,0x1a1612,0x1a1612,1);}
D void i_clayt(void){G4[0]=gi("天");G4[1]=gi("子");G4[2]=gi("山");G4[3]=gi("文");G4[4]=gi("字");mt(1,K_CLAY,0xb07c50,0x8a5a38,1);mt(2,K_FLAT,0x2a1a10,0x2a1a10,1);}
D R m_type(V p){R r=R0();for(int i=0;i<5;i++){V q=ry(tr(p,TB[i][0],TB[i][1],TB[i][2]),TB[i][3]);if(i>2)q=rx(q,-.12f);float g=1;/* 앞면과 윗면에 글자 */float d=rbox(q,.35f,.35f,.35f,.03f);if(q.z>.2f){g=glyph(G4[i],-q.x/.58f,q.y/.58f)*.58f;float f=mx(mx(g,fabsf(q.z-.37f)-.055f),mx(fabsf(q.x),fabsf(q.y))-.33f);un(&r,f*.7f,2);}un(&r,d,1);}return r;}
D M c_type(int m,V p,V n){M r=base(1,p,n);if(m==2){r.c=mul(r.c,1.35f);}return r;}
/* 은병 */
D void i_eunb(void){static const float B[][2]={{.62f,-1.35f},{.66f,-1.28f},{.92f,-1.0f},{1.06f,-.5f},{1.0f,.0f},{.72f,.42f},{.36f,.66f},{.26f,.86f},{.25f,1.25f},{.36f,1.40f},{.38f,1.46f}};prof(&P0,B,11,.05f,.8f);mt(1,K_SILVER,0xd5dade,0x8f979c,1);}
D R m_eunb(V p){R r=R0();float a=atan2f(p.x,p.z);float w=1+.018f*ss(.35f,-.2f,p.y)*cosf(a*8);un(&r,lathe(v3(p.x*w,p.y,p.z*w),&P0)*.93f,1);un(&r,tor(tr(p,0,.62f,0),.42f,.035f),1);un(&r,tor(tr(p,0,.92f,0),.265f,.028f),1);return r;}
D M c_eunb(int m,V p,V n){M r=base(1,p,n);float a=atan2f(p.x,p.z);r.c=mul(r.c,.72f+.36f*ss(-.9f,.6f,cosf(a*8)));if(fabsf(p.y-.30f)<.02f||fabsf(p.y+1.06f)<.02f)r.c=mul(r.c,.4f);return r;}
/* 나전 경함 · 조각 칠함 · 마키에 함 */
D float chest(V p,float w,float h,float dz,float cham){/* 모죽임 뚜껑 함 */float d=rbox(p,w,h,dz,.03f);float top=(fabsf(p.x)-w+p.y-h+cham)*.7071f,t2=(fabsf(p.z)-dz+p.y-h+cham)*.7071f;return mx(d,mx(top,t2));}
D void i_najeon(void){mt(1,K_LACQ,0x2c1810,0x1c0e0a,1);mt(2,K_GOLD,0xd9a94c,0xb98434,1);}
D R m_najeon(V p){R r=R0();float d=chest(p,1.35f,.72f,.82f,.34f);d=mx(d,-(fabsf(p.y-.12f)-.012f)+0*d>0&&d>-.02f?d+.012f:d);un(&r,d,1);un(&r,rbox(tr(p,0,-.74f,0),1.42f,.07f,.89f,.02f),1);un(&r,rcyl(rx(tr(p,0,.05f,.85f),PI/2),.13f,.04f,.015f),2);un(&r,rbox(tr(p,0,-.10f,.88f),.07f,.11f,.03f,.015f),2);return r;}
D float flower(float x,float y,int k){float a=atan2f(y,x),d=len2(x,y);return d-(.62f+.38f*fabsf(cosf(a*k*.5f)));}
D void uvbox(V p,V n,float*u,float*v){if(fabsf(n.y)>.8f){*u=p.x;*v=p.z;}else if(fabsf(n.x)>fabsf(n.z)){*u=p.z;*v=p.y;}else{*u=p.x;*v=p.y;}}
D M c_najeon(int m,V p,V n){M r=base(m,p,n);if(m==2)return r;float u,v;uvbox(p,n,&u,&v);if(fabsf(fabsf(p.y-.12f))<.016f){r.c=v3(.01f,.01f,.01f);return r;}float s=.46f,k=0;int fy=fabsf(n.y)>.3f&&fabsf(n.y)<.9f;float U=u/s+(fy?.5f:0),W=(v+.0f)/s;float jx=floorf(U),jy=floorf(W);float x=(fr(U)-.5f)*2.5f,y=(fr(W)-.5f)*2.5f;float f=flower(x,y,6);if(f<-.12f&&len2(x,y)>.26f)k=1;if(len2(x,y)<.16f)k=2;/* 넝쿨 */{float X=(fr(U+.5f)-.5f)*s,Y=(fr(W+.5f)-.5f)*s;for(int i=0;i<4;i++){float a=i*1.571f+.785f,xx=X*cosf(a)+Y*sinf(a),yy=-X*sinf(a)+Y*cosf(a);if(len2((xx-.075f)/.055f,yy/.022f)<1)k=mx(k,1);}if(len2(X,Y)<.018f)k=2;}if(fabsf(p.y+.74f)<.03f)k=1;if(fabsf(fabsf(u)-(fabsf(n.x)>fabsf(n.z)?.77f:1.29f))<.012f&&fabsf(n.y)<.3f)k=1;
  if(k>0){float h=fb(v3(jx*1.7f+u*3,jy*2.3f+v*3,2),2,5);V a=rgb(0xd8f4ee),b=rgb(0xf0c8e6),c=rgb(0x9fe0c8);r.c=mixv(mixv(a,b,ss(.35f,.6f,h)),c,ss(.55f,.8f,fr(h*5)));if(k==2)r.c=rgb(0xf0d078);r.ro=.12f;r.co=1;r.em=.05f;}return r;}
/* 석탑 */
D float roof4(V p,float w,float h,float th){/* 네모 지붕돌: 처마 살짝 들림 */float ax=fabsf(p.x),az=fabsf(p.z),q=mx(ax,az),c=mn(ax,az);float lift=.10f*w*powf(cl(q/w),4)*powf(cl(c/w),4);float t=(w-q)/w;float top=p.y-(th+h*(cl(t)*.62f+.38f*cl(t)*cl(t)))-lift,bot=-p.y+lift*.8f+.0f;return mx(mx(top,bot)*.78f,q-w);}
D void i_pagoda(void){mt(1,K_STONE,0xcfc8b8,0x9d968a,.9f);mt(2,K_STONE,0xb8b2a4,0x8b877a,.9f);}
D void i_asoka(void){mt(1,K_GOLD,0xd9a94c,0xa06f2c,1);mt(2,K_GOLD,0xc08a3a,0x7f5a28,1);}
D R m_pagoda(V p){R r=R0();un(&r,rbox(tr(p,0,-1.86f,0),1.08f,.14f,1.08f,.02f),1);un(&r,rbox(tr(p,0,-1.52f,0),.78f,.22f,.78f,.015f),2);un(&r,rbox(tr(p,0,-1.26f,0),.94f,.07f,.94f,.02f),1);float y=-1.19f;for(int i=0;i<5;i++){float k=1-.135f*i,w=.52f*k,h=(i?.17f:.34f)*1.0f;un(&r,rbox(tr(p,0,y+h*.5f,0),w,h*.5f+.02f,w,.012f),2);y+=h;for(int s=0;s<2;s++)un(&r,rbox(tr(p,0,y+.028f+.056f*s,0),w+.09f*(s+1)*k,.03f,w+.09f*(s+1)*k,.005f),1);y+=.11f;un(&r,roof4(tr(p,0,y,0),.86f*k,.22f*k,.055f),1);y+=.19f*k+.055f;}
  un(&r,rbox(tr(p,0,y+.05f,0),.14f,.07f,.14f,.01f),2);un(&r,ell(tr(p,0,y+.16f,0),.14f,.08f,.14f)*.8f,2);un(&r,cyl(tr(p,0,y+.34f,0),.025f,.24f),2);for(int i=0;i<3;i++)un(&r,rcyl(tr(p,0,y+.27f+.09f*i,0),.095f-.02f*i,.024f,.01f),1);un(&r,sph(tr(p,0,y+.60f,0),.045f),1);return r;}
D M c_gen(int m,V p,V n){return base(m,p,n);}
D M c_pagoda(int m,V p,V n){M r=base(m,p,n);float g=ss(.55f,.75f,fb(mul(p,2.2f),4,77));if(MT[1].k==K_STONE)r.c=mixv(r.c,rgb(0x7f8a5e),g*.45f*cl(n.y+.6f));if(m==2){float u=fabsf(n.x)>.6f?p.z:p.x;float w=mx(fabsf(p.x),fabsf(p.z));if(fabsf(u)>w*.80f&&fabsf(n.y)<.4f)r.c=mul(r.c,1.15f);else if(fabsf(n.y)<.4f)r.c=mul(r.c,.80f);}return r;}
/* 금관 */
D float chul(float x,float y){float d=bx2(x,y-1.25f,.070f,1.28f);for(int i=0;i<3;i++){float b=.62f+i*.66f,w=.31f-.02f*i;d=mn(d,bx2(x,y-b,w,.064f));d=mn(d,bx2(fabsf(x)-w+.02f,y-b-.17f,.064f,.22f));d=mn(d,(fabsf(fabsf(x)-w+.02f)+fabsf(y-b-.40f)-.125f)*.70f);}return mn(d,(fabsf(x)+fabsf(y-2.56f)-.20f)*.70f);}
D float antl(float x,float y){float d=1e9f;static const float P[6][2]={{0,0},{.05f,.7f},{.18f,1.3f},{.2f,1.85f},{.08f,2.35f},{.12f,2.7f}};for(int i=0;i<5;i++)d=mn(d,seg2(x,y,P[i][0],P[i][1],P[i+1][0],P[i+1][1])-.075f);d=mn(d,seg2(x,y,.1f,.95f,-.42f,1.3f)-.065f);d=mn(d,seg2(x,y,-.42f,1.3f,-.46f,1.62f)-.06f);d=mn(d,seg2(x,y,.2f,1.6f,.62f,1.85f)-.065f);d=mn(d,seg2(x,y,.62f,1.85f,.62f,2.15f)-.06f);d=mn(d,(fabsf(x+.46f)+fabsf(y-1.7f)-.13f)*.7f);d=mn(d,(fabsf(x-.62f)+fabsf(y-2.25f)-.13f)*.7f);return mn(d,(fabsf(x-.12f)+fabsf(y-2.8f)-.15f)*.7f);}
D float gogok(V p,float s){p=mul(p,1/s);float a=atan2f(p.y+.30f,p.x-.36f),R_=.47f,b=2.42f,e=4.35f;if(a<0)a+=6.2832f;a=mx(b,mn(e,a));float t=(a-b)/(e-b);V d=sub(p,v3(.36f+R_*cosf(a),-.30f+R_*sinf(a),0));return smin(sqrtf(dot(d,d))-(.235f-.15f*t),sph(p,.255f),.06f)*s;}
D void i_crown(void){mt(1,K_GOLD,0xf6cc6a,0xdda848,1);mt(2,K_GOLD,0xffe08a,0xffe08a,1);mt(3,K_JADE,0x2f9a63,0x7fd0a0,1);}
D R m_crown(V p){R r=R0();float rad=len2(p.x,p.z),a=atan2f(p.x,p.z);const float RR=1.0f;float th=rad-RR;if(rad<RR-.25f||fabsf(th)>.5f){float d=mx(fabsf(th)-.13f,mx(p.y-3.2f,-.65f-p.y));if(d>.1f){r.d=d*.9f;r.m=1;return r;}}
  float u=a*RR,y=p.y;un(&r,mx(fabsf(th)-.016f,fabsf(y-.18f)-.20f),1);un(&r,len2(th,fabsf(y-.18f)-.20f)-.026f,1);
  for(int i=-1;i<=1;i++){float c=i*.86f,d2=chul(u-c,y-.30f);un(&r,ext(d2,th,.012f)*.85f-.004f,1);if(d2<.35f){for(int j=0;j<3;j++){float b=.92f+j*.66f,ww=.31f-.02f*j;for(int q=-1;q<=1;q+=2)un(&r,ell(v3(u-c-q*(ww-.02f),y-b+.02f,th-.05f),.07f,.07f,.014f)*.7f,2);un(&r,gogok(v3(u-c,y-b+.12f,th-.06f),.17f)*.85f,3);}}}
  for(int s=-1;s<=1;s+=2){float c=s*2.02f,d2=antl((u-c)*s,y-.28f);un(&r,ext(d2,th,.012f)*.8f-.004f,1);if(d2<.3f)for(int j=0;j<5;j++)un(&r,ell(v3((u-c)*s-.1f-.02f*j,y-.7f-.42f*j,th-.05f),.055f,.055f,.014f)*.7f,2);}
  {float n=roundf(u/.25f),c=u-n*.25f;un(&r,ell(v3(c,y-.27f,th-.05f),.06f,.06f,.014f)*.7f,2);if((int)n&1)un(&r,gogok(v3(c,y-.10f,th-.055f),.14f)*.85f,3);}
  for(int s=-1;s<=1;s+=2){float c=s*1.40f;V q=v3(u-c,0,th-.05f);if(y<.1f&&fabsf(u-c)<.25f){float lk=fr(y/.115f)-.5f;un(&r,mx(len2(len2(q.x,lk*.115f)-.034f,q.z)-.015f,mx(-.62f-y,y))*.8f,1);un(&r,gogok(v3(q.x+.02f,y+.76f,q.z),.28f)*.85f,3);}}return r;}
/* 금동 귀걸이 */
D void i_ear(void){mt(1,K_GOLD,0xf6cc6a,0xdda848,1);mt(2,K_GOLD,0xffe08a,0xf0c050,1);mt(3,K_JADE,0x2f8f8a,0x8fd8d0,1);}
D float leafh(float x,float y,float s){/* 하트 잎 */x=fabsf(x)/s;y=y/s;float d=mn(len2(x-.42f,y-.35f)-.5f,1);float t=mx(x*.80f-(y+.95f)*.60f,y-.40f);return mn(d,mx(t,-y-.95f))*s*.8f;}
D R m_ear1(V p){R r=R0();un(&r,torz(ry(tr(p,0,1.25f,0),.45f),.46f,.17f),1);un(&r,torz(tr(p,0,.66f,0),.16f,.045f),1);
  un(&r,sph(tr(p,0,.30f,0),.19f),1);{V q=tr(p,0,.30f,0);float a=atan2f(q.x,q.z);float n=roundf(a/.5236f)*.5236f;for(int j=-1;j<=1;j++){float y=j*.10f,w=sqrtf(mx(0,.0361f-y*y));un(&r,sph(tr(q,sinf(n)*w,y,cosf(n)*w),.045f),2);}}un(&r,rcyl(tr(p,0,.06f,0),.11f,.04f,.02f),1);
  for(int k=-1;k<=1;k++){float x=k*.36f,top=-.02f,L=k?.55f:.85f;V q=tr(p,x*.9f,0,k?.08f:0);if(k)un(&r,cap(p,v3(0,.05f,0),v3(x*.9f,-.06f,.08f),.025f),1);float lk=fr(q.y/.13f)-.5f;un(&r,mx(len2(len2(q.x,lk*.13f)-.040f,q.z)-.016f,mx(top-L-q.y,q.y-top))*.8f,1);float s=k?.24f:.38f;V w=ry(tr(q,0,top-L-s*.75f,0),k*.35f);un(&r,ext(leafh(w.x,w.y,s),w.z,.018f)*.8f-.012f,k?2:1);un(&r,sph(tr(q,0,top-L*.5f,0),.07f),3);}return r;}
/* 판갑옷 */
D void i_armor(void){mt(1,K_IRON,0x787d82,0x7a4a30,1);mt(2,K_IRON,0xa0a5a8,0x8a5a3a,1);mt(3,K_CLOTH,0x6a2a22,0,1);}
D float torso(V p,float*w){float y=p.y;float k=.86f+.22f*ss(-.35f,-1.25f,y)+.20f*ss(-.4f,.7f,y);*w=k;return (len2(p.x/1.12f,p.z/.78f)-k)*.74f;}
D R m_armor(V p){R r=R0();float k;float t=torso(p,&k);float row=floorf((p.y+1.25f)/.36f),fy=fr((p.y+1.25f)/.36f);float sh=fabsf(t+.0f*row-.022f*(1-fy))-.035f;float a=mx(sh,mx(p.y-1.22f,-1.25f-p.y));/* 목·팔 */float neck=len2(p.x/.62f,(p.y-1.32f)/.52f)-1;a=mx(a,-neck*.5f);float arm=len2(p.z/.46f,(p.y-.82f)/.55f)-1;a=mx(a,fabsf(p.x)>.6f?-arm*.45f:-9);un(&r,a*.8f,1);
  float an=atan2f(p.x/1.12f,p.z/.78f);float n=roundf(an/.30f)*.30f;V c=v3(sinf(n)*k*1.12f,0,cosf(n)*k*.78f);float yy=(roundf((p.y+1.25f-.05f)/.36f))*.36f-1.20f;if(yy<1.0f&&yy>-1.3f&&neck>.15f&&(fabsf(p.x)<.7f||arm>.1f))un(&r,sph(sub(p,v3(c.x*1.03f,yy,c.z*1.03f)),.052f),2);
  un(&r,mx(fabsf(p.x)-.035f,mx(fabsf(t-.03f)-.035f,mx(p.y-.75f,-1.25f-p.y)))*.8f,2);return r;}
/* 토우 */
D void i_tou(void){mt(1,K_CLAY,0xc08e60,0x94683f,1);mt(2,K_FLAT,0x3a2414,0,1);}
D R m_tou(V p){R r=R0();p.y+=.10f;float d=ell(tr(p,0,-.35f,0),.52f,.72f,.42f);d=smin(d,ell(tr(p,0,.62f,.04f),.36f,.42f,.36f),.10f);d=smin(d,cone(tr(p,0,-1.15f,0),.62f,.46f,.34f)-.03f,.14f);d=smin(d,cap2(p,v3(-.42f,.02f,.05f),v3(-.98f,.22f,.18f),.15f,.13f),.08f);d=smin(d,cap2(p,v3(-.98f,.22f,.18f),v3(-1.06f,.72f,.26f),.13f,.10f),.05f);d=smin(d,cap2(p,v3(.42f,.02f,.05f),v3(.82f,-.38f,.30f),.15f,.12f),.08f);d=smin(d,cap2(p,v3(.82f,-.38f,.30f),v3(.42f,-.52f,.52f),.12f,.10f),.05f);d=smin(d,ell(tr(p,0,.60f,.40f),.06f,.11f,.08f),.05f);d=smin(d,ell(tr(p,0,1.05f,-.05f),.20f,.12f,.2f),.08f);for(int s=-1;s<=1;s+=2){d=smin(d,ell(tr(p,s*.37f,.62f,.0f),.06f,.12f,.09f),.04f);d=smax(d,-ell(tr(p,s*.15f,.70f,.38f),.075f,.045f,.09f),.02f);}d=smax(d,-ell(tr(p,0,.42f,.38f),.11f,.055f,.12f),.02f);d+=.018f*(fb(mul(p,5),3,8)-.5f);un(&r,d*.8f,1);return r;}
/* 덩이쇠 */
D void i_ingot(void){mt(1,K_IRON,0x6e7276,0x8a5232,1);mt(2,K_CLOTH,0xc9a468,0,1);}
D float ingb(V p){float w=.16f+.17f*sq(sq(p.x/1.25f))+.05f*sq(p.x/1.25f);return mx(mx(fabsf(p.x)-1.30f,fabsf(p.z)-w),fabsf(p.y)-.07f)*.85f-.02f;}
D R m_ingot(V p){R r=R0();for(int i=0;i<4;i++){V q=tr(p,0,-.62f+.19f*(i/2)*1.0f,(i&1)?.38f:-.38f);un(&r,ingb(ry(q,.02f*i)),1);}for(int i=0;i<3;i++){V q=tr(p,.05f,-.62f+.19f*(2+i*.98f),i==1?.05f:-.02f);un(&r,ingb(ry(q,i==0?.95f:i==1?.35f:-.45f)),1);}return r;}
/* 쇠도끼 */
D void i_axe(void){mt(1,K_IRON,0x868b90,0x7a4a30,1);mt(2,K_WOOD,0xa87444,0x74481f,1);mt(3,K_CLOTH,0xb89058,0,1);}
D R m_axe(V p){R r=R0();p=rz(p,.55f);un(&r,cap2(p,v3(0,-1.75f,0),v3(0,.95f,0),.125f,.105f)*.95f,2);un(&r,rbox(tr(p,0,.72f,0),.20f,.24f,.19f,.08f),2);{V q=tr(p,.55f,.72f,0);float t=cl((q.x+.6f)/1.35f);float w=mixf(.24f,.52f,t*t),h=mixf(.17f,.012f,t);float d=mx(mx(fabsf(q.y)-w,fabsf(q.z)-h),mx(-.62f-q.x,len2(q.x-.02f,q.y*.75f)-.76f));un(&r,d*.7f-.012f,1);}for(int i=0;i<4;i++)un(&r,tor(tr(p,0,.40f-.06f*i,0),.12f,.032f),3);return r;}
/* 청동검 */
D float slimb(float x,float y){static const float K[][2]={{0,1.9f},{.10f,1.6f},{.17f,.95f},{.18f,.45f},{.115f,.30f},{.115f,.12f},{.20f,.0f},{.22f,-.35f},{.18f,-.62f},{.07f,-.70f},{0,-.70f}};return pl2(fabsf(x),y,K,11);}
D float lutb(float x,float y){static const float K[][2]={{0,1.75f},{.07f,1.45f},{.13f,1.05f},{.27f,.80f},{.17f,.62f},{.16f,.40f},{.26f,.12f},{.38f,-.22f},{.36f,-.48f},{.20f,-.66f},{0,-.68f}};return pl2(fabsf(x),y,K,11);}
D float blade(V p,float d2,float th){float rid=sqrtf(sq(p.x)+sq(p.z*1.0f))-.062f;float h=mx(.0f,mn(th,-d2*.42f));float d=mx(d2,fabsf(p.z)-h)*.72f;return mn(d,mx(rid,d2+.05f));}
D void i_slim(void){mt(1,K_BRONZE,0x6f7a58,0x3f8068,1);mt(2,K_BRONZE,0x8a7444,0x4a7a62,1);}
D R m_hiltT(V p,R r){/* T자 손잡이 */V q=tr(p,0,-1.18f,0);float t=q.y;float w=.10f+.09f*sq(t/.45f);float d=mx(len2(q.x,q.z*1.15f)-w,fabsf(t)-.46f)*.85f;d=mn(d,rbox(tr(p,0,-.70f,0),.34f,.055f,.13f,.03f));d=mn(d,rbox(tr(p,0,-1.62f,0),.36f,.06f,.15f,.04f));d=mn(d,ell(tr(p,0,-1.78f,0),.20f,.13f,.13f));for(int i=0;i<4;i++)d=mn(d,tor(tr(p,0,-1.0f-.12f*i,0),.115f,.022f));un(&r,d,2);return r;}
D R m_slim(V p){R r=R0();p=rz(p,-.62f);un(&r,blade(p,slimb(p.x,p.y),.05f),1);return m_hiltT(p,r);}
D R m_bipa(V p){R r=R0();p=rz(p,-.62f);un(&r,blade(p,lutb(p.x,p.y),.06f),1);return m_hiltT(p,r);}
/* 거푸집 */
D void i_mold(void){mt(1,K_STONE,0xb6a890,0x8f8472,1);mt(2,K_ROCK,0x4a4238,0x2c2620,1);}
D R m_mold(V p){R r=R0();for(int k=0;k<2;k++){V q=k?ry(tr(p,.62f,.0f,-.25f),-.28f):rz(rx(tr(p,-.60f,-.05f,.35f),.10f),.06f);float d=rbox(q,.55f,1.42f,.20f,.06f);d+=.012f*(fb(mul(q,4),2,3)-.5f);float b=lutb(q.x,q.y*1.05f+.25f)-.01f;b=mn(b,bx2(q.x,q.y+1.2f,.10f,.32f));float c=mx(b,.10f-q.z);un(&r,d,1);if(-c*.8f>r.d){r.d=-c*.8f;r.m=2;}if(!k)continue;}return r;}
/* 반달 돌칼 */
D void i_half(void){mt(1,K_STONE,0x8f949a,0x6c7078,1);MT[1].s=1.2f;mt(2,K_CLOTH,0xc9a468,0,1);}
D float halfm(float x,float y){float a=len2(x,y-.55f)-1.42f,b=y-.42f-.06f*sq(x);return mx(a,b);}
D R m_half(V p){R r=R0();p=rx(rz(tr(p,0,-.15f,0),-.12f),-.12f);float h=halfm(p.x,p.y);float e=mx(h,fabsf(p.z)-mn(.10f,.02f-h*.28f))*.8f-.01f;for(int s=-1;s<=1;s+=2)e=smax(e,-(len2(p.x-s*.24f,p.y-.12f)-.085f-.35f*mx(0,fabsf(p.z)-.05f)),.02f);un(&r,e,1);
  /* 끈 */V a=v3(-.24f,.12f,.12f),b=v3(.24f,.12f,.12f);for(int i=0;i<10;i++){float t=i/10.f,u=(i+1)/10.f;V q0=v3(-.24f+.48f*t,.12f+3.4f*t*(1-t),.13f),q1=v3(-.24f+.48f*u,.12f+3.4f*u*(1-u),.13f);un(&r,cap(p,q0,q1,.036f),2);}(void)a;(void)b;return r;}
/* 토기 */
D void i_plain(void){static const float J[][2]={{.46f,-1.35f},{.52f,-1.28f},{.88f,-.80f},{1.10f,-.15f},{1.05f,.45f},{.82f,.88f},{.74f,1.10f},{.86f,1.38f},{.90f,1.42f}};prof(&P0,J,9,.09f,.6f);mt(1,K_CLAY,0xc08256,0x8e5636,1);}
D R m_plain(V p){R r=R0();float w=.02f*(fb(mul(p,2),2,3)-.5f);float d=lathe(p,&P0)*.95f+w;for(int s=-1;s<=1;s+=2){V q=tr(p,s*1.08f,.12f,0);d=smin(d,mx(len2(len2(q.x*1.1f,q.y)-.17f,q.z*.55f)-.055f,-q.x*s-.12f)*.8f,.05f);}un(&r,d,1);return r;}
D M c_plain(int m,V p,V n){M r=base(1,p,n);r.c=mixv(r.c,rgb(0x3a2a22),ss(.55f,.72f,fb(add(mul(p,.9f),v3(2,5,1)),3,61))*.7f);return r;}
D void i_comb(void){static const float J[][2]={{.0f,-1.62f},{.16f,-1.50f},{.48f,-.95f},{.80f,-.25f},{1.02f,.5f},{1.14f,1.15f},{1.18f,1.40f}};prof(&P0,J,7,.09f,.4f);mt(1,K_CLAY,0xbf8656,0x93623c,1);}
D float combg(V p){float a=atan2f(p.x,p.z);float rd=len2(p.x,p.z);float y=p.y;if(y>1.28f)return 0;float row=floorf((y+1.7f)/.30f),f=fr((y+1.7f)/.30f);if(y>.86f){float t=fabsf(fr(a*7+floorf((y)/.14f)*.5f)-.5f);float g=len2(t*rd*.6f/.5f*.28f,(fr(y/.14f)-.5f)*.14f);return ss(.055f,.03f,g);}float N=roundf(12+rd*22);float u=a/6.2832f*N+((int)row&1?f:-f)*1.3f;float g=fabsf(fr(u)-.5f);return ss(.17f,.09f,g)*ss(.0f,.10f,f)*ss(1.0f,.9f,f);}
D R m_comb(V p){R r=R0();float d=lathe(p,&P0)*.95f;if(d<.06f)d+=.020f*combg(p);un(&r,d*.85f,1);return r;}
D M c_comb(int m,V p,V n){M r=base(1,p,n);float rd=len2(p.x,p.z);int in=dot(n,v3(p.x,0,p.z))<0;if(!in)r.c=mul(r.c,1-.55f*combg(p));r.c=mixv(r.c,rgb(0x3a2a22),ss(-.7f,-1.5f,p.y)*.5f);(void)rd;return r;}
/* 갈돌·갈판 */
D void i_grind(void){mt(1,K_STONE,0xb9ad98,0x8d8574,1);mt(2,K_STONE,0xa09a90,0x7a756c,1);mt(3,K_WOOD,0xa8703a,0x7a4a22,3);mt(4,K_CLAY,0x6a4a2c,0x4a3018,2);mt(5,K_CLAY,0xe8d6a8,0xd8c090,3);}
D R m_grind(V p){R r=R0();p.y+=.25f;float y0=-.38f+.20f*sq(p.x/1.4f);float o=len2(p.x/1.55f,p.z/.86f)-1;float d=smax(mx(p.y-(y0+.26f),-.62f+.12f*sq(p.x)-p.y),o*.8f,.14f);d+=.02f*(fb(mul(p,3),3,4)-.5f);un(&r,d*.8f,1);{V q=ry(tr(p,.10f,.17f,.0f),.12f);q=v3(q.z,q.x,q.y);/* 앞뒤로 긴 갈돌 */float c=smax(len2(q.x*0+q.y,q.z)-.24f+.05f*sq(q.x),fabsf(q.x)-.98f,.14f);un(&r,(c+.015f*(fb(mul(p,4),2,9)-.5f))*.85f,2);}
  static const float A[4][3]={{-.85f,.18f,.30f},{-.62f,.10f,-.12f},{-1.05f,.24f,-.06f},{.92f,.18f,.34f}};for(int i=0;i<4;i++){V q=rz(ry(tr(p,A[i][0],A[i][1],A[i][2]),i*1.3f),1.2f+.3f*i);un(&r,ell(q,.10f,.145f,.10f)*.85f,3);un(&r,mx(ell(tr(q,0,.05f,0),.118f,.11f,.118f),-(q.y-.05f))*.8f,4);}
  un(&r,mx(ell(tr(p,.62f,.02f,.42f),.24f,.09f,.18f)+.03f*(fb(mul(p,12),2,3)-.5f),0-9)*.7f,5);return r;}
/* 가락바퀴 */
D void i_spin(void){mt(1,K_CLAY,0xb08a62,0x86623e,1);mt(2,K_WOOD,0xb07c46,0x7e5228,1.5f);mt(3,K_CLOTH,0xf0e8d2,0,1);}
D float wheelg(V p){float a=atan2f(p.x,p.z),rd=len2(p.x,p.z);float N=14,u=fr(a/6.2832f*N)-.5f;float q=(rd-.42f)/.62f;if(q<0||q>1)return 0;float e=fabsf(q-(1-2*fabsf(u)));return ss(.12f,.05f,e);}
D R m_spin(V p){R r=R0();p=rz(rx(p,.12f),-.16f);V q=tr(p,0,-.62f,0);float d=rcyl(q,1.12f,.17f,.10f);d=mx(d,-(len2(q.x,q.z)-.10f));if(q.y>.1f)d+=.02f*wheelg(q);un(&r,d*.9f,1);un(&r,cap2(p,v3(0,-1.25f,0),v3(0,1.75f,0),.085f,.05f),2);{V s=tr(p,0,.28f,0);float w=.10f+.30f*sqrtf(mx(0,1-sq(s.y/.62f)));float t=len2(s.x,s.z)-w-.016f*fabsf(sinf((s.y*26+1.2f*sinf(atan2f(s.x,s.z)))));un(&r,mx(t,fabsf(s.y)-.62f)*.7f,3);}for(int i=0;i<6;i++){float t=i/6.f,u=(i+1)/6.f;un(&r,cap(p,v3(.12f+.9f*t,.80f-.5f*t*t+.9f*t*(1-t)*0-.9f*t,.25f*t),v3(.12f+.9f*u,.80f-.5f*u*u-.9f*u,.25f*u),.022f),3);}return r;}
D M c_spin(int m,V p,V n){M r=base(m,p,n);V q=rz(rx(p,.12f),-.16f);if(m==1&&n.y>.5f)r.c=mul(r.c,1-.6f*wheelg(tr(q,0,-.62f,0)));if(m==3){float s=fr(q.y*13+.6f*sinf(atan2f(q.x,q.z)));r.c=mul(r.c,s<.3f?.62f:1);}return r;}
/* 뼈 낚싯바늘 */
D void i_hook(void){mt(1,K_BONE,0xf0e4c8,0xcdb88e,1);mt(2,K_CLOTH,0x9a7038,0,1);}
D R m_hook(V p){R r=R0();p=rz(tr(p,-.12f,.05f,0),-.18f);float d=cap2(p,v3(.55f,1.45f,0),v3(.55f,-.45f,0),.135f,.165f);for(int i=0;i<9;i++){float a=-i/9.f*PI*1.02f,b=-(i+1)/9.f*PI*1.02f;d=smin(d,cap2(p,v3(-.05f+.60f*cosf(a),-.45f+.68f*sinf(a),0),v3(-.05f+.60f*cosf(b),-.45f+.68f*sinf(b),0),.165f-.008f*i,.165f-.008f*(i+1)),.02f);}d=smin(d,cap2(p,v3(-.65f,-.45f,0),v3(-.70f,.22f,0),.095f,.015f),.02f);d=smin(d,cap2(p,v3(-.67f,-.10f,0),v3(-.36f,-.26f,0),.07f,.015f),.04f);d=smin(d,rcyl(tr(p,.55f,1.45f,0),.21f,.075f,.05f),.04f);d=mx(d,fabsf(p.z)-.13f);d+=.012f*(fb(mul(p,5),2,7)-.5f);un(&r,d*.85f,1);for(int i=0;i<6;i++)un(&r,tor(tr(p,.55f,1.26f-.062f*i,0),.135f,.036f),2);for(int i=0;i<5;i++){float t=i/5.f,u=(i+1)/5.f;un(&r,cap(p,v3(.62f+.55f*t,1.2f+.5f*sinf(t*4),.12f),v3(.62f+.55f*u,1.2f+.5f*sinf(u*4),.12f),.026f),2);}return r;}
/* 뗀석기 */
D float haw(float y){if(y>-.35f){float t=cl((y+.35f)/1.92f);return .98f*powf(1-t,.62f)*(1+.25f*t);}return .98f*sqrtf(mx(0,1-sq(y+.35f)));}
D void i_hand(void){mt(1,K_STONE,0xbfae92,0x8d7c62,1);mt(2,K_STONE,0x9a9488,0x6e6a62,1);}
D R m_hand(V p){R r=R0();p=rz(p,.10f);float t=cl((p.y+1.3f)/2.8f);float w=haw(p.y);float d=len2(p.x/mx(w,.02f),p.z/mx(w*.46f,.02f))-1;d=mx(d*mx(w*.46f,.05f),mx(p.y-1.55f,-1.33f-p.y));for(int i=0;i<30;i++){float y=-1.05f+2.4f*hf(i,1,2),sx=i&1?1:-1,sz=i&2?1:-1;float ww=haw(y);V c=v3(sx*ww*(.55f+.5f*hf(i,2,2)),y,sz*(ww*.46f*.55f+.60f+.05f*hf(i,3,2)));d=smax(d,-(sph(sub(p,c),.62f)),.010f);}d+=.012f*(fb(mul(p,5),3,3)-.5f);(void)t;un(&r,d*.55f,1);return r;}
D M c_flake(int m,V p,V n){M r=base(m,p,n);r.c=mul(r.c,.72f+.5f*cl(.5f+n.z*.3f+n.y*.35f));return r;}
D R m_chop(V p){R r=R0();p=rz(p,2.75f);float d=ell(tr(p,0,-.05f,0),1.35f,1.0f,.72f);for(int i=0;i<8;i++){float x=-1.05f+.30f*i;for(int s=-1;s<=1;s+=2){V c=v3(x+.1f*s,-1.02f-.1f*hf(i,s+3,2),s*(.80f+.12f*hf(i,s+3,1)));d=smax(d,-(sph(sub(p,c),.74f+.08f*hf(i,s,5))),.012f);V c2=v3(x-.12f,-.86f-.12f*hf(i,s+3,7),s*(.62f+.10f*hf(i,s+3,8)));d=smax(d,-(sph(sub(p,c2),.36f+.06f*hf(i,s,9))),.008f);}}d+=.015f*(fb(mul(p,3),3,3)-.5f);un(&r,d*.6f,2);return r;}
D M c_chop(int m,V p,V n){M r=base(2,p,n);p=rz(p,2.75f);float cor=ell(tr(p,0,-.05f,0),1.35f,1.0f,.72f);if(cor<-.035f)r.c=mul(mixv(rgb(0xcfc6b4),rgb(0xa59c8a),fb(mul(p,3),2,5)),.8f+.4f*cl(n.z));return r;}
D void i_point(void){mt(1,K_STONE,0x8a9098,0x5c6068,1.2f);}
D R m_point(V p){R r=R0();p=rz(p,-.30f);static const float K[][2]={{0,1.7f},{.28f,1.05f},{.44f,.30f},{.43f,-.25f},{.20f,-.55f},{.17f,-1.35f},{.08f,-1.55f},{0,-1.55f}};float e=pl2(fabsf(p.x),p.y,K,8);float h=mn(.17f,-e*.55f+.01f)-.03f*fabsf(p.x);float d=mx(e,fabsf(p.z)-mx(h,0));float n=roundf(p.y/.20f);for(int s=-1;s<=1;s+=2){V c=v3(s*.52f,n*.20f+.05f*s,.40f);d=smax(d,-(sph(sub(p,c),.36f)),.01f);c.z=-.40f;d=smax(d,-(sph(sub(p,c),.36f)),.01f);}un(&r,d*.55f,1);return r;}
D void i_scrap(void){mt(1,K_STONE,0xc0ae94,0x927f66,1.1f);}
D R m_scrap(V p){R r=R0();p=rz(p,.35f);float e=len2(p.x/1.25f,(p.y+.1f)/1.05f)-1;e=smax(e,-p.y-.62f,.12f);float h=.30f-.10f*p.y;float d=mx(e*.95f,fabsf(p.z)-h);d=smax(d,-(sph(tr(p,.2f,.9f,1.85f),1.62f)),.03f);d=smax(d,-(sph(tr(p,-.9f,-.2f,1.9f),1.66f)),.03f);d=smax(d,-(sph(tr(p,.9f,-.6f,1.9f),1.66f)),.03f);float a=atan2f(p.y+.1f,p.x/1.19f);for(int k=-1;k<=1;k++){float n=(roundf(a/.21f)+k)*.21f;if(n<-.5f||n>PI+.5f)continue;V c=v3(cosf(n)*1.42f,sinf(n)*1.20f-.1f,.42f);d=smax(d,-(sph(sub(p,c),.40f)),.008f);}d+=.01f*(fb(mul(p,5),2,3)-.5f);un(&r,d*.55f,1);return r;}
/* 화석 판 */
D float slab(V p,int s){float a=atan2f(p.y,p.x);float o=bx2(p.x,p.y,1.02f,.98f)-.30f+.16f*(n2(a*1.7f+9,s,3)-.5f)+.06f*(n2(a*6+20,s,4)-.5f);float f=.05f*(fb(v3(p.x*2.2f,p.y*2.2f,s),3,s)-.5f);return smax(o,fabsf(p.z+.12f)-.26f+f+.5f*mx(0,o+.12f),.05f);}
#define SF .14f /* 판 윗면 z */
D void slabm(int a,int b){mt(1,K_STONE,a,b,1);}
D void i_foot(void){slabm(0xa3917a,0x7d6c58);}
D float toe(float x,float y){float d=1e9f;d=mn(d,seg2(x,y,0,-.55f,0,.75f)-.17f+.10f*cl(y));d=mn(d,seg2(x,y,0,-.35f,-.62f,.38f)-.15f+.06f*cl(-x));d=mn(d,seg2(x,y,0,-.35f,.62f,.38f)-.15f+.06f*cl(x));d=smin(d,len2(x,y+.52f)-.30f,.10f);d=mn(d,seg2(x,y,0,.75f,.02f,1.0f)-.035f);d=mn(d,seg2(x,y,-.62f,.38f,-.76f,.58f)-.032f);return mn(d,seg2(x,y,.62f,.38f,.76f,.58f)-.032f);}
D R m_foot(V p){R r=R0();float t=toe(p.x,p.y),d=slab(p,2);d=smax(d,-mx(t+.0f,SF-.16f-p.z+.10f*ss(-.12f,.02f,t)),.05f);d=smin(d,mx(fabsf(t-.07f)-.05f,fabsf(p.z-SF)-.02f),.06f);un(&r,d*.75f,1);return r;}
D M c_foot(int m,V p,V n){M r=base(1,p,n);float t=toe(p.x,p.y);r.c=mul(r.c,mixf(.42f,1,ss(-.10f,.03f,t)));r.c=mixv(r.c,rgb(0x7a4e34),ss(.6f,.75f,fb(mul(p,2),3,9))*.35f);return r;}
D void i_egg(void){mt(1,K_STONE,0x9a8468,0x6c5a44,1);mt(2,K_BONE,0xd9c6a0,0xa8906a,1);mt(3,K_ROCK,0x4a3c2e,0x2c241c,1);}
D const float EG[5][5]={{-.62f,-.22f,.30f,.25f,.44f},{.42f,-.20f,.46f,-.35f,.46f},{-.10f,.22f,-.22f,.10f,.50f},{.86f,.02f,-.30f,-.55f,.42f},{-.98f,.0f,-.42f,.6f,.40f}};
D float eggn(V p,int i){V q=rz(tr(p,EG[i][0],EG[i][1],EG[i][2]),EG[i][3]);float s=EG[i][4];return ell(q,s*(1-.12f*q.y/s),s*1.30f,s*(1-.12f*q.y/s));}
D R m_egg(V p){R r=R0();float g=ell(tr(p,0,-.75f,0),1.55f,.52f,1.15f)+.16f*(fb(mul(p,2.4f),4,5)-.5f);un(&r,g*.7f,1);for(int i=0;i<5;i++){float d=eggn(p,i);if(d<.05f){float id;float k=vor(atan2f(p.x-EG[i][0],p.z-EG[i][2])*2.6f,p.y*4,i*3+1,&id);d+=.018f*ss(.05f,.0f,k);if(i==2){d=mx(d,-sph(tr(p,.12f,.78f,.05f),.27f+.05f*sinf(p.x*20)));}}un(&r,d*.75f,2);}return r;}
D M c_egg(int m,V p,V n){M r=base(m,p,n);if(m==2){for(int i=0;i<5;i++)if(fabsf(eggn(p,i))<.05f){float id;float k=vor(atan2f(p.x-EG[i][0],p.z-EG[i][2])*2.6f,p.y*4,i*3+1,&id);r.c=mul(r.c,mixf(.42f,1,ss(.0f,.07f,k)));}if(n3(mul(p,18),4)>.72f)r.c=mul(r.c,.75f);}return r;}
D void i_tooth(void){slabm(0x94806a,0x6e5e4e);mt(2,K_BONE,0xf2e8d0,0xc0a274,1);}
D float toothd(V p){float d=1e9f;for(int i=0;i<8;i++){float t=i/8.f,u=(i+1)/8.f;float a=1.25f-1.35f*t,b=1.25f-1.35f*u;V A=v3(-1.05f+1.35f*cosf(a)*.95f,-.55f+1.5f*sinf(a)*.95f+0*t,SF+.05f),B=v3(-1.05f+1.35f*cosf(b)*.95f,-.55f+1.5f*sinf(b)*.95f,SF+.05f);d=smin(d,cap2(p,A,B,.30f*(1-t)+.02f,.30f*(1-u)+.02f),.02f);}return d;}
D R m_tooth(V p){R r=R0();V q=v3(p.x,-p.y,p.z);q=rz(q,.35f);float t=toothd(tr(q,.15f,.10f,0));float d=slab(p,5);d=smin(d,mx(fabsf(t-.02f)-.05f,p.z-SF-.05f),.08f);un(&r,d*.75f,1);un(&r,t*.85f,2);return r;}
D M c_tooth(int m,V p,V n){M r=base(m,p,n);if(m==2){V q=v3(p.x,-p.y,p.z);q=rz(q,.35f);float y=q.x-.15f;r.c=mixv(r.c,rgb(0x7a5636),ss(-.05f,-.75f,y)*.75f);r.co=.7f;r.ro=.25f;r.c=mul(r.c,.86f+.2f*fr(atan2f(q.y,q.x+.9f)*22));}return r;}
D void i_bone(void){slabm(0x8d7a64,0x675848);mt(2,K_BONE,0xe6d4ae,0xb0905e,1);}
D float boned(V p){p=rz(p,.72f);float d=cap2(p,v3(0,-.85f,SF+.06f),v3(0,.85f,SF+.06f),.155f,.15f)-.05f*sq(cl(fabsf(p.y)-.3f));for(int s=-1;s<=1;s+=2){d=smin(d,sph(tr(p,s*.19f,-1.0f,SF+.06f),.235f),.10f);}d=smin(d,sph(tr(p,-.24f,1.02f,SF+.08f),.26f),.10f);d=smin(d,sph(tr(p,.22f,.94f,SF+.02f),.19f),.12f);return d+.02f*(fb(mul(p,5),3,2)-.5f);}
D R m_bone(V p){R r=R0();float b=boned(p),d=slab(p,7);d=smin(d,mx(fabsf(b-.03f)-.05f,p.z-SF-.04f),.08f);un(&r,d*.75f,1);un(&r,b*.8f,2);return r;}
D M c_bone(int m,V p,V n){M r=base(m,p,n);if(m==2){float id;float k=vor(p.x*5,p.y*5,3,&id);r.c=mul(r.c,mixf(.6f,1,ss(0,.05f,k)));}return r;}
/* 금괴 · 은화 */
D void i_bar(void){G4[0]=gi("純");G4[1]=gi("金");mt(1,K_GOLD,0xf8cf62,0xe0a838,1);}
D float barr(V p){float t=(p.y+.22f)/.44f;float w=mixf(.90f,.76f,t),z=mixf(.44f,.32f,t);float d=mx(mx((fabsf(p.x)-w)*.95f,(fabsf(p.z)-z)*.95f),fabsf(p.y)-.22f);d=smax(d,-9,.02f)-.025f;return d;}
D float bargl(V p){return mn(glyph(G4[0],(p.x+.22f)/.40f,-p.z/.40f),glyph(G4[1],(p.x-.22f)/.40f,-p.z/.40f));}
D V barq(V p,int i){return i==0?ry(tr(p,-.30f,-.50f,.52f),.06f):i==1?ry(tr(p,.10f,-.50f,-.46f),-.05f):ry(tr(p,.0f,.0f,.0f),.30f);}
D R m_bar(V p){R r=R0();for(int i=0;i<3;i++){V q=barq(p,i);float d=barr(q);if(q.y>.18f&&d<.06f)d+=.03f*ss(.012f,-.012f,bargl(q));un(&r,d*.85f,1);}return r;}
D M c_bar(int m,V p,V n){M r=base(1,p,n);for(int i=0;i<3;i++){V q=barq(p,i);if(n.y>.8f&&fabsf(barr(q))<.05f&&bargl(q)<.0f)r.c=mul(r.c,.38f);}return r;}
D void i_silv(void){mt(1,K_SILVER,0xdfe4e8,0x8a9298,1);mt(2,K_CLOTH,0x8a5a30,0,1);G4[0]=gi("銀");G4[1]=gi("寶");}
D float scoin(V p,float*e){float a=len2(p.x,p.y);float g=glyph(G4[0],p.x/.62f,p.y/.62f);float b=fabsf(fr(atan2f(p.y,p.x)/6.2832f*28)-.5f);float k=mx(ss(.62f,.64f,a),ss(.02f,-.012f,g));k=mx(k,ss(.12f,.06f,len2((b-.0f)*.12f*1.0f,a-.53f)*2.4f));*e=k;return mx(a-.72f,fabsf(p.z)-.05f-.022f*k)*.8f-.008f;}
D V sq_(V p,int i){if(i<6)return v3(p.x+.42f+.05f*sinf(i*2.3f),p.z+.12f-.04f*cosf(i*3.1f),p.y+.86f-.155f*i);if(i==6)return rx(ry(tr(p,.52f,-.22f,.42f),-.25f),.42f);if(i==7)return rx(ry(tr(p,.95f,-.55f,.05f),-.7f),.75f);return rz(rx(tr(p,.10f,-.80f,.92f),1.35f),.5f);}
D R m_silv(V p){R r=R0();float e;for(int i=0;i<9;i++)un(&r,scoin(sq_(p,i),&e),1);return r;}
D M c_silv(int m,V p,V n){M r=base(1,p,n);float e;for(int i=0;i<9;i++)if(fabsf(scoin(sq_(p,i),&e))<.012f){r.c=mul(r.c,mixf(.42f,1.05f,e));break;}return r;}
/* 청자 대접 */
D void i_cargo(void){static const float J[][2]={{.42f,-.62f},{.44f,-.50f},{.52f,-.44f},{1.02f,-.18f},{1.34f,.26f},{1.45f,.56f}};prof(&P0,J,6,.06f,.35f);mt(1,K_GLAZE,0x9fcab4,0x78ac96,1);mt(2,K_CLAY,0xd8d2c0,0xa89e88,2);}
D float lotus(float x,float z){float a=atan2f(x,z),d=len2(x,z);float N=8,u=fr(a/6.2832f*N)-.5f;float e=d-(.36f+.50f*(1-4*u*u*.55f)*1.0f);float g=ss(.035f,.012f,fabsf(e));g=mx(g,ss(.03f,.01f,fabsf(fabsf(u)-.5f)*d)*(d>.30f&&d<.62f));g=mx(g,ss(.03f,.012f,fabsf(d-.30f)));g=mx(g,ss(.03f,.012f,fabsf(d-1.18f)));return g;}
D R m_cargo(V p){R r=R0();float a=atan2f(p.x,p.z);float w=1+.012f*cosf(a*10)*cl(p.y+.3f);un(&r,lathe(v3(p.x*w,p.y,p.z*w),&P0)*.93f,1);static const float B[5][3]={{1.05f,-.12f,.42f},{1.16f,.10f,.48f},{.90f,-.24f,.58f},{1.22f,.02f,.22f},{.98f,.02f,.74f}};for(int i=0;i<5;i++){V c=v3(B[i][0],B[i][1],B[i][2]);V q=sub(p,c);float d=sph(q,.10f+.02f*(i%3))+.03f*(fb(mul(p,14),2,i)-.5f);d=smax(d,-sph(sub(q,mul(nrm(c),.11f)),.05f),.02f);un(&r,d*.7f,2);}return r;}
D M c_cargo(int m,V p,V n){M r=base(m,p,n);if(m==1){int in=n.y>.25f;if(in)r.c=mul(r.c,1-.42f*lotus(p.x,p.z));else{float a=atan2f(p.x,p.z);r.c=mul(r.c,.84f+.18f*cosf(a*10));}if(p.y<-.58f)r.c=rgb(0x9a6a48);float id,c=vor(p.x*7,p.z*7+p.y*7,3,&id);r.c=mul(r.c,mixf(.9f,1,ss(0,.03f,c)));}return r;}
/* 닻돌 */
D void i_anch(void){mt(1,K_STONE,0x8f8e88,0x66675f,1);mt(2,K_CLOTH,0xc09a5e,0,1);mt(3,K_WOOD,0x8a6540,0x5a3d22,1);mt(4,K_CLAY,0xd8d2c0,0xa89e88,2);}
D R m_anch(V p){R r=R0();p=rz(p,.10f);float x=p.x;float w=mixf(.40f,.26f,sq(x/1.65f)),h=mixf(.30f,.20f,sq(x/1.65f));float d=mx(mx(fabsf(p.y+.25f)-w,fabsf(p.z)-h),fabsf(x)-1.62f);d=d*.9f-.05f;d=smax(d,-mx(fabsf(x)-.17f,-(mx(fabsf(p.y+.25f)-w+.05f,fabsf(p.z)-h+.05f))),.03f);d+=.03f*(fb(mul(p,3),3,2)-.5f);un(&r,d*.8f,1);
  un(&r,rbox(tr(p,0,.25f,-.36f),.10f,1.25f,.085f,.03f),3);for(int i=0;i<4;i++){float X=x+.12f-.08f*i;float b=bx2(p.y+.25f,p.z+.06f,w+.02f,h+.12f)-.03f;un(&r,len2(b,X)-.042f,2);}for(int i=0;i<9;i++){float t=i/9.f,u=(i+1)/9.f;un(&r,cap(p,v3(.05f+.75f*sinf(t*2.6f),1.35f-.2f*t-.9f*t*t+.0f,-.2f+.4f*t),v3(.05f+.75f*sinf(u*2.6f),1.35f-.2f*u-.9f*u*u,-.2f+.4f*u),.05f),2);}for(int i=0;i<3;i++)un(&r,tor(tr(p,0,1.30f-.08f*i,-.36f),.13f,.045f),2);
  static const float B[4][2]={{-1.1f,-.10f},{-1.25f,-.28f},{1.2f,-.22f},{-.95f,-.34f}};for(int i=0;i<4;i++){V q=tr(p,B[i][0],B[i][1],.27f);un(&r,smax(sph(q,.09f),-sph(tr(q,0,0,.09f),.05f),.02f)*.7f,4);}return r;}
D M c_rope(int m,V p,V n){M r=base(m,p,n);if(MT[m].k==K_CLOTH)r.c=mul(r.c,.62f+.5f*fr((p.x+p.y*1.3f+p.z)*11));return r;}
/* 우산국 토기 */
D void i_usan(void){static const float J[][2]={{.72f,-1.45f},{.70f,-1.38f},{.46f,-1.02f},{.42f,-.92f},{.80f,-.62f},{1.05f,-.12f},{.96f,.28f},{.58f,.60f},{.46f,.86f},{.56f,1.28f},{.62f,1.36f}};prof(&P0,J,11,.07f,.75f);mt(1,K_CLAY,0x9a7a5c,0x5f5248,1);}
D R m_usan(V p){R r=R0();float a=atan2f(p.x,p.z);float d=lathe(p,&P0)*.95f;d=mn(d,tor(tr(p,0,.42f,0),.80f,.028f));d=mn(d,tor(tr(p,0,1.0f,0),.50f,.026f));float u=(fr(a/6.2832f*6)-.5f)*6.2832f/6*.55f;d=mx(d,-mx(bx2(u,p.y+1.18f,.075f,.10f),len2(p.x,p.z)-1));un(&r,d,1);return r;}
D M c_usan(int m,V p,V n){M r=base(1,p,n);float a=atan2f(p.x,p.z),y=p.y,g=0;if(y>.02f&&y<.40f){float u=fr(a/6.2832f*20)-.5f;g=ss(.10f,.04f,fabsf((y-.05f)/.32f-(1-2*fabsf(u))));}if(y>.62f&&y<.96f)g=ss(.35f,.2f,fabsf(fr(a*5+sinf(y*30)*.5f)-.5f));r.c=mul(r.c,1-.5f*g);r.c=mixv(r.c,rgb(0x8a8f7a),ss(.55f,.7f,fb(mul(p,1.8f),3,3))*cl(n.y)*.8f);r.co=.2f;return r;}
/* 삼엽충 */
D void i_trilo(void){slabm(0x8d8272,0x665d50);mt(2,K_STONE,0x5a4a3a,0x33291f,1.6f);MT[2].k=K_BONE;}
D float trih(float x,float y){/* 높이 0..1, 밖이면 음수 */float Y=y/1.02f;float w=.74f*sqrtf(mx(0,1-sq(sq(Y))*.9f))*(y<0?1-.38f*sq(Y):1);float ax=fabsf(x);if(ax>w||fabsf(Y)>1)return -1;float q=ax/w;float ax_=.32f-.10f*cl(-y);float h;float lobe=ax/w<ax_?sqrtf(1-sq(q/ax_))*.42f+.62f:.62f*sqrtf(mx(0,1-sq((q-ax_)/(1-ax_))))+.08f;h=lobe;if(y<.42f&&y>-.62f){float s=y*9.5f+(q>ax_?(q-ax_)*2.2f:0);h-=.26f*ss(.34f,.05f,fabsf(fr(s)-.5f)*0+fr(s))+.0f;h-=.20f*ss(.7f,1,fr(s));}else if(y>=.42f){float g=len2(x/.30f,(y-.66f)/.27f);h=mx(.30f*sqrtf(mx(0,1-q*q))+.22f,g<1?.98f*sqrtf(1-g*g*.8f)+.1f:0);for(int k=0;k<3;k++)if(g<1)h-=.18f*ss(.03f,.008f,fabsf(y-.55f-.11f*k))*ss(.06f,.14f,ax);float e=len2((ax-.44f)/.13f,(y-.60f)/.17f);if(e<1)h=mx(h,.62f+.42f*sqrtf(1-e*e));}else{h-=.12f*ss(.6f,1,fr(y*16));}return mx(.03f,h);}
D R m_trilo(V p){R r=R0();V q=rz(p,-.22f);float d=slab(p,9);float h=trih(q.x,q.y);un(&r,d*.75f,1);float g=len2(q.x/.80f,q.y/1.08f)-1;if(g<.15f){if(h>=0)un(&r,mx(p.z-SF-.02f-.27f*h,-p.z+.0f)*.42f,2);else un(&r,mx(g*.7f,p.z-SF-.02f)*.6f+.02f,1);for(int s=-1;s<=1;s+=2)un(&r,cap2(q,v3(s*.60f,.42f,SF+.03f),v3(s*.88f,-.42f,SF+.03f),.055f,.015f),2);}else un(&r,mx(g*.7f,p.z-SF-.33f)*.8f+.03f,1);return r;}
D M c_trilo(int m,V p,V n){M r=base(m,p,n);if(m==2){r.co=.5f;r.ro=.35f;V q=rz(p,-.22f);r.c=mul(r.c,1.0f+.9f*cl((p.z-SF)*2.6f));(void)q;}return r;}
/* 갑주어 */
D void i_fish(void){slabm(0x9a8c78,0x726655);mt(2,K_BONE,0x6a5a48,0x3c3026,1.4f);}
D float fishh(float x,float y,int*t){/* 머리 왼쪽 */*t=0;float h=-1;float hd=len2((x+.50f)/.62f,y/.50f);if(x<.12f&&hd<1){h=.95f*sqrtf(1-hd*hd*.85f);*t=1;float id,k=vor(x*3.4f+3,y*3.6f,5,&id);h-=.16f*ss(.10f,.02f,k);float e=len2(x+.78f,y-.10f);if(e<.115f)h=e<.065f?.5f:1.05f;if(seg2(x,y,-1.10f,-.10f,-.72f,-.20f)<.022f)h-=.25f;}float w=.42f*(1-ss(.0f,1.12f,x)*.80f);if(x>=.02f&&x<.95f&&fabsf(y)<w){float b=.62f*sqrtf(1-sq(y/w));int i=floorf(x/.085f);float u=fr(x/.085f),v=fr(y/.085f+(i&1)*.5f)-.5f;b-=.15f*ss(.35f,.5f,len2(u-.35f,v)*.9f);if(b>h){h=b;*t=2;}}
  if(x>.80f&&x<1.22f){float s=(x-.80f)/.42f,W=.08f+.42f*s,in=x>1.0f?(x-1.0f)*1.2f:0;if(fabsf(y)<W&&fabsf(y)>in*.9f-.02f){float b=.26f-.08f*ss(.3f,.5f,fabsf(fr(atan2f(y,x-.7f)*9)-.5f));if(b>h){h=b;*t=3;}}}
  for(int k=0;k<2;k++){float X=x-(k?.42f:.30f),Y=(k?-1:1)*y-.30f;if(X>-.0f&&X<.38f&&Y>0&&Y<.36f-.55f*fabsf(X-.12f)){float b=.24f-.08f*ss(.3f,.5f,fabsf(fr(X*14+Y*4)-.5f));if(b>h){h=b;*t=3;}}}return h;}
D R m_fish(V p){R r=R0();float d=slab(p,12);un(&r,d*.75f,1);V q=rz(p,-.10f);int t;float h=fishh(q.x*.98f,q.y,&t);float g=bx2(q.x,q.y,1.2f,.70f);if(g<.1f){if(h>0)un(&r,mx(p.z-SF-.01f-.22f*h,-p.z)*.40f,2);else un(&r,mx(p.z-SF-.02f,0)*.4f+.012f,1);}else un(&r,mx(g,p.z-SF-.26f)*.8f+.02f,1);return r;}
D M c_fish(int m,V p,V n){M r=base(m,p,n);if(m==2){V q=rz(p,-.10f);int t;float h=fishh(q.x*.98f,q.y,&t);r.co=.45f;r.ro=.35f;r.c=mul(r.c,.55f+1.1f*cl(h));if(len2(q.x*.98f+.78f,q.y-.10f)<.062f)r.c=rgb(0x14100c);}return r;}
/* 바다나리 · 고사리 */
D void i_crin(void){slabm(0x9c917e,0x746a5a);mt(2,K_BONE,0xd9c7a0,0x9a8258,1.4f);}
D float crinh(float x,float y){float h=-1;/* 줄기 */if(y<.12f&&y>-1.15f){float cx=.10f*sinf(y*2.2f+.8f)-.03f;float w=.085f,d=fabsf(x-cx);if(d<w)h=.62f*sqrtf(1-sq(d/w))-.22f*ss(.62f,.9f,fr(y*13));}float c=len2(x/.19f,(y-.18f)/.17f);if(c<1)h=mx(h,.9f*sqrtf(1-c*c)-.15f*ss(.3f,.45f,fabsf(fr(x*11)-.5f)));for(int i=0;i<9;i++){float a=(i-4)*.155f,b=a*1.9f;float t=(y-.26f)/.92f;if(t<0||t>1)continue;float X=(a*.75f*t+(b-a*.75f)*.5f*t*t*1.35f)*.95f+.012f*sinf(t*18+i);float w=.050f*(1-.55f*t),d=fabsf(x-X);if(d<w)h=mx(h,.72f*sqrtf(1-sq(d/w))-.2f*ss(.55f,.9f,fr(y*19)));else if(d<.085f){float s=fr(y*22+d*7);if(s<.34f)h=mx(h,.30f);}}return h;}
D R m_crin(V p){R r=R0();un(&r,slab(p,15)*.75f,1);float h=crinh(p.x,p.y);float g=bx2(p.x,p.y,.95f,1.2f);if(g<.1f){if(h>0)un(&r,mx(p.z-SF-.01f-.16f*h,-p.z)*.38f,2);else un(&r,mx(p.z-SF-.015f,0)*.4f+.01f,1);}else un(&r,mx(g,p.z-SF-.2f)*.8f+.02f,1);return r;}
D M c_relief(int m,V p,V n){M r=base(m,p,n);if(m==2){r.co=.35f;r.c=mul(r.c,.62f+.7f*cl((p.z-SF)*7));}return r;}
D void i_fern(void){slabm(0x9f9686,0x7a7264);mt(2,K_BONE,0x4a5a38,0x26301e,1.4f);}
D float fernh(float x,float y){float t=(y+1.05f)/2.1f;if(t<0||t>1)return -1;float h=-1;float cx=.22f*sinf(t*1.9f-.4f);float X=x-cx,ax=fabsf(X);if(ax<.032f*(1-.5f*t))h=.75f;float L=.78f*sinf(PI*mn(1,.12f+t*.93f))*(1-.25f*t);if(ax<L&&t>.06f){float s=(y-ax*.55f)/.135f+(X>0?0:.5f);float f=fr(s)-.5f;float w=.40f*(1-powf(ax/L,2.2f))*(.75f+.25f*cosf(ax*44))+.05f;if(fabsf(f)<w){float v=.55f*sqrtf(1-sq(f/w))+.12f;if(fabsf(f)<.05f)v-=.18f;h=mx(h,v);}}return h;}
D R m_fern(V p){R r=R0();un(&r,slab(p,18)*.75f,1);V q=rz(p,.32f);float h=fernh(q.x,q.y);float g=bx2(q.x,q.y,.95f,1.12f);if(g<.1f){if(h>0)un(&r,mx(p.z-SF-.008f-.10f*h,-p.z)*.40f,2);else un(&r,mx(p.z-SF-.012f,0)*.4f+.01f,1);}else un(&r,mx(g,p.z-SF-.14f)*.8f+.02f,1);return r;}
D M c_fern(int m,V p,V n){M r=base(m,p,n);if(m==2){r.co=.3f;r.c=mul(r.c,.8f+.9f*cl((p.z-SF)*9));}return r;}
/* 스트로마톨라이트 */
D void i_strom(void){mt(1,K_STONE,0xb59a78,0x8f7658,1);}
D float strd(V p){float d=1e9f;static const float C[4][4]={{-.62f,-.05f,.05f,.92f},{.58f,-.10f,-.05f,.84f},{.0f,.10f,-.50f,.80f},{.05f,-.45f,.45f,.66f}};for(int i=0;i<4;i++)d=smin(d,ell(tr(p,C[i][0],C[i][1]-.55f,C[i][2]),C[i][3],C[i][3]*1.55f,C[i][3]),.10f);return d;}
D R m_strom(V p){R r=R0();float s=strd(p);float d=mx(s+.05f*(fb(mul(p,3),3,3)-.5f),-1.05f-p.y);d=mx(d,(p.z-.42f+.03f*(n2(p.x*4,p.y*4,3)-.5f)));d+=.012f*sinf(s*60)*ss(-.02f,.02f,p.z-.36f);un(&r,d*.7f,1);return r;}
D M c_strom(int m,V p,V n){M r=base(1,p,n);if(p.z>.36f){float s=strd(p)+.05f*(fb(mul(p,4),3,8)-.5f);float k=fr(s*8.5f);V c=mixv(rgb(0xe6d2ac),rgb(0x7e5a3a),ss(.25f,.75f,fabsf(k-.5f)*2));int j=(int)floorf(s*8.5f);if(j%3==0)c=mul(c,.72f);r.c=mul(c,.85f+.3f*fb(mul(p,12),2,3));r.co=.35f;r.ro=.4f;}return r;}
/* 호상철광층 */
D void i_bif(void){mt(1,K_STONE,0x9a4a34,0x7a3626,1);}
D R m_bif(V p){R r=R0();V q=ry(p,.0f);float o=mx(fabsf(q.x)-1.18f+.10f*(n2(q.y*3,q.z*3,2)-.5f),fabsf(q.z)-.82f+.10f*(n2(q.x*3,q.y*3,5)-.5f));float d=smax(o,fabsf(q.y)-.92f+.12f*(fb(v3(q.x*1.5f,q.z*1.5f,1),3,3)-.5f),.05f);float w=q.y+.07f*sinf(q.x*2.6f+q.z*1.2f)+.05f*n2(q.x*3,q.z*3,7);d+=.012f*sinf(w*30);un(&r,d*.75f,1);return r;}
D M c_bif(int m,V p,V n){M r=base(1,p,n);float w=p.y+.07f*sinf(p.x*2.6f+p.z*1.2f)+.05f*n2(p.x*3,p.z*3,7)+.02f*fb(mul(p,5),2,3);float k=fr(w*3.4f);int j=(int)floorf(w*3.4f+20);float b=fb(mul(p,13),3,9);if(k<.46f){r.c=mul(rgb(j&1?0x4a4e56:0x666b74),.8f+.4f*b);r.me=.75f;r.ro=.34f;}else{r.c=mul(rgb(j&1?0xb04a30:0xc8694a),.75f+.5f*b);if(fr(w*17)<.2f)r.c=mul(r.c,.7f);}return r;}
/* 지르콘 */
D void i_zirc(void){mt(1,K_CRYS,0xd8582a,0xffb070,1);mt(2,K_STONE,0x9a9288,0x6c665e,1);}
D float zcr(V p,float w,float h){float q=mx(fabsf(p.x),fabsf(p.z))-w;float py=(fabsf(p.y)-h)+(mx(fabsf(p.x),fabsf(p.z)))*1.05f-0;float b=(fabsf(p.x)+fabsf(p.z))*.7071f-w*1.22f;return mx(mx(q,b),(py-w*.35f)*.69f)-.012f;}
D R m_zirc(V p){R r=R0();un(&r,zcr(ry(rz(tr(p,.02f,.22f,0),-.14f),.55f),.46f,1.10f),1);un(&r,zcr(ry(rz(tr(p,-.78f,-.42f,.18f),.42f),.2f),.24f,.52f),1);un(&r,zcr(ry(rz(tr(p,.74f,-.52f,.25f),-.55f),.9f),.21f,.42f),1);float g=ell(tr(p,0,-1.08f,0),1.25f,.42f,.85f)+.22f*(fb(mul(p,2.6f),4,3)-.5f);un(&r,g*.65f,2);return r;}
D M c_zirc(int m,V p,V n){M r=base(m,p,n);if(m==1){float f=.5f+.5f*dot(n,nrm(v3(-.5f,.4f,.7f)));r.c=mixv(rgb(0x8a200c),rgb(0xff9450),f*f*f);float in=fb(add(mul(p,5),mul(n,2)),3,4);r.c=mul(r.c,.6f+.7f*in);r.em=.16f;}return r;}
/* 운석 */
D void i_mete(void){mt(1,K_IRON,0x5a544e,0x6a4a34,1);mt(2,K_SILVER,0xc6ccd2,0x7a828a,1);}
D R m_mete(V p){R r=R0();float d=ell(p,1.35f,1.12f,1.05f)+.35f*(fb(mul(p,1.3f),3,7)-.5f);if(d<.4f)for(int i=0;i<16;i++){float a=i*2.4f,y=1-2*(i+.5f)/16,w=sqrtf(1-y*y);V c=mul(v3(cosf(a)*w*1.35f,y*1.12f,sinf(a)*w*1.05f),1.10f);d=smax(d,-(sph(sub(p,c),.24f+.14f*hf(i,3,3))),.09f);}V n=nrm(v3(.42f,.28f,.80f));float k=dot(p,n)-.70f;un(&r,d*.6f,1);if(k>r.d){r.d=k;r.m=2;}return r;}
D M c_mete(int m,V p,V n){M r=base(m,p,n);if(m==2){V a=nrm(crs(n,v3(0,1,0))),b=crs(n,a);float u=dot(p,a),v=dot(p,b);float g=0;for(int i=0;i<3;i++){float t=i*1.047f+.3f,s=(u*cosf(t)+v*sinf(t))*6.5f,w=(-u*sinf(t)+v*cosf(t))*1.3f;float j=floorf(s);float on=hf((int)j,(int)floorf(w+hf((int)j,i,9)*3),i+3);if(on>.42f)g=mx(g,ss(.20f,.12f,fabsf(fr(s)-.5f))*(.5f+.5f*on));}r.c=mul(mixv(rgb(0x7c858e),rgb(0xeef2f6),g),1);r.ro=.22f+.1f*g;}return r;}
/* 잔무늬 청동 거울: 삼각형 안에 가는 줄, 고리 두 개 */
D void i_krmir(void){mt(1,K_BRONZE,0x8a7c50,0x4a8068,1);}
D float krmh(float x,float y){float rd=len2(x,y),an=atan2f(y,x),ln=1;if(rd>1.40f)return 1;static const float R3[4]={0,.62f,1.02f,1.40f};int z=rd<.62f?0:rd<1.02f?1:2;if(z==0){float U=x/.155f,W=y/.155f,fx=fr(U),fy=fr(W);float s=fabsf(fx-fy);ln=fabsf(fr(s*4+.5f)-.5f)*2;if(mn(mn(fx,1-fx),mn(fy,1-fy))<.07f||s<.06f)ln=0;}else{float N=z==1?24:36,q=(rd-R3[z])/(R3[z+1]-R3[z]),qq=q*2,fq=fr(qq);float u=an/6.2832f*N+(((int)qq)&1)*.5f,fu=fr(u),t=1-fabsf(fu-.5f)*2;float s=fq<t?t-fq:fq-t;ln=fabsf(fr(s*3.5f+.5f)-.5f)*2;if(fabsf(fq-t)<.11f||fq<.06f||fq>.94f)ln=0;}if(fabsf(rd-.62f)<.025f||fabsf(rd-1.02f)<.025f)ln=0;return 1-ss(.25f,.6f,ln);}
D R m_krmir(V p){R r=R0();float a=len2(p.x,p.y);float d=mx(a-1.5f,fabsf(p.z)-.045f);if(p.z>0&&a<1.42f)d-=.016f*krmh(p.x,p.y);un(&r,d*.8f,1);un(&r,len2(a-1.45f,p.z-.045f)-.065f,1);for(int s=-1;s<=1;s+=2){V q=tr(p,s*.20f,.36f,.06f);un(&r,(sqrtf(sq(len2(q.y,q.z)-.10f)+sq(q.x)*.45f)-.045f)*.75f,1);}return r;}
D M c_krmir(int m,V p,V n){M r=base(1,p,n);if(p.z>.03f&&len2(p.x,p.y)<1.4f&&p.z<.10f)r.c=mul(r.c,.45f+.8f*krmh(p.x,p.y));return r;}
