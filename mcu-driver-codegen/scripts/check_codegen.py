#!/usr/bin/env python3
"""Validate docs/codegen-plan.json and (optionally) the generated UI-kit subset."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path


def load(path: Path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as exc:
        raise ValueError(f"missing file: {path}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON in {path}: {exc}") from exc


def nonempty(v):
    return isinstance(v, str) and bool(v.strip()) and not (v.strip().startswith("<") and v.strip().endswith(">"))


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    parser.add_argument("--plan", default="docs/codegen-plan.json")
    parser.add_argument("--check-files", action="store_true")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    errors, warnings = [], []
    try:
        plan = load((root / args.plan).resolve())
    except ValueError as exc:
        print(f"ERROR: {exc}")
        return 1

    if plan.get("schema_version") != 1:
        errors.append("schema_version must be 1")
    if not nonempty(plan.get("system")):
        errors.append("system must be non-empty")
    inputs = plan.get("inputs", {})
    for key in ("requirements", "bom", "modules", "pinmap"):
        p = inputs.get(key) if isinstance(inputs, dict) else None
        if not nonempty(p):
            errors.append(f"inputs.{key} must be a non-empty path")
        elif args.check_files and not (root / p).exists():
            errors.append(f"missing input sidecar: {p}")

    libs = plan.get("libraries", [])
    if not isinstance(libs, list):
        errors.append("libraries must be an array")
    else:
        for i, lib in enumerate(libs):
            if not isinstance(lib, dict):
                errors.append(f"libraries[{i}] must be an object")
                continue
            for key in ("name", "version", "path", "source", "license", "prune_manifest"):
                if not nonempty(lib.get(key)):
                    errors.append(f"libraries[{i}].{key} must be non-empty")
            if args.check_files and nonempty(lib.get("prune_manifest")):
                if not (root / str(lib["prune_manifest"])).exists():
                    errors.append(f"missing library prune manifest: {lib['prune_manifest']}")

    modules = plan.get("modules", [])
    if not isinstance(modules, list) or not modules:
        errors.append("modules must be a non-empty array")
        modules = []
    mod_ids = set()
    for i, m in enumerate(modules):
        if not isinstance(m, dict):
            errors.append(f"modules[{i}] must be an object")
            continue
        mid = m.get("module_id")
        if not isinstance(mid, str) or not re.match(r"^M-\d{3}$", mid):
            errors.append(f"modules[{i}].module_id must match M-000")
        elif mid in mod_ids:
            errors.append(f"duplicate module_id: {mid}")
        else:
            mod_ids.add(mid)
        files = m.get("files", [])
        if not isinstance(files, list) or not files:
            errors.append(f"modules[{i}].files must be a non-empty array")
        elif any(not nonempty(x) for x in files):
            errors.append(f"modules[{i}].files must contain non-empty paths")
        if not isinstance(m.get("requirement_ids", []), list) or not isinstance(m.get("pin_assignment_ids", []), list):
            errors.append(f"modules[{i}] requirement_ids/pin_assignment_ids must be arrays")
    app_logic = plan.get("application_logic", [])
    if not isinstance(app_logic, list):
        errors.append("application_logic must be an array")

    # Compare module IDs with the decomposition sidecar.
    mod_sidecar = root / "specs/modules.json"
    if mod_sidecar.exists():
        try:
            side = load(mod_sidecar)
            expected = {m.get("id") for m in side.get("modules", []) if isinstance(m, dict)}
            if mod_ids != expected:
                missing = sorted(expected - mod_ids)
                extra = sorted(mod_ids - expected)
                if missing:
                    errors.append(f"codegen plan missing modules: {', '.join(missing)}")
                if extra:
                    errors.append(f"codegen plan has unknown modules: {', '.join(extra)}")
            by_id = {m.get("id"): m for m in side.get("modules", []) if isinstance(m, dict)}
            for m in modules:
                if not isinstance(m, dict) or m.get("module_id") not in by_id:
                    continue
                side_mod = by_id[m["module_id"]]
                if m.get("hardware_id") not in (None, "") and m["hardware_id"] != side_mod.get("hardware_id"):
                    errors.append(f"{m['module_id']} hardware_id differs from modules.json")
                for rid in m.get("requirement_ids", []):
                    if rid not in side_mod.get("requirement_ids", []):
                        errors.append(f"{m['module_id']} requirement {rid} not present in modules.json")
        except ValueError as exc:
            warnings.append(str(exc))

    pin_sidecar = root / "specs/pinmap.json"
    if pin_sidecar.exists():
        try:
            pin = load(pin_sidecar)
            pin_owner = {a.get("id"): a.get("module_id") for a in pin.get("assignments", []) if isinstance(a, dict)}
            for m in modules:
                if not isinstance(m, dict):
                    continue
                for pid in m.get("pin_assignment_ids", []):
                    if pid not in pin_owner:
                        errors.append(f"{m.get('module_id')} references unknown pin assignment {pid}")
                    elif pin_owner[pid] != m.get("module_id"):
                        errors.append(f"{m.get('module_id')} owns pin assignment {pid} belonging to {pin_owner[pid]}")
        except ValueError as exc:
            warnings.append(str(exc))

    build = plan.get("build", {})
    if not isinstance(build, dict):
        errors.append("build must be an object")
    else:
        if build.get("tool") not in {"cmake", "mdk"}:
            errors.append("build.tool must be cmake or mdk")
        if build.get("c_standard") not in {"c99", "c11"}:
            errors.append("build.c_standard must be c99 or c11")
        if build.get("debug") is not True or build.get("release") is not True:
            errors.append("build.debug and build.release must both be true")

    ui = plan.get("ui", {})
    if not isinstance(ui, dict):
        errors.append("ui must be an object")
        ui = {}
    if not isinstance(ui.get("enabled"), bool):
        errors.append("ui.enabled must be boolean")
    if ui.get("enabled") is True:
        if not nonempty(ui.get("lvgl_version")) or not nonempty(ui.get("kit_version")):
            errors.append("ui.lvgl_version and ui.kit_version are required when ui.enabled is true")
        if not nonempty(ui.get("ui_spec")):
            errors.append("ui.ui_spec is required when ui.enabled is true")
        if not nonempty(ui.get("ui_init")):
            errors.append("ui.ui_init is required when ui.enabled is true")
        comps = ui.get("components")
        if not isinstance(comps, list) or not comps:
            errors.append("ui.components must be a non-empty array when ui.enabled is true")
        else:
            ui_spec_path = root / str(ui.get("ui_spec"))
            if ui_spec_path.exists():
                try:
                    spec = load(ui_spec_path)
                    spec_comps = {c.get("id") for c in spec.get("components", []) if isinstance(c, dict)}
                    if set(comps) != spec_comps:
                        errors.append(f"ui.components differs from ui-spec.json: {sorted(set(comps) ^ spec_comps)}")
                except ValueError as exc:
                    warnings.append(str(exc))
            elif args.check_files:
                errors.append(f"missing ui-spec: {ui_spec_path}")
    elif ui.get("enabled") is False:
        if ui.get("components"):
            errors.append("ui.components must be empty when ui.enabled is false")

    if args.check_files and ui.get("enabled") is True:
        ui_dir = root / "ui"
        kit_dir = ui_dir / "ui_kit"
        manifest_path = ui_dir / "generated" / "ui_manifest.json"
        if not manifest_path.exists():
            errors.append(f"missing generated UI manifest: {manifest_path}")
        else:
            try:
                manifest = load(manifest_path)
                manifest_ids = {c.get("id") for c in manifest.get("components", []) if isinstance(c, dict)}
                plan_ids = set(ui.get("components", []))
                if manifest_ids != plan_ids:
                    errors.append(f"ui_manifest.components differs from codegen plan: {sorted(manifest_ids ^ plan_ids)}")
                spec_path = root / str(ui.get("ui_spec"))
                if spec_path.exists():
                    spec = load(spec_path)
                    spec_screens = {s.get("id") for s in spec.get("screens", []) if isinstance(s, dict)}
                    manifest_screens = {s.get("id") for s in manifest.get("screens", []) if isinstance(s, dict)}
                    if spec_screens != manifest_screens:
                        errors.append(f"ui_manifest screens differ from ui-spec.json: {sorted(spec_screens ^ manifest_screens)}")
                if kit_dir.exists():
                    c_files = {p.stem[len("ui_comp_"):] for p in kit_dir.glob("ui_comp_*.c")}
                    h_files = {p.stem[len("ui_comp_"):] for p in kit_dir.glob("ui_comp_*.h")}
                    if c_files != manifest_ids:
                        errors.append(f"ui_kit *.c set differs from manifest: {sorted(c_files ^ manifest_ids)}")
                    if h_files != manifest_ids:
                        errors.append(f"ui_kit *.h set differs from manifest: {sorted(h_files ^ manifest_ids)}")
                    kit_h = kit_dir / "ui_kit.h"
                    if not kit_h.exists():
                        errors.append("missing ui/ui_kit/ui_kit.h")
                    else:
                        text = kit_h.read_text(encoding="utf-8")
                        includes = set(re.findall(r'#include\s+"ui_comp_([a-z0-9_]+)\.h"', text))
                        if includes != manifest_ids:
                            errors.append(f"ui_kit.h includes differ from manifest: {sorted(includes ^ manifest_ids)}")
                else:
                    errors.append("missing ui/ui_kit directory")
            except ValueError as exc:
                errors.append(str(exc))
        for entry in ui.get("components", []):
            if not (kit_dir / f"ui_comp_{entry}.c").exists() or not (kit_dir / f"ui_comp_{entry}.h").exists():
                errors.append(f"missing component files for {entry} in ui/ui_kit")
        if not (root / str(ui.get("ui_init"))).exists():
            errors.append(f"missing ui init file: {ui.get('ui_init')}")

    for w in warnings:
        print(f"WARN: {w}")
    for e in errors:
        print(f"ERROR: {e}")
    if errors:
        print(f"FAIL: {len(errors)} error(s)")
        return 1
    print(f"OK: {len(modules)} module(s), build={build.get('tool') if isinstance(build, dict) else '?'}, ui={ui.get('enabled')}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
