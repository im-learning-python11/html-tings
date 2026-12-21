#!/usr/bin/env python3
"""Safely inventory filenames embedded in the original BREW phone data files.

This is an inventory tool, not an extractor: the container layout is not yet
fully documented, so it deliberately does not guess resource offsets.
"""
from __future__ import annotations

import argparse
import re
import struct
from pathlib import Path

RESOURCE_NAME = re.compile(
    rb"[A-Za-z0-9_./ -]{2,100}\.(?:png|bmp|jpg|jpeg|lvl|txt|a3d|ani|m3d|wav|mid)",
    re.IGNORECASE,
)


def inventory(path: Path) -> None:
    data = path.read_bytes()
    print(f"\n{path.name}: {len(data):,} bytes")
    if len(data) >= 8:
        version = struct.unpack_from("<I", data, 0)[0]
        count = struct.unpack_from("<I", data, 4)[0]
        print(f"  first words: 0x{version:08x}, {count} (candidate entry count; unverified)")
    names = []
    seen = set()
    for match in RESOURCE_NAME.finditer(data):
        name = match.group().decode("ascii", errors="replace")
        if name not in seen:
            seen.add(name)
            names.append(name)
    print(f"  embedded resource-name strings: {len(names)}")
    for name in names:
        print(f"    {name}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("files", nargs="+", type=Path)
    args = parser.parse_args()
    for path in args.files:
        if not path.is_file():
            print(f"Missing: {path}")
            continue
        inventory(path)


if __name__ == "__main__":
    main()
