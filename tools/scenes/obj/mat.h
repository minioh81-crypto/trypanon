/* ===== 재료 아이콘 ===== 작게 보이므로 모양은 크게, 색은 또렷하게 */
D float rock(V p,int s,int n,float rr){/* 면이 깎인 돌 */float d=sph(p,1.32f);for(int i=0;i<n;i++){float a=i*2.399f+s,y=1-2*(i+.5f)/n,w=sqrtf(1-y*y);V q=nrm(v3(cosf(a)*w+.3f*(hf(i,s,1)-.5f),y+.3f*(hf(i,s,2)-.5f),sinf(a)*w+.3f*(hf(i,s,3)-.5f)));d=smax(d,dot(p,q)-(.86f+.24f*hf(i,s,4)),rr);}return d;}
D void i_none(void){}
D int RK;
#define RDEF(nm,k,n,rr) D void i_##nm(void)
/* 광택·색만 다른 돌들: RK 로 구분 */
enum{Q_BAS,Q_AND,Q_CHE,Q_OBS,Q_JAD,Q_LAV,Q_GRA,Q_CON,Q_TUF,Q_GNE,Q_SAN,Q_LIM,Q_RAR,Q_COP,Q_IRO,Q_MAG,Q_MET,Q_WHJ};
#define RI(nm,id) D void i_##nm(void){RK=id;mt(1,K_ROCK,0x808080,0x606060,1);}
RI(q_bas,Q_BAS) RI(q_and,Q_AND) RI(q_che,Q_CHE) RI(q_obs,Q_OBS) RI(q_jad,Q_JAD) RI(q_lav,Q_LAV) RI(q_gra,Q_GRA) RI(q_con,Q_CON) RI(q_tuf,Q_TUF) RI(q_gne,Q_GNE) RI(q_san,Q_SAN) RI(q_lim,Q_LIM) RI(q_rar,Q_RAR) RI(q_cop,Q_COP) RI(q_iro,Q_IRO) RI(q_mag,Q_MAG) RI(q_whj,Q_WHJ)
D const float PB[9][4]={{-.55f,.35f,.45f,.52f},{.45f,.50f,.30f,.48f},{.0f,-.35f,.65f,.50f},{-.75f,-.45f,.10f,.42f},{.75f,-.35f,.25f,.46f},{.0f,.85f,-.1f,.42f},{-.35f,-.85f,.2f,.36f},{.45f,-.85f,.2f,.36f},{.02f,.15f,.85f,.30f}};
D float crackv(V p){float id;float a=vor(p.x*1.7f+p.z*.9f+3,p.y*1.7f-p.z*.7f,7,&id);return a;}
D R m_rk(V p){R r=R0();float d;switch(RK){
  case Q_BAS:d=rock(p,3,13,.05f);if(d<.15f)d+=.10f*ss(.66f,.80f,n3(mul(p,5.5f),4));break;
  case Q_AND:d=rock(p,8,12,.04f)+.02f*(fb(mul(p,5),2,3)-.5f);break;
  case Q_CHE:d=rock(p,5,14,.012f);d=smax(d,-sph(tr(p,.7f,.9f,1.6f),1.05f),.01f);break;
  case Q_OBS:d=rock(p,21,14,.010f);d=smax(d,-sph(tr(p,-.9f,.8f,1.7f),1.15f),.008f);d=smax(d,-sph(tr(p,1.1f,-.4f,1.6f),1.0f),.008f);break;
  case Q_JAD:d=ell(rz(p,.3f),1.28f,1.0f,.85f)+.10f*(fb(mul(p,1.2f),2,3)-.5f);break;
  case Q_WHJ:d=ell(rz(p,-.25f),1.25f,.98f,.8f)+.14f*(fb(mul(p,1.3f),2,9)-.5f);break;
  case Q_LAV:case Q_MAG:d=rock(p,RK==Q_LAV?11:17,14,.05f);if(d<.15f)d+=.07f*ss(.14f,.02f,crackv(p));break;
  case Q_GRA:d=rock(p,2,12,.03f)+.015f*(fb(mul(p,7),2,3)-.5f);break;
  case Q_CON:{d=sph(p,1.10f)+.05f*(fb(mul(p,5),2,3)-.5f);for(int i=0;i<9;i++)d=smin(d,ell(rz(tr(p,PB[i][0],PB[i][1],PB[i][2]),i*1.1f),PB[i][3],PB[i][3]*.82f,PB[i][3]*.9f),.04f);break;}
  case Q_TUF:d=rock(p,6,12,.12f);if(d<.2f)d+=.13f*ss(.62f,.76f,n3(mul(p,3.6f),6));break;
  case Q_GNE:d=rock(p,9,11,.05f);break;
  case Q_SAN:d=rbox(ry(p,.5f),1.05f,.92f,.80f,.10f)+.06f*(fb(mul(p,2.2f),3,3)-.5f);if(d<.1f)d+=.03f*sinf((p.y+.1f*sinf(p.x*2))*15);break;
  case Q_LIM:d=rock(p,14,10,.06f);break;
  case Q_RAR:d=rock(p,7,12,.012f);break;
  case Q_COP:d=ell(p,1.15f,.95f,.9f)+.55f*(fb(mul(p,1.9f),3,5)-.5f);break;
  case Q_IRO:d=rock(p,12,14,.02f)+.02f*(fb(mul(p,6),2,3)-.5f);break;
  default:d=rock(p,1,12,.03f);}un(&r,d*.72f,1);return r;}
