#include <stdio.h>
#include <string.h>
void expand(char s[],int l,int r,int *bs,int *bl){
    int n=strlen(s); while(l>=0 && r<n && s[l]==s[r]){ if(r-l+1>*bl){*bl=r-l+1;*bs=l;} l--;r++; }
}
int main(){
    char s[1000]; scanf("%999s",s); int start=0,len=0;
    for(int i=0;s[i];i++){ expand(s,i,i,&start,&len); expand(s,i,i+1,&start,&len); }
    for(int i=start;i<start+len;i++) putchar(s[i]); putchar('\n'); return 0;
}
