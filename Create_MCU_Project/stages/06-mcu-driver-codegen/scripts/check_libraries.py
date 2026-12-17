#!/usr/bin/env python3
"""Check third-party pruning manifests against the project tree."""
from __future__ import annotations

import argparse
import json
from pathlib import Path


def load_json(path: Path):
    return json.loads(path.read_text(encoding="utf-8"))


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--project-root", default=".")
    args = parser.parse_args()
    root = Path(args.project_root).resolve()
    plan_path = root / "docs" / "codegen-plan.json"
    if not plan_path.exists():
        print("FAIL: missing docs/codegen-plan.json")
        return 1

    plan = load_json(plan_path)
    libraries = plan.get("libraries", [])
    if not isinstance(libraries, list):
        print("FAIL: codegen-plan.libraries must be an array")
        return 1
    if not libraries:
        print("OK: no third-party libraries declared")
        return 0

    errors = []
    validated_paths: set[str] = set()
    manifests: dict[str, object] = {}

    for i, lib in enumerate(libraries):
        if not isinstance(lib, dict):
            errors.append(f"libraries[{i}] must be an object")
            continue
        manifest_rel = lib.get("prune_manifest")
        if not isinstance(manifest_rel, str) or not manifest_rel.strip():
            errors.append(f"libraries[{i}].prune_manifest must be a non-empty path")
            continue
        manifest_path = root / manifest_rel
        if manifest_path not in manifests:
            if not manifest_path.exists():
                errors.append(f"missing library prune manifest: {manifest_rel}")
                continue
            manifests[manifest_path] = load_json(manifest_path)
        manifest = manifests[manifest_path]
        entries = manifest.get("libraries", [])
        if not isinstance(entries, list):
            errors.append(f"{manifest_rel}.libraries must be an array")
            continue

        lib_path = str(lib.get("path", "")).rstrip("/")
        matched = [
            e for e in entries
            if isinstance(e, dict)
            and isinstance(e.get("path"), str)
            and (e["path"] == lib_path or e["path"].startswith(lib_path + "/"))
        ]
        if not matched:
            errors.append(f"libraries[{i}].path={lib_path} has no prune manifest entry")
            continue
        for entry in matched:
            rel = entry.get("path")
            if not isinstance(rel, str) or rel in validated_paths:
                continue
            validated_paths.add(rel)
            declared_raw = entry.get("files_kept")
            if not isinstance(declared_raw, list) or not declared_raw:
                errors.append(f"{rel}: files_kept must be a non-empty array")
                continue
            declared = set(declared_raw)
            actual = {
                p.relative_to(root).as_posix()
                for p in (root / rel).rglob("*")
                if p.is_file()
            }
            extra = sorted(actual - declared)
            missing = sorted(declared - actual)
            if extra:
                errors.append(f"{rel}: undeclared files present: {extra[:8]}")
            if missing:
                errors.append(f"{rel}: declared files missing: {missing[:8]}")
            if len(declared_raw) != len(declared):
                errors.append(f"{rel}: files_kept contains duplicates")
            if not extra and not missing:
                print(f"OK: {entry.get('name', rel)} exactly {len(actual)} files")

    if errors:
        for error in errors:
            print(f"ERROR: {error}")
        print(f"FAIL: {len(errors)} library prune error(s)")
        return 1
    print("OK: third-party libraries exactly match their prune manifests")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
