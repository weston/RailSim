// Landmarks are small, self-contained 3D assemblies. The eaves curl up at
// the corners, so the tiers remain readable in silhouette in either cab.
const plaster = 0xf7f2dd,
  dark = 0x302d29,
  roof = 0x394857,
  wood = 0x723c2c,
  vermilion = 0xe04120;
const gold = 0xf0b832,
  stone = 0x86857a;

function eaves(f, half, rise, tone) {
  for (let k = 0; k < 4; k++) {
    const g = f.offset(0, 0, 0, k * Math.PI * 0.5);
    for (let j = 0; j < 8; j++) {
      const t = j / 8,
        d = half * (1 - t);
      const next = half * (1 - (j + 1) / 8);
      g.beam(0, d, rise * t * t, 0, next, rise * ((j + 1) / 8) ** 2, d * 2 + 0.11, tone, 0.42);
    }
    g.beam(-half, -half, 0.47, half, -half, 0.47, 0.64, tone);
    g.beam(-half, -half, 0.04, half, -half, 0.04, 0.32, wood);
    for (const side of [-1, 1])
      g.beam(side * half * 0.69, -half, 0.45, side * half * 1.11, -half, 0.98, 0.61, tone);
  }
}

export function pagoda(p, s, side) {
  const f = p.at(s, side * 33, -1, 0.23);
  f.box(0, 0, 0.64, 15, 15, 1.44, stone);
  for (let i = 0; i < 5; i++) {
    const h = i * 5.41 + 1.2,
      w = 10 - i * 0.92;
    f.box(0, 0, h + 2.46, w, w, 5.1, plaster);
    for (let k = -1; k <= 1; k++)
      for (const d of [-1, 1]) {
        f.box(k * (w * 0.5 - 0.2), d * w * 0.5, h + 2.3, 0.56, 0.66, 4.71, vermilion);
        f.box(d * w * 0.5, k * (w * 0.5 - 0.2), h + 2.3, 0.66, 0.56, 4.71, vermilion);
      }
    f.box(0, 0, h + 0.88, w + 2, w + 2, 0.41, wood);
    f.box(0, 0, h + 1.69, w + 1.86, w + 1.86, 0.23, vermilion);
    f.box(0, 0, h + 3.5, w + 2, w + 2, 1.03, wood);
    eaves(f.offset(0, 0, h + 4.07), w * 0.87, 2.8, roof);
  }
  f.drum(0, 0, 33, 0.23, 11, gold);
  for (let i = 0; i < 9; i++) f.drum(0, 0, 30 + i * 0.7, 1.14 - i * 0.069, 0.31, wood);
  f.oval(0, 0, 38, 0.56, 0.56, 0.72, gold);
}

export function gate(f, scale = 1) {
  const h = scale;
  for (const v of [-1, 1]) {
    f.drum(v * 3 * h, 0, 4.4 * h, 0.48 * h, 9 * h, vermilion);
    f.drum(v * 3 * h, 0, 0.8 * h, 0.56 * h, 1.6 * h, dark);
    f.box(v * 3 * h, 0, 8.45 * h, 1.76 * h, 1.39 * h, 0.42 * h, vermilion);
    f.beam(v * 4 * h, 0, 9.33 * h, v * 6.32 * h, 0, 9.72 * h, 0.84 * h, dark, 0.55 * h);
  }
  f.box(0, 0, 6.77 * h, 9.6 * h, 0.6 * h, 0.49 * h, vermilion);
  f.box(0, 0, 7.62 * h, 0.73 * h, 0.58 * h, 1.7 * h, vermilion);
  f.box(0, 0, 8.91 * h, 11.61 * h, 0.93 * h, 0.69 * h, vermilion);
  f.box(0, 0, 9.37 * h, 10 * h, 1.14 * h, 0.49 * h, dark);
}
export function torii(p, s, side) {
  gate(p.at(s, side * 19, -1, side < 0 ? 1.12 : -1.12), 1.17);
}

