# Construction Scheduler - Documentation Index

**Project Status:** ✅ **ALL 6 COMPONENTS COMPLETE**  
**Last Updated:** 2026-01-30

---

## Quick Navigation

### 🚀 Getting Started
- **[QUICKSTART.md](QUICKSTART.md)** - Get running in 5 minutes
- **[README.md](README.md)** - Project overview and features

### 📦 Component Documentation
- **[COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md)** - Components 1-5 (Core to Refresh)
- **[COMPONENT_6_SUMMARY.md](COMPONENT_6_SUMMARY.md)** - Component 6 (Parameterization)
- **[COMPONENT_6_BEFORE_AFTER.md](COMPONENT_6_BEFORE_AFTER.md)** - Impact analysis and comparisons

### 🎯 Project Status
- **[PROJECT_COMPLETE.md](PROJECT_COMPLETE.md)** - Complete implementation summary
- **[IMPLEMENTATION_COMPLETE.md](IMPLEMENTATION_COMPLETE.md)** - Initial checkpoint (Components 1-5)

### 🏗️ Architecture & Decisions
- **[.agent/architecture.md](.agent/architecture.md)** - System structure
- **[.agent/decisions.md](.agent/decisions.md)** - Design decisions log
- **[construction_scheduler/README.md](construction_scheduler/README.md)** - CPM engine details
- **[web/README.md](web/README.md)** - Web visualization guide

### 🔧 Development
- **[AGENTS.md](AGENTS.md)** - Agent rules for development

---

## Documentation by Topic

