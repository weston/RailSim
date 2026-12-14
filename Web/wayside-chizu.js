import { lit } from './wayside-light.js';
import { grove } from './wayside-farms.js';
import { house } from './wayside-town.js';
import { crag } from './wayside-land.js';
import { circle } from './wayside-kit.js';

const stone = 0x91908c,
  glass = 0x234152,
  wood = 0x6f4228,
  tile = 0x39383f;
const pink = 0xe22f78,
  red = 0xd6192b,
  white = 0xffeddf,
  metal = 0x766e6f;

// The concrete viaduct cuts across a small valley, well above the roofs.
export function chizuPiers(p) {
  for (const side of [-1, 1]) {
    const slope = p.at(80, side * 132, -11, 0.06);
    crag(slope, 101, 71, 56 + 27 * p.random());
    for (let i = 0; i < 10; i++) {
      const f = p.at(i * 16 + 8, side * 27, -10);
      f.box(0, 0, 0.02, 16.32, 40, 0.28, 0x7d903a);
      f.solid('crop', 0, 0, 0.16, 14.71, 35, 0.78, i % 2 ? 0x98a73c : 0xb99c49);
      f.box(0, side * 18, 0.21, 16.33, 0.71, 0.31, stone);
      f.tree(0, -side * 14, 0.1, 3 + p.random() * 5, 1);
      f.box(0, -side * 21, 9.62, 16.52, 0.42, 1.6, stone);
      f.box(0, -side * 21, 10.83, 16.52, 0.16, 0.14, metal);
      f.box(0, -side * 21, 10.58, 0.18, 0.18, 1.43, metal);
    }
  }
}
export function hillVillage(p, s, side) {
  for (const d of [-1, 1]) {
    for (let i = -5; i <= 5; i++) {
      const f = p.at(s + i * 16, d * side * 54, -10, Math.PI * (i % 2));
      house(f, p.random, false);
      f.tree(8, 2, 0, 8 + p.random() * 8, 0);
    }
  }
}
export function loveStation(p) {
  for (const side of [-1, 1]) {
    grove(p, side, 23, true);
    grove(p, side, 60, true);
    for (let i = 0; i < 16; i++) {
      const g = p.at(5 + i * 10, side * 11.58, -1);
      g.box(0, 0, 1.01, 10.42, 4.13, 2.09, stone);
      g.box(0, 0, 2.08, 10.48, 4.37, 0.24, 0xad9c8f);
      g.box(0, -side * 1.63, 2.24, 10.43, 0.38, 0.053, 0xedbe47);
      for (const h of [2.67, 3.46]) g.box(0, side * 2.17, h, 10.46, 0.12, 0.14, pink);
      for (const x of [-4, -2, 0, 2, 4]) g.box(x, side * 2.17, 2.88, 0.092, 0.14, 1.38, pink);
      if (i % 4 === 0) {
        g.box(0, side * 1.57, 4.78, 0.21, 0.26, 5.2, metal);
        g.box(0, side * 1.41, 7.22, 1.52, 0.86, 0.26, lit(white, 1.15, 0xffeed5));
      }
    }
  }
}

