# ============================================================================
# Extension.cmake - 核心 API 模块
# 基于 Bouffalo SDK cmake 架构提取
# ============================================================================

# 全局库列表初始化
set_property(GLOBAL PROPERTY SDK_LIBS "")

# ============================================================================
# 创建接口库用于传递公共设置（如果不存在）
# ============================================================================
if(NOT TARGET sdk_intf_lib)
    add_library(sdk_intf_lib INTERFACE)
endif()

# ============================================================================
# 组件注册宏
# 用途：创建并注册静态库
# 用法：sdk_generate_library() 或 sdk_generate_library(custom_name)
# ============================================================================
macro(sdk_generate_library)
    if(${ARGC})
        set(library_name ${ARGV0})
    else()
        get_filename_component(library_name ${CMAKE_CURRENT_LIST_DIR} NAME)
    endif()

    message(STATUS "[register library: ${library_name}], path:${CMAKE_CURRENT_LIST_DIR}")

    set(CURRENT_STATIC_LIBRARY ${library_name})
    add_library(${library_name} STATIC)

    set_target_properties(${library_name} PROPERTIES
        PREFIX ""
        OUTPUT_NAME "${library_name}"
    )

    # 注册到全局库列表
    set_property(GLOBAL APPEND PROPERTY SDK_LIBS ${library_name})

    # 链接接口库获取公共设置
    target_link_libraries(${library_name} PUBLIC sdk_intf_lib)
endmacro()

# ============================================================================
# 源文件管理函数
# ============================================================================

# 添加源文件
# 用法：sdk_library_add_sources(src/foo.c src/bar.c)
function(sdk_library_add_sources)
    foreach(arg ${ARGV})
        if(IS_DIRECTORY ${arg})
            message(FATAL_ERROR "sdk_library_add_sources() was called on a directory: ${arg}")
        endif()

        if(IS_ABSOLUTE ${arg})
            set(path ${arg})
        else()
            set(path ${CMAKE_CURRENT_SOURCE_DIR}/${arg})
        endif()

        target_sources(${CURRENT_STATIC_LIBRARY} PRIVATE ${path})
    endforeach()
endfunction()

# 条件添加源文件
# 用法：sdk_library_add_sources_ifdef(CONFIG_FEATURE_X src/feature_x.c)
function(sdk_library_add_sources_ifdef feature)
    if(${${feature}})
        sdk_library_add_sources(${ARGN})
    endif()
endfunction()

# ============================================================================
# 头文件路径函数
# ============================================================================

# 添加全局头文件路径（通过接口库传播到所有组件）
# 用法：sdk_add_global_include_directories(include)
# 注意：此函数影响所有组件，应仅在 SDK 级配置文件中调用
function(sdk_add_global_include_directories)
    foreach(arg ${ARGV})
        if(IS_ABSOLUTE ${arg})
            set(path ${arg})
        else()
            set(path ${CMAKE_CURRENT_SOURCE_DIR}/${arg})
        endif()

        target_include_directories(sdk_intf_lib INTERFACE ${path})
    endforeach()
endfunction()

# 添加私有头文件路径（仅当前组件可见）
# 用法：sdk_add_private_include_directories(private_inc)
function(sdk_add_private_include_directories)
    foreach(arg ${ARGV})
        if(IS_ABSOLUTE ${arg})
            set(path ${arg})
        else()
            set(path ${CMAKE_CURRENT_SOURCE_DIR}/${arg})
        endif()

        target_include_directories(${CURRENT_STATIC_LIBRARY} PRIVATE ${path})
    endforeach()
endfunction()

# 添加全局系统头文件路径（抑制警告）
# 用法：sdk_add_global_system_include_directories(/usr/include/special)
function(sdk_add_global_system_include_directories)
    foreach(arg ${ARGV})
        if(IS_ABSOLUTE ${arg})
            set(path ${arg})
        else()
            set(path ${CMAKE_CURRENT_SOURCE_DIR}/${arg})
        endif()

        target_include_directories(sdk_intf_lib SYSTEM INTERFACE ${path})
    endforeach()
endfunction()

# 条件添加全局头文件路径
function(sdk_add_global_include_directories_ifdef feature)
    if(${${feature}})
        sdk_add_global_include_directories(${ARGN})
    endif()
endfunction()

# 条件添加私有头文件路径
function(sdk_add_private_include_directories_ifdef feature)
    if(${${feature}})
        sdk_add_private_include_directories(${ARGN})
    endif()
