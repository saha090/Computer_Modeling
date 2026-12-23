#include "source/Cloud.h"
#include <cassert>
#include <cstdio>
int main(){
 CloudRandom r(45);
 for(int j=0;j<6;++j){
 double sum=0;
 for(int i=0;i<100000;++i){
 Sample p=r.point(j);
 assert(p.x>=1&&p.y>=1&&p.z>=1&&p.x<=1023&&p.y<=1023&&p.z<=1023);
 double x=(p.x-512)/511.,y=(p.y-512)/511.,z=(p.z-512)/511.,rr=x*x+z*z;
 if(j==1||j==2)assert(rr+y*y<1.00001);
 if(j==2)assert(rr+y*y>.99999);
 if(j==3||j==4)assert(rr<1.00001);
 if(j==4)assert(rr>.99999);
 if(j==5)assert(rr<.25*(1-y)*(1-y)+.00001);
 sum+=j==5?y:rr;
 float c=r.colour();assert(c>0&&c<=1);
 }
 double expected[]={2./3,.4,2./3,.5,1,-.5};
 printf("%d: %.5f\n",j,sum/100000);
 assert(fabs(sum/100000-expected[j])<.01);
 }
}
