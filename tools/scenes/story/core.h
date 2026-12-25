/* 무늬 · 빛 계산 · 잡티 지우기 · 저장 */
enum{T0,TWOOD,TPLANK,TPLAST,TCONC,TTILE,TTATAMI,TNOTE,TROCK,TSEA,TSTRIPE,TPAPER,TRUG,TBRASS,TRUST,TSHOJI,TPANEL,TCLAY,TEARTH,TWIN,TLEAF,TSNOW};
static float grain(V p){/* 나뭇결(길이 = x) */float a=fbm(v(p.x*1.2f,p.y*9,p.z*9),3),b=fbm(v(p.x*3,p.y*46,p.z*46),2);return .55f*a+.45f*b;}
static float bumph(int t,V p,V n,float s){p=mul(p,s);switch(t){
 case TWOOD:return grain(p)*.006f;
 case TPLANK:{float w=.26f,u=p.z/w,k=floorf(u),f=u-k,L=1.7f,q=p.x/L+h3(k,1,3)*3,g=q-floorf(q);float e=fminf(f,1-f)*w,e2=fminf(g,1-g)*L;return grain(add(p,v(k*3.1f,k*1.7f,0)))*.005f-(e<.008f?.006f*(1-e/.008f):0)-(e2<.008f?.005f*(1-e2/.008f):0);}
 case TPLAST:return fbm(mul(p,24),3)*.006f;case TCLAY:return fbm(mul(p,14),4)*.012f;
 case TCONC:return fbm(mul(p,16),4)*.008f;case TLEAF:return fbm(mul(p,9),3)*.07f+fbm(mul(p,26),2)*.02f;case TSNOW:{float a=fbm(mul(p,2.2f),5),b=1-fabsf(2*fbm(mul(p,v(4,1.2f,4).x*1.0f),4)-1);return a*.30f+b*.16f;}
 case TTATAMI:return .0022f*sinf(p.z*260)+.001f*sinf(p.x*60);
 case TROCK:{float a=fbm(mul(p,3.2f),4),b=1-fabsf(2*fbm(mul(p,6),3)-1);return a*.10f+b*.03f;}
 case TSEA:{return .035f*fbm(v(p.x*2.2f,0,p.z*3.6f),4)+.012f*fbm(v(p.x*9,1,p.z*13),3);}
 case TRUG:return .004f*sinf(p.x*190)*sinf(p.z*190);case TRUST:return fbm(mul(p,30),3)*.010f;case TBRASS:return fbm(mul(p,20),2)*.004f;}return 0;}
