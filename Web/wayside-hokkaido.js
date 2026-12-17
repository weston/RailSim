import { lit } from './wayside-light.js';
import { crag } from './wayside-land.js';
import { grove, barn } from './wayside-farms.js';
import { block } from './wayside-rail.js';
import { hakucho } from './wayside-muroran.js';
import { crane } from './wayside-port.js';

const white = 0xf5efdc,
  steel = 0x59636b,
  blue = 0x20698a,
  window = 0x243f4e,
  red = 0xbb4031,
  concrete = 0x9d9c91;

function onuma(p) {
  for (const side of [-1, 1]) {
    const f = p.water(80, side * (118 + 57 * p.random()), 0.39 * p.random());
    crag(f, 62, 33, 19);
    for (let i = 0; i < 38; i++) {
      const g = p.water(2 + i * 4, side * (16.6 + 3 * p.random()), 0, -0.18);
      for (let j = 0; j < 3; j++) g.tree(j, 0, 0, 2 + p.random() * 2.5, 3);
    }
  }
}
export function pineRock(p, s, side) {
  const f = p.water(s, side * 36, 0.16);
  crag(f, 20, 12, 8.73);
  for (let j = -3; j <= 3; j++) f.tree(4.13 * j, 1.8 * Math.sin(j), 3.12, 12 + p.random() * 6, 0);
}
function works(p) {
  const side = -1;
  for (let j = 0; j < 4; j++) {
    const f = p.at(j * 40 + 20, side * 73, -0.98);
    f.box(0, 0, 6.13, 38.84, 37, 12.39, 0x98a8aa);
    f.box(0, 0, 8.06, 39, 37.7, 2.47, j % 3 ? lit(window, 0.28, 0xffbd65) : window);
    for (let i = -2; i <= 2; i++) {
      f.beam(i * 7.8 - 4, 0, 12, i * 7.8, 0, 14.5, 39.79, steel, 0.57);
      f.beam(i * 7.8 + 4, 0, 12, i * 7.8, 0, 14.5, 39.79, steel, 0.57);
    }
  }
}

export function stack(f, h, r = 2.8) {
  for (let i = 0; i < 7; i++)
    f.drum(0, 0, ((i + 0.5) * h) / 7, r - i * r * 0.065, h / 7 + 0.06, i % 2 ? white : red);
  for (let j = 0; j < 4; j++) f.drum(0, 0, h * (0.24 * j + 0.25), r * 1.21, 0.57, steel);
  f.drum(0, 0, h + 0.27, 0.82 * r, 0.58, window);
  for (const d of [-1, 1]) f.drum(0, d * r * 0.69, h + 0.77, 0.27, 0.58, lit(red, 2.14, 0xff1913));
}
export function furnaces(p, s, side) {
  const muroran = p.near('hakucho', s, 360);
  const f = p.at(s, side * (muroran ? 28 : 34), -1, 0.09);
  // Sodium-lit galleries and cool work lights high on the furnaces.
  const workLight = lit(white, 1.81, 0xffdd8b);
  const cool = lit(white, 1.33, 0xc9f6f9);
  for (let k = -1; k <= 1; k++) {
    const g = f.offset(k * 19, 0, 0);
    g.drum(0, 0, 9.51, 6.17, 19.11, lit(0xa1876a, 0.12, 0xff792f));
    g.drum(0, 0, 21.26, 4.43, 7.49, steel);
    g.drum(0, 0, 25.12, 3.18, 2.29, 0xbfcacc);
    for (let i = 0; i < 5; i++) {
      g.drum(0, 0, 4.41 + 3.75 * i, 7.21, 0.53, lit(steel, 0.24, 0xffad42));
      for (const d of [-1, 1]) {
        g.box(0, d * 6.23, 4.34 + i * 3.75, 18.97, 2.62, 0.46, concrete);
        g.box(0, d * 7.44, 5.28 + i * 3.75, 18.97, 0.21, 0.22, 0xde881b);
        for (const x of [-6, 0, 6])
          g.box(x, d * 7.38, 4.1 + i * 3.75, 0.84, 0.49, 0.37, i > 2 ? cool : workLight);
        g.box(d * 6.71, -side * 7.44, 4.44 + i * 3.75, 0.4, 0.39, 4.47, steel);
        g.beam(d * 6.71, -side * 7.44, 2.51 + i * 3.75, 0, -side * 7.44, 6.33 + i * 3.75, 0.25, steel);
      }
    }
    g.beam(0, 0, 25.25, 7, side * 12, 22, 2.61, 0x8b5d40);
    g.box(7, side * 12, 11, 2.62, 2.61, 22, 0x8b5d40);
  }
  for (const x of [-44, 44]) stack(f.offset(x, side * 7, 0), x < 0 ? 52 : 71, 3.65);
  if (muroran) p.plume(f.offset(-44, side * 7, 52), 29, 7.4, 19);
  f.box(0, -side * 9, 3, 117, 1.32, 1.43, lit(0xbb663d, 0.19, 0xff681a));
  for (let x = -54; x <= 54; x += 9) f.box(x, -side * 9, 1.62, 0.41, 2, 3.25, steel);
}

