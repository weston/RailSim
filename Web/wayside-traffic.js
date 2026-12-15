import { lit } from './wayside-light.js';
import { fieldTractor } from './wayside-hokkaido.js';

const rubber = 0x232733,
  glass = 0x284556,
  white = 0xf6f4e2,
  metal = 0xa3a7ae,
  orange = 0xef7913,
  blue = 0x3974aa;

function wheels(f, half, radius, ...axles) {
  f.oval(
    (axles.at(-1) + axles[0]) * 0.5,
    0,
    0.008,
    (axles.at(-1) - axles[0]) * 0.5 + 0.81,
    half + 0.08,
    0.011,
    0x343637,
  );
  for (const x of axles) {
    f.axle(x, 0, radius, radius, half * 2, rubber);
    for (const side of [-1, 1]) f.axle(x, side * half, radius, radius * 0.54, 0.04, metal);
  }
}
function lamps(f, end, half, z, rear) {
  for (const side of [-1, 1]) {
    f.box(end, side * (half - 0.17), z, 0.08, 0.24, 0.16, lit(rear ? 0xed3020 : 0xffecc0));
    f.box(end, side * (half - 0.12), z + 0.12, 0.07, 0.15, 0.07, orange);
  }
  f.box(end, 0, z - 0.09, 0.09, 0.35, 0.18, half < 0.9 ? 0xfac733 : white);
}

// Taxi rank outside the station. Reuse the crossing traffic's wheel
// assemblies and small lamps, with an illuminated roof marker.
export function taxi(f, body) {
  const dark = 0x172631;
  f.box(0, 0, 0.67, 4.68, 1.78, 0.74, body);
  f.box(-0.17, 0, 1.22, 2.86, 1.68, 0.61, glass);
  f.box(-0.17, 0, 1.56, 2.81, 1.76, 0.13, body);
  for (const sign of [-1, 1]) {
    f.box(-0.07, sign * 0.86, 1.22, 0.14, 0.07, 0.58, dark);
    f.box(-1.5, sign * 0.86, 1.22, 0.23, 0.07, 0.58, body);
    f.box(0, sign * 0.91, 0.81, 4.56, 0.045, 0.117, 0xbc351d);
    f.box(2.33 * sign, 0, 0.4, 0.12, 1.81, 0.14, metal);
  }
  f.box(2.34, 0, 0.75, 0.09, 0.96, 0.27, rubber);
  f.box(-0.3, 0, 1.76, 0.43, 0.65, 0.29, lit(0xffbd28, 1.2, 0xffbc41));
  wheels(f, 0.93, 0.35, -1.43, 1.41);
  lamps(f, 2.36, 0.91, 0.81, false);
  lamps(f, -2.36, 0.91, 0.81, true);
}

