#!/usr/bin/env python3
"""Validate specs/pinmap.json against platform, modules and BOM sidecars."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ASSIGN_ID = re.compile(r"^PA-\d{3}$")
CONFLICT_ID = re.compile(r"^CONFLICT-\d{3}$")
DIRECTIONS = {"input", "output", "bidirectional"}
VERIFICATION = {"verified", "partial", "unverified", "conflict"}


def load(path: Path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as exc:
        raise ValueError(f"missing file: {path}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON in {path}: {exc}") from exc


def nonempty(v):
    return isinstance(v, str) and bool(v.strip()) and not (v.strip().startswith("<") and v.strip().endswith(">"))


def validate(doc, errors):
    if doc.get("schema_version") != 1:
        errors.append("schema_version must be 1")
    if not nonempty(doc.get("system")):
        errors.append("system must be non-empty")
    platform = doc.get("platform")
    if not isinstance(platform, dict):
        errors.append("platform must be an object")
    else:
        for key in ("mcu", "package", "board"):
            if not nonempty(platform.get(key)):
                errors.append(f"platform.{key} must be non-empty")
        if platform.get("selection_source") != "user":
            errors.append("platform.selection_source must be 'user'")
        if platform.get("confirmed") is not True:
            errors.append("platform.confirmed must be true")

    assignments = doc.get("assignments")
    if not isinstance(assignments, list) or not assignments:
        errors.append("assignments must be a non-empty array")
        assignments = []
    ids, pins, modules, hardware = set(), set(), set(), set()
    for i, a in enumerate(assignments):
        where = f"assignments[{i}]"
        if not isinstance(a, dict):
            errors.append(f"{where} must be an object")
            continue
        for key in ("id", "module_id", "hardware_id", "signal", "pin", "af", "direction", "level", "fivev_tolerant", "source", "verification", "alternatives", "reason"):
            if key not in a:
                errors.append(f"{where} missing {key}")
        aid = a.get("id")
        if not isinstance(aid, str) or not ASSIGN_ID.match(aid):
            errors.append(f"{where}.id must match PA-000")
        elif aid in ids:
            errors.append(f"duplicate pin assignment id: {aid}")
        else:
            ids.add(aid)
        pin = a.get("pin")
        if not isinstance(pin, str) or not pin.strip():
            errors.append(f"{where}.pin must be non-empty")
        elif pin.upper() in pins:
            errors.append(f"duplicate pin assignment: {pin}")
        else:
            pins.add(pin.upper())
        if not isinstance(a.get("module_id"), str) or not a["module_id"].startswith("M-"):
            errors.append(f"{where}.module_id must reference an M-* module")
        else:
            modules.add(a["module_id"])
        if not isinstance(a.get("hardware_id"), str) or not a["hardware_id"].startswith("HW-"):
            errors.append(f"{where}.hardware_id must reference an HW-* BOM item")
        else:
            hardware.add(a["hardware_id"])
        for key in ("signal", "af", "level", "source", "reason"):
            if not nonempty(a.get(key)):
                errors.append(f"{where}.{key} must be non-empty")
        if a.get("direction") not in DIRECTIONS:
            errors.append(f"{where}.direction must be input/output/bidirectional")
        if not isinstance(a.get("fivev_tolerant"), bool):
            errors.append(f"{where}.fivev_tolerant must be boolean")
        if a.get("verification") not in VERIFICATION:
            errors.append(f"{where}.verification must be verified/partial/unverified/conflict")
        if a.get("verification") in {"verified", "partial"} and not nonempty(a.get("source")):
            errors.append(f"{where}.source required for {a.get('verification')}")
        alts = a.get("alternatives", [])
        if not isinstance(alts, list) or any(not isinstance(x, str) for x in alts):
            errors.append(f"{where}.alternatives must be a string array")

    conflicts = doc.get("conflicts", [])
    if not isinstance(conflicts, list):
        errors.append("conflicts must be an array")
    else:
        cids = set()
        for i, c in enumerate(conflicts):
            if not isinstance(c, dict):
                errors.append(f"conflicts[{i}] must be an object")
                continue
            cid = c.get("id")
            if not isinstance(cid, str) or not CONFLICT_ID.match(cid):
                errors.append(f"conflicts[{i}].id must match CONFLICT-000")
            elif cid in cids:
                errors.append(f"duplicate conflict id: {cid}")
            else:
                cids.add(cid)
            for key in ("text", "handling"):
                if not nonempty(c.get(key)):
                    errors.append(f"conflicts[{i}].{key} must be non-empty")
    return ids, modules, hardware


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    parser.add_argument("--spec", default="specs/pinmap.json")
    parser.add_argument("--modules", default="specs/modules.json")
    parser.add_argument("--bom", default="specs/bom.json")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    errors, warnings = [], []
    try:
        doc = load((root / args.spec).resolve())
    except ValueError as exc:
        print(f"ERROR: {exc}")
        return 1
    ids, modules, hardware = validate(doc, errors)

    mod_path = (root / args.modules).resolve()
    if mod_path.exists():
        try:
            mod = load(mod_path)
            known = {m.get("id") for m in mod.get("modules", []) if isinstance(m, dict)}
            for mid in sorted(modules - known):
                errors.append(f"pinmap references unknown module: {mid}")
        except ValueError as exc:
            warnings.append(str(exc))
    else:
        warnings.append(f"modules sidecar not found: {mod_path}")

    bom_path = (root / args.bom).resolve()
    if bom_path.exists():
        try:
            bom = load(bom_path)
            known_hw = {i.get("id") for i in bom.get("items", []) if isinstance(i, dict)}
            for hwid in sorted(hardware - known_hw):
                errors.append(f"pinmap references unknown hardware item: {hwid}")
            bp = bom.get("platform", {})
            pp = doc.get("platform", {})
            for key in ("mcu", "package", "board"):
                if bp.get(key) != pp.get(key):
                    errors.append(f"platform.{key} differs between bom.json and pinmap.json")
        except ValueError as exc:
            warnings.append(str(exc))
    else:
        warnings.append(f"bom sidecar not found: {bom_path}")

    md_files = sorted(root.glob("*硬件搭建文档.md"))
    if not md_files:
        warnings.append("no 硬件搭建文档.md found; cannot cross-check pin assignment IDs")
    else:
        text = "\n".join(p.read_text(encoding="utf-8") for p in md_files)
        md_ids = set(re.findall(r"\bPA-\d{3}\b", text))
        if md_ids != ids:
            if ids - md_ids:
                errors.append(f"pin assignment IDs missing from Markdown: {', '.join(sorted(ids - md_ids))}")
            if md_ids - ids:
                errors.append(f"Markdown contains unknown pin assignment IDs: {', '.join(sorted(md_ids - ids))}")

    for w in warnings:
        print(f"WARN: {w}")
    for e in errors:
        print(f"ERROR: {e}")
    if errors:
        print(f"FAIL: {len(errors)} error(s)")
        return 1
    print(f"OK: {len(ids)} pin assignment(s), platform={doc['platform']['mcu']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
