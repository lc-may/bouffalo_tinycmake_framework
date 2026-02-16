/**
 * @file utils.h
 * @brief Utility functions header
 */

#ifndef UTILS_H
#define UTILS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

/**
 * @brief Calculate CRC32
 * @param data Input data
 * @param len Data length
 * @return CRC32 value
 */
unsigned int utils_crc32(const void *data, size_t len);

/**
 * @brief Convert hex string to bytes
 * @param hex Hex string
 * @param out Output buffer
 * @param out_len Output buffer size
 * @return Number of bytes converted, negative on error
 */
int utils_hex2bytes(const char *hex, void *out, size_t out_len);

/**
 * @brief Convert bytes to hex string
 * @param data Input data
 * @param len Data length
 * @param out Output buffer (must be at least len*2+1)
 * @return 0 on success, negative on error
 */
int utils_bytes2hex(const void *data, size_t len, char *out);

#ifdef __cplusplus
}
#endif

#endif /* UTILS_H */
