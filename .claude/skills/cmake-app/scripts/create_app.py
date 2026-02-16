#!/usr/bin/env python3
"""
Create a new CMake app with template files.

Usage:
    create_app.py <app_name> --apps-dir <path>

Example:
    create_app.py my_app --apps-dir /home/leo/cmake_template/apps
"""

import sys
import os
import re
from pathlib import Path


def validate_app_name(name: str) -> bool:
    """Validate app name is a valid C identifier (lowercase, underscores)."""
    if not name:
        return False
    if not name[0].isalpha() and name[0] != '_':
        return False
    return all(c.isalnum() or c == '_' for c in name) and name.islower() or name.replace('_', '').islower()


def create_app(app_name: str, apps_dir: Path) -> bool:
    """Create new app directory with template files."""

    # Validate app name
    if not validate_app_name(app_name):
        print(f"Error: Invalid app name '{app_name}'. Use lowercase letters, digits, and underscores.")
        print("       Name must start with a letter or underscore.")
        return False

    app_dir = apps_dir / app_name

    # Check if already exists
    if app_dir.exists():
        print(f"Error: App directory already exists: {app_dir}")
        return False

    # Get skill directory (where this script is located)
    script_dir = Path(__file__).parent
    skill_dir = script_dir.parent
    assets_dir = skill_dir / "assets"

    # Read templates
    cmake_template_path = assets_dir / "CMakeLists.txt.template"
    main_template_path = assets_dir / "main.c.template"

    if not cmake_template_path.exists():
        print(f"Error: Template not found: {cmake_template_path}")
        return False

    if not main_template_path.exists():
        print(f"Error: Template not found: {main_template_path}")
        return False

    cmake_template = cmake_template_path.read_text()
    main_template = main_template_path.read_text()

    # Substitute placeholders
    cmake_content = cmake_template.replace("{app_name}", app_name)
    main_content = main_template.replace("{app_name}", app_name)

    # Create directory structure
    app_dir.mkdir(parents=True)
    (app_dir / "components").mkdir()

    # Write files
    (app_dir / "CMakeLists.txt").write_text(cmake_content)
    (app_dir / "main.c").write_text(main_content)

    print(f"Created app: {app_dir}")
    print(f"  - CMakeLists.txt")
    print(f"  - main.c")
    print(f"  - components/")
    print()
    print("Build with:")
    print(f"  make APP_DIR=apps/{app_name}")
    return True


def main():
    if len(sys.argv) < 4 or sys.argv[2] != '--apps-dir':
        print(__doc__)
        sys.exit(1)

    app_name = sys.argv[1]
    apps_dir = Path(sys.argv[3])

    if not apps_dir.exists():
        print(f"Error: apps directory not found: {apps_dir}")
        sys.exit(1)

    success = create_app(app_name, apps_dir)
    sys.exit(0 if success else 1)


if __name__ == "__main__":
    main()
