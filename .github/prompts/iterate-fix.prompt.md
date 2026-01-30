---
description: "Iteratively apply a user-provided C++ snippet/requirement, edit code, and validate via local agent check"
---

You are operating inside a CMake C++ repo with a local validation agent.

## Goal
Given the user's snippet/requirement, modify the C++ codebase to satisfy it.

## Hard requirements
- Follow instructions from `AGENTS.md`.
- Only edit the minimal set of files required.
- After edits, run/ask the user to run: `python3 tools/agent/main.py check`
- If the check fails, iteratively fix until it passes.

## Input (user will paste)
- Requirement/snippet:
  - {{PASTE_SNIPPET_HERE}}

## Process
0) List files to be modified and why.
   If more than 3 files are needed, stop and ask for confirmation.
1) Identify impacted files and explain planned edits.
2) Apply changes (provide full updated file contents).
3) Validate (agent check). If errors, iterate.
