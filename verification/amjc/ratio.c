// For dissociated sets of vectors in Z>=0^d (|v|_1<=3; optionally 0/1), with m > base*d,
// compute t = min size of a set of coordinates meeting the support of every cubic vector,
// and report the max of (m - base*d)/t.  base = 2 (unrestricted) or 1.5 (squarefree).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int d,sq; double base; int nv; int V[400][8]; long enc[400]; int supp[400]; int cubic[400];
long BASE=48; unsigned char *bits; long sums[16][1<<15]; int ch[20];
double bestr=-1; int bestm=0; long cnt=0; int maxm=0; int bestset[20], bestL;
int mintrans(int L){ // min hitting set over coordinates
  int masks[20],k=0; for(int i=0;i<L;i++) if(cubic[ch[i]]) masks[k++]=supp[ch[i]];
  if(k==0) return 0;
  int best=99; for(int S=0;S<(1<<d);S++){ int ok=1; for(int j=0;j<k;j++) if(!(masks[j]&S)){ok=0;break;}
    if(ok){int c=__builtin_popcount(S); if(c<best)best=c;} } return best; }
void dfs(int start,int L){
  if(L>maxm) maxm=L;
  if(L>base*d){ int t=mintrans(L); double r = t? (L-base*d)/t : 1e9; cnt++;
     if(r>bestr){bestr=r; bestL=L; memcpy(bestset,ch,sizeof(int)*L);} }
  if(L>=15) return; int ns=1<<L;
  for(int i=start;i<nv;i++){ long w=enc[i]; int ok=1;
    for(int k=0;k<ns;k++) if(bits[sums[L][k]+w]){ok=0;break;}
    if(!ok) continue;
    for(int k=0;k<ns;k++){ sums[L+1][k]=sums[L][k]; sums[L+1][k+ns]=sums[L][k]+w; bits[sums[L][k]+w]=1; }
    ch[L]=i; dfs(i+1,L+1);
    for(int k=0;k<ns;k++) bits[sums[L][k]+w]=0; }
}
int main(int argc,char**argv){ d=atoi(argv[1]); sq=atoi(argv[2]); base=sq?1.5:2.0;
  int c[8]; nv=0; int tot=1; for(int i=0;i<d;i++) tot*=4;
  for(int x=0;x<tot;x++){ int y=x,s=0,mx=0; for(int i=0;i<d;i++){c[i]=y%4;y/=4;s+=c[i]; if(c[i]>mx)mx=c[i];}
    if(s<1||s>3) continue; if(sq&&mx>1) continue;
    long e=0,p=1; int sp=0; for(int i=0;i<d;i++){V[nv][i]=c[i]; e+=c[i]*p; p*=BASE; if(c[i]) sp|=1<<i;}
    enc[nv]=e; supp[nv]=sp; cubic[nv]=(s==3); nv++; }
  long nb=1; for(int i=0;i<d;i++) nb*=BASE; bits=calloc(nb,1); bits[0]=1; sums[0][0]=0;
  dfs(0,0);
  printf("d=%d sq=%d maxm=%d sets_above_base=%ld best (m-base*d)/t=%.4f with m=%d :",d,sq,maxm,cnt,bestr,bestL);
  for(int i=0;i<bestL;i++){ printf(" "); for(int j=0;j<d;j++) printf("%d",V[bestset[i]][j]); } printf("\n");
}
