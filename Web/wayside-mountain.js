import { siding } from './wayside-rail.js';
import { house } from './wayside-town.js';

const iron = 0x414952,
  wood = 0x70523d,
  white = 0xefe8d3,
  red = 0xb92f23,
  stone = 0x958d7d;
const view = 0x203d51;

export function ropeway(p, s) {
  const f = p.centre(s).offset(0, 0, 0, 1.26);
  // Suspended above the contact wires. Both cars run on the same haul
  // cable and slow down together at the two different station levels.
  const z = (x) => 16.98 + 0.124 * x + 0.00062 * x * x;
  const event = p.travel(s) - 158;
  for (const sign of [-1, 1]) {
    const y = sign * 4.51;
    const shell = sign === 1 ? 0xd23b27 : 0x2272b9;
    for (let i = -94; i < 110; i += 12) {
      f.beam(i, y, z(i), i + 12, y, z(i + 12), 0.11, iron);
      f.beam(i, y, z(i) + 0.59, i + 12, y, z(i + 12) + 0.59, 0.062, iron);
    }
    p.moving(
      f.offset(0, y, 0),
      (g) => {
        g.beam(-1.7, 0, -0.2, 1.7, 0, 0.52, 0.51, iron);
        g.beam(0, 0, 0.29, -0.32, 0, -1.87, 0.35, iron);
        g.box(-0.32, 0, -3.57, 11.72, 4.81, 4.1, shell);
        g.box(-0.32, 0, -3.18, 11.78, 4.94, 2.05, view);
        g.box(-0.32, 0, -4.31, 11.83, 4.97, 0.36, white);
        g.box(-0.32, 0, -1.78, 11.97, 5.08, 0.47, white);
        for (let j = -3; j <= 3; j++) g.box(-0.32 + j * 1.77, 0, -3.19, 0.15, 5.06, 2.39, shell);
        g.box(-0.32, 0, -5.49, 10.97, 4.49, 0.34, iron);
      },
      (node, t, a, position = event) => {
        // Meet above the rails just beyond the tunnel. Save/resume
        // preserves which side of the passing point each cabin is on.
        const x = 8 + sign * 99 * Math.tanh((position - event) / 554);
        node.position.set(a.x + a.c * x, a.y + a.s * x, a.z + z(x));
      },
    );
  }
  for (const x of [-94, 110]) {
    const h = z(x),
      base = x < 0 ? -2 : 4;
    for (const y of [-8, 8]) {
      f.box(x, y, (base + h) / 2, 0.76, 0.81, h - base, iron);
      for (let k = base; k + 6 < h; k += 6) f.beam(x, y, k, x, -y, k + 6, 0.46, iron);
    }
    f.box(x, 0, h + 0.88, 3.34, 17.46, 1.51, red);
    f.box(x, 0, h - 6.27, 18, 17, 2.25, stone);
    f.box(x, 0, h - 4.19, 15, 2.1, 2.51, wood);
    f.box(x, 0, h + 2.73, 20, 18.62, 0.93, iron);
    for (const side of [-1, 1]) {
      f.box(x, side * 8.18, (h + base + 2.23) / 2, 18, 0.61, h + 2.32 - base, wood);
      f.windows(x, side * 8.52, h - 2.13, 16.36, 0.32, 3.77, view);
    }
    f.box(x, 0, (h - 7 + base) / 2, 17, 16.45, h - 6.65 - base, stone);
    f.windows(x, 0, base + 1.76, 17.18, 16.61, 1.96, view);
    f.box(x, 0, h + 2.19, 19, 18.03, 0.91, white);
  }
}

