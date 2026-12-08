#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <execinfo.h>
#include "logger.h"


#define MAX_STACK_FRAMES 32

static FILE* log_file = NULL;

static int logger_backtrace() {
    void* frames[MAX_STACK_FRAMES];
    
    int count = backtrace(frames, MAX_STACK_FRAMES);

    if (count <= 0) return -1;

    if (fprintf(log_file, "Stack trace: \n") < 0) return -1;

    if (fflush(log_file) == EOF) return -1;

    int fd = fileno(log_file);

    if (fd == -1) return -1;

    backtrace_symbols_fd(frames, count, fd);

    return 0;
}

static const char* level_to_string(LogLevel level) {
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

/* int logger_log(LogLevel level, const char* message) {
    if (log_file == NULL) {
        // to do
        return -1;
    }
    
    if (message == NULL) {
        // to do
        return -1;
    }

    const char* level_str = level_to_string(level);
    if (level_str == NULL) return -1;

    if (fprintf(log_file, "[%s] %s\n", level_str, message) < 0) return -1;
    
    if (fflush(log_file) == EOF) return -1;

    return 0;    
} */

int logger_log_impl(LogLevel level, const char* message, const char* file, int line) {
    if (log_file == NULL) return -1;

    if (message == NULL) return -1;

    if (file == NULL || line <= 0) return -1;

    const char* level_str = level_to_string(level);
    if (level_str == NULL) return -1;

    if (fprintf(log_file, "[%s] %s:%d | %s\n", level_str, file, line, message) < 0) return -1;

    if (fflush(log_file) == EOF) return -1;

    if (level == LOG_ERROR) {
        if (logger_backtrace() != 0) return -1;
    }

    return 0;
}

void logger_close(void) {
    if (log_file != NULL) {
        fclose(log_file);
        log_file = NULL;
    }
}
