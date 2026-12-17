import { gate } from './wayside-historic.js';
import { lit } from './wayside-light.js';

const cedar = 0x665243,
  black = 0x323737;

export function waterGate(p, s, side) {
  // The dark cap of Shirahige sits over the open lake on the east
  // side of the railway. The stone feet stand just above the surface.
  const f = p.water(s, side * 31, -1.14);
  gate(f, 1.75, lit(0xd64019, 0.22, 0xff7336));
  for (const end of [-1, 1]) {
    f.drum(end * 5.25, 0, 0.14, 1.56, 1.07, 0x75736f);
    f.drum(end * 5.25, 0, 2.9, 1.06, 0.28, black);
  }
  f.box(0, 0, 13.51, 2.32, 1.13, 2.81, 0xb39457);
  f.box(0, 0, 13.51, 1.73, 1.22, 2.25, black);
  for (let j = -3; j <= 3; j++) {
    const g = f.offset(j * 3.25, -7, 0);
    g.drum(0, 0, 0.84, 0.099, 1.93, black);
    g.oval(0, 0, 1.84, 0.31, 0.31, 0.34, lit(0xf6f1dc, 1.36, 0xffc886));
  }
}

// The fixed eri nets point out into the lake. Stakes trace the long
// leader and the two wings of each arrow around the holding pocket.
export function eri(p, s, side) {
  const origin = p.water(s, side * 23, 0.045);
  const line = (x, y, u, v) => {
    const n = Math.ceil(Math.hypot(u - x, v - y) / 3.3);
    origin.beam(x, y, 0.22, u, v, 0.22, 0.15, 0x495948, 0.64);
    for (let j = 0; j < n; j++) {
      const a = x + ((u - x) * j) / n,
        b = y + ((v - y) * j) / n;
      const h = 3 + p.random() * 0.96;
      origin.drum(a, b, (h - 1) / 2, 0.116, h + 1, cedar);
      if (j % 2 === 0) origin.oval(a, b, 0.39, 0.36, 0.36, 0.31, 0xf0dcac);
    }
  };
  line(0, 0, 0, 66);
  for (const sign of [-1, 1]) {
    line(0, 76, sign * 21, 49);
    line(sign * 21, 49, sign * 8, 54);
    line(sign * 8, 54, sign * 4, 52);
    line(0, 76, sign * 6, 85);
    line(sign * 6, 85, 0, 91);
    origin.drum(sign * 6, 85, 2.23, 0.18, 5.4, black);
    origin.oval(sign * 6, 85, 4.88, 0.41, 0.41, 0.37, lit(0xf29534, 1.66, 0xffa951));
  }
  const boat = origin.offset(-7, 28, 0, 1.17);
  boat.oval(0, 0, 0.3, 6, 1.67, 0.95, 0xe3e2da);
  boat.oval(0, 0, 0.84, 4.78, 1.31, 0.59, 0x286685);
  for (const x of [-2, 0, 2]) boat.box(x, 0, 1.39, 0.49, 2.5, 0.13, 0xc3aa76);
  boat.box(-5.32, 0, 1.1, 0.82, 0.7, 1.49, black);
}
