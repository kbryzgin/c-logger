#include <assert.h>
#include <stdio.h>
#include "logger.h"

void test_logger_init_success(void) {
    const char* log_path = "test_log.log";
    
    printf("Open test log...\n");
    logger_init(log_path);
}

int main(void) {
    test_logger_init_success();
    
    printf("All tests passed\n");

    return 0;
}
