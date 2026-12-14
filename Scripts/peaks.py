"""Pack nine short-ride skyline details from Mapzen Terrarium, zoom 11.

See Art/SOURCES.md for the source, license, summit coordinates and command.
Only elevation samples are shipped. The train stays in one local metric frame.
"""
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
from math import asinh, pi, radians, tan
from pathlib import Path
from struct import pack

from highlands import tile

CACHE = Path("BuildLocal/summits")
SIZE = 256
LEVEL = 11
# Label, longitude, latitude, approximate height for validating each crop.
CENTRES = (
    ("rishiri", 141.242, 45.179, 1721),
    ("komagatake", 140.677, 42.063, 1131),
    ("hakkoda", 140.877, 40.659, 1585),
    ("iwate", 141.001, 39.853, 2038),
    ("asama", 138.523, 36.406, 2568),
    ("yatsugatake", 138.373, 35.968, 2899),
    ("ibuki", 136.406, 35.418, 1377),
    ("daisen", 133.549, 35.368, 1729),
    ("sakurajima", 130.659, 31.577, 1117),
)


def origin(lon, lat):
    world = 256 << LEVEL
    x = (lon + 180) / 360
    y = (1 - asinh(tan(radians(lat))) / pi) / 2
    return round(x*world)-SIZE//2, round(y*world)-SIZE//2


def crop(centre):
    label, lon, lat, expected = centre
    x, y = origin(lon, lat)
    # Most crops straddle a tile seam on each axis.
    images = {(u, v): tile((u, v), (x // 256, y // 256), LEVEL, CACHE)
              for u in range(2) for v in range(2)}
    data = bytearray()
    for j in range(y % 256, y % 256 + SIZE):
        for i in range(x % 256, x % 256 + SIZE):
            h = images[i//256, j//256][j % 256][i % 256]
            data.append(min(255, (h + 6)//12))
    if abs(max(data)*12 - expected) > 140:
        raise ValueError(f"{label} unexpected peak {max(data)*12}")
    return pack("<12sII", label.encode("ascii"), x, y) + data


def main():
    CACHE.mkdir(exist_ok=True, parents=True)
    with ThreadPoolExecutor(max_workers=4) as pool:
        data = b"DRP1" + b"".join(pool.map(crop, CENTRES))
    Path("Art/Peaks.bin").write_bytes(data)
    print(len(data), sha256(data).hexdigest())


if __name__ == "__main__":
    main()
