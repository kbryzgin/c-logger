#include <stdio.h>
#include "logger.h"

static FILE* log_file = NULL;

static const char* level_to_string(LogLeve level) {
    switch (level) {
        case LOG_DEBUG:
            return "DEBUG";
        case LOG_INFO:
            return "INFO";
        case LOG_WARNING:
            return "WARNING";
        case LOG_ERROR:
            return "ERROR";
        default:
            return NULL;
    }
}

int logger_init(const char* log_path) {
    if (log_path == NULL || log_path[0] == '\0') return -1;
    
    if (log_file != NULL) return -1;
    
    log_file = fopen(log_path, "a");
    
    if (log_file == NULL) return -1;
    
    return 0;
}

void logger_close(void) {
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}
