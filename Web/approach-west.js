import {
  pale,
  frame,
  steel,
  slate,
  dark,
  glass,
  sky,
  wood,
  copper,
  pane,
  storeys,
  porch,
  dial,
} from './approach-kit.js';
import { tram } from './approach-trams.js';
import { wheel } from './wayside-town.js';

export function Hiroshima(f) {
  // A modern tram glides into the station one storey above street level.
  f.windows(0, 2.88, 12.03, 107, 12.31, 24.28, glass);
  for (let j = 0; j < 5; j++) {
    const z = j * 4.67 + 5.42;
    f.box(0, 1.78, z, 109, 15.44, 1.04, pale);
    for (const x of [-48, -22, 22, 48]) f.box(x, -4, z - 2.17, 0.87, 1.68, 4.61, pale);
  }
  f.box(0, -8.28, 5.27, 112, 6.64, 1.07, frame);
  for (let j = -3; j <= 3; j++) f.box(j * 16.74, -8.14, 2.56, 1.46, 2.13, 5.73, steel);
  tram(f.offset(0, -8.27, 5.91), 'Hiroshima');
  f.box(0, -7.28, 12.27, 79, 7.41, 0.42, steel);
  for (let j = -4; j <= 4; j++) f.box(9.43 * j, -5.91, 9.11, 0.34, 0.34, 6.23, pale);
}

export function Kokura(f) {
  // The straddle-beam guideway disappears into the building below the hotel.
  f.box(-16, 0.1, 7.42, 76, 16, 15.08, 0xb5afa6);
  pane(f, -26, -8.03, 9.24, 38, 10.22, 10, 2, sky, pale);
  storeys(f.offset(-19, 1, 15), 67, 16, 6, 3.78, pale, glass, 2.38);
  f.box(21, -3, 8.71, 2.79, 10.93, 7.52, dark);
  f.box(36, -4.41, 6.69, 42, 4.14, 1.06, frame);
  f.box(36, -4.41, 7.61, 42, 1.22, 1.13, steel);
  for (const x of [26, 49]) {
    f.box(x, -4.41, 3.13, 1.36, 2.34, 6.55, frame);
    f.box(x, -4.41, 5.47, 2.66, 4.35, 1.89, pale);
  }
  for (const x of [28, 40.1]) {
    const g = f.offset(x, -4.41, 7.48);
    g.box(0, 0, 1.92, 11.85, 3.41, 3.77, pale);
    g.box(0, 0, 0.57, 11.91, 3.53, 1.28, 0x2677a4);
    g.box(0, 0, 1.34, 11.95, 3.56, 0.29, 0xed9a32);
    g.box(0, 0, 2.5, 11.98, 3.5, 1.45, glass);
    for (let j = -2; j <= 2; j++) g.box(j * 2.21, 0, 2.51, 0.22, 3.62, 1.61, pale);
    g.box(0, 0, 3.92, 6.67, 2.52, 0.57, steel);
  }
  porch(f, -16, -9.16, 74, 4.37, 8);
}

export function Hakata(f) {
  f.windows(0, 1, 13.47, 108, 16, 27.22, 0x4c6d85);
  for (const s of [-1, 1]) {
    for (let j = 0; j < 26; j++) {
      const x = s * (14 + j * 1.58);
      f.box(x, -7.58, 15.77, 0.69, 1.23, 22.72, pale);
      if (j % 5 === 0) f.box(x, -8.84, 3, 0.76, 0.78, 6.46, frame);
    }
    f.box(14.61 * s, -7.92, 13.5, 1.64, 1.63, 27.63, pale);
    f.box(34 * s, -9, 5.4, 39, 4.28, 1.34, frame);
    for (let j = 0; j < 5; j++) f.box(53.94 * s, 1, j * 4.67 + 5, 0.71, 16.24, 0.44, pale);
  }
  f.box(0, 1, 27.31, 109, 17, 0.71, pale);
  // The gold-ringed clock is suspended against full-height blue glass.
  for (let j = 0; j < 6; j++) f.box(0, -7.16, 5 + j * 3.69, 28, 0.45, 0.39, steel);
  dial(f, 0, -7.64, 15.61, 6.2, 0x284e66, 0xe2b741);
  porch(f, 0, -9.64, 28, 5.38, 4);
  for (let i = -4; i <= 4; i++) f.tree(i * 10.41, 0, 27.61, 5.67, 1);
}

