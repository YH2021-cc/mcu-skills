#!/usr/bin/env python3
"""Validate specs/modules.json: IDs, references, dependency DAG and test coverage."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

MODULE_ID = re.compile(r"^M-\d{3}$")
SIG_ID = re.compile(r"^SIG-\d{3}$")
TEST_ID = re.compile(r"^T-\d{3}$")
APP_ID = re.compile(r"^APP-\d{3}$")
TEST_KINDS = {"unit", "integration", "fault"}


def load(path: Path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as exc:
        raise ValueError(f"missing file: {path}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON in {path}: {exc}") from exc


def nonempty(v):
    return isinstance(v, str) and bool(v.strip()) and not (v.strip().startswith("<") and v.strip().endswith(">"))


def validate(doc, errors, warnings, root):
    if doc.get("schema_version") != 1:
        errors.append("schema_version must be 1")
    if not nonempty(doc.get("system")):
        errors.append("system must be non-empty")

    modules = doc.get("modules")
    if not isinstance(modules, list) or not modules:
        errors.append("modules must be a non-empty array")
        modules = []
    module_ids = set()
    seq_by_id = {}
    depends = {}
    for i, mod in enumerate(modules):
        where = f"modules[{i}]"
        if not isinstance(mod, dict):
            errors.append(f"{where} must be an object")
            continue
        for key in ("id", "seq", "name", "hardware_id", "requirement_ids", "responsibility", "depends_on", "interfaces", "verification", "risks"):
            if key not in mod:
                errors.append(f"{where} missing {key}")
        mid = mod.get("id")
        if not isinstance(mid, str) or not MODULE_ID.match(mid):
            errors.append(f"{where}.id must match M-000")
            continue
        if mid in module_ids:
            errors.append(f"duplicate module id: {mid}")
        module_ids.add(mid)
        seq = mod.get("seq")
        if not isinstance(seq, int) or seq <= 0:
            errors.append(f"{mid}.seq must be a positive integer")
        else:
            seq_by_id[mid] = seq
        if not nonempty(mod.get("name")) or not nonempty(mod.get("responsibility")) or not nonempty(mod.get("verification")):
            errors.append(f"{mid} requires non-empty name/responsibility/verification")
        if not isinstance(mod.get("risks"), list) or any(not isinstance(x, str) or not x.strip() for x in mod["risks"]):
            errors.append(f"{mid}.risks must be a string array")
        for key in ("requirement_ids", "depends_on", "interfaces"):
            if not isinstance(mod.get(key), list) or any(not isinstance(x, str) for x in mod[key]):
                errors.append(f"{mid}.{key} must be a string array")
        depends[mid] = mod.get("depends_on", []) if isinstance(mod.get("depends_on"), list) else []

    # dependencies, duplication and order
    for mid, deps in depends.items():
        for dep in deps:
            if dep not in module_ids:
                errors.append(f"{mid} depends on unknown module {dep}")
            elif seq_by_id.get(dep, 0) >= seq_by_id.get(mid, 0):
                errors.append(f"{mid} (seq={seq_by_id.get(mid)}) must be after dependency {dep} (seq={seq_by_id.get(dep)})")
    # cycle detection
    state = {}
    def visit(node, stack):
        if state.get(node) == 1:
            errors.append("dependency cycle: " + " -> ".join(stack + [node]))
            return
        if state.get(node) == 2:
            return
        state[node] = 1
        for dep in depends.get(node, []):
            if dep in depends:
                visit(dep, stack + [node])
        state[node] = 2
    for mid in module_ids:
        if state.get(mid, 0) == 0:
            visit(mid, [])

    # interfaces
    interfaces = doc.get("interfaces")
    if not isinstance(interfaces, list):
        errors.append("interfaces must be an array")
        interfaces = []
    sig_ids = set()
    for i, sig in enumerate(interfaces):
        where = f"interfaces[{i}]"
        if not isinstance(sig, dict):
            errors.append(f"{where} must be an object")
            continue
        sid = sig.get("id")
        if not isinstance(sid, str) or not SIG_ID.match(sid):
            errors.append(f"{where}.id must match SIG-000")
        elif sid in sig_ids:
            errors.append(f"duplicate interface id: {sid}")
        else:
            sig_ids.add(sid)
        for key in ("name", "producer", "type", "unit", "range", "default", "invalid", "update", "owner", "concurrency"):
            if key not in sig:
                errors.append(f"{where} missing {key}")
        if not nonempty(sig.get("name")) or not nonempty(sig.get("type")) or not nonempty(sig.get("unit")):
            errors.append(f"{where} name/type/unit must be non-empty")
        if sig.get("producer") not in module_ids:
            errors.append(f"{where}.producer must reference a module ID")
        consumers = sig.get("consumers", [])
        if not isinstance(consumers, list) or any(x not in module_ids for x in consumers):
            errors.append(f"{where}.consumers must reference module IDs")
        rng = sig.get("range")
        if not isinstance(rng, dict) or "min" not in rng or "max" not in rng:
            errors.append(f"{where}.range must contain min and max")
        for key in ("default", "invalid", "update", "owner", "concurrency"):
            if not nonempty(sig.get(key)):
                errors.append(f"{where}.{key} must be non-empty")
        # module card interface list should point to real interface ids; checked after all ids known later

    # tests and application logic
    tests = doc.get("tests")
    if not isinstance(tests, list):
        errors.append("tests must be an array")
        tests = []
    test_ids = set()
    covered = set()
    for i, test in enumerate(tests):
        if not isinstance(test, dict):
            errors.append(f"tests[{i}] must be an object")
            continue
        tid = test.get("id")
        if not isinstance(tid, str) or not TEST_ID.match(tid):
            errors.append(f"tests[{i}].id must match T-000")
        elif tid in test_ids:
            errors.append(f"duplicate test id: {tid}")
        else:
            test_ids.add(tid)
        if test.get("module_id") not in module_ids:
            errors.append(f"tests[{i}].module_id must reference a module ID")
        else:
            covered.add(test["module_id"])
        if test.get("kind") not in TEST_KINDS:
            errors.append(f"tests[{i}].kind must be unit/integration/fault")
        if not nonempty(test.get("criterion")):
            errors.append(f"tests[{i}].criterion must be non-empty")
    for mid in sorted(module_ids - covered):
        errors.append(f"module {mid} has no test case")

    apps = doc.get("application_logic", [])
    if not isinstance(apps, list):
        errors.append("application_logic must be an array")
    else:
        app_ids = set()
        for i, app in enumerate(apps):
            if not isinstance(app, dict):
                errors.append(f"application_logic[{i}] must be an object")
                continue
            aid = app.get("id")
            if not isinstance(aid, str) or not APP_ID.match(aid):
                errors.append(f"application_logic[{i}].id must match APP-000")
            elif aid in app_ids:
                errors.append(f"duplicate application logic id: {aid}")
            else:
                app_ids.add(aid)
            for key in ("name", "owner", "requirement_ids", "acceptance"):
                if key not in app:
                    errors.append(f"application_logic[{i}] missing {key}")
            if not nonempty(app.get("name")) or not nonempty(app.get("acceptance")):
                errors.append(f"application_logic[{i}] name/acceptance must be non-empty")

    # Check module interface references after interface IDs are known.
    for mod in modules:
        if not isinstance(mod, dict):
            continue
        for sid in mod.get("interfaces", []) if isinstance(mod.get("interfaces"), list) else []:
            if sid not in sig_ids:
                errors.append(f"{mod.get('id')} references unknown interface {sid}")

    # Cross-check upstream sidecars when present.
    req_path = root / "specs/requirements.json"
    if req_path.exists():
        try:
            req = load(req_path)
            req_ids = {r.get("id") for r in req.get("requirements", []) if isinstance(r, dict)}
            for mod in modules:
                if isinstance(mod, dict):
                    for rid in mod.get("requirement_ids", []):
                        if rid not in req_ids:
                            errors.append(f"{mod.get('id')} references unknown requirement {rid}")
            app_list = apps if isinstance(apps, list) else []
            for app in app_list:
                if isinstance(app, dict):
                    for rid in app.get("requirement_ids", []):
                        if rid not in req_ids:
                            errors.append(f"{app.get('id')} references unknown requirement {rid}")
        except ValueError as exc:
            warnings.append(str(exc))
    else:
        warnings.append(f"requirements sidecar not found: {req_path}")

    bom_path = root / "specs/bom.json"
    if bom_path.exists():
        try:
            bom = load(bom_path)
            hw_ids = {it.get("id") for it in bom.get("items", []) if isinstance(it, dict)}
            for mod in modules:
                if isinstance(mod, dict) and mod.get("hardware_id") not in (None, "") and mod["hardware_id"] not in hw_ids:
                    errors.append(f"{mod.get('id')} references unknown hardware item {mod.get('hardware_id')}")
        except ValueError as exc:
            warnings.append(str(exc))
    else:
        warnings.append(f"bom sidecar not found: {bom_path}")
    return module_ids


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    parser.add_argument("--spec", default="specs/modules.json")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    errors, warnings = [], []
    try:
        doc = load((root / args.spec).resolve())
    except ValueError as exc:
        print(f"ERROR: {exc}")
        return 1
    ids = validate(doc, errors, warnings, root)
    md_files = sorted(root.glob("*功能拆解文档.md"))
    if not md_files:
        warnings.append("no *功能拆解文档.md found; cannot cross-check module IDs")
    else:
        text = "\n".join(p.read_text(encoding="utf-8") for p in md_files)
        md_ids = set(re.findall(r"\bM-\d{3}\b", text))
        if md_ids != ids:
            if ids - md_ids:
                errors.append(f"module IDs missing from Markdown: {', '.join(sorted(ids - md_ids))}")
            if md_ids - ids:
                errors.append(f"Markdown contains unknown module IDs: {', '.join(sorted(md_ids - ids))}")
    for w in warnings:
        print(f"WARN: {w}")
    for e in errors:
        print(f"ERROR: {e}")
    if errors:
        print(f"FAIL: {len(errors)} error(s)")
        return 1
    print(f"OK: {len(ids)} module(s), {len(doc.get('interfaces', []))} interface(s), {len(doc.get('tests', []))} test(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
