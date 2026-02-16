/**
 * @file big_string.c
 * @brief 字符串处理私有组件实现
 */

#include "big_string.h"

int big_strlen(const char *str)
{
    int len = 0;
    while (str[len]) {
        len++;
    }
    return len;
}

char *big_strreverse(char *str)
{
    int len = big_strlen(str);
    int i;

    for (i = 0; i < len / 2; i++) {
        char tmp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = tmp;
    }
    return str;
}

int big_strcount(const char *str, char c)
{
    int count = 0;
    while (*str) {
        if (*str == c) {
            count++;
        }
        str++;
    }
    return count;
}
