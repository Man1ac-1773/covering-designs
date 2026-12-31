// Covering designs with a prescribed symmetry group.
// usage: orbit v k t gens seconds seed outdir [maxcols] [stop_at]
// gens: generators separated by ':', each a comma list of images of 0..v-1.
// Whole orbits of k-sets are chosen by weighted local search (row weighting, as in RWLS set cover).
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64; typedef vector<uint8_t> Perm;
static u64 rs; static inline u64 rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
int main(int argc,char**argv){
  if(argc<8){fprintf(stderr,"bad args\n");return 2;}
  int v=atoi(argv[1]),k=atoi(argv[2]),t=atoi(argv[3]);
  double secs=atof(argv[5]); rs=88172645463325252ULL^(atoll(argv[6])*0x9E3779B97F4A7C15ULL); for(int i=0;i<20;i++)rnd();
  string out=argv[7]; size_t maxcols=argc>8?atoll(argv[8]):150000; int stopat=argc>9?atoi(argv[9]):0;
  if(v>64)return 2;
  vector<Perm> gens; Perm id(v); iota(id.begin(),id.end(),0);
  {stringstream ss(argv[4]);string g1;while(getline(ss,g1,':')){Perm p;stringstream q(g1);string x;while(getline(q,x,','))p.push_back(atoi(x.c_str()));Perm z=p;sort(z.begin(),z.end());if(z!=id){fprintf(stderr,"not a permutation\n");return 2;}gens.push_back(p);}}
  set<Perm> seen{id}; vector<Perm> G{id};
  for(size_t i=0;i<G.size();i++)for(auto&g:gens){Perm q(v);for(int x=0;x<v;x++)q[x]=g[G[i][x]];if(seen.insert(q).second){G.push_back(q);if(G.size()>4000)return 3;}}
  int g=G.size(), nb=(v+7)/8;
  vector<array<array<u64,256>,8>> T(g);
  for(int i=0;i<g;i++)for(int b=0;b<nb;b++)for(int y=0;y<256;y++){u64 r=0;for(int z=0;z<8;z++)if(y>>z&1&&b*8+z<v)r|=1ULL<<G[i][b*8+z];T[i][b][y]=r;}
  auto img=[&](int i,u64 x){u64 r=0;for(int b=0;b<nb;b++)r|=T[i][b][x>>(8*b)&255];return r;};
  vector<vector<u64>> C(v+1,vector<u64>(k+2,0));for(int i=0;i<=v;i++){C[i][0]=1;for(int j=1;j<=k+1&&j<=i;j++)C[i][j]=C[i-1][j-1]+(j<=i-1?C[i-1][j]:0);}
  auto rk=[&](u64 x){u64 r=0;int j=1;while(x){int b=__builtin_ctzll(x);r+=C[b][j++];x&=x-1;}return r;};
  auto next=[&](u64 x){u64 l=x&-x,r=x+l;return (((r^x)>>2)/l)|r;};
  auto t0=chrono::steady_clock::now(); auto el=[&]{return chrono::duration<double>(chrono::steady_clock::now()-t0).count();};
  u64 full=(v==64)?~0ULL:((1ULL<<v)-1);
  vector<int> row(C[v][t],-1); int R=0;
  {u64 x=(1ULL<<t)-1;for(u64 n=0;n<C[v][t];n++){if(row[n]<0){for(int i=0;i<g;i++)row[rk(img(i,x))]=R;R++;}if(n+1<C[v][t])x=next(x);}}
  vector<u64> rep; vector<int> cost;
  auto osize=[&](u64 x,bool&mn){int f=0;mn=true;for(int i=0;i<g;i++){u64 y=img(i,x);if(y<x){mn=false;return 0;}if(y==x)f++;}return g/f;};
  bool exact=C[v][k]<=60000000ULL && C[v][k]/g<=maxcols*2;
  if(exact){u64 x=(1ULL<<k)-1;for(u64 n=0;n<C[v][k];n++){bool mn;int z=osize(x,mn);if(mn){rep.push_back(x);cost.push_back(z);}if(n+1<C[v][k])x=next(x);}}
  else { // sample: random k-sets, plus unions of orbits of random subgroups (short orbits)
    unordered_set<u64> S; auto canon=[&](u64 x){u64 b=x;for(int i=0;i<g;i++)b=min(b,img(i,x));return b;};
    size_t tries=0; while(S.size()<maxcols&&tries++<maxcols*20&&el()<secs*0.3){u64 x=0;
      if(tries%3==0&&g>1){int h=1+rnd()%(g-1);int guard=0;while(__builtin_popcountll(x)<k&&guard++<60){u64 o=1ULL<<(rnd()%v),y=o;do{y=img(h,y);o|=y;}while(y!=(o&-o)&&__builtin_popcountll(o)<=k&&y!=(1ULL<<__builtin_ctzll(o))&&(img(h,y)&~o));if(__builtin_popcountll(x|o)<=k)x|=o;}if(__builtin_popcountll(x)!=k)continue;}
      else while(__builtin_popcountll(x)<k)x|=1ULL<<(rnd()%v);
      S.insert(canon(x&full));}
    for(u64 x:S){bool mn;int z=osize(x,mn);rep.push_back(x);cost.push_back(z);} }
  int N=rep.size(); vector<vector<int>> cr(N); vector<vector<int>> rc(R); size_t nnz=0;
  for(int j=0;j<N;j++){int p[64],n=0;for(u64 x=rep[j];x;x&=x-1)p[n++]=__builtin_ctzll(x);vector<int>&L=cr[j];
    u64 y=(1ULL<<t)-1,E=C[k][t];for(u64 q=0;q<E;q++){u64 z=0;for(u64 w=y;w;w&=w-1)z|=1ULL<<p[__builtin_ctzll(w)];L.push_back(row[rk(z)]);if(q+1<E)y=next(y);}
    sort(L.begin(),L.end());L.erase(unique(L.begin(),L.end()),L.end());nnz+=L.size();if(nnz>30000000)return 4;for(int r:L)rc[r].push_back(j);}
  for(auto&L:rc)if(L.empty())return 5;
  vector<int> w(R,1),cnt(R,0),sel,pos(N,-1),unc,upos(R,-1);vector<long long> sc(N,0),stamp(N,0);
  for(int j=0;j<N;j++)sc[j]=cr[j].size();
  long long it=0;long cst=0,best=LONG_MAX;vector<int> bs;
  for(int r=0;r<R;r++){upos[r]=unc.size();unc.push_back(r);}
  auto add=[&](int j){for(int r:cr[j]){if(cnt[r]==0){for(int q:rc[r])if(q!=j)sc[q]-=w[r];int l=unc.back();unc[upos[r]]=l;upos[l]=upos[r];unc.pop_back();upos[r]=-1;}else if(cnt[r]==1){for(int s2:rc[r])if(pos[s2]>=0){sc[s2]-=w[r];break;}}cnt[r]++;}
    long long o=0;for(int r:cr[j])if(cnt[r]==1)o+=w[r];sc[j]=o;pos[j]=sel.size();sel.push_back(j);cst+=cost[j];stamp[j]=it;};
  auto rem=[&](int j){int l=sel.back();sel[pos[j]]=l;pos[l]=pos[j];sel.pop_back();pos[j]=-1;cst-=cost[j];long long o=0;
    for(int r:cr[j]){cnt[r]--;if(cnt[r]==0){for(int q:rc[r])if(q!=j)sc[q]+=w[r];upos[r]=unc.size();unc.push_back(r);o+=w[r];}else if(cnt[r]==1){for(int s2:rc[r])if(pos[s2]>=0){sc[s2]+=w[r];break;}}}sc[j]=o;stamp[j]=it;};
  auto worst=[&](int tabu){int b=-1;for(int j:sel){if(j==tabu)continue;if(b<0){b=j;continue;}long long x=sc[j]*cost[b],y=sc[b]*cost[j];if(x<y||(x==y&&stamp[j]<stamp[b]))b=j;}return b;};
  double tb=0;int last=-1;
  while((it&63)||el()<secs){it++;
    if(unc.empty()){if(cst<best){best=cst;bs=sel;tb=el();if(best<=stopat)break;}int j=worst(-1);if(j<0)break;rem(j);continue;}
    if(best<LONG_MAX&&!sel.empty()){int j=worst(last);if(j>=0)rem(j);}
    int guard=0;last=-1;
    while(!unc.empty()&&guard++<50){int r=unc[rnd()%unc.size()];int b=-1;for(int j:rc[r]){if(stamp[j]==it&&best<LONG_MAX)continue;if(best<LONG_MAX&&cst+cost[j]>=best)continue;if(b<0){b=j;continue;}long long x=sc[j]*cost[b],y=sc[b]*cost[j];if(x>y||(x==y&&stamp[j]<stamp[b]))b=j;}
      if(b<0)break;add(b);last=b;if(best<LONG_MAX){for(int q:unc){w[q]++;for(int j:rc[q])sc[j]++;}if(guard>=1&&cst+1>=best)break;}}
  }
  printf("%d %d %d best=%ld group=%d rows=%d cols=%d exact=%d it=%lld tbest=%.1f\n",v,k,t,best==LONG_MAX?-1:best,g,R,N,(int)exact,it,tb);
  long sm=getenv("SAVEMAX")?atol(getenv("SAVEMAX")):LONG_MAX;if(best<LONG_MAX&&best<=sm&&out!="-"){string f=out+"/"+to_string(v)+"_"+to_string(k)+"_"+to_string(t)+"_"+to_string(best)+".txt";if(!ifstream(f)){ofstream o(f);for(int j:bs){set<u64> O;for(int i=0;i<g;i++)O.insert(img(i,rep[j]));for(u64 x:O){bool first=true;for(;x;x&=x-1){if(!first)o<<' ';o<<__builtin_ctzll(x)+1;first=false;}o<<'\n';}}}}
}
