// independent segmented odd-only sieve; prints count, first/last 12, CPAP-k window counts, CPAP-6 starts for chunk k
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <vector>
#include <string>
typedef uint64_t u64;
int main(int argc,char**argv){
  const u64 CH=10000000000ULL; std::vector<uint32_t> base;
  { u64 lim=(u64)std::sqrt(2.1e14)+10; std::vector<char> c(lim+1,0); for(u64 i=3;i<=lim;i+=2) if(!c[i]){ base.push_back(i); for(u64 j=i*i;j<=lim;j+=2*i)c[j]=1; } }
  #pragma omp parallel for schedule(dynamic,1)
  for(int ai=1;ai<argc;ai++){
    u64 k=strtoull(argv[ai],0,10),a=k*CH,b=a+CH;
    const u64 BITS=1ULL<<22; // odd numbers per segment
    std::vector<u64> S(BITS/64); std::vector<u64> nx(base.size()); // next odd-index relative to a+1
    for(size_t i=0;i<base.size();i++){u64 p=base[i]; u64 m=(a+p-1)/p*p; if(m<p*p)m=p*p; if(!(m&1))m+=p; nx[i]=(m-(a+1))/2;}
    u64 cnt=0,prev=0,pd=0,run=0,W[64]={0}; u64 first[12],ring[12]; std::vector<std::pair<u64,u64>> X; u64 last5[6]={0};
    auto feed=[&](u64 q){
      if(cnt<12)first[cnt]=q; ring[cnt%12]=q;
      if(cnt){u64 d=q-prev; if(cnt>1 && d==pd){ run++; for(u64 j=3;j<=run+2&&j<64;j++)W[j]++; if(run+2>=6) X.push_back({q-5*d,d}); } else run=0; pd=d;}
      prev=q; cnt++; };
    if(a==0) feed(2);
    const u64 total=CH/2;
    for(u64 lo=0;lo<total;lo+=BITS){
      u64 len=total-lo<BITS?total-lo:BITS, hi=lo+len;
      for(auto&w:S)w=0;
      for(size_t i=0;i<base.size();i++){u64 j=nx[i],p=base[i]; while(j<hi){u64 r=j-lo; S[r>>6]|=1ULL<<(r&63); j+=p;} nx[i]=j;}
      if(a==0&&lo==0) S[0]|=1; // the number 1
      for(u64 w=0;w<(len+63)/64;w++){ u64 t=~S[w]; if(w*64+64>len) t&=(1ULL<<(len-w*64))-1;
        while(t){ u64 r=w*64+__builtin_ctzll(t); t&=t-1; feed(a+1+2*(lo+r)); } }
    }
    char fn[64]; snprintf(fn,64,"mine_%06lu.txt",k); FILE*f=fopen(fn,"w");
    fprintf(f,"K %lu %lu %lu %lu\nF",k,a,b,cnt); for(int i=0;i<12;i++)fprintf(f," %lu",first[i]); fprintf(f,"\nL"); for(int i=0;i<12;i++)fprintf(f," %lu",ring[(cnt+i)%12]); fprintf(f,"\n");
    for(int j=3;j<64;j++) if(W[j]) fprintf(f,"W %d %lu\n",j,W[j]);
    for(auto&x:X) fprintf(f,"X %lu %lu\n",x.first,x.second);
    fprintf(f,"E\n"); fclose(f);
  }
}
