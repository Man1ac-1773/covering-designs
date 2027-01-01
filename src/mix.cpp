// Mixed covering codes K(t,b,R): t ternary then b binary coordinates, prescribed symmetry, weighted local search.
// usage: mix t b R seconds seed known outdir [short_seconds] [minorb] [maxorb]
// Random groups get short runs (60% of the time); the best few get the rest. Codes with size <= known are saved.
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64; typedef vector<int> VI;
struct Rng{u64 s;Rng(u64 x){s=88172645463325252ULL^(x*0x9E3779B97F4A7C15ULL);if(!s)s=1;for(int i=0;i<20;i++)(*this)();}u64 operator()(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}};
int T,B,n,R,V; VI q,pw; vector<vector<uint8_t>> dig; VI ballD;
static double now(){return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();}
struct El{VI to;vector<array<int,3>> s;}; // coordinate i moves to to[i], symbol x becomes s[i][x]
VI act(const El&e){VI p(V);for(int x=0;x<V;x++){int y=0;for(int i=0;i<n;i++)y+=pw[e.to[i]]*e.s[i][dig[x][i]];p[x]=y;}return p;}
El randel(Rng&r,int kind){El e;e.to.resize(n);iota(e.to.begin(),e.to.end(),0);e.s.assign(n,{0,1,2});
  if(kind!=0){ // coordinate permutation with cycles of one length m (plus fixed coordinates)
    int m=2+r()%6;for(int part=0;part<2;part++){int lo=part?T:0,sz=part?B:T;VI c(sz);iota(c.begin(),c.end(),lo);for(int i=sz-1;i>0;i--)swap(c[i],c[r()%(i+1)]);
      int mm=m;if(r()%4==0&&m%2==0)mm=m/2;if(mm<2)mm=2;int mx=sz/mm;int cy=mx?(r()%3?mx:r()%(mx+1)):0;for(int a=0;a<cy;a++)for(int j=0;j<mm;j++)e.to[c[a*mm+j]]=c[a*mm+(j+1)%mm];}}
  if(kind!=1)for(int i=0;i<n;i++){if(i<T){int a=r()%3;int f=(kind==2&&r()%3==0);for(int x=0;x<3;x++)e.s[i][x]=((f?3-x:x)+a)%3;}else if(r()%2)swap(e.s[i][0],e.s[i][1]);}
  return e;}
vector<VI> gens(u64 seed){Rng r(seed);int c=1+r()%3;vector<VI> g;for(int i=0;i<c;i++){int k=r()%4;VI p=act(randel(r,k==3?0:k));
    VI o=p;int ord=1;{ // order from cycle lengths, then take a power to get a small order
      vector<char> s(V,0);long L=1;for(int x=0;x<V&&L<100000;x++)if(!s[x]){long l=0;int y=x;while(!s[y]){s[y]=1;y=p[y];l++;}L=L/__gcd(L,l)*l;}ord=L;}
    if(ord>1){VI d;for(int j=2;j<=ord&&j<=16;j++)if(ord%j==0)d.push_back(j);if(!d.empty()){int w=d[r()%d.size()],e=ord/w;VI z(V);iota(z.begin(),z.end(),0);for(int a=0;a<e;a++)for(int x=0;x<V;x++)z[x]=p[z[x]];o=z;}}
    g.push_back(o);}
  return g;}
