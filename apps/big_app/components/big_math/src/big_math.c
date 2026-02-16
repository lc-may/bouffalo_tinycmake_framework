/**
 * @file big_math.c
 * @brief 数学运算私有组件实现
 */

#include "big_math.h"
#include "internal_helper.h"  /* 内部私有头文件，仅 big_math 可访问 */

int big_add(int a, int b)
{
    return a + b;
}

int big_multiply(int a, int b)
{
    return a * b;
}

int big_factorial(int n)
{
    /* 使用内部辅助函数检查负数 */
    if (internal_is_negative(n)) {
        return 0;  /* 负数不支持阶乘 */
    }
    if (n <= 1) {
        return 1;
    }
    return n * big_factorial(n - 1);
}

int big_abs_add(int a, int b)
{
    /* 使用内部辅助函数取绝对值后相加 */
    return internal_abs(a) + internal_abs(b);
}

int big_signed_multiply(int a, int b)
{
    /* 使用内部辅助函数获取符号 */
    int sign_a = internal_sign(a);
    int sign_b = internal_sign(b);
    int result = internal_abs(a) * internal_abs(b);

    /* 同号得正，异号得负 */
    if ((sign_a < 0 && sign_b > 0) || (sign_a > 0 && sign_b < 0)) {
        return -result;
    }
    return result;
}
