import { gate } from './wayside-historic.js';
import { lit } from './wayside-light.js';

// One torii stands out in the lake. Across the railway the
// two lanterns frame the entrance to the shrine on the wooded bank.
const timber = 0x694130,
  cedar = 0x9b6846,
  roof = 0x523e3a,
  eaves = 0x2b3239,
  rope = 0xe6c589,
  stone = 0xa9a599,
  orange = lit(0xc52e19, 0.32, 0xfb4617);

function lantern(f) {
  f.box(0, 0, 0.28, 1.19, 1.19, 0.66, stone);
  f.box(0, 0, 1.47, 0.27, 0.27, 2.37, orange);
  f.box(0, 0, 2.51, 1.15, 1.15, 0.29, orange);
  f.box(0, 0, 3.14, 0.94, 0.94, 1.04, lit(0xffe8af, 2.3, 0xffab48));
  for (const d of [-1, 1])
    for (const v of [-1, 1]) f.box(d * 0.44, v * 0.44, 3.14, 0.13, 0.13, 1.17, orange);
  f.box(0, 0, 3.72, 1.54, 1.54, 0.24, eaves);
  f.solid('attic', 0, 0, 4.05, 1.52, 1.52, 0.47, roof);
  f.box(0, 0, 4.31, 1.57, 0.25, 0.19, eaves);
}

function canopy(f) {
  // Two curving roof planes and the gable over the approach.
  f.solid('attic', 0, 0, 6.71, 12.32, 8.34, 3.82, timber);
  f.box(0, 0, 8.83, 13.47, 0.81, 0.49, eaves);
  for (const d of [-1, 1]) {
    for (let i = 0; i < 5; i++) {
      const a = i / 5,
        b = (i + 1) / 5;
      const z = (t) => 5.51 + 3.11 * t * t;
      f.beam(0, d * 5.51 * (1 - a), z(a), 0, d * 5.51 * (1 - b), z(b), 15.9 - a * 3.6, roof, 0.48);
    }
    f.beam(0, 5.53 * d, 5.39, 0, 4.76 * d, 5.34, 15.83, eaves, 0.27);
    for (const k of [-1, 1]) {
      f.beam(6.29 * k, 0, 8.91, k * 7.6, d * 5.66, 5.91, 0.48, eaves, 0.43);
      f.beam(5.77 * k, d * 5.34, 5.37, 8.77 * k, d * 5.47, 5.98, 0.83, eaves, 0.36);
      f.beam(5.81 * k, d * 4.89, 5.59, 8.58 * k, d * 5.04, 6.14, 1.39, roof, 0.21);
    }
    for (const [x, z, u, h] of [
      [0, 8.37, 1.26, 6.81],
      [1.26, 6.81, 2.29, 6.17],
      [2.29, 6.17, 4.27, 5.89],
    ]) {
      f.beam(x * d, -4.82, z, u * d, -4.82, h, 4.54, roof, 0.46);
      f.beam(x * d, -7.17, z, u * d, -7.17, h, 0.34, eaves, 0.61);
    }
    f.beam(d * 2.74, -7.12, 5.84, 0, -7.12, 7.94, 0.28, cedar);
    f.oval(d * 6.56, 0, 8.89, 0.39, 0.53, 0.58, eaves);
  }
  f.box(0, -4.98, 8.53, 0.47, 4.93, 0.52, eaves);
  f.offset(0, -5.26, 0, Math.PI / 2).solid('attic', 0, 0, 6.65, 2.96, 5.54, 2.31, timber);
}

function hall(f) {
  f.box(0, 0, 0.42, 13.6, 9.29, 0.93, timber);
  f.box(0, 0, 0.98, 14.1, 9.64, 0.28, cedar);
  f.box(0, 0.32, 2.94, 11.27, 6.78, 3.91, 0x533729);
  for (const d of [-1, 1]) {
    f.box(d * 3.53, -3.18, 3, 3.41, 0.23, 3.32, 0xc0956b);
    for (let i = -5; i <= 5; i++) f.box(3.53 * d + i * 0.31, -3.34, 3, 0.13, 0.15, 3.36, timber);
    for (const y of [-3.72, -1.08, 1.56, 3.8]) f.drum(d * 5.88, y, 2.99, 0.27, 4.09, timber);
    f.drum(d * 1.77, -5.4, 2.98, 0.26, 5.69, cedar);
    f.box(d * 1.77, -5.4, 0.27, 0.84, 0.84, 0.54, stone);
    f.beam(0, -5.77, 3.75, d * 1.77, -5.77, 4.27, 0.14, rope);
    f.beam(d * 0.81, -5.77, 3.96, d * 1.01, -5.77, 3.56, 0.21, 0xfffdf5);
    f.beam(d * 1.01, -5.77, 3.56, d * 0.85, -5.77, 3.26, 0.21, 0xfffdf5);
    f.box(0, d * 4.11, 4.73, 12.78, 0.52, 0.43, timber);
  }
  f.box(0, 0, 5.05, 13.48, 8.87, 0.79, cedar);
  f.box(0, -5.41, 5.48, 7.34, 0.63, 0.67, timber);
  f.drum(0, -5.87, 2.27, 0.074, 2.98, rope);
  for (let i = 0; i < 4; i++)
    f.box(0, -4.97 - i * 0.36, 0.46 - i * 0.13, 3.12, 0.36, 0.97 - i * 0.26, stone);
  canopy(f);
}

export function shirahige(p, s, side) {
  const f = p.at(s, side * 17.98, 2.61, Math.PI - 0.32);
  f.box(0, 0, -2.74, 19.57, 12.76, 5.44, 0x8f8b7c);
  f.box(0, 0, -0.13, 19.74, 12.92, 0.29, 0xe2d7c5);
  for (let i = 0; i < 8; i++) {
    const z = 3.74 - i * 0.41;
    f.box(0, -6.67 - i * 0.47, z / 2 - 4.08, 7.86, 0.47, z, stone);
  }
  for (const d of [-1, 1]) {
    lantern(f.offset(d * 4.94, -5.32, 0));
    for (let i = -1; i <= 1; i++) {
      const h = 15.6 + 2.31 * Math.sin(4 * d + i);
      f.solid('sugi', d * (10.41 + i * 0.67), 4 * i + 2.87, -3.81, h * 0.39, h * 0.39, h, 0xffffff);
    }
  }
  hall(f);
  gate(f.offset(0, -8.13, -1.82), 0.86, orange);
}
