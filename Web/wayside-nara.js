import { gate } from './wayside-historic.js';
import { lit } from './wayside-light.js';
import { grove } from './wayside-farms.js';

const red = 0xec4319,
  tile = 0x333741,
  buff = 0xb97944,
  pine = 0x466832,
  white = 0xf4ebd4,
  stone = 0xa3a299,
  wood = 0x75533d;

export function inari(p) {
  const side = 1;
  // The orange tunnel is a footpath beside the train. It climbs through
  // the cedars as a pair of closely spaced colonnades.
  grove(p, side, 30, true);
  grove(p, -side, 38);
  for (let i = 0; i < 32; i++) {
    const s = 2.5 + i * 5;
    const y = (p.block * 160 + s) * 0.037;
    const f = p.at(s, side * (18 + Math.sin(y) * 2.7), -1, Math.cos(y) * 0.1);
    const h = 1.86 + Math.sin(y) * 1.8;
    f.box(0, 0, h * 0.5, 5.3, 6.1, h + 0.08, stone);
    const g = f.offset(0, 0, h);
    for (const d of [-1, 1]) {
      g.box(0, 1.73 * d, 2.65, 0.46, 0.46, 5.47, red);
      g.box(0, 1.73 * d, 0.41, 0.51, 0.51, 0.85, tile);
      g.beam(0, 2.18 * d, 5.59, 0, 3.51 * d, 5.91, 0.49, tile, 0.24);
    }
    g.box(0, 0, 5.63, 0.48, 5.18, 0.32, tile);
    g.box(0, 0, 5.32, 0.46, 6.41, 0.35, red);
    g.box(0, 0, 4.36, 0.39, 5.4, 0.28, red);
    if (i % 3 === 0) g.tree(0, 8.8 * side, -h, 10 + p.random() * 9, 0);
    if (i % 4 === 0) {
      const a = p.at(s, -side * 12, -1);
      lantern(a);
      a.tree(0, -11 * side, 0, 6 + p.random() * 8, 1, 2);
    }
  }
}
function lantern(g) {
  g.box(0, 0, 0.38, 1.2, 1.2, 0.76, stone);
  g.drum(0, 0, 1.49, 0.23, 1.61, stone);
  g.box(0, 0, 2.21, 1.06, 1.06, 0.24, stone);
  g.box(0, 0, 2.78, 0.87, 0.87, 0.99, lit(0xffb544, 1.8));
  for (let k = 0; k < 3; k++) g.box(0, 0, 3.29 + k * 0.19, 1.43 - 0.39 * k, 1.43 - 0.39 * k, 0.21, tile);
  g.oval(0, 0, 3.92, 0.18, 0.18, 0.23, stone);
}
// At Joyo the railway bisects the approach to Kuze Shrine. Looking
// south from Kyoto, the stone gate and the street are down to the right.
export function kuze(f) {
  const rock = 0xb4b0a7,
    iron = 0x686971;
  for (let i = 0; i < 22; i++) {
    const y = -11.77 - i * 0.38,
      z = -0.19 - i * 0.15;
    f.box(0, y, z - 0.7, 3.45, 0.387, 1.4, rock);
    if (i % 3 === 0) for (const d of [-1, 1]) f.drum(1.55 * d, y, z + 0.43, 0.059, 0.97, iron);
  }
  for (const d of [-1, 1]) {
    f.beam(1.55 * d, -11.69, 0.83, 1.55 * d, -19.94, -2.42, 0.094, iron);
    f.beam(1.84 * d, -11.55, -0.44, 1.84 * d, -19.97, -3.74, 0.57, stone, 0.94);
  }
  f.box(0, -26.66, -3.94, 5.8, 13.65, 1.11, 0xbcaa89);
  const g = f.offset(0, -25.74, -3.38);
  for (const d of [-1, 1]) {
    g.drum(2.08 * d, 0, 0.29, 0.49, 0.58, iron);
    g.drum(2.08 * d, 0, 3.08, 0.33, 5.63, rock);
    g.beam(2.73 * d, 0, 5.93, 4.17 * d, 0, 6.25, 0.84, iron, 0.43);
  }
  g.box(0, 0, 4.34, 6.29, 0.38, 0.43, stone);
  g.box(0, 0, 5.64, 7.18, 0.62, 0.48, rock);
  g.box(0, 0, 5.96, 5.59, 0.84, 0.42, iron);
  g.box(0, 0, 4.98, 0.87, 0.54, 1.28, 0x34434b);
  g.beam(-2, 0, 4.08, 0, 0, 3.72, 0.12, buff);
  g.beam(0, 0, 3.72, 2, 0, 4.08, 0.12, buff);
  for (let i = -2; i < 3; i++) g.box(i * 0.65, 0, 3.58 + Math.abs(i) * 0.13, 0.17, 0.06, 0.34, white);
  const hut = f.offset(4.5, -20.8, -3.67);
  hut.box(0, 0, 1.36, 2.61, 2.41, 2.72, wood);
  for (const d of [-1, 1]) hut.beam(0, 0, 3.38, d * 1.86, 0, 2.47, 3.37, 0x874237, 0.28);
  for (const d of [-1, 1]) {
    for (let i = 0; i < 5; i++) lantern(f.offset(d * 2.62, 13.79 + i * 5.1, -0.89));
    for (let i = 0; i < 9; i++) f.tree(d * (5.9 + (i % 3)), 14 + i * 3.89, -1, 11 + ((i * 7) % 8), i % 2);
  }
}

