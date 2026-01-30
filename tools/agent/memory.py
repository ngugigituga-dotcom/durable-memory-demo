from __future__ import annotations

import json
from datetime import datetime, timezone
from pathlib import Path
from typing import Any


class AgentMemory:
    def __init__(self, cfg) -> None:
        self.cfg = cfg
        self.agent_dir = cfg.repo_root / ".agent"
        self.agent_dir.mkdir(parents=True, exist_ok=True)
        (self.agent_dir / "bugs").mkdir(parents=True, exist_ok=True)

    def _context_path(self) -> Path:
        return self.agent_dir / "context.json"

    def read_context(self) -> dict[str, Any]:
        p = self._context_path()
        return json.loads(p.read_text(encoding="utf-8"))

    def write_context(self, ctx: dict[str, Any]) -> None:
        p = self._context_path()
        p.write_text(json.dumps(ctx, indent=2, sort_keys=True) + "\n", encoding="utf-8")

    def update_after_scan(self, scan: dict[str, Any]) -> None:
        ctx = self.read_context()
        ctx["repo_root"] = str(self.cfg.repo_root)
        ctx["last_scan_utc"] = datetime.now(timezone.utc).isoformat()
        ctx["repo_tree"] = scan["tree"]
        ctx["key_files"] = scan["key_files"]
        ctx["detected_targets"] = scan.get("detected_targets", [])
        self.write_context(ctx)

    def write_architecture_snapshot(self, scan: dict[str, Any]) -> None:
        arch = self.agent_dir / "architecture.md"
        lines: list[str] = []
        lines.append("# Architecture Snapshot\n\n")
        lines.append("## Repo overview\n")
        lines.append(f"- Repo root: `{self.cfg.repo_root}`\n")
        lines.append(f"- Build dir: `{self.cfg.build_dir}`\n")
        lines.append(f"- compile_commands: `{self.cfg.compile_commands_path}` (symlink: `{self.cfg.compile_commands_symlink}`)\n")
        lines.append("\n## Key files\n")
        for f in scan["key_files"]:
            lines.append(f"- `{f}`\n")
        lines.append("\n## Counts\n")
        c = scan["counts"]
        lines.append(f"- Files scanned: {c['files_scanned']}\n")
        lines.append(f"- Source files: {c['source_files']}\n")
        lines.append(f"- Header files: {c['header_files']}\n")
        lines.append("\n## Notes\n- Maintained by tools/agent.\n")
        arch.write_text("".join(lines), encoding="utf-8")

    def write_last_report(self, report: dict[str, Any]) -> None:
        out = self.agent_dir / "last_report.json"
        out.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