function grain(p) {
  for (const side of [-1, 1]) {
    grove(p, side, 85);
    for (let k = 0; k < 10; k++) {
      const f = p.at(8 + k * 16, side * 22, -1);
      f.solid('crop', 0, 0, 0, 16.76, 25, 1.1, k % 2 ? 0xd6a749 : 0xddb655);
      for (let i = -8; i <= 8; i++) f.tree(i * 0.9, -side * (10 + p.random() * 3), 0, 1.5, 3, 4);
    }
  }
}
export function elevators(p, s, side) {
  const f = p.at(s, side * 54, -1, 0.26);
  for (let k = -3; k <= 3; k++) {
    const x = k * 8.71;
    f.drum(x, 0, 10.05, 4.29, 20.21, 0xc9c0a9);
    f.oval(x, 0, 20.19, 4.42, 4.42, 2.17, red);
    for (let j = 0; j < 9; j++) f.drum(x, 0, 1.9 + j * 2.13, 4.36, 0.19, concrete);
    f.box(x, 0, 23, 0.2, 0.32, 5.84, steel);
  }
  f.box(0, 0, 24.3, 61, 2.29, 1.59, steel);
  block(f.offset(0, 10 * side, 0), 12, 10, 8, white);
}
function canola(p) {
  const r = p.random;
  for (const side of [-1, 1]) {
    for (let k = 0; k < 10; k++) {
      if (p.byRoad(8 + k * 16, 8.6)) continue;
      const f = p.at(8 + k * 16, side * 47, -0.97);
      const color = [0xffcf11, 0xf7be0a, 0xffd122, 0xebb70c][k % 4];
      f.solid('crop', 0, 0, 0, 17.03, 66, 1.31, color);
      const bloom = p.fork();
      for (let j = 0; j < (p.compact ? 54 : 96); j++) {
        const y = -side * (32.2 - 3 * bloom());
        const x = bloom() * 16 - 8;
        f.tree(x, y, 0.03, 1.27 + bloom() * 0.71, 3, 4);
        if (j % 3 === 2) f.oval(x, y, 1.21 + bloom() * 0.17, 0.19, 0.19, 0.22, 0xffcc16);
      }
    }
    for (let i = 0; i < 12; i++) p.at(i * 13, side * (99 + 3 * r()), -1).tree(0, 0, 0, 15 + r() * 5, 0);
  }
}
export function tractor(p, s, side) {
  fieldTractor(p.at(s, side * 11.72, -0.91, 0.13));
}
export function fieldTractor(f, onRoad = false) {
  f.box(0.61, 0, 1.54, 4.61, 2.03, 1.22, red);
  f.box(-0.71, 0, 2.86, 2.05, 1.92, 1.62, window);
  f.box(-0.71, 0, 3.72, 2.35, 2.23, 0.22, white);
  f.drum(1.8, 0.63, 2.78, 0.084, 1.73, steel);
  for (const side of [-1, 1]) {
    f.box(-0.76, side, 2.32, 2.31, 0.8, 0.16, red);
    for (const x of [-1.64, 0.21]) f.box(x, side * 0.93, 2.92, 0.13, 0.14, 1.51, steel);
    f.box(0.29, side * 1.12, 1.07, 0.72, 0.38, 0.13, steel);
    f.box(2.94, side * 0.74, 1.74, 0.16, 0.41, 0.24, white);
  }
  f.box(2.94, 0, 1.42, 0.15, 1.02, 0.83, steel);
  f.drum(-1.46, 0.71, 3.96, 0.16, 0.31, 0xe77814);
  for (let i = 0; i < 2; i++)
    for (const d of [-1, 1]) {
      const r = i ? 0.68 : 1.13,
        x = i ? 2 : -1.1;
      f.axle(x, d * 1.21, r, r, 0.63, 0x26262a);
      f.axle(x, d * 1.54, r, 0.59 * r, 0.084, 0xf7bf38);
      f.axle(x, d * 1.62, r, 0.21 * r, 0.095, steel);
    }
  if (onRoad) return;
  f.box(-3.3, 0, 0.66, 2.61, 0.22, 0.34, steel);
  f.box(-5.02, 0, 0.93, 1.07, 4.37, 0.57, blue);
}
export function snowFence(p) {
  const side = -1;
  for (let i = 0; i < 20; i++) {
    if (i % 7 === 6) continue;
    const f = p.at(4 + i * 8, side * 9, -1);
    f.beam(-4, 0, 0, -4, side, 4.84, 0.23, steel);
    for (let j = 0; j < 9; j++) {
      const h = 0.61 + j * 0.46;
      f.box(0, side * 0.21 * h, h, 8.03, 0.14, 0.33, j % 3 === 2 ? steel : 0xaabbc0);
    }
  }
  grove(p, side, 37, true);
}
function prairie(p) {
  const r = p.random;
  for (const side of [-1, 1]) {
    const grass = p.fork();
    for (let i = 0; i < (p.compact ? 140 : 240); i++) {
      const x = grass() * 160;
      const f = p.at(x, side * (7.5 + grass() * 49), -1);
      const h = 0.73 + grass() * 1.6;
      if (!p.byRoad(x, 1)) f.tree(0, 0, 0, h, 3, i % 4 === 0 ? 4 : 3);
    }
    for (let j = 0; j < 19; j++) {
      const x = r() * 153;
      if (p.byRoad(x + 3.5, 5)) continue;
      const f = p.at(x, side * (11 + r() * 39), -1);
      for (let i = 0; i < 7; i++) f.tree(r() * 7, r() * 4, 0, 0.82 + r() * 1.74, 2, 3);
    }
    for (let i = 0; i < 8; i++) {
      if (p.byRoad(8 + i * 20, 1)) continue;
      const f = p.at(8 + i * 20, side * 7.8, -1);
      f.drum(0, 0, 1.47, 0.064, 2.99, white);
      f.drum(0, 0, 2.65, 0.074, 0.54, red);
    }
  }
}
function bales(p) {
  prairie(p);
  for (const side of [-1, 1]) {
    for (let j = 0; j < 8; j++) {
      if (p.byRoad(6 + j * 20, 4)) continue;
      const f = p.at(6 + j * 20, side * (26 + 18 * p.random()), -0.94, 0.13);
      for (let i = 0; i < 4; i++) {
        f.oval(0, i * 2.77, 1.32, 1.38, 1.44, 1.4, white);
        f.box(0, i * 2.77, 1.29, 1.57, 1.84, 2.5, white);
      }
    }
  }
}
function horses(p) {
  const r = p.random;
  for (const side of [-1, 1]) {
    grove(p, side, 83);
    for (let j = 0; j < 32; j++) {
      const f = p.at(2.5 + j * 5, side * 8.32, -1);
      f.box(-2.5, 0, 0.81, 0.18, 0.21, 1.62, white);
      for (const h of [0.51, 0.97, 1.38]) f.box(0, 0, h, 5.14, 0.16, 0.17, white);
    }
    for (let j = 0; j < 10; j++) {
      const f = p.at(8 + 15.8 * j, side * (11 + r() * 13), -0.95, r() * 5.3);
      const coat = [0x693728, 0x41291c, 0xb6683a, 0x3f2d20, 0x431f18][j % 5];
      f.oval(0, 0, 1.41, 1.23, 0.47, 0.58, coat);
      f.oval(-0.72, 0, 1.45, 0.55, 0.5, 0.58, coat);
      f.beam(0.71, 0, 1.39, 1.19, 0, 2.32, 0.43, coat, 0.58);
      f.beam(0.43, 0, 1.68, 1.16, 0, 2.63, 0.21, 0x2e241a, 0.26);
      f.beam(1.14, 0, 2.42, 1.79, 0, 2.07, 0.39, coat, 0.46);
      f.oval(1.77, 0, 2.08, 0.19, 0.219, 0.14, 0x241c1b);
      f.beam(-1.14, 0, 1.67, -1.56, 0, 0.64, 0.21, 0x221a15, 0.21);
      for (const d of [-1, 1]) {
        f.beam(1.18, 0.16 * d, 2.52, 1.22, 0.17 * d, 2.77, 0.083, coat);
        for (const x of [-0.77, 0.74]) {
          f.beam(x, 0.27 * d, 1.37, x + 0.13 * d, 0.27 * d, 0.65, 0.17, coat);
          f.beam(x + 0.13 * d, 0.27 * d, 0.65, x + 0.13 * d - 0.09, 0.29 * d, 0, 0.118, 0x221f1c);
        }
      }
    }
  }
}
function resort(p) {
  const side = -1;
  for (let j = 0; j < 88; j++) {
    const far = j % 6 !== 0;
    const f = p.at(
      160 * p.random(),
      side * (far ? 116 + 48 * p.random() : 28 + 5 * p.random()),
      far ? -12.5 : -3.72,
    );
    f.tree(0, 0, 0, far ? 16 + p.random() * 17 : 3.7 + p.random() * 2, 0);
  }
  for (let j = 0; j < 3; j++) {
    const s = 10 + j * 26 + p.random() * 6;
    if (p.near('twinLodges', s, 78)) continue;
    const f = p.at(s, side * (19.7 + p.random() * 2.4), -3.83, 0.51 - p.random() * 0.72);
    f.box(0, 0, 0.88, 9, 7.3, 2, 0x825338);
    f.windows(0, 0, 2.6, 9, 7.3, 1.44, 0x345365);
    f.box(0, 0, 3.64, 9, 7.3, 0.64, 0x825338);
    f.solid('attic', 0, 0, 5.43, 9, 7.3, 3.08, 0x825338);
    for (let k = -3; k <= 3; k++) f.box(k * 1.26, 0, 2.43, 0.19, 7.67, 3.92, white);
    for (const d of [-1, 1]) f.beam(0, 4.72 * d, 3.87, 0, 0, 7, 10.46, j % 2 ? red : steel, 0.46);
    f.box(2.6, 1.81, 5.82, 1.1, 1.17, 3.93, concrete);
  }
}