export function Kumamoto(f) {
  // Striated cladding, with the broad curve rising over the centre entrance.
  const edge = (x) => 6.1 + 6.62 * Math.exp(-(((x - 7) / 21) ** 2));
  f.windows(0, 2, 8.32, 109, 14, 16.87, dark);
  for (let j = 0; j < 22; j++) {
    const x = j * 5 - 55,
      z = edge(x),
      next = edge(x + 5);
    const h = (z + next) * 0.5;
    f.box(x + 2.5, -6.72, 8.6 + h * 0.5, 5.04, 3.28, 17.2 - h, frame);
    f.beam(x, -8.14, z, x + 5, -8.14, next, 0.85, pale, 1.18);
    f.box(x, -5.62, z * 0.48, 0.23, 0.32, z, steel);
  }
  for (let i = 0; i < 9; i++) f.box(0, -8.48, 13.17 + i * 0.51, 110, 0.46, 0.22, pale);
  for (const x of [-46, -31, 0, 13, 40, 51]) f.box(x, -7.41, edge(x) * 0.5, 0.89, 0.91, edge(x) + 0.37, pale);
  f.box(0, 1, 17.19, 111, 18.82, 0.61, pale);
  for (const x of [-40, -33, 38, 45, 50]) f.tree(x, -10.31, 0, 5.74);
}

export function Kagoshima(f) {
  // Amuran on the roof of the shopping centre beside Kagoshima-Chuo.
  const stucco = 0xe8d8bc;
  storeys(f, 107, 15, 3, 4.77, stucco, glass, 2.89);
  f.box(-33, -7.92, 8.67, 39, 1.58, 11.46, 0xd58a8d);
  f.box(22, -7.91, 7.56, 23, 1.41, 14.94, stucco);
  pane(f, 2, -7.86, 7.41, 15, 14.59, 6, 4, glass, steel);
  f.box(3, -8.74, 4.28, 19, 5.61, 0.67, pale);
  wheel(f.offset(14, 0, 14.5), 15.03);
  for (const x of [-43, -18, 22, 44]) {
    f.drum(x, -9.64, 3.55, 0.28, 7.38, wood);
    for (let j = 0; j < 7; j++) {
      const leaf = f.offset(x, -9.64, 7.11, (j * 2 * Math.PI) / 7);
      leaf.beam(0, 0, 0, 2.06, 0, (j % 2) * 1.21 - 0.28, 0.79, 0x527d34, 0.39);
    }
  }
}

export function Nagasaki(f) {
  // Parallel pale roof barrels with a warm slatted transom at the entrance.
  f.windows(0, 0, 6.63, 107, 16, 13.49, glass);
  for (let i = -2; i <= 2; i++) {
    const g = f.offset(21.51 * i, 0, 0);
    g.solid('arch', 0, 0, 13.37, 10.76, 9.21, 4.55, pale);
    g.box(0, 0, 12.89, 21.61, 18.39, 0.84, frame);
    for (const d of [-1, 1]) g.beam(0, -8.64, 6.5, 9.77 * d, -8.64, 13, 0.42, wood, 0.57);
    g.box(0, -8.61, 3.47, 0.72, 0.81, 7.17, pale);
  }
  f.box(0, -8.69, 5.41, 111, 4.76, 0.74, wood);
  for (let i = -23; i <= 23; i++) f.box(i * 2.32, -8.68, 5, 0.33, 5.6, 0.21, copper);
  for (let i = 0; i <= 4; i++) f.box(0, -8.69, 5.68 + 0.43 * i, 111, 0.32, 0.25, copper);
}

export function Beppu(f) {
  storeys(f.offset(-8, 3, 0), 88, 11, 2, 4.1, 0xb6ab92, dark, 2.3);
  f.box(-8, -4.44, 8.11, 92, 11.56, 0.83, steel);
  for (let j = -4; j <= 4; j++) {
    const x = -8 + 10.23 * j;
    f.box(x, -7.84, 3.97, 0.51, 0.51, 8.1, steel);
    for (const s of [-1, 1]) f.beam(x, -7.84, 5.33, x + 3.93 * s, -7.84, 7.84, 0.33, wood);
  }
  // A steaming public hand bath on a small stone apron.
  const b = f.offset(16, -5.92, 0.08);
  b.box(0, 0, 0.13, 14, 7, 0.42, 0x948979);
  b.drum(0, 0, 0.76, 2.26, 0.93, slate);
  b.drum(0, 0, 1.24, 1.94, 0.14, 0x598b97);
  f.plot.plume(b.offset(0, 0, 1.31), 6.47, 1.67);
  for (const x of [-48, -27, -16, 41, 48, 52]) f.tree(x, -5.1, 0, 6.11, 1);
}
