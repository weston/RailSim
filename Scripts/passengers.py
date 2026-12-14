"""Bake the CC0 everyday travellers used in close shots of a coach.

Read only head faces plus eye, brow and hair attachments. Skin albedo
is sampled directly at the retained vertices. The packaged material atlas
contains the cutout textures for hair and eyes. See Art/SOURCES.md.
"""
import hashlib
import io
from pathlib import Path
import struct
import subprocess
from zipfile import ZipFile

import numpy as np
from PIL import Image
from wardrobe import tailor

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / 'BuildLocal' / 'passengers'
COMMIT = '0bf1118c5918b60c6f86c7ad7f05fa3cf1012613'
MPFB = f'https://raw.githubusercontent.com/makehumancommunity/mpfb2/{COMMIT}/src/mpfb/data'
ASSETS = 'https://files.makehumancommunity.org/asset_packs/makehuman_system_assets/makehuman_system_assets_cc0.zip'
HASHES = {
    'weights.json': '9f4a773e74ce5ba08415b4f30070338e9f75bae5971b5075b10cd6b9caa58473',
    'system.zip': 'b542127a8e25547c7c29c19f2d1d2adb9a664c80396ecd694095dbc8028a0107',
    'base.obj': '8e761e6624b8f54536409135d1636da63b32486a90d4897f84e121d144f6fb4c',
    'asian-female-old.target.gz': 'b32b6d492ebf48cb26e11bf73bf979ba946316bf9e9f2ba291e0267a2846e3cf',
    'asian-female-young.target.gz': 'ee17da733288434e5b6fa120497f1fa6e72bf7faad5d694b0431d7275139170d',
    'asian-male-old.target.gz': '8f931e96529904375a442c77be0c31d60ace6c0461645ed7ab1a43a3c378a247',
    'asian-male-young.target.gz': '0928ed8b9f08f60afb9884cf9e9f33a939ed3a85d7f136de9ccc88a76981d6d7',
}
STYLES = (
    ('male', .12, 'short01', 'eyebrow004'),
    ('female', .04, 'bob02', 'eyebrow002'),
    ('male', .63, 'short03', 'eyebrow001'),
    ('female', .34, 'ponytail01', 'eyebrow003'),
)


def inputs():
    SRC.mkdir(exist_ok=True, parents=True)
    for name, digest in HASHES.items():
        path = SRC / name
        if not path.exists():
            directory = '3dobjs' if name == 'base.obj' else 'targets/macrodetails'
            url = ASSETS if name == 'system.zip' else f'{MPFB}/{directory}/{name}'
            if name == 'weights.json':
                url = f'{MPFB}/rigs/standard/weights.game_engine.json'
            subprocess.run(['curl', '-fsSL', '--retry', '3', url, '-o', str(path)], check=True)
        if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            raise ValueError(f'Unexpected source content for {name}')


def geometry(text):
    groups = {}
    vertex, uv = [], []
    face = groups.setdefault('default', [])
    for line in text.splitlines():
        s = line.split()
        if not s:
            continue
        if s[0] == 'v':
            vertex.append(s[1:4])
        if s[0] == 'vt':
            uv.append(s[1:3])
        if s[0] == 'g':
            face = groups.setdefault(s[1], [])
        if s[0] == 'f':
            indices = [tuple(int(i)-1 for i in a.split('/')[:2]) for a in s[1:]]
            for i in range(2, len(indices)):
                face.append([indices[0], indices[i-1], indices[i]])
    return np.array(vertex, float), np.array(uv, float), groups


def attachment(archive, base, name, weights=None):
    location = name + '/' + name.split('/')[-1]
    points, uv, groups = geometry(archive.read(location+'.obj').decode())
    scale = np.ones(3)
    influence = np.empty((len(points), weights.shape[1])) if weights is not None else None
    index = -1
    for line in archive.read(location+'.mhclo').decode().splitlines():
        s = line.split()
        if not s:
            continue
        if s[0] in ('x_scale', 'y_scale', 'z_scale'):
            a = 'xyz'.index(s[0][0])
            scale[a] = abs(base[int(s[1]), a]-base[int(s[2]), a])/float(s[3])
        if s[0] == 'verts':
            index = 0
        elif 0 <= index < len(points) and s[0].isdigit():
            if len(s) == 1:
                points[index] = base[int(s[0])]
                if weights is not None:
                    influence[index] = weights[int(s[0])]
            else:
                points[index] = np.asarray(s[3:6], float) @ base[np.asarray(s[:3], int)]
                points[index] += np.asarray(s[6:9], float)*scale
                if weights is not None:
                    influence[index] = np.asarray(s[3:6], float) @ weights[np.asarray(s[:3], int)]
            index += 1
    assert index == len(points)
    geometry_parts = points, uv, sum(groups.values(), [])
    return (*geometry_parts, influence) if weights is not None else geometry_parts


def apply(base, sex, age):
    out = base.copy()
    for factor, tag in ((age, 'old'), (1-age, 'young')):
        delta = np.loadtxt(SRC / f'asian-{sex}-{tag}.target.gz')
        out[delta[:, 0].astype(int)] += factor*delta[:, 1:]
    return out


