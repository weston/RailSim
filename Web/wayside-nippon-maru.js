import * as T from 'three';
import { lit } from './wayside-light.js';

const white = 0xf9f8ed,
  ink = 0x303e4c,
  teak = 0xae7641;
const canvas = lit(white, 0.48, 0xffdfaf);
const bulbs = lit(white, 1.7, 0xffcf92);

// One closed, gently billowing sail shared by all three square-rigged
// masts. Taper each cloth towards the head and lift its lower corners.
export function squareSail() {
  const geo = new T.BoxGeometry(1, 1, 1, 1, 6, 5);
  const v = geo.attributes.position;
  for (let i = 0; i < v.count; i++) {
    const y = v.getY(i),
      z = v.getZ(i),
      edge = 4 * y * y;
    const billow = (1 - edge) * (1 - 4 * z * z);
    v.setXYZ(i, 0.013 * v.getX(i) + 0.12 * billow, y * (0.89 - 0.22 * z), z + 0.123 * edge * (0.5 - z));
  }
  geo.computeVertexNormals();
  return geo;
}

// Nippon Maru in the old stone dock, with her sails out for the day.
// The aft mast carries a fore-and-aft sail. She stays at water level
// while the approach to Yokohama descends beside the quay.
export function barque(p) {
  const f = p.water(80, 23);
  f.box(0, 0, 1.97, 64, 9.86, 4.31, white);
  f.box(0, 0, 0.29, 64.09, 9.91, 0.72, ink);
  f.box(0, 0, 4.16, 64.21, 10.05, 0.22, teak);
  f.oval(-31, 0, 2, 5.56, 4.95, 2.08, white);
  for (const d of [-1, 1]) {
    f.beam(31.84, d * 2.41, 2.34, 40, 0, 2.83, 4.71, white, 4.23);
    f.box(0, d * 4.98, 3.61, 64.16, 0.14, 0.14, ink);
    f.box(0, d * 5.06, 4.95, 64.08, 0.091, 0.095, bulbs);
    for (let j = -14; j <= 14; j++) f.box(j * 2.14, d * 4.94, 2.68, 0.59, 0.11, 0.42, ink);
    for (let x = -27; x <= 27; x += 18) f.oval(x, d * 3.86, 5.41, 3.31, 1.05, 0.84, 0xcc652b);
  }
  f.box(-4, 0, 5.29, 44, 6.12, 2.16, white);
  f.box(-4, 0, 5.71, 44.12, 6.17, 0.62, ink);
  f.beam(30, 0, 4.46, 49, 0, 8.37, 0.5, teak);
  const heights = [28, 37, 39, 35];
  for (let i = 0; i < 4; i++) {
    const x = -26 + 16.7 * i,
      h = heights[i];
    f.drum(x, 0, (h + 4) / 2, 0.34, h - 4, teak);
    f.drum(x, 0, h + 0.24, 0.32, 0.46, bulbs);
    if (i) f.beam(x - 16.7, 0, heights[i - 1] - 0.44, x, 0, h - 0.44, 0.087, ink);
    for (const d of [-1, 1]) f.beam(x - 5, d * 4.71, 4.31, x, 0, h - 2, 0.084, ink);
    if (!i) {
      const g = f.offset(x - 4.12, 0, 0, Math.PI / 2);
      g.box(0, 0, 8.47, 0.26, 9.5, 0.23, teak);
      g.solid('cloth', 0, 0, 14.36, 6.9, 8.1, 11.43, canvas);
      continue;
    }
    const g = f.offset(x + 0.4, 0, 0, -0.34);
    for (let j = 0; j < 5; j++) {
      const dz = (h - 10) / 5,
        w = 17.94 - 1.68 * j,
        z = 8 + dz * j;
      g.box(0, 0, z + dz, 0.31, w, 0.26, teak);
      g.solid('cloth', 0, 0, z + dz * 0.48, w, w, dz * 0.88, canvas);
      for (const d of [-1, 1])
        g.beam(0, d * w * 0.49, z + dz, 0, d * (w - 1.68) * 0.49, z + dz + 1.61, 0.063, ink);
    }
  }
  for (let j = 0; j < 4; j++) f.beam(47, 0, 7.99, 24.1, 0, 16 + 5.8 * j, 0.084, ink);
  // The quay follows the grade. The hull follows the level water.
  const landing = p.at(54, 9.28, -0.72);
  const gate = f.offset(-18, -4.7, 4.36);
  gate.join(landing, 1.99, white, 0.29);
  for (const d of [-1, 1]) {
    gate.offset(d, 0, 1).join(landing.offset(d, 0, 1), 0.083, ink);
    for (const end of [gate, landing]) end.box(d, 0, 0.53, 0.119, 0.118, 1.09, white);
  }
}