// Usui's four masonry arches. Fill each spandrel to the intrados, leaving
// the opening clear all the way through. The old line is above the new one.
export function brickArches(p, s) {
  const f = p.centre(s).offset(0, 0, 0, -Math.PI * 0.5);
  const brick = 0x9f4730,
    mortar = 0xca8160;
  for (let i = -1; i <= 2; i++) {
    const x = i * 34.7;
    for (let j = -16; j < 16; j++) {
      const h = 1.16 + Math.sqrt(256 - (j + 0.5) ** 2);
      f.box(x + j + 0.5, 0, (h + 20.63) / 2, 1.014, 6.46, 20.63 - h, brick);
    }
    for (let j = 0; j < 24; j++) {
      const a = (j * Math.PI) / 24,
        b = a + Math.PI / 24;
      const u = (t) => 16.18 * Math.cos(t) + x,
        v = (t) => 1.16 + 16.18 * Math.sin(t);
      f.beam(u(a), 0, v(a), u(b), 0, v(b), 6.89, j % 3 ? mortar : 0xc07453, 1.61);
      f.beam(
        x + 17.2 * Math.cos(a),
        0,
        1.16 + 17.2 * Math.sin(a),
        x + 17.2 * Math.cos(b),
        0,
        1.16 + 17.2 * Math.sin(b),
        6.78,
        0x6a3e36,
        0.23,
      );
    }
    f.box(x, 0, 20.78, 34.72, 7.34, 0.69, mortar);
    for (const d of [-1, 1]) {
      f.box(x, d * 3.26, 21.43, 34.7, 0.55, 0.96, brick);
      f.box(x, d * 3.26, 21.96, 34.7, 0.72, 0.16, stone);
    }
  }
  for (let i = -2; i <= 2; i++) {
    const x = 34.7 * (i + 0.5);
    f.box(x, 0, 2.23, 2.91, 7.3, 37, brick);
    f.box(x, 0, -6.42, 5.96, 7.54, 19.62, brick);
    f.box(x, 0, 2.83, 6.42, 7.79, 0.85, mortar);
    f.box(x, 0, 20.86, 4.14, 7.82, 2.37, brick);
    for (let k = 0; k < 4; k++) f.box(x, 0, k * 3.31 + 5.21, 3.18, 7.47, 0.23, mortar);
  }
}

export function kurobe(p) {
  // Low pylons and fans of stays. Repeating a short span also works on
  // a seven-kilometre ticket without scaling up individual components.
  const f = p.centre(80);
  for (const d of [-1, 1]) {
    const y = 15.86 * d;
    for (let i = 0; i < 160; i += 8) {
      const a = p.centre(i),
        b = p.centre(i + 8);
      a.offset(0, y, 0.13).join(b.offset(0, y, 0.13), 0.43, 0x963926, 1.11);
      a.offset(0, d * 13.57, -0.66).join(b.offset(0, d * 13.57, -0.66), 4.95, iron, 0.69);
    }
    f.box(0, y * 1.1, -4, 6.81, 5.93, 9.53, stone);
    f.beam(0, y * 1.1, 0, 0, y, 27.15, 2.57, red, 3.26);
    f.box(0, y, 26.62, 3.56, 2.74, 3.61, white);
    for (const k of [-1, 1]) {
      f.beam(0, y, -1, 13 * k, y, 4.74, 0.91, red);
      for (let j = 0; j < 7; j++) {
        const end = p.centre(80 + (23 + j * 8.59) * k);
        f.offset(0, y, 15 + j * 1.96).join(end.offset(0, y, 0.29), 0.165, white);
        end.box(0, y, 0.84, 0.86, 0.86, 1.72, red);
      }
    }
  }
}

