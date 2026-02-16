# ============================================================================
# components/big_string/CMakeLists.txt - 字符串处理私有组件
# ============================================================================

sdk_generate_library()

sdk_library_add_sources(
    src/big_string.c
)

# 公共头文件（应用和其他组件可访问）
sdk_add_global_include_directories(include)
