#include <stdio.h>

int find_fifo_victim(int q[], int front){ return front; }

int find_lru_victim(int lastUsed[], int f){
    int idx=0; for(int i=1;i<f;i++) if(lastUsed[i]<lastUsed[idx]) idx=i; return idx;
}

int find_lfu_victim(int freq[], int f){
    int idx=0; for(int i=1;i<f;i++) if(freq[i]<freq[idx]) idx=i; return idx;
}

void simulate_fifo(int ref[], int n, int f){
    int frame[f]; for(int i=0;i<f;i++) frame[i]=-1;
    int front=0, faults=0;
    for(int i=0;i<n;i++){
        int hit=0; for(int j=0;j<f;j++) if(frame[j]==ref[i]){ hit=1; break; }
        if(!hit){ frame[front]=ref[i]; front=(front+1)%f; faults++; }
    }
    printf("FIFO faults=%d\n", faults);
}

void simulate_lru(int ref[], int n, int f){
    int frame[f]; for(int i=0;i<f;i++) frame[i]=-1; int last[f]; for(int i=0;i<f;i++) last[i]=-1;
    int faults=0;
    for(int t=0;t<n;t++){
        int p=ref[t], hit=-1; for(int j=0;j<f;j++) if(frame[j]==p){ hit=j; break; }
        if(hit!=-1){ last[hit]=t; continue; }
        int free=-1; for(int j=0;j<f;j++) if(frame[j]==-1){ free=j; break; }
        int v = (free!=-1)?free:find_lru_victim(last,f);
        frame[v]=p; last[v]=t; faults++;
    }
    printf("LRU faults=%d\n", faults);
}

void simulate_lfu(int ref[], int n, int f){
    int frame[f]; for(int i=0;i<f;i++) frame[i]=-1; int freq[f]; for(int i=0;i<f;i++) freq[i]=0;
    int faults=0;
    for(int t=0;t<n;t++){
        int p=ref[t], hit=-1; for(int j=0;j<f;j++) if(frame[j]==p){ hit=j; break; }
        if(hit!=-1){ freq[hit]++; continue; }
        int free=-1; for(int j=0;j<f;j++) if(frame[j]==-1){ free=j; break; }
        int v = (free!=-1)?free:find_lfu_victim(freq,f);
        frame[v]=p; freq[v]=1; faults++;
    }
    printf("LFU faults=%d\n", faults);
}

int main(){
    int ref[]={7,0,1,2,0,3,0,4,2,3,0,3,2}; int n=sizeof(ref)/sizeof(ref[0]); int f=3;
    simulate_fifo(ref,n,f);
    simulate_lru(ref,n,f);
    simulate_lfu(ref,n,f);
    return 0;
}


