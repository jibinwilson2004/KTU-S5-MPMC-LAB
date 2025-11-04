#include <stdio.h>
#include <string.h>

#define N 32

// Sequential Allocation Simulation
void sequential(){
    int disk[N]={0}; // 0 free, 1 used
    int start=5,len=6;
    int ok=1; for(int i=start;i<start+len;i++) if(disk[i]) ok=0;
    if(ok){ for(int i=start;i<start+len;i++) disk[i]=1; }
    printf("Sequential: start=%d len=%d -> %s\n", start,len, ok?"ALLOCATED":"FAILED");
}

// Indexed Allocation Simulation
void indexed(){
    int disk[N]={0};
    int indexBlock=2; disk[indexBlock]=1;
    int fileBlocks[5]={3,7,9,10,12};
    for(int i=0;i<5;i++) if(disk[fileBlocks[i]]){ printf("Indexed: FAILED\n"); return; }
    for(int i=0;i<5;i++) disk[fileBlocks[i]]=1;
    printf("Indexed: index=%d blocks:", indexBlock); for(int i=0;i<5;i++) printf(" %d", fileBlocks[i]); printf("\n");
}

// Linked Allocation Simulation
typedef struct Node{ int block; int next; } Node;
void linked(){
    Node nodes[N]; for(int i=0;i<N;i++){ nodes[i].block=i; nodes[i].next=-1; }
    int chain[]={4,11,15,18,21};
    for(int i=0;i<4;i++) nodes[chain[i]].next=chain[i+1];
    printf("Linked: chain: ");
    int cur=chain[0]; while(cur!=-1){ printf("%d ", cur); cur=nodes[cur].next; }
    printf("\n");
}

int main(){
    sequential();
    indexed();
    linked();
    return 0;
}


