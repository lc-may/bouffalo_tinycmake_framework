# ============================================================================
# components/big_math/CMakeLists.txt - 数学运算私有组件
# ============================================================================

# 先创建 big_math 库
sdk_generate_library()

# 添加内部私有组件（仅供 big_math 使用）
add_subdirectory(internal)

# 添加 big_math 源文件
sdk_library_add_sources(
    src/big_math.c
)

# 公共头文件（应用和其他组件可访问）
sdk_add_global_include_directories(include)

# 私有头文件路径 - 访问内部组件的头文件
sdk_add_private_include_directories(internal/include)

# 链接内部私有组件
target_link_libraries(big_math PRIVATE internal)
