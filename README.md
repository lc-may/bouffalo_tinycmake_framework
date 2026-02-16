# CMake Template Framework

基于 Bouffalo SDK CMake 架构提取的通用 C/C++ 项目构建框架。

## 特性

- **组件化架构** - 通过 `sdk_generate_library()` 自动注册组件
- **全局设置传播** - 使用 INTERFACE 库自动传递编译选项到所有组件
- **条件编译支持** - 内置 `*_ifdef()` 系列函数支持 Kconfig 风格配置
- **自动库链接** - 使用 `--whole-archive` 确保所有符号被正确链接
- **私有组件支持** - 应用可拥有独立的私有组件目录
- **嵌套私有子组件** - 组件内部可创建仅自身可访问的子组件
- **跨平台支持** - 支持 Linux、macOS、Windows

## 目录结构

```
cmake_template/
├── Makefile                      # 构建入口
├── cmake/
│   ├── Extension.cmake           # 核心 API 定义
│   ├── CompilerFlags.cmake       # 编译器选项配置
│   └── MySDKConfig.cmake         # SDK 配置入口
├── components/                   # 公共组件目录
│   ├── CMakeLists.txt
│   ├── core/                     # 核心组件示例
│   │   ├── CMakeLists.txt
│   │   ├── include/
│   │   └── src/
│   └── utils/                    # 工具组件示例
│       ├── CMakeLists.txt
│       ├── include/
│       └── src/
└── apps/
    ├── main_app/                 # 基础应用程序
    │   ├── CMakeLists.txt
    │   └── main.c
    └── big_app/                  # 带私有组件的应用示例
        ├── CMakeLists.txt
        ├── main.c
        └── components/           # 应用私有组件
            ├── big_math/         # 带嵌套私有子组件
            │   ├── CMakeLists.txt
            │   ├── include/
            │   ├── src/
            │   └── internal/     # 嵌套私有子组件
            │       ├── CMakeLists.txt
            │       ├── include/
            │       └── src/
            └── big_string/
                ├── CMakeLists.txt
                ├── include/
                └── src/
```

## 快速开始

```bash
# 构建
make

# 构建并运行
make run

# Debug 构建
make debug

# 清理
make clean

# 使用 Ninja（更快）
make ninja
```

## 核心 API

### 组件注册

```cmake
# 创建并注册静态库（自动使用目录名）
sdk_generate_library()

# 或指定库名
sdk_generate_library(mylib)
```

### 源文件管理

```cmake
# 添加源文件
sdk_library_add_sources(src/foo.c src/bar.c)

# 条件添加源文件
sdk_library_add_sources_ifdef(CONFIG_FEATURE_X src/feature_x.c)
```

### 头文件路径

```cmake
# 全局公共头文件（传播到所有组件，仅用于 SDK 级配置）
sdk_add_global_include_directories(include)

# 组件公共头文件（传播到依赖此组件的目标）
sdk_add_global_include_directories(include)

# 私有头文件（仅当前组件可见）
sdk_add_private_include_directories(private_inc)

# 全局系统头文件（抑制警告）
sdk_add_global_system_include_directories(/usr/include/special)
```

### 编译定义和选项

```cmake
# 全局编译定义（所有组件）
sdk_add_global_compile_definitions(DEBUG=1 VERSION="1.0")

# 私有编译定义（仅当前组件）
sdk_add_private_compile_definitions(INTERNAL_MACRO)

# 全局编译选项（所有组件）
sdk_add_global_compile_options(-Wall -O2)

# 私有编译选项（仅当前组件）
sdk_add_private_compile_options(-Wno-unused-variable)

# 全局链接选项（所有组件）
sdk_add_global_link_options(-Wl,--gc-sections)

# 私有链接选项（仅当前组件）
sdk_add_private_link_options(-Wl,--export-dynamic)

# 全局链接库（所有组件）
sdk_add_global_link_libraries(pthread m)
```

### 子目录管理

```cmake
# 条件添加子目录
sdk_add_subdirectory_ifdef(CONFIG_FEATURE_X subdir)

# 存在则添加
sdk_add_subdirectory_ifexists(optional_dir)
```

### 预编译库

```cmake
# 添加预编译静态库
sdk_add_static_library(lib/prebuilt/libfoo.a)
```

### 项目配置

```cmake
# 设置主程序文件
sdk_set_main_file(main.c)

# 设置输出目录
sdk_set_output_dir(${CMAKE_BINARY_DIR}/output)

# 创建项目（替代内置 project）
my_project(my_app)
```

## 全局 vs 私有设置

### 概念说明

本框架区分**全局设置**和**私有设置**：

| 类型 | API 前缀 | 作用范围 | 使用场景 |
|------|---------|---------|---------|
| **全局** | `sdk_add_global_*` | 所有组件 | SDK 级配置（CompilerFlags.cmake） |
| **私有** | `sdk_add_private_*` | 当前组件 | 组件内部特定设置 |

### 全局设置 API（影响所有组件）

