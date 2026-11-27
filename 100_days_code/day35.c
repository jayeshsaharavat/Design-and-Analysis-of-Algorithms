#include <stdio.h>
#include <limits.h>
int main(){
    int n; scanf("%d",&n); long long a,b,c; int ha=0,hb=0,hc=0;
    for(int i=0;i<n;i++){
        long long x; scanf("%lld",&x); if((ha&&x==a)||(hb&&x==b)||(hc&&x==c)) continue;
        if(!ha||x>a){ c=b;hc=hb;b=a;hb=ha;a=x;ha=1; }
        else if(!hb||x>b){ c=b;hc=hb;b=x;hb=1; }
        else if(!hc||x>c){ c=x;hc=1; }
    }
    if(hc) printf("%lld\n",c); else if(ha) printf("%lld\n",a); return 0;
}
