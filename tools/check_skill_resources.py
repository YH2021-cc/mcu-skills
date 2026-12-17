#!/usr/bin/env python3
"""Check reference/assets/scripts links in each top-level SKILL.md."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SKILLS = [
    "mcu-requirement-analysis",
    "mcu-hardware-selection",
    "mcu-functional-decomposition",
    "mcu-lvgl-ui-design",
    "mcu-hardware-building",
    "mcu-driver-codegen",
    "Create_MCU_Project",
]
LINK_RE = re.compile(r"`((?:references|assets|scripts)/[^`]+)`")
SKIP_SUFFIXES = {"*/", "..."}


def candidate_paths(skill: str, raw: str):
    raw = raw.strip().rstrip("。，、；")
    # Commands are often written inline, e.g. `scripts/check_x.py --project-root .`.
    if raw.startswith("scripts/") and " " in raw:
        raw = raw.split()[0]
    if raw.endswith("/"):
        raw = raw[:-1]
    if raw.endswith("/...") or raw.endswith("/*") or "..." in raw:
        return []
    # Documentation commonly uses `foo.h/.c` for both files.
    if ".h/.c" in raw:
        base = raw.replace(".h/.c", "")
        return [f"{base}.h", f"{base}.c"]
    return [raw]


def exists_anywhere(paths) -> bool:
    for name in paths:
        for skill in SKILLS:
            if (ROOT / skill / name).exists():
                return True
    return False


def main() -> int:
    errors = []
    for skill in SKILLS:
        file = ROOT / skill / "SKILL.md"
        if not file.exists():
            errors.append(f"{skill}: missing SKILL.md")
            continue
        text = file.read_text(encoding="utf-8")
        refs = sorted(set(LINK_RE.findall(text)))
        for raw in refs:
            paths = candidate_paths(skill, raw)
            if not paths:
                continue
            if not exists_anywhere(paths):
                errors.append(f"{skill}: broken reference `{raw}`")
    if errors:
        for error in errors:
            print(f"ERROR: {error}")
        print(f"FAIL: {len(errors)} broken reference(s)")
        return 1
    print("OK: all explicit references/assets/scripts references resolve")
    return 0


if __name__ == "__main__":
    sys.exit(main())
