#ifndef STACKMEM_STATE
#define STACKMEM_STATE

#define STACK_TEST_TAG 0xAB
#define STACK_TEST_SIZE 1024 * 64

// 获取栈顶信息  const char* top = stack_usage_fill(STACK_TEST_TAG, STACK_TEST_SIZE);
char* stack_usage_fill(int tag, size_t stack_size);

size_t stack_usage_test(int tag, size_t stack_size, const char* top);

void print_stack_used(char* info_str, const char* top);

#endif
