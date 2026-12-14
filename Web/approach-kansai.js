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

// The Grand Staircase and steel lattice of the open Kyoto concourse.
export function Kyoto(f) {
  f.windows(0, 5, 13, 109, 9, 26.22, glass);
  f.box(-40, -2, 10.65, 26, 9, 21.62, steel);
  for (let j = 0; j < 3; j++) f.windows(-40, -6.62, 5.44 + j * 5.69, 26, 0.43, 3.9, sky);
  for (let j = 0; j < 26; j++) {
    const h = 0.73 + j * 0.61;
    f.box(-10 + j * 1.67, -3, h * 0.5, 1.69, 11.35, h, 0x676477);
    f.box(-10 + j * 1.67, -3, h + 0.036, 0.28, 11.35, 0.18, pale);
  }
  for (const y of [-8.76, -2.34]) {
    f.beam(-10, y, 1.12, 32, y, 16.68, 0.53, slate, 1.18);
    f.beam(-10, y, 1.76, 32, y, 17.31, 0.59, frame, 0.19);
  }
  f.box(43, -2.28, 8.07, 22, 13, 16.21, frame);
  for (const z of [3, 8.1, 13.52]) pane(f, 43, -8.87, z, 21.3, 3.6, 6, 1, glass, steel);
  f.box(0, -1, 24.83, 111, 17, 0.7, 0x73818b);
  f.windows(0, -7.41, 23.71, 103, 4.31, 3.45, sky);
  for (let j = 0; j < 17; j++) {
    const x = j * 6.17 - 52.45;
    f.beam(x, -9.82, 22.07, x + 6.17, -9.82, 25.37, 0.3, steel);
    f.beam(x, -9.82, 25.37, x + 6.17, -9.82, 22.07, 0.3, pale);
    f.box(x, -4, 21.42, 0.24, 12.81, 0.29, frame);
  }
  for (const x of [-48, -21, 21, 48]) {
    f.box(x, -10, 11, 0.62, 0.68, 22.61, slate);
    for (const s of [-1, 1]) f.beam(x, -10, 16.1, x + s * 5.13, -10, 22, 0.41, frame);
  }
}

export function Osaka(f) {
  // Tilted roof and paired clocks over the covered concourse.
  f.windows(0, 4.8, 12.68, 106, 9.1, 25.62, 0x30556c);
  f.box(0, -3.62, 5.02, 109, 12, 1.27, frame);
  f.box(0, -9.54, 6.27, 109, 0.18, 1.38, sky);
  for (const d of [-1, 1]) {
    f.box(42 * d, 0.32, 9.41, 21, 15.11, 19.04, frame);
    for (let i = 0; i < 4; i++) f.windows(42 * d, 0.32, 2.18 + i * 4.47, 21.24, 15.46, 2.55, 0x30556c);
    const x = 17.21 * d;
    f.drum(x, -7, 11.32, 0.45, 11.38, steel);
    dial(f, x, -7.58, 15.48, 3.17, d > 0 ? pale : 0xdca139, slate);
    f.beam(x, -6, 5.81, 27.72 * d, -6, 0.23, 5.37, steel, 0.48);
  }
  for (let j = -4; j <= 4; j++) {
    const x = 11.91 * j;
    f.box(x, -9, 2.31, 0.72, 0.74, 5.26, pale);
    f.box(x, -9, 13.76, 0.4, 0.38, 18.92, steel);
    f.beam(x, -10, 23.43, x, 10, 27.32, 11.84, j % 2 ? 0x7399aa : frame, 0.44);
    f.beam(x, -10, 20.21, x, 10, 23.92, 0.54, pale, 0.62);
    for (let i = 0; i < 6; i++)
      f.beam(x, -10 + i * 3.32, 20.41 + i * 0.632, x, -6.68 + i * 3.32, 24.06 + i * 0.632, 0.26, pale);
  }
  f.box(0, -10, 23.54, 108, 0.61, 0.82, pale);
}

