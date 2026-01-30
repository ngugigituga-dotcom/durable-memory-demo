# Architecture Snapshot

## Repo overview
- Repo root: `/home/gituga/durable-memory-demo`
- Build dir: `build`
- compile_commands: `build/compile_commands.json` (symlink: `compile_commands.json`)

## Key files
- `.clang-format`
- `AGENTS.md`
- `CMakeLists.txt`

## Source structure
- `src/`: Main CPM scheduler implementation (standalone)
  - `main.cpp`: Full construction scheduler with CPM
  - `animation.h`, `renderer.h`: Headers
  
- `construction_scheduler/`: Visualization system (header-only)
  - `scheduler_types.h`: Core types (Task, CpmResult, ScheduleParameters)
  - `cpm_engine.h`: CPM computation engine
  - `schedule_builder.h`: Parameterized schedule generator
  - `gantt_exporter.h`: Multi-format exporter (CSV, Mermaid, console)
  - `visualizer.h`: High-level orchestration
  - `main_visualizer.cpp`: Standalone executable
  - `README.md`: System documentation

- `tests/`: Test suite
  - `smoke_test.cpp`: Basic validation

- `tools/agent/`: Agent automation
  - Python-based scanning, checking, diagnostics

- `docs/`: Project memory
  - `architecture.md`, `project_state.md`, `todo.md`

## Build targets
1. `hello`: Main CPM scheduler
2. `construction_visualizer`: Gantt chart visualization (NEW)
3. `smoke_test`: Test suite

## Counts
- Files scanned: 21
- Source files: 2 (main.cpp, main_visualizer.cpp)
- Header files: 7 (5 new in construction_scheduler/)

## Design principles
- Header-only architecture for visualization system
- Export-first approach (no assumptions about display)
- Validation before visualization (cycle detection, unknown predecessor checks)
- Deterministic task ordering (topological sort)
- Parameterized schedule generation (configurable floors, durations)

## Notes
- Maintained by tools/agent.

