#include <stdio.h>
#include <string.h>

// Simplified Pass 2: Generate object codes using a tiny OPTAB and SYMTAB

typedef struct { const char* op; int code; } Op;
typedef struct { const char* label; int addr; } Sym;

int main(){
    Op optab[] = {{"LDA",0x00},{"ADD",0x18},{"STA",0x0C},{NULL,0}};
    Sym sym[]  = {{"ALPHA",0x1006},{"ONE",0x1009},{"BETA",0x100C},{NULL,0}};
    const char *src[] = {
        "FIRST LDA ALPHA",
        "      ADD ONE",
        "      STA BETA",
        "      END FIRST"
    }; int n = sizeof(src)/sizeof(src[0]);

    printf("Object codes:\n");
    for(int i=0;i<n;i++){
        char A[32]={0}, B[32]={0}, C[32]={0};
        int f = sscanf(src[i], "%31s %31s %31s", A,B,C);
        if(f<=0) continue; if(strcmp(A,"END")==0 || strcmp(B,"END")==0) break;
        const char* op = (f==3)?B:A; const char* opr = (f==3)?C:B;
        int opcode=-1, addr=-1;
        for(int k=0; optab[k].op; k++) if(strcmp(optab[k].op, op)==0){ opcode=optab[k].code; break; }
        for(int k=0; sym[k].label; k++) if(strcmp(sym[k].label, opr)==0){ addr=sym[k].addr; break; }
        if(opcode<0 || addr<0){ printf("--\n"); continue; }
        printf("%02X%04X\n", opcode, addr);
    }
    return 0;
}


