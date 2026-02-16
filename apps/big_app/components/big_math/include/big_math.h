/**
 * @file big_math.h
 * @brief 数学运算私有组件
 */

#ifndef BIG_MATH_H
#define BIG_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 加法运算
 */
int big_add(int a, int b);

/**
 * @brief 乘法运算
 */
int big_multiply(int a, int b);

/**
 * @brief 阶乘运算（负数返回 0）
 */
int big_factorial(int n);

/**
 * @brief 绝对值加法（先取绝对值再相加）
 */
int big_abs_add(int a, int b);

/**
 * @brief 带符号乘法（考虑正负号）
 */
int big_signed_multiply(int a, int b);

#ifdef __cplusplus
}
#endif

#endif /* BIG_MATH_H */
