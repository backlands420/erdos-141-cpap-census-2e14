#include <cstdint>
typedef uint64_t u64; typedef __uint128_t u128;
static u64 mm(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static bool isp(u64 n){ if(n<2)return false; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
 for(u64 p:sp){if(n%p==0)return n==p;}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
 for(u64 a:{2,3,5,7,11,13,17,19,23,29,31,37}){u64 x=1,b=a,e=d;while(e){if(e&1)x=mm(x,b,n);b=mm(b,b,n);e>>=1;}
  if(x==1||x==n-1)continue;int r=1;for(;r<s;r++){x=mm(x,x,n);if(x==n-1)break;} if(r==s)return false;}
 return true;}
