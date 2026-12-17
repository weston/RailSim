import { lit } from './wayside-light.js';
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
      // Meriken Park. A waterside path and inset lawns connect the
      // museum to the lookout. Leave the entrances clear of bollards.
      f.box(0, 1.23, 5.55, 16.61, 15.39, 0.27, 0xb9aa94);
      f.box(0, -2.84, 5.68, 16.48, 3.91, 0.15, 0xae6b52);
      f.box(0, 1.26, 5.83, 12.9, 3.77, 0.44, grey);
      f.box(0, 1.26, 6.05, 12.47, 3.39, 0.13, 0x64873f);
      f.tree(-1.64, 1.31, 6.08, 6 + 0.5 * (i % 3), 1);
      const index = p.block * 10 + i;
      if (index % 3 === 0) {
        f.drum(4, 1.31, 8.71, 0.12, 5.62, blue);
        f.beam(4, 1.31, 11.42, 4, 2.65, 11.83, 0.14, blue);
        f.drum(4, 2.64, 11.75, 0.43, 0.15, lit(white, 1.47, 0xffce8f));
      } else {
        f.box(3, -0.95, 6.22, 3.21, 0.64, 0.19, 0x784531);
        f.box(3, -0.68, 6.56, 3.24, 0.17, 0.52, 0x91543a);
        for (const x of [1.69, 4.31]) f.box(x, -0.95, 5.94, 0.16, 0.54, 0.55, blue);
      }
      const along = i * 16 + 8;
      if (!p.near('portTower', along, 34) && !p.near('sails', along, 43)) {
        for (const x of [-4, 4]) f.drum(x, 8.45, 5.72, 0.27, 1.17, blue);
        if (index % 3 === 2) {
          f.axle(0, 8.87, 5.2, 0.73, 0.34, blue);
          f.axle(0, 9.06, 5.2, 0.39, 0.13, grey);
        }
      }
    } else {
      f.oval(0, side * 9, -0.88, 18, 16, 2.44, 0xd8bc83);
      if (i % 5 === 0 && !p.near('ijokaku', i * 16 + 8, 40)) palm(f.offset(0, side * 4, 1.12), 9.34);
    }
  }
}
// Meriken Park's drum-shaped lattice is two rings of straight, opposed
// generators. Their intersections form the narrow waist.
export function portTower(p, s, side) {
  const f = p.water(s, side * 42);
  f.box(0, 0, 2.66, 61, 47, 5.46, grey);
  f.box(0, 0, 5.44, 61.41, 47.35, 0.43, 0xb9aa94);
  // Frame the observation deck below the E233 cab roof on the return.
  const legs = lit(red, 0.8, 0xff3016);
  const rings = lit(red, 1.21, 0xff3016);
  f.drum(0, 0, 7.84, 10.34, 5.04, white);
  f.drum(0, 0, 8.79, 10.45, 1.63, lit(glass, 0.24, 0xffc892));
  f.drum(0, 0, 19.35, 1.88, 24.6, metal);
  f.drum(0, 0, 5.98, 11.18, 0.49, rings);
  for (let i = 0; i < 26; i++) {
    const a = (circle * i) / 26;
    for (const sign of [-1, 1]) {
      const b = a + sign * 2.46;
      f.beam(
        8.89 * Math.cos(a),
        8.89 * Math.sin(a),
        6,
        6.83 * Math.cos(b),
        6.83 * Math.sin(b),
        34,
        0.32,
        legs,
      );
    }
    for (const h of [6, 10, 15, 23, 29, 33]) {
      const t = (h - 6) / 28;
      const radius = Math.hypot((1 - t) * 8.89 + 6.83 * t * Math.cos(2.46), 6.83 * t * Math.sin(2.46));
      const b = a + circle / 26;
      f.beam(
        radius * Math.cos(a),
        radius * Math.sin(a),
        h,
        radius * Math.cos(b),
        radius * Math.sin(b),
        h,
        0.36,
        rings,
      );
    }
  }
  for (let i = 0; i < 5; i++) {
    f.drum(0, 0, 28.92 + i * 1.74, 5.87 + i * 0.19, 1.75, lit(glass, 0.7, 0xffce84));
    f.drum(0, 0, 29.76 + i * 1.74, 6.3 + i * 0.19, 0.53, lit(white, 0.47, 0xb6d1fa));
  }
  f.drum(0, 0, 37.26, 7.36, 0.94, rings);
  f.drum(0, 0, 38.64, 5.44, 1.96, white);
  f.drum(0, 0, 39.74, 6.23, 0.36, rings);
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
      f.beam(x, 0, z, x, sign * 22, 13.46, 0.31, lit(white, 0.94, 0x8ee5d6));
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
            lit(white, 0.82, 0x8ee5d6),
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
  // Akashi's on-the-hour rainbow, continuous along the anchor cables.
  const rainbow = [0xff052b, 0xff6105, 0xffc711, 0x13ef2a, 0x09d4ff, 0x2445ff, 0xb20cf5].map((hue) =>
    lit(0x74879e, 1.51, hue),
  );
  const water = p.water(s, side * 94).z - f.z;
  // About a tenth of the span and tower height. Keep the whole
  // catenary below the concrete approach at the shoreline.
  const deck = 12.24,
    span = 197,
    // The longer tickets straighten the approach beside Maiko Park.
    // Bring the first tower one metre inshore per extra 160 m cell
    // so the braces clear the cab pillar before the overhead crossing.
    apron = 80 - Math.min(20, Math.max(0, (p.length - 2880) / 160));
  const height = (x) => deck + 2.81 + 15.88 * ((x - apron - span * 0.5) / (span * 0.5)) ** 2;
  f.box(153, 0, deck, 502, 12.62, 3.66, grey);
  for (const x of [-79, -24, 44]) {
    f.box(x, 0, 0.36, 4.77, 10.87, 23.18, grey);
    f.box(x, 0, 9.13, 7.78, 13.43, 3.62, metal);
  }
  for (const a of [apron, apron + span]) {
    f.drum(a, 0, water * 0.5, 14, 3 - water, grey);
    for (const d of [-1, 1]) {
      f.box(a, 8.37 * d, 15.07, 4.08, 3.42, 34.9, 0x72849b);
      f.box(a, d * 8.37, 31.49, 4.28, 3.76, 1.46, 0x8597af);
      f.box(a - 2.09, 8.36 * d, 15.07, 0.16, 1.53, 34.57, lit(metal, 0.32, 0xa4ccfa));
      f.drum(a, 8.37 * d, 32.91, 0.48, 1.06, lit(red, 1.65, 0xff241d));
    }
    // Full X braces seen from Maiko, including one below the road.
    // Put the diagonal chords on separate faces where they cross.
    f.box(a, 0, 30.81, 3.78, 17, 1.18, 0x6e7f92);
    for (const [lo, hi] of [
      [1, 10.7],
      [14, 19.6],
      [19.6, 25.2],
      [25.2, 30.8],
    ]) {
      for (const d of [-1, 1]) {
        const at = a + d * 0.62;
        f.beam(at, -7 * d, lo, at, 7 * d, hi, 1.08, 0x8597af);
      }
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
      const mid = (x + next) / 2;
      f.box(mid, y, height(mid) + 0.59, 1.26, 1.33, 1.16, rainbow[Math.floor(j / 5)]);
      f.beam(x, y, height(x), x, y, deck + 1, 0.49, blue);
    }
    for (let j = 0; j < 16; j++) {
      const t = (j + 0.5) / 16;
      const z = deck + 2.59 + t * (height(apron) - deck - 2);
      const light = rainbow[Math.floor(((15 - j) * rainbow.length) / 16)];
      f.box(-12 + (apron + 12) * t, y, z, 1.24, 1.25, 1.16, light);
      f.box(405 + (apron + span - 405) * t, y, z, 1.24, 1.25, 1.16, light);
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

// Maiko Park. Ijokaku's three octagonal storeys, shuttered openings,
// dormers and steep copper roof sit below the suspension span.
export function ijokaku(p, s, side) {
  const f = p.water(s, side * 30);
  const mint = 0x9cd4ae,
    sash = 0x406651,
    cream = 0xe6dbbb;
  f.box(0, 0, 1.9, 64, 32, 5.52, grey);
  f.box(0, 0, 4.75, 64.41, 32.17, 0.39, 0x788e4b);
  for (let j = 0; j < 5; j++) f.box(0, 16 + j, 4.51 - j * 0.43, 64.41, 2.44, 0.52, white);
  for (const sign of [-1, 1]) {
    f.box(sign * 31, 0, 4.76, 1.94, 32.34, 0.49, white);
    for (let j = -2; j < 3; j++) f.oval(sign * 26, j * 5, 5.46, 2.51, 3.32, 1.36, 0x51642a);
  }
  const a = f.offset(-7, 0, 4.97);
  a.drum(0, 0, 7.48, 5.58, 15.02, mint);
  for (let i = 0; i < 8; i++) {
    const g = a.offset(0, 0, 0, (i * circle) / 8);
    g.box(0, -5.84, 7.42, 4.96, 0.79, 14.92, mint);
    for (let j = 0; j < 3; j++) {
      const z = 2.42 + j * 4.93;
      g.box(0, -6.22, z - 2.27, 5.3, 0.55, 0.25, sash);
      g.windows(0, -6.29, z, 1.56, 0.2, 2.51, glass);
      for (const d of [-1, 1]) {
        g.box(1.12 * d, -6.32, z, 0.61, 0.22, 2.51, sash);
        g.beam(0, -6.27, z + 1.81, 1.51 * d, -6.27, z + 1.26, 0.32, cream, 0.22);
      }
    }
    g.box(0, -6.24, 15.12, 5.76, 1.3, 0.7, sash);
    for (let j = 0; j < 9; j++)
      g.beam(
        0,
        -6.84 + j * 0.76,
        15.34 + j * 0.96,
        0,
        -6.08 + j * 0.76,
        16.3 + j * 0.96,
        5.74 - 0.63 * j,
        i % 2 ? sash : 0x8cae95,
        0.33,
      );
    if (i % 2 === 0) {
      g.box(0, -5.88, 16.27, 2.46, 0.77, 1.76, glass);
      for (const d of [-1, 1]) g.beam(d * 1.5, -5.92, 16.91, 0, -5.92, 18.47, 2.02, sash, 0.37);
    }
  }
  a.drum(0, 0, 24.19, 0.12, 3.58, blue);
  const h = f.offset(9, 0, 4.92);
  h.box(0, 0, 4.74, 20, 14, 9.61, cream);
  for (const d of [-1, 1]) {
    h.beam(0, d * 8, 9.56, 0, 0, 13.51, 21, blue, 0.55);
    for (let j = -2; j <= 2; j++)
      for (const z of [2.51, 7.17]) {
        h.windows(j * 3.72, 7 * d, z, 1.87, 0.3, 2.74, glass);
        h.box(j * 3.72, 7 * d, z + 1.56, 2.68, 0.58, 0.35, white);
      }
  }
}
