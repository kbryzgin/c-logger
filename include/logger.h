#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
} LogLevel;

int logger_init(const char* log_path);

int logger_log_impl(LogLevel level, const char* message, const char* file, int line);

#define logger_log(level, message) \
    logger_log_impl((level), (message), __FILE__, __LINE__)

void logger_close(void);

#endif