int orbits(const vector<VI>&g,VI&id,VI&rep,VI&cost){id.assign(V,-1);rep.clear();cost.clear();VI st;for(int x=0;x<V;x++)if(id[x]<0){int o=rep.size();rep.push_back(x);int c=0;st={x};id[x]=o;while(!st.empty()){int y=st.back();st.pop_back();c++;for(auto&p:g)if(id[p[y]]<0){id[p[y]]=o;st.push_back(p[y]);}}cost.push_back(c);}return rep.size();}
void ball(int x,VI&out){out.clear();function<void(int,int,int)> f=[&](int i,int y,int left){out.push_back(y);if(!left)return;for(int j=i;j<n;j++){int d=dig[x][j];for(int a=0;a<q[j];a++)if(a!=d)f(j+1,y+(a-d)*pw[j],left-1);}};f(0,x,R);}
int solve(const VI&id,const VI&rep,const VI&cost,double secs,u64 seed,VI&bs){Rng rnd(seed);int N=rep.size();vector<VI> cr(N),rc(N);VI bl;
  for(int j=0;j<N;j++){ball(rep[j],bl);VI&L=cr[j];for(int x:bl)L.push_back(id[x]);sort(L.begin(),L.end());L.erase(unique(L.begin(),L.end()),L.end());for(int r:L)rc[r].push_back(j);}
  VI w(N,1),cnt(N,0),sel,pos(N,-1),unc,up(N,-1);vector<long long> sc(N),stamp(N,0);for(int j=0;j<N;j++)sc[j]=cr[j].size();
  for(int r=0;r<N;r++){up[r]=r;unc.push_back(r);}
  long long it=0;int cst=0,best=INT_MAX;double end=now()+secs;
  auto add=[&](int j){for(int r:cr[j]){if(!cnt[r]){for(int c:rc[r])if(c!=j)sc[c]-=w[r];int l=unc.back();unc[up[r]]=l;up[l]=up[r];unc.pop_back();up[r]=-1;}else if(cnt[r]==1)for(int c:rc[r])if(pos[c]>=0){sc[c]-=w[r];break;}cnt[r]++;}
    long long o=0;for(int r:cr[j])if(cnt[r]==1)o+=w[r];sc[j]=o;pos[j]=sel.size();sel.push_back(j);cst+=cost[j];stamp[j]=it;};
  auto rem=[&](int j){int l=sel.back();sel[pos[j]]=l;pos[l]=pos[j];sel.pop_back();pos[j]=-1;cst-=cost[j];long long o=0;for(int r:cr[j]){cnt[r]--;if(!cnt[r]){for(int c:rc[r])if(c!=j)sc[c]+=w[r];up[r]=unc.size();unc.push_back(r);o+=w[r];}else if(cnt[r]==1)for(int c:rc[r])if(pos[c]>=0){sc[c]+=w[r];break;}}sc[j]=o;stamp[j]=it;};
  auto worst=[&](int tabu){int b=-1;for(int j:sel){if(j==tabu)continue;if(b<0){b=j;continue;}long long x=sc[j]*cost[b],y=sc[b]*cost[j];if(x<y||(x==y&&stamp[j]<stamp[b]))b=j;}return b;};
  int last=-1;while((it&31)||now()<end){it++;
    if(unc.empty()){if(cst<best){best=cst;bs=sel;}int j=worst(-1);if(j<0)break;rem(j);continue;}
    if(best<INT_MAX&&!sel.empty()){int j=worst(last);if(j>=0)rem(j);}
    int guard=0;last=-1;while(!unc.empty()&&guard++<50){int r=unc[rnd()%unc.size()],b=-1;for(int j:rc[r]){if(best<INT_MAX&&(stamp[j]==it||cst+cost[j]>=best))continue;if(b<0){b=j;continue;}long long x=sc[j]*cost[b],y=sc[b]*cost[j];if(x>y||(x==y&&stamp[j]<stamp[b]))b=j;}
      if(b<0)break;add(b);last=b;if(best<INT_MAX){for(int u:unc){w[u]++;for(int j:rc[u])sc[j]++;}if(cst+1>=best)break;}}}
  return best;}
int main(int c,char**a){if(c<8)return 2;T=atoi(a[1]);B=atoi(a[2]);R=atoi(a[3]);double secs=atof(a[4]);u64 seed=atoll(a[5]);int known=atoi(a[6]);string out=a[7];double sh=c>8?atof(a[8]):4;int lo=c>9?atoi(a[9]):30,hi=c>10?atoi(a[10]):4000;
  n=T+B;V=1;for(int i=0;i<n;i++){q.push_back(i<T?3:2);pw.push_back(V);V*=q[i];}dig.assign(V,vector<uint8_t>(n));for(int x=0;x<V;x++)for(int i=0;i<n;i++)dig[x][i]=x/pw[i]%q[i];
  if(lo>V/2)lo=V/2;
  double t0=now();int best=INT_MAX,tries=0;Rng r(seed);vector<pair<int,u64>> top;
  auto go=[&](u64 gs,double s,u64 sd){VI id,rep,cost,bs;auto g=gens(gs);int N=orbits(g,id,rep,cost);if(N<lo||N>hi)return -1;int z=solve(id,rep,cost,s,sd,bs);if(z<best){best=z;
      printf("%d %d %d best=%d known=%d orbits=%d of %d group=%llu t=%.0f%s\n",T,B,R,z,known,N,V,(unsigned long long)gs,now()-t0,z<known?" *** BEATS":z==known?" tie":"");fflush(stdout);
      if(z<=known&&out!="-"){ofstream o(out+"/K_"+to_string(T)+"_"+to_string(B)+"_"+to_string(R)+"_"+to_string(z)+".txt");vector<char> in(N,0);for(int j:bs)in[j]=1;for(int x=0;x<V;x++)if(in[id[x]]){for(int i=0;i<n;i++)o<<int(dig[x][i]);o<<'\n';}}}return z;};
  if(const char*e=getenv("GROUP")){go(strtoull(e,0,10),secs,r());return 0;} // rerun one group from its number
  while(now()-t0<secs*0.6){u64 gs=r()>>1;int z=go(gs,sh,r());if(z>0){tries++;top.push_back({z,gs});}}
  sort(top.begin(),top.end());int m=min<int>(6,top.size());double each=m?(t0+secs-now())/m:0;for(int i=0;i<m;i++)go(top[i].second,each,r());
  printf("%d %d %d final=%d known=%d groups=%d\n",T,B,R,best,known,tries);}
