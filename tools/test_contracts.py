#!/usr/bin/env python3
"""Smoke-test the sidecar validators with a minimal contract-valid fixture."""
from __future__ import annotations

import json
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PYTHON = sys.executable


def write_json(path: Path, data) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")


def make_fixture(root: Path) -> None:
    (root / "specs").mkdir(parents=True, exist_ok=True)
    (root / "docs" / "ui" / "screens").mkdir(parents=True, exist_ok=True)
    (root / "ui" / "generated").mkdir(parents=True, exist_ok=True)
    (root / "ui" / "ui_kit").mkdir(parents=True, exist_ok=True)

    write_json(root / "specs/requirements.json", {
        "schema_version": 1,
        "system": "test-system",
        "requirements": [{
            "id": "R-001", "title": "read temperature", "category": "core",
            "priority": "must", "source": "user", "status": "confirmed",
            "requirement_text": "measure temperature once per second",
            "acceptance_criteria": ["temperature appears on the display"],
        }],
        "assumptions": [],
        "constraints": [],
        "out_of_scope": [],
        "open_questions": [],
    })
    write_json(root / "specs/bom.json", {
        "schema_version": 1,
        "system": "test-system",
        "platform": {
            "mcu": "STM32F103C8T6", "package": "LQFP48",
            "board": "bluepill", "selection_source": "user", "confirmed": True,
        },
        "build_mode": "breadboard",
        "items": [{
            "id": "HW-001", "name": "temperature sensor", "model": "DHT11",
            "role": "sensor", "qty": 1, "interface": "GPIO",
            "power": "3.3V", "requirement_ids": ["R-001"],
            "alternatives": ["DHT22"],
            "verification": {
                "status": "verified", "source": "test fixture",
                "checked_at": "2026-01-01",
            },
            "notes": "",
        }],
        "power_budget": [],
        "conflicts": [],
    })
    write_json(root / "specs/modules.json", {
        "schema_version": 1,
        "system": "test-system",
        "modules": [{
            "id": "M-001", "seq": 1, "name": "temperature input",
            "hardware_id": "HW-001", "requirement_ids": ["R-001"],
            "responsibility": "read sensor and publish temperature",
            "depends_on": [], "interfaces": ["SIG-001"],
            "verification": "serial output changes with temperature",
            "risks": ["sensor disconnect returns invalid value"],
        }],
        "interfaces": [{
            "id": "SIG-001", "name": "temp_c", "producer": "M-001",
            "consumers": ["M-001"], "type": "float", "unit": "degC",
            "range": {"min": -40, "max": 85}, "default": "NaN",
            "invalid": "set fault flag", "update": "1Hz",
            "owner": "app", "concurrency": "main loop",
        }],
        "tests": [{
            "id": "T-001", "module_id": "M-001", "kind": "unit",
            "criterion": "serial output shows a valid temperature",
        }],
        "application_logic": [],
    })
    write_json(root / "docs/ui/ui-spec.json", {
        "schema_version": 1, "system": "test-system",
        "lvgl_version": "9.6.0", "kit_version": "v9",
        "screens": [{
            "id": "home", "name": "Home", "initial": True,
            "description": "show temperature", "components": ["button"],
            "states": ["normal"], "events": ["evt_home_btn_click"],
        }],
        "components": [{"id": "button", "used_by": ["home"], "dependencies": []}],
        "events": [{
            "id": "evt_home_btn_click", "screen_id": "home",
            "source": "button", "type": "click", "payload": [],
            "consumer": "app", "description": "toggle unit",
        }],
        "data_bindings": [{
            "id": "BIND-001", "screen_id": "home", "control": "temp_label",
            "source": "SIG-001", "mode": "read", "notes": "updated at 1Hz",
        }],
        "assets": [],
    })
    write_json(root / "specs/pinmap.json", {
        "schema_version": 1, "system": "test-system",
        "platform": {
            "mcu": "STM32F103C8T6", "package": "LQFP48",
            "board": "bluepill", "selection_source": "user", "confirmed": True,
        },
        "assignments": [{
            "id": "PA-001", "module_id": "M-001", "hardware_id": "HW-001",
            "signal": "DATA", "pin": "PA8", "af": "GPIO",
            "direction": "bidirectional", "level": "3.3V",
            "fivev_tolerant": False, "source": "test fixture",
            "verification": "unverified", "alternatives": ["PA9"],
            "reason": "free GPIO",
        }],
        "conflicts": [],
    })
    write_json(root / "docs/codegen-plan.json", {
        "schema_version": 1, "system": "test-system",
        "inputs": {
            "requirements": "specs/requirements.json",
            "bom": "specs/bom.json",
            "modules": "specs/modules.json",
            "pinmap": "specs/pinmap.json",
            "ui_spec": "docs/ui/ui-spec.json",
        },
        "libraries": [{
            "name": "lvgl", "version": "9.6.0", "path": "middleware/lvgl",
            "source": "test fixture", "license": "MIT",
            "prune_manifest": "docs/library-prune.json",
        }],
        "modules": [{
            "module_id": "M-001", "requirement_ids": ["R-001"],
            "hardware_id": "HW-001", "files": ["app/app_main.c"],
            "pin_assignment_ids": ["PA-001"],
        }],
        "application_logic": [],
        "build": {"tool": "cmake", "c_standard": "c99", "debug": True, "release": True},
        "ui": {
            "enabled": True, "lvgl_version": "9.6.0", "kit_version": "v9",
            "ui_spec": "docs/ui/ui-spec.json", "components": ["button"],
            "ui_init": "ui/generated/ui_init.c",
        },
    })
    (root / "test-system需求功能清单.md").write_text("# test\nR-001\n", encoding="utf-8")
    (root / "test-system硬件选型清单.md").write_text("# test\nHW-001\n", encoding="utf-8")
    (root / "test-system功能拆解文档.md").write_text("# test\nM-001\n", encoding="utf-8")
    (root / "test-system硬件搭建文档.md").write_text("# test\nPA-001\n", encoding="utf-8")
    (root / "docs/ui/screens/home.md").write_text("# home\n", encoding="utf-8")
    (root / "middleware/lvgl").mkdir(parents=True, exist_ok=True)
    (root / "middleware/lvgl/lvgl.h").write_text("/* fixture */\n", encoding="utf-8")
    write_json(root / "docs/library-prune.json", {
        "schema_version": 1,
        "libraries": [{
            "name": "lvgl", "version": "9.6.0", "path": "middleware/lvgl",
            "files_kept": ["middleware/lvgl/lvgl.h"],
            "files_kept_count": 1, "files_removed_count": 0,
        }],
    })

    write_json(root / "ui/generated/ui_manifest.json", {
        "schema_version": 1, "lvgl_version": "9.6.0", "kit_version": "v9",
        "components": [{
            "id": "button", "file": "ui_comp_button",
            "used_by": ["home"], "dependencies": [],
        }],
        "screens": [{"id": "home", "file": "ui_screen_home", "initial": True}],
        "assets": [],
    })
    (root / "ui/generated/ui_init.c").write_text("/* fixture */\n", encoding="utf-8")
    (root / "ui/ui_kit/ui_comp_button.c").write_text("/* fixture */\n", encoding="utf-8")
    (root / "ui/ui_kit/ui_comp_button.h").write_text("#ifndef UI_COMP_BUTTON_H\n#define UI_COMP_BUTTON_H\n#endif\n", encoding="utf-8")
    (root / "ui/ui_kit/ui_kit.h").write_text(
        '#ifndef UI_KIT_H\n#define UI_KIT_H\n#include "ui_theme.h"\n'
        '#include "ui_comp_button.h"\n#endif\n', encoding="utf-8")


