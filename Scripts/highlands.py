"""Pack the Mount Fuji and Hakone numerical elevation grid for the 3D horizon.

The game reads only local binary data. Uses the same public Mapzen Terrarium
release as elevation.py. Credits and reproduction steps are in Art/SOURCES.md.
"""
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
from pathlib import Path
import struct
import subprocess

import png


CACHE = Path("BuildLocal/highlands")
ORIGIN = (1811, 807)
WIDTH, HEIGHT = 5, 4


def tile(coord, origin=ORIGIN, zoom=11, cache=CACHE, minimum=0):
    i, j = coord
    x, y = origin[0] + i, origin[1] + j
    path = cache / f"{x}_{y}.png"
    if not path.exists():
        temp = path.with_suffix(".part")
        url = f"https://s3.amazonaws.com/elevation-tiles-prod/terrarium/{zoom}/{x}/{y}.png"
        subprocess.run(["curl", "-fsSL", "--retry", "3", url, "-o", str(temp)], check=True)
        temp.replace(path)
    w, h, rows, _ = png.Reader(filename=str(path)).asRGB8()
    if (w, h) != (256, 256):
        raise ValueError(f"Unexpected grid dimensions for {path}")
    return [[max(minimum, row[x] * 256 + row[x+1] - 32768)
             for x in range(0, 768, 3)] for row in rows]


def main():
    CACHE.mkdir(exist_ok=True, parents=True)
    coords = [(i, j) for j in range(HEIGHT) for i in range(WIDTH)]
    with ThreadPoolExecutor(max_workers=4) as pool:
        samples = list(pool.map(tile, coords))
    out = bytearray(struct.pack('<4s4H', b'DRM1', *ORIGIN, WIDTH * 256, HEIGHT * 256))
    last = peak = 0
    for y in range(256 * HEIGHT):
        for i in range(WIDTH):
            for metres in samples[y // 256 * WIDTH + i][y % 256]:
                delta = metres - last
                if abs(delta) <= 127:
                    out.append(delta + 127)
                else:
                    out.append(255)
                    out.extend(struct.pack('<H', metres))
                last = metres
                peak = max(peak, metres)
    if not 3600 < peak < 3800:
        raise ValueError(f"Unexpected maximum altitude {peak}")
    output = Path("Art/Highlands.bin")
    output.write_bytes(out)
    print(f"{len(out)} bytes, highest grid sample {peak}m, SHA-256 {sha256(out).hexdigest()}")


if __name__ == "__main__":
    main()
