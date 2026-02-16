# ============================================================================
# big_math/internal/CMakeLists.txt - big_math 的内部私有组件
# 这个组件仅供 big_math 使用，不暴露给外部
# ============================================================================

sdk_generate_library()

sdk_library_add_sources(
    src/internal_helper.c
)

# 使用私有头文件路径 - 仅此组件可见
sdk_add_private_include_directories(include)
