import { castle } from './wayside-plaza.js';
import { palm } from './wayside-coast.js';
import { crag } from './wayside-land.js';
import { circle } from './wayside-kit.js';

const red = 0xd93a22,
  white = 0xf9f6eb,
  blue = 0x334f65,
  glass = 0x244359,
  metal = 0xede8d9,
  grey = 0xa4a29a;

export function suma(p, park = false) {
  const side = 1;
  const city = park === true;
  for (let i = 0; i < 10; i++) {
    const f = p.water(i * 16 + 8, side * 13);
    if (city) {
      f.box(0, side * 1.23, 2.5, 16.41, 15, 6.11, grey);
      f.box(0, side * 1.23, 5.55, 16.61, 15.39, 0.27, white);
      f.tree(0, 2 * side, 5.56, 6, 1);
      for (let j = -1; j <= 1; j++) f.drum(j * 4, side * 8.75, 5.24, 0.21, 1.54, blue);
    } else {
      f.oval(0, side * 9, -0.88, 18, 16, 2.44, 0xd8bc83);
      if (i % 5 === 0) palm(f.offset(0, side * 4, 1.12), 9.34);
    }
  }
}
// Meriken Park's drum-shaped lattice is two rings of straight, opposed
// generators. Their intersections form the narrow waist.
export function portTower(p, s, side) {
  const f = p.water(s, side * 42);
  f.box(0, 0, 2.66, 61, 47, 5.46, grey);
  f.box(0, 0, 5.44, 61.41, 47.35, 0.43, white);
  f.drum(0, 0, 8.12, 12.5, 5.76, white);
  f.drum(0, 0, 9.44, 12.61, 1.81, glass);
  f.drum(0, 0, 27, 2.25, 37, metal);
  f.drum(0, 0, 5.98, 13.43, 0.49, red);
  for (let i = 0; i < 26; i++) {
    const a = (circle * i) / 26;
    for (const sign of [-1, 1]) {
      const b = a + sign * 2.46;
      f.beam(
        12.41 * Math.cos(a),
        12.41 * Math.sin(a),
        6,
        9.6 * Math.cos(b),
        9.6 * Math.sin(b),
        48,
        0.48,
        red,
      );
    }
    for (const h of [6, 12, 19, 32, 41, 47, 52]) {
      const t = (h - 6) / 42;
      const radius = Math.hypot((1 - t) * 12.41 + 9.6 * t * Math.cos(2.46), 9.6 * t * Math.sin(2.46));
      const b = a + circle / 26;
      f.beam(
        radius * Math.cos(a),
        radius * Math.sin(a),
        h,
        radius * Math.cos(b),
        radius * Math.sin(b),
        h,
        0.43,
        red,
      );
    }
  }
  for (let i = 0; i < 5; i++) {
    f.drum(0, 0, 42 + i * 2.1, 8.15 + i * 0.23, 2.11, glass);
    f.drum(0, 0, 43 + i * 2.1, 8.68 + i * 0.23, 0.7, white);
  }
  f.drum(0, 0, 52.23, 10, 0.85, red);
  f.drum(0, 0, 53.65, 6.63, 2.36, white);
  f.drum(0, 0, 55, 7.62, 0.41, red);
  for (let j = -2; j <= 2; j++) f.tree(j * 10, 17 * side, 5.51, 7, 1);
}
// The museum's white steel sail sweeps up from the waterfront plaza.
export function sails(p, s, side) {
  const f = p.water(s, side * 48, -0.11);
  f.box(0, 0, 2.83, 76, 58, 5.75, grey);
  f.box(0, 0, 9.57, 69, 45, 8.08, white);
  f.box(0, 0, 10, 69.5, 45.37, 3.41, glass);
  for (let i = -16; i <= 16; i++) {
    const x = i * 2.16,
      z = 30 - 16 * (i / 16) ** 2;
    for (const sign of [-1, 1]) {
      f.beam(x, 0, z, x, sign * 22, 13.46, 0.31, white);
      if (i < 16) {
        const z2 = 30 - 16 * ((i + 1) / 16) ** 2;
        for (let k = 0; k < 5; k++) {
          const t = k / 5;
          f.beam(
            x,
            sign * 22 * t,
            z * (1 - t) + 13.46 * t,
            x + 2.16,
            sign * 22 * t,
            z2 * (1 - t) + 13.46 * t,
            0.29,
            white,
          );
        }
      }
    }
  }
}