def run(script: str, root: Path, *extra: str) -> subprocess.CompletedProcess:
    cmd = [PYTHON, str(ROOT / script), "--project-root", str(root), *extra]
    return subprocess.run(cmd, text=True, capture_output=True)


def main() -> int:
    with tempfile.TemporaryDirectory(prefix="mcu-skill-fixture-") as td:
        root = Path(td)
        make_fixture(root)
        checks = [
            ("mcu-requirement-analysis/scripts/check_requirements.py", ()),
            ("mcu-hardware-selection/scripts/check_bom.py", ()),
            ("mcu-functional-decomposition/scripts/check_modules.py", ()),
            ("mcu-lvgl-ui-design/scripts/check_ui_spec.py", ()),
            ("mcu-hardware-building/scripts/check_pinmap.py", ()),
            ("mcu-driver-codegen/scripts/check_codegen.py", ("--check-files",)),
            ("Create_MCU_Project/scripts/validate_project.py", ()),
        ]
        failed = 0
        for script, extra in checks:
            result = run(script, root, *extra)
            print(f"== {script} (exit {result.returncode}) ==")
            if result.returncode != 0:
                print(result.stdout)
                print(result.stderr)
                failed += 1
            else:
                print(result.stdout.strip())
        # An unused component must be rejected.
        extra_c = root / "ui/ui_kit/ui_comp_card.c"
        extra_h = root / "ui/ui_kit/ui_comp_card.h"
        extra_c.write_text("/* fixture */\n", encoding="utf-8")
        extra_h.write_text("#ifndef UI_COMP_CARD_H\n#define UI_COMP_CARD_H\n#endif\n", encoding="utf-8")
        bad = run("mcu-driver-codegen/scripts/check_codegen.py", root, "--check-files")
        if bad.returncode == 0:
            print("== negative: unused UI component unexpectedly accepted ==")
            failed += 1
        else:
            print("== negative: unused UI component rejected ==")
        extra_c.unlink()
        extra_h.unlink()

        # A platform may not be filled by a default/implicit selection.
        bom_path = root / "specs/bom.json"
        bom = json.loads(bom_path.read_text(encoding="utf-8"))
        bom["platform"]["selection_source"] = "default"
        bom["platform"]["confirmed"] = False
        write_json(bom_path, bom)
        bad = run("mcu-hardware-selection/scripts/check_bom.py", root)
        if bad.returncode == 0:
            print("== negative: default platform unexpectedly accepted ==")
            failed += 1
        else:
            print("== negative: default platform rejected ==")
        if failed:
            print(f"FAIL: {failed} check(s) failed")
            return 1
        print("OK: all contract scripts accept the minimal valid fixture and reject a default platform")
        return 0


if __name__ == "__main__":
    sys.exit(main())
