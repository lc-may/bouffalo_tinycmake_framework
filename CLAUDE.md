# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

```bash
make              # Default build (Release)
make debug        # Debug build
make run          # Build and run main_app
make clean        # Remove build directory
make ninja        # Build using Ninja (faster)
make big_app      # Build big_app (with private components)
make run_big      # Build and run big_app
```

Build specific app directly:
```bash
cmake -S apps/main_app -B build -DMY_SDK_BASE=$(pwd)
cmake --build build
```

Build types: `Release` (default), `Debug`, `RelWithDebInfo`, `MinSizeRel`

## Architecture

This is a CMake-based C/C++ project framework extracted from Bouffalo SDK patterns.

### Key Design Patterns

1. **Interface Library Pattern** (`sdk_intf_lib`): All global compiler settings propagate to components via an INTERFACE library. Components automatically inherit settings by linking to `sdk_intf_lib`.

2. **Global Registry Pattern**: Components self-register via `set_property(GLOBAL APPEND PROPERTY SDK_LIBS ...)` in `sdk_generate_library()`. The `my_project()` macro collects all registered libraries.

3. **Whole-Archive Linking**: All component libraries are linked with `-Wl,--whole-archive` to ensure all symbols are included.

### Directory Structure

```
cmake/
├── Extension.cmake      # Core API definitions (sdk_generate_library, etc.)
├── CompilerFlags.cmake  # Global compiler flags (affects ALL components)
└── MySDKConfig.cmake    # SDK entry point, includes components/

components/              # Shared components accessible to all apps
├── CMakeLists.txt       # add_subdirectory() for each component
├── core/
└── utils/

apps/
├── main_app/            # Basic application
└── big_app/             # App with private components
    └── components/      # Private components (only big_app can access)
```

### Component CMakeLists.txt Pattern

```cmake
sdk_generate_library()                          # Creates library named after directory
sdk_library_add_sources(src/foo.c)              # Add source files
sdk_add_global_include_directories(include)     # Public headers (propagates to dependents)
sdk_add_private_include_directories(internal)   # Private headers (only this component)
```

### Creating a New Component

1. Create `components/mycomponent/{include,src}/`
2. Create `components/mycomponent/CMakeLists.txt` using the pattern above
3. Add `add_subdirectory(mycomponent)` to `components/CMakeLists.txt`

### Global vs Private APIs

- **Global** (`sdk_add_global_*`): Affects ALL components. Only use in `cmake/CompilerFlags.cmake` or SDK-level config.
- **Private** (`sdk_add_private_*`): Affects only current component. Use in component CMakeLists.txt.

For component public headers, use `sdk_add_global_include_directories()` to expose headers to other components.

### Nested Private Subcomponents

A component can have internal subcomponents visible only to itself:
- Parent adds `add_subdirectory(internal)` and links privately
- Subcomponent uses `sdk_add_private_include_directories()` (not global)
- See `apps/big_app/components/big_math/internal/` for example
