from __future__ import annotations

from pathlib import Path
from typing import Any


def _is_source(p: Path, exts: list[str]) -> bool:
    return p.suffix.lower() in [e.lower() for e in exts]


def scan_repo(repo_root: Path, exclude_dirs: list[str], source_extensions: list[str]) -> dict[str, Any]:
    exclude_set = set(exclude_dirs)
    tree: list[str] = []
    key_files: list[str] = []

    files_scanned = 0
    source_files = 0
    header_files = 0

    for p in repo_root.rglob("*"):
        rel = p.relative_to(repo_root)
        if any(part in exclude_set for part in rel.parts):
            continue

        if p.is_dir():
            continue

        files_scanned += 1
        tree.append(str(rel))

        if rel.name in {"CMakeLists.txt", ".clang-format", ".clang-tidy", "AGENTS.md"}:
            key_files.append(str(rel))

        if _is_source(p, source_extensions):
            if p.suffix.lower() in {".h", ".hpp", ".hh", ".hxx"}:
                header_files += 1
            else:
                source_files += 1

    key_files = sorted(set(key_files))
    tree = sorted(tree)

    return {
        "tree": tree,
        "key_files": key_files,
        "counts": {
            "files_scanned": files_scanned,
            "source_files": source_files,
            "header_files": header_files,
        },
        "detected_targets": [],
    }
