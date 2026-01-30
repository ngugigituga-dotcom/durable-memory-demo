from __future__ import annotations

import json
from dataclasses import dataclass
from pathlib import Path
from typing import Any

@dataclass(frozen=True)
class AgentConfig:
    repo_root: Path
    build_dir: str
    cmake_configure_args: list[str]
    compile_commands_path: str
    compile_commands_symlink: str
    source_extensions: list[str]
    exclude_dirs: list[str]
    
    @staticmethod
    def load(repo_root: Path) -> "AgentConfig":
        ctx_path = repo_root / ".agent" / "context.json"
        if not ctx_path.exists():
            raise FileNotFoundError(f"Missing {ctx_path}. Create .agent/context.json first.")
        
        ctx: dict[str, Any] = json.loads(ctx_path.read_text(encoding="utf-8"))
        return AgentConfig(
            repo_root=repo_root,
            build_dir=ctx.get("build_dir", "build"),
            cmake_configure_args=ctx.get("cmake_configure_args", []),
            compile_commands_path=ctx.get("compile_commands_path", "build/compile_commands.json"),
            compile_commands_symlink=ctx.get("compile_commands_symlink", "compile_commands.json"),
            source_extensions=ctx.get("source_extensions", [".cpp", ".hpp", ".h"]),
            exclude_dirs=ctx.get("exclude_dirs", ["build", ".git", ".agent"]),
        )