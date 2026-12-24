/* 유물 그림: ./relic <이름|list> <크기> <표본> <출력.pam> [회전] */
#include "sdf.h"
#include "kr.h"
#include "jp.h"
#include "cn.h"
#include "mat.h"
#include "job.h"
#define T(n,mp,ct,in,cx,cy,cz,r,yw,pt) {n,m_##mp,c_##ct,i_##in,cx,cy,cz,r,yw,pt,0}
static const OBJ L[]={
#include "list.h"
};
int main(int c,char**v){int n=sizeof L/sizeof*L;if(c<2||!strcmp(v[1],"list")){for(int i=0;i<n;i++)puts(L[i].n);return 0;}glyload(".");for(int i=0;i<n;i++)if(!strcmp(v[1],L[i].n)){render(L+i,atoi(v[2]),atoi(v[2]),atoi(v[3]),v[4],c>5?atof(v[5]):0);return 0;}return 1;}
