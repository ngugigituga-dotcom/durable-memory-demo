# Component 7.1 - Visual Verification Guide

## Quick Test Procedure

### Step 1: Start the System

```bash
# Build if needed
cmake --build build

# Generate schedule
./build/construction_visualizer

# Start web server
python3 -m http.server 8000 &

# Open browser
firefox http://localhost:8000/web/
```

### Step 2: Verify Task Inspector Panel

#### A. Select a Critical Task

1. Click "Show Critical Path Only" button
2. Select any red task (TF=0) from the left panel or Gantt chart
3. **Verify right panel shows:**

```
✅ Task Details Section:
   - ID: [e.g., "2.4.2"]
   - Name: [e.g., "Concrete curing period"]
   - Duration: [e.g., "12 time units"]

✅ CPM Metrics Section:
   - Early Start (ES): [number]
   - Early Finish (EF): [number]
   - Late Start (LS): [number]
   - Late Finish (LF): [number]
   - Total Float (TF): 0
   - Critical: YES (TF = 0, Critical Path) [in RED]

✅ Dependencies Section:
   - Predecessors:
     • [clickable links, blue color]
   - Successors:
     • [clickable links, blue color on light blue background]
```

#### B. Select a Non-Critical Task

1. Click "Show All Tasks" button
2. Select any blue task (TF>0) from the Gantt chart
3. **Verify right panel shows:**

```
✅ Critical field:
   - Critical: NO (TF > 0) [in NORMAL color, NOT red]
   - TF value is greater than 0
```

#### C. Test Navigation

1. Select any task with predecessors
2. Click a predecessor link in the right panel
3. **Verify:**
   - Right panel updates to show the predecessor task
   - Left panel scrolls to show the predecessor
   - Gantt chart highlights the predecessor bar
   - All fields update correctly

4. In the new task, click a successor link
5. **Verify:**
   - Navigates back (or to another task)
   - All panels update correctly

### Step 3: Verify Critical Consistency

**Test TF=0 Derivation:**

1. Select multiple tasks with TF=0
2. For each: **Verify**
   - Gantt bar is RED
   - Critical field says "YES (TF = 0, Critical Path)" in RED
   - All have TF: 0

3. Select multiple tasks with TF>0
4. For each: **Verify**
   - Gantt bar is BLUE
   - Critical field says "NO (TF > 0)" in NORMAL color
   - All have TF > 0

### Step 4: Verify Successors Derivation

**Manual Check:**

1. Select task "0.1.1" (Contract award)
2. Note its successors in right panel
3. For each successor:
   - Click the successor link
   - Check the predecessor list
   - **Verify:** "0.1.1" appears in predecessor list
4. This confirms successors are correctly derived

**Example:**
```
Task "0.1.1" successors: ["0.2.1", "0.2.2", "0.2.3"]

Click "0.2.1" → predecessors should include "0.1.1" ✅
Click "0.2.2" → predecessors should include "0.1.1" ✅
Click "0.2.3" → predecessors should include "0.1.1" ✅
```

---

## Expected Visual Layout

```
┌────────────────────────────────────────────────────────────────┐
│  Construction Schedule Visualizer                              │
├─────────────┬──────────────────────────────┬───────────────────┤
│ Task List   │  Gantt Chart                 │  Task Details     │
│             │                              │                   │
│ [Search]    │  ┌─────────────────────────┐ │ 2.4.2             │
│ [Phase]     │  │                         │ │                   │
│ [x] Critical│  │  Timeline with bars     │ │ Name: Concrete... │
│             │  │  🔴 Red = TF=0          │ │ Duration: 12      │
│ Phase 0     │  │  🔵 Blue = TF>0         │ │                   │
│ • 0.1.1     │  │                         │ │ CPM Metrics       │
│ • 0.2.1     │  │  [Selected bar has      │ │ ES: 9             │
│ ...         │  │   black outline]        │ │ EF: 21            │
│             │  │                         │ │ LS: 9             │
│ Phase 2     │  └─────────────────────────┘ │ LF: 21            │
│ • 2.4.1     │                              │ TF: 0             │
│ • 2.4.2 ◄───┼──────────────────────────────┤ Critical: YES     │
│ • 2.4.3     │                              │  (TF=0, Critical) │
│ ...         │                              │                   │
│             │                              │ Dependencies      │
│             │                              │ Predecessors:     │
│             │                              │  • 2.4.1 (link)   │
│             │                              │ Successors:       │
│             │                              │  • 2.4.3 (link)   │
│             │                              │  • 3.1.1 (link)   │
└─────────────┴──────────────────────────────┴───────────────────┘
```

