# Project State

## Purpose
A construction project scheduling system with CPM analysis and visualization capabilities.

## Current Status
- ✅ Core CPM scheduler implemented (`src/main.cpp`)
- ✅ Visualization system implemented (`construction_scheduler/`)
- ✅ Build system configured (CMake with multiple targets)
- ✅ Test infrastructure in place (smoke + validation tests)
- ✅ All validation tests passing
- ✅ **IMPLEMENTATION COMPLETE**: Construction scheduler visualization system fully operational

## Components

### Main Scheduler (`src/main.cpp`)
- Full CPM implementation with topological sort
- Parameterized construction schedule (configurable floors)
- Phase-based task organization (Phases 0-4)
- Console output with CPM table

### Visualization System (`construction_scheduler/`) ✅ COMPLETE
- **NEW**: Modular, header-only visualization components
- Gantt chart generation (CSV, Mermaid, console)
- CPM analysis display (ES/EF/LS/LF/TF)
- Parameter change support with re-rendering
- Validation-first: no charts if schedule invalid (cycle detection, unknown predecessors)
- Deterministic task ordering and stable IDs
- **Tested**: Cycle detection, unknown predecessor detection, valid schedule processing

## Decisions
- Language: C++20 (for performance and type safety)
- Durable memory lives in `/docs/`
- Build system: CMake with compile_commands.json export
- Testing: CTest integration
- Visualization: Export-first approach (multiple formats)
- Architecture: Header-only for visualization (minimal dependencies)

## How to Build
```bash
cmake --build build
./build/hello                           # Main scheduler
./build/construction_visualizer [N]     # Visualizer (N = floors)
```

## How to Build
```bash
# Configure and build
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# Run programs
./build/hello                           # Main scheduler (3 floors default)
./build/construction_visualizer [N]     # Visualizer (N = floors)
./build/validation_test                 # Validation tests

# Run all tests
cd build && ctest
```

## Output Files
When running `construction_visualizer`, it generates:
- `construction_schedule.csv`: Spreadsheet-compatible CPM data
- `construction_schedule.mmd`: Mermaid Gantt chart (viewable on GitHub/docs)

## Next Steps
1. ✅ Build and test visualization system - COMPLETE
2. ✅ Validate outputs (CSV, Mermaid, console) - COMPLETE
3. ✅ Test parameter changes - COMPLETE
4. ⏭️ Optional: Integration with main scheduler
5. ⏭️ Optional: Additional export formats (JSON, HTML)
- Every meaningful change should update `/docs/project_state.md` and/or `/docs/todo.md`
- Run `python3 tools/agent/main.py check` after code changes


