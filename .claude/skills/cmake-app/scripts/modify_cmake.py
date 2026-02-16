#!/usr/bin/env python3
"""
Safely modify a CMakeLists.txt file for cmake_template apps.

Usage:
    modify_cmake.py <cmake_file> --add-component <name>
    modify_cmake.py <cmake_file> --set-main <path>
    modify_cmake.py <cmake_file> --add-definition <def>
    modify_cmake.py <cmake_file> --add-option <opt>

Examples:
    modify_cmake.py apps/my_app/CMakeLists.txt --add-component math
    modify_cmake.py apps/my_app/CMakeLists.txt --set-main src/main.c
    modify_cmake.py apps/my_app/CMakeLists.txt --add-definition DEBUG=1
    modify_cmake.py apps/my_app/CMakeLists.txt --add-option -Wall
"""

import sys
import re
from pathlib import Path


def read_cmake(filepath: Path) -> str:
    """Read CMakeLists.txt content."""
    return filepath.read_text()


def write_cmake(filepath: Path, content: str):
    """Write CMakeLists.txt content."""
    filepath.write_text(content)


def add_component(content: str, component_name: str) -> str:
    """Add add_subdirectory for a component before sdk_set_main_file."""
    line = f"add_subdirectory(components/{component_name})"

    # Check if already exists
    if line in content:
        print(f"Warning: Component '{component_name}' already added")
        return content

    # Insert before sdk_set_main_file
    pattern = r'(sdk_set_main_file\()'
    replacement = f'{line}\n\n\\1'
    return re.sub(pattern, replacement, content)


def set_main_file(content: str, main_path: str) -> str:
    """Replace the main file path in sdk_set_main_file."""
    pattern = r'sdk_set_main_file\([^)]*\)'
    replacement = f'sdk_set_main_file({main_path})'
    new_content = re.sub(pattern, replacement, content)

    if new_content == content:
        print("Warning: sdk_set_main_file not found, adding it")
        # Add before my_project
        pattern = r'(my_project\()'
        replacement = f'sdk_set_main_file({main_path})\n\n\\1'
        new_content = re.sub(pattern, replacement, content)

    return new_content


def add_definition(content: str, definition: str) -> str:
    """Add compile definition before my_project."""
    line = f"sdk_add_global_compile_definitions({definition})"

    # Check if definition already exists
    if definition in content:
        print(f"Warning: Definition '{definition}' may already exist")

    # Insert before my_project
    pattern = r'(my_project\()'
    replacement = f'{line}\n\n\\1'
    return re.sub(pattern, replacement, content)


def add_option(content: str, option: str) -> str:
    """Add compile option before my_project."""
    line = f"sdk_add_global_compile_options({option})"

    # Check if option already exists
    if option in content:
        print(f"Warning: Option '{option}' may already exist")

    # Insert before my_project
    pattern = r'(my_project\()'
    replacement = f'{line}\n\n\\1'
    return re.sub(pattern, replacement, content)


def list_apps(apps_dir: Path):
    """List available apps in the apps directory."""
    print("Available apps:")
    for item in sorted(apps_dir.iterdir()):
        if item.is_dir() and (item / "CMakeLists.txt").exists():
            print(f"  - {item.name}")


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)

    cmake_file = Path(sys.argv[1])

    # Handle --list-apps
    if sys.argv[1] == '--list-apps':
        if len(sys.argv) < 3:
            print("Usage: modify_cmake.py --list-apps <apps_dir>")
            sys.exit(1)
        list_apps(Path(sys.argv[2]))
        sys.exit(0)

    if len(sys.argv) < 4:
        print(__doc__)
        sys.exit(1)

    action = sys.argv[2]
    value = sys.argv[3]

    if not cmake_file.exists():
        print(f"Error: File not found: {cmake_file}")
        sys.exit(1)

    content = read_cmake(cmake_file)

    if action == '--add-component':
        content = add_component(content, value)
    elif action == '--set-main':
        content = set_main_file(content, value)
    elif action == '--add-definition':
        content = add_definition(content, value)
    elif action == '--add-option':
        content = add_option(content, value)
    else:
        print(f"Error: Unknown action: {action}")
        sys.exit(1)

    write_cmake(cmake_file, content)
    print(f"Modified: {cmake_file}")


if __name__ == "__main__":
    main()
