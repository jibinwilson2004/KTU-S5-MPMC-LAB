#include <stdio.h>
#include <string.h>

// Very simplified single-pass assembler: emits placeholders for forward refs

typedef struct { char label[32]; int addr; } Sym;

int main(){
    const char *src[]={
        "START 1000",
        "LDA ALPHA",
        "ADD ONE",
        "STA BETA",
        "BETA RESW 1",
        "ALPHA WORD 5",
        "ONE WORD 1",
        "END"
    }; int n=sizeof(src)/sizeof(src[0]);

    Sym sym[64]; int sc=0; int loc=0;
    printf("OBJ (with 0000 for unresolved forward refs):\n");
    for(int i=0;i<n;i++){
        char A[32]={0}, B[32]={0}, C[32]={0}; int f=sscanf(src[i],"%31s %31s %31s",A,B,C);
        if(f<=0) continue;
        if(strcmp(A,"START")==0){ loc=(int)strtol(B,NULL,16); continue; }
        if(f==3 && strcmp(B,"RESW")!=0 && strcmp(B,"WORD")!=0){
            strcpy(sym[sc].label,A); sym[sc].addr=loc; sc++;
            strcpy(A,B); strcpy(B,C);
        }
        if(strcmp(A,"WORD")==0){ printf("%04X\n", (unsigned)strtol(B,NULL,10)); loc+=3; }
        else if(strcmp(A,"RESW")==0){ loc+=3; }
        else { printf("%02X%04X\n", 0x00, 0x0000); loc+=3; }
    }
    return 0;
}


