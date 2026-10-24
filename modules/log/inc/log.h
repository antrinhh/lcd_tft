#ifndef _LOG_H_
#define _LOG_H_

#include <stdio.h>
#include <stdarg.h>

void log_info(const char *fmt, ...);
void log_debug(const char *func, const char *fmt, ...);

#define LOG_INFO(fmt, ...) \
    log_info(fmt, ##__VA_ARGS__)
#define LOG_DEBUG(fmt, ...) \
    log_debug(__func__, fmt, ##__VA_ARGS__)

#endif // _LOG_H_