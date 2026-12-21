#!/usr/bin/env python3
"""Validate a BioShock 3D BREW data package before conversion to 2DS assets.

Run:
  python tools/validate_package.py /path/to/278579

The index is authoritative for the expected data-file names and byte sizes.
This tool does not modify or extract the original files.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path


def read_index(path: Path) -> list[tuple[str, int]]:
    raw = path.read_text(encoding="ascii", errors="strict").splitlines()
    if not raw or raw[0].strip() != "INDX":
        raise ValueError(f"{path} does not start with INDX")

    entries: list[tuple[str, int]] = []
    lines = [line.strip() for line in raw[1:] if line.strip()]
    if len(lines) % 2:
        raise ValueError("Index must contain filename/size pairs")

    for name, size_text in zip(lines[0::2], lines[1::2]):
        if not re.fullmatch(r"bio\d+\.dat", name):
            raise ValueError(f"Unexpected data filename in index: {name!r}")
        if not re.fullmatch(r"\d{9}", size_text):
            raise ValueError(f"Invalid byte count for {name}: {size_text!r}")
        entries.append((name, int(size_text)))
    return entries


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("package_dir", type=Path)
    args = parser.parse_args()

    root = args.package_dir
    index = root / "bio3d.idx"
    if not index.is_file():
        print(f"MISSING: {index}")
        return 2

    try:
        entries = read_index(index)
    except (OSError, UnicodeError, ValueError) as exc:
        print(f"INVALID INDEX: {exc}")
        return 2

    missing = []
    mismatched = []
    print(f"Package: {root}")
    for name, expected_size in entries:
        file_path = root / name
        if not file_path.is_file():
            missing.append(name)
            print(f"MISSING  {name} (expected {expected_size:,} bytes)")
            continue
        actual_size = file_path.stat().st_size
        if actual_size != expected_size:
            mismatched.append(name)
            print(f"SIZE BAD {name}: {actual_size:,} bytes; expected {expected_size:,}")
        else:
            print(f"OK       {name} ({actual_size:,} bytes)")

    for name in ("bio3d.mod", "bio3d.sig"):
        if (root / name).is_file():
            print(f"FOUND    {name}")
        else:
            print(f"OPTIONAL {name} not present")

    if missing or mismatched:
        print(f"\nPackage incomplete: {len(missing)} missing, {len(mismatched)} size mismatch(es).")
        return 1
    print("\nAll indexed data archives are present and match their recorded sizes.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
