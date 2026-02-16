/**
 * @file main.c
 * @brief big_app 示例应用 - 演示私有组件与公共组件一起编译
 *
 * 注意：main.c 无法访问 internal_helper.h，它仅供 big_math 内部使用
 */

#include <stdio.h>
#include "core.h"
#include "utils.h"
#include "logger.h"
#include "big_math.h"
#include "big_string.h"

/* 取消下面的注释会导致编译错误，因为 internal_helper.h 不对外暴露 */
/* #include "internal_helper.h" */  /* ERROR: internal_helper.h 不可访问 */

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    logger_init(LOG_LEVEL_INFO);

    LOGI("big_app", "Application started");

    /* 使用公共组件 */
    core_init();
    LOGI("big_app", "Core version: %s", core_get_version());

    /* 使用私有组件 big_math - 公共 API */
    int sum = big_add(10, 20);
    int product = big_multiply(6, 7);
    int fact = big_factorial(5);
    LOGI("big_app", "Math: 10+20=%d, 6*7=%d, 5!=%d", sum, product, fact);

    /* 使用 big_math 的新函数（内部使用了 internal 组件） */
    int abs_sum = big_abs_add(-5, 3);           /* |-5| + |3| = 8 */
    int signed_prod = big_signed_multiply(-4, 5); /* -4 * 5 = -20 */
    int neg_fact = big_factorial(-3);           /* 负数返回 0 */
    LOGI("big_app", "Math (internal used): abs_add(-5,3)=%d, signed_mult(-4,5)=%d, fact(-3)=%d",
         abs_sum, signed_prod, neg_fact);

    /* 使用私有组件 big_string */
    char buf[] = "Hello World";
    int len = big_strlen(buf);
    big_strreverse(buf);
    int spaces = big_strcount(buf, ' ');
    LOGI("big_app", "String: len=%d, reversed='%s', spaces=%d", len, buf, spaces);

    /* 使用公共组件 utils */
    unsigned int crc = utils_crc32("test", 4);
    LOGI("big_app", "CRC32 of 'test': 0x%08X", crc);

    LOGI("big_app", "Application finished");

    return 0;
}
