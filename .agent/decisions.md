# Decisions Log (ADR-lite)

- (Auto-filled by agent)

Format:
- Date: 2026-01-30
- Decision: Dragon motion uses velocity reflection with random angular deflection on bounce.
- Rationale: Avoids repetitive billiard-style paths.
- Impact: Requires maintaining local-space bounds for rig.

---

- Date: 2026-01-30
- Decision: Implement visualization system in separate `construction_scheduler/` folder using header-only architecture.
- Rationale: 
  - Modular design allows independent development and testing
  - Header-only reduces build complexity and dependencies
  - Export-first approach (CSV, Mermaid, console) provides flexibility
  - Validation-first prevents invalid chart generation (cycle detection, unknown predecessors)
  - Deterministic task ordering via topological sort ensures stable IDs
- Impact:
  - New build target: `construction_visualizer`
  - Parameterized schedule generation (NUM_FLOORS, durations)
  - Complete CPM analysis (ES/EF/LS/LF/TF, critical path marking)
  - Multi-format output supports different use cases (spreadsheets, documentation, debugging)
  - Can be integrated into main scheduler or used standalone
- Components:
  - `scheduler_types.h`: Core data structures
  - `cpm_engine.h`: CPM computation with validation
  - `schedule_builder.h`: Parameterized schedule generation
  - `gantt_exporter.h`: Multi-format export system
  - `visualizer.h`: High-level orchestration
  - `main_visualizer.cpp`: Standalone executable

---

- Date: 2026-01-30
- Decision: Implement Core Data Model with ScheduleResult containing sorted tasks vector
- Rationale:
  - Previous design only returned topoOrder (IDs), requiring lookup for task data
  - New design provides direct access to sorted Task objects
  - Derived isCritical() method eliminates repeated TF==0 checks
  - Deterministic ordering guaranteed by topological sort
- Impact:
  - `ScheduleResult` now contains `tasks` vector (sorted in topological order)
  - `Task.isCritical()` method added for clean critical path queries
  - All exporters simplified (iterate tasks directly, no more ID lookups)
  - Backward compatible via `CpmResult` alias
  - Acceptance criteria met:
    - Same input → identical output order and values across runs (verified by MD5 hash)
    - Tasks ordered by stable topological sort

---

- Date: 2026-01-30
- Decision: Formalize and test CPM Engine validation requirements
- Rationale:
  - CPM Engine is core component requiring explicit validation guarantees
  - Need to verify DAG validation, ES/EF/LS/LF computation correctness
  - Milestone/gate constraints are critical for schedule validity
- Impact:
  - Comprehensive test suite for CPM engine (`cpm_engine_test.cpp`)
  - Verified cycle detection and unknown predecessor rejection
  - Validated forward/backward pass computations with test cases
  - Confirmed all 15 milestone tasks have duration = 0
  - Verified gates correctly constrain successors:
    - Phase gates (e.g., 1.M gates 2.1.1)
    - Level gates (e.g., 3.L1.M gates 3.1.1.L2 and 4.1.1.L1)
    - All successors start at or after gate completion (ES >= gate.EF)
  - Task retrieval by ID method verified working
  - All acceptance criteria met and tested

---

- Date: 2026-01-30
- Decision: Implement Schedule Export Component with JSON support and atomic file operations
- Rationale:
  - UI consumers need JSON format for dynamic rendering
  - CSV provides human-readable format for spreadsheet analysis
  - Atomic writes (temp + rename) prevent partial file reads during concurrent access
  - Export should trigger automatically on parameter changes for consistency
  - Both formats must contain identical data for interoperability
- Impact:
  - Added `exportToJSON()` to `gantt_exporter.h` with proper JSON formatting:
    - projectDuration field (top-level integer)
    - tasks array with all CPM data (id, name, duration, ES/EF/LS/LF/TF, critical boolean, preds array)
    - Boolean values as true/false (not YES/NO like CSV)
    - Predecessors as JSON array (not semicolon-separated string)
  - Updated CSV export with lowercase headers (id,name,duration,ES,EF,LS,LF,TF,critical,preds)
  - Implemented atomic writes for both CSV and JSON using POSIX rename (write .tmp → rename atomically)
  - Updated `visualizer.h` to export JSON by default, trigger on parameter changes
  - Comprehensive test suite (`export_test.cpp`) validates:
    - CSV format correctness (headers, semicolon preds, human readability)
    - JSON structure (projectDuration, tasks array, boolean/array formatting)
    - Atomic write behavior (temp file cleanup, atomic replace)
    - CSV/JSON data consistency
    - Export triggering on parameter changes
  - All 5 tests pass (smoke, validation, core_model, cpm_engine, export)
  - Agent validation check passes (clang-format, build, tests all OK)

---

