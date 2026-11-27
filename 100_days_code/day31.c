#include <stdio.h>
#include <string.h>
int main(){
    char s[2000],p[1000]; scanf("%1999s%999s",s,p); int n=strlen(s),m=strlen(p);
    int need[256]={0},win[256]={0}; for(int i=0;i<m;i++) need[(unsigned char)p[i]]++;
    for(int i=0;i<n;i++){
        win[(unsigned char)s[i]]++;
        if(i>=m) win[(unsigned char)s[i-m]]--;
        if(i>=m-1){ int ok=1; for(int c=0;c<256;c++) if(win[c]!=need[c]){ok=0;break;} if(ok) printf("%d ",i-m+1); }
    }
    printf("\n"); return 0;
}