def image(archive, name):
    return Image.open(io.BytesIO(archive.read(name))).convert('RGBA')


def head(index, archive, atlas, base, uvs, groups):
    sex, age, hair, brow = STYLES[index]
    human = apply(base, sex, age)
    eye = human[np.array(groups['joint-l-eye'])[:, :, 0]].mean(axis=(0, 1))
    eye[0] = 0
    # Coordinates in the game are metres, +X in the direction of travel.
    # Adult eye height varies separately with seated posture in the game.
    factor = .105 if sex == 'male' else .108

    def local(points):
        return (points-eye)[:, [2, 0, 1]]*factor + [.085, 0., .747]

    vertex, connections = [], []

    def append(points, uv, faces, layer, offset=None, albedo=None):
        pos = local(points)
        if layer == 2:
            # The chin and the top of the throat overlap in height. Keep the
            # full jaw and fit the base of the neck inside the jacket collar.
            x, y, z = pos.T
            neck = np.clip((.63-z)/.044, 0, 1)*np.clip((.061-x)/.019, 0, 1)
            neck = neck*neck*(3.-2.*neck)
            radius = .047-.018*np.clip((.582-z)/.044, 0, 1)
            reach = radius/np.maximum(np.hypot(x+.017, y), .016)
            x += (x+.017)*(reach-1)*neck
            y += y*(reach-1)*neck
            # Resting expression, with a slight lift at the mouth corners.
            smile = np.exp(-((x-.108)/.015)**2 - ((z-.674)/.013)**2
                           - ((np.abs(y)-.024)/.013)**2)
            z += .003*smile
        if layer == 14:
            # Relax the inward slope of the brows.
            pos[:, 2] += np.clip((.036-np.abs(pos[:, 1]))/.021, 0, 1)*.0035
        if layer == 15:
            if hair == 'ponytail01':
                low = np.clip((.759-pos[:, 2])/.045, 0, 1)
                pos[:, 0] = np.maximum(-.157+.065*low, pos[:, 0])
            if hair == 'short03':
                pos[:, 2] += .031*np.clip((pos[:, 0]-.02)*13, 0, 1)
        lut = {}
        for face in faces:
            if layer == 2 and any(pos[i][2] < .54 for i, tex in face):
                continue
            for i, tex in face:
                if (i, tex) not in lut:
                    u, v = uv[tex]
                    v = 1.-v
                    if albedo:
                        row = max(0, min(albedo.height-1, round(v*albedo.height)))
                        col = max(0, min(albedo.width-1, round(u*albedo.width)))
                        rgb = albedo.getpixel((col, row))[:3]
                        u, v = 0., 0.
                    else:
                        x, y, w = offset
                        u, v = (x+u*w)/atlas.width, (y+v*w)/atlas.height
                        rgb = (255, 255, 255)
                    a, b, c = np.rint(pos[i]*20000).astype(int)
                    assert -5600 < a < 4000 and abs(b) < 2400 and 7200 < c < 21000
                    entry = struct.pack('<3h2H4B', a, b, c, round(np.clip(u, 0, 1)*65535),
                                        round(np.clip(v, 0, 1)*65535), *rgb, layer)
                    lut[i, tex] = len(vertex)
                    vertex.append(entry)
                connections.append(lut[i, tex])

    group = 'young' if age < .3 else 'middleage'
    skin = next(k for k in archive.namelist()
                if k.startswith(f'skins/{group}_asian_{sex}/') and k.endswith('.png'))
    append(human, uvs, groups['body'], 2, albedo=image(archive, skin))
    maps = (
        ('eyes/low-poly', 'eyes/materials/brown_eye.png', (0, 768, 256), 13),
        (f'eyebrows/{brow}', f'eyebrows/{brow}/{brow}.png', (768, index*192, 192), 14),
        (f'hair/{hair}', f'hair/{hair}/{hair}_diffuse.png', (index%2*384, index//2*384, 384), 15)
    )
    for obj, path, place, layer in maps:
        x, y, width = place
        bitmap = image(archive, path).resize((width, width), Image.Resampling.LANCZOS)
        atlas.paste(bitmap, (x, y))
        append(*attachment(archive, human, obj), layer, place)
    print(hair, len(vertex), 'vertices,', len(connections)//3, 'triangles')
    return (struct.pack('<2I', len(vertex), len(connections)) + b''.join(vertex)
            + np.asarray(connections, '<u2').tobytes())


def bake():
    inputs()
    base, uv, groups = geometry((SRC/'base.obj').read_text())
    atlas = Image.new('RGBA', (1024, 1024))
    with ZipFile(SRC/'system.zip') as archive:
        data = b''.join(head(i, archive, atlas, base, uv, groups) for i in range(len(STYLES)))
        tailor(ROOT, SRC, STYLES, base, uv, groups, archive, apply, image, attachment)
    (ROOT / 'Art' / 'Commuters.bin').write_bytes(b'DRP1'+data)
    atlas.quantize(colors=256, method=Image.Quantize.FASTOCTREE).save(ROOT/'Art'/'Commuters.png', optimize=True)


if __name__ == '__main__':
    bake()
