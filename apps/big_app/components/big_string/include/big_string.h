/**
 * @file big_string.h
 * @brief 字符串处理私有组件
 */

#ifndef BIG_STRING_H
#define BIG_STRING_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 计算字符串长度
 */
int big_strlen(const char *str);

/**
 * @brief 原地反转字符串
 * @return 返回反转后的字符串指针（与输入相同）
 */
char *big_strreverse(char *str);

/**
 * @brief 统计字符出现次数
 */
int big_strcount(const char *str, char c);

#ifdef __cplusplus
}
#endif

#endif /* BIG_STRING_H */
