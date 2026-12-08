#include <stdio.h> 

#include "logger.h"


int main(void) {
    if (logger_init("app.log") != 0) {
        perror("Logger initialization error");
        return 1;
    }

    logger_log(LOG_DEBUG, "Test application started");
    logger_log(LOG_INFO, "File opened");
    logger_log(LOG_WARNING, "Empty file");
    logger_log(LOG_ERROR, "Module error");
    
    logger_close();

    return 0;
}
