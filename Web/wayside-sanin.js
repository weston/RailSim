import { house } from './wayside-town.js';
import { grove } from './wayside-farms.js';
import { block } from './wayside-rail.js';
import { circle } from './wayside-kit.js';

const scarlet = 0xd7441e,
  umber = 0x534636,
  steel = 0x556473,
  orange = 0xe68f25;
const stone = 0x938c84,
  glass = 0x284958,
  white = 0xefebdb,
  rope = 0x49443b;

export function limestone(p) {
  // Ikura's layered cliffs rise straight from the opposite bank, with
  // dark horizontal bedding and light slabs shed into the river.
  const side = -p.direction;
  for (let j = 0; j < 18; j++) {
    const f = p.at(4 + j * 8.73, side * (57 + p.random() * 4), -8, 0.44 * p.random() - 0.21);
    const h = 17 + p.random() * 23;
    const count = 3 + Math.floor(3 * p.random());
    for (let n = 0; n < count; n++) {
      const z = n / count;
      f.solid(
        'granite',
        0,
        side * z * 3,
        h * (z + 0.39 / count),
        5.63,
        10 + p.random() * 4,
        (h * 0.82) / count,
        [0x897f73, 0x9d9a8c, 0x797869, 0xb0b19b][(j * 3 + n) % 4],
      );
      if (n % 2) f.tree(0, side * (z * 3 - 12), h * z, 4 + p.random() * 5, 1);
    }
    f.tree(0, 0, h - 1, 12 + p.random() * 5, 1);
    const g = f.offset(0, -side * (13 + p.random() * 5), 0);
    g.solid('granite', 0, 0, 0, 2 + p.random() * 5, 3.41, 2.11 + p.random() * 5, 0xadaba1);
    g.oval(0, 0, 0.11, 4.71, 3.44, 0.21, 0xc5ded6);
  }
}
export function cave(p, s, side) {
  const f = p.at(s, side * 43, -8, side < 0 ? Math.PI : 0);
  // A small red footbridge crosses to the dark opening in the cliff.
  f.solid('granite', 0, 5, 8, 14.21, 7.19, 16.3, 0x959086);
  f.oval(0, -2.14, 9, 5, 2.68, 7.54, 0x212421);
  for (let j = 0; j <= 12; j++) {
    const a = (j * Math.PI) / 12;
    f.solid(
      'granite',
      5.47 * Math.cos(a),
      -3.39,
      8 + 8.26 * Math.sin(a),
      1.7,
      1.47,
      1.29,
      j % 2 ? 0xb3aba1 : stone,
    );
  }
  f.box(0, -17, 8.12, 4.59, 36, 0.57, steel);
  for (const d of [-1, 1]) {
    for (let i = 0; i < 12; i++) {
      const y = -34 + i * 2.61;
      f.box(d * 2.12, y, 9.19, 0.19, 0.17, 1.62, scarlet);
      const arch = (t) => 2.31 + 5.26 * (1 - ((t + 19) / 15.71) ** 2);
      f.beam(d * 1.91, y, arch(y), d * 1.91, y + 2.61, arch(y + 2.61), 0.54, scarlet, 0.81);
      f.box(d * 1.91, y, (arch(y) + 8.12) * 0.5, 0.42, 0.33, 8.12 - arch(y), scarlet);
    }
    f.box(d * 2.12, -18, 10, 0.23, 32, 0.31, scarlet);
  }
  for (let j = 0; j < 6; j++) f.oval(-7.4 + j * 3.1, -5, 0, 3.8, 4, 1.47, stone);
  for (const d of [-1, 1])
    for (let j = 0; j < 8; j++) f.tree(d * (9 + 9 * p.random()), -3, p.random() * 12, 5 + p.random() * 6, 2);
}
export function quarry(p) {
  const side = p.direction;
  for (let j = 0; j < 8; j++) {
    const f = p.at(10 + j * 20, side * 13, -1);
    f.box(0, 0, 0.72, 20.38, 1.43, 1.59, stone);
    for (let i = -1; i <= 1; i++) {
      const g = f.offset(i * 6, side * 56, 0, p.random() * 0.78);
      g.solid('granite', 0, 0, 0, 6, 10, 7 + 12 * p.random(), i ? 0xbab5a4 : 0xafa79d);
      g.solid('granite', 0, side * 22, 4, 9, 17, 12 + 20 * p.random(), i ? 0x98988b : 0xa59e91);
      g.tree(0, side * 29, 28, 9, 0);
    }
    f.oval(0, side * 11, 0, 7.34, 6.72, 3 + p.random() * 4, 0xaca797);
  }
}
export function conveyor(p, s, side) {
  const f = p.at(s, side * 44, -1);
  for (const k of [-1, 0, 1]) {
    const g = f.offset(k * 12, 0, 0);
    g.drum(0, 0, 13, 5.31, 23, 0xc7bb9a);
    g.drum(0, 0, 23, 5.41, 3.26, 0x951a21);
    g.drum(0, 0, 25.13, 5.56, 1.21, stone);
    g.drum(0, 0, 13, 5.44, 0.83, steel);
    for (const d of [-1, 1]) {
      g.box(d * 4, 0, 3, 1.27, 6.92, 6, stone);
      g.box(d * 0.67, -side * 5.61, 13.51, 0.19, 0.19, 27, orange);
    }
  }
  for (const d of [-1, 1]) {
    const a = f.offset(d * 68, 0, 0);
    a.box(0, 0, 4.91, 28, 22, 9.97, 0x856a51);
    a.box(0, 0, 6.62, 28.3, 22.31, 3.17, glass);
    a.box(0, 0, 10.26, 30, 24, 0.49, steel);
    f.beam(0, 0, 28, d * 68, 0, 11, 4.51, steel, 2.74);
    f.beam(0, 0, 29.33, d * 68, 0, 12.33, 4.82, 0x953a29, 0.53);
    for (let i = 2; i < 6; i++) {
      const x = 10 * i,
        height = 27 - x * 0.25;
      f.box(d * x, 0, height * 0.5, 0.57, 3.68, height, steel);
    }
  }
  p.plume(f.offset(0, 0, 28), 8, 4.71, 6.27);
}