export function pickup(f, crop) {
  // The little farm truck has a drop-side bed. Onions travel upright in
  // their crates. Wakayama oranges are stacked in shallow vented trays.
  const onions = crop === 'onions';
  const apples = crop === 'apples';
  const body = onions || apples ? white : 0xa8d7e7;
  const box = onions ? 0x287e75 : apples ? 0xc28143 : 0xe46910;
  const rim = onions ? 0x19595a : apples ? 0xf2c57e : 0xffac1b;
  f.box(0, 0, 0.46, 3.36, 1.42, 0.31, rubber);
  f.box(1.04, 0, 0.82, 1.29, 1.59, 0.69, body);
  f.box(1.02, 0, 1.51, 1.19, 1.52, 0.75, glass);
  f.box(1, 0, 1.92, 1.32, 1.61, 0.13, body);
  f.box(0.44, 0, 1.51, 0.12, 1.59, 0.85, body);
  for (const d of [-1, 1]) {
    f.box(1.57, d * 0.74, 1.47, 0.08, 0.09, 0.85, body);
    f.box(0.69, d * 0.806, 1.07, 0.23, 0.079, 0.057, rubber);
    f.box(0.95, d * 0.799, 0.77, 1.27, 0.048, 0.054, onions ? 0x328468 : apples ? 0xad1e24 : 0xe7812e);
    f.box(1.47, d * 0.9, 1.32, 0.14, 0.27, 0.19, rubber);
    f.box(-0.65, d * 0.77, 0.85, 2.01, 0.09, 0.45, body);
  }
  f.box(-0.65, 0, 0.63, 2.04, 1.59, 0.11, body);
  f.box(-1.64, 0, 0.85, 0.12, 1.6, 0.45, body);
  wheels(f, 0.82, 0.33, -1.13, 1.19);
  lamps(f, 1.68, 0.79, 0.81, false);
  lamps(f, -1.7, 0.79, 0.61, true);
  if (crop === 'fish') {
    // Insulated boxes by the ice house at Yui.
    for (const x of [-1.29, -0.66, -0.03])
      for (let i = 0; i < 3; i++) {
        f.box(x, 0, 0.85 + 0.36 * i, 0.57, 1.32, 0.32, white);
        f.box(x, 0, 1.01 + 0.36 * i, 0.61, 1.36, 0.07, 0xa3c9ce);
      }
    return;
  }
  for (const d of [-1, 1])
    for (let i = 0; i < 3; i++) {
      const g = f.offset(-1.29 + i * 0.63, d * 0.36, 0.68);
      for (let j = 0; j < (onions ? 2 : 3); j++) {
        const z = j * 0.32 + 0.16;
        g.box(0, 0, z, 0.58, 0.66, 0.29, box);
        for (const h of [-0.07, 0.07]) g.box(0, 0, z + h, 0.59, 0.68, 0.038, rim);
      }
      for (const x of [-0.16, 0.16])
        for (const y of [-0.14, 0.14]) {
          if (onions) {
            g.drum(x, y, 0.81, 0.098, 0.42, 0xe4e3b8);
            g.beam(x, y, 0.97, x * 1.55, y * 1.46, 1.54 + x * d, 0.17, i % 2 ? 0x529942 : 0x34704c);
          } else g.oval(x, y, 0.99, 0.14, 0.14, 0.14, apples ? 0xe2271c : 0xff8d08);
        }
    }
}

export function tanker(f) {
  f.box(0, 0, 0.86, 8.26, 2.34, 0.48, rubber);
  f.box(3.16, 0, 1.23, 2.08, 2.42, 1.25, white);
  f.box(3.16, 0, 2.39, 2.04, 2.35, 1.16, glass);
  f.box(3.16, 0, 3.04, 2.17, 2.49, 0.24, white);
  f.box(3.16, 0, 1.62, 2.13, 2.47, 0.31, blue);
  for (const d of [-1, 1]) {
    f.box(2.33, d * 1.15, 2.4, 0.52, 0.17, 1.21, white);
    f.box(4.03, d * 1.14, 2.4, 0.14, 0.16, 1.23, white);
    f.box(2.63, d * 1.22, 1.82, 0.31, 0.08, 0.078, rubber);
    f.box(-0.41, d * 1.17, 0.58, 2.21, 0.09, 0.12, metal);
    f.box(3.11, d * 1.22, 1.11, 1.51, 0.13, 0.17, white);
    f.box(3.92, d * 1.36, 2.36, 0.22, 0.43, 0.43, rubber);
  }
  const g = f.offset(-1, 0, 2.17, Math.PI / 2);
  g.axle(0, 0, 0, 1.15, 5.58, 0xd9dcdb);
  for (const y of [-2.79, 2.79]) g.oval(0, y, 0, 1.15, 0.29, 1.15, metal);
  for (const y of [-2.25, -0.75, 0.75, 2.25]) g.axle(0, y, 0, 1.18, 0.16, metal);
  g.box(0, 0, 0, 2.34, 5.52, 0.23, blue);
  g.box(0, 0, 1.21, 0.7, 4.83, 0.15, metal);
  for (const y of [-1.42, 1.42]) g.drum(0, y, 1.33, 0.37, 0.16, blue);
  wheels(f, 1.21, 0.52, -3.15, -1.85, 3);
  lamps(f, 4.2, 1.16, 0.98, false);
  lamps(f, -4.13, 1.16, 0.88, true);
}

