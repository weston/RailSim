import { nearCedars } from './wayside-sugi.js';
import { house } from './wayside-town.js';
import { circle } from './wayside-kit.js';
const leaf = 0x4e7838,
  grass = 0x768541,
  straw = 0xd6b568,
  timber = 0x775840,
  snow = 0xfaf6e3,
  red = 0xad3f32;

export function grove(p, side, start = 48, conifer = false) {
  const n = p.compact ? 47 : 80,
    r = p.fork();
  for (let j = 0; j < n; j++) {
    const f = p.at(r() * 160, side * (start + r() * 48), -1.2);
    f.tree(0, 0, 0, 7 + r() * 13, conifer ? 0 : j % 3);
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
      if (p.byRoad(j * 16 + 8, 8)) continue;
      // In front of the park the flower beds end at the footpath.
      const park = flower && side > 0 && p.near('tulipTower', j * 16 + 8, 34);
      const width = park ? 5 : 37;
      const f = p.at(j * 16 + 8, side * (11.5 + width / 2), -0.94);
      const tone = flower
        ? [0xef3f4e, 0xfebe1c, 0xf8e5cd, 0xd13d77, 0xf0811f][(j + side + 7) % 5]
        : j % 2
          ? leaf
          : grass;
      f.box(0, 0, 0.01, 15.41, width, 0.11, 0x86613f);
      for (let k = 0; k < 9; k++) {
        const x = (k - 4) * 1.59;
        f.box(x, 0, 0.28, 1.19, width + 0.1, 0.46, leaf);
        if (flower) {
          f.box(x, 0, 0.67, 1.13, width - 0.9, 0.28, tone);
          const r = p.fork();
          if (!p.compact || k % 2 === 0)
            for (let q = 0; q < 5; q++) {
              const a = x + 0.81 * (r() - 0.5),
                b = side * (-width / 2 + 1.31 * r());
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
  const apple = kind === 'apples';
  for (const side of [-1, 1]) {
    for (let i = 0; i < 20; i++) {
      const s = 4 + i * 8;
      if (apple && (side < 0 ? p.near('appleBarn', s, 36) : p.near('sannai', s, 32))) continue;
      const f = p.at(s, side * 14, -1),
        r = p.fork();
      for (let row = 0; row < (p.compact ? 2 : 4); row++) {
        if (apple && side > 0 && !row && p.near('appleBarn', s - 12, 16)) continue;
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
            0.134,
            0.137,
            0.142,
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
export function hay(p, s, side) {
  for (let i = 0; i < 15; i++) {
    const f = p.at(s + p.random() * 52 - 26, side * (12 + 20 * p.random()), -0.94, p.random() * 2);
    f.oval(0, 0, 1.14, 1.36, 1.36, 1.27, straw);
    for (const d of [-1, 1]) f.oval(0, d * 0.51, 1.14, 1.27, 0.05, 1.18, timber);
  }
}
export function cedars(p) {
  grove(p, 1, 40);
  grove(p, -1, 39);
  nearCedars(p);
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
    // On the gorge bank the ground drops fourteen metres. Root the
    // second row below the first instead of carrying both over the slope.
    const s = 2.6 + k * 5.32;
    const offset =
      !p.loop || side < 0 ? 0 : 7 * Math.min(1, Math.max(0, (309 - Math.abs(p.start + s - p.loop)) / 48));
    const f = p.at(s, side * (8.43 + offset + p.random() * 1.22), -1.72);
    const h = 7 + p.random() * 6;
    f.tree(0, 0, 0, h, k % 3 === 0 ? 1 : 2, k % 5 === 1 ? 4 : 2);
    f.tree(2, side * 1.29, side < 0 ? -1.5 : 0.21, h * 0.83, 1, 2);
    f.tree(-1, 0, 0.19, 3.29, 3, k % 3 === 0 ? 3 : 2);
  }
}

export function blossoms(p, side) {
  for (let j = 0; j < 22; j++) {
    // The near towpath ends ten metres from the outside rail. Keep its
    // cherry trunks on the paving and repeat the row on the far bank.
    const s = 3.7 + j * 7.21;
    const y = side > 0 ? 8.58 + p.random() * 0.63 : 11.29 + p.random() * 1.37;
    // Peel the tree line back behind the festival lane. The opening
    // follows both bends so the stalls show up from either approach.
    const terrace =
      side < 0 ? Math.max(0, Math.min(1, (119 - Math.abs(p.start + s - p.sight('festival'))) / 73)) : 0;
    const f = p.at(s, side * (y + 24 * terrace), -1);
    const h = 5.44 + p.random() * 2.2;
    if (side > 0) {
      const bank = p.at(s, 51, -1.3);
      bank.tree(0, 0, 0, h * 1.94, 2, 1);
      bank.tree(2, 3.7, 0, h * 1.9, 2, 1);
    }
    // The atlas includes its own trunk. Layer full rooted trees of
    // different heights instead of placing more trunks in mid-air.
    f.tree(0, 0, 0, h * 1.79, 2, 1);
    f.tree(2.64, side * 0.49, 0, h * 1.41, 2, 1);
    if (side < 0) f.tree(-2.41, -3.31, 0, h * 1.64, 2, 1);
  }
  if (side === -1) grove(p, side, 68);
}
