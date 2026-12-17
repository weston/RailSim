import { crag } from './wayside-land.js';

const slate = 0x554f48,
  rust = 0xb3412a,
  stone = 0x9b988e;

// A high chute with a ledge and a lower, broader spill into the
// plunge pool. Spray and foam sit at the foot of each drop.
function cascade(p, f, ledges, spread) {
  for (let j = 0; j + 1 < ledges.length; j++) {
    const [x, y, z] = ledges[j],
      [a, b, c] = ledges[j + 1];
    f.solid('granite', x, y + 3.84, z * 0.42, 6.43, 4.61, z * 0.56, 0x4e5248);
    if (j + 2 < ledges.length) {
      f.solid('granite', a, b + 2.17, c - 2.12, 7.64, 5.14, 2.33, 0x475142);
      f.solid('granite', a - 5, b + 0.67, c - 2.18, 3, 4, 3, 0x424137);
      f.solid('granite', a + 4, b + 1.71, c - 1.74, 3.24, 3.96, 3.8, 0x4b4742);
    }
    for (let i = -5; i <= 5; i++) {
      const off = i * (j ? 0.48 : 0.39) * spread;
      const lip = y - 0.29 - p.random(),
        foot = b - 1 - p.random() * 1.07;
      const lower = a + off * 1.52 + p.random() * 0.52;
      const scale = (0.29 + p.random() * 0.48) * spread;
      const foam = [0x72a4ad, 0xf4fcfc, 0x9cc9d3, 0xdceceb][(i + 5) % 4];
      f.beam(
        x + off,
        lip - 0.76,
        z + 0.83,
        (lower + x + off) * 0.5,
        (lip + foot) * 0.5 - 1.15,
        (z + c) * 0.5,
        scale,
        foam,
        0.51,
      );
      f.beam(
        (lower + x + off) * 0.5,
        (lip + foot) * 0.5 - 1.15,
        (z + c) * 0.5,
        lower,
        foot,
        c,
        scale * 1.28,
        foam,
        0.73,
      );
      f.oval(lower, foot, c, 0.37 + p.random() * 0.59, 0.72, 0.14 + p.random() * 0.36, 0xb2d6d1);
    }
    p.plume(f.offset(a, b - 1.64, c), 4.5, 3.9, 1.12);
    if (j + 2 < ledges.length) {
      // The water collects on a shelf. Leave the middle broken into
      // separate fingers, with boulders framing the next lip.
      f.oval(a, b - 1.1, c, 3.81 * spread, 1.66, 0.22, 0x548e8a);
      for (const d of [-1, 1]) {
        const edge = f.offset(a + d * 4.43 * spread, b - 1.87, c - 0.73, 0.36 * d);
        edge.solid('granite', 0, 0, 0, 1.79, 2.04, 1.15, d < 0 ? 0x747369 : slate);
        edge.oval(0, 0, 0.81, 1.46, 1.37, 0.53, 0x435927);
      }
    }
  }
}

function lookout(f) {
  f.box(0, 0, 2.71, 22.3, 3.25, 0.64, rust);
  for (const d of [-1, 1]) {
    for (const h of [3.37, 4.17]) f.box(0, d * 1.5, h, 22.4, 0.21, 0.16, rust);
    for (let i = -5; i <= 5; i++) f.box(i * 2.2, 1.5 * d, 3.65, 0.14, 0.18, 1.22, rust);
    f.box(9.84 * d, 0, 1.18, 1.79, 3.26, 2.51, stone);
    f.beam(d * 11.1, 0, 2.69, d * 15.81, 0, -0.11, 3.21, stone, 0.51);
  }
}

export function falls(p, s, side) {
  const f = p.at(s, side * 37, -0.98, side < 0 ? Math.PI : 0);
  crag(f.offset(1, 40, 0), 54, 37, 54);
  for (let j = -6; j <= 6; j++) {
    const x = j * 6.8;
    const h = 15 + p.random() * 12 + (j >= 0 ? 7 : 0);
    f.solid('granite', x, 12 + Math.abs(x) * 0.16, h * 0.41, 7, 9, h * 0.61, j % 2 ? slate : 0x5c6058);
    f.tree(x, 11 + Math.abs(x) * 0.15, h * 0.85, 6 + p.random() * 8, 1);
    if (Math.abs(j) >= 5) f.tree(x, 5, 0, 10 + p.random() * 7, 1);
  }
  f.oval(0, -5, 0, 23.4, 11.15, 0.58, 0x297873);
  f.solid('granite', 0, 4, 8.19, 9, 10, 12, slate);
  f.tree(0, 3.1, 17, 8.53, 1);
  for (const d of [-1, 1]) {
    // The two faces of the rock overlook the same path. The westward
    // train looks up to the taller drop, the return to the lower falls.
    const g = f.offset(d * 9.46, 0.53, 0, d * 0.86);
    for (let j = 0; j < 16; j++) {
      const x = d * (6.42 + p.random() * 12);
      const y = 3 - p.random() * 14;
      const h = 1.21 + p.random() * Math.max(1, 12 + y);
      const k = g.offset(x, y, 0, p.random() * 1.1);
      k.solid('granite', 0, 0, h * 0.27, 2.13 + p.random() * 1.73, 2.61, h, j % 3 === 0 ? 0x585746 : slate);
      if (j % 3 === 1) k.tree(0, 0, h * 0.69, 4 + p.random() * 7, 1);
    }
    for (const k of [-1, 1]) {
      for (let i = 0; i < 5; i++) {
        const x = k * (6.14 + p.random() * 3.6);
        const z = 1.3 + i * 3.73;
        const y = (z - 14) * 0.48;
        g.solid('granite', x, y, z, 3.08, 4.43, 4.41, i % 2 ? 0x494a3e : 0x63604e);
        g.oval(x, y - 1.93, z + 3.16, 2.85, 2.22, 1.46, i % 2 ? 0x41572b : 0x53612a);
      }
      g.tree(k * 7.34, 3, 19.1, 7 + p.random() * 4, 1);
    }
    const ledges =
      d === 1
        ? [
            [1, 1, 20.35],
            [-1, -2, 12.37],
            [0.66, -4, 9.82],
            [-2.81, -8.47, 0.63],
          ]
        : [
            [-1, 0, 14.91],
            [1.82, -2.37, 6.14],
            [0, -7, 0.61],
          ];
    // Fan out the higher drop over its ledges. The shorter stream
    // keeps its narrow channel on the opposite side of the ridge.
    cascade(p, g, ledges, d > 0 ? 1.55 : 1);
    lookout(g.offset(0, -14.21, 0));
  }
}
