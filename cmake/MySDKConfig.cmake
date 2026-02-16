# ============================================================================
# MySDKConfig.cmake - SDK 配置入口
# 当使用 find_package(MySDK) 时加载此文件
# 基于 Bouffalo SDK cmake 架构提取
# ============================================================================

# 检查 SDK 路径
if(NOT DEFINED MY_SDK_BASE)
    # 尝试从环境变量获取
    if(DEFINED ENV{MY_SDK_BASE})
        set(MY_SDK_BASE $ENV{MY_SDK_BASE})
    else()
        message(FATAL_ERROR "MY_SDK_BASE not set. Please set it as:\n"
                "  1. Environment variable: export MY_SDK_BASE=/path/to/sdk\n"
                "  2. CMake variable: cmake -DMY_SDK_BASE=/path/to/sdk ..")
    endif()
endif()

# 获取真实路径
get_filename_component(MY_SDK_BASE ${MY_SDK_BASE} REALPATH)
if(NOT EXISTS ${MY_SDK_BASE})
    message(FATAL_ERROR "MY_SDK_BASE path does not exist: ${MY_SDK_BASE}")
endif()

message(STATUS "MySDK base path: ${MY_SDK_BASE}")

# ============================================================================
# 构建目录设置
# ============================================================================
set(PROJECT_SOURCE_DIR ${MY_SDK_BASE})
set(PROJECT_BINARY_DIR ${CMAKE_BINARY_DIR})
set(LIBRARY_OUTPUT_PATH ${PROJECT_BINARY_DIR}/lib)

# ============================================================================
# 创建接口库（全局设置传播）
# ============================================================================
if(NOT TARGET sdk_intf_lib)
    add_library(sdk_intf_lib INTERFACE)
endif()

# ============================================================================
# 包含核心模块
# ============================================================================
include(${MY_SDK_BASE}/cmake/Extension.cmake)
include(${MY_SDK_BASE}/cmake/CompilerFlags.cmake)

# ============================================================================
# 全局配置定义
# ============================================================================
sdk_add_global_compile_definitions(MY_SDK_VERSION="1.0.0")
sdk_add_global_compile_definitions(PROJECT_NAME="${PROJECT_NAME}")

# ============================================================================
# 添加组件目录
# ============================================================================
if(EXISTS ${MY_SDK_BASE}/components)
    add_subdirectory(${MY_SDK_BASE}/components ${CMAKE_BINARY_DIR}/components)
endif()

# ============================================================================
# 辅助函数：打印所有注册的库
# ============================================================================
function(print_registered_libraries)
    get_property(ALL_LIBS GLOBAL PROPERTY SDK_LIBS)
    message(STATUS "=== Registered Libraries ===")
    foreach(lib ${ALL_LIBS})
        message(STATUS "  ${lib}")
    endforeach()
    message(STATUS "============================")
endfunction()
