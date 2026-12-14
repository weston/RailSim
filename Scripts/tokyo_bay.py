"""Build the land-use and water layers for Tokyo Bay from MLIT's 50 m grid.
These are categorical geographic records. No aerial imagery or web tiles.
See Art/SOURCES.md for the reproduction environment and attribution.
"""

import struct
import numpy as np
import png
from scipy import ndimage
from railway_paths import source

tiles = {
    5339: "9aea4986bfd9bf18d8df60da72c7a54d72bb64d11862abf3067c4e2cb597621d",
    5340: "c5725b7379d5a311d68372a4e8ac0aad37114deeab4fdd67daad736fbdcd38ce",
    5239: "275c463750acefa45643c89de2c41e6099fcc87cb93894de3d395ffa9a82f71a",
    5439: "189f2d68f8337c0cd0b88e41f4bbb8cbca4d17cf467192a42cc285ade1bba6ba",
    5440: "40cd4df3daebb85f865be19ef1d7ecb1fde32aa018bee9020639435cc496f2ee",
}
# The mesh uses 8x8, 10x10, 10x10, 2x2 subdivisions in JIS X 0410.
# The output covers [139,140.5] east and [35.2,36.1] north.
W, H = 2400, 2160
region = np.zeros((H, W), dtype=np.uint16)
for tile, digest in tiles.items():
    with source(f"{tile}.zip", f"L03-b-c/L03-b-c-21/L03-b-c-21_{tile}-jgd2011_GML.zip", digest) as data:
        dbf = data.read(f"L03-b-c-21_{tile}.dbf")
    count, offset, size = struct.unpack_from("<IHH", dbf, 4)
    assert size == 26
    digits = np.frombuffer(dbf, dtype=np.uint8, count=count * size, offset=offset)
    codes = digits.reshape(count, size)[:, 5:17].astype(np.int32) - 48
    dx, dy = codes[:, 1:8:2] @ [200, 20, 2, 1], codes[:, 0:8:2] @ [200, 20, 2, 1]
    x = (tile % 100 - 39) * 1600 + dx
    y = H - 1 - ((tile // 100 - 53) * 1600 + 320 + dy)
    mask = (x >= 0) & (x < W) & (y >= 0) & (y < H)
    region[y[mask], x[mask]] = codes[mask, 8:12] @ [1000, 100, 10, 1]

# The one interior block omitted by the land inventory is open Tokyo Bay.
assert not np.any(region[1240:1440, 1400:1600])
region[1240:1440, 1400:1600] = 1500

# More detail in cities than in open fields. Roads are light, parks are
# green, ports cool-grey and sea depth is suggested by distance to land.
palette = {
    0: "000000",
    100: "c5dbaa",
    200: "d6dfad",
    500: "86bc96",
    600: "b7d1a1",
    700: "e7e6d6",
    701: "e7d8be",
    702: "c9d6d4",
    703: "eceadc",
    704: "e8e2cf",
    901: "fffffa",
    902: "c5c6bf",
    1000: "e8e6d6",
    1001: "dddace",
    1002: "e7e5d3",
    1003: "acd59d",
    1100: "7bbfc6",
    1400: "f7e4bc",
    1500: "256e89",
    1600: "afcd92",
    2000: "97dace",
    2001: "61bfbd",
    2002: "48a8b0",
    2003: "368ca0",
    2004: "2b7d94",
}
assert set(np.unique(region)).issubset(palette)
sea = region == 1500
offshore = ndimage.distance_transform_edt(sea)
for index, margin in enumerate((1.5, 4, 10, 24, 55)):
    region[sea & (offshore < margin)] = 2000 + index
    sea &= offshore >= margin

# Feather irregular tile boundaries into the country-scale relief map.
dist = ndimage.distance_transform_edt(np.pad(region != 0, 1))[1:-1, 1:-1]
digits = np.minimum(np.floor(dist / 5), 8).astype(np.uint8)
indices = np.zeros(max(palette) + 1, dtype=np.uint8)
colors = []
for j, (key, rgb) in enumerate(palette.items()):
    indices[key] = 9 * j
    colors.extend((*bytes.fromhex(rgb), round(255 * k / 8)) for k in range(9))
pixels = indices[region] + digits
pixels[digits == 0] = 0
with open("Art/Kanto.png", "wb") as file:
    png.Writer(W, H, palette=colors, compression=9).write(file, pixels)
