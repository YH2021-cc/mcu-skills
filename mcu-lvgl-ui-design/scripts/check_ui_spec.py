#!/usr/bin/env python3
"""Validate docs/ui/ui-spec.json and its screen-card / component/kits links."""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

COMP_ID = re.compile(r"^[a-z0-9_]+$")
EVENT_ID = re.compile(r"^evt_[a-z0-9_]+$")
BIND_ID = re.compile(r"^BIND-\d{3}$")


def load(path: Path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError as exc:
        raise ValueError(f"missing file: {path}") from exc
    except json.JSONDecodeError as exc:
        raise ValueError(f"invalid JSON in {path}: {exc}") from exc


def nonempty(v):
    return isinstance(v, str) and bool(v.strip()) and not (v.strip().startswith("<") and v.strip().endswith(">"))


def closure(components, start):
    seen = set()
    stack = [start]
    while stack:
        cid = stack.pop()
        if cid in seen:
            continue
        seen.add(cid)
        stack.extend(components[cid].get("dependencies", []))
    return seen


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    parser.add_argument("--spec", default="docs/ui/ui-spec.json")
    parser.add_argument("--kit-root", default=None, help="optional mcu UI kit root containing v8/v9")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    errors, warnings = [], []
    try:
        doc = load((root / args.spec).resolve())
    except ValueError as exc:
        print(f"ERROR: {exc}")
        return 1

    if doc.get("schema_version") != 1:
        errors.append("schema_version must be 1")
    if not nonempty(doc.get("system")):
        errors.append("system must be non-empty")
    lvgl_version = doc.get("lvgl_version")
    kit_version = doc.get("kit_version")
    if not isinstance(lvgl_version, str) or not re.match(r"^[89]\.", lvgl_version):
        errors.append("lvgl_version must start with 8. or 9.")
    if kit_version not in {"v8", "v9"}:
        errors.append("kit_version must be v8 or v9")
    if isinstance(lvgl_version, str) and isinstance(kit_version, str):
        expected = "v8" if lvgl_version.startswith("8.") else "v9"
        if kit_version != expected:
            errors.append(f"kit_version {kit_version} does not match lvgl_version {lvgl_version}")

    screens = doc.get("screens")
    if not isinstance(screens, list) or not screens:
        errors.append("screens must be a non-empty array")
        screens = []
    screen_ids = set()
    initials = 0
    for i, s in enumerate(screens):
        if not isinstance(s, dict):
            errors.append(f"screens[{i}] must be an object")
            continue
        sid = s.get("id")
        if not nonempty(sid):
            errors.append(f"screens[{i}].id must be non-empty")
        elif sid in screen_ids:
            errors.append(f"duplicate screen id: {sid}")
        else:
            screen_ids.add(sid)
        if not nonempty(s.get("name")):
            errors.append(f"screens[{i}].name must be non-empty")
        if s.get("initial") is True:
            initials += 1
        comps = s.get("components", [])
        if not isinstance(comps, list) or any(not isinstance(x, str) for x in comps):
            errors.append(f"screens[{i}].components must be a string array")
        states = s.get("states", [])
        if not isinstance(states, list) or any(not isinstance(x, str) for x in states):
            errors.append(f"screens[{i}].states must be a string array")
        events = s.get("events", [])
        if not isinstance(events, list) or any(not isinstance(x, str) for x in events):
            errors.append(f"screens[{i}].events must be a string array")
        for key in ("objects", "assets"):
            arr = s.get(key, [])
            if not isinstance(arr, list) or any(not isinstance(x, str) for x in arr):
                errors.append(f"screens[{i}].{key} must be a string array")
    if initials != 1:
        errors.append(f"exactly one screen must have initial: true (found {initials})")

    comps = doc.get("components")
    if not isinstance(comps, list):
        errors.append("components must be an array")
        comps = []
    comp_map = {}
    for i, c in enumerate(comps):
        if not isinstance(c, dict):
            errors.append(f"components[{i}] must be an object")
            continue
        cid = c.get("id")
        if not isinstance(cid, str) or not COMP_ID.match(cid):
            errors.append(f"components[{i}].id must be lower_snake_case")
            continue
        if cid in comp_map:
            errors.append(f"duplicate component id: {cid}")
            continue
        comp_map[cid] = c
        used = c.get("used_by", [])
        if not isinstance(used, list):
            errors.append(f"{cid}.used_by must be an array")
        else:
            for sid in used:
                if sid not in screen_ids:
                    errors.append(f"{cid}.used_by references unknown screen {sid}")
        deps = c.get("dependencies", [])
        if not isinstance(deps, list) or any(not isinstance(x, str) for x in deps):
            errors.append(f"{cid}.dependencies must be a string array")
    for cid, c in comp_map.items():
        for dep in c.get("dependencies", []):
            if dep not in comp_map:
                errors.append(f"{cid} depends on missing component {dep}")
    for s in screens:
        if isinstance(s, dict):
            for cid in s.get("components", []):
                if cid not in comp_map:
                    errors.append(f"screen {s.get('id')} references missing component {cid}")
    # Screen/component back-links must agree.
    by_screen = {sid: set() for sid in screen_ids}
    for s in screens:
        if isinstance(s, dict) and s.get("id") in by_screen:
            by_screen[s["id"]].update(s.get("components", []))
    for cid, c in comp_map.items():
        for sid in c.get("used_by", []):
            if sid in by_screen and cid not in by_screen[sid]:
                errors.append(f"{cid}.used_by says {sid}, but screen does not reference it")
    # Dependency closure must be present in components.
    for cid in comp_map:
        missing = closure(comp_map, cid) - set(comp_map)
        if missing:
            errors.append(f"{cid} dependency closure includes missing components: {', '.join(sorted(missing))}")

    events = doc.get("events", [])
    event_ids = set()
    if not isinstance(events, list):
        errors.append("events must be an array")
        events = []
    for i, e in enumerate(events):
        if not isinstance(e, dict):
            errors.append(f"events[{i}] must be an object")
            continue
        eid = e.get("id")
        if not isinstance(eid, str) or not EVENT_ID.match(eid):
            errors.append(f"events[{i}].id must match evt_*")
        elif eid in event_ids:
            errors.append(f"duplicate event id: {eid}")
        else:
            event_ids.add(eid)
        if e.get("screen_id") not in screen_ids:
            errors.append(f"events[{i}].screen_id must reference a screen")
        if e.get("consumer") not in {"app", "ui"}:
            errors.append(f"events[{i}].consumer must be app or ui")
        if not nonempty(e.get("type")) or not nonempty(e.get("source")):
            errors.append(f"events[{i}] needs type and source")
        if not isinstance(e.get("payload", []), list):
            errors.append(f"events[{i}].payload must be an array")
    for s in screens:
        if isinstance(s, dict):
            for eid in s.get("events", []):
                if eid not in event_ids:
                    errors.append(f"screen {s.get('id')} references missing event {eid}")

    bindings = doc.get("data_bindings", [])
    if not isinstance(bindings, list):
        errors.append("data_bindings must be an array")
        bindings = []
    binding_ids = set()
    for i, b in enumerate(bindings):
        if not isinstance(b, dict):
            errors.append(f"data_bindings[{i}] must be an object")
            continue
        bid = b.get("id")
        if not isinstance(bid, str) or not BIND_ID.match(bid):
            errors.append(f"data_bindings[{i}].id must match BIND-000")
        elif bid in binding_ids:
            errors.append(f"duplicate binding id: {bid}")
        else:
            binding_ids.add(bid)
        if b.get("screen_id") not in screen_ids:
            errors.append(f"data_bindings[{i}].screen_id must reference a screen")
        if b.get("mode") not in {"read", "command"}:
            errors.append(f"data_bindings[{i}].mode must be read or command")
        if not nonempty(b.get("control")):
            errors.append(f"data_bindings[{i}].control must be non-empty")

    mod_path = root / "specs/modules.json"
    if mod_path.exists():
        try:
            mod = load(mod_path)
            sig_ids = {x.get("id") for x in mod.get("interfaces", []) if isinstance(x, dict)}
            for b in bindings:
                if isinstance(b, dict) and b.get("source") not in sig_ids:
                    errors.append(f"{b.get('id')} references unknown SIG source {b.get('source')}")
        except ValueError as exc:
            warnings.append(str(exc))
    else:
        warnings.append(f"modules sidecar not found: {mod_path}")

    if args.kit_root:
        kit_root = Path(args.kit_root).resolve()
        kit_dir = kit_root / str(kit_version)
        for cid in sorted(comp_map):
            for ext in (".c", ".h"):
                if not (kit_dir / f"ui_comp_{cid}{ext}").exists():
                    errors.append(f"UI kit missing file for component {cid}: {kit_dir / ('ui_comp_' + cid + ext)}")

    for sid in sorted(screen_ids):
        card = root / "docs" / "ui" / "screens" / f"{sid}.md"
        if not card.exists():
            warnings.append(f"screen card missing: {card}")

    for w in warnings:
        print(f"WARN: {w}")
    for e in errors:
        print(f"ERROR: {e}")
    if errors:
        print(f"FAIL: {len(errors)} error(s)")
        return 1
    print(f"OK: {len(screens)} screen(s), {len(comp_map)} component(s), {len(event_ids)} event(s), {len(bindings)} binding(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