D M c_rk(int m,V p,V n){M r={v3(.5f,.5f,.5f),.8f,0,0,.004f,0};float a=fb(mul(p,2.6f),4,3),b=fb(mul(p,11),3,9);
  switch(RK){case Q_BAS:r.c=mul(rgb(0x5a5a60),.6f+.8f*b);if(n3(mul(p,5.5f),4)>.70f)r.c=mul(r.c,.35f);break;
  case Q_AND:{r.c=mul(rgb(0x8f938e),.75f+.5f*b);float id;float k=vor(p.x*4.6f+p.z*2,p.y*4.6f-p.z*2,3,&id);if(id>.62f&&k>.18f)r.c=rgb(0xf2f0e8);if(id<.14f&&k>.2f)r.c=rgb(0x2a2c2c);break;}
  case Q_CHE:r.c=mul(mixv(rgb(0xc05438),rgb(0x8a2f22),a),.8f+.4f*b);r.co=.7f;r.ro=.25f;break;
  case Q_OBS:r.c=rgb(0x1a1a24);r.co=1;r.ro=.05f;r.bump=0;r.c=add(r.c,mul(rgb(0x5a5490),powf(1-fabsf(n.z),2)*.5f));break;
  case Q_JAD:r.c=mixv(rgb(0x1f9a58),rgb(0x7fdc9c),ss(.4f,.7f,a));r.co=1;r.ro=.12f;r.bump=0;break;
  case Q_WHJ:r.c=mixv(rgb(0xcfe8bc),rgb(0xf4faea),ss(.35f,.65f,a));r.co=1;r.ro=.12f;r.bump=0;r.c=mixv(r.c,rgb(0xc8904a),ss(.62f,.72f,fb(add(mul(p,1.4f),v3(3,2,1)),3,8))*.7f);break;
  case Q_LAV:case Q_MAG:{r.c=mul(rgb(RK==Q_LAV?0x4a3834:0x3a2a28),.6f+.8f*b);float w=RK==Q_LAV?.075f:.13f,k=crackv(p);if(k<w){float t=k/w;r.c=mixv(rgb(0xffe070),rgb(0xff4a10),ss(.1f,.8f,t));r.em=(1-t*.55f)*1.4f;}break;}
  case Q_GRA:{r.c=mul(rgb(0xe4d9cc),.85f+.3f*b);float id;float k=vor(p.x*5.2f+p.z*2.6f,p.y*5.2f-p.z*2.2f,3,&id);(void)k;if(id<.24f)r.c=rgb(0x34302e);else if(id<.46f)r.c=rgb(0xe08a80);else if(id<.60f)r.c=rgb(0x9a948c);r.c=mul(r.c,.85f+.3f*b);break;}
  case Q_CON:{int cs[9]={0xc98f5c,0x9a6a48,0xe2c49a,0x7f8790,0xb5603c,0xd8b080,0x8a7a68,0xc4a070,0xe8e0d0};int k=-1;float bd=.02f;for(int i=0;i<9;i++){float e=ell(rz(tr(p,PB[i][0],PB[i][1],PB[i][2]),i*1.1f),PB[i][3],PB[i][3]*.82f,PB[i][3]*.9f);if(e<bd){bd=e;k=i;}}r.c=k<0?mul(rgb(0x6a4e36),.7f+.6f*b):mul(rgb(cs[k]),.8f+.4f*b);if(k>=0){r.co=.4f;r.ro=.35f;}break;}
  case Q_TUF:r.c=mul(mixv(rgb(0xdcc290),rgb(0xc0a068),a),.8f+.4f*b);if(n3(mul(p,3.6f),6)>.68f)r.c=mul(r.c,.45f);break;
  case Q_GNE:{float w=p.y*2.6f+.9f*sinf(p.x*1.6f+p.z)+1.1f*(a-.5f)*2;float k=fr(w);r.c=k<.36f?rgb(0x4e4866):k<.52f?rgb(0x8a84a0):rgb(0xd4cee0);r.c=mul(r.c,.8f+.4f*b);break;}
  case Q_SAN:{float w=p.y+.1f*sinf(p.x*2);float k=fr(w*2.4f);r.c=mixv(rgb(0xd99a56),rgb(0xa85c2c),ss(.3f,.7f,fabsf(k-.5f)*2));r.c=mul(r.c,.8f+.4f*b);break;}
  case Q_LIM:{r.c=mul(rgb(0xe6e2d0),.86f+.28f*b);float X=p.x-.1f,Y=p.y-.1f;float d=len2(X,Y),t=atan2f(Y,X)/6.2832f;if(p.z>.3f&&d<.62f){float s=fr(log2f(d+.02f)*1.6f-t);if(s<.16f||fabsf(d-.60f)<.03f)r.c=mul(rgb(0x8a8264),1);else if(fabsf(fr(t*22)-.5f)<.12f)r.c=mul(r.c,.8f);}break;}
  case Q_RAR:{r.c=mixv(rgb(0x7a62a8),rgb(0xa890d8),a);r.co=1;r.ro=.12f;float g=n3(mul(p,9),3);if(g>.74f){int k=hs((int)floorf(p.x*5),(int)floorf(p.y*5),3)%3;r.c=rgb(k==0?0xff8ad8:k==1?0x8ae0ff:0xffe88a);r.em=.5f;}break;}
  case Q_COP:{r.c=mul(mixv(rgb(0xf09a5a),rgb(0xc8602a),a),.9f+.2f*b);r.me=.45f;r.ro=.3f;float g=ss(.58f,.68f,fb(add(mul(p,1.8f),v3(4,7,2)),4,3));if(g>0){r.c=mixv(r.c,rgb(0x3fb89a),g);r.me*=1-g;}break;}
  case Q_IRO:{r.c=mul(mixv(rgb(0x9aa2ae),rgb(0x6a7280),a),.8f+.4f*b);r.me=.6f;r.ro=.35f;float g=ss(.55f,.66f,fb(add(mul(p,1.9f),v3(1,3,9)),4,5));r.c=mixv(r.c,rgb(0xb0502a),g);r.me*=1-g;break;}}
  return r;}
