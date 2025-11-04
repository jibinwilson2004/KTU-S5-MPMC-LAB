#include <stdio.h>
#include <string.h>

// Extremely simplified 2-pass macro processor: records MNT/MDT and expands once

typedef struct { char name[16]; int mdt_index; } MNT;
typedef struct { char text[64]; } MDT;

int main(){
    const char *src[]={
        "MACRO",
        "INCR &X",
        "LDA &X",
        "ADD ONE",
        "STA &X",
        "MEND",
        "START",
        "INCR ALPHA",
        "END"
    }; int n=sizeof(src)/sizeof(src[0]);

    MNT mnt[8]; int mntc=0; MDT mdt[32]; int mdtc=0; int inMacro=0;
    // PASS 1: build MNT/MDT
    for(int i=0;i<n;i++){
        if(strcmp(src[i],"MACRO")==0){ inMacro=1; continue; }
        if(inMacro){
            if(strncmp(src[i],"MEND",4)==0){ inMacro=0; continue; }
            if(mntc==0){ sscanf(src[i],"%15s", mnt[mntc].name); mnt[mntc].mdt_index=mdtc; mntc++; }
            else { snprintf(mdt[mdtc++].text,64,"%s", src[i]); }
        }
    }
    // PASS 2: expand
    printf("Expanded code:\n");
    for(int i=0;i<n;i++){
        char name[16]; if(sscanf(src[i],"%15s",name)!=1) continue;
        int isCall=0; for(int k=0;k<mntc;k++) if(strcmp(name,mnt[k].name)==0){ isCall=1; break; }
        if(isCall){
            char mac[16], arg[16]; sscanf(src[i],"%15s %15s",mac,arg);
            for(int j=mnt[0].mdt_index;j<mdtc;j++){
                char line[64]; strcpy(line, mdt[j].text);
                for(char *p=line; *p; ++p) if(p[0]=='&' && p[1]=='X'){ p[0]=0; printf("%s%s\n", line, arg); break; }
            }
        } else if(strcmp(name,"MACRO") && strcmp(name,"MEND")) {
            printf("%s\n", src[i]);
        }
    }
    return 0;
}


