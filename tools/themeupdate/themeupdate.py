#!/usr/bin/env python3
"""Small Openbox theme normalizer used by the source bundle validation.

It accepts one or more themerc files and rewrites common legacy aliases while
preserving comments and unknown keys.  By default it prints the transformed
content to stdout; use --in-place to update files atomically.
"""

from __future__ import annotations

import argparse
from pathlib import Path
from tempfile import NamedTemporaryFile
from typing import Iterable

ALIASES = {
    "menu.items.active.text.color": "menu.items.active.text.color",
    "menu.items.active.disabled.text.color": "menu.items.active.disabled.text.color",
    "window.active.borderColor": "window.active.border.color",
    "window.inactive.borderColor": "window.inactive.border.color",
    "window.active.clientColor": "window.active.client.color",
    "window.inactive.clientColor": "window.inactive.client.color",
}

FONT_FLAGS = {
    "Bold": "bold",
    "Shadow": "shadow",
}


def normalize_line(line: str) -> str:
    stripped = line.strip()
    if not stripped or stripped.startswith(("#", "!")) or ":" not in line:
        return line

    key, value = line.split(":", 1)
    normalized_key = ALIASES.get(key.strip(), key.strip())
    normalized_value = value.rstrip("\n")

    for old, new in FONT_FLAGS.items():
        normalized_value = normalized_value.replace(old, new)

    return f"{normalized_key}: {normalized_value.strip()}\n"


def normalize_text(lines: Iterable[str]) -> str:
    return "".join(normalize_line(line) for line in lines)


def update_in_place(path: Path, text: str) -> None:
    with NamedTemporaryFile("w", encoding="utf-8", dir=str(path.parent), delete=False) as tmp:
        tmp.write(text)
        tmp_path = Path(tmp.name)
    tmp_path.replace(path)


def main() -> int:
    parser = argparse.ArgumentParser(description="Normalize Openbox theme files")
    parser.add_argument("files", nargs="+", type=Path, help="themerc files to read")
    parser.add_argument("--in-place", "-i", action="store_true", help="rewrite files in place")
    args = parser.parse_args()

    for path in args.files:
        text = normalize_text(path.read_text(encoding="utf-8", errors="replace").splitlines(True))
        if args.in_place:
            update_in_place(path, text)
        else:
            print(f"### {path}")
            print(text, end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
