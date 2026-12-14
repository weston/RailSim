"""Bake a local 12-tile Terrarium grid around the Seto Inland Sea crossing.

The deck follows the game route. Heights at or below sea level are water.
Credits and reproduction notes are in Art/SOURCES.md.
"""
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
from pathlib import Path
from struct import pack

from highlands import tile

CACHE = Path('BuildLocal/inlet')
ORIGIN = (3569, 1629)
W, H = 3, 4


def fetch(coord):
    return tile(coord, ORIGIN, 12, CACHE, -128)


def main():
    CACHE.mkdir(exist_ok=True, parents=True)
    with ThreadPoolExecutor(max_workers=4) as pool:
        samples = list(pool.map(fetch, [(i, j) for j in range(H) for i in range(W)]))
    # Reuse the same metre-delta encoding as the highland grid. Reject
    # isolated elevation spikes by comparison with eight neighbours.
    data = bytearray(pack('<4s4H', b'DRM1', *ORIGIN, W*256, H*256))
    rows = [sum((samples[y//256*W+i][y%256] for i in range(W)), [])
            for y in range(H*256)]
    last = peak = sea = 0
    for y,row in enumerate(rows):
        for x, metres in enumerate(row):
            height = max(0, metres)
            if 0 < x < W*256-1 and 0 < y < H*256-1 and height > 0:
                median = sorted(rows[y-1][x-1:x+2]+row[x-1:x+2]+rows[y+1][x-1:x+2])[4]
                # Surveyed towers and shipping cranes can appear as sharp
                # isolated cones. Keep continuous ridges and low beaches.
                if height > median+21:
                    height = max(0,median)
                elif height > 9:
                    height = round((height*2+median)/3)
            peak = max(peak, height)
            sea += int(not height)
            if abs(height-last) <= 127:
                data.append(height-last+127)
            else:
                data.append(255)
                data.extend(pack('<H',height))
            last = height
    if not 120 < peak < 500 or sea < 100000:
        raise ValueError('Expected a shoreline, forested hills and open sea')
    output = Path('Art/Seto.bin')
    output.write_bytes(data)
    print(len(data),peak,sea,sha256(data).hexdigest())


if __name__ == '__main__':
    main()
