# Construction Project Scheduler

A C++ construction project scheduling system with CPM (Critical Path Method) analysis and Gantt chart visualization.

## Features

- ✅ Full CPM computation (ES/EF/LS/LF/TF, Critical Path)
- ✅ Parameterized construction schedule (configurable floors)
- ✅ Runtime configuration via config.json (no recompilation)
- ✅ Multi-format export (CSV, JSON, Mermaid Gantt)
- ✅ Interactive web visualization with auto-refresh
- ✅ Validation-first architecture (cycle detection, unknown predecessors)
- ✅ Deterministic task ordering with stable IDs
- ✅ Header-only visualization system (minimal dependencies)

## Quick Start

```bash
# Build the project
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build

# Option A: Use config.json (recommended)
cat > config.json << EOF
{
  "numFloors": 3,
  "durationOverrides": {
    "2.4.2": 10
  }
}
EOF
./build/construction_visualizer

# Option B: Command line argument (overrides config.json)
./build/construction_visualizer 5

# View interactive visualization
python3 -m http.server 8000 &
firefox http://localhost:8000/web/

# Run tests
cd build && ctest
python3 tests/parameterization_test.py
```

## Output Files

The visualizer generates:
- `construction_schedule.csv` - Spreadsheet-compatible CPM data
- `construction_schedule.json` - Web UI data (auto-refreshes)
- `construction_schedule.mmd` - Mermaid Gantt chart (GitHub/docs compatible)

## Project Structure

- **`src/`** - Main CPM scheduler implementation
- **`construction_scheduler/`** - Visualization system (NEW)
  - Header-only components for Gantt chart generation
  - See [construction_scheduler/README.md](construction_scheduler/README.md) for details
- **`tests/`** - Test suite (smoke + validation)
- **`docs/`** - Project memory and architecture documentation
- **`tools/agent/`** - Agent automation tools

## Documentation

- [IMPLEMENTATION_COMPLETE.md](IMPLEMENTATION_COMPLETE.md) - Implementation summary and quick reference
- [docs/project_state.md](docs/project_state.md) - Current project state
- [docs/architecture.md](docs/architecture.md) - System architecture
- [construction_scheduler/README.md](construction_scheduler/README.md) - Visualization system details

## Development

```bash
# Format code
clang-format -i **/*.cpp **/*.h

# Run full validation
python3 tools/agent/main.py check

# Run specific tests
./build/validation_test
./build/smoke_test
```

## Visualization Specification Compliance

All design goals from the specification have been met:

### Functional Goals ✅
- Display live Gantt chart with per-level task IDs
- Display CPM calculations with critical path marking
- Support parameter changes and re-rendering

### Quality Goals ✅
- Deterministic task ordering (topological sort)
- Stable task IDs
- No chart generation for invalid schedules
- Minimal dependency footprint (STL only)
- Export-first approach (multiple formats)

## License

This is a demonstration project for construction scheduling with durable project memory.
