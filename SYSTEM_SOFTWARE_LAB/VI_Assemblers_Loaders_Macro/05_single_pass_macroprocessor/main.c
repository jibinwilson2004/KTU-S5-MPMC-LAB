#include <stdio.h>
#include <string.h>

// Simplified single-pass macro processor: inline expand macros defined earlier

typedef struct { char name[16]; char body[64]; } Macro;

int main(){
    const char *src[]={
        "#define INCR(X) LDA X; ADD ONE; STA X",
        "START",
        "INCR(ALPHA)",
        "END"
    }; int n=sizeof(src)/sizeof(src[0]);

    Macro mac={0};
    for(int i=0;i<n;i++){
        if(strncmp(src[i],"#define",7)==0){
            sscanf(src[i],"#define %15[^ (]", mac.name);
            const char *p=strchr(src[i],')'); if(p && p[1]==' ') strncpy(mac.body, p+2, sizeof(mac.body)-1);
            continue;
        }
        char name[16]={0}; if(sscanf(src[i],"%15[^ (](", name)==1 && strcmp(name,mac.name)==0){
            char arg[16]={0}; const char *l=strchr(src[i],'('), *r=strchr(src[i],')');
            if(l&&r&&r>l){ strncpy(arg, l+1, (size_t)(r-l-1)); arg[r-l-1]='\0'; }
            printf("%s\n", mac.body); // simple print; real impl would substitute X
        } else {
            printf("%s\n", src[i]);
        }
    }
    return 0;
}


