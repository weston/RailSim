import { lit } from './wayside-light.js';
const timber = 0x76614d,
  pale = 0xf5ecd7,
  iron = 0x59605c;
const grape = [0x537627, 0x67962b, 0x8a9d34, 0x719337, 0x477627];

// The level fruit tables around Katsunuma sit above rows of bare trunks.
// Lower plots step down the basin side, leaving views across the canopies.
export function vineyard(p, side, sections) {
  const r = p.random,
    fruit = p.fork();
  for (let i = 0; i < 20; i++) {
    const f = p.at(i * 8 + 4, side * 23.7, -3.64, side < 0 ? Math.PI : 0);
    if (i === 7 || i === 15) {
      f.box(0, 1, 0, 6.8, 18, 0.12, 0xb2a385);
      if (i === (p.block % 2 ? 7 : 15)) harvest(f.offset(0, -4.65, 0, side * 0.34));
      continue;
    }
    const post = i % 2 === 0;
    for (let j = -1; j <= 1; j++) {
      const y = 1 + j * 5.9;
      f.box(0, y, 1, 0.16, 0.16, 2.25, timber);
      f.box(0, y, 2.18, 8.02, 0.12, 0.13, timber);
      if (post) f.box(0, y, 2.09, 0.13, 4.4, 0.14, iron);
      const tone = grape[Math.floor(r() * grape.length)];
      for (let k = 0; k < 3; k++) {
        const x = (k - 1) * 2.67;
        f.solid('vine', x, y, 2.44 + 0.075 * r(), 2.83, 4.05 + r() * 0.32, 0.48, tone);
        if (j === -1) {
          for (let u = 0; u < 3; u++) {
            const v = x + (u - 1) * 0.78 + 0.19 * fruit();
            const z = 1.68 + 0.19 * fruit(),
              front = y - 1.61 - 0.32 * fruit();
            if (p.compact && u === 1) continue;
            f.solid(
              'bunch',
              v,
              front,
              z,
              0.24,
              0.24,
              0.36,
              k === 2 && i % 4 === 0 ? 0xbacc4e : u ? 0x65308f : 0x502367,
            );
          }
        }
      }
      const g = p.at(i * 8 + 4, side * (142 + 19 * j), -12.5);
      g.solid('vine', 0, 0, 2.34, 8.43, 15, 1.38, tone);
      g.tree(-2, 7, 0, 4 + r() * 4, 2);
    }
    f.box(0, -7.08, 2.08, 8.05, 0.076, 0.07, iron);
    if (post || i === 6 || i === 14 || i === 19) {
      f.beam(0, -7.86, -0.19, 0, -7.08, 2.21, 0.14, pale);
      f.beam(0, -7.08, 2.11, 0, -4.9, 1.3, 0.075, iron);
    }
  }
  // Farmsteads on the ledge between the two rows of vines. Below
  // Katsunuma the basin is dotted with houses long before the city.
  const homes = p.fork();
  for (let j = 0; j < 8; j++) {
    const along = 10 + j * 20;
    const d = 96 + homes() * 9;
    const high = 5.4 + homes() * 4.5;
    const roof = [0x485363, 0x695752, 0x69888f, 0x864543][Math.floor(homes() * 4)];
    if (
      j === 3 ||
      (j < 3 && sections[p.block - 1] !== 'vineyard') ||
      (j > 4 && sections[p.block + 1] !== 'vineyard')
    )
      continue;
    const f = p.at(along, side * d, -7.24 - ((d - 76) * 5.2) / 38, side < 0 ? Math.PI : 0);
    f.box(0, 0, high / 2 - 2.14, 14.84, 10.86, high + 4.3, j % 3 ? 0xd6cfb6 : 0xb5a597);
    f.solid('attic', 0, 0, high + 1.22, 14.82, 10.88, 2.5, 0xd6cfb6);
    for (const sign of [-1, 1]) f.beam(0, sign * 5.92, high, 0, 0, high + 2.54, 15.88, roof, 0.44);
    for (let k = -1; k <= 1; k++) {
      const lamp = (j + k) % 3 ? lit(0x4b5f6a, 0.38, 0xffc688) : 0x4b5f6a;
      f.box(k * 4.57, -5.47, high - 1.51, 2.59, 0.29, 1.68, lamp);
      f.box(7.45, k * 3.16, high - 1.51, 0.29, 1.86, 1.68, lamp);
      f.box(-7.45, k * 3.16, high - 1.51, 0.29, 1.86, 1.68, lamp);
    }
  }
  for (let j = 0; j < 13; j++) {
    const f = p.at(j * 12 + 7, side * 83, -8);
    f.tree(0, r() * 14, -2, 7 + r() * 6, j % 3);
  }
}

