import { house } from './wayside-town.js';
import { circle } from './wayside-kit.js';
const leaf = 0x4e7838,
  grass = 0x768541,
  straw = 0xd6b568,
  timber = 0x775840,
  snow = 0xfaf6e3,
  red = 0xad3f32;

export function grove(p, side, start = 48, conifer = false) {
  const n = p.compact ? 47 : 80;
  for (let j = 0; j < n; j++) {
    const f = p.at(p.random() * 160, side * (start + p.random() * 48), -1.2);
    f.tree(0, 0, 0, 7 + p.random() * 13, conifer ? 0 : j % 3);
  }
}
export function windbreak(p, s, side) {
  for (let i = -5; i <= 5; i++) {
    const f = p.at(s + i * 5, side * (12.43 + p.random()), -0.99);
    f.tree(0, 0, 0, 15 + 4 * p.random(), 0);
  }
}

export function produce(p, kind) {
  const flower = kind === 'tulips';
  for (const side of [-1, 1]) {
    for (let j = 0; j < 10; j++) {
      const f = p.at(j * 16 + 8, side * 30, -0.94);
      const tone = flower
        ? [0xef3f4e, 0xfebe1c, 0xf8e5cd, 0xd13d77, 0xf0811f][(j + side + 7) % 5]
        : j % 2
          ? leaf
          : grass;
      f.box(0, 0, 0.01, 15.41, 37, 0.11, 0x86613f);
      for (let k = 0; k < 9; k++) {
        const x = (k - 4) * 1.59;
        f.box(x, 0, 0.28, 1.19, 37.1, 0.46, leaf);
        if (flower) {
          f.box(x, 0, 0.67, 1.13, 36.1, 0.28, tone);
          if (!p.compact || k % 2 === 0)
            for (let q = 0; q < 5; q++) {
              const a = x + 0.81 * (p.random() - 0.5),
                b = side * (-18.5 + 1.31 * p.random());
              f.drum(a, b, 0.41, 0.038, 0.85, leaf);
              f.oval(a, b, 0.86, 0.18, 0.19, 0.22, tone);
            }
        } else for (const d of [-1, 1]) f.beam(x + d * 0.32, 0, 0.26, x + d * 0.59, 0, 0.82, 37, tone, 0.22);
      }
    }
    grove(p, side, 91);
  }
}

export function polyhouse(p, s, side) {
  for (let j = 0; j < 6; j++) {
    const f = p.at(s + (j - 2.5) * 9.6, side * 69, -1);
    f.box(0, 0, 1.53, 7.51, 32, 3.21, 0xc4d2cd);
    f.oval(0, 0, 2.62, 3.78, 22.65, 1.97, snow);
    f.box(0, 0, 1.51, 3.27, 32.27, 2.96, 0x527076);
  }
}

export function orchard(p, kind) {
  const apple = kind === 'apples',
    r = p.random;
  for (const side of [-1, 1]) {
    for (let i = 0; i < 20; i++) {
      const f = p.at(4 + i * 8, side * 14, -1);
      for (let row = 0; row < (p.compact ? 2 : 4); row++) {
        const y = row * 8.4 * side;
        const h = 2.83 + r() * 0.75;
        f.drum(0, y, 1.46, 0.21, 3, timber);
        for (const d of [-1, 1]) f.beam(0, y, 1.42, d * 1.62, y, h, 0.17, timber);
        f.tree(0, y, 0, h * 1.79, 2, 3);
        f.tree(1.5, y, 0.29, h * 1.51, 1, 3);
        f.tree(-1.27, y, 0.39, h * 1.38, 1, 3);
        for (let j = 0; j < (row ? 2 : 9); j++) {
          const a = r() * circle;
          const x = 2.39 * Math.sin(a),
            dy = 2.29 * Math.cos(a);
          f.oval(
            x,
            y + dy,
            h + r() - 0.59,
            0.225,
            0.23,
            0.236,
            apple ? (j % 2 ? 0xe62221 : 0xb81c19) : 0xf6937f,
          );
        }
      }
    }
    grove(p, side, 81);
  }
}
export function orchardHouse(p, s, side) {
  house(p.at(s, side * 59, -1, side < 0 ? Math.PI : 0), p.random);
}

