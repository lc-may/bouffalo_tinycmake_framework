# SDK API Reference

Complete reference for cmake_template SDK functions defined in `cmake/Extension.cmake`.

## Project Configuration

### sdk_set_main_file(path)
Set the main source file for the executable.

**Parameters:**
- `path`: Relative or absolute path to main source file

**Example:**
```cmake
sdk_set_main_file(main.c)
sdk_set_main_file(src/main.c)
```

**Placement:** Before `my_project()`

---

### my_project(name)
Create the executable project. This macro calls CMake's built-in `project()` and links all registered libraries.

**Parameters:**
- `name`: Project/executable name

**Example:**
```cmake
my_project(my_app)
```

**Placement:** Last line in app CMakeLists.txt

---

## Compile Definitions

### sdk_add_global_compile_definitions(def...)
Add preprocessor definitions that propagate to all components.

**Parameters:**
- `def`: One or more definitions (KEY or KEY=VALUE format)

**Example:**
```cmake
sdk_add_global_compile_definitions(DEBUG=1)
sdk_add_global_compile_definitions(VERSION="1.0" FEATURE_X)
```

**Placement:** Before `my_project()` in app CMakeLists.txt

---

### sdk_add_private_compile_definitions(def...)
Add preprocessor definitions only for current component.

**Parameters:**
- `def`: One or more definitions

**Example:**
```cmake
sdk_add_private_compile_definitions(INTERNAL_DEBUG)
```

**Placement:** After `sdk_generate_library()` in component CMakeLists.txt

---

## Compile Options

### sdk_add_global_compile_options(opt...)
Add compiler flags that propagate to all components.

**Parameters:**
- `opt`: One or more compiler options

**Example:**
```cmake
sdk_add_global_compile_options(-Wall -Wextra -O2)
```

**Placement:** Before `my_project()` in app CMakeLists.txt

---

### sdk_add_private_compile_options(opt...)
Add compiler flags only for current component.

**Parameters:**
- `opt`: One or more compiler options

**Example:**
```cmake
sdk_add_private_compile_options(-Wno-unused-variable)
```

**Placement:** After `sdk_generate_library()` in component CMakeLists.txt

---

## Component Management

### sdk_generate_library([name])
Create and register a static library for a component.

**Parameters:**
- `name`: Optional library name (defaults to directory name)

**Example:**
```cmake
sdk_generate_library()           # Uses directory name
sdk_generate_library(my_math)    # Explicit name
```

**Placement:** First line in component CMakeLists.txt

---

### sdk_library_add_sources(src...)
Add source files to current component library.

**Parameters:**
- `src`: One or more source file paths

**Example:**
```cmake
sdk_library_add_sources(
    src/math_ops.c
    src/math_utils.c
)
```

---

### sdk_add_global_include_directories(dir...)
Add include directories that propagate to dependent components.

**Parameters:**
- `dir`: One or more directory paths

**Example:**
```cmake
sdk_add_global_include_directories(include)
```

**Note:** For component public headers - other components can access.

---

### sdk_add_private_include_directories(dir...)
Add include directories only for current component.

**Parameters:**
- `dir`: One or more directory paths

**Example:**
```cmake
sdk_add_private_include_directories(internal/include)
```

**Note:** For component internal headers - only this component can access.

---

## Link Options

### sdk_add_global_link_options(opt...)
Add linker flags that propagate to all components.

**Parameters:**
- `opt`: One or more linker options

**Example:**
```cmake
sdk_add_global_link_options(-Wl,--gc-sections)
```

---

### sdk_add_global_link_libraries(lib...)
Add libraries to link against.

**Parameters:**
- `lib`: One or more library names

**Example:**
```cmake
sdk_add_global_link_libraries(pthread m)
```

---

## Output Configuration

### sdk_set_output_dir(dir)
Set output directory for the built executable.

**Parameters:**
- `dir`: Output directory path

**Example:**
```cmake
sdk_set_output_dir(${CMAKE_BINARY_DIR}/output)
```

---

## Conditional Functions

All global/private functions have `*_ifdef` variants that only apply if a configuration variable is defined:

```cmake
sdk_add_global_compile_definitions_ifdef(CONFIG_DEBUG DEBUG=1)
sdk_add_private_include_directories_ifdef(ENABLE_INTERNAL internal/)
sdk_add_subdirectory_ifdef(CONFIG_FEATURE_X subdir)
sdk_library_add_sources_ifdef(CONFIG_EXTRA src/extra.c)
```

---

## Prebuilt Libraries

### sdk_add_static_library(path)
Add a prebuilt static library.

**Parameters:**
- `path`: Path to .a file

**Example:**
```cmake
sdk_add_static_library(lib/prebuilt/libfoo.a)
```

---

## Global vs Private Summary

| Type | Prefix | Scope | Use In |
|------|--------|-------|--------|
| Global | `sdk_add_global_*` | All components | App CMakeLists.txt, SDK config |
| Private | `sdk_add_private_*` | Current component only | Component CMakeLists.txt |

**Important:** Global settings should only be used in SDK-level configuration (e.g., `CompilerFlags.cmake`) or app CMakeLists.txt. Using global settings in component CMakeLists.txt will affect other components unexpectedly.
