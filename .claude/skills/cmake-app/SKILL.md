---
name: cmake-app
description: Create and manage CMake applications in the cmake_template project. Use when users want to (1) create a new app with CMakeLists.txt and main.c, (2) add private components to an existing app, (3) modify compile definitions or options, (4) change the main file path. Triggers on 'new app', 'create app', 'cmake app', 'add component', 'modify cmake', 'sdk_set_main_file', 'add_subdirectory'.
---

# CMake App Management

Manage applications in the cmake_template project's apps/ directory.

## Workflow Decision Tree

**Creating a new app?** → Follow "Create New App" workflow

**Modifying existing app?** → Follow "Modify Existing App" workflow

## Create New App

Generate a complete app template with CMakeLists.txt, main.c, and components/ directory.

### Workflow

1. **Verify project location**: Ensure working directory contains apps/ folder
2. **Determine app name**: Ask user for app name if not provided (valid C identifier: lowercase, underscores, no spaces)
3. **Check for conflicts**: Verify apps/{app_name} does not already exist
4. **Create app using script**:
   ```bash
   python .claude/skills/cmake-app/scripts/create_app.py {app_name} --apps-dir apps
   ```
5. **Confirm creation**: Report created files and next steps

### Directory Structure Created

```
apps/{app_name}/
├── CMakeLists.txt      # App build configuration
├── main.c              # Entry point with basic skeleton
└── components/         # Empty directory for private components
```

### Template Files

Templates are in `assets/`:
- `CMakeLists.txt.template` - Basic app CMake configuration
- `main.c.template` - Main file with logger initialization and core module usage

The `{app_name}` placeholder is substituted when creating the app.

## Modify Existing App

Modify an existing app's CMakeLists.txt safely using `scripts/modify_cmake.py`.

### Supported Modifications

| Modification | Command | Placement |
|-------------|---------|-----------|
| Add private component | `--add-component <name>` | Before `sdk_set_main_file()` |
| Change main file | `--set-main <path>` | Replace existing call |
| Add definition | `--add-definition <def>` | Before `my_project()` |
| Add option | `--add-option <opt>` | Before `my_project()` |

### Usage Examples

```bash
# Add a private component
python .claude/skills/cmake-app/scripts/modify_cmake.py apps/my_app/CMakeLists.txt --add-component math

# Change main file path
python .claude/skills/cmake-app/scripts/modify_cmake.py apps/my_app/CMakeLists.txt --set-main src/main.c

# Add compile definition
python .claude/skills/cmake-app/scripts/modify_cmake.py apps/my_app/CMakeLists.txt --add-definition DEBUG=1

# Add compile option
python .claude/skills/cmake-app/scripts/modify_cmake.py apps/my_app/CMakeLists.txt --add-option -Wall

# List available apps
python .claude/skills/cmake-app/scripts/modify_cmake.py --list-apps apps
```

### Modification Rules

**Adding components** (insert before sdk_set_main_file):
```cmake
add_subdirectory(components/my_component)

sdk_set_main_file(main.c)
```

**Adding definitions** (insert before my_project):
```cmake
sdk_add_global_compile_definitions(MY_FLAG=1 DEBUG_MODE)

my_project(app_name)
```

**Changing main file** (replace existing):
```cmake
sdk_set_main_file(src/main.c)
```

### Safety Features

- Duplicate detection: Skips if modification already exists
- Validation: Checks for valid C identifier names
- Conflict prevention: Won't overwrite existing apps

## SDK API Quick Reference

| Function | Purpose | Example |
|----------|---------|---------|
| `sdk_set_main_file(path)` | Set main source file | `sdk_set_main_file(main.c)` |
| `my_project(name)` | Create executable project | `my_project(my_app)` |
| `add_subdirectory(dir)` | Add component subdirectory | `add_subdirectory(components/math)` |
| `sdk_add_global_compile_definitions(...)` | Add preprocessor defines | `sdk_add_global_compile_definitions(DEBUG=1)` |
| `sdk_add_global_compile_options(...)` | Add compiler flags | `sdk_add_global_compile_options(-Wall)` |

For complete SDK API documentation, see [references/sdk-api.md](references/sdk-api.md).

## Error Handling

| Error | Response |
|-------|----------|
| App already exists | Suggest modifying existing app or using different name |
| App not found | List available apps in apps/ directory |
| Invalid app name | Suggest valid C identifier format (lowercase, underscores only) |
| Duplicate modification | Skip with warning if definition/option already present |

## Build Instructions

After creating/modifying an app:

```bash
cd /path/to/cmake_template

# Build with default app
make APP_DIR=apps/{app_name}

# Or build directly with CMake
cmake -S apps/{app_name} -B build -DMY_SDK_BASE=$(pwd)
cmake --build build

# Run
./build/{app_name}
```
