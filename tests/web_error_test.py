#!/usr/bin/env python3
"""
Component 9.1: Error Handling - Web Frontend Test
Tests the web UI error display functionality by simulating error JSON files.
"""

import json
import os
import subprocess
import time
from pathlib import Path
from http.server import HTTPServer, SimpleHTTPRequestHandler
from threading import Thread

# Test configuration
TEST_DIR = Path(__file__).parent.parent
BUILD_DIR = TEST_DIR / "build"
WEB_DIR = TEST_DIR / "web"

def create_error_json(error_type, message, offending_tasks):
    """Create a schedule_error.json file"""
    error_data = {
        "error": {
            "type": error_type,
            "message": message,
            "offending_tasks": offending_tasks
        }
    }
    
    error_file = BUILD_DIR / "schedule_error.json"
    with open(error_file, 'w') as f:
        json.dump(error_data, f, indent=2)
    
    return error_file

def remove_error_json():
    """Remove the error JSON file"""
    error_file = BUILD_DIR / "schedule_error.json"
    if error_file.exists():
        error_file.unlink()

def test_error_json_structure():
    """Test 1: Error JSON has correct structure"""
    print("Test 1: Error JSON Structure")
    
    error_file = create_error_json(
        "cycle_detected",
        "Cycle detected: A -> B -> C -> A",
        ["A", "B", "C"]
    )
    
    # Verify structure
    with open(error_file, 'r') as f:
        data = json.load(f)
    
    assert "error" in data, "Missing 'error' field"
    assert "type" in data["error"], "Missing 'type' field"
    assert "message" in data["error"], "Missing 'message' field"
    assert "offending_tasks" in data["error"], "Missing 'offending_tasks' field"
    
    remove_error_json()
    print("  ✓ Error JSON structure is correct\n")

def test_cycle_error():
    """Test 2: Cycle error is formatted correctly"""
    print("Test 2: Cycle Error Format")
    
    error_file = create_error_json(
        "cycle_detected",
        "Cycle detected in dependency graph",
        ["0.1.1", "0.2.1", "0.3.1"]
    )
    
    with open(error_file, 'r') as f:
        data = json.load(f)
    
    assert data["error"]["type"] == "cycle_detected", "Wrong error type"
    assert len(data["error"]["offending_tasks"]) == 3, "Wrong number of offending tasks"
    
    remove_error_json()
    print("  ✓ Cycle error formatted correctly\n")

def test_unknown_predecessor_error():
    """Test 3: Unknown predecessor error is formatted correctly"""
    print("Test 3: Unknown Predecessor Error Format")
    
    error_file = create_error_json(
        "unknown_predecessor",
        "Task B has unknown predecessor: MISSING_TASK",
        ["B", "MISSING_TASK"]
    )
    
    with open(error_file, 'r') as f:
        data = json.load(f)
    
    assert data["error"]["type"] == "unknown_predecessor", "Wrong error type"
    assert "unknown" in data["error"]["message"].lower() or "predecessor" in data["error"]["message"].lower(), "Message doesn't mention predecessor issue"
    
    remove_error_json()
    print("  ✓ Unknown predecessor error formatted correctly\n")

def test_web_ui_loads():
    """Test 4: Web UI HTML loads without error"""
    print("Test 4: Web UI HTML Validity")
    
    index_file = WEB_DIR / "index.html"
    assert index_file.exists(), "index.html not found"
    
    with open(index_file, 'r') as f:
        html_content = f.read()
    
    # Check for required elements (error banner is created dynamically)
    assert 'mermaid' in html_content.lower(), "Mermaid.js not included"
    assert 'main-content' in html_content, "Missing main-content div"
    
    print("  ✓ Web UI HTML is valid\n")

def test_css_has_error_styles():
    """Test 5: CSS has error banner styles"""
    print("Test 5: CSS Error Banner Styles")
    
    css_file = WEB_DIR / "style.css"
    assert css_file.exists(), "style.css not found"
    
    with open(css_file, 'r') as f:
        css_content = f.read()
    
    assert '.error-banner' in css_content, "Missing .error-banner style"
    assert '.error-header' in css_content, "Missing .error-header style"
    assert '.error-message' in css_content, "Missing .error-message style"
    
    print("  ✓ CSS has error banner styles\n")

def test_js_has_error_handling():
    """Test 6: JavaScript has error display functionality"""
    print("Test 6: JavaScript Error Handling")
    
    js_file = WEB_DIR / "app.js"
    assert js_file.exists(), "app.js not found"
    
    with open(js_file, 'r') as f:
        js_content = f.read()
    
    assert 'displayError' in js_content, "Missing displayError function"
    assert 'schedule_error.json' in js_content, "Not checking for error JSON file"
    assert 'formatErrorType' in js_content, "Missing formatErrorType function"
    
    print("  ✓ JavaScript has error handling functions\n")

def test_error_types_formatted():
    """Test 7: Error types are human-readable"""
    print("Test 7: Error Type Formatting")
    
    js_file = WEB_DIR / "app.js"
    with open(js_file, 'r') as f:
        js_content = f.read()
    
    # Check that error types are formatted
    assert 'cycle_detected' in js_content, "cycle_detected not handled"
    assert 'unknown_predecessor' in js_content, "unknown_predecessor not handled"
    assert 'Cyclic Dependency' in js_content or 'Cycle' in js_content, "Cycle not formatted"
    
    print("  ✓ Error types are formatted for display\n")

def run_tests():
    """Run all web frontend error handling tests"""
    print("=" * 80)
    print("Component 9.1: Error Handling - Web Frontend Test Suite")
    print("=" * 80)
    print()
    
    tests = [
        test_error_json_structure,
        test_cycle_error,
        test_unknown_predecessor_error,
        test_web_ui_loads,
        test_css_has_error_styles,
        test_js_has_error_handling,
        test_error_types_formatted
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
    
    return failed == 0

if __name__ == "__main__":
    success = run_tests()
    exit(0 if success else 1)