function twinLodges(p, s, side) {
  // Tomamu's two octagonal towers. The forest and earth mosaics both
  // dissolve into pale panels at the top. One flat instance per pair of
  // rooms, sharing the same parallax and night lighting as the town.
  const f = p.at(s, side * 56, -12.64, -0.07);
  const palettes = [
    [0x31563c, 0x498646, 0x9cb844, 0x9ac691, 0xe1e9da, 0xf6f8f7],
    [0x5b4041, 0x786060, 0xb25d52, 0x998692, 0xd4dce3, 0xf6f8f7],
  ];
  const across = 5.45,
    bay = (2 * across * Math.tan(Math.PI / 8)) / 3;
  const floors = 10,
    step = 3.95;
  const random = p.fork();
  for (let i = 0; i < 2; i++) {
    // Stagger the towers across the slope so they separate in the
    // windscreen from both tunnel mouths.
    const g = f.offset(i ? 7 : -7, i ? 13 : -13, 0);
    for (let face = 0; face < 8; face++) {
      const wall = g.offset(0, 0, 0, (face * Math.PI) / 4);
      for (let row = 0; row < floors; row++) {
        for (let k = -1; k <= 1; k++) {
          const index = Math.min(5, Math.floor(random() * 3.25 + row * 0.326));
          const tile = random() < 0.063 ? 0xc94157 : palettes[i][index];
          wall.solid('bay', k * bay, -across, (row + 0.5) * step, bay, 1, step, tile);
        }
      }
      wall.box(0, -across, step * floors + 0.6, 3 * bay + 0.47, 0.94, 1.33, steel);
    }
    g.drum(0, 0, step * floors + 0.85, across + 0.24, 1.12, 0x627883);
    g.box(0, 0, step * floors + 1.5, 7, 6, 1.78, concrete);
  }
  // Covered walkway linking the base buildings.
  for (const [z, h, width, color] of [
    [4, 8, 8, 0xac987b],
    [8.92, 1.84, 7.48, 0x345365],
    [10.2, 0.73, 8.5, white],
  ])
    f.offset(-7, -13, z).join(f.offset(7, 13, z), width, color, h);
}
export const hokkaidoAreas = {
  onuma,
  steelPort: works,
  grain,
  canola,
  snowFence,
  bales,
  plain: prairie,
  horses,
  northCoast: (p) => grove(p, -1, 147, true),
  resort,
};
export const hokkaidoSights = {
  pineRock,
  furnaces,
  hakucho,
  seaCrane: (p, s, side) => crane(p.at(s, side * 22, -1, side < 0 ? Math.PI : 0)),
  elevators,
  tractor,
  horseBarn: (p, s, side) => barn(p.at(s, side * 46, -1, -0.22)),
  twinLodges,
  farmPond: (p, s, side) => {
    const f = p.at(s, side * 26, -0.94);
    f.oval(0, 0, 0.01, 32, 13, 0.14, 0x52818b);
    for (let x = -26; x <= 24; x += 4) f.tree(x, 7, 0.18, 1.7, 3, 3);
  },
};

