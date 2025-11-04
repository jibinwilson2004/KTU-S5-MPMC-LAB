#include <stdio.h>

// Absolute loader: reads address:value pairs and "loads" them into memory array

int mem[0x2000];

int main(){
    struct { int addr; int val; } obj[]={{0x1000,0x001234},{0x1003,0x00000C}}; int n=2;
    for(int i=0;i<n;i++){
        mem[obj[i].addr]=obj[i].val;
        printf("Loaded %06X at %04X\n", obj[i].val, obj[i].addr);
    }
    return 0;
}


