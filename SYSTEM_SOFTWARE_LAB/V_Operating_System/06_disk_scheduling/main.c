#include <stdio.h>
#include <stdlib.h>

int absint(int x){ return x<0?-x:x; }

void fcfs(int req[], int n, int head){
    int total=0, cur=head;
    printf("FCFS: ");
    for(int i=0;i<n;i++){ total+=absint(req[i]-cur); cur=req[i]; printf("%d ", cur);} printf("\nTotal movement=%d\n\n", total);
}

int cmp(const void*a,const void*b){ return *(int*)a-*(int*)b; }

void scan(int req[], int n, int head, int max){
    int *a=malloc(n*sizeof(int)); for(int i=0;i<n;i++) a[i]=req[i]; qsort(a,n,sizeof(int),cmp);
    int total=0, cur=head; printf("SCAN: ");
    int pos=0; while(pos<n && a[pos]<head) pos++;
    for(int i=pos;i<n;i++){ total+=absint(a[i]-cur); cur=a[i]; printf("%d ", cur);} // up
    total+=absint(max-cur); cur=max;
    for(int i=pos-1;i>=0;i--){ total+=absint(a[i]-cur); cur=a[i]; printf("%d ", cur);} // down
    printf("\nTotal movement=%d\n\n", total); free(a);
}

void cscan(int req[], int n, int head, int max){
    int *a=malloc(n*sizeof(int)); for(int i=0;i<n;i++) a[i]=req[i]; qsort(a,n,sizeof(int),cmp);
    int total=0, cur=head; printf("C-SCAN: ");
    int pos=0; while(pos<n && a[pos]<head) pos++;
    for(int i=pos;i<n;i++){ total+=absint(a[i]-cur); cur=a[i]; printf("%d ", cur);} // up
    total+=absint(max-cur); cur=0; total+=max; // jump to 0
    for(int i=0;i<pos;i++){ total+=absint(a[i]-cur); cur=a[i]; printf("%d ", cur);} // up again
    printf("\nTotal movement=%d\n\n", total); free(a);
}

int main(){
    int req[]={98,183,37,122,14,124,65,67}; int n=sizeof(req)/sizeof(req[0]);
    int head=53, max=199;
    fcfs(req,n,head);
    scan(req,n,head,max);
    cscan(req,n,head,max);
    return 0;
}


