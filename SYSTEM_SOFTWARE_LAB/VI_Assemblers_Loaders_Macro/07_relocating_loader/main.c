#include <stdio.h>

// Relocating loader: applies relocation to addresses using relocation bit mask

int mem[0x4000];

int main(){
    int base = 0x2000; // load address
    // Text record: starting address 0x0000, length 3 words, relocation mask 0b101
    int text_addr = 0x0000;
    int words[] = {0x1003, 0x0000, 0x3006}; // pretend addresses/opcodes
    int relmask = 0b101; // relocate word 0 and 2
    for(int i=0;i<3;i++){
        int addr = base + text_addr + i;
        int val = words[i];
        if((relmask>>i)&1) val += base; // relocate
        mem[addr] = val;
        printf("Loaded %04X at %04X\n", val, addr);
    }
    return 0;
}


