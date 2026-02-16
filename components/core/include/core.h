/**
 * @file core.h
 * @brief Core component header
 */

#ifndef CORE_H
#define CORE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize core module
 * @return 0 on success, negative on error
 */
int core_init(void);

/**
 * @brief Process data
 * @param data Input data pointer
 * @param len Data length
 * @return 0 on success, negative on error
 */
int core_process(const void *data, int len);

/**
 * @brief Get core version
 * @return Version string
 */
const char *core_get_version(void);

#ifdef __cplusplus
}
#endif

#endif /* CORE_H */