这些函数修改 `sdk_intf_lib` INTERFACE 库，设置会**传播到所有组件**：

```cmake
# 仅用于 cmake/CompilerFlags.cmake 或 SDK 顶层配置
sdk_add_global_compile_options(...)      # 编译选项
sdk_add_global_include_directories(...)  # 头文件路径
sdk_add_global_compile_definitions(...)  # 编译定义
sdk_add_global_link_options(...)         # 链接选项
sdk_add_global_link_libraries(...)       # 链接库
```

**重要**：这些函数**不应在组件 CMakeLists.txt 中调用**，否则会影响其他组件！

### 私有设置 API（仅影响当前组件）

这些函数仅影响调用它的组件：

```cmake
# 用于组件内部
sdk_add_private_compile_options(...)      # 编译选项
sdk_add_private_include_directories(...)  # 头文件路径
sdk_add_private_compile_definitions(...)  # 编译定义
sdk_add_private_link_options(...)         # 链接选项
```

### 组件头文件传播

组件需要对外暴露的头文件应使用 `sdk_add_global_include_directories()`：

```cmake
# 组件 CMakeLists.txt
sdk_generate_library()

sdk_library_add_sources(src/mycomponent.c)

# 公共头文件（其他组件可访问）
sdk_add_global_include_directories(include)

# 私有头文件（仅本组件可见）
sdk_add_private_include_directories(src/internal)
```

### 已弃用的 API

以下旧 API 仍可用但会显示弃用警告：

```cmake
# 已弃用，请使用对应的 sdk_add_global_* 或 sdk_add_private_*
sdk_add_compile_options(...)          # → sdk_add_global_compile_options
sdk_add_include_directories(...)      # → sdk_add_global_include_directories
sdk_add_compile_definitions(...)      # → sdk_add_global_compile_definitions
sdk_add_link_options(...)             # → sdk_add_global_link_options
sdk_add_link_libraries(...)           # → sdk_add_global_link_libraries
```

## 创建新组件

1. 在 `components/` 下创建目录：

```bash
mkdir -p components/mycomponent/{include,src}
```

2. 创建 `components/mycomponent/CMakeLists.txt`：

```cmake
sdk_generate_library()

sdk_library_add_sources(
    src/mycomponent.c
)

# 公共头文件（其他组件可访问）
sdk_add_global_include_directories(include)

# 私有编译选项（仅本组件）
sdk_add_private_compile_options(-Wno-unused-parameter)

# 可选：条件编译
if(CONFIG_SOME_FEATURE)
    sdk_library_add_sources(src/extra.c)
    sdk_add_private_compile_definitions(ENABLE_EXTRA)
endif()
```

3. 在 `components/CMakeLists.txt` 中添加：

```cmake
add_subdirectory(mycomponent)
```

## 创建新应用

1. 创建应用目录：

```bash
mkdir -p apps/myapp
```

2. 创建 `apps/myapp/CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.15)

if(NOT DEFINED MY_SDK_BASE)
    set(MY_SDK_BASE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
endif()

include(${MY_SDK_BASE}/cmake/MySDKConfig.cmake)

sdk_set_main_file(main.c)

my_project(myapp)
```

3. 创建 `apps/myapp/main.c`：

```c
#include <stdio.h>
#include "core.h"
#include "utils.h"

int main(void) {
    core_init();
    printf("Hello!\n");
    return 0;
}
```

4. 构建应用：

```bash
cmake -S apps/myapp -B build -DMY_SDK_BASE=$(pwd)
cmake --build build
```

## 创建带私有组件的应用

应用可以拥有自己的私有组件，这些组件仅在该应用中使用。

### 目录结构

```
apps/big_app/
├── CMakeLists.txt              # 应用构建文件
├── main.c                      # 主程序
└── components/                 # 私有组件目录
    ├── big_math/               # 私有组件1
    │   ├── CMakeLists.txt
    │   ├── include/
    │   │   └── big_math.h      # 公共 API
    │   └── src/
    │       └── big_math.c
    └── big_string/             # 私有组件2
        ├── CMakeLists.txt
        ├── include/
        │   └── big_string.h
        └── src/
            └── big_string.c
```

### 应用 CMakeLists.txt

```cmake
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
```

### 私有组件 CMakeLists.txt

```cmake
# components/big_math/CMakeLists.txt
sdk_generate_library()

sdk_library_add_sources(
    src/big_math.c
)

# 公共头文件（应用和其他组件可访问）
sdk_add_global_include_directories(include)
```

## 组件内部嵌套私有子组件

组件可以拥有自己的私有子组件，该子组件仅对父组件可见，其他组件和应用无法访问。

### 使用场景

- 组件内部实现细节需要隐藏
- 将复杂组件拆分为更小的模块
- 提供内部辅助函数，不对外暴露

### 目录结构

```
apps/big_app/components/big_math/
├── CMakeLists.txt              # 父组件构建文件
├── include/
│   └── big_math.h              # 公共 API（对外暴露）
├── src/
│   └── big_math.c              # 可以访问 internal_helper.h
└── internal/                   # 私有子组件（仅 big_math 可见）
    ├── CMakeLists.txt
    ├── include/
    │   └── internal_helper.h   # 私有头文件
    └── src/
        └── internal_helper.c
```

