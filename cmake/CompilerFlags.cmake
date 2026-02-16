# ============================================================================
# CompilerFlags.cmake - 编译器标志配置
# 基于 Bouffalo SDK cmake 架构提取
#
# 注意：此文件中的设置会影响所有组件，因为它使用 sdk_add_global_* API
# ============================================================================

# ============================================================================
# 基本编译选项
# ============================================================================
sdk_add_global_compile_options(
    # 警告选项
    -Wall
    -Wextra
    -Wpedantic
    # -Werror                    # 取消注释将所有警告视为错误

    # 代码生成选项
    -fPIC                          # 位置无关代码
    -ffunction-sections            # 每个函数独立段（便于链接器优化）
    -fdata-sections                # 每个数据独立段
    -fno-common                    # 禁止通用符号
    -fno-strict-aliasing           # 禁用严格别名规则

    # 调试信息
    -g3                            # 最大调试信息
    -gdwarf-4                      # DWARF-4 格式
)

# ============================================================================
# 语言标准设置
# ============================================================================
sdk_add_global_compile_options(
    $<$<COMPILE_LANGUAGE:C>:-std=gnu11>            # GNU 扩展支持 ##__VA_ARGS__
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++17>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>           # 禁用 RTTI（可选）
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>     # 禁用异常（可选）
)

# ============================================================================
# 优化级别（根据构建类型）
# ============================================================================
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    sdk_add_global_compile_options(-O0)
    sdk_add_global_compile_definitions(DEBUG=1)
    message(STATUS "Build type: Debug (no optimization)")
elseif(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    sdk_add_global_compile_options(-O2)
    sdk_add_global_compile_definitions(NDEBUG=1)
    message(STATUS "Build type: RelWithDebInfo (-O2)")
elseif(CMAKE_BUILD_TYPE STREQUAL "MinSizeRel")
    sdk_add_global_compile_options(-Os)
    sdk_add_global_compile_definitions(NDEBUG=1)
    message(STATUS "Build type: MinSizeRel (-Os)")
else()
    # 默认 Release
    sdk_add_global_compile_options(-O2)
    sdk_add_global_compile_definitions(NDEBUG=1)
    message(STATUS "Build type: Release (-O2)")
endif()

# ============================================================================
# 链接选项
# ============================================================================
sdk_add_global_link_options(
    -Wl,--gc-sections             # 删除未引用段
    -Wl,--as-needed               # 只链接实际需要的库
)

# ============================================================================
# 平台特定设置
# ============================================================================
if(WIN32)
    sdk_add_global_compile_definitions(_WIN32 WIN32_LEAN_AND_MEAN)
    # Windows 特定选项
elseif(UNIX AND NOT APPLE)
    # Linux 特定
    sdk_add_global_compile_definitions(_GNU_SOURCE)
elseif(APPLE)
    # macOS 特定
    sdk_add_global_compile_definitions(_DARWIN_C_SOURCE)
endif()

# ============================================================================
# 编译器特定设置
# ============================================================================
if(CMAKE_C_COMPILER_ID MATCHES "GNU")
    # GCC 特定选项
    sdk_add_global_compile_options(
        -fstack-protector-strong    # 栈保护
        -rdynamic                   # 导出符号（用于 backtrace）
    )
elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
    # Clang 特定选项
    sdk_add_global_compile_options(
        -fcolor-diagnostics         # 彩色诊断输出
    )
endif()

# ============================================================================
# 地址/未定义行为检测器（可选，Debug 模式启用）
# ============================================================================
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(ENABLE_USAN "Enable UndefinedBehaviorSanitizer" OFF)

if(ENABLE_ASAN AND CMAKE_BUILD_TYPE STREQUAL "Debug")
    sdk_add_global_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    sdk_add_global_link_options(-fsanitize=address)
    message(STATUS "AddressSanitizer enabled")
endif()

if(ENABLE_USAN AND CMAKE_BUILD_TYPE STREQUAL "Debug")
    sdk_add_global_compile_options(-fsanitize=undefined -fno-omit-frame-pointer)
    sdk_add_global_link_options(-fsanitize=undefined)
    message(STATUS "UndefinedBehaviorSanitizer enabled")
endif()
