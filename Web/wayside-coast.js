import { lit } from './wayside-light.js';
// Small vessels sit on the waterline with visible rubbing strakes,
// a wheelhouse and spars.
const rock = 0x77736a,
  foam = 0xe8eee8,
  slate = 0x4c595e,
  steel = 0x9bafaf,
  red = 0xc83427,
  indigo = 0x1e4050;

export function seaRocks(p, s, side) {
  const r = p.random;
  for (let i = 0; i < 19; i++) {
    const f = p.water(s + r() * 64 - 32, side * (19 + r() * 43));
    const size = 1.4 + 5 * r();
    f.oval(0, 0, -0.01, size * 1.4, size * 1.09, 0.37, foam);
    f.oval(0, 0, -0.31, size, size * 0.83, size * (0.8 + r()), i % 2 ? slate : rock);
  }
}
export function beacon(p, s, side) {
  const f = p.water(s, side * 37);
  f.oval(0, 0, 0, 17, 12, 9, rock);
  f.drum(0, 0, 7.55, 5.21, 3.6, steel);
  for (let i = 0; i < 5; i++)
    f.drum(0, 0, 11 + i * 3.72, 3.18 - 0.215 * i, 3.78, i === 1 || i === 3 ? red : foam);
  f.drum(0, 0, 28.26, 3.4, 0.69, slate);
  f.drum(0, 0, 29.73, 1.93, 2.5, lit(indigo, 0.65, 0xffbb5e));
  f.drum(0, 0, 29.94, 1.97, 0.58, lit(0xffc442, 2.78, 0xffefac));
  f.drum(0, 0, 31.19, 2.43, 0.46, foam);
  f.oval(0, 0, 31.46, 2.22, 2.22, 1.58, red);
  f.drum(0, 0, 33, 0.095, 4.9, slate);
  for (let j = 0; j < 14; j++) {
    const a = (j * Math.PI) / 7;
    f.drum(Math.cos(a) * 3.16, Math.sin(a) * 3.16, 28.97, 0.076, 1.13, foam);
  }
  for (let i = 0; i < 18; i++) {
    const a = i * 2.39;
    f.oval(
      14 * Math.cos(a),
      11 * Math.sin(a),
      0.22,
      3 + p.random() * 2.4,
      3,
      6 * p.random(),
      i % 2 ? slate : rock,
    );
  }
}
export function fishingBoat(f, tone) {
  f.oval(0, 0, 0.69, 8.6, 2.34, 1.76, tone);
  f.box(0, 0, 1.65, 13.17, 4.18, 0.43, foam);
  f.box(2, 0, 2.96, 4.94, 3.81, 2.71, foam);
  f.box(2, 0, 3.59, 5, 3.94, 1.09, lit(indigo, 0.59, 0xffc77b));
  f.box(2, 0, 4.41, 5.71, 4.03, 0.3, steel);
  f.drum(-0.27, 0, 5.31, 0.14, 7.19, slate);
  f.box(-0.27, 0, 8.06, 0.24, 5, 0.14, slate);
  f.box(-0.27, 0, 8.98, 0.34, 0.31, 0.27, lit(foam, 2.19, 0xffe4c2));
  for (const d of [-1, 1]) {
    f.beam(-0.2, d, 4.43, -5.36, d * 3.22, 6.42, 0.127, steel);
    for (let i = 0; i < 4; i++) f.oval(-2 - i * 1.37, d * 2.03, 1.79, 0.49, 0.52, 0.48, 0xe76320);
  }
}
export function boats(p, s, side) {
  const f = p.water(s, side * 32);
  f.box(0, 0, 0.54, 53, 3.8, 1.77, rock);
  for (let i = -2; i <= 2; i++) {
    f.drum(i * 12, 0, 1.1, 0.32, 2.43, slate);
    const g = f.offset(i * 10, side * 9.63, 0, 1.19 * side);
    fishingBoat(g, [red, slate, 0x3d86a0, indigo, 0x367d7c][i + 2]);
  }
  f.box(0, -side * 9.57, 1.28, 2.91, 20, 0.75, steel);
}
export function breakwater(p, s, side) {
  const f = p.water(s, side * 68, 0.41);
  f.box(0, 0, 0.71, 105, 4.33, 3.65, rock);
  f.drum(-49, 0, 4.67, 1.14, 4.87, red);
  f.drum(-49, 0, 7.36, 1.41, 0.45, foam);
  for (let j = 0; j < 48; j++) {
    const g = f.offset(2.14 * j - 51, side * (2.26 + p.random() * 2.44), 1.41, p.random() * 3);
    for (let k = 0; k < 3; k++) {
      const a = (k * Math.PI * 2) / 3;
      g.beam(0, 0, 0.8, Math.cos(a) * 1.75, Math.sin(a) * 1.75, -0.89, 0.98, steel);
    }
    g.drum(0, 0, 1.43, 0.53, 1.51, steel);
  }
}
export function fishMarket(p, s, side) {
  boats(p, s, -side);
  const f = p.at(s, side * 33, -1);
  for (let j = -1; j <= 1; j++) {
    const g = f.offset(j * 20, 0, 0);
    for (const d of [-1, 1]) {
      g.beam(d * 10.1, 0, 6.13, 0, 0, 9.41, 26, 0x3b6e92, 0.56);
      for (let k = -2; k <= 2; k++) g.box(9.42 * d, k * 6, 3, 0.58, 0.52, 6.44, steel);
    }
    for (let i = -2; i <= 2; i++) {
      g.box(i * 2.92, 0, 3.67, 2.11, 22, 7.32, foam);
      g.box(i * 2.92, 0, 2.79, 2.3, 22.2, 5.61, slate);
      g.box(i * 2.92, -side * 11.18, 6.21, 1.75, 0.39, 0.27, lit(foam, 1.08, 0xcafffb));
      for (let k = 0; k < 4; k++)
        g.box(
          i * 2.9,
          -side * (14 + k * 1.2),
          0.86,
          2.59,
          1,
          1.74,
          [0x569fcb, 0xf3c55a, 0x457493][(i + k + 3) % 3],
        );
    }
  }
}

