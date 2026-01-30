#!/usr/bin/env python3
"""
Component 10.1: scheduler_export Binary Test
Tests the scheduler_export executable.
"""

import json
import subprocess
import sys
from pathlib import Path

TEST_DIR = Path(__file__).parent.parent
BUILD_DIR = TEST_DIR / "build"
SCHEDULER_EXPORT = BUILD_DIR / "scheduler_export"
CSV_FILE = BUILD_DIR / "construction_schedule.csv"
JSON_FILE = BUILD_DIR / "construction_schedule.json"

def cleanup():
    """Remove test artifacts"""
    if CSV_FILE.exists():
        CSV_FILE.unlink()
    if JSON_FILE.exists():
        JSON_FILE.unlink()

def test_executable_exists():
    """Test 1: scheduler_export executable exists"""
    print("Test 1: Executable Exists")
    assert SCHEDULER_EXPORT.exists(), f"scheduler_export not found: {SCHEDULER_EXPORT}"
    print("  ✓ scheduler_export executable exists\n")

def test_exports_json():
    """Test 2: Exports JSON file"""
    print("Test 2: JSON Export")
    cleanup()
    
    result = subprocess.run(
        [str(SCHEDULER_EXPORT)],
        cwd=BUILD_DIR,
        capture_output=True,
        text=True
    )
    
    assert result.returncode == 0, f"scheduler_export failed with code {result.returncode}"
    assert JSON_FILE.exists(), "construction_schedule.json not created"
    
    # Verify JSON is valid
    with open(JSON_FILE, 'r') as f:
        data = json.load(f)
    
    assert "projectDuration" in data, "Missing projectDuration field"
    assert "tasks" in data, "Missing tasks field"
    assert len(data["tasks"]) > 0, "No tasks in schedule"
    
    print("  ✓ JSON exported and valid\n")

def test_exports_csv():
    """Test 3: Exports CSV file"""
    print("Test 3: CSV Export")
    cleanup()
    
    result = subprocess.run(
        [str(SCHEDULER_EXPORT)],
        cwd=BUILD_DIR,
        capture_output=True,
        text=True
    )
    
    assert result.returncode == 0, f"scheduler_export failed with code {result.returncode}"
    assert CSV_FILE.exists(), "construction_schedule.csv not created"
    
    # Verify CSV has content
    with open(CSV_FILE, 'r') as f:
        lines = f.readlines()
    
    assert len(lines) > 1, "CSV file has no data"
    assert "id,name,duration" in lines[0].lower(), "CSV header incorrect"
    
    print("  ✓ CSV exported and valid\n")

def test_exit_code_success():
    """Test 4: Exit code 0 on success"""
    print("Test 4: Exit Code on Success")
    cleanup()
    
    result = subprocess.run(
        [str(SCHEDULER_EXPORT)],
        cwd=BUILD_DIR,
        capture_output=True,
        text=True
    )
    
    assert result.returncode == 0, f"Expected exit code 0, got {result.returncode}"
    print("  ✓ Exit code 0 on success\n")

def test_output_messages():
    """Test 5: Output messages are informative"""
    print("Test 5: Output Messages")
    cleanup()
    
    result = subprocess.run(
        [str(SCHEDULER_EXPORT)],
        cwd=BUILD_DIR,
        capture_output=True,
        text=True
    )
    
    output = result.stdout + result.stderr
    
    assert "Building schedule" in output, "Missing build message"
    assert "Computing CPM" in output, "Missing CPM message"
    assert "Exporting" in output, "Missing export message"
    assert "Export complete" in output or "✓ Exported" in output, "Missing completion message"
    
    print("  ✓ Output messages are informative\n")

def test_can_be_called_from_script():
    """Test 6: Can be called programmatically (for agent tool)"""
    print("Test 6: Programmatic Usage")
    cleanup()
    
    # Simulate agent tool calling scheduler_export
    result = subprocess.run(
        [str(SCHEDULER_EXPORT)],
        cwd=BUILD_DIR,
        capture_output=True,
        text=True,
        timeout=10
    )
    
    assert result.returncode == 0, "Failed when called programmatically"
    assert JSON_FILE.exists(), "JSON not created when called programmatically"
    assert CSV_FILE.exists(), "CSV not created when called programmatically"
    
    print("  ✓ Can be called programmatically\n")

def run_tests():
    """Run all scheduler_export tests"""
    print("=" * 80)
    print("Component 10.1: scheduler_export Binary Test Suite")
    print("=" * 80)
    print()
    
    tests = [
        test_executable_exists,
        test_exports_json,
        test_exports_csv,
        test_exit_code_success,
        test_output_messages,
        test_can_be_called_from_script
    ]
    
    passed = 0
    failed = 0
    
    for test in tests:
        try:
            test()
            passed += 1
        except AssertionError as e:
            print(f"  ✗ {e}\n")
            failed += 1
        except Exception as e:
            print(f"  ✗ Unexpected error: {e}\n")
            failed += 1
    
    print("=" * 80)
    print(f"Results: {passed} passed, {failed} failed out of {len(tests)} tests")
    print("=" * 80)
    
    cleanup()
    return failed == 0

if __name__ == "__main__":
    success = run_tests()
    sys.exit(0 if success else 1)