export function hokuei(p) {
  for (let j = 0; j < 10; j++) {
    const f = p.at(j * 16 + 8, p.direction * 33, -1);
    f.solid('crop', 0, 0, 0, 16.42, 43, 0.78, j % 2 ? 0x81a148 : 0x60743b);
    f.tree(0, p.direction * 17, 0, 4 + p.random() * 3, 0);
    if (j % 5 === 1) house(p.at(j * 16 + 8, -p.direction * 35, -1), p.random, false);
    const g = p.at(j * 16 + 8, -p.direction * 17, -1);
    g.solid('crop', 0, 0, 0, 16.24, 15, 0.66, j % 2 ? 0xbd993b : 0x7c8f3a);
  }
  grove(p, -p.direction, 129);
  grove(p, p.direction, 114, true);
}

// Low horizontal pear trellises, bagged golden pears and picking ladders.
export function pears(p) {
  for (const side of [-1, 1]) {
    grove(p, side, 69);
    for (let j = 0; j < 16; j++) {
      const f = p.at(5 + j * 10, side * 10, -1);
      f.box(0, side * 17, 3.39, 0.13, 37, 0.14, steel);
      for (let k = 0; k < 4; k++) {
        const g = f.offset(0, side * (k * 9 + 2), 0);
        g.box(0, 0, 3.37, 10.58, 0.14, 0.12, steel);
        g.box(-3.43, 0, 1.81, 0.18, 0.19, 3.61, 0x938b78);
        g.box(0, 0, 1.47, 0.47, 0.44, 2.87, umber);
        g.oval(0, 0, 3.59, 4.91, 3.68, 0.78 + p.random() * 0.42, k % 2 ? 0x4a7028 : 0x627c32);
        for (const d of [-1, 1]) g.beam(0, 0, 1.27, d * 2.72, 0, 3.52, 0.24, umber);
        if (k === 0)
          for (let i = -4; i <= 4; i++) {
            g.oval(
              i * 0.89,
              -side * (2.81 - 0.087 * i * i),
              2.89 + p.random() * 0.49,
              0.27,
              0.25,
              0.29,
              i % 3 ? 0xe2cf50 : 0xf1dfad,
            );
          }
      }
    }
  }
}
export function pearStand(p, s, side) {
  const f = p.at(s, side * 46, -1);
  block(f, 15, 9, 1, 0xb69e76);
  for (const d of [-1, 1]) f.beam(0, 0, 6, 0, d * 5.39, 3.49, 17, 0xc63729, 0.43);
  for (let k = 0; k < 4; k++) {
    const g = p.at(s + k * 19 - 26, side * 8, -1);
    for (const d of [-1, 1]) g.beam(d * 0.79, 0, 0, d * 0.6, side * 1.65, 3.57, 0.13, orange);
    for (let i = 1; i < 7; i++) g.box(0, i * 0.22 * side, i * 0.46, 1.48, 0.26, 0.1, white);
    g.box(2.43, 0, 0.37, 1.86, 1.12, 0.83, orange);
    for (let n = -2; n <= 2; n++) g.oval(2.43 + n * 0.32, 0, 0.83, 0.21, 0.25, 0.21, 0xe6ce5a);
  }
}

