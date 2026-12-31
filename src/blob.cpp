// Blob designs: n classes with weights w_i summing to v; a ticket is a union of whole classes with weight <= k.
// Covering every set of min(t,n) classes covers every t-set of points. Weighted local search, swap style.
// usage: blob v k t w1,w2,.. seconds seed [stop_below]   prints best and, if best<=stop_below, the tickets (as point lists)
#include <bits/stdc++.h>
using namespace std; typedef uint32_t u; typedef long long ll;
int main(int c,char**a){
  int v=atoi(a[1]),k=atoi(a[2]),t=atoi(a[3]);vector<int>w;{stringstream s(a[4]);string x;while(getline(s,x,','))w.push_back(stoi(x));}
  double sec=atof(a[5]);mt19937 r(atoi(a[6]));int show=c>7?atoi(a[7]):0;int n=w.size();
  if(accumulate(w.begin(),w.end(),0)!=v||n>20)return 2; t=min(t,n);
  vector<int>W(1u<<n);for(u m=1;m<(1u<<n);m++){int b=__builtin_ctz(m);W[m]=W[m&(m-1)]+w[b];}
  vector<u>rows,cols;vector<int>id(1u<<n,-1);
  for(u m=0;m<(1u<<n);m++){if(__builtin_popcount(m)==t){if(W[m]>k){puts("best=-1");return 0;}id[m]=rows.size();rows.push_back(m);}
    if(W[m]<=k){bool mx=true;for(int i=0;i<n&&mx;i++)if(!(m>>i&1)&&W[m]+w[i]<=k)mx=false;if(mx)cols.push_back(m);}}
  int R=rows.size(),C=cols.size();vector<vector<int>>cr(C),rc(R);ll nz=0;
  for(int j=0;j<C;j++){u m=cols[j];for(u s=m;s;s=(s-1)&m)if(__builtin_popcount(s)==t){cr[j].push_back(id[s]);rc[id[s]].push_back(j);if(++nz>40000000){puts("best=-1");return 0;}}}
  vector<ll>rw(R,1),sc(C,0);vector<int>cv(R,0),in(C,0),pos(R,-1),un,sol;vector<ll>ts(C,0);ll it=0;
  for(int i=0;i<R;i++){pos[i]=un.size();un.push_back(i);}for(int j=0;j<C;j++)sc[j]=cr[j].size();
  auto add=[&](int j){in[j]=1;sol.push_back(j);sc[j]=-sc[j];ll s=0;for(int i:cr[j]){if(cv[i]==0){int p=pos[i];un[p]=un.back();pos[un[p]]=p;un.pop_back();pos[i]=-1;for(int x:rc[i])if(x!=j)sc[x]-=rw[i];s-=0;}else if(cv[i]==1){for(int x:rc[i])if(in[x]&&x!=j){sc[x]+=rw[i];break;}}cv[i]++;}
    ll q=0;for(int i:cr[j])if(cv[i]==1)q+=rw[i];sc[j]=-q;};
  auto rem=[&](int j){in[j]=0;sol.erase(find(sol.begin(),sol.end(),j));for(int i:cr[j]){cv[i]--;if(cv[i]==0){pos[i]=un.size();un.push_back(i);for(int x:rc[i])if(x!=j)sc[x]+=rw[i];}else if(cv[i]==1){for(int x:rc[i])if(in[x]){sc[x]-=rw[i];break;}}}
    ll q=0;for(int i:cr[j])if(cv[i]==0)q+=rw[i];sc[j]=q;};
  auto pickrem=[&](int tabu){int b=-1;for(int j:sol)if(j!=tabu&&(b<0||sc[j]>sc[b]||(sc[j]==sc[b]&&ts[j]<ts[b])))b=j;return b;};
  vector<int>best;auto t0=chrono::steady_clock::now();int last=-1;
  while(1){
    if((it&63)==0&&chrono::duration<double>(chrono::steady_clock::now()-t0).count()>sec)break;
    it++;
    if(un.empty()){best=sol;int j=pickrem(-1);if(j<0)break;rem(j);ts[j]=it;continue;}
    if(!best.empty()&&sol.size()>=1){int j=pickrem(last);if(j>=0&&sol.size()+1>=best.size()){rem(j);ts[j]=it;}}
    int i=un[r()%un.size()];int b=-1;for(int x:rc[i])if(!in[x]&&ts[x]!=it&&(b<0||sc[x]>sc[b]||(sc[x]==sc[b]&&ts[x]<ts[b])))b=x;
    if(b<0)continue;
    add(b);ts[b]=it;last=b;
    for(int y:un){rw[y]++;for(int x:rc[y])sc[x]++;}
  }
  printf("best=%d rows=%d cols=%d it=%lld w=%s\n",best.empty()?-1:(int)best.size(),R,C,it,a[4]);
  if(!best.empty()&&(int)best.size()<=show){vector<int>st(n+1);for(int i=0;i<n;i++)st[i+1]=st[i]+w[i];
    for(int j:best){vector<int>p;vector<char>h(v);for(int i=0;i<n;i++)if(cols[j]>>i&1)for(int x=st[i];x<st[i+1];x++){p.push_back(x+1);h[x]=1;}
      for(int x=0;x<v&&(int)p.size()<k;x++)if(!h[x])p.push_back(x+1);sort(p.begin(),p.end());for(int x:p)printf("%d ",x);puts("");}}
}