export function terraces(p, block, sections) {
  const shoots = [0xa4bf48, 0x649139, 0x87ad41, 0xbbbe48];
  // Each flooded plot meets the native water at the 16 m midpoint.
  // Plant some rows sparsely, leaving ponds open to the sky.
  for (let j = 0; j < 10; j++) {
    const s = 8 + j * 16;
    for (const [distance, h, w] of [
      [25, -3.64, 18],
      [62.5, -7.24, 27],
      [131, -12.44, 34],
      [160, -12.44, 24],
    ]) {
      const g = p.at(s, -distance, h);
      const seedlings = (j + block * 3 + Math.floor(distance)) % 5;
      const tint = shoots[seedlings % 4];
      for (const d of [-1, 1]) {
        g.box(0, d * w * 0.49, 0.06, 17.08, 0.7, 0.45, 0x747833);
        // A joining bund follows the *edge* of the curve. At 160 m
        // lateral offset the inner and outer widths differ appreciably.
        const bank = p.at(s + d * 8, -distance, h);
        bank.z = g.z;
        bank.box(0, 0, 0.02, 0.67, w, 0.51, 0x747933);
      }
      if (seedlings === 0) continue;
      if (distance === 25) {
        for (let row = -6; row <= 6; row++) {
          if ((p.compact || seedlings === 1) && row % 3 === 0) continue;
          g.solid('rice', row * 1.16, 0, -0.04, 1, 16.39, 0.21 + seedlings * 0.091, tint);
        }
      } else {
        for (let row = -3; row <= 3; row++) {
          const width = seedlings === 1 ? 0.11 : 0.23;
          g.box(row * 2, 0, 0.045, width, w - 0.77, seedlings === 1 ? 0.11 : 0.23, tint);
        }
      }
    }
    if (j % 5 === 0) p.at(s, -41, -5.47).tree(0, 0, 0, 6 + p.random() * 3, 2);
  }
  // A planted retaining slope separates the lower fields from the
  // hamlet at the passing siding. Keep the open valley between them.
  for (const d of [-1, 1]) {
    if (sections[block + d] === 'terraces') continue;
    for (let i = 0; i < 18; i++) {
      const f = p.at(d === 1 ? 158 : 2, -(39 + i * 8), -1.12);
      f.oval(0, 0, -5.87, 3.58, 7.69, 6.36, 0x43562a);
      if (i % 3 !== 2) f.tree(0, 0, -1.21, 5 + 4 * p.random(), 1);
    }
  }
}
export function paddyHut(p, s, side) {
  house(p.at(s, side * 91, -10.18, side < 0 ? Math.PI : 0), p.random);
  const f = p.at(s, side * 43, -5.71);
  f.box(0, 0, 1.11, 4.7, 3.46, 2.31, wood);
  f.box(0, 0, 2.3, 5.1, 4.23, 0.31, iron);
  f.box(0, 0, 1.02, 1.69, 3.61, 2.12, view);
}
export function switchback(p, s, side) {
  const f = p.at(s, side * 13, -1, -0.05 * side);
  siding(f, 2, 0x668b48);
  f.box(0, side * 5, 0.45, 95, 4.01, 0.93, 0xafa897);
  for (let j = -3; j <= 3; j++) f.box(j * 7, side * 5, 2.54, 0.23, 0.23, 4.03, wood);
  for (const d of [-1, 1]) f.beam(0, side * 5, 5.21, 0, side * 5 + d * 2.4, 4.45, 46, 0x7e3d31, 0.32);
  for (const sign of [-1, 1]) {
    f.box(sign * 34, 0, 0.11, 34, 3.42, 0.24, 0x8d8b75);
    for (const d of [-1, 1]) f.box(sign * 34, d * 0.74, 0.32, 34, 0.11, 0.17, iron);
    f.box(sign * 50, 0, 0.91, 0.42, 2.78, 1.87, red);
  }
  for (let k = 0; k < 9; k++)
    house(p.at(k * 18, side * (56 + p.random() * 22), -1, side < 0 ? Math.PI : 0), p.random, false);
}
export function granite(p, s, side) {
  const r = p.random;
  for (let j = 0; j < 61; j++) {
    const f = p.at(s + r() * 93 - 46, side * (20 + 27 * r()), -8, r() * 0.96);
    const height = 1.46 + 5.43 * r();
    const u = 1.36 + 3.4 * r(),
      v = 1.7 + 3.02 * r();
    f.solid('granite', 0, 0, 0.11, u, v, height, j % 2 ? 0xdbd1b8 : 0xb2aa99);
    f.oval(0, 0, 0.07, u * 1.21, v * 1.28, 0.31, 0xe3f0e7);
  }
}
export function rapids(p, s, side) {
  const r = p.random;
  for (let q = 0; q < 62; q++) {
    const f = p.at(s + r() * 122 - 61, side * (19 + 29 * r()), -7.93, -0.27);
    f.oval(0, 0, 0.01, 4.71, 1.16, 0.34, 0xdaeadc);
    f.oval(-2, 0, 0.25, 1.74, 1.34, 0.56 + 3 * r(), q % 2 ? stone : iron);
  }
}
export function timberWalk(p, s) {
  const f = p.centre(s).offset(0, 0, 0, -1.22);
  for (let j = -16; j < 65; j += 2) {
    const z = 11.08 + 0.0028 * (j - 12) ** 2;
    f.box(j, 0, z, 2.13, 2.69, 0.28, wood);
    for (const d of [-1, 1]) {
      f.box(j, 1.2 * d, z + 0.83, 0.13, 0.11, 1.46, wood);
      f.box(j, 1.2 * d, z + 1.48, 2.21, 0.12, 0.14, 0x8d5733);
      f.box(j, 1.2 * d, z - 0.36, 2.23, 0.25, 0.46, iron);
    }
  }
  for (const x of [-16, 64]) f.box(x, 0, 1.42, 1.33, 2.75, 24.52, wood);
}
