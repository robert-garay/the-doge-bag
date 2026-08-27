#!/usr/bin/env python3
"""Scan a built .gba for a GBATEK SRAM save-type id.

Looks for SRAM_Vnnn (preferred) or SRAM_V113 (gpSP fallback) on a word
boundary. Prints the match and exits 0, or exits 1 if none is found.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

NEEDLES = (b"SRAM_Vnnn", b"SRAM_V113")


def find_ids(blob: bytes) -> list[tuple[int, bytes]]:
    hits: list[tuple[int, bytes]] = []
    for needle in NEEDLES:
        start = 0
        while True:
            idx = blob.find(needle, start)
            if idx < 0:
                break
            if idx % 4 == 0:
                hits.append((idx, needle))
            start = idx + 1
    return hits


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path, help="Path to the-doge-bag.gba")
    args = parser.parse_args()

    if not args.rom.is_file():
        print(f"missing rom: {args.rom}", file=sys.stderr)
        return 1

    blob = args.rom.read_bytes()
    hits = find_ids(blob)
    if not hits:
        print(f"no SRAM_Vnnn / SRAM_V113 string in {args.rom}", file=sys.stderr)
        return 1

    for offset, needle in hits:
        print(f"{args.rom}: found {needle.decode('ascii')} at 0x{offset:08X}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