- Date: 2026-01-30
- Decision: Implement Web Visualization Frontend (Component 4A) for interactive Gantt chart display
- Rationale:
  - Interactive web UI provides better user experience than static exports
  - Canvas-based rendering allows precise control over bar positioning (ES/EF alignment)
  - Pure HTML/CSS/JS implementation (no external dependencies) simplifies deployment
  - Three-panel layout (task list, Gantt chart, CPM details) matches specification
  - Client-side rendering eliminates need for C++ web server integration
- Impact:
  - Created `web/` directory with complete visualization system:
    - `index.html`: Three-panel layout (task list, Gantt chart, CPM details)
    - `app.js`: ScheduleVisualizer class with Canvas rendering
    - `style.css`: Responsive styling with critical path color coding
    - `README.md`: Usage documentation and integration guide
  - Chart features implemented:
    - Zoom controls adjust timeline scale (pixels per time unit)
    - Phase grouping by ID prefix (0., 1., 2., ...) with collapse/expand
    - Critical path highlighting (red bars for TF=0, blue for non-critical)
    - Search and filter by phase or critical status
    - Interactive task selection displays CPM metrics
  - Acceptance criteria met:
    - ✅ Clicking task displays ES/EF/LS/LF/TF and predecessor list
    - ✅ Critical tasks visually distinct (red vs blue bars)
    - ✅ Bars align with ES/EF exactly (bar start=ES, width=duration, end=EF)
  - Validation test created: `tests/web_frontend_test.py`
  - Can be served via Python HTTP server or opened directly in browser
  - Automatically loads `construction_schedule.json` from parent directory
  - No backend changes required (consumes existing JSON export)

---

- Date: 2026-01-30
- Decision: Implement Refresh Mechanism (Component 5) with dual strategy approach
- Rationale:
  - Strategy A (file watcher) provides best UX with automatic updates
  - Strategy B (manual refresh) provides user control and fallback
  - HEAD request polling is efficient (checks Last-Modified without downloading)
  - Both strategies together cover all use cases
  - No C++ backend changes required (pure frontend solution)
- Impact:
  - Strategy A (File Watcher):
    - JavaScript polling every 1000ms
    - HEAD request to check Last-Modified header (efficient)
    - Automatic reload when file changes detected
    - Cache-busting query parameter prevents stale data
  - Strategy B (Manual Refresh):
    - "🔄 Refresh" button in header toolbar
    - One-click reload with toast notification
    - Works independently of auto-refresh state
  - UI enhancements:
    - Auto-refresh toggle checkbox (enabled by default)
    - Status indicator shows refresh state ("Auto-refresh active", "Updated just now")
    - Toast notifications for updates/errors (3-second auto-dismiss)
    - Visual feedback on all refresh operations
  - Acceptance criteria met:
    - ✅ Changing NUM_FLOORS and re-running scheduler updates chart
    - ✅ Within 1-2 seconds via Strategy A (automatic file watching)
    - ✅ One click via Strategy B (manual refresh button)
  - Test coverage: `tests/refresh_test.py` validates both strategies
  - Zero latency on manual refresh, ~1 second on auto-refresh (polling interval)

---

- Date: 2026-01-30
- Decision: Implement Parameterization Component (Component 6) with config.json for runtime configuration
- Rationale:
  - Avoid code recompilation for parameter changes (better workflow)
  - JSON format is human-readable and widely supported
  - Duration overrides enable "what-if" scenario analysis
  - Command line can still override config (flexible hierarchy)
  - Missing fields fall back to defaults (robust error handling)
  - Simple JSON parsing avoids external dependencies
- Impact:
  - Created `config.json` format:
    - `numFloors`: Integer (1-100), controls building height
    - `durationOverrides`: Object mapping task IDs to durations
  - Updated `ScheduleBuilder` class:
    - Added `setDurationOverrides()` method
    - Added `getDuration()` helper for override lookup
    - All task creation now checks overrides before using defaults
  - Updated `Visualizer` class:
    - Added `setDurationOverrides()` method
    - Passes overrides to builder
    - Shows override count in console output
  - Updated `main_visualizer.cpp`:
    - Loads `config.json` at startup (simple JSON parser)
    - Extracts `numFloors` and `durationOverrides`
    - Command line argument overrides config file
    - Falls back to hardcoded defaults if config missing
  - Config hierarchy (highest to lowest priority):
    1. Command line arguments
    2. config.json values
    3. Hardcoded defaults
  - Acceptance criteria met:
    - ✅ Changing config regenerates schedule deterministically
    - ✅ Missing fields fall back to defaults
    - ✅ Duration overrides apply to any task ID
    - ✅ No code changes required for parameter tweaks
  - Test coverage: `tests/parameterization_test.py` validates all scenarios
  - Enables iterative schedule optimization without recompilation