// Low hummocks inland of the dunes. Slatted fences trap moving sand.
export function dunes(p) {
  const side = -p.direction;
  for (let i = 0; i < 10; i++) {
    const f = p.at(8 + 16 * i, side * 11, -1);
    f.box(0, side * 49, -0.05, 18, 105, 0.47, 0xc5a069);
    f.solid('dune', 0, side * 15, 0.11, 22, 13, 0.65 + p.random() * 2.78, 0xffffff);
    if (i % 2 === 1) f.solid('dune', 0, side * 69, 0.24, 53, 25, p.random() * 6 + 6, 0xffffff);
    for (let k = 0; k < 16; k++) {
      const x = p.random() * 16 - 8,
        y = side * (3 * p.random() - 1),
        h = 1 + p.random();
      f.tree(x, y, 0.18, h, 3, 4);
      if (k % 5 === 0) f.oval(x, y, 0.15, 2.7, 1.41, 0.44, 0x7c813a);
    }
    for (let k = 0; k < 2; k++) {
      const g = f.offset(k * 4, side * (6 + 19 * k), 0, p.random() * 0.14);
      g.box(0, 0, 0.91, 15.33, 0.13, 0.19, umber);
      g.box(0, 0, 1.41, 15.33, 0.13, 0.17, umber);
      for (let j = -4; j <= 4; j++) g.box(j * 1.83, 0, 0.82, 0.19, 0.26, 1.74, 0x826345);
    }
    if (i % 4 === 2) f.tree(0, side * 2.41, 0.27, 3 + p.random() * 4, 1);
    const g = p.at(i * 16 + 8, -side * 27, -0.99);
    g.solid('dune', 0, 7 * side, 0, 24 + p.random() * 8, 17, 3 + p.random() * 4, 0xffffff);
    for (let k = -3; k <= 3; k++) g.tree(2 * k, -side * 1.74, 0, 6 + p.random() * 6, 0);
  }
  grove(p, -side, 61, true);
}
export function strand(p, s, side) {
  const f = p.at(s, side * 97, -0.97);
  f.solid('dune', 0, 0, 0, 104, 49, 23, 0xffffff);
  f.solid('dune', -71, 55 * side, 0, 114, 58, 31, 0xffffff);
  f.solid('dune', 51, 66 * side, 0, 101, 58, 21, 0xffffff);
}
export function sandLift(p, s, side) {
  const f = p.at(s, side * 39, -1, -0.26);
  // A pair of single chairs run up to the overlook above the sand.
  const len = 106;
  for (const d of [-1, 1]) {
    const y = 3.68 * d;
    f.beam(-53, y, 7, 53, y, 17, 0.13, rope);
    for (let j = 0; j < 9; j++) {
      const x = -49 + j * 12;
      const g = f.offset(x, y, 7 + ((x + 53) * 10) / len);
      g.box(0, 0, -1.68, 0.12, 0.11, 3.46, rope);
      g.box(0, 0, -3.54, 1.69, 2.25, 0.22, j % 2 ? orange : 0x3594b6);
      g.box(-d * 0.68, 0, -3.11, 0.19, 2.12, 0.98, j % 2 ? orange : 0x3594b6);
    }
    for (const k of [-1, 1]) {
      const a = f.offset(k * 53, y, 0);
      a.box(0, 0, 6 + k * 2.5, 0.59, 0.57, 12 + k * 5, steel);
      a.box(0, 0, 12 + k * 5, 3.13, 2.43, 0.79, stone);
    }
  }
  for (const d of [-1, 1]) {
    const t = f.offset(d * 55, 0, 0);
    const h = d > 0 ? 13 : 3;
    t.box(0, 0, h * 0.5, 12, 13, h, stone);
    t.box(0, 0, h + 0.46, 13, 14, 0.91, white);
    t.box(0, 0, h + 5.41, 14, 14.8, 0.61, 0x256376);
    for (const k of [-1, 1])
      for (const l of [-1, 1]) t.box(k * 5.8, l * 6.52, h + 3, 0.41, 0.41, 5.41, steel);
  }
  f.box(0, 0, 6, 0.81, 0.76, 12.3, steel);
  f.box(0, 0, 11.75, 1.01, 9.41, 0.68, steel);
  for (let i = 0; i < 12; i++)
    f.tree(51 + p.random() * 6, 16 * side * Math.cos((i * circle) / 12), 0, 5 + p.random() * 6, 0);
}