static void shade(const Mat*m,V P,V lp,V*n,V*col,float*ro){int t=m->tex;V p=(t==TPLANK||t==TSEA||t==TTATAMI||t==TROCK||t==TCONC||t==TPLAST||t==TTILE||t==TCLAY||t==TLEAF||t==TSNOW||t==TWIN)?P:lp;float s=m->ts;V c=m->c;
 if(t==TWOOD||t==TPLANK){V q=mul(p,s);float k=0;if(t==TPLANK)k=floorf(q.z/.26f);float g=grain(add(q,v(k*3.1f,k*1.7f,0)));c=mixv(m->c,m->c2,sst(.3f,.72f,g));if(t==TPLANK){c=mul(c,.78f+.44f*h3(k,7,1));}*ro=clampf(*ro+(g-.5f)*.25f,.05f,1);}
 else if(t==TPLAST||t==TCLAY||t==TCONC){float g=fbm(mul(p,2.2f*s),5);c=mixv(m->c,m->c2,sst(.3f,.7f,g));if(t==TCONC&&fabsf(n->y)>.7f){float a=fbm(v(p.x*1.4f,3,p.z*1.4f),4);if(a>.52f)*ro=mixf(*ro,.12f,sst(.52f,.6f,a));}}
 else if(t==TTILE){float w=.2f*s,u=(fabsf(n->z)>.5f?p.x:fabsf(n->x)>.5f?p.z:p.x)/w,q=(fabsf(n->y)>.5f?p.z:p.y)/w;float a=u-floorf(u),b=q-floorf(q),e=fminf(fminf(a,1-a),fminf(b,1-b));c=e<.035f?m->c2:mul(m->c,.9f+.2f*h3(floorf(u),floorf(q),4));if(e<.035f)*ro=.8f;}
 else if(t==TTATAMI){float u=p.x/1.05f,q=p.z/.62f+(((int)floorf(u))&1)*.5f,a=u-floorf(u),b=q-floorf(q);float e=fminf(b,1-b)*.62f;c=mul(mixv(m->c,m->c2,fbm(v(p.x*4,1,p.z*50),3)),.94f+.12f*h3(floorf(u),floorf(q),2));if(e<.022f)c=hex(0x2c4a34);(void)a;}
 else if(t==TNOTE){/* 지폐 다발: 옆면 줄무늬, 윗면 무늬(지어낸 무늬) */float a=.24f,d=.115f;if(fabsf(n->y)<.5f){float q=sinf(p.y*520);c=mul(m->c,.84f+.16f*q);}else{float u=fabsf(p.x/a),w=fabsf(p.z/d);c=u>.92f||w>.86f?m->c:mixv(m->c2,m->c,.35f+.3f*sinf(p.x*120)*sinf(p.z*120));float r=len(v((p.x-.09f)/.06f,0,p.z/.075f));if(r<1)c=mul(m->c2,.62f+.25f*sinf(r*22));if(fabsf(p.x+.12f)<.05f&&fabsf(p.z)<.03f)c=mul(m->c2,.45f);}if(fabsf(p.x)<.035f){c=hex(0xf2efe6);if(fabsf(p.x)>.028f)c=hex(0xc0392b);}}
 else if(t==TROCK){float g=fbm(mul(p,2.6f*s),5),b=fbm(add(mul(p,9*s),v(5,5,5)),3);c=mul(mixv(m->c,m->c2,sst(.32f,.68f,g)),.75f+.5f*b);}
 else if(t==TSTRIPE){float u=(p.x+p.y+p.z)*s/.16f;c=u-floorf(u)<.5f?m->c:m->c2;}
 else if(t==TPAPER){float u=fbm(mul(p,8),3);c=mixv(m->c,m->c2,u*.5f);}
 else if(t==TRUG){float r=sqrtf(p.x*p.x+p.z*p.z)*s,a=atan2f(p.z,p.x);int w=(r>.62f&&r<.66f)||(r>.80f&&r<.88f)||(r<.46f+.05f*sinf(a*12)&&r>.41f+.05f*sinf(a*12))||r<.12f;c=mul(w?m->c2:m->c,.88f+.24f*ns(mul(p,60)));}
 else if(t==TRUST||t==TBRASS){float g=fbm(mul(p,7*s),4);float k=sst(.42f,.62f,g);c=mixv(m->c,m->c2,k);*ro=mixf(*ro,.85f,k*(t==TRUST?1:.5f));}
 else if(t==TPANEL){float w=.5f*s,u=p.x/w,q=p.y/w,a=u-floorf(u),b=q-floorf(q),e=fminf(fminf(a,1-a),fminf(b,1-b));c=e<.02f?m->c2:m->c;}
 else if(t==TLEAF){float g=fbm(mul(p,7*s),3);c=mixv(m->c,m->c2,sst(.3f,.7f,g));}
 else if(t==TSNOW){/* 산: 높고 완만한 곳은 눈, 가파르면 바위 */float g=fbm(mul(p,1.6f),5),k=sst(s,s+.5f,p.y+(g-.5f)*1.1f)*sst(.28f,.5f,n->y+(g-.5f)*.5f);c=mixv(mul(m->c,.7f+.6f*g),m->c2,k);}
 else if(t==TWIN){/* 건물 창 */float w=.09f*s,u=(fabsf(n->z)>.5f?p.x:p.z)/w,q=p.y/(w*1.25f),a=u-floorf(u),b=q-floorf(q);if(fabsf(n->y)<.5f&&a>.2f&&a<.8f&&b>.22f&&b<.78f){float k=h3(floorf(u),floorf(q),(int)(p.z*3));c=k>.72f?hex(0xffc878):m->c2;}}
 else if(t==TEARTH){float r=len(lp);V q=nrm(lp);if(r>.995f*s){float g=fbm(add(mul(q,2.3f),v(3.7f,1.2f,8.4f)),6),cl=fbm(add(mul(v(q.x,q.y*2.4f,q.z),2.6f),v(11,4,2)),6);V sea=mixv(hex(0x0c3a74),hex(0x2a86c0),sst(.38,.50,g)),ld=mixv(hex(0x4a8a3c),hex(0xb09a5c),sst(.54,.66,g));c=mixv(sea,ld,sst(.50,.512,g));if(fabsf(q.y)>.86f+.1f*(g-.5f))c=v(.86,.9,.95);c=mixv(c,v(.95,.96,.98),sst(.54,.68,cl)*.85f);*ro=g<.5f&&cl<.55f?.25f:.7f;}
   else{float k=r/s,g=fbm(mul(lp,7/s),4),kk=k+(g-.5f)*.035f;c=kk>.955f?mixv(hex(0x7a5a3e),hex(0x5a4230),g):kk>.80f?mixv(hex(0xb04a22),hex(0x8a3216),g):kk>.50f?mixv(hex(0xd8642a),hex(0xa83e18),g):hex(0xffa030);if(fabsf(kk-.80f)<.006f||fabsf(kk-.955f)<.005f)c=mul(c,.6f);*ro=.8f;}}
 *col=c;
 float h0;if(t&&(h0=bumph(t,p,*n,s),1)){const float e=.0025f;V N=*n,T=nrm(fabsf(N.y)<.9f?cross(N,v(0,1,0)):cross(N,v(1,0,0))),Bq=cross(N,T);float a=(bumph(t,add(p,mul(T,e)),N,s)-h0)/e,b=(bumph(t,add(p,mul(Bq,e)),N,s)-h0)/e;*n=nrm(sub(N,add(mul(T,a),mul(Bq,b))));}}
