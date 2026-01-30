from __future__ import annotations

import os
import shutil
import subprocess
from dataclasses import dataclass
from pathlib import Path
from typing import Optional


@dataclass
class CmdResult:
    name: str
    returncode: int
    stdout: str
    stderr: str
    command: list[str]


def _run(name: str, cmd: list[str], cwd: Path) -> CmdResult:
    p = subprocess.run(
        cmd,
        cwd=str(cwd),
        text=True,
        capture_output=True,
        env=os.environ.copy(),
    )
    return CmdResult(name=name, returncode=p.returncode, stdout=p.stdout, stderr=p.stderr, command=cmd)


def ensure_configured(cfg) -> int:
    build_dir = cfg.repo_root / cfg.build_dir
    build_dir.mkdir(parents=True, exist_ok=True)

    cc = cfg.repo_root / cfg.compile_commands_symlink
    cc_build = cfg.repo_root / cfg.compile_commands_path

    if not cc_build.exists():
        cmake = shutil.which("cmake")
        if not cmake:
            print("[agent] cmake not found in PATH.")
            return 2
        cmd = [cmake, "-S", str(cfg.repo_root), "-B", str(build_dir)] + cfg.cmake_configure_args
        res = _run("cmake_configure", cmd, cwd=cfg.repo_root)
        if res.returncode != 0:
            print("[agent] CMake configure failed:\n" + res.stderr)
            return res.returncode

    if cc.exists():
        return 0

    try:
        cc.symlink_to(Path(cfg.compile_commands_path))
    except Exception as e:
        print(f"[agent] Failed to symlink compile_commands.json: {e}")
        return 2

    return 0


def run_clang_format_check(cfg) -> CmdResult:
    clang_format = shutil.which("clang-format")
    if not clang_format:
        return CmdResult("clang_format_check", 0, "", "clang-format not found; skipping.\n", ["clang-format"])

    changed: list[str] = []
    exts = set([e.lower() for e in cfg.source_extensions])
    exclude_set = set(cfg.exclude_dirs)

    for p in cfg.repo_root.rglob("*"):
        if not p.is_file():
            continue
        rel = p.relative_to(cfg.repo_root)
        if any(part in exclude_set for part in rel.parts):
            continue
        if p.suffix.lower() not in exts:
            continue

        original = p.read_text(encoding="utf-8", errors="ignore")
        res = subprocess.run([clang_format, str(p)], text=True, capture_output=True)
        if res.returncode != 0:
            changed.append(str(rel) + " (clang-format error)")
            continue
        if res.stdout != original:
            changed.append(str(rel))

    if changed:
        msg = "clang-format differences found in:\n" + "\n".join(f"- {c}" for c in changed) + "\n"
        return CmdResult("clang_format_check", 1, msg, "", ["clang-format", "<check>"])

    return CmdResult("clang_format_check", 0, "clang-format check: clean\n", "", ["clang-format", "<check>"])


def run_build(cfg) -> CmdResult:
    cmake = shutil.which("cmake")
    if not cmake:
        return CmdResult("build", 2, "", "cmake not found in PATH.\n", ["cmake"])

    build_dir = cfg.repo_root / cfg.build_dir
    cmd = [cmake, "--build", str(build_dir)]
    return _run("build", cmd, cwd=cfg.repo_root)


def run_ctest_if_present(cfg) -> CmdResult:
    ctest = shutil.which("ctest")
    if not ctest:
        return CmdResult("ctest", 0, "", "ctest not found; skipping.\n", ["ctest"])

    build_dir = cfg.repo_root / cfg.build_dir
    if not (build_dir / "CTestTestfile.cmake").exists():
        return CmdResult("ctest", 0, "No CTestTestfile.cmake; skipping tests.\n", "", ["ctest"])

    cmd = [ctest, "--test-dir", str(build_dir), "--output-on-failure"]
    return _run("ctest", cmd, cwd=cfg.repo_root)


def run_clang_tidy_on_changed_or_all(cfg, changed_files: Optional[list[str]]) -> CmdResult:
    clang_tidy = shutil.which("clang-tidy")
    if not clang_tidy:
        return CmdResult("clang_tidy", 0, "", "clang-tidy not found; skipping.\n", ["clang-tidy"])

    files: list[Path] = []
    exts = {".cpp", ".cc", ".cxx", ".c"}
    exclude_set = set(cfg.exclude_dirs)

    if changed_files:
        for f in changed_files:
            p = cfg.repo_root / f
            if p.exists() and p.suffix.lower() in exts:
                files.append(p)
    else:
        for p in cfg.repo_root.rglob("*"):
            if not p.is_file():
                continue
            rel = p.relative_to(cfg.repo_root)
            if any(part in exclude_set for part in rel.parts):
                continue
            if p.suffix.lower() in exts:
                files.append(p)

    if not files:
        return CmdResult("clang_tidy", 0, "No C++ source files for clang-tidy.\n", "", ["clang-tidy"])

    cc_build = cfg.repo_root / cfg.compile_commands_path
    if not cc_build.exists():
        return CmdResult("clang_tidy", 0, "", "compile_commands.json missing; skipping clang-tidy.\n", ["clang-tidy"])

    all_stdout: list[str] = []
    all_stderr: list[str] = []
    rc = 0

    for p in files:
        res = _run(
            "clang_tidy",
            [clang_tidy, str(p), f"-p={str(cc_build.parent)}"],
            cwd=cfg.repo_root,
        )
        all_stdout.append(res.stdout)
        all_stderr.append(res.stderr)
        rc = max(rc, res.returncode)

    return CmdResult("clang_tidy", rc, "".join(all_stdout), "".join(all_stderr), ["clang-tidy", "<many files>"])