export function reedIsland(p, s, side) {
  for (let i = -1; i <= 1; i++) {
    const f = p.water(s + 36 * i, side * (i === 0 ? 45 : 84));
    f.oval(0, 0, 0.1, 24, 12, 2.32, 0x8f9f47);
    for (let j = 0; j < 63; j++) {
      const x = p.random() * 39 - 19.5,
        y = p.random() * 13 - 6.5;
      f.beam(x, y, 0.58, x + 0.7, y + 0.2, 2 + p.random() * 2.7, 0.52, j % 2 ? 0x768139 : 0xb19e4b);
      if (j % 11 === 2) f.tree(x, y, 1, 7 + p.random() * 3, 2);
    }
  }
}

export function sailboat(f, size = 1) {
  const h = size;
  f.oval(0, 0, 0, 6.2 * h, 1.87 * h, 1.45 * h, foam);
  f.box(0, 0, 0.91 * h, 8 * h, 2.46 * h, 0.66 * h, indigo);
  f.drum(1.03 * h, 0, 8.12 * h, 0.08 * h, 15.14 * h, steel);
  for (let i = 0; i < 16; i++) {
    const width = (16 - i) * 0.4 * h;
    f.box(h - width * 0.5, 0, (2.5 + 0.8 * i) * h, width, 0.16 * h, 0.81 * h, foam);
    f.box(
      h * 1.14 + width * 0.37,
      0,
      (2.45 + 0.68 * i) * h,
      width * 0.71,
      0.16 * h,
      0.71 * h,
      i < 2 ? red : foam,
    );
  }
}
export function regatta(p, s, side) {
  for (let i = -1; i <= 1; i++)
    sailboat(p.water(s + i * 43, side * (i === 0 ? 48 : 108 + i * 18), 0.19 + i * 0.49), i === 0 ? 1.4 : 1);
}

export function palm(f, h = 10) {
  const r = f.plot.random;
  f.beam(0, 0, -0.3, 0.68, 0, h, 0.41, 0x846247, 0.39);
  for (let i = 1; i < 11; i++) f.drum(0.06 * i, 0, (h * i) / 11, 0.29, 0.16, 0x664729);
  for (let j = 0; j < 11; j++) {
    const g = f.offset(0.68, 0, h, j * 2.4);
    const z = 0.5 + 1.06 * r(),
      length = 3.4 + r() * 1.51;
    const green = [0x427437, 0x647d32, 0x334d30][j % 3];
    g.beam(0, 0, 0, 1.67, 0, z, 0.39, green, 0.18);
    g.beam(1.44, 0, z, length, 0, z - 0.91 - r() * 1.21, 0.91, green, 0.16);
  }
}