### CPM Engine
- **Core Data Model:** [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md#component-1-core-data-model)
- **CPM Computation:** [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md#component-2-cpm-engine)
- **Algorithm Details:** [construction_scheduler/README.md](construction_scheduler/README.md)

### Export & Visualization
- **Export Formats:** [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md#component-3-schedule-export)
- **Web Visualization:** [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md#component-4-visualization-frontend)
- **UI Guide:** [web/README.md](web/README.md)

### Configuration & Refresh
- **Refresh Mechanism:** [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md#component-5-refresh-mechanism)
- **Parameterization:** [COMPONENT_6_SUMMARY.md](COMPONENT_6_SUMMARY.md)
- **config.json Guide:** [COMPONENT_6_BEFORE_AFTER.md](COMPONENT_6_BEFORE_AFTER.md)

### Testing
- **Test Coverage:** [PROJECT_COMPLETE.md](PROJECT_COMPLETE.md#test-results)
- **Parameterization Tests:** [COMPONENT_6_SUMMARY.md](COMPONENT_6_SUMMARY.md#testing)
- **Validation Suite:** [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md#validation)

---

## Document Summaries

### README.md (3.0K)
**Purpose:** Project landing page  
**Audience:** New users, GitHub visitors  
**Content:**
- Feature overview (all 6 components)
- Quick start with config.json
- Output file descriptions
- Project structure

**When to read:** First exposure to the project

---

### QUICKSTART.md (9.0K)
**Purpose:** 5-minute setup and usage guide  
**Audience:** Developers wanting to get running quickly  
**Content:**
- Build instructions
- Configuration examples (config.json)
- Web UI usage guide
- Example workflows
- Test execution

**When to read:** Starting development or testing

---

### COMPONENT_IMPLEMENTATION_SUMMARY.md (14K)
**Purpose:** Detailed implementation documentation for Components 1-5  
**Audience:** Developers, maintainers, technical reviewers  
**Content:**
- Component 1: Core Data Model (ScheduleResult, sorting, isCritical)
- Component 2: CPM Engine (ES/EF/LS/LF/TF, cycle detection)
- Component 3: Schedule Export (CSV/JSON/Mermaid, atomic writes)
- Component 4: Web Visualization (Canvas Gantt, interactivity)
- Component 5: Refresh Mechanism (auto-refresh, polling)
- Architecture decisions
- Test coverage details

**When to read:** Understanding system architecture, modifying components 1-5

---

### COMPONENT_6_SUMMARY.md (12K)
**Purpose:** Detailed implementation documentation for Component 6  
**Audience:** Developers, maintainers, configuration users  
**Content:**
- Parameterization design
- JSON parsing implementation
- Configuration priority hierarchy
- Code changes (schedule_builder.h, visualizer.h, main_visualizer.cpp)
- Test suite (parameterization_test.py)
- Usage examples
- Integration with other components

**When to read:** Understanding configuration system, modifying Component 6

---

### COMPONENT_6_BEFORE_AFTER.md (7.5K)
**Purpose:** Impact analysis and justification for Component 6  
**Audience:** Stakeholders, project managers, developers  
**Content:**
- Before/after workflows
- Performance comparisons (45x faster iteration)
- Real-world scenario examples
- Code comparisons (hardcoded vs config-driven)
- Verification tests
- Time savings analysis

**When to read:** Understanding value of parameterization, justifying Component 6

---

### PROJECT_COMPLETE.md (8.5K)
**Purpose:** Complete project status and production readiness  
**Audience:** Project managers, QA, stakeholders  
**Content:**
- All 6 components status table
- Complete test results (C++ and Python)
- Code quality validation
- System capabilities overview
- File structure
- Usage workflow
- Production readiness checklist

**When to read:** Project status reviews, deployment planning

---

### IMPLEMENTATION_COMPLETE.md (4.1K)
**Purpose:** Initial checkpoint after Components 1-5  
**Audience:** Historical reference  
**Content:**
- Components 1-5 completion summary
- Initial test results
- Pre-Component 6 status

**When to read:** Historical reference, tracking project evolution

---

### .agent/decisions.md (9.7K)
**Purpose:** Design decisions log (agent memory)  
**Audience:** Developers, AI agents, technical leads  
**Content:**
- Chronological decision log
- Rationale for each component
- Trade-off analysis
- Implementation choices
- Component 6 decisions (config format, parsing, hierarchy)

**When to read:** Understanding "why" behind design choices

---

### .agent/architecture.md (1.8K)
**Purpose:** High-level system structure (agent memory)  
**Audience:** Developers, AI agents  
**Content:**
- Component relationships
- Data flow
- File organization

**When to read:** Understanding system architecture at a glance

---

### construction_scheduler/README.md
**Purpose:** CPM engine technical details  
**Audience:** C++ developers, algorithm implementers  
**Content:**
- Header-only design rationale
- CPM algorithm details
- Task structure
- Exporter design

**When to read:** Modifying CPM engine internals

---

### web/README.md
**Purpose:** Web visualization technical guide  
**Audience:** Frontend developers  
**Content:**
- Canvas rendering details
- UI layout structure
- Refresh mechanism
- Search/filter implementation

**When to read:** Modifying web visualization

---

## Reading Paths

### Path 1: New User (Get Running)
1. [README.md](README.md) - Overview
2. [QUICKSTART.md](QUICKSTART.md) - Setup and run
3. [web/README.md](web/README.md) - UI usage

**Time:** 15 minutes  
**Outcome:** System running, basic usage understood

---

### Path 2: Developer (Understand Implementation)
1. [QUICKSTART.md](QUICKSTART.md) - Setup
2. [COMPONENT_IMPLEMENTATION_SUMMARY.md](COMPONENT_IMPLEMENTATION_SUMMARY.md) - Components 1-5
3. [COMPONENT_6_SUMMARY.md](COMPONENT_6_SUMMARY.md) - Component 6
4. [.agent/decisions.md](.agent/decisions.md) - Design rationale
5. [construction_scheduler/README.md](construction_scheduler/README.md) - CPM details

**Time:** 1 hour  
**Outcome:** Full system understanding, ready to modify

---

### Path 3: Configuration User (Test Scenarios)
1. [QUICKSTART.md](QUICKSTART.md) - Setup
2. [COMPONENT_6_BEFORE_AFTER.md](COMPONENT_6_BEFORE_AFTER.md) - Config examples
3. [COMPONENT_6_SUMMARY.md](COMPONENT_6_SUMMARY.md#usage-examples) - Advanced usage

**Time:** 20 minutes  
**Outcome:** config.json mastery, rapid scenario testing

---

### Path 4: Project Manager (Status Review)
1. [PROJECT_COMPLETE.md](PROJECT_COMPLETE.md) - Complete status
2. [COMPONENT_6_BEFORE_AFTER.md](COMPONENT_6_BEFORE_AFTER.md) - Impact analysis
3. [.agent/decisions.md](.agent/decisions.md) - Decision rationale

**Time:** 30 minutes  
**Outcome:** Full project understanding, deployment readiness

---

## File Sizes & Last Modified

```
-rw-rw-r-- 1.8K  .agent/architecture.md
-rw-rw-r-- 9.7K  .agent/decisions.md
-rw-rw-r-- 1.3K  AGENTS.md
-rw-rw-r-- 12K   COMPONENT_6_SUMMARY.md
-rw-rw-r-- 7.5K  COMPONENT_6_BEFORE_AFTER.md
-rw-rw-r-- 14K   COMPONENT_IMPLEMENTATION_SUMMARY.md
-rw-rw-r-- 4.1K  IMPLEMENTATION_COMPLETE.md
-rw-rw-r-- 8.5K  PROJECT_COMPLETE.md
-rw-rw-r-- 9.0K  QUICKSTART.md
-rw-rw-r-- 3.0K  README.md
```

**Total Documentation:** ~70K (comprehensive coverage)

---

## Quick Reference Cards

### Build & Run
```bash
cmake -S . -B build && cmake --build build
./build/construction_visualizer
```

### Configure & Test
```bash
echo '{"numFloors": 5}' > config.json
./build/construction_visualizer
python3 tests/parameterization_test.py
```

### View Visualization
```bash
python3 -m http.server 8000 &
firefox http://localhost:8000/web/
```

### Validate
```bash
ctest --test-dir build
python3 tools/agent/main.py check
```

---

## Maintenance

### Adding New Documentation
1. Create markdown file in root directory
2. Add entry to this index (DOCS_INDEX.md)
3. Update [README.md](README.md) if user-facing
4. Update [.agent/decisions.md](.agent/decisions.md) if design-related

### Updating Existing Documentation
1. Modify relevant markdown file
2. Update "Last Updated" date in this index
3. Update file size in summary table
4. Consider whether related docs need updates

### Documentation Standards
- **Format:** Markdown with code blocks
- **Naming:** UPPERCASE for root-level project docs
- **Length:** Aim for <15K per file (split if longer)
- **Examples:** Always include runnable examples
- **Verification:** Test all commands before documenting

---

**Navigation:** Return to [README.md](README.md) | Start with [QUICKSTART.md](QUICKSTART.md)