static V sky(V d){return SKY?SKY(d):v(0,0,0);}
static V hemi(V n,RN*r){float a=6.2831853f*rn(r),u=rn(r),s=sqrtf(u);V t=nrm(fabsf(n.y)<.9f?cross(n,v(0,1,0)):cross(n,v(1,0,0))),b=cross(n,t);return nrm(add(add(mul(t,cosf(a)*s),mul(b,sinf(a)*s)),mul(n,sqrtf(1-u))));}
static V gloss(V d,V n,float ro,RN*r){V R=sub(d,mul(n,2*dot(d,n)));if(ro<.02f)return nrm(R);float a=ro*ro,u=rn(r),ph=6.2831853f*rn(r),ct=sqrtf((1-u)/(1+(a*a-1)*u)),st=sqrtf(fmaxf(0,1-ct*ct));V t=nrm(fabsf(n.y)<.9f?cross(n,v(0,1,0)):cross(n,v(1,0,0))),b=cross(n,t),h=nrm(add(add(mul(t,cosf(ph)*st),mul(b,sinf(ph)*st)),mul(n,ct)));V o=sub(d,mul(h,2*dot(d,h)));return dot(o,n)>0?nrm(o):nrm(R);}
static V direct(V P,V N,RN*r){V s={0,0,0};if(nL){int i=(int)(rn(r)*nL);if(i>=nL)i=nL-1;Lt*l=&LT[i];V q;do q=v(rn(r)*2-1,rn(r)*2-1,rn(r)*2-1);while(dot(q,q)>1);V T=sub(add(l->p,mul(q,l->r)),P);float d=len(T);T=mul(T,1/d);float c=dot(N,T);if(c>0){float k=1;if(l->cs>-1){float a=-dot(T,l->dir);k=sst(l->cs,l->cs+(1-l->cs)*.35f,a);}if(k>0){Hit h;if(!trace(add(P,mul(N,2e-3f)),T,d-.004f,&h,1))s=mul(l->c,c*k*nL/(d*d));}}}
 if(SUNC.x+SUNC.y>0){V q;do q=v(rn(r)*2-1,rn(r)*2-1,rn(r)*2-1);while(dot(q,q)>1);V T=nrm(add(SUN,mul(q,SUNR)));float c=dot(N,T);Hit h;if(c>0&&!trace(add(P,mul(N,2e-3f)),T,1e6f,&h,1))s=add(s,mul(SUNC,c));}return s;}
