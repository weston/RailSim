import * as T from 'three';

// One shared tree for the close rows. The bare lower trunk opens
// the view under the canopy. Break up each tier of branches so
// the edge of the stand stays uneven against the sky.
export function cedarMesh() {
  const vertices = [],
    colors = [],
    faces = [];
  const sides = 9;
  function vertex(x, y, z, tint) {
    colors.push(...new T.Color(tint).toArray());
    return vertices.push(x, y, z) / 3 - 1;
  }
  function ring(radius, height, twist, needles = false) {
    const start = vertices.length / 3;
    const n = needles ? 2 * sides : sides;
    for (let k = 0; k < n; k++) {
      const a = (k * 2 * Math.PI) / n + twist;
      const gap = needles && k % 2;
      const r = radius * (gap ? 0.52 : 1 + 0.14 * Math.sin(7 * a));
      const z = height + (needles ? 0.036 * Math.sin(5 * a) + (gap ? 0.067 : 0) : 0);
      const bark = k % 2 ? 0x765b46 : 0x44362b;
      vertex(r * Math.cos(a), r * Math.sin(a), z, needles ? (gap ? 0x103d31 : 0x426639) : bark);
    }
    return start;
  }
  const base = ring(0.112, 0, 0);
  const foot = ring(0.044, 0.09, 0);
  const stem = ring(0.024, 0.65, 0);
  for (let i = 0; i < sides; i++) {
    const j = (i + 1) % sides;
    for (const [a, b] of [[base, foot], [foot, stem]])
      faces.push(a + i, a + j, b + i, a + j, b + j, b + i);
  }
  for (const [z, r, top] of [[0.34, 0.46, 0.65], [0.46, 0.49, 0.74], [0.58, 0.39, 0.83], [0.72, 0.29, 1]]) {
    const skirt = ring(r, z, z * 7, true);
    const shade = vertex(0, 0, z + 0.066, 0x0c201b);
    const tip = vertex(0, 0, top, 0x5a813f);
    for (let i = 0; i < 2 * sides; i++) {
      const j = (i + 1) % (2 * sides);
      faces.push(skirt + i, skirt + j, tip, skirt + j, skirt + i, shade);
    }
  }
  const tree = new T.BufferGeometry();
  tree.setAttribute('position', new T.Float32BufferAttribute(vertices, 3));
  tree.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  tree.setIndex(faces);
  tree.computeVertexNormals();
  return tree;
}

function cedar(f, random, h) {
  const width = h * (0.27 + random() * 0.12);
  const shade = random() < 0.5 ? 0xe2edda : 0xfff6e7;
  f.solid('sugi', 0, 0, 0, width, width, h, shade);
}

export function nearCedars(p) {
  const r = p.fork();
  for (const side of [-1, 1]) {
    for (let k = 0; k < 19; k++) {
      const s = 4 + 8.4 * k + r() * 2;
      // Leave a clearing around the timber yard and the wayside gate.
      if (side < 0 && (p.near('timberStacks', s, 13) || p.near('cedarLodge', s, 12))) continue;
      if (side > 0 && p.near('cedarSteps', s - 1, 25)) continue;
      const y = (side > 0 ? 14 : 17) + r() * 7;
      const h = 17 + r() * 11;
      const f = p.at(s, y * side, -1.55, r() * 6);
      cedar(f, r, h);
      f.tree(0, 0, 0, 2 + r() * 3, 2);
      const rear = p.at(s + 2.8, (y + 6) * side, -1.46);
      if (p.loop) rear.tree(-2, -side * 10, 0, 1.8 + k % 3, 2, k % 2 ? 4 : 0);
      rear.tree(0, 0, 0, 5 + (k % 4) * 1.26, 1, p.loop && k % 3 === 1 ? 2 : 0);
    }
  }
}

// Semboku. The stairs turn away from the line and pass between the
// trunks. The paths and the gate stay on the same bank on the return.
export function cedarSteps(p, s, side) {
  const f = p.at(s, side * 14.5, -1.12, side * 0.81);
  const r = p.fork();
  const stone = 0x817f75;
  f.box(-3.6, 0, 0.08, 6.64, 3.72, 0.17, 0x998f75);
  for (let j = 0; j < 32; j++) {
    const h = 0.26 + 0.146 * j;
    f.box(0.66 * j, 0, h / 2, 0.66, 3.71, h, j % 3 ? 0xa69e8b : 0x898779);
    if (j % 2 === 0) {
      for (const sign of [-1, 1]) {
        f.oval(0.66 * j, sign * 4.14, 0, 2.61, 3.04, h + 0.13, j % 3 ? 0x405327 : 0x6c7436);
        if (j && j % 6 === 0) cedar(f.offset(0.66 * j, sign * 4.86, 0, r() * 6), r, 25 + 5 * r());
      }
    }
  }
  for (const sign of [-1, 1]) {
    f.drum(4, sign * 2.83, 3.92, 0.37, 6.18, stone);
    f.drum(4, sign * 2.83, 1.27, 0.54, 1.24, 0x625f53);
    f.drum(4, sign * 2.83, 6.67, 0.46, 0.26, 0x555649);
  }
  f.box(4, 0, 5.68, 0.33, 8.25, 0.44, stone);
  f.axle(4, 0, 7.02, 0.41, 9.22, stone);
  f.box(4, 0, 6.25, 0.42, 0.36, 1.02, 0x57594e);
  f.box(19.15, 0, 6.47, 4.4, 5.15, 4.97, 0x714732);
  for (const dy of [-0.62, 0.62]) f.box(16.9, dy, 6.2, 0.23, 1.02, 2.98, 0x322c24);
  for (const sign of [-1, 1])
    f.beam(19, 0, 10.28, 19, sign * 4.1, 8.33, 7.33, 0x344745, 0.47);
}
