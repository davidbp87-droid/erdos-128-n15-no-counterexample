#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static int n,t,m,dcase;
static int pairs[200][2], npairs, pair_idx[32][32];
static int halves[20000][15], nhalf;
static int *edge_sets[200]; static int edge_sets_sz[200];
static signed char estate[200];
static short cur_[20000], und_[20000];
static int bad_count, sat_count;
static int deg_[32], und_deg[32];
static int present_total, undecided_total;
static long nodes=0;
static int trail[10000], trail_val[10000], trail_sz;
static struct timespec ts0;
static double elapsed(){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return (ts.tv_sec-ts0.tv_sec)+(ts.tv_nsec-ts0.tv_nsec)/1e9;}
static double time_limit=1e18; static int timed_out=0;
static int crit_queue[20000]; static int crit_sz; static char in_crit[20000];
// assign edge e to val; return 0 if contradiction (already opposite / degree cap exceeded handled by caller checks)
static int do_assign(int e,int val){
  if(estate[e]>=0) return estate[e]==val;
  estate[e]=val; trail[trail_sz]=e; trail_val[trail_sz]=val; trail_sz++;
  undecided_total--;
  int i=pairs[e][0],j=pairs[e][1];
  und_deg[i]--; und_deg[j]--;
  if(val){deg_[i]++;deg_[j]++;present_total++;}
  for(int s=0;s<edge_sets_sz[e];s++){
    int S=edge_sets[e][s];
    int before_bad = (cur_[S]+und_[S]<t);
    int before_sat = (cur_[S]>=t);
    und_[S]--; if(val)cur_[S]++;
    int after_bad=(cur_[S]+und_[S]<t);
    int after_sat=(cur_[S]>=t);
    bad_count+=after_bad-before_bad;
    sat_count+=after_sat-before_sat;
    if(cur_[S]<t && cur_[S]+und_[S]==t && !in_crit[S]){in_crit[S]=1;crit_queue[crit_sz++]=S;}
  }
  return 1;
}
static void undo_to(int mark){
  while(trail_sz>mark){
    trail_sz--; int e=trail[trail_sz], val=trail_val[trail_sz];
    int i=pairs[e][0],j=pairs[e][1];
    for(int s=0;s<edge_sets_sz[e];s++){
      int S=edge_sets[e][s];
      int before_bad=(cur_[S]+und_[S]<t);
      int before_sat=(cur_[S]>=t);
      und_[S]++; if(val)cur_[S]--;
      int after_bad=(cur_[S]+und_[S]<t);
      int after_sat=(cur_[S]>=t);
      bad_count+=after_bad-before_bad;
      sat_count+=after_sat-before_sat;
    }
    estate[e]=-1; undecided_total++;
    und_deg[i]++;und_deg[j]++;
    if(val){deg_[i]--;deg_[j]--;present_total--;}
  }
}
// propagate forced: triangles + degree cap. queue of newly present edges indices in trail from start
static int propagate(int start){
  int ti=start;
  for(;;){
  for(;ti<trail_sz;ti++){
    int e=trail[ti]; if(!trail_val[ti])continue;
    int i=pairs[e][0],j=pairs[e][1];
    for(int k=0;k<n;k++){ if(k==i||k==j)continue;
      int e1=pair_idx[i][k], e2=pair_idx[j][k];
      if(estate[e1]==1 && estate[e2]==1) return 0;
      if(estate[e1]==1 && estate[e2]<0){ if(!do_assign(e2,0))return 0; }
      if(estate[e2]==1 && estate[e1]<0){ if(!do_assign(e1,0))return 0; }
    }
    // degree cap
    int vs[2]={i,j};
    for(int q=0;q<2;q++){int v=vs[q];
      if(deg_[v]>dcase) return 0;
      if(deg_[v]==dcase){
        for(int k=0;k<n;k++){if(k==v)continue;int ee=pair_idx[v][k]; if(estate[ee]<0) do_assign(ee,0);}
      }
    }
  }
  if(crit_sz==0) break;
  // process critical sets: slack 0 => all undecided edges inside must be present
  int cs=crit_sz; crit_sz=0;
  for(int ci=0;ci<cs;ci++){int S=crit_queue[ci]; in_crit[S]=0;
    if(cur_[S]>=t || cur_[S]+und_[S]!=t) continue;
    for(int a=0;a<m;a++)for(int b=a+1;b<m;b++){
      int e=pair_idx[halves[S][a]][halves[S][b]];
      if(estate[e]<0) do_assign(e,1);
    }
  }
  if(bad_count>0) return 0;
  }
  return bad_count==0;
}
static int emin_total;
static int search(){
  nodes++;
  if((nodes&0xFFFFF)==0){ if(elapsed()>time_limit){timed_out=1;return 0;} fprintf(stderr,"nodes=%ld elapsed=%.0f present=%d undecided=%d sat=%d/%d\n",nodes,elapsed(),present_total,undecided_total,sat_count,nhalf); }
  if(sat_count==nhalf) return 1; // set rest absent: triangle-free maintained
  if(present_total+undecided_total<emin_total) return 0;
  // choose half set with min slack, cur<t
  int bestS=-1,bestSlack=1000;
  for(int S=nhalf-1;S>=0;S--){
    if(cur_[S]>=t)continue;
    int slack=cur_[S]+und_[S]-t;
    if(slack<bestSlack){bestSlack=slack;bestS=S; if(slack==0)break;}
  }
  if(bestS<0) return 1;
  // choose undecided edge inside bestS with max degree sum heuristic
  int bestE=-1,bestScore=1000000;
  for(int a=0;a<m;a++)for(int b=a+1;b<m;b++){
    int e=pair_idx[halves[bestS][a]][halves[bestS][b]];
    if(estate[e]>=0)continue;
    int i=pairs[e][0],j=pairs[e][1];
    int score=deg_[i]+deg_[j];
    if(score<bestScore){bestScore=score;bestE=e;}
  }
  if(bestE<0) return 0; // cur<t but no undecided: bad, shouldn't happen
  // branch present first if slack small? try present, then absent
  for(int branch=0;branch<2;branch++){
    int val = branch==0?0:1;
    int mark=trail_sz;
    int ok=do_assign(bestE,val);
    if(ok) ok=propagate(mark);
    if(ok && search()) return 1;
    undo_to(mark);
    if(timed_out) return 0;
  }
  return 0;
}
int main(int argc,char**argv){
  n=atoi(argv[1]); t=atoi(argv[2]); dcase=atoi(argv[3]); time_limit=atof(argv[4]);
  m=n/2; clock_gettime(CLOCK_MONOTONIC,&ts0);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)pair_idx[i][j]=-1;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){pair_idx[i][j]=pair_idx[j][i]=npairs;pairs[npairs][0]=i;pairs[npairs][1]=j;npairs++;}
  // halves
  int comb[15]; for(int i=0;i<m;i++)comb[i]=i;
  for(;;){
    for(int i=0;i<m;i++)halves[nhalf][i]=comb[i];
    nhalf++;
    int i; for(i=m-1;i>=0;i--){ if(comb[i]<n-m+i){comb[i]++; for(int j=i+1;j<m;j++)comb[j]=comb[j-1]+1; break;} }
    if(i<0)break;
  }
  for(int e=0;e<npairs;e++){
    int cnt=0; for(int S=nhalf-1;S>=0;S--){int in_i=0,in_j=0;for(int a=0;a<m;a++){if(halves[S][a]==pairs[e][0])in_i=1;if(halves[S][a]==pairs[e][1])in_j=1;} if(in_i&&in_j)cnt++;}
    edge_sets[e]=malloc(cnt*sizeof(int)); edge_sets_sz[e]=0;
    for(int S=nhalf-1;S>=0;S--){int in_i=0,in_j=0;for(int a=0;a<m;a++){if(halves[S][a]==pairs[e][0])in_i=1;if(halves[S][a]==pairs[e][1])in_j=1;} if(in_i&&in_j)edge_sets[e][edge_sets_sz[e]++]=S;}
  }
  for(int e=0;e<npairs;e++)estate[e]=-1;
  for(int S=nhalf-1;S>=0;S--){cur_[S]=0;und_[S]=m*(m-1)/2;}
  for(int i=0;i<n;i++)und_deg[i]=n-1;
  undecided_total=npairs;
  // emin by averaging: e*C(n-2,m-2)>=t*C(n,m)
  long long num=1,den=1; // compute binom ratio via loop
  // C(n,m)/C(n-2,m-2) = n(n-1)/(m(m-1))
  emin_total=(t*n*(n-1)+m*(m-1)-1)/(m*(m-1));
  // fix vertex0 neighbours 1..dcase
  int mark0=0;
  for(int j=1;j<n;j++) do_assign(pair_idx[0][j], j<=dcase?1:0);
  if(!propagate(0)){printf("UNSAT (initial)\n");return 20;}
  int r=search();
  if(timed_out){printf("UNKNOWN nodes=%ld time=%.1f\n",nodes,elapsed());return 0;}
  if(r){
    printf("SAT counterexample edges:");
    for(int e=0;e<npairs;e++) if(estate[e]==1)printf(" %d-%d",pairs[e][0],pairs[e][1]);
    printf("\nnodes=%ld time=%.1f\n",nodes,elapsed()); return 10;
  }
  printf("UNSAT nodes=%ld time=%.1f\n",nodes,elapsed()); return 20;
}