typedef struct{V a,n,f;float z;}Aov;
static float *HF=0;
static V rad(V o,V d,RN*r,Aov*A,int bmax){V L={0,0,0},T={1,1,1};if(A)A->f=L;for(int b=0;b<bmax;b++){Hit h;int ok=trace(o,d,1e6f,&h,0);
  if(b==0&&FOG>0&&nL){float tm=ok?h.t:14,t=rn(r)*tm;V P=add(o,mul(d,t));for(int i=0;i<nL;i++){Lt*l=&LT[i];if(l->cs<-1)continue;V T2=sub(l->p,P);float dd=len(T2);T2=mul(T2,1/dd);float k=sst(l->cs,l->cs+(1-l->cs)*.35f,-dot(T2,l->dir));Hit q;if(k>0&&!trace(P,T2,dd-.01f,&q,1))A->f=add(A->f,mul(had(l->c,FOGC),FOG*tm*k*(.6f+.8f*fbm(add(mul(P,2.2f),v(3,1,8)),3))/(dd*dd+.3f)));}}
  if(!ok){V s=sky(d);if(b==0&&A){A->a=v(1,1,1);A->n=v(0,0,0);A->z=1e3f;}return add(L,had(T,b?v(fminf(s.x,6),fminf(s.y,6),fminf(s.z,6)):s));}
  Pr*p=&PR[h.p];Mat*m=&MT[p->m];if(b==0&&HZ>0){float k=1-expf(-fmaxf(0,h.t-6)*HZ);if(A)A->f=add(A->f,mul(HZC,k));T=mul(T,1-k);}
  if(m->tex==TEARTH&&len(h.lp)<p->b*1.002f){/* 빛나는 핵 */if(b==0&&A){A->a=v(1,1,1);A->n=h.n;A->z=h.t;}float g=fbm(mul(h.lp,9/p->b),4);return add(L,had(T,mul(mixv(hex(0xff7a18),hex(0xffd070),sst(.3,.7,g)),1.0f)));}
  if(m->e.x+m->e.y+m->e.z>0){V e=m->e;if(m->tex==TSHOJI){float f=.8f+.35f*fbm(mul(h.lp,6),3);e=mul(e,f);}if(b==0&&A){A->a=v(1,1,1);A->n=h.n;A->z=h.t;}return add(L,had(T,b?v(fminf(e.x,8),fminf(e.y,8),fminf(e.z,8)):e));}
  V P=add(o,mul(d,h.t)),n=h.n;if(dot(n,d)>0)n=mul(n,-1);V c;float ro=m->ro;V n0=n;shade(m,P,h.lp,&n,&c,&ro);if(dot(n,d)>-.02f)n=n0;
  if(b==0&&A){A->a=m->metal?v(1,1,1):v(fmaxf(c.x,.02f),fmaxf(c.y,.02f),fmaxf(c.z,.02f));A->n=n;A->z=h.t;}
  float co=clampf(-dot(n,d),0,1),F=m->f0+(1-m->f0)*powf(1-co,5)*(1-ro*.7f);
  if(m->metal){V f=mixv(c,v(1,1,1),powf(1-co,5));T=had(T,f);if(ro>.15f){/* 거친 금속: 불빛 하이라이트를 직접 */V H=direct(P,n,r);L=add(L,mul(had(T,H),.55f*ro));}d=gloss(d,n,ro,r);o=add(P,mul(n0,2e-3f));continue;}
  if(rn(r)<F){d=gloss(d,n,ro,r);o=add(P,mul(n0,2e-3f));continue;}
  T=had(T,c);V D=direct(P,n,r);V q=had(T,D);if(b)q=v(fminf(q.x,5),fminf(q.y,5),fminf(q.z,5));L=add(L,q);
  if(b>2){float k=fmaxf(T.x,fmaxf(T.y,T.z));if(rn(r)>k)break;T=mul(T,1/k);}
  d=hemi(n,r);o=add(P,mul(n0,2e-3f));}return L;}
