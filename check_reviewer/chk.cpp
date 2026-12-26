// independent MR checks: all list entries, and F/L of all 20000 chunks
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "mr.h"
int main(){
 std::vector<std::pair<u64,u64>> v; FILE*f=fopen("/root/w/pg3/post/cpap6_list.txt","r"); u64 s,d; while(fscanf(f,"%lu %lu",&s,&d)==2)v.push_back({s,d}); fclose(f);
 long bad=0,ord=0,seven=0;
 for(size_t i=1;i<v.size();i++) if(v[i].first<=v[i-1].first) ord++;
 #pragma omp parallel for reduction(+:bad,seven) schedule(dynamic,256)
 for(size_t i=0;i<v.size();i++){u64 s=v[i].first,d=v[i].second; bool ok= s+5*d<=200000000000000ULL;
  for(u64 x=s;x<=s+5*d;x++) if(isp(x)!=((x-s)%d==0)){ok=false;break;}
  if(!ok)bad++;
  u64 q=s+5*d+1; while(!isp(q))q++; if(q-(s+5*d)==d)seven++;}
 printf("list n=%zu bad=%ld unordered=%ld extends_to_7=%ld\n",v.size(),bad,ord,seven);
 long fl=0;
 #pragma omp parallel for reduction(+:fl) schedule(dynamic,16)
 for(long k=0;k<20000;k++){ char fn[256]; snprintf(fn,256,"/root/w/pg3/run/w%06ld.txt",k); FILE*f=fopen(fn,"r"); if(!f){fl++;continue;}
  long kk; u64 a,b,c; u64 F[12],L[12]; bool ok= fscanf(f,"K %ld %lu %lu %lu F",&kk,&a,&b,&c)==4 && kk==k && a==(u64)k*10000000000ULL && b==a+10000000000ULL;
  for(int i=0;i<12;i++) ok&= fscanf(f,"%lu",&F[i])==1;
  ok&= fscanf(f," L")==0; for(int i=0;i<12;i++) ok&= fscanf(f,"%lu",&L[i])==1; fclose(f);
  u64 x=a; for(int i=0;i<12;){ if(isp(x)){ok&=F[i]==x;i++;} x++; }
  x=b-1; for(int i=11;i>=0;){ if(isp(x)){ok&=L[i]==x;i--;} x--; }
  if(!ok)fl++; }
 printf("F/L/header bad chunks=%ld\n",fl);
}
