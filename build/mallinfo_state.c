#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>


void print_mallinfo(char* info_str) {
    #if 1
    struct mallinfo mi;

    mi = mallinfo();
    printf("[%s]heap_malloc_total = %d heap_free total = %d heap in use = %d\n", info_str, mi.arena, mi.fordblks, mi.uordblks);
    #endif
}