---

## Acceptance Criteria Checklist

### ✅ Criterion 1: Selecting a task shows correct metrics

- [ ] Click task in left panel → right panel updates
- [ ] Click bar in Gantt → right panel updates
- [ ] All fields present: ID, Name, Duration, ES, EF, LS, LF, TF, Critical, Predecessors, Successors
- [ ] Values match the selected task
- [ ] No errors in console

### ✅ Criterion 2: Critical is derived from TF=0 consistently

- [ ] Tasks with TF=0 show "YES (TF = 0, Critical Path)" in red
- [ ] Tasks with TF>0 show "NO (TF > 0)" in normal color
- [ ] Critical status matches Gantt bar color (red vs blue)
- [ ] Critical field updates when different task selected
- [ ] TF value always displayed

---

## Common Issues & Troubleshooting

### Issue: Right panel shows "Click a task to see details"

**Cause:** No task selected  
**Solution:** Click any task in left panel or Gantt chart

### Issue: Successors list is empty for all tasks

**Cause:** getSuccessors() not finding predecessors  
**Solution:** Check browser console for errors, verify JSON loaded

### Issue: Predecessor/successor links don't work

**Cause:** Event handlers not attached  
**Solution:** Check browser console, verify JavaScript loaded

### Issue: Critical shows "NO" but bar is red (or vice versa)

**Cause:** Inconsistent TF derivation  
**Solution:** Bug - should not happen with current implementation (TF=0 checked explicitly)

---

## Performance Notes

- **Successors derivation:** O(N) per task selection (N = number of tasks)
- **For typical schedule (50-70 tasks):** Instant (<1ms)
- **For large schedules (500+ tasks):** May notice slight delay
- **Optimization:** Cache successor relationships if needed

---

## Browser Console Verification

Open browser console (F12) and run:

```javascript
// Check if visualizer loaded
console.log(typeof ScheduleVisualizer);  // Should be "function"

// Check if schedule loaded
console.log(window.visualizer?.schedule?.tasks?.length);  // Should be number

// Test getSuccessors function
const task = window.visualizer?.schedule?.tasks[0];
if (task) {
    console.log("Testing successors for:", task.id);
    console.log("Successors:", window.visualizer?.getSuccessors(task.id));
}

// Verify critical derivation
const criticalTasks = window.visualizer?.schedule?.tasks.filter(t => t.TF === 0);
console.log("Critical tasks (TF=0):", criticalTasks?.length);
```

Expected output:
```
"function"
68 (or other number depending on floors)
"Testing successors for:" "0.1.1"
"Successors:" ["0.2.1", "0.2.2", "0.2.3"]
"Critical tasks (TF=0):" 35 (or other number)
```

---

## Final Verification

All requirements met when:

1. ✅ All fields displayed (ID, Name, Duration, ES/EF/LS/LF/TF, Critical, Preds, Succs)
2. ✅ Critical consistently shows YES for TF=0, NO for TF>0
3. ✅ Successors list populated and clickable
4. ✅ Predecessor links work (navigate to task)
5. ✅ Successor links work (navigate to task)
6. ✅ Selection synchronized across all panels
7. ✅ No JavaScript errors in console
8. ✅ Styling looks good (colors, spacing, readability)

**Status:** Component 7.1 Implementation COMPLETE ✅