### 父组件配置

```cmake
# big_math/CMakeLists.txt

# 先创建 big_math 库
sdk_generate_library()

# 添加内部私有子组件
add_subdirectory(internal)

# 添加父组件源文件
sdk_library_add_sources(
    src/big_math.c
)

# 公共头文件（应用和其他组件可访问）
sdk_add_global_include_directories(include)

# 私有头文件路径 - 让 big_math.c 可访问 internal 的头文件
sdk_add_private_include_directories(internal/include)

# 私有链接内部组件
target_link_libraries(big_math PRIVATE internal)
```

### 私有子组件配置

```cmake
# big_math/internal/CMakeLists.txt

sdk_generate_library()

sdk_library_add_sources(
    src/internal_helper.c
)

# 关键：使用 PRIVATE 而非 GLOBAL，不对外暴露
sdk_add_private_include_directories(include)
```

### 访问权限说明

| 文件 | 能否访问 `internal_helper.h` |
|------|------------------------------|
| `big_math/src/big_math.c` | ✅ 可以 |
| `big_string/src/big_string.c` | ❌ 不可以 |
| `apps/big_app/main.c` | ❌ 不可以 |
| 其他公共组件 | ❌ 不可以 |

### 完整示例

**internal/include/internal_helper.h:**
```c
#ifndef INTERNAL_HELPER_H
#define INTERNAL_HELPER_H

int internal_is_negative(int n);
int internal_abs(int n);
int internal_sign(int n);

#endif
```

**big_math/src/big_math.c:**
```c
#include "big_math.h"
#include "internal_helper.h"  /* 仅 big_math 可访问 */

int big_abs_add(int a, int b) {
    return internal_abs(a) + internal_abs(b);
}
```

**main.c:**
```c
#include "big_math.h"
// #include "internal_helper.h"  // 编译错误！不可访问

int main(void) {
    int result = big_abs_add(-5, 3);  // 正常使用公共 API
    return 0;
}
```

## 设计模式

### 1. INTERFACE 库模式

所有全局设置通过 `sdk_intf_lib` INTERFACE 库传播：

```
sdk_intf_lib (INTERFACE)
    │
    ├── 编译选项 (-Wall, -O2, ...)
    ├── 编译定义 (DEBUG, VERSION, ...)
    ├── 头文件路径 (include/, ...)
    └── 链接选项 (--gc-sections, ...)

    ↓ 自动传播

所有 sdk_generate_library() 创建的库
```

### 2. 全局注册表模式

组件通过全局属性注册，项目构建时自动收集：

```cmake
# 组件注册
set_property(GLOBAL APPEND PROPERTY SDK_LIBS ${library_name})

# 项目构建时收集
get_property(SDK_LIBS GLOBAL PROPERTY SDK_LIBS)
```

### 3. Whole Archive 链接

确保静态库中的所有符号都被链接：

```cmake
target_link_libraries(app
    -Wl,--whole-archive
    ${SDK_LIBS}
    -Wl,--no-whole-archive
)
```

## 构建类型

| 类型 | 优化级别 | 说明 |
|------|---------|------|
| Debug | -O0 -g | 调试版本 |
| Release | -O2 | 发布版本（默认） |
| RelWithDebInfo | -O2 -g | 带调试信息的发布版本 |
| MinSizeRel | -Os | 最小尺寸版本 |

```bash
make BUILD_TYPE=Debug
# 或
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

## 与 Bouffalo SDK 的差异

| 特性 | Bouffalo SDK | cmake_template |
|------|-------------|----------------|
| 工具链 | RISC-V 交叉编译 | 本地 GCC/Clang |
| Kconfig | 完整支持 | 需自行集成 |
| 链接脚本 | 需要 | 不需要 |
| 多核支持 | 有 | 无 |
| 独立库构建 | library.mk | 可扩展 |
| API 命名 | sdk_add_* | sdk_add_global_*/sdk_add_private_* |

## 扩展建议

### 添加 Kconfig 支持

1. 复制 Bouffalo SDK 的 `tools/kconfig/` 目录
2. 在 Makefile 中添加 menuconfig 目标
3. 使用 `kconfig2cmake.py` 生成 `.config.cmake`

### 添加单元测试

```cmake
# tests/CMakeLists.txt
enable_testing()
add_executable(test_core test_core.c)
target_link_libraries(test_core core)
add_test(NAME test_core COMMAND test_core)
```

### 添加安装支持

```cmake
# 在 MySDKConfig.cmake 末尾添加
include(GNUInstallDirs)
install(DIRECTORY components/ DESTINATION ${CMAKE_INSTALL_LIBDIR}/mysdk)
```

## 许可证

MIT License

## 参考

- [Bouffalo SDK](https://github.com/bouffalolab/bouffalo_sdk)
- [CMake 官方文档](https://cmake.org/documentation/)
