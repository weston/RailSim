// The Chubetsu-side gardens on the way into Asahikawa. The steel
// inspection roads stay on the north side. The two halves of the park
// use the surveyed water and grass banks on the south side.
import { depot } from './wayside-rail.js';

const cream = 0xfff9e9,
  charcoal = 0x191a22,
  green = 0x356333,
  spruce = 0x20512f,
  leaf = 0x669036,
  wood = 0x99583a;

function seats(f) {
  for (const x of [-1.19, 1.19]) f.box(x, 0, 0.35, 0.19, 0.82, 0.75, charcoal);
  for (let i = -2; i <= 2; ++i) f.box(0, 0.19 * i, 0.72, 3.47, 0.16, 0.13, wood);
  f.box(0, -0.48, 1.03, 3.47, 0.15, 0.73, wood);
}

function border(p, s, y, i) {
  const f = p.at(s, y, -0.94);
  const petals = [0xb965b4, 0xfbb356, 0xef7391, 0x8c81e1, cream];
  f.oval(0, 0, 0.14, 5.45, 2.09, 0.86, spruce);
  for (let j = 0; j < 9; j += p.compact ? 2 : 1) {
    const t = j / 8 - 0.5;
    const h = 1.14 - 1.48 * t * t;
    const a = t * 9.22,
      b = 0.61 * Math.sin(j * 2.35);
    f.oval(a, b, h - 0.38, 1.08, 1.11, 0.73, j % 2 ? green : leaf);
    f.oval(a, b, h + 0.32, 0.86, 0.78, 0.42, petals[(i + (j % 3 === 0 ? 1 : 0)) % 5]);
  }
}
export function mirrorPond(p, id, sections) {
  depot(p, id, sections);
  for (let j = 0; j < 10; j++) {
    const x = 8 + 16 * j;
    const f = p.at(x, -52, -0.94);
    f.tree(0, -9, 0, 8.2 + 3.7 * Math.cos(j * 7.3), 1);
    if (j % 3 === 1) seats(f);
    else border(p, x, -52, j);
    if (j % 2 === 0) f.tree(5, -20, -0.48, 12 + (j % 6), 0);
    // Leave the concrete steps visible between the plantings. The
    // lower beds sit on the waterline, the upper ones follow the bank.
    const low = p.water(x, -34);
    const high = p.at(x, -49, -0.94);
    if (j % 4 === 1) {
      for (let i = 0; i < 10; i++) {
        const step = low.offset(0, -i * 1.5 - 0.74, (i + 0.5) * 0.1 * (high.z - low.z));
        step.box(0, 0, -0.32, 11.7, 1.52, 1.33, 0xb7aea0);
      }
    } else {
      low.join(high, 14.71, 0x7a9242, 0.46);
      for (let i = -1; i <= 1; i++) {
        low.oval(i * 4.2, 0, 0.31, 2.6, 1.37, 0.98, i ? leaf : green);
        high.oval(i * 4.6, 2, 0.19, 2.94, 1.85, 1.38, i ? spruce : leaf);
      }
    }
  }
  if (sections[id + 1] === sections[id]) return;
  // A boardwalk steps down from the towpath to the shallow basin.
  const f = p.water(79, -19, 0, 0.43);
  for (const x of [-14, 14]) {
    const gate = p.at(79 + x, -9.42, -0.64);
    const bottom = f.offset(x, 0, 0);
    bottom.join(gate, 3, wood, 0.33);
    for (const side of [-1, 1]) {
      bottom.offset(1.41 * side, 0, 0.99).join(gate.offset(1.41 * side, 0, 0.99), 0.13, cream);
      gate.box(1.41 * side, 0, 0.47, 0.15, 0.14, 1.18, cream);
    }
  }
  f.box(0, -1.25, 0, 31.03, 2.59, 0.37, wood);
  for (let i = -5; i <= 5; i++) {
    f.drum(i * 3, 0, -0.31, 0.14, 2.83, cream);
    f.drum(i * 3, -2.5, -0.31, 0.14, 2.83, cream);
  }
  for (let i = 0; i < 6; i++) {
    const g = p.water(48 + 1.68 * i, -17 - 0.61 * i, -0.23);
    const r = i === 5 ? 1 : 0.65;
    g.oval(0, 0, 0.13 * r, 0.62 * r, 0.35 * r, 0.32 * r, i === 5 ? cream : 0xe2b96e);
    g.oval(0.39 * r, 0, 0.48 * r, 0.24 * r, 0.21 * r, 0.23 * r, i === 5 ? green : wood);
    g.oval(0.64 * r, 0, 0.46 * r, 0.18 * r, 0.16 * r, 0.09 * r, 0xf39b20);
  }
}

