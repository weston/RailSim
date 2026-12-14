// A single-ended KiHa 185 changes direction at the junction workshops.
// It is part of the scenery, with no path or stop on either playable line.
import { lit } from './wayside-light.js';

const steel = 0x839299,
  rim = 0xe1e0d4,
  dark = 0x283239,
  green = 0x14715f,
  glass = 0x23404d;
const gauge = 1.067 / 2;

function railcar(f) {
  f.box(0, 0, 1.98, 19.84, 2.89, 2.71, 0xb9bcb9);
  f.box(0, 0, 3.44, 19.6, 2.68, 0.26, rim);
  f.box(0.4, 0, 0.4, 9.41, 2.25, 0.68, dark);
  for (const d of [-1, 1]) {
    f.box(5 * d, 0, 3.71, 3.18, 1.63, 0.35, steel);
    f.box(d * 7, 0, 0.43, 3.33, 1.88, 0.59, dark);
    for (const x of [d * 7 - 1.03, d * 7 + 1.03]) {
      for (const y of [-gauge, gauge]) f.axle(x, y, 0.39, 0.39, 0.14, 0x3c4547);
    }
    f.box(0.51, 1.453 * d, 1.36, 18.75, 0.064, 0.35, green);
    f.box(0.51, 1.453 * d, 3.04, 18.75, 0.064, 0.33, green);
    for (let j = -3; j <= 3; j++) f.box(0.47 + j * 2.08, 1.46 * d, 2.24, 1.91, 0.08, 1, glass);
    for (const x of [-7.66, 8.71]) {
      f.box(x, 1.47 * d, 1.99, 1.18, 0.08, 2.56, steel);
      f.box(x, 1.53 * d, 2.29, 0.79, 0.05, 0.86, glass);
    }
    f.box(-9.16, 1.46 * d, 2.31, 1.33, 0.09, 1.04, glass);
    f.box(-9.94, 0.96 * d, 2.1, 0.16, 0.93, 2.27, rim);
    f.box(-10.04, 0.96 * d, 2.31, 0.1, 0.93, 1.04, glass);
    f.box(-10.04, 0.96 * d, 1.24, 0.1, 0.93, 0.32, green);
    f.box(-10.04, 0.96 * d, 3.04, 0.1, 0.93, 0.32, green);
    f.box(-10.11, 0.85 * d, 3.03, 0.13, 0.31, 0.18, lit(0xffeaac, 0.82));
  }
  // The gangway and windscreen are only at the cab end.
  f.box(-10.04, 0, 2.09, 0.35, 1, 2.37, dark);
  f.box(-10.23, 0, 1.59, 0.11, 0.77, 1.1, rim);
  f.box(-10.23, 0, 2.5, 0.11, 0.77, 0.7, glass);
  f.box(9.95, 0, 2.02, 0.23, 1.14, 2.58, dark);
}

function span(f) {
  f.box(0, 0, 0.6, 18.21, 3.62, 0.29, 0x85756a);
  for (const d of [-1, 1]) {
    f.box(0, d * 0.94, 0.34, 18.13, 0.2, 0.64, dark);
    f.box(0, d * gauge, 0.824, 18.37, 0.083, 0.158, steel);
    f.box(0, d * 1.78, 1.69, 17.8, 0.085, 0.079, 0xe5b744);
    for (let j = -5; j <= 5; j++) f.box(j * 1.77, d * 1.78, 1.2, 0.071, 0.085, 0.96, 0xe5b744);
  }
  railcar(f.offset(0, 0, 0.903));
}

function servicingRoad(f) {
  // A third exit leads through an open-fronted repair shed. Keep the
  // floor and all three leads level with the rail heads on the span.
  f.box(25, 0, -0.24, 30, 3.25, 1.91, 0x827c72);
  f.box(30, 0, -0.49, 24, 11.13, 2.37, 0x88857d);
  f.box(42, 0, 3.34, 0.45, 11.1, 6.12, 0xadaeab);
  for (const d of [-1, 1]) {
    f.box(24.62, d * gauge, 0.824, 30.78, 0.083, 0.158, steel);
    f.box(30, d * 5.22, 3.02, 24, 0.41, 7.31, 0xc4bca9);
    f.beam(30, d * 5.79, 6.61, 30, 0, 8.28, 25.63, 0x4d5f61, 0.3);
    for (let j = 0; j <= 4; j++) {
      f.box(18 + j * 6, d * 5.21, 3.52, 0.33, 0.65, 6.48, green);
      if (j < 4) f.box(21 + j * 6, d * 5.46, 5.02, 5.51, 0.11, 1.61, glass);
    }
    f.box(18, d * 4.11, 3.66, 0.31, 2.44, 6, rim);
    f.box(18, d * 2.89, 3.66, 0.43, 0.22, 6, green);
  }
  f.box(18, 0, 6.53, 0.33, 10.47, 0.66, rim);
  f.box(18, 0, 6.18, 0.24, 4.6, 0.1, lit(0xe8e6cf, 1.28, 0xffce78));
  f.box(14, 9, 1.14, 5, 6.4, 4.14, 0xc7c2b8);
  f.box(14, 9, 2.47, 5.11, 6.5, 1.32, glass);
  f.box(14, 9, 3.36, 5.8, 7.12, 0.27, green);
}

export function turntable(p, s, side) {
  const f = p.at(s, side * 20, -1);
  // A shallow stone-lined pit with an 18.5 m diameter. Build the
  // coping as short chords so the centre stays open below the girder.
  f.drum(0, 0, -0.24, 9.58, 0.99, 0x4e5251);
  servicingRoad(f.offset(0, 0, 0, (side * Math.PI) / 2));
  for (let i = 0; i < 36; i++) {
    const a = (i * Math.PI) / 18;
    f.offset(0, 0, 0, a).box(0, 9.62, 0.13, 1.72, 0.74, 1.17, i % 3 ? 0xafacab : 0xb9bbb5);
  }
  for (const d of [-1, 1]) {
    const g = f.offset(d * 17.05, 0, 0);
    g.box(0, 0, 0.01, 14.11, 3.23, 1.38, 0x7f766a);
    for (const y of [-gauge, gauge]) {
      g.box(-d * 0.29, y, 0.824, 14.67, 0.083, 0.158, steel);
      g.beam(d * 5.6, y, 0.89, d * 6.95, y, 1.79, 0.16, dark);
    }
    g.box(d * 6.95, 0, 1.8, 0.22, 2.08, 0.28, 0xce6a37);
  }
  const centre = p.travel(s) - 98;
  p.moving(f, span, (node, t, anchor, position = centre) => {
    const u = Math.max(0, Math.min(1, 0.5 + (position - centre) / 424));
    node.rotation.z = anchor.angle + Math.PI * u * u * (3 - 2 * u);
  });
}
