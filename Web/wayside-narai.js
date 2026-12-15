// Kiso no Ohashi at Narai. The timber arch lands on two masonry
// abutments. The span over the river has no intermediate piers.
import { lit } from './wayside-light.js';
import { grove } from './wayside-farms.js';

const iron = 0x485057;
const wood = 0xb66d30,
  cedar = 0xcc8542,
  braces = 0x7a4025,
  metal = 0x344352,
  stone = 0x948b7d;
const light = lit(0xffe4b8, 1.6, 0xffad41);
const half = 16.5;
const deck = (x) => 6.04 - 4.85 * (x / half) ** 2;

function stair(f, d) {
  for (let j = 0; j < 7; j++)
    f.box(d * (half + 0.27 + j * 0.5), 0, -2.3 - j * 0.2, 0.55, 5.62, 6.92, j % 2 ? stone : 0x867f72);
  for (const a of [-1, 1]) {
    const y = 2.63 * a;
    f.beam(d * half, y, 1.18, d * 20.06, y, -0.1, 0.49, stone, 0.53);
    f.beam(d * half, y, 2.59, d * 20.06, y, 1.31, 0.26, cedar, 0.25);
    f.box(d * 19.96, y, 0.54, 0.45, 0.45, 1.87, wood);
    f.box(d * 19.96, y, 1.57, 0.54, 0.54, 0.24, metal);
    f.box(d * 16.49, y, 1.84, 0.58, 0.58, 2.12, wood);
    f.box(d * 16.49, y, 3.01, 0.72, 0.72, 0.23, metal);
    f.box(d * 16.49, y, 2.71, 0.61, 0.61, 0.11, light);
  }
  f.box(17.62 * d, 0, -3.25, 3.24, 7.18, 7.79, stone);
  for (let j = 0; j < 5; j++)
    f.box(d * (16.07 + 0.01 * j), 0, 0.29 - j * 0.76, 0.34, 7.29, 0.69, j % 2 ? 0x766f66 : 0x87867c);
}

export function kisoArch(p, s) {
  const f = p.at(s, 28.8, -0.94, Math.PI / 2 - 0.12);
  const steps = 32;
  // Stack the walking surface and the lattice under the handrail
  // on the same joints so the posts meet even at the crest.
  for (let i = 0; i < steps; i++) {
    const x = (2 * half * i) / steps - half;
    const u = x + (2 * half) / steps;
    const h = deck(x), k = deck(u);
    f.beam(x, 0, h - 0.23, u, 0, k - 0.23, 5.56, i % 2 ? cedar : wood, 0.42);
    f.box(x, 0, h - 0.59, 0.29, 6.04, 0.42, braces);
    for (const d of [-1, 1]) {
      const y = 2.63 * d;
      for (const rise of [0.44, 0.92, 1.39])
        f.beam(x, y, h + rise, u, y, k + rise, 0.21, wood, rise > 1 ? 0.23 : 0.12);
      f.box(x, y, h + 0.62, 0.18, 0.24, 1.69, cedar);
      f.beam(x, y, h - 1.79, u, y, k - 1.79, 0.59, braces, 0.44);
      f.beam(x, y, h - 0.49, u, y, k - 1.62, 0.29, wood, 0.22);
      f.beam(u, y, k - 0.49, x, y, h - 1.62, 0.27, cedar, 0.21);
      if (!(i % 4)) {
        f.box(x, y, h + 0.78, 0.32, 0.34, 1.81, wood);
        f.box(x, y, h + 1.74, 0.39, 0.39, 0.17, metal);
        f.box(x, y + d * 0.33, h - 0.55, 0.42, 0.19, 0.15, light);
      }
    }
  }
  for (const d of [-1, 1]) stair(f, d);
}

// Maples on the far bank frame the last view from the old street.
function naraiBank(p) {
  grove(p, 1, 64, true);
  for (let j = 0; j < 14; j++) {
    const x = 5.9 + j * 11.38;
    if (p.near('kisoArch', x, 12)) continue;
    const h = 7.43 + p.random() * 4.8;
    const f = p.at(x, 51.35 + 5 * p.random(), -1.03);
    f.tree(0, 0, 0, h, 2, j % 3 ? 1 : 2);
    f.tree(3.35, 0, 0, h * 0.65, 2, 1);
    const water = p.water(x, 32 + p.random());
    water.oval(0, 0, 0.04, 1.4 + p.random(), 1.36, 0.47, stone);
    water.oval(3.13, 0.83, 0.15, 0.91, 0.77, 0.41, 0x777673);
    f.oval(0, -2.65, 0, 5.21, 2.86, 1.18, j % 3 ? 0x597433 : 0x7b8b34);
  }
}

