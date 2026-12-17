#!/usr/bin/env python3
"""Run all stage validators for a generated project."""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path

STAGES = [
    ("01-mcu-requirement-analysis", "scripts/check_requirements.py", "specs/requirements.json"),
    ("02-mcu-hardware-selection", "scripts/check_bom.py", "specs/bom.json"),
    ("03-mcu-functional-decomposition", "scripts/check_modules.py", "specs/modules.json"),
    ("04-mcu-lvgl-ui-design", "scripts/check_ui_spec.py", "docs/ui/ui-spec.json"),
    ("05-mcu-hardware-building", "scripts/check_pinmap.py", "specs/pinmap.json"),
    ("06-mcu-driver-codegen", "scripts/check_codegen.py", "docs/codegen-plan.json"),
]


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    skill_root = Path(__file__).resolve().parents[1]
    failures = 0

    for stage, script, sidecar in STAGES:
        sidecar_path = root / sidecar
        # Non-GUI projects legitimately have no UI spec.
        if stage == "04-mcu-lvgl-ui-design" and not sidecar_path.exists():
            print(f"SKIP: {stage} (no {sidecar})")
            continue
        if not sidecar_path.exists():
            print(f"FAIL: {stage}: missing {sidecar}")
            failures += 1
            continue
        script_path = skill_root / "stages" / stage / script
        if not script_path.exists():
            print(f"FAIL: {stage}: missing validator {script_path}")
            failures += 1
            continue
        cmd = [sys.executable, str(script_path), "--project-root", str(root)]
        if stage.startswith("06-"):
            cmd.append("--check-files")
        print(f"== {stage} ==")
        result = subprocess.run(cmd)
        if result.returncode != 0:
            failures += 1

    codegen_plan_path = root / "docs/codegen-plan.json"
    if codegen_plan_path.exists():
        try:
            plan = json.loads(codegen_plan_path.read_text(encoding="utf-8"))
        except (OSError, ValueError) as exc:
            print(f"FAIL: cannot parse {codegen_plan_path}: {exc}")
            failures += 1
            plan = {}
        if isinstance(plan, dict) and plan.get("libraries"):
            script_path = skill_root / "stages" / "06-mcu-driver-codegen" / "scripts" / "check_libraries.py"
            print("== 06-mcu-driver-codegen (third-party prune) ==")
            if not script_path.exists():
                print(f"FAIL: missing validator {script_path}")
                failures += 1
            else:
                result = subprocess.run([sys.executable, str(script_path), "--project-root", str(root)])
                if result.returncode != 0:
                    failures += 1

    if failures:
        print(f"FAIL: {failures} stage(s) failed")
        return 1
    print("OK: all available stages validated")
    return 0


if __name__ == "__main__":
    sys.exit(main())
