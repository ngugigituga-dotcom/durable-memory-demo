# Architecture

## Overview
This repo demonstrates a simple pattern:
- Code lives in the repo
- Project memory lives in `/docs`
- An agent (or human) keeps `/docs` updated as changes happen

## Structure

### Core Components

- **`src/`**: Main CPM scheduler implementation
  - `main.cpp`: Standalone construction scheduler with full CPM
  - `animation.h`: Animation system (header)
  - `renderer.h`: Rendering system (header)

- **`construction_scheduler/`**: Visualization system (NEW)
  - Component-based architecture for Gantt chart generation
  - CPM analysis with ES/EF/LS/LF/TF calculations
  - Multiple export formats (CSV, Mermaid, console)
  - Parameterized schedule builder
  - See `construction_scheduler/README.md` for details

- **`docs/`**: Project memory
  - `architecture.md`: System architecture (this file)
  - `project_state.md`: Current project state
  - `todo.md`: Task tracking

- **`tests/`**: Test suite
  - `smoke_test.cpp`: Basic validation tests

- **`tools/agent/`**: Agent automation tools
  - Python-based tools for repo scanning, checking, diagnostics

## Build Targets

1. **`hello`**: Main CPM scheduler (from `src/main.cpp`)
2. **`construction_visualizer`**: Gantt chart visualization tool (NEW)
3. **`smoke_test`**: Test suite

## Design Principles

- Header-only where possible (visualization system)
- Minimal dependencies (STL only for viz system)
- Export-first approach (no assumptions about display medium)
- Validation before visualization (no charts if schedule invalid)

