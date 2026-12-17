#!/usr/bin/env python3
"""Validate specs/bom.json and cross-check BOM IDs / requirement references."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

ITEM_ID = re.compile(r"^HW-\d{3}$")
CONFLICT_ID = re.compile(r"^CONFLICT-\d{3}$")
ROLES = {
    "controller", "sensor", "display", "actuator", "input",
    "communication", "storage", "power", "tool", "other",
}
VERIFICATION = {"verified", "partial", "unverified", "conflict"}
BUILD_MODES = {"breadboard", "pcb"}


def load(path: Path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as exc:
        raise ValueError(f"missing file: {path}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON in {path}: {exc}") from exc


def nonempty(value) -> bool:
    return isinstance(value, str) and bool(value.strip()) and not (value.strip().startswith("<") and value.strip().endswith(">"))


def validate(doc, errors):
    if doc.get("schema_version") != 1:
        errors.append("schema_version must be 1")
    if not nonempty(doc.get("system")):
        errors.append("system must be a non-empty string")
    platform = doc.get("platform")
    if not isinstance(platform, dict):
        errors.append("platform must be an object")
    else:
        for key in ("mcu", "package", "board"):
            if not nonempty(platform.get(key)):
                errors.append(f"platform.{key} must be a non-empty user-selected value")
        if platform.get("selection_source") != "user":
            errors.append("platform.selection_source must be 'user' (platform must be chosen/specified by the user)")
        if platform.get("confirmed") is not True:
            errors.append("platform.confirmed must be true; do not continue with an unconfirmed platform")
    if doc.get("build_mode") not in BUILD_MODES:
        errors.append("build_mode must be breadboard or pcb")

    items = doc.get("items")
    if not isinstance(items, list) or not items:
        errors.append("items must be a non-empty array")
        items = []
    seen = set()
    for i, item in enumerate(items):
        where = f"items[{i}]"
        if not isinstance(item, dict):
            errors.append(f"{where} must be an object")
            continue
        required = {"id", "name", "model", "role", "qty", "interface", "power", "requirement_ids", "verification"}
        missing = sorted(required - set(item))
        if missing:
            errors.append(f"{where} missing fields: {', '.join(missing)}")
        iid = item.get("id")
        if not isinstance(iid, str) or not ITEM_ID.match(iid):
            errors.append(f"{where}.id must match HW-000")
        elif iid in seen:
            errors.append(f"duplicate BOM item id: {iid}")
        else:
            seen.add(iid)
        for key in ("name", "model", "interface", "power"):
            if not isinstance(item.get(key), str) or not item[key].strip():
                errors.append(f"{where}.{key} must be a non-empty string")
        if item.get("role") not in ROLES:
            errors.append(f"{where}.role must be one of {sorted(ROLES)}")
        if not isinstance(item.get("qty"), int) or item["qty"] <= 0:
            errors.append(f"{where}.qty must be a positive integer")
        rids = item.get("requirement_ids")
        if not isinstance(rids, list) or any(not isinstance(x, str) for x in rids):
            errors.append(f"{where}.requirement_ids must be a string array")
        alts = item.get("alternatives", [])
        if not isinstance(alts, list) or any(not isinstance(x, str) for x in alts):
            errors.append(f"{where}.alternatives must be a string array")
        ver = item.get("verification")
        if not isinstance(ver, dict):
            errors.append(f"{where}.verification must be an object")
        else:
            if ver.get("status") not in VERIFICATION:
                errors.append(f"{where}.verification.status must be one of {sorted(VERIFICATION)}")
            if ver.get("status") in {"verified", "partial"}:
                if not nonempty(ver.get("source")):
                    errors.append(f"{where}.verification.source is required for {ver.get('status')}")
                if not nonempty(ver.get("checked_at")):
                    errors.append(f"{where}.verification.checked_at is required for {ver.get('status')}")

    for key, pattern in (("power_budget", None), ("conflicts", CONFLICT_ID)):
        arr = doc.get(key, [])
        if not isinstance(arr, list):
            errors.append(f"{key} must be an array")
            continue
        ids = set()
        for i, entry in enumerate(arr):
            if not isinstance(entry, dict):
                errors.append(f"{key}[{i}] must be an object")
                continue
            if key == "conflicts":
                cid = entry.get("id")
                if not isinstance(cid, str) or not pattern.match(cid):
                    errors.append(f"conflicts[{i}].id must match CONFLICT-000")
                elif cid in ids:
                    errors.append(f"duplicate conflict id: {cid}")
                else:
                    ids.add(cid)
                for fld in ("text", "handling"):
                    if not nonempty(entry.get(fld)):
                        errors.append(f"conflicts[{i}].{fld} must be non-empty")
            else:
                for fld in ("rail", "source"):
                    if not nonempty(entry.get(fld)):
                        errors.append(f"power_budget[{i}].{fld} must be non-empty")
                for fld in ("peak_ma", "margin_pct"):
                    if not isinstance(entry.get(fld), (int, float)):
                        errors.append(f"power_budget[{i}].{fld} must be numeric")
    return seen


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    parser.add_argument("--spec", default="specs/bom.json")
    parser.add_argument("--requirements", default="specs/requirements.json")
    parser.add_argument("--strict", action="store_true")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    errors, warnings = [], []
    try:
        doc = load((root / args.spec).resolve())
    except ValueError as exc:
        print(f"ERROR: {exc}")
        return 1
    bom_ids = validate(doc, errors)

    req_path = (root / args.requirements).resolve()
    if req_path.exists():
        try:
            req = load(req_path)
            req_ids = {r.get("id") for r in req.get("requirements", []) if isinstance(r, dict)}
            for item in doc.get("items", []):
                if not isinstance(item, dict):
                    continue
                unknown = [r for r in item.get("requirement_ids", []) if r not in req_ids]
                if unknown:
                    errors.append(f"{item.get('id', '?')} references unknown requirement IDs: {', '.join(unknown)}")
        except ValueError as exc:
            warnings.append(str(exc))
    else:
        warnings.append(f"requirements sidecar not found: {req_path}")

    md_files = sorted(root.glob("*硬件选型清单*.md"))
    if not md_files:
        (errors if args.strict else warnings).append("no *硬件选型清单*.md found; cannot cross-check BOM IDs")
    else:
        text = "\n".join(p.read_text(encoding="utf-8") for p in md_files)
        md_ids = set(re.findall(r"\bHW-\d{3}\b", text))
        if md_ids != bom_ids:
            if bom_ids - md_ids:
                errors.append(f"BOM IDs missing from Markdown: {', '.join(sorted(bom_ids - md_ids))}")
            if md_ids - bom_ids:
                errors.append(f"Markdown contains unknown BOM IDs: {', '.join(sorted(md_ids - bom_ids))}")

    for w in warnings:
        print(f"WARN: {w}")
    for e in errors:
        print(f"ERROR: {e}")
    if errors:
        print(f"FAIL: {len(errors)} error(s)")
        return 1
    print(f"OK: {len(bom_ids)} BOM item(s), platform={doc['platform']['mcu']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
