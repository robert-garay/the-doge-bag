#!/usr/bin/env python3
"""Greybox Elon sprite + 512×256 test room (PR3). Grit-friendly 8bpp BMP."""
from __future__ import annotations

import struct
from pathlib import Path

GFX = Path(__file__).resolve().parents[1] / "graphics"


def write_bmp8(path: Path, width: int, height: int, px: list[list[int]],
               palette: list[tuple[int, int, int]]) -> None:
    pal = list(palette) + [(0, 0, 0)] * (256 - len(palette))
    stride = (width + 3) & ~3
    pixel_bytes = stride * height
    pixel_off = 14 + 40 + 256 * 4
    file_size = pixel_off + pixel_bytes
    out = bytearray()
    out += struct.pack("<2sIHHI", b"BM", file_size, 0, 0, pixel_off)
    out += struct.pack("<IiiHHIIiiII", 40, width, height, 1, 8, 0, pixel_bytes, 0, 0, 256, 0)
    for r, g, b in pal:
        out += struct.pack("<BBBB", b, g, r, 0)
    for y in range(height - 1, -1, -1):
        row = bytes(px[y]) + bytes(stride - width)
        out += row
    path.write_bytes(out)
    print(f"wrote {path} ({path.stat().st_size} bytes)")


def gen_elon() -> None:
    # 0 = transparent. Hair is the silhouette read.
    pal = [
        (255, 0, 255),
        (24, 16, 16),    # hair / shoes
        (232, 184, 136),  # face
        (16, 16, 24),    # suit
        (200, 48, 40),   # mouth
        (248, 248, 248),  # eye
    ]
    px = [[0] * 32 for _ in range(32)]

    def fill(x0, y0, x1, y1, c):
        for y in range(y0, y1):
            for x in range(x0, x1):
                px[y][x] = c

    fill(8, 2, 24, 12, 1)     # hair mass
    fill(9, 4, 14, 8, 1)      # left hair
    fill(18, 3, 24, 9, 1)     # right swoop
    fill(10, 8, 22, 18, 2)    # face
    px[11][13] = 5
    px[11][18] = 5
    fill(13, 15, 19, 16, 4)   # mouth
    fill(10, 18, 22, 30, 3)   # suit
    fill(10, 30, 16, 32, 1)   # L shoe
    fill(16, 30, 22, 32, 1)   # R shoe
    write_bmp8(GFX / "elon.bmp", 32, 32, px, pal)


def gen_test_room() -> None:
    pal = [
        (255, 0, 255),
        (48, 72, 104),    # sky
        (88, 72, 56),     # floor
        (32, 24, 24),     # pit
        (160, 136, 88),   # floor highlight
        (24, 32, 48),     # wall
        (248, 200, 72),   # gap marker
    ]
    w, h = 512, 256
    px = [[1] * w for _ in range(h)]
    # Floor row 11 (y=176..191) except gaps; dirt below.
    walk = set(range(12 * 16, 14 * 16))  # cols 12–13
    run = set(range(20 * 16, 23 * 16))   # cols 20–22
    for y in range(176, h):
        for x in range(w):
            if y < 192 and x in walk | run:
                px[y][x] = 3
            elif 0 <= x < 16 or w - 16 <= x < w:
                px[y][x] = 5
            elif y < 192:
                px[y][x] = 2 if (x // 16 + y // 16) % 2 == 0 else 4
            else:
                px[y][x] = 5
    for x in range(w):
        if x in walk:
            px[175][x] = 6  # walk-gap lip
        if x in run:
            px[175][x] = 6
    # Walls full height.
    for y in range(h):
        for x in range(16):
            px[y][x] = 5
            px[y][w - 1 - x] = 5
    write_bmp8(GFX / "test_room.bmp", w, h, px, pal)


if __name__ == "__main__":
    GFX.mkdir(exist_ok=True)
    gen_elon()
    gen_test_room()
