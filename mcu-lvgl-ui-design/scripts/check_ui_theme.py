#!/usr/bin/env python3
"""Check a generated LVGL ui_theme for complete dual-theme colors and raw colors.

Usage:
  python check_ui_theme.py --theme-c ui/ui_theme.c --theme-h ui/ui_theme.h
  python check_ui_theme.py --theme-c ... --components-dir ui --report docs/ui/reviews/theme-check.md

The checker is generic: it reads the UI_COLOR_* enum and the
[UI_THEME_DARK]/[UI_THEME_LIGHT] palette in a project's ui_theme module.
It does not rewrite the design-token document.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

COLOR_NAME = re.compile(r"UI_COLOR_[A-Z0-9_]+")
PALETTE_ENTRY = re.compile(r"\[\s*(UI_COLOR_[A-Z0-9_]+)\s*\]\s*=\s*(0x[0-9A-Fa-f]+)U?")
RAW_PATTERNS = (
    ("lv_color_hex", re.compile(r"\blv_color_hex\s*\(")),
    ("lv_color_make", re.compile(r"\blv_color_make\s*\(")),
    ("LV_COLOR_MAKE", re.compile(r"\bLV_COLOR_MAKE\s*\(")),
    ("hex_color", re.compile(r"\b0x[0-9A-Fa-f]{6}\b")),
    ("theme_branch", re.compile(r"\bUI_THEME_(?:DARK|LIGHT)\b")),
)
SKIP_COMMENT_PREFIXES = ("*", "//", "/*", "*/")


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8-sig")


def parse_color_enum(header_text: str) -> list[str]:
    match = re.search(
        r"typedef\s+enum\s*\{(?P<body>.*?)\}\s*ui_color_id_t\s*;",
        header_text,
        re.S,
    )
    if not match:
        raise ValueError("cannot find ui_color_id_t enum in header")
    names: list[str] = []
    for name in COLOR_NAME.findall(match.group("body")):
        if name == "UI_COLOR_COUNT" or name in names:
            continue
        names.append(name)
    if not names:
        raise ValueError("ui_color_id_t enum has no UI_COLOR_* entries")
    return names


def parse_theme_palette(source: str, theme: str) -> dict[str, str]:
    match = re.search(
        r"\[\s*UI_THEME_" + theme + r"\s*\]\s*=\s*\{(?P<body>.*?)\n\s*\}",
        source,
        re.S,
    )
    if not match:
        raise ValueError(f"cannot find [UI_THEME_{theme}] palette block")
    return {
        name: value.lower()
        for name, value in PALETTE_ENTRY.findall(match.group("body"))
    }


def scan_raw_colors(components_dir: Path, theme_c: Path) -> list[str]:
    findings: list[str] = []
    for path in sorted(components_dir.rglob("*.c")):
        if path.resolve() == theme_c.resolve():
            continue
        if path.name.startswith("ui_theme"):
            continue
        try:
            lines = read_text(path).splitlines()
        except OSError as exc:
            findings.append(f"{path}: cannot read ({exc})")
            continue
        for lineno, line in enumerate(lines, 1):
            stripped = line.strip()
            if not stripped or stripped.startswith(SKIP_COMMENT_PREFIXES):
                continue
            for label, pattern in RAW_PATTERNS:
                if pattern.search(line):
                    findings.append(f"{path}:{lineno}: {label}: {stripped}")
    return findings


def build_report(
    theme_c: Path,
    theme_h: Path,
    components_dir: Path,
    colors: list[str],
    dark: dict[str, str],
    light: dict[str, str],
    raw_findings: list[str],
) -> tuple[str, bool]:
    missing: list[str] = []
    extra: list[str] = []
    color_set = set(colors)
    for theme_name, palette in (("DARK", dark), ("LIGHT", light)):
        for name in colors:
            if name not in palette:
                missing.append(f"missing UI_THEME_{theme_name}: {name}")
        for name in palette:
            if name not in color_set:
                extra.append(f"palette entry not in enum ({theme_name}): {name}")

    lines = [
        "# UI Theme Check",
        "",
        f"- Theme header: `{theme_h}`",
        f"- Theme source: `{theme_c}`",
        f"- Component directory: `{components_dir}`",
        f"- Color tokens: {len(colors)}",
        f"- Dark palette entries: {len(dark)}",
        f"- Light palette entries: {len(light)}",
        "",
        "## Color table",
        "",
        "| Color enum | Dark | Light |",
        "| --- | --- | --- |",
    ]
    for name in colors:
        lines.append(f"| `{name}` | `{dark.get(name, 'MISSING')}` | `{light.get(name, 'MISSING')}` |")
    lines.extend(["", "## Missing / extra", ""])
    if missing or extra:
        lines.extend(f"- {item}" for item in missing + extra)
    else:
        lines.append("- None")
    lines.extend(["", "## Raw color / theme-branch scan", ""])
    if raw_findings:
        lines.extend(f"- {item}" for item in raw_findings)
    else:
        lines.append("- None")
    lines.extend(
        [
            "",
            "## Result",
            "",
            "- **PASS**" if not (missing or extra or raw_findings) else "- **FAIL**",
            "",
            "Use this table to update `docs/ui/design-token-sync.md`; do not treat",
            "the code palette as a substitute for the design-token decisions.",
        ]
    )
    return "\n".join(lines) + "\n", not (missing or extra or raw_findings)


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--theme-c", type=Path, default=Path("ui/ui_theme.c"))
    parser.add_argument("--theme-h", type=Path, default=Path("ui/ui_theme.h"))
    parser.add_argument(
        "--components-dir",
        type=Path,
        default=None,
        help="directory to scan for ui_comp_*.c raw colors; default: theme C directory",
    )
    parser.add_argument("--report", type=Path, default=None, help="write Markdown report")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(sys.argv[1:] if argv is None else argv)
    try:
        header_text = read_text(args.theme_h)
        source_text = read_text(args.theme_c)
        colors = parse_color_enum(header_text)
        dark = parse_theme_palette(source_text, "DARK")
        light = parse_theme_palette(source_text, "LIGHT")
    except (OSError, ValueError) as exc:
        print(f"ui theme check: {exc}", file=sys.stderr)
        return 2

    components_dir = args.components_dir or args.theme_c.parent
    raw_findings = scan_raw_colors(components_dir, args.theme_c)
    report, ok = build_report(
        args.theme_c, args.theme_h, components_dir, colors, dark, light, raw_findings
    )
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(report, encoding="utf-8")
    print(report)
    print("ui theme check:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