endfunction()

# 条件添加全局系统头文件路径
function(sdk_add_global_system_include_directories_ifdef feature)
    if(${${feature}})
        sdk_add_global_system_include_directories(${ARGN})
    endif()
endfunction()

# ============================================================================
# 编译定义函数
# ============================================================================

# 添加全局编译定义（传播到所有组件）
# 用法：sdk_add_global_compile_definitions(DEBUG=1 VERSION="1.0")
# 注意：此函数影响所有组件，应仅在 SDK 级配置文件中调用
function(sdk_add_global_compile_definitions)
    target_compile_definitions(sdk_intf_lib INTERFACE ${ARGV})
endfunction()

# 添加私有编译定义（仅当前组件）
# 用法：sdk_add_private_compile_definitions(INTERNAL_MACRO)
function(sdk_add_private_compile_definitions)
    target_compile_definitions(${CURRENT_STATIC_LIBRARY} PRIVATE ${ARGV})
endfunction()

# 条件添加全局编译定义
function(sdk_add_global_compile_definitions_ifdef feature)
    if(${${feature}})
        sdk_add_global_compile_definitions(${ARGN})
    endif()
endfunction()

# 条件添加私有编译定义
function(sdk_add_private_compile_definitions_ifdef feature)
    if(${${feature}})
        sdk_add_private_compile_definitions(${ARGN})
    endif()
endfunction()

# ============================================================================
# 编译选项函数
# ============================================================================

# 添加全局编译选项（传播到所有组件）
# 用法：sdk_add_global_compile_options(-Wall -O2)
# 注意：此函数影响所有组件，应仅在 SDK 级配置文件中调用
function(sdk_add_global_compile_options)
    target_compile_options(sdk_intf_lib INTERFACE ${ARGV})
endfunction()

# 添加私有编译选项（仅当前组件）
# 用法：sdk_add_private_compile_options(-Wno-unused-variable)
function(sdk_add_private_compile_options)
    target_compile_options(${CURRENT_STATIC_LIBRARY} PRIVATE ${ARGV})
endfunction()

# 条件添加全局编译选项
function(sdk_add_global_compile_options_ifdef feature)
    if(${${feature}})
        sdk_add_global_compile_options(${ARGN})
    endif()
endfunction()

# 条件添加私有编译选项
function(sdk_add_private_compile_options_ifdef feature)
    if(${${feature}})
        sdk_add_private_compile_options(${ARGN})
    endif()
endfunction()

# ============================================================================
# 链接选项函数
# ============================================================================

# 添加全局链接选项（传播到所有组件）
# 用法：sdk_add_global_link_options(-Wl,--gc-sections)
# 注意：此函数影响所有组件，应仅在 SDK 级配置文件中调用
function(sdk_add_global_link_options)
    target_link_options(sdk_intf_lib INTERFACE ${ARGV})
endfunction()

# 添加私有链接选项（仅当前组件）
function(sdk_add_private_link_options)
    target_link_options(${CURRENT_STATIC_LIBRARY} PRIVATE ${ARGV})
endfunction()

# 条件添加全局链接选项
function(sdk_add_global_link_options_ifdef feature)
    if(${${feature}})
        sdk_add_global_link_options(${ARGN})
    endif()
endfunction()

# 条件添加私有链接选项
function(sdk_add_private_link_options_ifdef feature)
    if(${${feature}})
        sdk_add_private_link_options(${ARGN})
    endif()
endfunction()

# ============================================================================
# 链接库函数
# ============================================================================

# 添加全局链接库（传播到所有组件）
# 用法：sdk_add_global_link_libraries(pthread m)
# 注意：此函数影响所有组件，应仅在 SDK 级配置文件中调用
function(sdk_add_global_link_libraries)
    target_link_libraries(sdk_intf_lib INTERFACE ${ARGV})
endfunction()

# 条件添加全局链接库
function(sdk_add_global_link_libraries_ifdef feature)
    if(${${feature}})
        sdk_add_global_link_libraries(${ARGN})
    endif()
endfunction()

# ============================================================================
# 子目录管理函数
# ============================================================================

# 条件添加子目录
# 用法：sdk_add_subdirectory_ifdef(CONFIG_FEATURE_X subdir)
function(sdk_add_subdirectory_ifdef feature dir)
    if(${${feature}})
        add_subdirectory(${dir})
    endif()
endfunction()

