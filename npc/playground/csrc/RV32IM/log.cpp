#include <stdio.h>
#include <assert.h>

FILE* log_fp = NULL;

bool log_enable() {
    return false;  // 禁用日志
}

void assert_fail_msg() {
    // 断言失败时的处理
    fflush(stdout);
    fflush(stderr);
}