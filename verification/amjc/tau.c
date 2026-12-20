#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int n,m; int eu[64],ev[64]; int alive[64];
int adj[16][16];
// odd cactus test on alive edges
int depth[16],par[16],pe[16],vis[16],mark[64];
int eid[16][16];
int ok_flag;
void dfs(int u){
  vis[u]=1;
  for(int w=0;w<n && ok_flag;w++){ int e=eid[u][w]; if(e<0||!alive[e]) continue;
    if(!vis[w]){ depth[w]=depth[u]+1; par[w]=u; pe[w]=e; dfs(w);} 
    else if(w!=par[u] && depth[w]<depth[u]){ // back edge u->w ancestor
      if((depth[u]-depth[w]+1)%2==0){ok_flag=0;return;}
      int x=u; while(x!=w){ int f=pe[x]; if(mark[f]){ok_flag=0;return;} mark[f]=1; x=par[x]; }
    }
  }
}
int oddcactus(){ memset(vis,0,sizeof vis); memset(mark,0,sizeof mark); ok_flag=1;
  for(int s=0;s<n&&ok_flag;s++) if(!vis[s]){depth[s]=0;par[s]=-1;dfs(s);} return ok_flag; }
int connected(){ int seen[16]={0},st[16],sp=0; seen[0]=1; st[sp++]=0; int c=1;
  while(sp){int u=st[--sp]; for(int w=0;w<n;w++) if(adj[u][w]&&!seen[w]){seen[w]=1;c++;st[sp++]=w;}} return c==n; }
int maxcut(){ int best=0; for(int mask=0;mask<(1<<(n-1));mask++){ int c=0; for(int e=0;e<m;e++){ int a=(mask>>eu[e])&1, b=(mask>>ev[e])&1; if(eu[e]==n-1)a=0; if(ev[e]==n-1)b=0; c+=(a!=b);} if(c>best)best=c;} return best; }
int comb[64]; int found;
int rec(int start,int k){ if(k==0){ return oddcactus(); }
  for(int i=start;i<=m-k;i++){ alive[i]=0; if(rec(i+1,k-1)){alive[i]=1;return 1;} alive[i]=1; } return 0; }
int tau_upto(int K){ for(int i=0;i<m;i++) alive[i]=1; for(int k=0;k<=K;k++) if(rec(0,k)) return k; return K+1; }
void build(){ m=0; memset(eid,-1,sizeof eid); for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(adj[i][j]){eu[m]=i;ev[m]=j;eid[i][j]=eid[j][i]=m;m++;} }
// score = tau - 2b (only test tau up to 2b+1)
int score(int *bout,int*tout){ build(); int b=maxcut()-n+1; int t=tau_upto(2*b+1); *bout=b;*tout=t; return t-2*b; }
unsigned long long rs=88172645463325252ULL; unsigned rnd(){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return (unsigned)rs; }
int main(int argc,char**argv){
  int N=atoi(argv[1]); int iters=atoi(argv[2]); rs+=atoi(argv[3]);
  int bestS=-100;
  for(int rep=0;rep<iters;rep++){
    n=N; memset(adj,0,sizeof adj);
    double p=0.3+0.6*(rnd()%1000)/1000.0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(rnd()%1000<p*1000) adj[i][j]=adj[j][i]=1;
    if(!connected()) continue;
    int b,t; int s=score(&b,&t);
    for(int step=0;step<300;step++){
      int i=rnd()%n,j=rnd()%n; if(i==j) continue; adj[i][j]^=1;adj[j][i]^=1;
      if(!connected()){adj[i][j]^=1;adj[j][i]^=1;continue;}
      int b2,t2; int s2=score(&b2,&t2);
      if(s2>=s){s=s2;b=b2;t=t2;} else {adj[i][j]^=1;adj[j][i]^=1;}
    }
    if(s>bestS){ bestS=s; build(); printf("n=%d score tau-2b=%d (b=%d tau=%d m=%d) edges:",n,s,b,t,m); for(int e=0;e<m;e++) printf(" %d-%d",eu[e],ev[e]); printf("\n"); fflush(stdout);} 
  }
  printf("best score %d\n",bestS);
}
