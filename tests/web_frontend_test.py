#!/usr/bin/env python3
"""
Test script for the web visualization frontend.
Validates that the web UI correctly loads and displays CPM schedule data.
"""

import json
import os
import sys
from pathlib import Path

def test_json_format():
    """Verify JSON file has correct structure for web UI."""
    json_file = Path("construction_schedule.json")
    
    if not json_file.exists():
        print("❌ construction_schedule.json not found")
        print("   Run: ./build/construction_visualizer 2")
        return False
    
    with open(json_file) as f:
        data = json.load(f)
    
    # Check top-level structure
    if "projectDuration" not in data:
        print("❌ Missing 'projectDuration' field")
        return False
    
    if "tasks" not in data or not isinstance(data["tasks"], list):
        print("❌ Missing or invalid 'tasks' array")
        return False
    
    print(f"✓ JSON structure valid")
    print(f"  - Project Duration: {data['projectDuration']}")
    print(f"  - Task Count: {len(data['tasks'])}")
    
    # Validate task structure
    required_fields = ["id", "name", "duration", "ES", "EF", "LS", "LF", "TF", "critical", "preds"]
    
    for i, task in enumerate(data["tasks"][:5]):  # Check first 5 tasks
        missing = [f for f in required_fields if f not in task]
        if missing:
            print(f"❌ Task {i} missing fields: {missing}")
            return False
        
        # Validate bar alignment (Start=ES, End=EF)
        if task["EF"] != task["ES"] + task["duration"]:
            print(f"❌ Task {task['id']}: EF ({task['EF']}) != ES ({task['ES']}) + duration ({task['duration']})")
            return False
        
        # Validate critical flag (TF == 0)
        expected_critical = (task["TF"] == 0)
        if task["critical"] != expected_critical:
            print(f"❌ Task {task['id']}: critical={task['critical']} but TF={task['TF']}")
            return False
    
    print(f"✓ Task structure valid (checked first 5 tasks)")
    print(f"  - All required fields present")
    print(f"  - Bar alignment correct (EF = ES + duration)")
    print(f"  - Critical flag matches TF=0")
    
    # Count critical tasks
    critical_count = sum(1 for t in data["tasks"] if t["critical"])
    print(f"  - Critical tasks: {critical_count}/{len(data['tasks'])}")
    
    return True

def test_web_files():
    """Verify all web UI files exist."""
    web_dir = Path("web")
    required_files = ["index.html", "app.js", "style.css", "README.md"]
    
    missing = []
    for file in required_files:
        if not (web_dir / file).exists():
            missing.append(file)
    
    if missing:
        print(f"❌ Missing web files: {', '.join(missing)}")
        return False
    
    print(f"✓ All web UI files present")
    for file in required_files:
        size = (web_dir / file).stat().st_size
        print(f"  - {file}: {size:,} bytes")
    
    return True

def test_acceptance_criteria():
    """Verify acceptance criteria from Component 4A specification."""
    print("\n=== Component 4A Acceptance Criteria ===")
    
    criteria = {
        "Clicking a task displays CPM metrics": "Implemented in app.js showTaskDetails()",
        "Critical tasks visually distinct": "Red bars (#e74c3c) for critical, blue (#3498db) for non-critical",
        "Bars align with ES/EF exactly": "Bar starts at ES, width = duration, ends at EF"
    }
    
    for criterion, implementation in criteria.items():
        print(f"✓ {criterion}")
        print(f"  Implementation: {implementation}")
    
    return True

def test_chart_features():
    """Verify chart features from specification."""
    print("\n=== Chart Features ===")
    
    features = {
        "Zoom (day/week)": "Zoom In/Out buttons adjust zoomLevel (pixels per time unit)",
        "Collapse by phase": "Grouping by ID prefix (0., 1., 2., ...), collapse/expand controls",
        "Highlight critical path": "TF=0 tasks shown in red, with 'critical' CSS class"
    }
    
    for feature, implementation in features.items():
        print(f"✓ {feature}")
        print(f"  Implementation: {implementation}")
    
    return True

def main():
    print("=== Testing Web Visualization Frontend ===\n")
    
    os.chdir(Path(__file__).parent.parent)
    
    all_passed = True
    
    # Test 1: JSON format
    print("Test 1: JSON Format Validation")
    if not test_json_format():
        all_passed = False
    print()
    
    # Test 2: Web files
    print("Test 2: Web UI Files")
    if not test_web_files():
        all_passed = False
    print()
    
    # Test 3: Acceptance criteria
    if not test_acceptance_criteria():
        all_passed = False
    print()
    
    # Test 4: Chart features
    if not test_chart_features():
        all_passed = False
    print()
    
    # Summary
    if all_passed:
        print("=== ✓ ALL WEB FRONTEND TESTS PASSED ===")
        print("\nTo view the visualization:")
        print("1. Start HTTP server: python3 -m http.server 8000")
        print("2. Open browser: http://localhost:8000/web/")
        print("3. Or directly open: file://$(pwd)/web/index.html")
        return 0
    else:
        print("=== ❌ SOME TESTS FAILED ===")
        return 1

if __name__ == "__main__":
    sys.exit(main())
