# ============================================================================
# apps/big_app/CMakeLists.txt - 带私有组件的应用示例
# ============================================================================

cmake_minimum_required(VERSION 3.15)

if(NOT DEFINED MY_SDK_BASE)
    set(MY_SDK_BASE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
endif()

# 包含 SDK 配置（会自动添加公共组件）
include(${MY_SDK_BASE}/cmake/MySDKConfig.cmake)

# 添加私有组件目录（在 my_project 之前）
add_subdirectory(components/big_math)
add_subdirectory(components/big_string)

# 设置主程序文件
sdk_set_main_file(main.c)

# 创建项目
my_project(big_app)
