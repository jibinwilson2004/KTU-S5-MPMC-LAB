#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pid;
    int at;   // arrival time
    int bt;   // burst time
    int pr;   // priority (lower = higher priority)
} Proc;

static int cmp_at(const void *a, const void *b){
    const Proc *x=a, *y=b; if(x->at!=y->at) return x->at-y->at; return x->pid-y->pid;
}

void fcfs(Proc p[], int n){
    qsort(p,n,sizeof(Proc),cmp_at);
    int t=0, twt=0, tat=0;
    printf("FCFS\nPID AT BT WT TAT\n");
    for(int i=0;i<n;i++){
        if(t<p[i].at) t=p[i].at;
        int wt=t-p[i].at; twt+=wt; t+=p[i].bt; int tat_i=t-p[i].at; tat+=tat_i;
        printf("%3d %2d %2d %2d %3d\n", p[i].pid,p[i].at,p[i].bt,wt,tat_i);
    }
    printf("Avg WT=%.2f Avg TAT=%.2f\n\n", twt/(double)n, tat/(double)n);
}

void sjf_non_preemptive(Proc in[], int n){
    Proc *p = malloc(n*sizeof(Proc)); for(int i=0;i<n;i++) p[i]=in[i];
    int done=0,t=0, twt=0, tat=0;
    printf("SJF (Non-preemptive)\nPID AT BT WT TAT\n");
    while(done<n){
        int idx=-1, best_bt=1e9;
        for(int i=0;i<n;i++) if(p[i].bt>0 && p[i].at<=t){ if(p[i].bt<best_bt){best_bt=p[i].bt; idx=i;} }
        if(idx==-1){ t++; continue; }
        int wt=t-p[idx].at; twt+=wt; t+=p[idx].bt; int tat_i=t-p[idx].at; tat+=tat_i; p[idx].bt=0; done++;
        printf("%3d %2d %2d %2d %3d\n", p[idx].pid,p[idx].at,best_bt,wt,tat_i);
    }
    printf("Avg WT=%.2f Avg TAT=%.2f\n\n", twt/(double)n, tat/(double)n);
    free(p);
}

void priority_non_preemptive(Proc in[], int n){
    Proc *p = malloc(n*sizeof(Proc)); for(int i=0;i<n;i++) p[i]=in[i];
    int done=0,t=0, twt=0, tat=0;
    printf("Priority (Non-preemptive, lower=high)\nPID AT BT PR WT TAT\n");
    while(done<n){
        int idx=-1, best_pr=1e9;
        for(int i=0;i<n;i++) if(p[i].bt>0 && p[i].at<=t){ if(p[i].pr<best_pr){best_pr=p[i].pr; idx=i;} }
        if(idx==-1){ t++; continue; }
        int wt=t-p[idx].at; twt+=wt; t+=p[idx].bt; int tat_i=t-p[idx].at; tat+=tat_i; p[idx].bt=0; done++;
        printf("%3d %2d %2d %2d %2d %3d\n", p[idx].pid,p[idx].at,in[idx].bt,p[idx].pr,wt,tat_i);
    }
    printf("Avg WT=%.2f Avg TAT=%.2f\n\n", twt/(double)n, tat/(double)n);
    free(p);
}

void round_robin(Proc in[], int n, int q){
    Proc *p = malloc(n*sizeof(Proc)); for(int i=0;i<n;i++) p[i]=in[i];
    int *rt = malloc(n*sizeof(int)); for(int i=0;i<n;i++) rt[i]=p[i].bt;
    int t=0, done=0, twt=0, tat=0; int completed[256]={0};
    printf("Round Robin (q=%d)\nPID AT BT WT TAT\n", q);
    while(done<n){
        int progressed=0;
        for(int i=0;i<n;i++){
            if(rt[i]<=0 || p[i].at>t) continue;
            progressed=1;
            int slice = rt[i] < q ? rt[i] : q;
            t += slice;
            rt[i] -= slice;
            if(rt[i]==0 && !completed[i]){
                int tat_i = t - p[i].at;
                int wt = tat_i - p[i].bt;
                twt += wt; tat += tat_i; completed[i]=1; done++;
                printf("%3d %2d %2d %2d %3d\n", p[i].pid,p[i].at,p[i].bt,wt,tat_i);
            }
        }
        if(!progressed) t++; // CPU idle
    }
    printf("Avg WT=%.2f Avg TAT=%.2f\n\n", twt/(double)n, tat/(double)n);
    free(rt); free(p);
}

int main(){
    Proc procs[]={{1,0,5,2},{2,1,3,1},{3,2,8,3},{4,3,6,2}}; // sample
    int n = sizeof(procs)/sizeof(procs[0]);
    Proc a[16], b[16], c[16];
    for(int i=0;i<n;i++){ a[i]=procs[i]; b[i]=procs[i]; c[i]=procs[i]; }
    fcfs(a,n);
    sjf_non_preemptive(b,n);
    priority_non_preemptive(c,n);
    round_robin(procs,n,2);
    return 0;
}


