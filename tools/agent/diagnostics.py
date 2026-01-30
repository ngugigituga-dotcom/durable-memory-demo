from __future__ import annotations

import re
from typing import Any


_DIAG_RE = re.compile(r"^(?P<file>[^:\n]+):(?P<line>\d+):(?P<col>\d+):\s(?P<sev>\w+):\s(?P<msg>.+)$")


def _extract_diags(text: str) -> list[dict[str, Any]]:
    diags: list[dict[str, Any]] = []
    for line in text.splitlines():
        m = _DIAG_RE.match(line.strip())
        if not m:
            continue
        diags.append(
            {
                "file": m.group("file"),
                "line": int(m.group("line")),
                "col": int(m.group("col")),
                "severity": m.group("sev"),
                "message": m.group("msg"),
            }
        )
    return diags


def format_diagnostics_report(fmt_res, build_res, test_res, tidy_res) -> dict[str, Any]:
    phases = [fmt_res, build_res, test_res, tidy_res]
    has_errors = any(p.returncode != 0 for p in phases)

    build_diags = _extract_diags(build_res.stderr + "\n" + build_res.stdout)
    tidy_diags = _extract_diags(tidy_res.stdout + "\n" + tidy_res.stderr)

    text_lines: list[str] = []
    text_lines.append("=== Agent Report ===\n\n")
    for p in phases:
        text_lines.append(f"[{p.name}] rc={p.returncode} cmd={' '.join(p.command)}\n")
        if p.stdout.strip():
            text_lines.append(p.stdout.strip() + "\n")
        if p.stderr.strip():
            text_lines.append(p.stderr.strip() + "\n")
        text_lines.append("\n")

    text_lines.append("=== Summary ===\n")
    text_lines.append(f"- clang-format: {'FAIL' if fmt_res.returncode else 'OK'}\n")
    text_lines.append(f"- build: {'FAIL' if build_res.returncode else 'OK'}\n")
    text_lines.append(f"- tests: {'FAIL' if test_res.returncode else 'OK/SKIP'}\n")
    text_lines.append(f"- clang-tidy: {'FAIL' if tidy_res.returncode else 'OK/SKIP'}\n")
    text_lines.append(f"- diagnostics: build={len(build_diags)} tidy={len(tidy_diags)}\n")

    return {
        "has_errors": bool(has_errors),
        "phases": [
            {"name": p.name, "returncode": p.returncode, "stdout": p.stdout, "stderr": p.stderr, "command": p.command}
            for p in phases
        ],
        "diagnostics": {
            "build": build_diags,
            "clang_tidy": tidy_diags,
        },
        "text": "".join(text_lines),
    }
