#include <stdio.h>

// Simple paging address translation simulation
// Logical addr = page*page_size + offset; Frame table maps page->frame

int main(){
    const int page_size = 100; // bytes (toy)
    int page_table[] = {5, 1, 3, -1, 7}; // -1 means page not in memory (page fault)
    int num_pages = sizeof(page_table)/sizeof(page_table[0]);

    int logical = 234; // example
    int page = logical / page_size;
    int offset = logical % page_size;
    if(page >= num_pages || page_table[page] == -1){
        printf("Page fault for logical %d (page %d)\n", logical, page);
        return 0;
    }
    int frame = page_table[page];
    int physical = frame * page_size + offset;
    printf("Logical %d -> Page %d, Offset %d -> Frame %d -> Physical %d\n",
           logical, page, offset, frame, physical);
    return 0;
}


