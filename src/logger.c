#include <stdio.h>
#include "logger.h"

static FILE* log_file = NULL;

int logger_init(const char* log_path) {
    log_file = fopen(log_path, "a");
    if (log_file == NULL) {
        return -1;
    }
    
    return 0;
}

void logger_close(void) {
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}