// Narai's little water stations are open to the street. Recess the
// basin in a gap between two shop fronts and give it a roof of its own.
function well(f) {
  f.box(0, 0, 0.09, 8.86, 8.46, 0.29, stone);
  f.box(0, -2.47, 0.71, 5.11, 2.91, 1.21, 0x68635b);
  f.box(0, -2.47, 1.33, 4.61, 2.48, 0.1, 0x61b0c6);
  f.box(0, 0.48, 1.21, 0.33, 0.33, 2.47, braces);
  for (const d of [-1, 1]) {
    f.box(1.18 * d, -0.58, 2.17, 0.22, 2.25, 0.23, 0xb7a359);
    f.box(1.18 * d, -1.69, 1.72, 0.08, 0.08, 0.78, 0xb8f3fa);
    f.box(3.09 * d, 0, 3.52, 0.39, 9.41, 0.44, wood);
    for (const side of [-1, 1])
      f.box(3.09 * d, 3.53 * side, 1.93, 0.41, 0.39, 3.67, braces);
    f.beam(4.22 * d, 0, 3.66, 0, 0, 5.62, 10.93, iron, 0.42);
    f.box(0, 3.54 * d, 3.84, 7.28, 0.39, 0.42, cedar);
  }
  f.box(0, 0.45, 2.14, 3.04, 0.28, 0.19, braces);
  f.box(0, 0, 5.62, 0.52, 11.07, 0.45, metal);
  f.oval(2.51, -3.74, 2.97, 0.43, 0.43, 0.69, light);
  f.tree(-4.79, 3.62, 0, 7.86, 1, 2);
}

export function postTown(p, block, sections) {
  const river = sections[block] === 'narai';
  const timber = 0x593b27,
    clay = 0xc59263,
    r = p.random;
  for (const side of river ? [-1] : [-1, 1]) {
    const main = side === -1;
    for (let j = 0; j < 11; j++) {
      const s = 7.2 + j * 14.5;
      if (!main && (p.near('torii', s, 18) || p.near('kisoArch', s, 165))) continue;
      const f = p.at(s, side * (main ? 16.3 : 24.2), -1, side < 0 ? Math.PI : 0);
      const row = j + block * 3;
      if (main && row % 10 === 6) {
        well(f.offset(0, -1.53, 0));
        continue;
      }
      const h = r() > 0.23 ? 6.21 + (row % 4) * 0.24 : 3.92;
      const roof = [0x423d39, iron, 0x665043, 0x454952][row % 4];
      const wall = [0x774b32, timber, 0x98603c, 0x58352a, 0xcebea3][row % 5];
      f.box(0, 0, h * 0.5, 13.82, 10, h, wall);
      f.solid('attic', 0, 0, h + 1.06, 13.82, 10, 2.12, row % 4 ? wall : 0xe0d7c4);
      f.box(0, -5.1, 1.75, 12, 0.28, 3.13, 0x261e1a);
      for (const d of [-1, 1]) {
        f.beam(0, d * 6.44, h - 0.27, 0, 0, h + 2.16, 14.34, roof, 0.43);
        f.box(d * 6.36, -5.43, h * 0.49, 0.33, 0.39, h, clay);
        f.box(d * 6.39, -5.29, 0.24, 0.54, 0.66, 0.62, 0x978a7c);
      }
      if (h > 5) {
        // The second floor projects over the shutters below, as at Narai.
        f.box(0, -5.29, 3.67 + (h - 3.67) * 0.5, 13.72, 0.89, h - 3.54, wall);
        f.beam(0, -5.61, 4.11, 0, -7.16, 3.39, 13.7, roof, 0.3);
        f.box(0, -5.81, 5.14, 12, 0.24, 1.67, j % 4 ? lit(0xeadac1, 0.14, 0xffbb62) : 0xeadac1);
        for (let i = -9; i <= 9; i++) f.box(i * 0.63, -5.96, 5.17, 0.23, 0.27, 1.67, timber);
      }
      for (const d of [-1, 1]) {
        f.box(d * 3, -5.54, 1.83, 3.84, 0.29, 3.09, 0x99714f);
        for (let k = -3; k <= 3; k++) f.box(d * 3 + k * 0.53, -5.78, 1.72, 0.12, 0.23, 2.97, timber);
      }
      const tone = [0xa92f24, 0x283e60, 0x615b39][j % 3];
      for (let k = -1; k <= 1; k++) f.box(k * 0.59, -5.62, 2.51, 0.54, 0.14, 1.02, tone);
      if (row % 3 === 0) f.oval(5.59, -6, 2.47, 0.38, 0.42, 0.68, lit(0xe64a2b, 0.93, 0xff4819));
      f.box(0, -7.56, 0.11, 14.7, 0.51, 0.26, 0x77706b);
      if (!main) f.tree(0, -11, 0, 6 + 5 * r(), 1);
    }
    grove(p, side, 45, true);
  }
  if (river) naraiBank(p);
}
