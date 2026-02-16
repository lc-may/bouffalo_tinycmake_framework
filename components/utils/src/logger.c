/**
 * @file logger.c
 * @brief Simple logger implementation
 */

#include "logger.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>

static log_level_t g_log_level = LOG_LEVEL_INFO;

static const char *level_strings[] = {
    "DEBUG", "INFO", "WARN", "ERROR", "FATAL"
};

static const char *level_colors[] = {
    "\033[36m",  /* DEBUG: cyan */
    "\033[32m",  /* INFO: green */
    "\033[33m",  /* WARN: yellow */
    "\033[31m",  /* ERROR: red */
    "\033[35m"   /* FATAL: magenta */
};

int logger_init(log_level_t level)
{
    g_log_level = level;
    return 0;
}

void logger_set_level(log_level_t level)
{
    g_log_level = level;
}

void logger_log(log_level_t level, const char *tag, const char *fmt, ...)
{
    va_list args;
    time_t now;
    struct tm *tm_info;
    char time_buf[32];

    if (level < g_log_level) {
        return;
    }

    time(&now);
    tm_info = localtime(&now);
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(stderr, "%s%s [%s] [%s]\033[0m ",
            level_colors[level], time_buf, level_strings[level], tag);

    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);

    fprintf(stderr, "\n");
    fflush(stderr);
}