# 如果存在则添加子目录
# 用法：sdk_add_subdirectory_ifexists(optional_subdir)
function(sdk_add_subdirectory_ifexists dir)
    if(IS_ABSOLUTE ${dir})
        set(path ${dir})
    else()
        set(path ${CMAKE_CURRENT_SOURCE_DIR}/${dir})
    endif()

    if(EXISTS ${path})
        add_subdirectory(${dir})
    endif()
endfunction()

# ============================================================================
# 静态库添加函数
# ============================================================================

# 添加预编译静态库
# 用法：sdk_add_static_library(lib/prebuilt/libfoo.a)
function(sdk_add_static_library)
    foreach(arg ${ARGV})
        if(IS_DIRECTORY ${arg})
            message(FATAL_ERROR "sdk_add_static_library() was called on a directory")
        endif()

        if(IS_ABSOLUTE ${arg})
            set(path ${arg})
        else()
            set(path ${CMAKE_CURRENT_SOURCE_DIR}/${arg})
        endif()

        get_filename_component(library_name ${path} NAME_WE)
        message(STATUS "[register extern library : ${library_name}], path:${path}")
        set_property(GLOBAL APPEND PROPERTY SDK_LIBS ${path})
    endforeach()
endfunction()

# 条件添加预编译静态库
function(sdk_add_static_library_ifdef feature)
    if(${${feature}})
        sdk_add_static_library(${ARGN})
    endif()
endfunction()

# ============================================================================
# 辅助宏
# ============================================================================

# 如果未定义则设置变量
# 用法：sdk_ifndef(MY_VAR default_value)
macro(sdk_ifndef define val)
    if(NOT DEFINED ${define})
        set(${define} ${val})
    endif()
endmacro()

# ============================================================================
# 项目配置函数
# ============================================================================

# 设置主程序文件
# 用法：sdk_set_main_file(src/main.c)
macro(sdk_set_main_file)
    if(IS_ABSOLUTE ${ARGV0})
        set(path ${ARGV0})
    else()
        set(path ${CMAKE_CURRENT_SOURCE_DIR}/${ARGV0})
    endif()

    set(CURRENT_MAIN_FILE ${path})
endmacro()

# 设置链接脚本（嵌入式用）
# 用法：sdk_set_linker_script(ld/linker.ld)
function(sdk_set_linker_script ld)
    if(IS_ABSOLUTE ${ld})
        set(path ${ld})
    else()
        set(path ${CMAKE_CURRENT_SOURCE_DIR}/${ld})
    endif()

    set_property(GLOBAL PROPERTY LINKER_SCRIPT ${path})
endfunction()

# 设置输出目录
macro(sdk_set_output_dir dir)
    if(IS_ABSOLUTE ${dir})
        set(OUTPUT_DIR ${dir})
    else()
        set(OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/${dir})
    endif()
endmacro()

