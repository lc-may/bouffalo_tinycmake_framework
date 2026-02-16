# ============================================================================
# components/utils/CMakeLists.txt - 工具组件
# ============================================================================

sdk_generate_library()

# 添加源文件
sdk_library_add_sources(
    src/utils.c
    src/logger.c
)

# 添加公共头文件路径（其他组件可访问）
sdk_add_global_include_directories(
    include
)

# 条件添加源文件示例
# sdk_library_add_sources_ifdef(ENABLE_EXTRA_FEATURES src/extra.c)

# 链接系统库（如果需要）
# sdk_add_link_libraries(pthread)
