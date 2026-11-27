#include <stdio.h>
int main(){
    int n; scanf("%d",&n); int a[n]; for(int i=0;i<n;i++) scanf("%d",&a[i]);
    for(int i=0;i<n;i++){
        while(a[i]>=1 && a[i]<=n && a[a[i]-1]!=a[i]){ int t=a[i];a[i]=a[t-1];a[t-1]=t; }
    }
    for(int i=0;i<n;i++) if(a[i]!=i+1){ printf("%d\n",i+1); return 0; }
    printf("%d\n",n+1); return 0;
}
