#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
static int Dv[7]={2,4,6,10,20,50,100};
static long long best[7],run[7],runstart[7],bestfirst[7],bestlast[7],bad[7];
static long long pi_cnt=0,prev=0;
static long long checkpoints[12]; static int nck=0,ckidx=0;
static void snapshot(long long X){
 printf("CKPT X=%lld pi=%lld",X,pi_cnt);
 for(int i=0;i<7;i++)printf(" D%d:R=%lld,first=%lld,last=%lld,B=%lld",Dv[i],best[i],bestfirst[i],bestlast[i],bad[i]);
 printf("\n");fflush(stdout);
}
static void prime(long long p){
 while(ckidx<nck && p>checkpoints[ckidx]){snapshot(checkpoints[ckidx]);ckidx++;}
 pi_cnt++;
 if(prev==0){for(int i=0;i<7;i++){run[i]=1;runstart[i]=p;best[i]=1;bestfirst[i]=p;bestlast[i]=p;}}
 else{long long g=p-prev;
  for(int i=0;i<7;i++){
   if(g<=Dv[i]){bad[i]++;run[i]=1;runstart[i]=p;}
   else{run[i]++; if(run[i]>best[i]){best[i]=run[i];bestfirst[i]=runstart[i];bestlast[i]=p;
     printf("RECORD D=%d R=%lld first=%lld last=%lld\n",Dv[i],best[i],bestfirst[i],bestlast[i]);fflush(stdout);}}
  }}
 prev=p;
}
int main(int argc,char**argv){
 long long X=atoll(argv[1]);
 for(long long c=1000;c<=X;c*=10)checkpoints[nck++]=c;
 if(nck==0||checkpoints[nck-1]!=X)checkpoints[nck++]=X;
 long long lim=sqrt((double)X)+1;
 char *comp=calloc(lim+1,1); long long *pr=malloc((lim+1)*8); int np=0;
 for(long long i=2;i<=lim;i++)if(!comp[i]){pr[np++]=i; if(i*i<=lim)for(long long j=i*i;j<=lim;j+=i)comp[j]=1;}
 prime(2);
 const long long SEG=1<<20; // odd count
 unsigned char *seg=malloc(SEG);
 for(long long low=3;low<=X;low+=2*SEG){
  long long high=low+2*SEG-2; if(high>X)high=X;
  long long cnt=(high-low)/2+1;
  memset(seg,1,cnt);
  for(int i=1;i<np;i++){long long p=pr[i]; if(p*p>high)break;
   long long start=(low+p-1)/p*p; if(start<p*p)start=p*p; if((start&1)==0)start+=p;
   for(long long j=start;j<=high;j+=2*p)seg[(j-low)/2]=0;}
  for(long long i=0;i<cnt;i++)if(seg[i])prime(low+2*i);
 }
 while(ckidx<nck){snapshot(checkpoints[ckidx]);ckidx++;}
 printf("DONE X=%lld pi=%lld\n",X,pi_cnt);
 return 0;
}
