// enumerate dissociated sets of vectors in Z_{>=0}^d, 1<=|v|_1<=3 (optionally 0/1), size>=MINM
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int d, sq, MINM; int nv; int V[200][8]; long enc[200];
long BASE=48; unsigned char *bits; long nb;
long sums[13][1<<13]; int ch[20]; long cnt=0; int best=0;
FILE *out;
void dfs(int start,int L){
  if(L>best) best=L;
  if(L>=MINM){ cnt++; for(int i=0;i<L;i++) fprintf(out,"%d ",ch[i]); fprintf(out,"\n"); }
  if(L>=13) return;
  int ns=1<<L;
  for(int i=start;i<nv;i++){
    long w=enc[i]; int ok=1;
    for(int k=0;k<ns;k++){ if(bits[sums[L][k]+w]){ok=0;break;} }
    if(!ok) continue;
    for(int k=0;k<ns;k++){ sums[L+1][k]=sums[L][k]; sums[L+1][k+ns]=sums[L][k]+w; bits[sums[L][k]+w]=1; }
    ch[L]=i; dfs(i+1,L+1);
    for(int k=0;k<ns;k++) bits[sums[L][k]+w]=0;
  }
}
int main(int argc,char**argv){
  d=atoi(argv[1]); sq=atoi(argv[2]); MINM=atoi(argv[3]); out=fopen(argv[4],"w");
  int c[8]; nv=0;
  int tot=1; for(int i=0;i<d;i++) tot*=4;
  for(int x=0;x<tot;x++){ int y=x,s=0,mx=0; for(int i=0;i<d;i++){c[i]=y%4;y/=4;s+=c[i]; if(c[i]>mx)mx=c[i];}
    if(s<1||s>3) continue; if(sq&&mx>1) continue;
    long e=0,p=1; for(int i=0;i<d;i++){V[nv][i]=c[i]; e+=c[i]*p; p*=BASE;} enc[nv++]=e; }
  nb=1; for(int i=0;i<d;i++) nb*=BASE;
  bits=calloc(nb,1); sums[0][0]=0; bits[0]=1;
  for(int i=0;i<nv;i++){ for(int j=0;j<d;j++) fprintf(out,"%d",V[i][j]); fprintf(out,i<nv-1?" ":"\n"); }
  dfs(0,0);
  fprintf(stderr,"d=%d sq=%d nv=%d best=%d count(>=%d)=%ld\n",d,sq,nv,best,MINM,cnt);
  fclose(out);
}
