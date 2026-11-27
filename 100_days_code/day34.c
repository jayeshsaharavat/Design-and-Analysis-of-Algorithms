#include <stdio.h>
int main(){
    double n; scanf("%lf",&n); if(n<0){printf("Invalid input\n");return 0;} if(n==0){printf("0.000000\n");return 0;}
    double x=n<1?1:n;
    for(int i=0;i<100;i++) x=(x+n/x)/2.0;
    printf("%.6f\n",x); return 0;
}