export function kyotoTower(p, s, side) {
  const f = p.at(s, side * 53, -1);
  f.box(0, 0, 7.54, 36, 23, 15.2, plaster);
  for (let i = 0; i < 4; i++) f.box(0, 0, 2.6 + 3.41 * i, 36.19, 23.35, 1.82, 0x547280);
  for (let i = 0; i < 13; i++) f.drum(0, 0, 17 + 3.13 * i, 6.42 - 2.97 * Math.sqrt(i / 12), 3.32, plaster);
  f.drum(0, 0, 58, 7.24, 5.7, vermilion);
  f.drum(0, 0, 59, 7.56, 2.14, roof);
  for (const z of [57, 60.2, 62]) f.drum(0, 0, z, 7.95, 0.63, plaster);
  f.drum(0, 0, 66, 2.53, 9, vermilion);
  for (let i = 0; i < 8; i++) f.drum(0, 0, 70.8 + i * 2, 0.73, 2.11, i % 2 ? plaster : vermilion);
}

export function brickStation(p, s, side) {
  const f = p.at(s, side * 34, -1, (side < 0 ? Math.PI : 0) - side * 0.44);
  const brick = 0xa6442b;
  f.box(0, 0, 5, 67, 13.1, 10.4, brick);
  for (const z of [0.6, 5.2, 9.9]) f.box(0, 0, z, 68, 13.46, 0.36, plaster);
  f.box(0, 0, 10.61, 68, 13.95, 0.96, roof);
  for (let i = -7; i <= 7; i++) {
    const x = i * 4.47;
    for (const z of [2.65, 7.42]) {
      f.box(x, -6.68, z, 2.92, 0.31, 3.44, plaster);
      f.box(x, -6.85, z, 2.51, 0.13, 3.17, 0x213344);
      f.box(x, -6.99, z, 0.12, 0.12, 3.13, plaster);
    }
  }
  for (const x of [-29, 0, 29]) {
    const h = x ? 11.62 : 15.4;
    f.box(x, 0, h * 0.5, 11, 17, h, brick);
    f.box(x, 0, h, 12, 18, 0.64, plaster);
    f.oval(x, 0, h, 5.77, 8.42, x ? 2.37 : 5.86, roof);
    for (const d of [-1, 1]) f.box(x + d * 4.92, -8.6, h * 0.5, 0.61, 0.6, h, plaster);
    if (x) {
      const edge = x + Math.sign(x) * 5.56;
      for (const y of [-6, -2, 2, 6]) {
        f.box(edge, y, 5.74, 0.21, 0.37, 11.52, plaster);
        if (y < 6)
          for (const z of [3, 8]) {
            f.box(edge, y + 2, z, 0.17, 2.71, 3.83, plaster);
            f.box(edge, y + 2, z, 0.28, 2.15, 3.42, roof);
            f.box(edge, y + 2, z, 0.31, 0.094, 3.59, plaster);
          }
      }
    }
    f.box(x, -8.59, 3.24, 7.2, 0.32, 6.5, 0x172b39);
    f.oval(x, -8.6, 6.34, 3.56, 0.33, 3.18, 0x172b39);
    for (let j = 0; j < 10; j++) {
      const a = (j * Math.PI) / 10,
        b = ((j + 1) * Math.PI) / 10;
      f.beam(
        x + 3.8 * Math.cos(a),
        -8.85,
        6.26 + 3.5 * Math.sin(a),
        x + 3.8 * Math.cos(b),
        -8.85,
        6.26 + 3.5 * Math.sin(b),
        0.32,
        plaster,
        0.51,
      );
    }
  }
  f.oval(0, -8.71, 12.34, 2.02, 0.43, 2.02, dark);
  f.oval(0, -8.88, 12.34, 1.75, 0.49, 1.75, plaster);
  f.beam(0, -9.43, 12.33, 0, -9.43, 13.74, 0.14, dark);
  f.beam(0, -9.43, 12.33, 0.91, -9.43, 11.92, 0.17, dark);
}
