// Erdos #931: n1<n2, blocks (n1+1..n1+k1), (n2+1..n2+k2), k1>=k2>=3, n2>=n1+k1, same prime divisors.
// usage: s N K passes   (n1,n2 <= N, k<=K)
#include <bits/stdc++.h>
#include <parallel/algorithm>
#include <omp.h>
using namespace std; typedef uint64_t u64;
static inline u64 mix(u64 x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
u64 N; int K; vector<uint32_t> primes;
// visit every (n,k,H) with 0<=n<=N, 3<=k<=K
template<class F> void visit(F f){
  const u64 SEG=1<<17;
  #pragma omp parallel
  {
    int tid=omp_get_thread_num();
    vector<u64> S(SEG+K+1), rem(SEG+K+1), rs(64);
    for(int p=2;p<64;p++) rs[p]=mix(p);
    #pragma omp for schedule(dynamic,4)
    for(long long seg=0;seg<=(long long)(N/SEG);seg++){
      u64 lo=seg*SEG+1, hi=min((u64)(seg+1)*SEG, N+1)+K; size_t L=hi-lo+1;  // numbers lo..hi
      for(size_t i=0;i<L;i++){S[i]=0;rem[i]=lo+i;}
      for(uint32_t p:primes){ if((u64)p*p>hi) break; u64 r=mix(p);
        for(u64 m=(lo+p-1)/p*p;m<=hi;m+=p){ size_t i=m-lo; S[i]+=r; do rem[i]/=p; while(rem[i]%p==0);} }
      for(size_t i=0;i<L;i++) if(rem[i]>1) S[i]+=mix(rem[i]);
      // T[j][m] = S(m) minus r(p) for primes p<j dividing m
      u64 nlo=lo-1, nhi=min((u64)(seg+1)*SEG-1, N);
      for(u64 n=nlo;n<=nhi;n++){
        u64 H=0;
        for(int j=1;j<=K;j++){ u64 m=n+j; u64 v=S[m-lo];
          // subtract primes already present in the window (p<j)
          if(j>2 && m%2==0) v-=rs[2];
          if(j>3 && m%3==0) v-=rs[3];
          if(j>5 && m%5==0) v-=rs[5];
          if(j>7 && m%7==0) v-=rs[7];
          if(j>11&& m%11==0) v-=rs[11];
          if(j>13&& m%13==0) v-=rs[13];
          if(j>17&& m%17==0) v-=rs[17];
          if(j>19&& m%19==0) v-=rs[19];
          if(j>23&& m%23==0) v-=rs[23];
          if(j==2 && false){}
          H+=v; if(j>=3) f(tid,n,j,H);
        }
      }
    }
  }
}
int main(int argc,char**argv){
  N=strtoull(argv[1],0,10); K=atoi(argv[2]); u64 P=atoi(argv[3]); assert(K<=29);
  { u64 lim=sqrt((double)N+K)+100; vector<bool> c(lim+1); for(u64 i=2;i<=lim;i++) if(!c[i]){primes.push_back(i); for(u64 j=i*i;j<=lim;j+=i)c[j]=1;} }
  int T=omp_get_max_threads(); u64 total=(N+1)*(K-2); u64 cap=total/P+total/P/50+1000000;
  u64* A=(u64*)malloc(cap*8); vector<array<u64,4>> found;
  for(u64 pass=0;pass<P;pass++){
    atomic<u64> pos{0}; const int B=4096; vector<vector<u64>> buf(T);
    for(auto&b:buf) b.reserve(B);
    visit([&](int t,u64 n,int k,u64 H){ if((u64)(((__uint128_t)H*P)>>64)!=pass) return; auto&b=buf[t]; b.push_back(H); if(b.size()==B){ u64 o=pos.fetch_add(B); assert(o+B<=cap); memcpy(A+o,b.data(),B*8); b.clear(); } });
    for(auto&b:buf){ u64 o=pos.fetch_add(b.size()); memcpy(A+o,b.data(),b.size()*8); }
    u64 M=pos; __gnu_parallel::sort(A,A+M,__gnu_parallel::quicksort_tag()); 
    unordered_set<u64> dup; for(u64 i=1;i<M;i++) if(A[i]==A[i-1]) dup.insert(A[i]);
    fprintf(stderr,"pass %llu/%llu entries %llu dup %zu\n",(unsigned long long)pass+1,(unsigned long long)P,(unsigned long long)M,dup.size());
    if(dup.empty()) continue;
    // bitmap prefilter
    vector<bool> bm(1<<26); for(u64 h:dup) bm[h&((1<<26)-1)]=1;
    vector<vector<pair<u64,pair<u64,int>>>> hit(T);
    visit([&](int t,u64 n,int k,u64 H){ if(bm[H&((1<<26)-1)] && dup.count(H)) hit[t].push_back({H,{n,k}}); });
    vector<pair<u64,pair<u64,int>>> all; for(auto&h:hit) all.insert(all.end(),h.begin(),h.end()); sort(all.begin(),all.end());
    for(size_t i=0,j;i<all.size();i=j){ for(j=i;j<all.size()&&all[j].first==all[i].first;j++);
      for(size_t a=i;a<j;a++) for(size_t b=i;b<j;b++){ u64 n1=all[a].second.first,n2=all[b].second.first; int k1=all[a].second.second,k2=all[b].second.second;
        if(k1>=k2 && n2>=n1+k1){ printf("%d %llu %d %llu\n",k1,(unsigned long long)n1,k2,(unsigned long long)n2); } } }
    fflush(stdout);
  }
  fprintf(stderr,"DONE\n");
}
