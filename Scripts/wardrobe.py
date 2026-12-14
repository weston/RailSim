"""Fit long-sleeved outfits and shoes to standing and seated poses offline."""
import json
import struct

import numpy as np
from PIL import Image


OUTFITS = ('male_elegantsuit01', 'male_casualsuit01', 'male_casualsuit05', 'male_casualsuit03')
# The same standing animation can move all four clothing meshes at runtime.
BONES = ['upperarm', 'lowerarm', 'hand', 'thigh', 'calf', 'foot']


def influence(source, count):
    data = json.loads((source/'weights.json').read_text())
    assert data['license'] == 'CC0'
    weights = np.zeros((count, 13))
    for tag, pairs in data['weights'].items():
        name, side = tag.split('_')[0], tag[-1]
        if name in ('pinky', 'index', 'ring', 'middle', 'thumb'):
            name = 'hand'
        if name == 'ball':
            name = 'foot'
        i = 1+BONES.index(name)*2+int(side == 'r') if name in BONES else 0
        for v, weight in pairs:
            weights[v, i] += weight
    return weights


def axis_rotation(a, b):
    """Rotate the rest axis a to pose b, preserving twist around the bone."""
    u, v = a/np.linalg.norm(a), b/np.linalg.norm(b)
    x, y, z = np.cross(u, v)
    skew = np.array([[0, -z, y], [z, 0, -x], [-y, x, 0]])
    return (np.eye(3) + skew + skew @ skew/(1+u.dot(v))) * np.linalg.norm(b)/np.linalg.norm(a)


def posing(index, human, groups, standing):
    def joint(name):
        return human[np.array(groups['joint-'+name])[:, :, 0]].mean(axis=(0, 1))

    base_hip = joint('pelvis')
    down = .824 if standing else 0.
    lift = np.array([0, 0, down])
    torso = np.array([-.043, 0, .073]) + lift
    scale = (.621-torso[2]+down)/(joint('neck')[2]-base_hip[2])
    transforms = [(base_hip, torso, np.diag([1.0, .90, scale]))]
    phone = index in (0, 3)
    for side, sign in [('l-', 1), ('r-', -1)]:
        shoulder, elbow, wrist, palm, hip, knee, ankle = (joint(side+k) for k in
            ('shoulder', 'elbow', 'hand', 'hand-3', 'upper-leg', 'knee', 'ankle'))
        root = (shoulder-base_hip) @ transforms[0][2] + torso
        top = root
        if standing:
            mid = np.array([-.068, .219*sign, .258])+lift
            end = np.array([.037, .235*sign, .018])+lift
            tips = end+[.003, .003*sign, -.038]
            upper = np.array([-.04, .09*sign, .892])
            lower = np.array([-.015, .098*sign, .484])
            heel = np.array([-.017, .096*sign, .081])
        else:
            mid = np.array([.008, sign*.181, .258])
            end = np.array([.234, sign*(.076 if phone else .098), .284 if phone else .192])
            tips = end+[.03, -.015*sign, .016 if phone else -.005]
            upper = np.array([-.046, .085*sign, .085])
            lower = np.array([.346, .085*sign, .066])
            heel = np.array([.324+sign*.029, .096*sign, -.444])
        for n, (a, b, p, q) in enumerate(((shoulder, elbow, top, mid), (elbow, wrist, mid, end),
                     (wrist, palm, end, tips), (hip, knee, upper, lower), (knee, ankle, lower, heel),
                     (ankle, ankle+[1, 0, 0], heel, heel+[1, 0, 0]))):
            idx = n*2+1+int(sign == -1)
            while len(transforms) <= idx:
                transforms.append(None)
            transforms[idx] = (a, p, axis_rotation(b-a, q-p))

    def pose(points, weights):
        w = np.maximum(weights, 0)
        w /= np.maximum(1e-5, w.sum(axis=1, keepdims=True))
        out = np.zeros_like(points)
        for i, (a, b, rotate) in enumerate(transforms):
            out += w[:, i:i+1] * ((points-a) @ rotate.T + b)
        if not standing:
            out[:, 0] = np.maximum(out[:, 0], -.145)
            out[:, 2] = np.where((out[:, 0]<.25) & (out[:, 2]<-.005), -.005, out[:, 2])
        return out

    return pose


def bake_style(index, base, uv, groups, weights, archive, atlas, attachment, image):
    factor = (.105 if index%2 == 0 else .108)

    def local(points):
        return points[:, [2, 0, 1]] * factor

    pos = local(base)
    hip = pos[np.array(groups['joint-pelvis'])[:, :, 0]].mean(axis=(0, 1))
    transforms = [posing(index, pos, groups, standing) for standing in (False, True)]
    vertices, faces = [], []

    def layer(points, tex, triangles, influence, kind):
        poses = [fn(points, influence) for fn in transforms]
        lut = {}
        for face in triangles:
            # Only use the hands from the character underneath the suit.
            if kind == 'hand' and any(influence[p, 5:7].sum() < .03 for p, _ in face):
                continue
            for p, t in face:
                key = (p, t)
                if key not in lut:
                    u, v = tex[t]
                    slot = np.argmax(influence[p])
                    if kind == 'shoe':
                        layer_id = 24+int(points[p, 1] < 0)
                    elif kind == 'hand':
                        layer_id = 26+int(points[p, 1] < 0)
                    elif 1 <= slot <= 6:
                        layer_id = 22+(slot % 2)
                    elif slot >= 7:
                        layer_id = 20+(slot % 2)
                    else:
                        layer_id = 19 if points[p, 2] > hip[2]+.154 else 18
                    coords = np.rint(np.concatenate([q[p] for q in poses])*14000).astype(int)
                    assert np.max(np.abs(coords))<28000
                    vertices.append(struct.pack('<6h2HB', *coords,
                        round((index%2+np.clip(u, 0., 1.))*32767),
                        round((index//2+1.-np.clip(v, 0., 1.))*32767), layer_id))
                    lut[key] = len(vertices)-1
                faces.append(lut[key])

    garment = OUTFITS[index]
    for name in (garment, 'shoes04'):
        v, tex, f, w = attachment(archive, base, 'clothes/'+name, weights)
        layer(local(v), tex, f, w, 'shoe' if name.startswith('shoes') else 'suit')
    layer(pos, uv, groups['body'], weights, 'hand')
    texture = image(archive, f'clothes/{garment}/{garment}_diffuse.png')
    texture = texture.resize((512, 512), Image.Resampling.LANCZOS)
    atlas.paste(texture, (index%2*512, index//2*512))
    print(garment, len(vertices), 'vertices,', len(faces)//3, 'triangles')
    return (struct.pack('<2I', len(vertices), len(faces)) + b''.join(vertices)
            + np.asarray(faces, '<u2').tobytes())


def tailor(root, src, styles, base, uv, groups, archive, apply, image, attachment):
    atlas = Image.new('RGB', (1024, 1024))
    w = influence(src, len(base))
    data = b''.join(bake_style(i, apply(base, sex, age), uv, groups, w, archive, atlas,
                               attachment, image) for i, (sex, age, _, _) in enumerate(styles))
    (root/'Art'/'Outfits.bin').write_bytes(b'DRW1'+data)
    atlas.save(root/'Art'/'Outfits.jpg', quality=90, optimize=True)
