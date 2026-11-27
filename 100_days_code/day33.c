#include <stdio.h>
#include <stdlib.h>
typedef struct Node{int data;struct Node*next;}Node;
int main(){
    int n,k; scanf("%d",&n); Node dummy={0,NULL},*tail=&dummy;
    for(int i=0;i<n;i++){ Node*p=malloc(sizeof(Node));scanf("%d",&p->data);p->next=NULL;tail->next=p;tail=p; }
    scanf("%d",&k); Node *fast=&dummy,*slow=&dummy;
    for(int i=0;i<=k;i++) fast=fast->next;
    while(fast){fast=fast->next;slow=slow->next;}
    Node *del=slow->next; slow->next=del->next; free(del);
    for(Node*p=dummy.next;p;p=p->next) printf("%d%c",p->data,p->next?' ':'\n'); return 0;
}
