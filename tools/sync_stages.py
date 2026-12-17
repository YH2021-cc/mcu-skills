#!/usr/bin/env python3
"""Sync top-level stage skills into Create_MCU_Project/stages or check drift."""
from __future__ import annotations

import argparse
import hashlib
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MAPPING = {
    "mcu-requirement-analysis": "Create_MCU_Project/stages/01-mcu-requirement-analysis",
    "mcu-hardware-selection": "Create_MCU_Project/stages/02-mcu-hardware-selection",
    "mcu-functional-decomposition": "Create_MCU_Project/stages/03-mcu-functional-decomposition",
    "mcu-lvgl-ui-design": "Create_MCU_Project/stages/04-mcu-lvgl-ui-design",
    "mcu-hardware-building": "Create_MCU_Project/stages/05-mcu-hardware-building",
    "mcu-driver-codegen": "Create_MCU_Project/stages/06-mcu-driver-codegen",
}


def files(root: Path):
    return {p.relative_to(root).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
            for p in root.rglob("*") if p.is_file()}


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true", help="mirror source into stages")
    parser.add_argument("--check", action="store_true", help="only check drift (default)")
    args = parser.parse_args()
    if args.apply and args.check:
        parser.error("use either --apply or --check")

    drift = 0
    for source_rel, dest_rel in MAPPING.items():
        src = ROOT / source_rel
        dst = ROOT / dest_rel
        sf, df = files(src), files(dst)
        missing = sorted(sf.keys() - df.keys())
        extra = sorted(df.keys() - sf.keys())
        changed = sorted(k for k in sf.keys() & df.keys() if sf[k] != df[k])
        if missing or extra or changed:
            drift += 1
            print(f"DRIFT {source_rel} -> {dest_rel}: missing={len(missing)} extra={len(extra)} changed={len(changed)}")
            for label, items in (("missing", missing), ("extra", extra), ("changed", changed)):
                for item in items[:10]:
                    print(f"  {label}: {item}")
                if len(items) > 10:
                    print(f"  ... {len(items) - 10} more")
            if args.apply:
                shutil.rmtree(dst)
                shutil.copytree(src, dst)
                print(f"  SYNCED {dest_rel}")
        else:
            print(f"OK {source_rel} -> {dest_rel}")
    if args.apply:
        print("apply complete")
        return 0
    if drift:
        print(f"FAIL: {drift} stage(s) differ; run: python tools/sync_stages.py --apply")
        return 1
    print("OK: all stage copies match their source skills")
    return 0


if __name__ == "__main__":
    sys.exit(main())
