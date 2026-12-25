// Independent check of Erdos #931 list: smallest-prime-factor sieve, direct distinct-prime union per block.
#include <bits/stdc++.h>
using namespace std; typedef uint64_t u64;
int main(){
  const uint32_t N=100000000; const int K=29; const int P=10;
  vector<uint32_t> spf(N+K+1,0), pl;
  for(uint32_t i=2;i<=N+K;i++){ if(!spf[i]){spf[i]=i;pl.push_back(i);} for(uint32_t p:pl){ if(p>spf[i]||(u64)p*i>N+K) break; spf[p*i]=p; } }
  auto h=[](u64 p){ u64 x=p*0xD6E8FEB86659FD93ULL; x^=x>>32; x*=0xD6E8FEB86659FD93ULL; x^=x>>32; return x|1; };
  set<tuple<int,u64,int,u64>> out;
  struct E{u64 h; uint32_t n; uint32_t k; bool operator<(const E&o)const{return h<o.h;}};
  vector<E> A; A.reserve((u64)(N+1)*(K-2)/P+5000000);
  for(int pass=0;pass<P;pass++){
    A.clear();
    for(uint32_t n=0;n<=N;n++){ uint32_t seen[160]; int c=0; u64 H=0;
      for(int j=1;j<=K;j++){ uint32_t m=n+j; while(m>1){ uint32_t p=spf[m]; do m/=p; while(m%p==0); bool f=false; for(int i=0;i<c;i++) if(seen[i]==p){f=true;break;} if(!f){seen[c++]=p; H+=h(p);} }
        if(j>=3 && (H>>32)%P==(u64)pass) A.push_back({H,n,(uint32_t)j}); } }
    sort(A.begin(),A.end());
    for(size_t i=0,j;i<A.size();i=j){ for(j=i+1;j<A.size()&&A[j].h==A[i].h;j++); if(j-i<2) continue;
      for(size_t a=i;a<j;a++) for(size_t b=i;b<j;b++) if(A[a].k>=A[b].k && (u64)A[b].n>=(u64)A[a].n+A[a].k) out.insert({A[a].k,A[a].n,A[b].k,A[b].n}); }
    fprintf(stderr,"pass %d done, %zu entries\n",pass+1,A.size());
  }
  for(auto&[a,b,c,d]:out) printf("%d %llu %d %llu\n",a,(unsigned long long)b,c,(unsigned long long)d);
}