// Small flatbed in the access lane, with stackable vineyard crates.
function harvest(f) {
  const white = 0xe6ebeb,
    glass = 0x294456;
  f.box(0, 0, 0.49, 3.49, 1.55, 0.46, white);
  f.box(-1.07, 0, 0.98, 1.32, 1.55, 0.81, white);
  f.box(-1.04, 0, 1.49, 1.29, 1.57, 0.69, glass);
  f.box(-1.04, 0, 1.88, 1.3, 1.64, 0.12, white);
  f.box(-0.42, 0, 1.39, 0.11, 1.6, 0.91, white);
  f.box(0.67, 0, 0.78, 2.12, 1.58, 0.32, 0x9dadb4);
  for (const side of [-1, 1]) {
    f.box(-1.73, 0.56 * side, 0.88, 0.12, 0.34, 0.22, 0xffeaa6);
    f.box(0.67, 0.76 * side, 0.89, 2.11, 0.11, 0.43, white);
    for (const x of [-1.24, 1.19]) {
      f.oval(x, side * 0.73, 0.38, 0.32, 0.17, 0.32, 0x282b2e);
      f.oval(x, side * 0.881, 0.38, 0.16, 0.035, 0.16, 0x949d9e);
    }
    for (let i = 0; i < 3; i++) {
      const x = 0.02 + i * 0.67;
      f.box(x, side * 0.36, 1.14, 0.63, 0.63, 0.43, 0xe59b24);
      f.box(x, side * 0.36, 1.36, 0.51, 0.49, 0.04, 0x592572);
    }
  }
}

export function winery(f) {
  f.box(0, 0, 5, 34, 16, 10, 0xb87b58);
  f.box(0, 0, 0.17, 35.7, 17.51, 1.31, 0x898177);
  f.box(0, 0, 10, 36, 17.4, 0.73, 0x553e3c);
  f.solid('attic', 0, 0, 11.92, 34, 16, 3.85, 0xa55236);
  const window = lit(0x283b4a, 0.47, 0xffc16e);
  for (const side of [-1, 1]) {
    f.beam(0, 8.7 * side, 10.13, 0, 0, 13.88, 35.57, 0x82422c, 0.53);
    const g = f.offset(side * 17.03, 0, 0, (side * Math.PI) / 2);
    for (let i = -1; i <= 1; i++) {
      const x = i * 4.87;
      g.box(x, 0, 4.68, 3.28, 0.37, 6.69, 0xf6d3a4);
      g.axle(x, 0, 7.97, 1.64, 0.38, 0xf6d3a4);
      g.box(x, -0.21, 4.67, 2.66, 0.23, 6.21, window);
      g.axle(x, -0.21, 7.74, 1.33, 0.23, window);
      g.box(x, -0.39, 5.34, 0.15, 0.15, 7.31, iron);
      for (const z of [4.5, 7.61]) g.box(x, -0.39, z, 2.74, 0.15, 0.19, iron);
    }
    g.axle(0, -0.03, 11.18, 1.09, 0.31, 0xf6d3a4);
    g.axle(0, -0.19, 11.18, 0.79, 0.31, window);
  }
  for (let i = -3; i <= 3; i++) {
    f.box(4.67 * i, 0, 3.2, 2.64, 16.3, 5.7, 0x462f24);
    f.box(
      4.67 * i,
      0,
      7.93,
      2.54,
      16.3,
      1.88,
      i === 1 || i === -2 ? 0x263846 : lit(0x263846, 0.53, 0xffc175),
    );
    f.oval(4.67 * i, 0, 6, 1.35, 8.27, 1.1, 0x3f2e27);
    f.box(4.67 * i, -8.27, 6.7, 0.49, 0.52, 0.28, lit(pale, 1.31, 0xffb950));
  }
  f.drum(12, 5, 11, 1.31, 22, 0x986755);
  f.drum(12, 5, 21.74, 1.66, 1.31, 0x4a4042);
  for (const z of [14.48, 17.78, 21.09]) f.drum(12, 5, z, 1.4, 0.21, 0xe3c49c);
  for (let k = -1; k <= 1; k++) {
    f.drum(-22 + k * 4.2, 5, 5, 1.93, 10, 0xaab8b8);
    f.oval(-22 + k * 4.2, 5, 10, 1.96, 1.96, 1.17, 0x839498);
  }
}
export function greenhouse(f) {
  for (let i = -1; i <= 1; i++) {
    const y = i * 8.37;
    f.box(0, y, 1.2, 39, 7.7, 2.4, 0xb1c5bb);
    for (let k = -6; k <= 6; k++) {
      const x = k * 3.04;
      for (const side of [-1, 1]) {
        f.beam(x - 1.5, y + 3.83 * side, 2.4, x - 1.5, y, 4.01, 0.16, pale);
        f.beam(x, y + 3.83 * side, 2.4, x, y, 4.01, 3.04, 0xcde0dc, 0.11);
      }
    }
    f.box(0, y, 1.85, 38.9, 7.82, 0.65, i === 0 ? lit(0x608985, 0.14, 0xffbc7a) : 0x608985);
  }
}
export function rockNet(p, s, side) {
  for (let i = -4; i <= 4; i++) {
    const v = p.at(s + i * 5, side * 7.72, -0.91, side < 0 ? Math.PI : 0);
    v.beam(0, 0, 0, 0, 7.14, 9.67, 0.31, 0x979793);
    for (let j = 0; j < 4; j++) {
      const y = 1.73 * j + 0.12,
        z = j * 2.33 + 0.4;
      v.box(0, y, z, 5.1, 0.39, 0.31, 0xb5b5aa);
      v.beam(-2.5, y, z, 2.5, y + 1.73, z + 2.33, 0.071, iron);
    }
  }
}