// The Koi-Yamagata shelters have open fronts, sloping canopies and a
// large heart on each end. Follow the outline twice to leave a pale rim.
function heart(f, r, color) {
  function at(t) {
    return [
      r * Math.sin(t) ** 3,
      (r * (13 * Math.cos(t) - 5 * Math.cos(2 * t) - 2 * Math.cos(3 * t) - Math.cos(4 * t))) / 16,
    ];
  }
  for (let i = 0; i < 24; i++) {
    const [x, z] = at((i * circle) / 24),
      [u, v] = at(((i + 1) * circle) / 24);
    f.beam(0, x, z, 0, u, v, r * 0.19, color, 0.15);
  }
}
export function koiShelters(p, s, side) {
  for (const sign of [-1, 1]) {
    const f = p.at(s + sign * 14, sign * side * 11.58, 1.19, sign * side < 0 ? Math.PI : 0);
    f.box(0, 2.11, 2.23, 18, 0.38, 4.68, pink);
    f.box(0, 1.78, 2.87, 12, 0.42, 1.92, lit(glass, 0.65, 0xffceb7));
    f.box(0, 1.42, 2.84, 5, 0.27, 1.68, pink);
    f.box(0, 0, 4.72, 19.23, 6.32, 0.52, pink);
    f.box(0, 0, 5, 19.44, 6.64, 0.24, tile);
    for (let j = -6; j <= 6; j++) f.box(1.43 * j, 0, 4.41, 0.23, 6.23, 0.26, white);
    for (const d of [-1, 1]) {
      const g = f.offset(d * 9, 0, 0);
      g.box(0, 0, 2.29, 0.29, 4.54, 4.61, pink);
      g.box(0, -2.18, 2.29, 0.31, 0.31, 4.61, white);
      heart(g.offset(d * 0.18, 0, 2.4), 1.78, white);
      heart(g.offset(d * 0.29, 0, 2.4), 1.57, lit(red, 0.52, 0xff1f51));
      g.box(-d * 4.66, 0.83, 0.76, 6, 1.14, 0.18, 0xffdb8f);
      g.box(-d * 4.66, 0.83, 0.37, 4, 0.56, 0.76, metal);
      g.box(-d * 4.66, 1.43, 1.28, 5.98, 0.14, 1.11, wood);
      f.box(d * 15, 4.61, 1.31, 0.27, 0.27, 3.51, pink);
      heart(f.offset(15 * d, 4.61, 2.39, 1.18), 2.44, pink);
    }
    for (const d of [-1, 1]) f.box(d * 5.76, -1.39, 4.27, 2.28, 0.44, 0.23, lit(white, 1.08, 0xffecd4));
    const g = f.offset(0, 7, -2.21);
    g.box(0, 0, 0.1, 41, 5, 0.19, pink);
    for (let i = 0; i < 9; i++) {
      g.box(i * 0.58, 0, 0.14 + i * 0.119, 0.62, 4, 0.31 + i * 0.23, stone);
      for (const d of [-1, 1]) g.box(i * 0.58, 2 * d, 1.59 + i * 0.23, 0.69, 0.13, 0.17, pink);
    }
  }
}
export function cedarTown(p) {
  for (const side of [-1, 1]) {
    grove(p, side, 81, true);
    for (let i = 0; i < 16; i++) {
      const g = p.at(i * 10 + 5, side * (58 + p.random() * 11), -1);
      for (let j = 0; j < 4; j++) g.tree(j * 2 - 3, 0, 0, 19 + p.random() * 12, 0);
      if (i % 3 === 1) house(p.at(i * 10 + 5, side * 36, -1), p.random, false);
    }
  }
}
export function ishitani(p, s, side) {
  const f = p.at(s, side * 20, -1, side < 0 ? Math.PI : 0);
  f.box(0, 0, 4.66, 41, 13, 9.41, wood);
  for (const d of [-1, 1]) {
    f.beam(0, d * 7.86, 9, 0, 0, 13, 45, tile, 0.46);
    f.beam(0, d * 9, 4.13, 0, d * 6.61, 5.63, 44, tile, 0.37);
    for (let k = 0; k < 2; k++) {
      f.box(0, d * 6.53, 2.83 + k * 4, 39.55, 0.31, 2.82, k ? white : glass);
      for (let j = -15; j <= 15; j++) f.box(j * 1.31, d * 6.73, 2.92 + k * 4, 0.23, 0.27, 3.94, wood);
    }
  }
  f.oval(0, -9.32, 4.58, 1.55, 1.54, 1.63, 0x495329);
  for (let j = 0; j < 6; j++) f.box(j * 1.24 - 3.15, -6.91, 2.43, 1.21, 0.23, 2.74, 0x1d405b);
}
