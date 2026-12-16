#!/usr/bin/env python3
"""Compare a PNG screenshot baseline directory with a current screenshot directory.

Usage:
  python compare_ui_screenshots.py --baseline docs/ui/baselines --current tmp/ui-shots \
      --report docs/ui/reviews/screenshot-diff.md --diff-dir tmp/ui-diff

Pillow is optional. Without it the script still reports missing/new files and
byte-hash differences; with Pillow it also reports changed pixel counts,
bounding boxes and writes side-by-side diff images when --diff-dir is given.
"""

from __future__ import annotations

import argparse
import hashlib
import sys
from pathlib import Path

try:
    from PIL import Image, ImageChops, ImageDraw, ImageFont, ImageStat
except ImportError:  # optional dependency
    Image = None
    ImageChops = None
    ImageDraw = None
    ImageFont = None
    ImageStat = None


def find_pngs(root: Path) -> dict[str, Path]:
    result: dict[str, Path] = {}
    if not root.exists():
        return result
    for path in sorted(root.rglob("*")):
        if path.is_file() and path.suffix.lower() == ".png":
            result[path.relative_to(root).as_posix()] = path
    return result


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def compare_images(
    baseline_path: Path, current_path: Path, threshold: int
) -> dict[str, object]:
    result: dict[str, object] = {
        "status": "changed",
        "size": "",
        "bbox": "",
        "changed_pixels": "",
        "mean": "",
        "diff_image": None,
    }
    if Image is None:
        return result
    with Image.open(baseline_path) as baseline_img, Image.open(current_path) as current_img:
        baseline = baseline_img.convert("RGB")
        current = current_img.convert("RGB")
        result["size"] = f"{baseline.width}x{baseline.height}"
        if baseline.size != current.size:
            result["status"] = "dimension"
            result["bbox"] = "n/a"
            return result
        diff = ImageChops.difference(baseline, current)
        gray = diff.convert("L")
        count = sum(1 for value in gray.getdata() if value > threshold)
        if count == 0:
            result["status"] = "same-visual"
            result["bbox"] = "-"
            result["changed_pixels"] = "0"
            result["mean"] = "0"
            return result
        mask = gray.point(lambda value: 255 if value > threshold else 0)
        bbox = mask.getbbox()
        mean = sum(ImageStat.Stat(diff).mean) / 3.0
        result["status"] = "changed"
        result["bbox"] = str(bbox) if bbox else "-"
        result["changed_pixels"] = str(count)
        result["mean"] = f"{mean:.2f}"
        result["diff_image"] = (baseline, current, gray, baseline.size)
    return result


def save_diff_side_by_side(result: dict[str, object], out_path: Path) -> None:
    data = result.get("diff_image")
    if not isinstance(data, tuple):
        return
    baseline, current, gray, _size = data
    width = baseline.width
    height = baseline.height
    canvas = Image.new("RGB", (width * 3 + 16, height + 24), (24, 26, 28))
    canvas.paste(baseline, (0, 24))
    canvas.paste(current, (width + 8, 24))
    canvas.paste(gray.convert("RGB"), (width * 2 + 16, 24))
    draw = ImageDraw.Draw(canvas)
    font = None
    try:
        font = ImageFont.load_default()
    except Exception:
        pass
    draw.text((4, 4), "baseline", fill=(220, 220, 220), font=font)
    draw.text((width + 12, 4), "current", fill=(220, 220, 220), font=font)
    draw.text((width * 2 + 20, 4), "diff", fill=(220, 220, 220), font=font)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    canvas.save(out_path)


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--baseline", type=Path, required=True)
    parser.add_argument("--current", type=Path, required=True)
    parser.add_argument("--report", type=Path, default=None)
    parser.add_argument("--diff-dir", type=Path, default=None)
    parser.add_argument("--threshold", type=int, default=0, help="0-255 grayscale threshold")
    parser.add_argument(
        "--fail-on-diff",
        action="store_true",
        help="exit non-zero for any change, visual change, dimension or missing file",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    baseline = find_pngs(args.baseline)
    current = find_pngs(args.current)
    names = sorted(set(baseline) | set(current))
    rows: list[dict[str, object]] = []
    problems = 0

    for name in names:
        if name not in baseline:
            problems += 1
            rows.append({"name": name, "status": "new", "size": "", "bbox": "",
                         "changed_pixels": "", "mean": ""})
            continue
        if name not in current:
            problems += 1
            rows.append({"name": name, "status": "missing", "size": "", "bbox": "",
                         "changed_pixels": "", "mean": ""})
            continue
        if sha256(baseline[name]) == sha256(current[name]):
            rows.append({"name": name, "status": "same", "size": "", "bbox": "",
                         "changed_pixels": "", "mean": ""})
            continue
        result = compare_images(baseline[name], current[name], args.threshold)
        if result["status"] == "changed":
            problems += 1
        elif result["status"] in ("dimension", "new", "missing"):
            problems += 1
        if args.diff_dir is not None and result["status"] != "same":
            save_diff_side_by_side(result, args.diff_dir / name)
        rows.append({"name": name, **result})

    lines = [
        "# UI Screenshot Diff",
        "",
        f"- Baseline: `{args.baseline}`",
        f"- Current: `{args.current}`",
        f"- Threshold: {args.threshold}",
        f"- Pillow: {'available' if Image is not None else 'not available (hash/missing checks only)'}",
        f"- Files compared: {len(names)}",
        f"- Differences: {problems}",
        "",
        "| File | Status | Size | Diff bbox | Changed px | Mean |",
        "| --- | --- | --- | --- | --- | --- |",
    ]
    for row in rows:
        lines.append(
            "| `{name}` | {status} | {size} | {bbox} | {changed_pixels} | {mean} |".format(**row)
        )
    lines.extend(
        [
            "",
            "Status meaning: `same` (byte-identical), `same-visual` (pixels equal within",
            "threshold), `changed` (pixel difference), `dimension` (size mismatch),",
            "`new` (only in current), `missing` (only in baseline).",
            "",
            "Review the diff images and update a baseline only after accepting the change.",
        ]
    )
    report = "\n".join(lines) + "\n"
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(report, encoding="utf-8")
    print(report)
    if args.fail_on_diff and problems:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
