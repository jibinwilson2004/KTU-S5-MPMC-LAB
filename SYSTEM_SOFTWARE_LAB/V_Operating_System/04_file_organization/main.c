#include <stdio.h>
#include <string.h>

// Simulate single-level, two-level, and hierarchical directory listings

typedef struct File { char name[16]; } File;
typedef struct Dir  { char name[16]; struct Dir *sub[4]; File files[4]; int fcnt; int dcnt; } Dir;

void list_single_level(File files[], int n){
    printf("Single-level:\n");
    for(int i=0;i<n;i++) printf("  %s\n", files[i].name);
}

void list_two_level(Dir users[], int n){
    printf("Two-level (users -> files):\n");
    for(int i=0;i<n;i++){
        printf("  /%s\n", users[i].name);
        for(int j=0;j<users[i].fcnt;j++) printf("    %s\n", users[i].files[j].name);
    }
}

void list_hier(Dir *d, int depth){
    for(int i=0;i<depth;i++) putchar(' ');
    printf("/%s\n", d->name);
    for(int i=0;i<d->fcnt;i++){
        for(int k=0;k<depth+2;k++) putchar(' ');
        printf("%s\n", d->files[i].name);
    }
    for(int i=0;i<d->dcnt;i++) list_hier(d->sub[i], depth+2);
}

int main(){
    File rootFiles[]={{"kernel"},{"init"},{"readme"}};
    list_single_level(rootFiles,3);

    Dir users[2]={{"alice"},{"bob"}};
    users[0].files[0]=(File){"a.txt"}; users[0].files[1]=(File){"code.c"}; users[0].fcnt=2;
    users[1].files[0]=(File){"notes.md"}; users[1].fcnt=1;
    list_two_level(users,2);

    Dir root={"root"}; Dir etc={"etc"}; Dir home={"home"}; Dir alice={"alice"};
    root.sub[0]=&etc; root.sub[1]=&home; root.dcnt=2;
    etc.files[0]=(File){"conf"}; etc.fcnt=1;
    home.sub[0]=&alice; home.dcnt=1;
    alice.files[0]=(File){"todo"}; alice.fcnt=1;
    printf("Hierarchical:\n");
    list_hier(&root,0);
    return 0;
}


