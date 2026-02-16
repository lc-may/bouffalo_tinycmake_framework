# ============================================================================
# components/CMakeLists.txt - 组件目录入口
# ============================================================================

# 添加所有组件子目录
add_subdirectory(core)
add_subdirectory(utils)

# 可以使用条件添加组件
# sdk_add_subdirectory_ifdef(ENABLE_OPTIONAL_COMP optional_comp)
