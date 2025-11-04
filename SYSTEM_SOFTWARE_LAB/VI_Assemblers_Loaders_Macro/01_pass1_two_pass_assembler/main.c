#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Simplified Pass 1: Build symbol table with LOCCTR for a toy assembly
// Input format (toy): LABEL OPCODE OPERAND

typedef struct { char label[32]; int addr; } Sym;

int main(){
    const char *src[] = {
        "COPY START 1000",
        "FIRST LDA ALPHA",
        "       ADD ONE",
        "       STA BETA",
        "ALPHA WORD 5",
        "ONE   WORD 1",
        "BETA  RESW 1",
        "       END  FIRST"
    }; int n = sizeof(src)/sizeof(src[0]);

    Sym sym[64]; int scnt=0;
    int locctr=0, start=0; int started=0;
    printf("PASS1 SYMBOLS:\n");
    for(int i=0;i<n;i++){
        char L[32]={0}, O[32]={0}, OP[32]={0};
        int f = sscanf(src[i], "%31s %31s %31s", L, O, OP);
        if(f<=0) continue;
        if(!started){
            if(strcmp(O,"START")==0){ start = (int)strtol(OP, NULL, 16); locctr=start; started=1; continue; }
        }
        if(f==3 && strcmp(O,"START")!=0){ // label present
            strcpy(sym[scnt].label, L); sym[scnt].addr = locctr; scnt++;
            strcpy(L, O); strcpy(O, OP); OP[0]='\0';
        }
        if(strcmp(L,"END")==0) break;
        if(strcmp(L,"WORD")==0)      locctr += 3;
        else if(strcmp(L,"RESW")==0) locctr += 3; // one word
        else if(strcmp(L,"RESB")==0) locctr += 1;
        else                           locctr += 3; // assume 3-byte instruction
    }
    for(int i=0;i<scnt;i++) printf("%s \t %04X\n", sym[i].label, sym[i].addr);
    return 0;
}