// Full-length highway coach in the bus bays by Shin-Yatsushiro.
export function highwayCoach(f, paint, stripe) {
  f.box(0, 0, 1.22, 11.78, 2.46, 1.48, paint);
  f.box(0, 0, 2.55, 11.74, 2.44, 1.21, glass);
  f.box(0, 0, 3.26, 11.83, 2.48, 0.23, paint);
  f.box(-0.44, 0, 3.51, 4.41, 2.13, 0.29, metal);
  f.box(-5.82, 0, 2.51, 0.19, 2.48, 1.26, paint);
  for (let i = -3; i <= 3; i++) f.box(i * 1.39, 0, 2.58, 0.095, 2.48, 1.24, rubber);
  for (const d of [-1, 1]) {
    f.beam(-5.87, 1.24 * d, 1.61, -0.13, 1.24 * d, 0.97, 0.07, stripe, 0.19);
    f.beam(-0.13, 1.24 * d, 0.97, 5.84, 1.24 * d, 1.46, 0.07, stripe, 0.17);
    f.box(5.71, d * 1.39, 2.62, 0.24, 0.29, 0.38, rubber);
  }
  f.box(5.1, 1.26, 1.8, 1.05, 0.12, 2.46, glass);
  f.box(5.81, 0, 3.01, 0.19, 1.89, 0.28, lit(0xffd36b, 0.63));
  wheels(f, 1.24, 0.54, -3.28, 3.22);
  lamps(f, 5.91, 1.18, 0.91, false);
  lamps(f, -5.91, 1.18, 0.91, true);
}

function bus(f) {
  const paint = 0xf0b738;
  f.box(0, 0, 1.13, 7.33, 2.28, 1.19, paint);
  f.box(0, 0, 2.29, 7.28, 2.25, 1.16, glass);
  f.box(0, 0, 2.98, 7.36, 2.33, 0.24, white);
  f.box(-0.3, 0, 3.21, 3.41, 1.53, 0.27, metal);
  f.box(0, 0, 1.37, 7.36, 2.31, 0.2, white);
  for (let x = -3.48; x <= 3.5; x += 1.14) f.box(x, 0, 2.29, 0.11, 2.29, 1.18, paint);
  for (const side of [-1, 1]) {
    f.box(3.46, side * 1.27, 2.41, 0.19, 0.35, 0.29, rubber);
    f.box(0, side * 1.15, 1.03, 7.29, 0.05, 0.088, 0xd4772e);
    if (side > 0) {
      f.box(1.64, side * 1.16, 1.62, 0.94, 0.052, 1.98, glass);
      f.box(1.64, side * 1.2, 1.62, 0.05, 0.052, 1.98, paint);
    }
  }
  wheels(f, 1.16, 0.48, -2.33, 2.53);
  lamps(f, 3.67, 1.12, 0.91, false);
  lamps(f, -3.67, 1.12, 0.91, true);
}

export function waitingTraffic(f, kind, side) {
  // Approach on the left. The driver sees the load in profile through
  // the windscreen. These vehicles remain beyond the white stop line.
  const front = f.plot.spacing ? 12.28 : 7.66;
  const park = (length) => f.offset(side * 1.53, side * (front + length), -0.069, (-side * Math.PI) / 2);
  if (kind === 'tractor') fieldTractor(park(3.18), true);
  else if (kind === 'milk') tanker(park(4.22));
  else if (kind === 'bus') bus(park(3.68));
  else pickup(park(1.71), kind);
}
