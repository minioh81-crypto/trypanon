/* 랜드마크 그림: ./lm <이름|list> <높이> <표본> <출력.pam> [회전도] */
#include "sdf.h"
#include "kit.h"
#include "kr.h"
#if 1
#include "gw.h"
#endif
#if __has_include("jp.h")
#include "jp.h"
#endif
#if __has_include("cn.h")
#include "cn.h"
#endif
#define T(n,mp,ct,in,cx,cy,cz,r,yw,pt,br,as) {n,m_##mp,c_##ct,i_##in,cx,cy,cz,r,yw,pt,1,br,as}
static const OBJ L[]={
#include "list.h"
};
int main(int c,char**v){int n=sizeof L/sizeof*L;if(c<2||!strcmp(v[1],"list")){for(int i=0;i<n;i++)printf("%s %.3f\n",L[i].n,L[i].asp);return 0;}glyload(".");for(int i=0;i<n;i++)if(!strcmp(v[1],L[i].n)){int H=atoi(v[2]),W=(int)(H*L[i].asp+.5f);if(c>6)ZM=atof(v[6]);if(c>9){OX=atof(v[7]);OY=atof(v[8]);W=atoi(v[9]);}render(L+i,W,H,atoi(v[3]),v[4],c>5?atof(v[5]):0);return 0;}return 1;}