export function barn(f, color = red) {
  const cream = 0xeedcc6;
  f.box(0, 0, 3.86, 26, 14.79, 7.8, color);
  for (const sign of [-1, 1]) {
    f.beam(0, sign * 8.17, 7.8, 0, 0, 11.2, 27.6, 0x586465, 0.58);
    f.box(sign * 13, 0, 3.6, 0.29, 5.5, 7.2, cream);
    f.box(sign * 13.21, 0, 3.31, 0.3, 4.62, 6.64, 0x472e24);
    for (let i = -3; i <= 3; i++) f.box(i * 3.64, sign * 7.55, 4.57, 2.41, 0.22, 1.97, cream);
    for (let j = 0; j < 6; j++) f.box(sign * 13, 0, 8 + j * 0.55, 0.22, 14.1 - 2.36 * j, 0.66, color);
  }
  f.box(0, 0, 11.7, 5.5, 2, 1.79, cream);
}
export function silos(p, s, side) {
  const f = p.at(s, side * 39, -1, 0.22);
  barn(f);
  for (const x of [-19, -27]) {
    f.drum(x, 0, 8.49, 3.53, 17, 0xc1bcb1);
    for (let i = 0; i < 7; i++) f.drum(x, 0, 0.7 + 2.44 * i, 3.65, 0.24, 0x7d8486);
    f.oval(x, 0, 17, 3.58, 3.58, 3.85, red);
    f.drum(x + 3, 2, 10, 0.17, 20, 0xf0e8dc);
  }
}
export function hay(p, s, side) {
  for (let i = 0; i < 15; i++) {
    const f = p.at(s + p.random() * 52 - 26, side * (12 + 20 * p.random()), -0.94, p.random() * 2);
    f.oval(0, 0, 1.14, 1.36, 1.36, 1.27, straw);
    for (const d of [-1, 1]) f.oval(0, d * 0.51, 1.14, 1.27, 0.05, 1.18, timber);
  }
}
export function pasture(p) {
  const r = p.random;
  for (const side of [-1, 1]) {
    grove(p, side, 104, true);
    for (let j = 0; j < 20; j++) {
      const f = p.at(j * 8 + 4, side * 9, -0.91);
      f.box(-4, 0, 0.76, 0.18, 0.19, 1.54, 0xb1a48c);
      for (const z of [0.56, 1.29]) f.box(0, 0, z, 8.33, 0.12, 0.13, snow);
    }
    for (let j = 0; j < 13; j++) {
      const f = p.at(5 + r() * 150, side * (12 + r() * 10), -1, r() * circle);
      f.oval(0, 0, 1.27, 1.38, 0.51, 0.69, snow);
      f.oval(-0.67, 0, 1.41, 0.53, 0.58, 0.62, 0x1f252a);
      f.oval(0.21, 0.016, 1.41, 0.33, 0.57, 0.52, 0x272f36);
      f.oval(1.41, 0, 1.01, 0.52, 0.33, 0.43, 0x232930);
      f.oval(1.76, 0, 0.78, 0.21, 0.32, 0.17, 0xbf857f);
      for (const x of [-0.87, 0.91])
        for (const y of [-0.31, 0.31]) f.box(x, y, 0.56, 0.18, 0.2, 1.16, 0x474244);
    }
  }
}

export function cedars(p) {
  grove(p, p.direction, 13, true);
  grove(p, -p.direction, 39, true);
}
export function timberStacks(p, s, side) {
  const f = p.at(s, side * 16, -0.73);
  for (let stack = -1; stack <= 1; stack++) {
    for (let i = 0; i < 5; i++)
      for (let j = 0; j < 8 - i; j++) {
        const y = (j + i * 0.5) * 0.69;
        f.box(stack * 14, y, i * 0.59 + 0.29, 12.75, 0.63, 0.62, timber);
        for (const d of [-1, 1]) f.oval(stack * 14 + d * 6.44, y, i * 0.59 + 0.33, 0.07, 0.31, 0.31, straw);
      }
  }
}
export function autumn(p, side) {
  for (let k = 0; k < 30; k++) {
    const f = p.at(2.6 + k * 5.32, side * (8.8 + p.random() * 2), -1.72);
    const h = 7 + p.random() * 6;
    f.tree(0, 0, 0, h, k % 3 === 0 ? 1 : 2, k % 5 === 1 ? 4 : 2);
    f.tree(2, side * 1.29, 0.21, h * 0.83, 1, 2);
    f.tree(-1, 0, 0.19, 3.29, 3, k % 3 === 0 ? 3 : 2);
  }
}

export function blossoms(p, side) {
  for (let j = 0; j < 22; j++) {
    const f = p.at(3.7 + j * 7.21, side * (11.29 + p.random() * 1.37), -1);
    const h = 5.44 + p.random() * 2.2;
    f.beam(0, 0, 0, -0.44, 0, h * 0.61, 0.45, 0x4d352c);
    f.tree(0, 0, 0, h * 1.79, 2, 1);
    for (let i = 0; i < 4; i++) {
      const x = 1.98 * Math.cos(i * 2.4),
        y = 1.94 * Math.sin(i * 2.4),
        z = h + p.random();
      f.beam(-0.39, 0, h * 0.42, x, y, z - 2.04, 0.18, 0x593836);
      f.tree(x, y, z - 3.98, 6.9, 2, 1);
    }
  }
  if (side === -p.direction) grove(p, side, 68);
}
