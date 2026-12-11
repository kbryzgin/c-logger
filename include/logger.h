#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
} LogLevel;

int logger_init(const char* log_path);

int logger_log_impl(LogLevel level, const char* file,
                    int line, const char* format, ...);

#define logger_log(level, ...) \
    logger_log_impl((level), __FILE__, __LINE__, __VA_ARGS__)

void logger_close(void);

#endif
