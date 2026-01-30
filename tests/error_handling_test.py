#!/usr/bin/env python3
"""Component 9.1: Error Handling Test Suite - wraps C++ error_export_test"""
import subprocess, sys
from pathlib import Path

BUILD_DIR = Path(__file__).parent.parent / "build"
ERROR_TEST = BUILD_DIR / "error_export_test"

def run():
    print("=" * 80)
    print("Component 9.1: Error Handling Test Suite")
    print("=" * 80)
    print()
    result = subprocess.run([str(ERROR_TEST)], cwd=BUILD_DIR)
    return result.returncode == 0

if __name__ == "__main__":
    sys.exit(0 if run() else 1)
