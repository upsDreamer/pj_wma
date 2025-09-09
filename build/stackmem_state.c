#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <alloca.h> 
#include "stackmem_state.h"


char* stack_usage_fill(int tag, size_t stack_size) {
    char* top = (char*)alloca(stack_size);
    if (top) {
        memset(top, tag, stack_size);
    }
    return top;
}

size_t stack_usage_test(int tag, size_t stack_size, const char* top) {
    size_t unused = 0;
    char ctag = (char)tag;
    for (unused = 0; unused < stack_size && top[unused] == ctag; unused++) {
    }
    return stack_size - unused;
}

void print_stack_used(char* info_str, const char* top) {
    #if 1
    size_t stack_max_used = stack_usage_test(STACK_TEST_TAG, STACK_TEST_SIZE, top);
    printf("[%s] stack_max_used = %ld\n", info_str, stack_max_used);
    #endif
}


#if 0
#define BUF_SIZE 256
static int foo() {
    char buf[BUF_SIZE];
    memset(buf, 0x11, sizeof(buf));
    for (int i=0; i<BUF_SIZE; i++) {
        buf[i] = 1;
    }
    int sum = 0;
    for (int i = 0; i < sizeof(buf); i++) {
        sum += buf[i];
    }
    return sum;
}

int main() {
    const char* top = stack_usage_fill(STACK_TEST_TAG, STACK_TEST_SIZE);
    size_t stack_max_used = stack_usage_test(STACK_TEST_TAG, STACK_TEST_SIZE, top);
    printf("stack_max_used %ld\n", stack_max_used);
    foo();
    stack_max_used = stack_usage_test(STACK_TEST_TAG, STACK_TEST_SIZE, top);
    printf("stack_max_used %ld\n", stack_max_used);
    foo();
    stack_max_used = stack_usage_test(STACK_TEST_TAG, STACK_TEST_SIZE, top);
    printf("stack_max_used %ld\n", stack_max_used);
    foo();
    stack_max_used = stack_usage_test(STACK_TEST_TAG, STACK_TEST_SIZE, top);
    printf("stack_max_used %ld\n", stack_max_used);

    // print_stack_used("1", top);
    // foo();
    // print_stack_used("2", top);
    // foo();
    // print_stack_used("3", top);
    // foo();
    // print_stack_used("3", top);
    return 0;
}
#endif