static void render(int W,int Hh,int spp,const char*out,float Wu,float Hu,int alpha){/* Wu×Hu = z=0 면에서 보이는 크기 */
 build();V*C0=calloc(W*Hh,sizeof(V)),*A0=calloc(W*Hh,sizeof(V)),*N0=calloc(W*Hh,sizeof(V)),*F0=calloc(W*Hh,sizeof(V));float*Z=calloc(W*Hh,4),*AL=calloc(W*Hh,4);
 #pragma omp parallel for schedule(dynamic,2)
 for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){RN r={(uint32_t)(y*W+x+1)*2654435761u|1};for(int k=0;k<8;k++)rn(&r);V c={0,0,0},a={0,0,0},n={0,0,0},fg={0,0,0};float z=0,al=0;int g=(int)sqrtf(spp);
  for(int i=0;i<g*g;i++){float u=(x+(i%g+rn(&r))/g)/W,q=(y+(i/g+rn(&r))/g)/Hh;V P=v((u-.5f)*Wu,(1-q)*Hu,0);V d=nrm(sub(P,EYE));Aov A;V s=rad(EYE,d,&r,&A,7);float m=fmaxf(s.x,fmaxf(s.y,s.z));if(m>14)s=mul(s,14/m);if(!(m<1e9))s=v(0,0,0);{float m=fmaxf(A.f.x,fmaxf(A.f.y,A.f.z));if(m>3)A.f=mul(A.f,3/m);}fg=add(fg,A.f);c=add(c,s);a=add(a,A.a);n=add(n,A.n);z+=fminf(A.z,60);al+=A.z<900;}
  float k=1.f/(g*g);A0[y*W+x]=mul(a,k);{V q=A0[y*W+x];c=mul(c,k);C0[y*W+x]=v(c.x/q.x,c.y/q.y,c.z/q.z);}F0[y*W+x]=mul(fg,k);N0[y*W+x]=mul(n,k);Z[y*W+x]=z*k;AL[y*W+x]=al*k;}
 /* À-trous */V*B0=malloc(W*Hh*sizeof(V));static const float K[3]={.375f,.25f,.0625f};float sg=2.2f/sqrtf(spp/16.f);for(int it=0;it<4;it++){int st=1<<it;
  #pragma omp parallel for
  for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){int i=y*W+x;V c=C0[i],s={0,0,0};float w=0,lc=(c.x+c.y+c.z)/3;for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++){int X=x+k*st,Y=y+j*st;if(X<0||Y<0||X>=W||Y>=Hh)continue;int q=Y*W+X;float dn=1-fmaxf(0,dot(N0[i],N0[q]));V da=sub(A0[i],A0[q]);float dz=fabsf(Z[i]-Z[q])/(Z[i]*.012f*st+.01f),dl=fabsf((C0[q].x+C0[q].y+C0[q].z)/3-lc)/(sg*(.18f+.5f*lc)/(1<<it)+1e-4f);float e=K[abs(j)]*K[abs(k)]*expf(-dn*14-dot(da,da)*60-dz-dl);s=add(s,mul(C0[q],e));w+=e;}B0[i]=mul(s,1/w);}
  memcpy(C0,B0,W*Hh*sizeof(V));}
 /* 빛줄기(먼지)는 따로 부드럽게 */if(FOG>0&&HZ==0)for(int ps=0;ps<3;ps++){int R=W/110+1;for(int ax=0;ax<2;ax++){
  #pragma omp parallel for
  for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){V s={0,0,0};float w=0;for(int k=-R;k<=R;k++){int X=ax?x:x+k,Y=ax?y+k:y;if(X<0||Y<0||X>=W||Y>=Hh)continue;s=add(s,F0[Y*W+X]);w++;}B0[y*W+x]=mul(s,1/w);}
  memcpy(F0,B0,W*Hh*sizeof(V));}}
 FILE*f=fopen(out,"wb");fprintf(f,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",W,Hh);for(int i=0;i<W*Hh;i++){V c=mul(add(had(C0[i],A0[i]),F0[i]),EXPO);float q[3]={c.x,c.y,c.z};for(int k=0;k<3;k++){float x=q[k];x=(x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f);x=clampf(x,0,1);x=x<=.0031308f?12.92f*x:1.055f*powf(x,1/2.4f)-.055f;fputc((int)(x*255+.5f),f);}fputc(alpha?(int)(AL[i]*255+.5f):255,f);}fclose(f);fprintf(stderr,"%s %dx%d %d spp %d prims\n",out,W,Hh,spp,nP);}
