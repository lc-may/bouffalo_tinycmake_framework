# ============================================================================
# apps/main_app/CMakeLists.txt - 应用程序入口
# 用法：cd cmake_template && mkdir build && cd build
#       cmake ../apps/main_app -DMY_SDK_BASE=../..
#       make
# ============================================================================

cmake_minimum_required(VERSION 3.15)

# 设置 SDK 路径（可以通过命令行 -DMY_SDK_BASE=/path/to/sdk 覆盖）
if(NOT DEFINED MY_SDK_BASE)
    # 默认相对于此 CMakeLists.txt 的位置
    set(MY_SDK_BASE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
endif()

# 包含 SDK 配置
include(${MY_SDK_BASE}/cmake/MySDKConfig.cmake)

# 设置主程序文件
sdk_set_main_file(main.c)

# 可选：设置输出目录
# sdk_set_output_dir(${CMAKE_BINARY_DIR}/output)

# 创建项目
my_project(demo_app)