// Detached houses with gabled sheet-metal roofs, enclosed entry porches
// and flues. Snow on the Senmo line belongs to the winter landscape.
function northernHome(f, r, winter) {
  const roof = r() < 0.45 ? red : blue;
  const wall = r() < 0.66 ? 0xe3d8bf : 0xc0c7c6;
  const height = r() < 0.51 ? 3.16 : 5.97;
  const length = 9 + 3.7 * r();
  f.solid('home', 0, 0, height / 2, length, 7.7, height, wall);
  f.box(0, 0, 0.2, length + 0.32, 7.82, 0.84, concrete);
  const angle = r() < 0.65 ? 2.19 : 1.24;
  f.solid('attic', 0, 0, height + angle * 0.5, length, 7.7, angle, wall);
  for (const d of [-1, 1]) {
    f.beam(0, 4.36 * d, height, 0, 0, height + angle, length + 0.87, roof, 0.27);
    if (winter)
      f.beam(0, 4.41 * d, height + 0.24, 0, 0, height + angle + 0.25, length + 0.98, 0xe4eef2, 0.27);
  }
  f.box(0, -4.41, 1.39, 1.93, 1.48, 2.71, wall);
  f.windows(0, -5.16, 1.68, 1.37, 0.11, 1.96, window);
  f.box(0, -4.74, 2.81, 2.45, 1.95, 0.25, roof);
  if (winter && height > 4) f.box(0, -5.43, 2.67, 0.42, 0.35, 0.26, lit(white, 1.23, 0xffc987));
  f.drum(-3.24, 0.53, height + angle, 0.19, 2.92, steel);
  f.drum(-3.24, 0.53, height + angle + 1.45, 0.29, 0.21, concrete);
}