# ============================================================================
# 项目构建宏（包装内置 project）
# 用法：my_project(my_app)
# 注意：此宏会调用内置的 project() 命令
# ============================================================================
macro(my_project name)
    # 调用内置 project（CMake 会自动处理）
    project(${name} C CXX)

    # 设置输出文件名
    set(BIN_FILE ${CMAKE_BINARY_DIR}/${name})
    set(MAP_FILE ${CMAKE_BINARY_DIR}/${name}.map)

    # 创建可执行文件
    add_executable(${name} ${CURRENT_MAIN_FILE})

    # 链接接口库
    target_link_libraries(${name} PRIVATE sdk_intf_lib)

    # 获取所有注册的库
    get_property(SDK_LIBS_PROPERTY GLOBAL PROPERTY SDK_LIBS)

    # 获取库基本名称并排序
    set(BASIC_NAMES_LIST "")
    foreach(lib ${SDK_LIBS_PROPERTY})
        get_filename_component(lib_name ${lib} NAME_WE)
        list(APPEND BASIC_NAMES_LIST ${lib_name})
    endforeach()
    list(SORT BASIC_NAMES_LIST)

    # 根据排序结果恢复完整路径
    set(SORTED_SDK_LIBS "")
    foreach(name ${BASIC_NAMES_LIST})
        foreach(lib ${SDK_LIBS_PROPERTY})
            get_filename_component(lib_name ${lib} NAME_WE)
            if(lib_name STREQUAL name)
                if(NOT lib IN_LIST SORTED_SDK_LIBS)
                    list(APPEND SORTED_SDK_LIBS ${lib})
                    break()
                endif()
            endif()
        endforeach()
    endforeach()

    # 打印库链接顺序（调试用）
    message(STATUS "Libraries link order:")
    foreach(lib ${SORTED_SDK_LIBS})
        message(STATUS "  ${lib}")
    endforeach()

    # 更新全局 SDK_LIBS
    set_property(GLOBAL PROPERTY SDK_LIBS ${SORTED_SDK_LIBS})

    # 链接所有库（使用 whole-archive 确保所有符号被链接）
    if(SORTED_SDK_LIBS)
        target_link_libraries(${name} PRIVATE
            -Wl,--whole-archive
            ${SORTED_SDK_LIBS}
            -Wl,--no-whole-archive
        )
    endif()

    # 设置链接器选项（生成 map 文件）
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_link_options(${name} PRIVATE
            -Wl,-Map=${MAP_FILE}
        )
    endif()

    # 复制到输出目录（如果设置了）
    if(OUTPUT_DIR)
        add_custom_command(TARGET ${name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory ${OUTPUT_DIR}
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${name}> ${OUTPUT_DIR}/${name}
            COMMENT "Copy ${name} to ${OUTPUT_DIR}"
        )
    endif()

    # 打印配置信息
    message(STATUS "Project: ${name}")
    message(STATUS "Main file: ${CURRENT_MAIN_FILE}")
endmacro()

# ============================================================================
# 已弃用的 API（向后兼容，显示警告）
# ============================================================================

# 弃用警告宏
macro(_sdk_deprecated_warning old_name new_name)
    message(WARNING "${old_name}() is deprecated, use ${new_name}() for global settings or sdk_add_private_*() for component-specific settings. See README.md for details.")
endmacro()

# 弃用的 API 别名
function(sdk_add_include_directories)
    _sdk_deprecated_warning(sdk_add_include_directories sdk_add_global_include_directories)
    sdk_add_global_include_directories(${ARGV})
endfunction()

function(sdk_add_system_include_directories)
    _sdk_deprecated_warning(sdk_add_system_include_directories sdk_add_global_system_include_directories)
    sdk_add_global_system_include_directories(${ARGV})
endfunction()

function(sdk_add_compile_definitions)
    _sdk_deprecated_warning(sdk_add_compile_definitions sdk_add_global_compile_definitions)
    sdk_add_global_compile_definitions(${ARGV})
endfunction()

function(sdk_add_compile_options)
    _sdk_deprecated_warning(sdk_add_compile_options sdk_add_global_compile_options)
    sdk_add_global_compile_options(${ARGV})
endfunction()

function(sdk_add_link_options)
    _sdk_deprecated_warning(sdk_add_link_options sdk_add_global_link_options)
    sdk_add_global_link_options(${ARGV})
endfunction()

function(sdk_add_link_libraries)
    _sdk_deprecated_warning(sdk_add_link_libraries sdk_add_global_link_libraries)
    sdk_add_global_link_libraries(${ARGV})
endfunction()

# 弃用的条件 API 别名
function(sdk_add_include_directories_ifdef feature)
    _sdk_deprecated_warning(sdk_add_include_directories_ifdef sdk_add_global_include_directories_ifdef)
    sdk_add_global_include_directories_ifdef(${feature} ${ARGN})
endfunction()

function(sdk_add_compile_definitions_ifdef feature)
    _sdk_deprecated_warning(sdk_add_compile_definitions_ifdef sdk_add_global_compile_definitions_ifdef)
    sdk_add_global_compile_definitions_ifdef(${feature} ${ARGN})
endfunction()

function(sdk_add_compile_options_ifdef feature)
    _sdk_deprecated_warning(sdk_add_compile_options_ifdef sdk_add_global_compile_options_ifdef)
    sdk_add_global_compile_options_ifdef(${feature} ${ARGN})
endfunction()

function(sdk_add_link_options_ifdef feature)
    _sdk_deprecated_warning(sdk_add_link_options_ifdef sdk_add_global_link_options_ifdef)
    sdk_add_global_link_options_ifdef(${feature} ${ARGN})
endfunction()

function(sdk_add_link_libraries_ifdef feature)
    _sdk_deprecated_warning(sdk_add_link_libraries_ifdef sdk_add_global_link_libraries_ifdef)
    sdk_add_global_link_libraries_ifdef(${feature} ${ARGN})
endfunction()
