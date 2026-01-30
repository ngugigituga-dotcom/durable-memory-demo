# Component 9.1: Error Handling - Manual Verification Guide

## Prerequisites
```bash
# Build the project
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# Run automated tests first
cd build && ./error_export_test
cd .. && python3 tests/web_error_test.py
```

## Test Scenario 1: Cycle Detection

### Setup
The CPM engine's validation will detect cycles when computing the schedule. Since the visualizer uses the schedule builder to generate tasks programmatically, we'll use the C++ test to verify this functionality.

```bash
# Run the error export test
cd build
./error_export_test
```

**Expected Output:**
```
=== Testing Error Export Functionality ===

Test 1: Cycle Detection Exports Error JSON
  ✓ Cycle detected: Cycle detected in dependency graph
  ✓ Error JSON exported successfully
  ✓ Error file created
  ✓ Error JSON has correct structure
  ✓ Error type correctly identified as cycle_detected

Test 2: Unknown Predecessor Exports Error JSON
  ✓ Unknown predecessor detected: Task B has unknown predecessor: UNKNOWN
  ✓ Error JSON exported successfully
  ✓ Error type correctly identified as unknown_predecessor

Test 3: Valid Schedule Does Not Export Error JSON
  ✓ Schedule is valid
  ✓ exportErrorJSON correctly refused to export error for valid schedule
  ✓ No error file created for valid schedule

=== All Error Export Tests Passed ===
```

**Verification Points:**
- ✅ Test 1 creates `test_cycle_error.json`
- ✅ Error type is `cycle_detected`
- ✅ Offending tasks are extracted
- ✅ File is cleaned up after test

## Test Scenario 2: Web UI Error Display

### Setup
Create a mock error JSON file to test the web UI:

```bash
cd build

# Create error JSON
cat > schedule_error.json << 'EOF'
{
  "error": {
    "type": "cycle_detected",
    "message": "Cycle detected: Task A depends on Task C, which depends on Task B, which depends on Task A",
    "offending_tasks": ["0.1.1", "0.2.1", "0.3.1"]
  }
}
EOF

# Start web server
cd ..
python3 -m http.server 8000
```

### Verification
1. **Open Browser:**
   ```
   http://localhost:8000/web/
   ```

2. **Expected UI State:**
   - ❌ **No Gantt chart visible**
   - ❌ **No task list visible**
   - ✅ **Error banner displayed at top**
   - ✅ **Error icon: 🔄** (cycle indicator)
   - ✅ **Error header: "Schedule Validation Error"**
   - ✅ **Error type: "Cyclic Dependency Detected"**
   - ✅ **Error message: Full message from JSON**
   - ✅ **Affected tasks: 0.1.1, 0.2.1, 0.3.1**
   - ✅ **Footer: "Please fix the schedule configuration and regenerate."**

3. **Styling Verification:**
   - Red border around error banner
   - Slide-in animation on load
   - Monospace font for error message
   - Yellow background for affected tasks section
   - Clear visual hierarchy

4. **Take Screenshot:**
   Save as `docs/component9_1_error_display.png`

## Test Scenario 3: Unknown Predecessor Error

### Setup
```bash
cd build

# Create unknown predecessor error
cat > schedule_error.json << 'EOF'
{
  "error": {
    "type": "unknown_predecessor",
    "message": "Task 2.3.1 has unknown predecessor: MISSING_TASK_ID",
    "offending_tasks": ["2.3.1", "MISSING_TASK_ID"]
  }
}
EOF
```