// The animal-shaped beds at the south entrance are enlarged to read
// through the windscreen. Faces and paws are smooth, with flowering
// foliage on the bodies. Tilt the adult down towards the cub.
function face(f, scale, coat, muzzle) {
  const spot = (x, y, z, w, d, h, color) =>
    f.oval(x * scale, y * scale, z * scale, w * scale, d * scale, h * scale, color);
  spot(0, 0, 0, 1.27, 1.03, 1.07, coat);
  for (const side of [-1, 1]) {
    spot(0.89 * side, 0, 0.82, 0.39, 0.32, 0.4, charcoal);
    spot(0.57 * side, 0.89, 0.16, 0.124, 0.11, 0.14, charcoal);
  }
  spot(0, 0.93, -0.2, 0.72, 0.56, 0.53, muzzle);
  spot(0, 1.4, 0.02, 0.31, 0.25, 0.21, charcoal);
}
function flowers(f, scale, tone) {
  for (let i = 0; i < 35; i += f.plot.compact ? 2 : 1) {
    const v = (i / 34) * 1.65 - 0.88;
    const a = 2.4 * i,
      r = Math.sqrt(1 - v * v);
    const x = 1.49 * scale * r * Math.cos(a),
      y = 1.31 * scale * r * Math.sin(a);
    const z = v * scale * 2.2;
    f.oval(x, y, z, 0.17 * scale, 0.17 * scale, 0.19 * scale, tone);
  }
}
export function topiary(p, s) {
  const f = p.at(s, -12.19, -0.87, 0.24);
  f.oval(0, 0, 0, 11.13, 4.27, 0.56, leaf);
  f.oval(1.57, -0.37, 2.54, 1.67, 1.46, 2.92, spruce);
  flowers(f.offset(1.57, -0.37, 2.49), 1.16, cream);
  face(f.offset(0.52, 0.06, 5.36, 0.81), 1.21, cream, 0xeadcc3);
  f.oval(-1.92, 0.34, 1.67, 1.11, 0.98, 1.66, green);
  flowers(f.offset(-1.92, 0.34, 1.67), 0.75, cream);
  face(f.offset(-1.61, 0.39, 3.24, -0.98), 0.78, cream, 0xeadcc3);
  for (const d of [-1, 1]) {
    f.oval(1.64 + d * 0.97, 0.43, 0.69, 0.76, 1.04, 0.43, cream);
    f.oval(-1.68 + d * 0.69, 0.93, 0.53, 0.5, 0.65, 0.36, cream);
  }
  const cub = f.offset(-7.36, 0.68, 0, 1.09);
  cub.oval(0, 0, 1.56, 1.32, 1.21, 1.94, 0x82923b);
  flowers(cub.offset(0, 0, 1.64), 0.88, 0xffab23);
  face(cub.offset(0, 0, 2.97), 0.91, 0x9a633e, cream);
  // A raised paw by the path, facing passengers leaving Asahikawa.
  const waving = p.at(s + 12, -17.36, -0.87, -1.21);
  waving.oval(0, 0, 0, 4.73, 3.99, 0.68, leaf);
  waving.oval(0, 0, 2.44, 1.69, 1.51, 2.55, 0x96603c);
  flowers(waving.offset(0, 0, 2.45), 1.17, 0xffab23);
  face(waving.offset(0, 0.13, 4.78), 1.31, 0x9a633e, cream);
  for (const side of [-1, 1]) {
    waving.oval(1.02 * side, 1.03, 0.88, 0.83, 1.02, 0.53, cream);
    const z = side < 0 ? 4.74 : 1.84;
    waving.beam(1.21 * side, 0.39, 3.15, 2.14 * side, 0.73, z, 0.96, 0x8e612d);
    waving.oval(2.14 * side, 0.73, z, 0.68, 0.54, 0.84, cream);
    waving.oval(2.14 * side, 1.21, z - 0.09, 0.39, 0.13, 0.42, 0x9a633e);
  }
  f.oval(-0.45, 1.08, 2.3, 1.05, 0.42, 0.45, cream);
  f.oval(0.76, 1.12, 3.48, 0.62, 0.49, 1.15, green);
}
export function kitasaito(p, id, sections) {
  depot(p, id, sections);
  for (let j = 0; j < 16; j++) {
    const x = 5 + 10 * j;
    const a = p.at(x - 5, -26 + 3 * Math.sin(0.05 * (x - 5)), -0.88);
    const b = p.at(x + 5, -26 + 3 * Math.sin(0.05 * (x + 5)), -0.88);
    a.join(b, 3.71, 0xe8d5b1, 0.17);
    const f = p.at(x, -42, -0.94);
    f.tree(0, 0, 0, 8 + 2 * Math.cos(x), j % 3 === 0 ? 0 : 1);
    f.tree(4, -14, 0, 11 + 3 * Math.sin(x), 0);
    if (j % 3 === 0) seats(f.offset(0, 10, 0));
    else border(p, x, -34, j + 2);
    if (!p.near('topiary', x, 20)) border(p, x, -13 + 1.6 * Math.sin(x * 0.08), j);
  }
}
