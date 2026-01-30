# Agent Rules (Repo-wide)

## Non-negotiable rules

- Never invent APIs, fields, or classes.
- Never assume a method or member exists without checking the codebase.
- If unsure, ask or inspect before editing.
- All changes must compile.
- All modified files must be shown in full.
- Validation (`tools/agent/main.py check`) is mandatory after edits.


## Operating model

- Treat this repository as the source of truth.
- Before editing code, read:
  - `.agent/architecture.md`
  - `.agent/decisions.md`
  - `.agent/context.json`
  - the relevant `CMakeLists.txt` and sources under `src/`

## Edit discipline
- Prefer small, incremental changes.
- After changes, run:
  - `python3 tools/agent/main.py check`
- If errors occur:
  - fix the minimal set of files required
  - re-run the check
  - iterate until clean

## Memory updates 
- Update `.agent/architecture.md` if structure changes.
- Append to `.agent/decisions.md` for non-trivial decisions.
- Keep `.agent/context.json` valid JSON.

## Output style
- When asked to change files, return full update file for each touched file
- Clearly state when files are added/removed.

## Contraints
- Do not change node types.
- Do not add new global variables.
- Do not allocate per-frame memory.
- Keep update O(N) over nodes.