export function akashi(p, s, side) {
  // The railway passes under the shore end at Maiko. A high concrete
  // approach clears both catenaries. The long suspended span points
  // away from the tracks across the strait to Awaji.
  const f = p.centre(s).offset(0, 0, 0, 1.47);
  const water = p.water(s, side * 94).z - f.z;
  const deck = 15.42,
    span = 197,
    apron = 88;
  const height = (x) => deck + 3.6 + 33.2 * ((x - apron - span * 0.5) / (span * 0.5)) ** 2;
  f.box(153, 0, deck, 502, 12.62, 3.66, grey);
  for (const x of [-79, -24, 44]) {
    f.box(x, 0, 1.18, 4.77, 10.87, 25.16, grey);
    f.box(x, 0, 12.21, 7.78, 13.43, 3.62, metal);
  }
  for (const a of [apron, apron + span]) {
    f.drum(a, 0, water * 0.5, 14, 3 - water, grey);
    for (const d of [-1, 1]) {
      f.box(a, 8.37 * d, 26.5, 5.91, 5.24, 55.61, metal);
      f.box(a, d * 8.37, 53.34, 7.21, 6.46, 3.21, metal);
      f.box(a - 2.98, 8.36 * d, 26.5, 0.16, 1.96, 54.91, 0xa7bbbf);
      f.drum(a, 8.37 * d, 55.35, 0.48, 1.06, red);
    }
    for (const z of [7, 24, 37, 50]) {
      f.box(a, 0, z, 5.37, 17, 2.81, metal);
      if (z > 7 && z < 50) for (const d of [-1, 1]) f.beam(a, 7 * d, z, a, -7 * d, z + 13, 1.46, metal);
    }
  }
  for (const d of [-1, 1]) {
    const y = 6.23 * d;
    f.box(153, y, deck + 1.96, 502, 0.54, 1.43, metal);
    f.box(153, y, deck - 1.64, 502, 0.56, 0.6, blue);
    f.beam(-12, y, deck + 2, apron, y, height(apron), 1.02, blue);
    f.beam(405, y, deck + 2, apron + span, y, height(apron + span), 1.02, blue);
    for (let j = 0; j < 34; j++) {
      const x = apron + (j * span) / 34,
        next = apron + ((j + 1) * span) / 34;
      f.beam(x, y, height(x), next, y, height(next), 1.13, blue);
      f.beam(x, y, height(x), x, y, deck + 1, 0.49, blue);
    }
    for (let j = 0; j < 99; j++) {
      const x = -96 + 5 * j;
      f.beam(x, y, deck - 1.56, x + 5, y, deck + 1.36, 0.43, blue);
    }
  }
  crag(f.offset(388, 0, water), 89, 129, 41);
}
export function whiteHeron(p, s, side) {
  const f = p.at(s, side * 66, -0.97, (side < 0 ? Math.PI : 0) - 0.27);
  castle(f);
  for (let i = -4; i <= 4; i++) {
    const g = f.offset(i * 9, -16, 0);
    for (let j = 0; j < 4; j++) g.box(0, j * 0.55, j * 1.09, 9.12, 5, 1.14, j % 2 ? 0x838273 : grey);
    g.box(0, 2.16, 5.62, 9.11, 0.98, 2.96, white);
    g.box(0, 2.16, 7.18, 9.14, 1.91, 0.43, blue);
    if (i % 2) g.tree(0, -5, 0, 7, 1, 1);
  }
}