export function shrineGate(p, s, side) {
  const f = p.at(s, side * 36, -1, 1.19);
  gate(f, 1.36);
  for (const d of [-1, 1]) lantern(f.offset(d * 5.42, -3.6, 0));
}
export function ujiBridge(p, s, side) {
  // Uji's vermilion footbridge and gravel islet, seen from the railway.
  const f = p.water(s, side * 31, 0.04);
  const n = 9,
    d = 11,
    h = (x) => 6.17 - 1.79 * (x / (n * d)) ** 2;
  for (let j = -n; j < n; j++) {
    const x = j * d,
      z = h(x),
      y = h(x + d);
    f.beam(x, 0, z, x + d, 0, y, 5.81, 0x8a5938, 0.72);
    for (const k of [-1, 1]) {
      f.drum(x, 2.19 * k, z * 0.5, 0.52, z, stone);
      f.box(x, 2.72 * k, z + 0.95, 0.31, 0.28, 2.51, red);
      f.oval(x, 2.72 * k, z + 2.27, 0.21, 0.21, 0.24, tile);
      for (const r of [0.81, 1.72]) f.beam(x, 2.73 * k, z + r, x + d, 2.73 * k, y + r, 0.21, red);
    }
  }
  f.oval(2, 19 * side, -0.4, 36, 15, 2.43, 0xa7a591);
  for (let i = -3; i <= 3; i++) f.tree(i * 6, 19 * side, 1, 7 + p.random() * 4, 1, i % 3 ? 1 : 0);
  for (let i = 0; i < 11; i++) {
    const y = 1.34 * i;
    f.drum(-10, 14 * side, y + 2, 1.15, 0.99, stone);
    f.drum(-10, 14 * side, y + 2.54, 2.58 - i * 0.12, 0.27, 0x737673);
  }
}
export function matcha(p) {
  // Narrow rows clipped into rounded hedges, with reed shade frames.
  for (const side of [-1, 1]) {
    for (let j = 0; j < 20; j++) {
      if (p.byRoad(4 + j * 8, side < 0 ? 20 : 14)) continue;
      const f = p.at(4 + j * 8, side * 27, -0.96);
      for (let k = -1; k <= 1; k++) {
        const x = k * 2.54;
        f.box(x, 0, 0.56, 1.82, 34, 1.19, pine);
        const shade = k ? 0x659530 : 0x91b441;
        f.box(x, 0, 1.33, 1.28, 34, 0.47, shade);
        for (const d of [-1, 1]) f.beam(x + d * 0.57, 0, 1.47, x + d * 0.98, 0, 1.09, 34, shade, 0.21);
      }
      if (j % 2 === 0) {
        for (let i = -1; i <= 1; i++) f.drum(0, i * 16, 1.45, 0.1, 3.1, wood);
        f.box(0, 0, 3.05, 0.21, 32.36, 0.14, wood);
        if (side > 0) f.box(0, 0, 3.2, 14.93, 31.95, 0.09, 0x383f46);
      }
    }
    grove(p, side, 77);
  }
}
// A closer group on the lawn and a few grazing behind them. A broadside
// outline reads through the windscreen, even with the upright poles in view.
const herd = [
  // Along, away from the fence, bearing, stag, grazing
  [-23.1, 2.64, 1.23, true, false],
  [-19.3, 5.85, 0.54, false, true],
  [-16.1, 3.17, 2.26, false, false],
  [-8.7, 9.77, -0.64, false, false],
  [-5.1, 6.92, -1.37, false, true],
  [-2.4, 2.91, 1.72, true, true],
  [1.9, 4.05, 1.21, false, false],
  [4.9, 8.51, 2.62, false, true],
  [13.7, 3.64, 1.81, false, true],
  [17.5, 2.72, 1.43, true, false],
  [22.2, 3.92, -0.86, false, false],
];
// The native wayside already supplies the railway fence on both sides.
const fence = 5.78,
  coat = 0xc87d3d,
  dark = 0x312620;

