# ============================================================================
# components/core/CMakeLists.txt - 核心组件
# ============================================================================

sdk_generate_library()

# 添加源文件
sdk_library_add_sources(
    src/core.c
)

# 添加公共头文件路径（其他组件可访问）
sdk_add_global_include_directories(
    include
)

# 条件编译示例
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    sdk_add_private_compile_definitions(CORE_DEBUG_MODE)
endif()
