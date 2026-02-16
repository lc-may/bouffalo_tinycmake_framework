/**
 * @file logger.h
 * @brief Simple logger header
 */

#ifndef LOGGER_H
#define LOGGER_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Log levels
 */
typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} log_level_t;

/**
 * @brief Initialize logger
 * @param level Minimum log level
 * @return 0 on success
 */
int logger_init(log_level_t level);

/**
 * @brief Set log level
 * @param level New minimum log level
 */
void logger_set_level(log_level_t level);

/**
 * @brief Log a message
 * @param level Log level
 * @param tag Tag string
 * @param fmt Format string
 * @param ... Format arguments
 */
void logger_log(log_level_t level, const char *tag, const char *fmt, ...);

/* Convenience macros - 使用 GNU 扩展 ##__VA_ARGS__ 处理空参数 */
#define LOGD(tag, fmt, ...) logger_log(LOG_LEVEL_DEBUG, tag, fmt, ##__VA_ARGS__)
#define LOGI(tag, fmt, ...) logger_log(LOG_LEVEL_INFO, tag, fmt, ##__VA_ARGS__)
#define LOGW(tag, fmt, ...) logger_log(LOG_LEVEL_WARN, tag, fmt, ##__VA_ARGS__)
#define LOGE(tag, fmt, ...) logger_log(LOG_LEVEL_ERROR, tag, fmt, ##__VA_ARGS__)
#define LOGF(tag, fmt, ...) logger_log(LOG_LEVEL_FATAL, tag, fmt, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* LOGGER_H */
