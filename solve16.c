#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
// odd index i <-> n=2i+1, i=0..M-1, X=2M-1
int main(int argc,char**argv){
 long long X=atoll(argv[1]); long long M=(X+1)/2;
 size_t W=(M+63)/64;
 uint64_t *prime=calloc(W,8), *rep=calloc(W,8);
 for(long long i=0;i<M;i++) prime[i>>6]|=1ULL<<(i&63);
 prime[0]&=~1ULL; // 1 not prime
 for(long long p=3;p*p<=X;p+=2){
   long long ip=(p-1)/2;
   if(prime[ip>>6]>>(ip&63)&1){
     for(long long j=p*p;j<=X;j+=2*p){ long long ij=(j-1)/2; prime[ij>>6]&=~(1ULL<<(ij&63)); }
   }
 }
 // rep: n=p+2^k. k=0: p=n-1 even, only p=2 => n=3. k>=1: shift index by 2^(k-1)
 rep[1>>6]|=1ULL<<(1&63); // n=3
 for(int k=1;(1LL<<k)<X;k++){
   long long sh=1LL<<(k-1); size_t ws=sh>>6; int bs=sh&63;
   for(size_t i=W;i-- >0;){
     uint64_t v=0;
     if(i>=ws){ v=prime[i-ws]<<bs; if(bs&&i-ws>0) v|=prime[i-ws-1]>>(64-bs); }
     rep[i]|=v;
   }
 }
 long long checkpoints[]={9,99,999,9999,99999,999999,9999999,99999999,999999999LL};
 long long cnt=0, run=0, bestrun=0, beststart=0, curstart=0;
 int ci=0;
 for(long long i=0;i<M;i++){
   long long n=2*i+1;
   int exc=!(rep[i>>6]>>(i&63)&1);
   if(exc){ cnt++; if(run==0)curstart=n; run++; if(run>bestrun){bestrun=run;beststart=curstart;} }
   else run=0;
   while(ci<9 && checkpoints[ci]==n){ printf("X<=%lld exceptions=%lld density=%.8f\n",n+1,cnt,(double)cnt/(n+1)); ci++; }
   // also checkpoint at even X handled by caller using odd X=10^k-1? print separately below
 }
 printf("final X=%lld exceptions=%lld density=%.10f longest_run=%lld at %lld\n",X,cnt,(double)cnt/X,bestrun,beststart);
 // first exceptions
 printf("first:");
 int shown=0;
 for(long long i=0;i<M&&shown<60;i++) if(!(rep[i>>6]>>(i&63)&1)){ printf(" %lld",2*i+1); shown++; }
 printf("\n");
 return 0;
}
