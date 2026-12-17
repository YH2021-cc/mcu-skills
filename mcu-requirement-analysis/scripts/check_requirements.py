#!/usr/bin/env python3
"""Validate specs/requirements.json and its Markdown counterpart."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

REQUIRED_REQ = {
    "id", "title", "category", "priority", "source", "status",
    "requirement_text", "acceptance_criteria",
}
CATEGORIES = {"core", "bonus"}
PRIORITIES = {"must", "should", "could"}
SOURCES = {"user", "extension", "assumption"}
STATUSES = {"confirmed", "deferred", "rejected"}
ID_RE = re.compile(r"^R-\d{3}$")
OTHER_ID_RE = {
    "assumptions": re.compile(r"^A-\d{3}$"),
    "constraints": re.compile(r"^C-\d{3}$"),
    "open_questions": re.compile(r"^Q-\d{3}$"),
}
REQ_MD_RE = re.compile(r"\bR-\d{3}\b")


def load_json(path: Path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        raise ValueError(f"missing file: {path}")
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON in {path}: {exc}") from exc


def validate(doc, errors, warnings):
    if doc.get("schema_version") != 1:
        errors.append("schema_version must be 1")
    if not isinstance(doc.get("system"), str) or not doc["system"].strip():
        errors.append("system must be a non-empty string")

    requirements = doc.get("requirements")
    if not isinstance(requirements, list) or not requirements:
        errors.append("requirements must be a non-empty array")
        requirements = []
    seen = set()
    for i, req in enumerate(requirements):
        where = f"requirements[{i}]"
        if not isinstance(req, dict):
            errors.append(f"{where} must be an object")
            continue
        missing = sorted(REQUIRED_REQ - set(req))
        if missing:
            errors.append(f"{where} missing fields: {', '.join(missing)}")
        rid = req.get("id")
        if not isinstance(rid, str) or not ID_RE.match(rid):
            errors.append(f"{where}.id must match R-000")
        elif rid in seen:
            errors.append(f"duplicate requirement id: {rid}")
        else:
            seen.add(rid)
        if req.get("category") not in CATEGORIES:
            errors.append(f"{where}.category must be one of {sorted(CATEGORIES)}")
        if req.get("priority") not in PRIORITIES:
            errors.append(f"{where}.priority must be one of {sorted(PRIORITIES)}")
        if req.get("source") not in SOURCES:
            errors.append(f"{where}.source must be one of {sorted(SOURCES)}")
        if req.get("status") not in STATUSES:
            errors.append(f"{where}.status must be one of {sorted(STATUSES)}")
        if not isinstance(req.get("title"), str) or not req["title"].strip():
            errors.append(f"{where}.title must be non-empty")
        if not isinstance(req.get("requirement_text"), str) or not req["requirement_text"].strip():
            errors.append(f"{where}.requirement_text must be non-empty")
        ac = req.get("acceptance_criteria")
        if not isinstance(ac, list) or not ac or any(not isinstance(x, str) or not x.strip() for x in ac):
            errors.append(f"{where}.acceptance_criteria must be a non-empty string array")

    for key, pattern in OTHER_ID_RE.items():
        items = doc.get(key, [])
        if not isinstance(items, list):
            errors.append(f"{key} must be an array")
            continue
        ids = set()
        for i, item in enumerate(items):
            if not isinstance(item, dict):
                errors.append(f"{key}[{i}] must be an object")
                continue
            oid = item.get("id")
            if not isinstance(oid, str) or not pattern.match(oid):
                errors.append(f"{key}[{i}].id has invalid format for {key}")
            elif oid in ids:
                errors.append(f"duplicate id in {key}: {oid}")
            else:
                ids.add(oid)
            if not isinstance(item.get("text"), str) or not item["text"].strip():
                errors.append(f"{key}[{i}].text must be non-empty")
            if key == "assumptions" and item.get("status") not in {"assumed", "confirmed"}:
                errors.append(f"{key}[{i}].status must be assumed or confirmed")
            if key == "constraints" and not isinstance(item.get("source"), str):
                errors.append(f"{key}[{i}].source must be a string")
            if key == "open_questions" and not isinstance(item.get("decision_by"), str):
                errors.append(f"{key}[{i}].decision_by must be a string")
    return seen


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    parser.add_argument("--spec", default="specs/requirements.json")
    parser.add_argument("--strict", action="store_true", help="missing Markdown is an error")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    spec_path = (root / args.spec).resolve()
    errors, warnings = [], []
    try:
        doc = load_json(spec_path)
    except ValueError as exc:
        print(f"ERROR: {exc}")
        return 1
    ids = validate(doc, errors, warnings)
    md_files = sorted(root.glob("*需求功能清单.md"))
    if not md_files:
        msg = "no *需求功能清单.md found; cannot cross-check Markdown IDs"
        (errors if args.strict else warnings).append(msg)
    else:
        text = "\n".join(p.read_text(encoding="utf-8") for p in md_files)
        md_ids = set(REQ_MD_RE.findall(text))
        if md_ids != ids:
            missing_md = sorted(ids - md_ids)
            extra_md = sorted(md_ids - ids)
            if missing_md:
                errors.append(f"requirements missing from Markdown: {', '.join(missing_md)}")
            if extra_md:
                errors.append(f"Markdown contains unknown requirement IDs: {', '.join(extra_md)}")
    for w in warnings:
        print(f"WARN: {w}")
    for e in errors:
        print(f"ERROR: {e}")
    if errors:
        print(f"FAIL: {len(errors)} error(s) in {spec_path}")
        return 1
    print(f"OK: {len(ids)} requirement(s), {len(doc.get('assumptions', []))} assumption(s), "
          f"{len(doc.get('constraints', []))} constraint(s), {len(doc.get('open_questions', []))} open question(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
