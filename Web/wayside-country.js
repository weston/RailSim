const timber = 0x76614d,
  pale = 0xf5ecd7,
  iron = 0x59605c;
const grape = [0x537627, 0x67962b, 0x8a9d34, 0x719337, 0x477627];

// The level fruit tables around Katsunuma sit above rows of bare trunks.
// Lower plots step down the basin side, leaving views across the canopies.
export function vineyard(p, side) {
  const r = p.random,
    fruit = p.fork();
  for (let i = 0; i < 20; i++) {
    if (i === 7 || i === 15) continue;
    const f = p.at(i * 8 + 4, side * 23.7, -3.64, side < 0 ? Math.PI : 0);
    const post = i % 2 === 0;
    f.box(0, 1, 2.24, 8, 0.15, 0.13, timber);
    for (let j = -1; j <= 1; j++) {
      const y = 1 + j * 5.7;
      f.box(0, y, 1, 0.18, 0.18, 2.1, timber);
      if (post) f.box(0, y, 2.07, 0.17, 6.1, 0.14, iron);
      const tone = grape[Math.floor(r() * grape.length)];
      for (let k = 0; k < 3; k++) {
        const x = 2.55 * k - 2.53;
        f.oval(x, y, 2.25 + r() * 0.36, 2.34, 2.97, 0.8 + r() * 0.73, tone);
        if (j === -1 && !p.compact)
          for (let u = 0; u < 3; u++)
            f.oval(x + fruit(), y - 1.14, 1.68 - fruit() * 0.5, 0.16, 0.16, 0.31, 0x4d345a);
      }
      const g = p.at(i * 8 + 4, side * (142 + 19 * j), -12.5);
      g.oval(0, 0, 1.56, 5, 8.4, 2.49, tone);
      g.tree(-2, 7, 0, 4 + r() * 4, 2);
    }
    f.box(0, -7.45, 2.19, 8, 0.103, 0.11, iron);
    if (post) f.beam(0, -8.1, -0.12, 0, -7.45, 2.24, 0.16, pale);
  }
  for (let j = 0; j < 13; j++) {
    const f = p.at(j * 12 + 7, side * 83, -8);
    f.tree(0, r() * 14, -2, 7 + r() * 6, j % 3);
  }
}

export function winery(f) {
  f.box(0, 0, 5, 34, 16, 10, 0xb87b58);
  f.box(0, 0, 10, 36, 17.4, 0.73, 0x553e3c);
  for (let i = 0; i < 6; i++) f.box(0, 0, 10 + i * 0.67, 36, 17.4 - i * 2.78, 0.74, 0x7c4a3d);
  for (let i = -3; i <= 3; i++) {
    f.box(4.67 * i, 0, 3.2, 2.64, 16.3, 5.7, 0x462f24);
    f.box(4.67 * i, 0, 7.93, 2.54, 16.3, 1.88, 0x263846);
    f.oval(4.67 * i, 0, 6, 1.35, 8.27, 1.1, 0x3f2e27);
  }
  f.drum(12, 5, 11, 1.31, 22, 0x986755);
  f.drum(12, 5, 21.74, 1.66, 1.31, 0x4a4042);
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
    f.box(0, y, 1.85, 38.9, 7.82, 0.65, 0x608985);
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
