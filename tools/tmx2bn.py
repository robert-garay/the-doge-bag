#!/usr/bin/env python3
"""Tiled .tmx → Butano regular-bg + collision/entity bins.

PR1 stub: succeed without writing anything when there are no .tmx files.
PR4 replaces this with the full contract in docs/DESIGN.md.
Must stay idempotent: rewrite outputs only when inputs change.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", default="build", help="Butano BUILD dir")
    parser.add_argument("maps", nargs="?", default="maps", help="maps directory")
    args = parser.parse_args()

    maps_dir = Path(args.maps)
    if not maps_dir.exists():
        return 0

    tmx_files = sorted(maps_dir.glob("*.tmx"))
    if not tmx_files:
        return 0

    print(
        "tmx2bn.py: .tmx files present but converter is a PR1 stub; "
        "implement in PR4: " + ", ".join(p.name for p in tmx_files),
        file=sys.stderr,
    )
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