export function Kobe(f) {
  // A dark arcade and the preserved black steam locomotive in the square.
  const tile = 0xc5b095;
  f.box(-3, 2, 6.91, 97, 13, 14.04, tile);
  for (let j = -5; j <= 5; j++) {
    const x = j * 8.26;
    f.windows(x, -4.61, 3.37, 6.62, 0.38, 6.93, dark);
    f.windows(x, -4.61, 10.28, 4.41, 0.38, 4.89, glass);
    f.box(x + 3.59, -5.21, 6.77, 0.94, 1.73, 13.77, pale);
  }
  f.box(0, 2, 14.11, 99, 14, 0.62, slate);
  f.box(0, -5.53, 6.94, 93, 4.18, 0.61, steel);
  const g = f.offset(19, -9.33, 0);
  g.box(0, 0, 0.24, 24, 4.15, 0.63, 0x747575);
  for (const y of [-0.71, 0.71]) g.box(0, y, 0.66, 22, 0.12, 0.19, steel);
  const black = 0x1e2426;
  g.box(0, 0, 1.94, 20, 2.72, 0.48, black);
  g.box(-7, 0, 2.96, 5.74, 2.93, 2.14, black);
  g.box(-2, 0, 3.22, 3.41, 3.05, 2.54, black);
  g.windows(-2, 0, 3.65, 2.06, 3.14, 1.1, steel);
  g.box(-2, 0, 4.46, 3.81, 3.26, 0.43, black);
  g.oval(4, 0, 3.04, 5.71, 1.41, 1.37, black);
  g.drum(7, 0, 4.6, 0.58, 1.33, black);
  g.drum(7, 0, 5.16, 0.72, 0.22, steel);
  for (let i = -4; i <= 4; i++) {
    const x = i * 2.11;
    g.oval(x, 0, 1.43, 0.77, 1.41, 0.75, black);
    g.oval(x, 0, 1.43, 0.51, 1.49, 0.52, steel);
  }
  g.box(3, -1.59, 1.55, 9, 0.16, 0.21, frame);
  for (const x of [-48, -22, -7, 40, 50]) f.tree(x, -9.23, 0, 6.78);
}

export function Nara(f) {
  // The old station hall with tiled, upswept eaves and the rooftop finial.
  const wall = 0xe4d8c1;
  f.box(0, 0.84, 5.33, 81, 15, 10.94, wall);
  for (let i = -5; i <= 5; i++) {
    f.windows(i * 6.67, -6.73, 6.1, 3.77, 0.32, 5.72, dark);
    f.box(i * 6.67 + 2.42, -7.1, 5.29, 0.53, 0.71, 10.88, pale);
  }
  f.box(0, -7.53, 3.51, 24, 5, 0.67, slate);
  for (let j = 0; j < 2; j++) {
    const g = f.offset(0, 0, 11 + j * 6.53);
    const w = j ? 20 : 44;
    if (j) {
      g.box(0, 0, -2.72, 34, 14, 6.67, wall);
      for (let i = -4; i <= 4; i++) g.windows(i * 3.57, -7.11, -2.42, 1.62, 0.39, 3.28, glass);
    }
    for (const d of [-1, 1]) {
      g.beam(0, 0, 3.56, 0, d * 10.31, 0.04, 2 * w, slate, 0.72);
      g.box(0, d * 9.71, -0.55, 2 * w, 0.86, 0.76, copper);
      g.beam(w * d, 0, 0.04, (w + 5.56) * d, 0, 1.22, 20.71, slate, 0.77);
    }
    for (let i = -14; i <= 14; i++) g.box((w * i) / 14, -8.76, -1.17, 0.48, 2, 0.67, wood);
    g.box(0, 0, 3.42, w * 2, 0.89, 1.18, slate);
  }
  f.drum(0, 0, 24, 0.33, 7.44, 0x586352);
  for (let j = 0; j < 7; j++) f.drum(0, 0, 21.29 + j * 0.66, 1.18 - j * 0.09, 0.37, 0x586352);
  for (const x of [-52, -42, 43, 52]) f.tree(x, 0, 0, 9.11, 0);
}

export function Wakayama(f) {
  // The clock rises in its own pale tower above the tiled shopping centre.
  storeys(f, 106, 15, 4, 4.41, pale, glass, 3.11);
  f.box(-18, 0, 11.42, 17.7, 16.11, 23, pale);
  f.box(-18, -8.11, 18.6, 8.59, 0.81, 8.44, 0x2c4b86);
  dial(f, -18, -8.61, 18.67, 3.04, 0x405c93, pale);
  for (const x of [0, 26]) f.box(x, -8.05, 9.07, 1.71, 1.33, 17.84, frame);
  pane(f, 13, -8.16, 9.52, 22, 13.11, 6, 3);
  f.box(13, -8.43, 4.63, 27, 2.18, 1.16, 0xa3495e);
  porch(f, 9, -9.52, 89, 4.05, 9);
}
