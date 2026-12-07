#include <assert.h>
#include <stdio.h>
#include "logger.h"

void test_logger_init_success(void) {
    const char* log_path = "./tests/test_log.log";
    
    int logger_status = logger_init(log_path);

    assert(logger_status == 0);
    
    logger_close();
    remove(log_path);
}

int main(void) {
    test_logger_init_success();
    
    printf("All tests passed\n");

    return 0;
}