function neck(f, male, down) {
  const lift = down ? -0.63 : 0.81;
  f.beam(0, 0, 0, 0.56, 0, lift, 0.48, coat, 0.58);
  const h = f.offset(0.63, 0, lift);
  h.oval(0, 0, 0, 0.39, 0.33, 0.39, coat);
  h.oval(0.34, 0, -0.16, 0.34, 0.23, 0.19, 0xd7a168);
  h.oval(0.61, 0, -0.19, 0.126, 0.19, 0.126, dark);
  for (const d of [-1, 1]) {
    h.oval(0.19, 0.29 * d, 0.04, 0.091, 0.063, 0.087, dark);
    h.beam(-0.12, 0.16 * d, 0.19, -0.22, 0.59 * d, 0.53, 0.16, coat, 0.24);
    if (male) {
      h.beam(-0.12, 0.18 * d, 0.22, -0.35, 0.41 * d, 1.18, 0.13, wood);
      h.beam(-0.31, 0.36 * d, 0.8, -0.06, 0.54 * d, 1.32, 0.084, wood);
      h.beam(-0.25, 0.29 * d, 0.53, 0.13, 0.49 * d, 0.77, 0.091, wood);
    }
  }
}
function sika(f, male, grazing, location) {
  f.oval(0, 0, 1.15, 1.09, 0.44, 0.52, coat);
  f.oval(-0.91, 0, 1.15, 0.26, 0.4, 0.37, white);
  f.oval(-1.04, 0, 1.38, 0.17, 0.17, 0.31, coat);
  for (const d of [-1, 1]) {
    for (const a of [-1, 1]) {
      const x = 0.61 * a,
        y = 0.23 * d;
      f.beam(x, y, 1.14, x - 0.13 * d, y, 0.51, 0.19, coat, 0.16);
      f.beam(x - 0.13 * d, y, 0.51, x - 0.18 * d, y, 0.099, 0.11, 0x714528);
      f.oval(x - 0.18 * d, y, 0.06, 0.12, 0.093, 0.11, dark);
    }
    for (let j = -3; j <= 3; j++)
      f.oval(j * 0.219, (0.397 - 0.014 * j * j) * d, 1.31 + 0.11 * (j & 1), 0.073, 0.05, 0.076, white);
  }
  const shoulder = f.offset(0.61, 0, 1.27);
  if (!male || !grazing) return neck(shoulder, male, grazing);
  // One stag raises its head as the cab comes into view, then goes
  // back to grazing. Its hooves stay in the static batch with the herd.
  f.plot.moving(
    shoulder,
    (g) => neck(g, true, false),
    (node, t, a, position = location) => {
      const phase = Math.min(1, Math.max(0, (Math.abs(position - location) - 62) / 43));
      node.rotation.set(0, 1.39 * phase * phase * (3 - 2 * phase), a.angle + 0.14 * Math.sin(t * 1.6), 'ZYX');
    },
  );
}
export function deerPark(p) {
  for (const side of [-1, 1]) {
    grove(p, side, 46, true);
    for (let i = 0; i < 8; i++) {
      const f = p.at(i * 20 + 10, side * fence, -0.98);
      // The line of lanterns runs along the path behind the grazing lawn.
      for (const x of [-5, 5]) lantern(f.offset(x, side * 15.25, 0));
      f.tree(
        p.random() * 13 - 6,
        side * ((side > 0 ? 39 : 21) + p.random() * 11),
        0,
        13 + p.random() * 9,
        1,
        i % 2 ? 2 : 0,
      );
    }
  }
}
export function deer(p, s, side) {
  const nearTown = p.start + s > 0.75 * p.length;
  for (const [offset, verge, facing, male, grazing] of herd) {
    if (nearTown && verge > 7) continue;
    const x = s + (nearTown ? -offset : offset);
    const bearing = nearTown ? Math.PI - facing : facing;
    const f = p.at(x, side * (fence + verge), -0.96, -side * bearing);
    sika(f, male, grazing, p.travel(x));
  }
}
