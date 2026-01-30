# Construction Scheduler Visualization System

## Overview

This visualization system implements a complete Gantt chart and CPM (Critical Path Method) analysis for construction scheduling. It adheres to the specifications for deterministic task ordering, validation, and export-first architecture.

## Components

### Core Types (`scheduler_types.h`)
- `Task`: Core task structure with CPM fields (ES/EF/LS/LF/TF)
  - `isCritical()`: Derived method returns true when TF == 0
- `ScheduleResult`: Complete schedule results with stable ordering
  - `projectDuration`: Total project duration
  - `tasks`: Vector of tasks in stable sorted (topological) order
  - `topoOrder`: Topological order as stable ordering key
  - `isValid`: Validation status
  - `errorMessage`: Error details if invalid
- `ScheduleParameters`: Configurable parameters (floors, durations)

### CPM Engine (`cpm_engine.h`)
- `CpmEngine`: Core CPM computation engine
- Topological sort with cycle detection
- Forward/backward pass for CPM calculations
- Total float computation and critical path identification

### Schedule Builder (`schedule_builder.h`)
- `ScheduleBuilder`: Parameterized schedule generator
- Generates construction phases (0-4) with per-level task IDs
- Configurable number of floors and durations
- Maintains deterministic task ordering

### Gantt Exporter (`gantt_exporter.h`)
- `GanttExporter`: Multi-format export system
- CSV export for data analysis
- Mermaid Gantt chart export for documentation
- Console-based text Gantt chart
- CPM table printing with ES/EF/LS/LF/TF/Critical indicators

### Visualizer (`visualizer.h`)
- `Visualizer`: High-level orchestration
- Parameter change support with re-rendering
- Validation-first approach (no export if invalid)
- Comprehensive output generation

## Design Goals Compliance

### Functional Goals ✓
- ✅ Display live Gantt chart of all tasks with per-level IDs
- ✅ Display CPM calculation output: ES/EF/LS/LF/TF, critical marking
- ✅ Support parameter changes (NUM_FLOORS, durations) and re-render

### Quality Goals ✓
- ✅ Deterministic task ordering (topological sort)
- ✅ Stable IDs (consistent ID generation scheme)
- ✅ No chart generation if schedule invalid (cycle/unknown predecessor)
- ✅ Minimal dependency footprint (header-only, STL only)
- ✅ Export-first approach (CSV, Mermaid, console)

## Usage

### Building
```bash
# Add to CMakeLists.txt and build
cmake --build build
./build/construction_visualizer [NUM_FLOORS]
```

### Example
```bash
# Visualize with 3 floors (default)
./build/construction_visualizer

# Visualize with 5 floors
./build/construction_visualizer 5
```

### Output Files
- `construction_schedule.csv`: Spreadsheet-compatible format
- `construction_schedule.mmd`: Mermaid Gantt chart (for GitHub, docs)

## Architecture

### Validation Flow
1. Build schedule with parameters
2. Compute CPM (validates: no cycles, no unknown predecessors)
3. If invalid → error message, no exports
4. If valid → generate all outputs

### Task ID Scheme
- Phase-based: `<phase>.<subphase>.<task>.L<level>`
- Examples:
  - `0.1.1`: Contract award
  - `3.1.1.L2`: Column reinforcement, Level 2
  - `4.2.M.L3`: Windows complete milestone, Level 3
  - `3.L2.M`: Level 2 complete gate

### Critical Path Detection
- Tasks with TF (Total Float) = 0 are marked critical
- Highlighted in all output formats (#/YES/crit)

## Parameter Modification

```cpp
ScheduleParameters params;
params.numFloors = 5;
params.floorDurations.colReinf = 3;  // Increase from 2 to 3
params.floorDurations.initCure = 5;  // Increase from 3 to 5

Visualizer viz(params);
viz.visualize();
```

## Error Handling

### Invalid Schedule Detection
- **Cycle Detection**: If tasks form a circular dependency
- **Unknown Predecessor**: If a task references non-existent predecessor
- **Result**: Error message, no chart generation

## Integration with Main Project

This system can be:
1. Used standalone via `main_visualizer.cpp`
2. Integrated into existing `src/main.cpp` by including headers
3. Called programmatically from other C++ code

## Future Extensions

- JSON export format
- Interactive HTML Gantt chart
- Real-time parameter adjustment UI
- Resource leveling visualization
- Earned value management (EVM) integration
