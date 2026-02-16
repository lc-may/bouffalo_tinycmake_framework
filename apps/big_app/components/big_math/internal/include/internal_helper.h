/**
 * @file internal_helper.h
 * @brief big_math 内部辅助函数 - 仅供 big_math 内部使用
 *
 * 注意：此头文件不对外暴露，其他组件和 main.c 无法访问
 */

#ifndef INTERNAL_HELPER_H
#define INTERNAL_HELPER_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 内部辅助函数 - 检查是否为负数
 * @internal 仅供 big_math 内部使用
 */
int internal_is_negative(int n);

/**
 * @brief 内部辅助函数 - 取绝对值
 * @internal 仅供 big_math 内部使用
 */
int internal_abs(int n);

/**
 * @brief 内部辅助函数 - 获取符号
 * @internal 仅供 big_math 内部使用
 * @return -1 表示负数，0 表示零，1 表示正数
 */
int internal_sign(int n);

#ifdef __cplusplus
}
#endif

#endif /* INTERNAL_HELPER_H */
