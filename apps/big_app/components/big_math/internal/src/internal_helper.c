/**
 * @file internal_helper.c
 * @brief big_math 内部辅助函数实现
 */

#include "internal_helper.h"

int internal_is_negative(int n)
{
    return n < 0;
}

int internal_abs(int n)
{
    if (n < 0) {
        return -n;
    }
    return n;
}

int internal_sign(int n)
{
    if (n < 0) {
        return -1;
    } else if (n > 0) {
        return 1;
    }
    return 0;
}