### Verification
1. **Refresh Browser** (http://localhost:8000/web/)

2. **Expected Changes:**
   - ✅ **Error icon: ❓** (unknown indicator, not 🔄)
   - ✅ **Error type: "Unknown Predecessor"**
   - ✅ **Message mentions MISSING_TASK_ID**
   - ✅ **Affected tasks: 2.3.1, MISSING_TASK_ID**

## Test Scenario 4: Recovery to Valid Schedule

### Setup
```bash
cd build

# Remove error JSON
rm schedule_error.json

# Generate valid schedule
./construction_visualizer

# Verify files created
ls -lh construction_schedule.{csv,json,mmd}
```

**Expected Output:**
```
-rw-r--r-- 1 user user  5.2K construction_schedule.csv
-rw-r--r-- 1 user user   12K construction_schedule.json
-rw-r--r-- 1 user user  4.1K construction_schedule.mmd
```

### Verification
1. **Refresh Browser** (may need manual refresh or wait 1 second for auto-refresh)

2. **Expected UI State:**
   - ✅ **Error banner removed**
   - ✅ **Gantt chart displayed**
   - ✅ **Task list populated**
   - ✅ **Normal UI restored**
   - ✅ **All panels visible**

3. **Interaction Check:**
   - Click any task bar → Right panel shows details
   - Search for task → Filter works
   - Zoom in/out → Timeline adjusts
   - Toggle graph view → Mermaid graph renders

## Test Scenario 5: Auto-Refresh with Error State

### Setup
```bash
# In one terminal: Watch for file changes
cd build
watch -n 1 ls -lh schedule_error.json construction_schedule.json

# In another terminal: Create error, then fix
cd build
```

### Test Sequence
1. **Create Error:**
   ```bash
   cat > schedule_error.json << 'EOF'
   {
     "error": {
       "type": "validation_error",
       "message": "Generic validation failure for testing",
       "offending_tasks": []
     }
   }
   EOF
   ```

2. **Wait 1-2 seconds** (auto-refresh interval)
   - ✅ Browser shows error banner
   - ✅ Refresh status: "Error state detected"

3. **Fix Schedule:**
   ```bash
   rm schedule_error.json
   ./construction_visualizer
   ```

4. **Wait 1-2 seconds** (auto-refresh interval)
   - ✅ Browser clears error banner
   - ✅ Gantt chart appears
   - ✅ Refresh status: "Loaded successfully"

## Test Scenario 6: Error Type Icons

### Setup
Test each error type's icon:

```bash
cd build

# Test 1: Cycle (🔄)
cat > schedule_error.json << 'EOF'
{"error": {"type": "cycle_detected", "message": "Test", "offending_tasks": []}}
EOF
```
- Refresh browser → Verify 🔄 icon

```bash
# Test 2: Unknown (❓)
cat > schedule_error.json << 'EOF'
{"error": {"type": "unknown_predecessor", "message": "Test", "offending_tasks": []}}
EOF
```
- Refresh browser → Verify ❓ icon

```bash
# Test 3: Generic (⚠️)
cat > schedule_error.json << 'EOF'
{"error": {"type": "validation_error", "message": "Test", "offending_tasks": []}}
EOF
```
- Refresh browser → Verify ⚠️ icon

## Test Scenario 7: Edge Cases

### Empty Offending Tasks
```bash
cat > build/schedule_error.json << 'EOF'
{
  "error": {
    "type": "validation_error",
    "message": "Generic validation failure",
    "offending_tasks": []
  }
}
EOF
```

**Expected:**
- ✅ Error banner displays
- ✅ "Affected Tasks" section **not shown** (empty array)
- ✅ No JavaScript errors in console

### Long Error Message
```bash
cat > build/schedule_error.json << 'EOF'
{
  "error": {
    "type": "cycle_detected",
    "message": "Cycle detected in dependency graph: Task 0.1.1 (Contract award) depends on Task 0.2.1 (Approved IFC drawings), which depends on Task 0.3.1 (Site possession), which depends on Task 0.1.1 (Contract award), creating a circular dependency that prevents scheduling. This cycle must be resolved before the schedule can be computed.",
    "offending_tasks": ["0.1.1", "0.2.1", "0.3.1"]
  }
}
EOF
```

**Expected:**
- ✅ Message wraps within banner
- ✅ Monospace font makes it readable
- ✅ Scrollbar appears if needed
- ✅ Layout doesn't break

### Many Offending Tasks
```bash
cat > build/schedule_error.json << 'EOF'
{
  "error": {
    "type": "cycle_detected",
    "message": "Multiple cycles detected",
    "offending_tasks": ["0.1.1", "0.1.2", "0.2.1", "0.2.2", "0.3.1", "0.3.2", "1.1.1", "1.2.1", "2.1.1", "2.2.1"]
  }
}
EOF
```

**Expected:**
- ✅ All task IDs displayed
- ✅ Comma-separated list
- ✅ Wraps if needed
- ✅ Doesn't overflow banner

## Test Scenario 8: Console Output Verification

### Setup
```bash
cd build
```

### Create Error Schedule
Since we can't easily force the visualizer to create invalid schedules from config, we verify the console output from the C++ test:

```bash
./error_export_test 2>&1 | grep -A 3 "Cycle detected"
```

**Expected Output:**
```
✓ Cycle detected: Cycle detected in dependency graph
✓ Error JSON exported successfully
✓ Error file created
```

### Verify Visualizer Behavior
The visualizer should:
1. Print error to stderr
2. Export error JSON
3. Not create CSV/JSON/Mermaid files
4. Return exit code 1

## Verification Checklist

### C++ Backend
- [ ] `error_export_test` passes all 3 tests
- [ ] Error JSON has correct structure
- [ ] Error types are classified correctly
- [ ] Offending tasks are extracted
- [ ] Atomic write pattern used (temp + rename)
- [ ] Valid schedules don't export error JSON

### Web Frontend
- [ ] Error banner displays on error JSON load
- [ ] Correct icon for each error type (🔄/❓/⚠️)
- [ ] Error message displayed in monospace font
- [ ] Affected tasks listed (if non-empty)
- [ ] Gantt chart hidden when error shown
- [ ] Task list hidden when error shown
- [ ] Error banner removed on valid schedule load
- [ ] Normal UI restored after error cleared

### Styling
- [ ] Red border around error banner
- [ ] Slide-in animation on load
- [ ] Proper spacing and padding
- [ ] Message section has pink background
- [ ] Tasks section has yellow background
- [ ] Footer text is gray and italic

### Auto-Refresh Integration
- [ ] Error state detected within 1 second
- [ ] Valid schedule loaded within 1 second after fix
- [ ] Refresh status updates correctly
- [ ] No console errors during transitions

### Edge Cases
- [ ] Empty offending tasks handled
- [ ] Long error messages wrap correctly
- [ ] Many offending tasks display properly
- [ ] Invalid JSON fails gracefully
- [ ] Missing error file falls back to normal load

## Known Limitations
1. **Task ID extraction relies on single quotes:** Error messages must format task IDs as `'TaskID'` for extraction to work.
2. **Error type classification is heuristic:** Based on message content, not explicit error codes.
3. **No partial schedule display:** Even if some tasks are valid, none are shown during error state.

## Success Criteria
All manual tests pass with expected behavior:
- ✅ Error JSON created on validation failure
- ✅ Web UI displays error banner
- ✅ No Gantt chart rendered on error
- ✅ Recovery to valid schedule works
- ✅ Auto-refresh handles error transitions
- ✅ All error types display correctly
- ✅ Edge cases handled gracefully

## Screenshots
Recommended screenshots for documentation:
1. Error banner with cycle detected
2. Error banner with unknown predecessor
3. Normal UI restored after error cleared
4. Long error message wrapping
5. Empty offending tasks (no section shown)

Save to: `docs/component9_1_*.png`