/* 결정 무리 */
D int CK;
#define CI(nm,id) D void i_##nm(void){CK=id;mt(1,K_CRYS,0xffffff,0xffffff,1);mt(2,K_ROCK,0x8a8478,0x5e584e,1);}
CI(y_qtz,0) CI(y_ame,1) CI(y_sul,2) CI(y_vgl,3)
D float hexp(V p,float w,float h){float a=fabsf(p.x),b=fabsf(p.z);float q=mx(a*.8660f+b*.5f,b)-w;float t=mx(a*.8660f+b*.5f,b);float tip=(p.y-h+t*1.35f)*.595f;return mx(mx(q,tip),-1.3f-p.y)-.01f;}
D const float CR[6][5]={{.02f,-.10f,.0f,.42f,1.52f},{-.62f,.42f,.12f,.27f,.92f},{.66f,-.46f,.10f,.29f,1.0f},{-.30f,.18f,.55f,.22f,.62f},{.42f,-.20f,.60f,.20f,.52f},{-1.0f,.75f,.35f,.17f,.48f}};
D R m_cry(V p){R r=R0();for(int i=0;i<6;i++){V q=ry(rz(tr(p,CR[i][0]*.9f,-.85f,CR[i][2]),-CR[i][1]),i*.7f+.3f);un(&r,hexp(q,CR[i][3],CR[i][4]*1.35f)*.95f,1);}float g=ell(tr(p,0,-1.15f,.1f),1.25f,.42f,.85f)+.22f*(fb(mul(p,2.4f),3,3)-.5f);un(&r,g*.65f,2);return r;}
D M c_cry(int m,V p,V n){M r=base(m,p,n);if(m==1){float f=.5f+.5f*dot(n,nrm(v3(-.5f,.5f,.7f)));static const int A[4]={0x9cc4dc,0x5a22a8,0xc89a10,0x140a38},B[4]={0xffffff,0xd8a0ff,0xfff06a,0x6e52c0};r.c=mixv(rgb(A[CK]),rgb(B[CK]),f*f);float in=fb(add(mul(p,4),mul(n,2)),3,4);r.c=mul(r.c,.75f+.5f*in);if(CK!=2)r.c=mixv(r.c,rgb(B[CK]),ss(-.2f,-.9f,p.y)*(CK==1?.35f:0));r.em=CK==3?.12f:.28f;r.ro=.05f;}return r;}
/* 층층이: 셰일·운모 / 덩어리: 장석·암염 */
D void i_shale(void){mt(1,K_ROCK,0x7a7068,0x544c46,1);mt(2,K_ROCK,0x5a524c,0x3c3632,1);}
D R m_shale(V p){R r=R0();for(int i=0;i<6;i++){V q=ry(tr(p,.10f*sinf(i*2.1f),-.82f+.32f*i,.08f*cosf(i*1.7f)),.25f*i);float o=len2(q.x/(1.28f-.06f*i),q.z/(.98f-.05f*i))-1+.16f*(n2(atan2f(q.z,q.x)*1.6f+9,i,3)-.5f);un(&r,mx(o*.8f,fabsf(q.y)-.13f+.03f*n2(q.x*4,q.z*4,i))*.8f-.015f,1+(i&1));}return r;}
D void i_mica(void){mt(1,K_GOLD,0xf6d070,0xd8a840,1);mt(2,K_GOLD,0xffe9a8,0xf0c860,1);}
D R m_mica(V p){R r=R0();p=rx(p,-.12f);for(int i=0;i<7;i++){V q=ry(tr(p,.16f*sinf(i*2.4f),-.78f+.25f*i,.12f*cosf(i*2.f)),.35f*i);float a=fabsf(q.x),b=fabsf(q.z);float o=mx(a*.866f+b*.5f,b)-1.05f+.07f*i*.5f;un(&r,mx(o,fabsf(q.y+.03f*sinf(q.x*3))-.055f)*.85f-.012f,1+(i&1));}return r;}
D void i_felds(void){mt(1,K_STONE,0xf6bc8e,0xe59a68,1);mt(2,K_STONE,0xffd9b4,0xf0b080,1);}
D R m_felds(V p){R r=R0();static const float B[4][8]={{-.15f,-.05f,0,.72f,.92f,.62f,.3f,.12f},{.72f,-.45f,.30f,.45f,.55f,.45f,-.35f,-.2f},{-.85f,-.62f,.30f,.38f,.42f,.40f,.6f,.25f},{.30f,.52f,-.35f,.45f,.62f,.40f,.1f,-.35f}};for(int i=0;i<4;i++){V q=rz(ry(tr(p,B[i][0],B[i][1],B[i][2]),B[i][6]),B[i][7]);q.x+=q.y*.22f;un(&r,rbox(q,B[i][3],B[i][4],B[i][5],.04f)*.9f,1+(i&1));}return r;}
D M c_felds(int m,V p,V n){M r=base(m,p,n);r.co=.6f;r.ro=.25f;float s=fr((p.x*.3f+p.y)*7);if(s<.08f)r.c=mul(r.c,.75f);return r;}
D void i_salt(void){mt(1,K_CRYS,0xf0b0a8,0xffffff,1);mt(2,K_CRYS,0xffd8d0,0xffffff,1);}
D R m_salt(V p){R r=R0();static const float B[5][5]={{-.30f,-.10f,.05f,.78f,.25f},{.68f,-.40f,.35f,.50f,-.3f},{.42f,.62f,-.15f,.42f,.6f},{-.85f,-.62f,.62f,.32f,.9f},{-.62f,.86f,-.05f,.28f,.1f}};for(int i=0;i<5;i++){V q=ry(tr(p,B[i][0],B[i][1],B[i][2]),B[i][4]);un(&r,rbox(q,B[i][3],B[i][3],B[i][3],.03f),1+(i&1));}return r;}
D M c_salt(int m,V p,V n){M r=base(m,p,n);float f=.5f+.5f*dot(n,nrm(v3(-.5f,.6f,.6f)));r.c=mixv(rgb(0xb85a5c),rgb(0xffe6de),f*f);r.c=mul(r.c,.8f+.35f*fb(mul(p,5),3,3));r.em=.03f;r.ro=.1f;return r;}
/* 더미: 화산재·규사·황토·희토류 진흙 */
D int HK;
#define HI(nm,id,a,b) D void i_##nm(void){HK=id;mt(1,K_CLAY,a,b,1.6f);mt(2,K_ROCK,a,b,1);}
HI(h_ash,0,0xb8b2a8,0x8c867c) HI(h_sand,1,0xf6e6b0,0xe0c888) HI(h_loess,2,0xe0a850,0xb87c34) HI(h_mud,3,0xa86a50,0x7a4836)
D R m_heap(V p){R r=R0();float rd=len2(p.x/1.42f,p.z/1.1f);float h=-1.0f+1.75f*powf(cl(1-rd*.92f),HK==3?.55f:.95f)*(HK==3?.72f:1);h+=.10f*(fb(v3(p.x*2.4f,p.z*2.4f,HK),3,HK+2)-.5f)*2;float d=mx((p.y-h)*(HK==3?.30f:.55f),-1.05f-p.y);if(d<.1f)d+=.03f*(n3(mul(p,16),3)-.5f);un(&r,mx(d,(rd-1.08f)*.9f),1);int n=HK==0?7:HK==1?0:HK==2?5:0;for(int i=0;i<n;i++){float a=i*2.4f+.4f,q=.62f+.32f*hf(i,2,2);V c=v3(cosf(a)*q*1.2f,-.72f+.3f*hf(i,3,1),fabsf(sinf(a))*q*1.0f);un(&r,(ell(sub(p,c),.24f,.19f,.22f)+.10f*(fb(mul(p,4),2,i)-.5f))*.7f,2);}return r;}
D M c_heap(int m,V p,V n){M r=base(m,p,n);float g=n3(mul(p,HK==1?26:20),4);if(HK==1){if(g>.72f)r.c=rgb(0xfffbe6);if(g<.2f)r.c=rgb(0xb89a58);}if(HK==0&&g<.25f)r.c=mul(r.c,.6f);if(HK==3){r.co=.5f;r.ro=.3f;float id;float k=vor(p.x*4.2f,p.y*4.2f+p.z*3,5,&id);if(id>.60f&&k>.28f){r.c=rgb(id>.86f?0xff7ad0:id>.73f?0x7ad8ff:0xffe07a);r.em=.5f;}}return r;}
/* 열수 굴뚝 · 망간 단괴 */
D void i_vent(void){mt(1,K_ROCK,0x7a5a42,0x4e3828,1);mt(2,K_GOLD,0xf0c050,0xd09030,1);mt(3,K_EMIT,0xbfe8f8,0,.7f);}
D R m_vent(V p){R r=R0();static const float C[3][4]={{-.05f,.42f,0,.42f},{.62f,-.10f,.2f,.30f},{-.66f,-.28f,.25f,.27f}};for(int i=0;i<3;i++){float h=C[i][1]+1.2f;V q=tr(p,C[i][0],-1.2f+h*.5f,C[i][2]);float w=C[i][3]*(1.25f-.35f*cl((q.y+h*.5f)/h));float d=mx(len2(q.x,q.z)-w,fabsf(q.y)-h*.5f);d=smax(d,-mx(len2(q.x,q.z)-w*.55f,h*.5f-.3f-q.y),.04f);d+=.14f*(fb(mul(p,4),3,3)-.5f);un(&r,d*.65f,1);}un(&r,(ell(tr(p,0,-1.15f,.1f),1.25f,.25f,.8f)+.15f*(fb(mul(p,3),3,3)-.5f))*.7f,1);for(int i=0;i<4;i++)un(&r,sph(tr(p,-.05f+.16f*sinf(i*2.f)+.1f*i*.4f,.72f+.24f*i,0),.10f+.045f*i),3);return r;}
D M c_vent(int m,V p,V n){M r=base(m,p,n);if(m==1){float id;float k=vor(p.x*3+p.z*1.4f,p.y*2.6f,5,&id);if(k<.10f){r=base(2,p,n);}}if(m==3){r.co=1;r.ro=.1f;}return r;}
D void i_mang(void){mt(1,K_ROCK,0x5a4e48,0x342c28,1);}
D R m_mang(V p){R r=R0();static const float C[4][4]={{-.42f,.22f,0,.82f},{.72f,-.30f,.25f,.62f},{-.30f,-.78f,.55f,.45f},{.62f,.72f,-.25f,.42f}};for(int i=0;i<4;i++){V q=tr(p,C[i][0],C[i][1],C[i][2]);float d=sph(q,C[i][3]);if(d<.2f){V u=mul(nrm(q),4.2f);d-=.07f*(1-fabsf(2*n3(u,i+3)-1))+.03f*n3(mul(u,2.4f),i);}un(&r,d*.7f,1);}return r;}
D M c_mang(int m,V p,V n){M r=base(1,p,n);r.co=.55f;r.ro=.3f;r.c=mixv(r.c,rgb(0x9a6a4a),ss(.55f,.7f,fb(mul(p,2),3,6))*.5f);return r;}
/* 텅스텐 괴 · 현무암 섬유 실패 · 원유 통 */
D void i_tung(void){mt(1,K_SILVER,0xb8cce2,0x7e93ac,1);}
D V tgq(V p,int i){return i==0?ry(tr(p,-.55f,-.52f,.35f),.25f):i==1?ry(tr(p,.62f,-.52f,-.10f),.25f):ry(tr(p,.02f,.12f,.10f),.25f);}
D R m_tung(V p){R r=R0();for(int i=0;i<3;i++){V q=tgq(p,i);float t=(q.y+.3f)/.6f;float w=mixf(.55f,.42f,t),z=mixf(.95f,.80f,t);un(&r,mx(mx((fabsf(q.x)-w)*.96f,(fabsf(q.z)-z)*.96f),fabsf(q.y)-.28f)-.03f,1);}return r;}
D M c_tung(int m,V p,V n){M r=base(1,p,n);r.me=.65f;for(int i=0;i<3;i++){V q=tgq(p,i);if(n.y>.8f&&fabsf(q.y-.31f)<.03f){float e=bx2(q.x,q.z,.26f,.55f);if(fabsf(e)<.025f)r.c=mul(r.c,.5f);}}return r;}
D void i_fibr(void){mt(1,K_CLOTH,0xa8aeb6,0,1);mt(2,K_WOOD,0xc08a50,0x8a5a2c,1);}
D R m_fibr(V p){R r=R0();p=rz(p,.35f);float w=.88f+.10f*cosf(p.y*1.8f)+.018f*sinf(p.y*48+1.5f*sinf(atan2f(p.x,p.z)));un(&r,mx(len2(p.x,p.z)-w,fabsf(p.y)-.88f)*.7f,1);for(int s=-1;s<=1;s+=2)un(&r,rcyl(tr(p,0,s*1.02f,0),1.08f,.12f,.04f),2);un(&r,rcyl(p,.32f,1.35f,.04f),2);un(&r,cap(p,v3(.9f,-.5f,.3f),v3(1.45f,-1.25f,.4f),.05f),1);return r;}
D M c_fibr(int m,V p,V n){M r=base(m,p,n);V q=rz(p,.35f);if(m==1){float s=fr(q.y*7.6f+.24f*sinf(atan2f(q.x,q.z)));r.c=mul(r.c,s<.35f?.5f:1.1f);r.co=.4f;r.ro=.3f;}return r;}
D void i_oil(void){mt(1,K_FLAT,0xb83a2a,0,1);mt(2,K_FLAT,0x8a2418,0,1);mt(3,K_LACQ,0x14100c,0x0a0806,1);}
D R m_oil(V p){R r=R0();float rd=len2(p.x,p.z);float d=rcyl(p,.92f,1.25f,.05f);un(&r,d,1);for(int i=0;i<4;i++)un(&r,tor(tr(p,0,-1.18f+.787f*i,0),.93f,.065f),2);d=mx(rd-.80f,fabsf(p.y-1.26f)-.03f);un(&r,d,2);un(&r,rcyl(tr(p,.35f,1.28f,.25f),.17f,.07f,.02f),3);{/* 기름 방울 */V q=tr(p,0,-.05f,.92f);float y=q.y;float w=y<-.12f?sqrtf(mx(0,.1764f-sq(y+.12f))):.42f*powf(cl(1-(y+.12f)/.78f),.8f);un(&r,mx(mx(fabsf(q.x)-w,fabsf(q.z-.03f)-.05f),mx(y-.60f,-.52f-y))*.6f-.01f,3);}return r;}
D M c_oil(int m,V p,V n){M r=base(m,p,n);r.co=.8f;r.ro=.2f;if(m==3&&p.z>.9f&&len2(p.x+.14f,p.y+.2f)<.10f)r.c=rgb(0xd8a050);return r;}
/* 불꽃 · 하이드레이트 */
D int FK;
D float flame(V p,float s){V q=mul(p,1/s);float y=q.y;float tw=.16f*sinf(y*2.6f);float w=y<-.2f?sqrtf(mx(0,.50f-sq(y+.2f)*.98f)):.707f*powf(cl(1-(y+.2f)/1.55f),1.15f);return (len2(q.x-tw,q.z)-w)*.6f*s;}
D void i_gas(void){FK=0;mt(1,K_EMIT,0x3aa0f0,0,1);mt(2,K_IRON,0x6a7076,0x50565c,1);}
D R m_gas(V p){R r=R0();un(&r,flame(tr(p,0,.05f,0),1.0f),1);un(&r,flame(tr(p,-.62f,-.42f,.15f),.52f),1);un(&r,flame(tr(p,.64f,-.36f,.15f),.58f),1);un(&r,rcyl(tr(p,0,-.98f,0),1.05f,.13f,.05f),2);un(&r,rcyl(tr(p,0,-1.22f,0),.75f,.14f,.05f),2);return r;}
D V flc(V p,V n,int k){float f=cl(n.z);float y=p.y;V o=k?rgb(0xff5a14):rgb(0x1a5ae8),m=k?rgb(0xffa030):rgb(0x3ab0ff),c=k?rgb(0xfff2a0):rgb(0xe4fbff);V r=mixv(o,m,ss(.35f,.75f,f));return mixv(r,c,ss(.80f,.98f,f)*ss(.75f,-.2f,y));}
D M c_gas(int m,V p,V n){M r=base(m,p,n);if(m==1){r.c=flc(p,n,FK);r.em=.62f;r.co=0;r.ro=.5f;}return r;}
#define YI(nm,id) D void i_##nm(void){FK=id;mt(1,K_EMIT,0xffffff,0,1);mt(2,K_CRYS,0x9ad8f0,0xffffff,1);}
YI(g_met,0) YI(g_gas,1)
D R m_hyd(V p){R r=R0();float d=rock(tr(mul(p,1/.92f),0,-.42f,0),19,11,.02f)*.92f;d=mx(d,p.y-.42f+.1f*sinf(p.x*4));un(&r,d*.8f,2);un(&r,flame(tr(p,.0f,.62f,.05f),.72f),1);un(&r,flame(tr(p,-.50f,.42f,.2f),.38f),1);un(&r,flame(tr(p,.52f,.44f,.15f),.42f),1);return r;}
D M c_hyd(int m,V p,V n){M r=base(m,p,n);if(m==1){V q=p;q.y-=.6f;r.c=flc(q,n,FK);r.em=.62f;}else{float f=.5f+.5f*dot(n,nrm(v3(-.5f,.5f,.7f)));r.c=mixv(rgb(0x6ab8dc),rgb(0xffffff),f*f);r.c=mul(r.c,.75f+.5f*fb(mul(p,4),3,3));float id,k=vor(p.x*2+p.z,p.y*2,3,&id);if(k<.06f)r.c=rgb(0xffffff);r.em=.22f;}return r;}
/* 별가루 */
D void i_star(void){mt(1,K_EMIT,0xffd83a,0,1);mt(2,K_EMIT,0xfff2b0,0,1);}
D float star2(float x,float y,float R_,float r0){float a=atan2f(x,y),d=len2(x,y);float s=1.25664f;a=fabsf(fr(a/s+.5f)-.5f)*s;float X=d*sinf(a),Y=d*cosf(a);float bx=r0*sinf(s*.5f),by=r0*cosf(s*.5f);float ex=bx,ey=by-R_,l=len2(ex,ey);return ((X)*(-ey)-(Y-R_)*(-ex)*1.0f)/l*1.0f;}
D R m_star(V p){R r=R0();V q=rz(ry(p,.25f),.15f);float e=star2(q.x,q.y+.05f,1.30f,.62f);float h=mx(0,-e*.62f)+.05f;un(&r,mx(e,fabsf(q.z)-h)*.62f-.05f,1);static const float S[4][3]={{1.12f,1.02f,.20f},{-1.18f,.92f,.14f},{1.18f,-.92f,.15f},{-1.12f,-1.0f,.19f}};for(int i=0;i<4;i++){V w=tr(p,S[i][0],S[i][1],.2f);float k=S[i][2];float d=(sqrtf(fabsf(w.x))+sqrtf(fabsf(w.y))+sqrtf(fabsf(w.z))-sqrtf(k)*1.35f)*.12f;un(&r,mx(d,sph(w,k*1.6f)),2);}return r;}
D M c_star(int m,V p,V n){M r=base(m,p,n);if(m==1){float f=.5f+.5f*dot(n,nrm(v3(-.5f,.6f,.6f)));r.c=mixv(rgb(0xe07a00),rgb(0xffdc50),f*f);r.em=.16f;r.co=.8f;r.ro=.12f;}else r.em=1;return r;}
