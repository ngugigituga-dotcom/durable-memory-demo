# Construction Schedule Web Visualizer

Interactive web-based Gantt chart visualization for CPM construction schedules.

## Features

### Layout
- **Left Panel:** Task list with search and filters
- **Center Panel:** Interactive Gantt chart with zoom controls
- **Right Panel:** CPM metrics and details for selected task

### Refresh Mechanism (Component 5)
- ✅ **Auto-Refresh (Strategy A):** File watcher polls every 1 second, auto-reloads on changes
- ✅ **Manual Refresh (Strategy B):** Click "🔄 Refresh" button to reload immediately
- ✅ **Toggle Control:** Enable/disable auto-refresh with checkbox
- ✅ **Status Indicator:** Shows refresh state and last update time
- ✅ **Toast Notifications:** Visual feedback on updates and errors

### Chart Features
- ✅ **Task Bars:** Start at ES, end at EF (aligned exactly)
- ✅ **Critical Path:** Red bars for critical tasks (TF=0)
- ✅ **Non-Critical:** Blue bars for non-critical tasks
- ✅ **Zoom:** In/Out controls to adjust timeline scale
- ✅ **Phase Grouping:** Collapse/expand by task ID prefix (0., 1., 2., ...)
- ✅ **Filters:**
  - Search by task ID or name
  - Filter by phase
  - Show critical path only
- ✅ **Interactive Selection:** Click any task bar to see CPM details

### Task Details Panel
When you click a task, the right panel displays:
- Task ID and name
- Duration
- **CPM Metrics:**
  - Early Start (ES)
  - Early Finish (EF)
  - Late Start (LS)
  - Late Finish (LF)
  - Total Float (TF)
  - Critical path status
- **Predecessors:** List of predecessor task IDs

## Usage

### Option 1: Open Directly in Browser
```bash
# From project root, open the HTML file
xdg-open web/index.html
# or
firefox web/index.html
# or
google-chrome web/index.html
```

The visualizer will automatically try to load `construction_schedule.json` from the parent directory.

### Option 2: Serve with Python HTTP Server
```bash
# From project root
python3 -m http.server 8000

# Then open in browser:
# http://localhost:8000/web/
```

### Option 3: Load Custom JSON
1. Open `web/index.html` in your browser
2. Click "Load JSON" button in the header
3. Select your `schedule.json` file

## JSON Format

The visualizer expects JSON in this format (matches the C++ exporter output):

```json
{
  "projectDuration": 74,
  "tasks": [
    {
      "id": "0.1.1",
      "name": "Contract award",
      "duration": 2,
      "ES": 0,
      "EF": 2,
      "LS": 0,
      "LF": 2,
      "TF": 0,
      "critical": true,
      "preds": []
    },
    {
      "id": "0.2.3",
      "name": "Construction program approval",
      "duration": 2,
      "ES": 2,
      "EF": 4,
      "LS": 2,
      "LF": 4,
      "TF": 0,
      "critical": true,
      "preds": ["0.1.1"]
    }
  ]
}
```

## Controls

### Header Toolbar
- **🔄 Refresh:** Manual reload of schedule data (one-click)
- **Auto-refresh Checkbox:** Enable/disable automatic file watching (default: on)
- **Status Indicator:** Shows refresh state ("Auto-refresh active", "Updated just now")
- **Zoom In/Out:** Adjust timeline scale (pixels per time unit)
- **Collapse/Expand Phases:** Hide/show tasks by phase
- **Show Critical Path Only:** Filter to display only critical tasks
- **Show All Tasks:** Remove critical path filter
- **Load JSON:** Import custom schedule file

### Left Panel Filters
- **Search:** Filter tasks by ID or name (real-time)
- **Phase Dropdown:** Show tasks from specific phase only
- **Critical Only Checkbox:** Quick toggle for critical path view

### Gantt Chart Interactions
- **Click Task Bar:** Select task and display CPM details
- **Hover Task Bar:** Pointer cursor indicates clickable area
- **Scroll:** Pan vertically (tasks) and horizontally (timeline)

## Visual Conventions

| Color | Meaning |
|-------|---------|
| 🔴 Red bars | Critical path tasks (TF = 0) |
| 🔵 Blue bars | Non-critical tasks (TF > 0) |
| ⬛ Black outline | Currently selected task |
| Red left border (task list) | Critical tasks |
| Blue highlight (task list) | Selected task |

## Acceptance Criteria Status

✅ **Clicking a task displays CPM metrics**
- Right panel shows ES, EF, LS, LF, TF, and predecessor list

✅ **Critical tasks visually distinct**
- Critical tasks shown in red (#e74c3c)
- Non-critical tasks shown in blue (#3498db)
- Red left border in task list

✅ **Bars align with ES/EF exactly**
- Bar starts at `ES` position on timeline
- Bar ends at `EF` position on timeline
- Bar width represents `duration` (EF - ES)
- Timeline markers show exact time units

## Browser Compatibility

Tested on:
- Chrome/Chromium 90+
- Firefox 88+
- Safari 14+
- Edge 90+

Uses modern browser APIs:
- Canvas 2D rendering
- ES6+ JavaScript (classes, arrow functions, async/await)
- Fetch API for JSON loading
- FileReader API for file uploads

## Architecture

```
web/
├── index.html    - Main page structure (3-panel layout)
├── style.css     - Responsive styling and visual design
├── app.js        - Visualization logic (ScheduleVisualizer class)
└── README.md     - This file
```

### ScheduleVisualizer Class
- **Data Management:** Load JSON from file or URL
- **Filtering:** Search, phase, and critical path filters
- **Rendering:** Canvas-based Gantt chart with zoom/pan
- **Interaction:** Click handling and detail panel updates
- **State Management:** Selected task, collapsed phases, zoom level

## Customization

### Adjust Colors
Edit `style.css`:
```css
.gantt-bar.critical {
    background: #e74c3c;  /* Critical task color */
}

.gantt-bar.non-critical {
    background: #3498db;  /* Non-critical task color */
}
```

### Adjust Zoom Behavior
Edit `app.js`:
```javascript
// Change zoom multiplier (default: 1.5x)
this.zoomLevel *= 1.5;  // Zoom in
this.zoomLevel /= 1.5;  // Zoom out

// Change initial zoom level (default: 1.0 pixels per time unit)
this.zoomLevel = 2.0;  // Start zoomed in
```

### Adjust Timeline Grid
Edit `app.js` in `drawTimelineHeader()`:
```javascript
// Change grid step based on zoom
const step = this.zoomLevel < 5 ? 10 : (this.zoomLevel < 15 ? 5 : 1);
```

## Integration with C++ Backend

The web visualizer consumes the JSON output from the C++ exporter:

```bash
# Generate schedule and start web server
./build/construction_visualizer 3
python3 -m http.server 8000

# Open http://localhost:8000/web/
# Visualizer auto-loads construction_schedule.json
```

## Future Enhancements

- [ ] Export current view as PNG/SVG
- [ ] Timeline minimap for large schedules
- [ ] Drag-to-pan instead of scrollbars
- [ ] Keyboard shortcuts (arrow keys for selection)
- [ ] Print-friendly layout
- [ ] Dependency lines showing predecessor relationships
- [ ] Resource allocation view
- [ ] Schedule comparison mode (baseline vs actual)
- [ ] Mobile-responsive design

## License

Part of the Construction Scheduler CPM Analysis Tool.
