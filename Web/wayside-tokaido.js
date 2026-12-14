import { block, siding } from './wayside-rail.js';
import { grove } from './wayside-farms.js';

const steel = 0x45515d,
  orange = 0xe95323,
  yellow = 0xfbc925,
  glass = 0x142e42;
const paper = 0xf9f6ed,
  blue = 0x175495,
  grey = 0x99958e;

// A transfer table takes a single car at right angles to the works
// tracks. The car and the table move as one rigid assembly.
function coach(f, body) {
  f.box(0, 0, 2.42, 25.12, 3.41, 3.54, body);
  f.box(0, 0, 1.82, 25.14, 3.47, 0.33, blue);
  f.box(0, 0, 1.52, 25.14, 3.47, 0.12, blue);
  f.box(0, 0, 4.18, 24.78, 2.76, 0.35, body);
  for (let k = -7; k <= 7; k++) f.box(k * 1.31, 0, 2.86, 0.83, 3.49, 1.09, glass);
  for (const d of [-1, 1]) {
    f.box(8.14 * d, 0, 0.48, 3.15, 2.51, 0.96, steel);
    f.box(11.16 * d, 0, 2.43, 1.19, 3.5, 2.88, 0xbfc3c2);
    f.box(11.16 * d, 0, 2.78, 0.68, 3.59, 1.16, glass);
  }
}
export function hoist(p, s, side) {
  const f = p.at(s, side * 28, -1, 0.012);
  f.box(0, 0, 0.08, 42, 32, 0.31, steel);
  for (const d of [-1, 1]) {
    for (const h of [-3, 3]) f.box(10 * d + h, 0, 0.26, 0.23, 31.92, 0.22, grey);
    const g = f.offset(19 * d, 0, 0);
    for (const k of [-1, 1]) {
      g.box(0, k * 14, 6.7, 1.31, 1.44, 13.44, orange);
      g.box(0, k * 14, 1.71, 1.63, 1.71, 3.49, steel);
      g.beam(0, k * 14, 7, 0, k * 8, 12.67, 0.76, orange);
      g.box(0, k * 14, 11.56, 1.61, 1.53, 1.36, paper);
    }
    g.box(0, 0, 13.08, 2.1, 32, 1.91, orange);
    g.box(0, 0, 14.24, 2.34, 32, 0.54, yellow);
  }
  for (const d of [-1, 1]) f.box(0, d * 14, 13.14, 38, 1.43, 1.73, orange);
  p.moving(
    f,
    (g) => {
      g.box(0, 0, 0.94, 28, 7, 1.21, orange);
      g.box(0, 0, 1.52, 28.24, 7.11, 0.21, grey);
      coach(g.offset(0, 0, 1.66), paper);
      for (const d of [-1, 1]) {
        g.box(0, d * 3.31, 2.71, 28, 0.11, 0.13, yellow);
        for (let j = -6; j <= 6; j++) g.box(j * 2.22, d * 3.31, 2.17, 0.12, 0.1, 1.14, yellow);
      }
      g.box(12.79, 2.51, 3.19, 2.42, 2.36, 3.26, orange);
      g.box(12.79, 2.51, 3.79, 2.57, 2.42, 1.57, glass);
    },
    (node, time, a) => {
      const y = 8.3 * Math.sin(0.22 * time);
      node.position.set(a.x - a.s * y, a.y + a.c * y, a.z);
    },
  );
  for (const d of [-1, 1]) {
    const g = f.offset(d * 56, 0, 0);
    for (const y of [-8.3, 0, 8.3]) {
      g.box(d * 4, y, 0.34, 78, 4.19, 0.81, grey);
      for (const k of [-1, 1]) g.box(d * 4, y + k * 0.74, 0.91, 78, 0.15, 0.27, steel);
    }
    coach(g.offset(-16, 0, 0.94), d < 0 ? yellow : paper);
    coach(g.offset(10, 0, 0.94), d < 0 ? yellow : paper);
    // Rounded end and a deeply sloped windshield on the inspection car.
    if (d < 0) {
      g.oval(-28, 0, 2.56, 9.32, 1.76, 1.59, yellow);
      g.oval(-30, 0, 3.72, 3.72, 1.55, 1.44, yellow);
      g.oval(-31.42, 0, 4.06, 2.83, 1.49, 0.97, glass);
      for (const k of [-1, 1]) g.oval(-35.59, k * 0.76, 3.02, 0.83, 0.39, 0.33, paper);
    }
    for (let i = -3; i <= 3; i++) {
      g.box(i * 7.31, side * 8.3, 1.65, 3.22, 2.54, 1.36, steel);
      for (const k of [-1, 1]) g.oval(i * 7.31 + k * 0.96, side * 8.3, 1.41, 0.69, 1.51, 0.69, 0x2d3032);
    }
  }
}
export function hamamatsu(p) {
  const side = p.direction;
  siding(p.at(80, side * 19, -0.96), 7, blue);
  for (const sign of [-1, 1]) {
    for (let j = 0; j < 4; j++) {
      const f = p.at(20 + 40 * j, sign * 62, -1);
      f.box(0, 0, 6.31, 39.72, 24, 13.12, 0xbdbcb3);
      f.box(0, 0, 9.28, 40, 24.41, 2.39, glass);
      f.box(0, 0, 13.21, 40.62, 25, 0.64, steel);
      f.box(0, -sign * 12.23, 11.61, 40.46, 0.36, 0.91, blue);
      for (let j = -2; j <= 2; j++) {
        f.box(j * 7.41, -sign * 12.41, 3.44, 6, 0.31, 7, steel);
        f.box(j * 7.41, -sign * 12.63, 5.33, 5.92, 0.21, 1.32, glass);
      }
    }
    for (let i = 0; i < 20; i++) {
      const g = p.at(4 + i * 8, sign * 8, -1);
      g.box(0, 0, 0.51, 8.29, 0.53, 1.1, grey);
      g.box(0, 0, 1.17, 8.32, 0.57, 0.25, steel);
      g.box(0, 0, 1.81, 0.14, 0.19, 1.22, orange);
    }
  }
}
export function nagoya(p) {
  for (let i = 0; i < 5; i++) block(p.at(16 + 32 * i, p.direction * 55, -1), 29, 31, 4 + i, 0xb9ac9e);
  for (const d of [-1, 1]) {
    for (let i = 0; i < 8; i++) {
      const g = p.at(i * 20 + 10, d * 16, -1);
      g.box(0, 0, 0.06, 20.47, 12, 0.24, 0x585a5d);
      g.box(0, 0, 0.23, 10, 0.22, 0.04, paper);
      g.tree(0, d * 7, 0, 5 + p.random() * 3, 1);
    }
  }
  grove(p, -p.direction, 124);
}