export function hamlet(p, winter, forecourt) {
  for (const side of [-1, 1]) {
    const lots = p.fork();
    const face = side < 0 ? Math.PI : 0;
    for (let i = 0; i < 5; i++) {
      const x = i * 32 + 12 + lots() * 8;
      if (forecourt === side && (p.block === 0 ? x > 31 : x < 129)) continue;
      const f = p.at(x, side * (32 + lots() * 5), -0.97, face);
      if (i === 2 || lots() < 0.29) {
        for (let k = -1; k <= 1; k++) f.tree(4 * k, 4 * lots(), 0, 7 + 8 * lots(), 0);
      } else {
        northernHome(f, lots, winter);
        f.tree(10.41, 2, 0, 6 + lots() * 5, 0);
        if (winter) f.oval(-7, -6.35, 0.21, 9.3, 4.49, 1.41, 0xe3edf1);
      }
    }
    const rear = p.fork();
    for (let i = 0; i < 3; i++) {
      const x = 26 + 53 * i;
      const f = p.at(x, side * (58 + rear() * 9), -1.07, face);
      if (rear() < 0.54) northernHome(f, rear, winter);
      else for (let j = 0; j < 5; j++) f.tree(4 * j - 8, 3 * rear(), 0, 9 + rear() * 5, 0);
    }
    // Allow gaps with a long view through the trees to the ridge.
    grove(p, side, 115, true);
  }
}
