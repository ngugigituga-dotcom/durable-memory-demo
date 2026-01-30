#!/usr/bin/env python3
from __future__ import annotations

import argparse
import sys
from pathlib import Path

from config import AgentConfig
from memory import AgentMemory
from repo_scan import scan_repo
from commands import (
    ensure_configured,
    run_build,
    run_ctest_if_present,
    run_clang_format_check,
    run_clang_tidy_on_changed_or_all,
)
from diagnostics import format_diagnostics_report


def cmd_scan(cfg: AgentConfig) -> int:
    mem = AgentMemory(cfg)
    scan = scan_repo(cfg.repo_root, cfg.exclude_dirs, cfg.source_extensions)
    mem.update_after_scan(scan)
    mem.write_architecture_snapshot(scan)
    print(f"[agent] Scan complete: {scan['counts']}")
    return 0


def cmd_check(cfg: AgentConfig) -> int:
    mem = AgentMemory(cfg)

    rc = ensure_configured(cfg)
    if rc != 0:
        return rc

    fmt = run_clang_format_check(cfg)
    bld = run_build(cfg)
    tst = run_ctest_if_present(cfg)
    tidy = run_clang_tidy_on_changed_or_all(cfg, changed_files=None)

    report = format_diagnostics_report(fmt, bld, tst, tidy)
    mem.write_last_report(report)

    print(report["text"])
    return 1 if report["has_errors"] else 0


def main() -> int:
    parser = argparse.ArgumentParser(
        prog="agent", description="C++ project overseer (CMake/clang tooling)."
    )
    parser.add_argument("command", choices=["scan", "check"], help="Action to run.")
    parser.add_argument("--repo", default=".", help="Repo root (default: current dir).")

    args = parser.parse_args()
    repo_root = Path(args.repo).resolve()

    cfg = AgentConfig.load(repo_root)
    if args.command == "scan":
        return cmd_scan(cfg)
    if args.command == "check":
        return cmd_check(cfg)

    print("[agent] Unknown command", file=sys.stderr)
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
