#include <stdio.h> 

#include "logger.h"


int main(void) {
    if (logger_init("app.log") != 0) {
        perror("Logger initialization error");
        return 1;
    }

    logger_log(LOG_DEBUG, "Test application started");
    logger_log(LOG_INFO, "File opened: %s", "data.txt");
    logger_log(LOG_WARNING, "Records: %d, mean: %.2f", 373, 2.5);
    logger_log(LOG_ERROR, "Module error: %d", 100);
    
    logger_close();

    return 0;
}
