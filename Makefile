# ============================================================================
# Makefile - 构建入口
# 用法：
#   make              # 默认构建
#   make debug        # Debug 构建
#   make release      # Release 构建
#   make clean        # 清理
#   make run          # 构建并运行
# ============================================================================

SDK_BASE ?= $(abspath .)
APP_DIR ?= apps/main_app
BUILD_DIR ?= build
BUILD_TYPE ?= Release

# CMake 命令
CMAKE ?= cmake

# 默认目标
.PHONY: all
all: $(BUILD_DIR)

# 创建构建目录并配置
$(BUILD_DIR):
	@echo "=== Configuring project ==="
	$(CMAKE) -S $(APP_DIR) -B $(BUILD_DIR) \
		-DMY_SDK_BASE=$(SDK_BASE) \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	@echo "=== Building project ==="
	$(CMAKE) --build $(BUILD_DIR) -j$(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

# Debug 构建
.PHONY: debug
debug:
	@$(MAKE) BUILD_TYPE=Debug

# Release 构建
.PHONY: release
release:
	@$(MAKE) BUILD_TYPE=Release

# 使用 Ninja（更快）
.PHONY: ninja
ninja:
	@echo "=== Configuring with Ninja ==="
	$(CMAKE) -S $(APP_DIR) -B $(BUILD_DIR) -G Ninja \
		-DMY_SDK_BASE=$(SDK_BASE) \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	@echo "=== Building with Ninja ==="
	ninja -C $(BUILD_DIR)

# 清理
.PHONY: clean
clean:
	@echo "=== Cleaning build directory ==="
	rm -rf $(BUILD_DIR)

# 重新构建
.PHONY: rebuild
rebuild: clean all

# 运行程序
.PHONY: run
run: all
	@echo "=== Running application ==="
	./$(BUILD_DIR)/demo_app

# 运行 big_app（带私有组件的示例）
.PHONY: big_app
big_app:
	@echo "=== Configuring big_app ==="
	$(CMAKE) -S apps/big_app -B build_big \
		-DMY_SDK_BASE=$(SDK_BASE) \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	@echo "=== Building big_app ==="
	$(CMAKE) --build build_big -j$(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

# 运行 big_app
.PHONY: run_big
run_big: big_app
	@echo "=== Running big_app ==="
	./build_big/big_app

# 清理 big_app
.PHONY: clean_big
clean_big:
	@echo "=== Cleaning big_app build directory ==="
	rm -rf build_big

# 显示帮助
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all       - Build project (default)"
	@echo "  debug     - Build with Debug configuration"
	@echo "  release   - Build with Release configuration"
	@echo "  ninja     - Build using Ninja (faster)"
	@echo "  clean     - Remove build directory"
	@echo "  rebuild   - Clean and rebuild"
	@echo "  run       - Build and run the application"
	@echo "  big_app   - Build big_app (with private components)"
	@echo "  run_big   - Build and run big_app"
	@echo "  clean_big - Remove big_app build directory"
	@echo ""
	@echo "Variables:"
	@echo "  SDK_BASE   - SDK base path (default: current directory)"
	@echo "  APP_DIR    - Application directory (default: apps/main_app)"
	@echo "  BUILD_DIR  - Build output directory (default: build)"
	@echo "  BUILD_TYPE - CMake build type (default: Release)"
