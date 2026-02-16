/**
 * @file main.c
 * @brief Demo application main file
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "core.h"
#include "utils.h"
#include "logger.h"

int main(int argc, char *argv[])
{
    unsigned char test_data[] = "Hello, CMake Framework!";
    unsigned int crc;
    char hex_buf[128];

    /* 初始化 logger */
    logger_init(LOG_LEVEL_DEBUG);

    LOGI("main", "Application started");
    LOGI("main", "Arguments: %d", argc);

    /* 初始化 core 模块 */
    if (core_init() != 0) {
        LOGE("main", "Failed to initialize core module");
        return 1;
    }

    LOGI("main", "Core version: %s", core_get_version());

    /* 测试 core_process */
    if (core_process(test_data, sizeof(test_data)) != 0) {
        LOGE("main", "Core process failed");
        return 1;
    }

    /* 测试 CRC32 */
    crc = utils_crc32(test_data, sizeof(test_data) - 1);
    LOGI("main", "CRC32 of test data: 0x%08X", crc);

    /* 测试 bytes2hex */
    utils_bytes2hex(test_data, 8, hex_buf);
    LOGI("main", "First 8 bytes in hex: %s", hex_buf);

    /* 测试 hex2bytes */
    unsigned char decoded[4];
    int len = utils_hex2bytes("deadbeef", decoded, sizeof(decoded));
    if (len > 0) {
        utils_bytes2hex(decoded, len, hex_buf);
        LOGI("main", "Decoded 'deadbeef': %s", hex_buf);
    }

    LOGI("main", "Application finished successfully");

    return 0;
}
