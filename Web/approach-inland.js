import {
  pale,
  frame,
  steel,
  glass,
  sky,
  pane,
  porch,
  vault,
  wood,
  copper,
  slate,
  dark,
  storeys,
} from './approach-kit.js';

export function Okayama(f) {
  // The bright, closely spaced fins on the east frontage and tram plaza.
  // Use continuous window bands in the end wall too. This elevation
  // stays in view across the water on the Hakubi and Seto lines.
  f.box(0, 0, 0.03, 108, 16, 0.38, pale);
  f.windows(0, 0, 4.31, 108, 16, 8.18, glass);
  f.box(0, 0, 10.61, 108, 16, 4.42, pale);
  f.windows(0, 0, 14.1, 108, 16, 2.56, glass);
  f.box(0, 0, 15.86, 108, 16, 0.96, pale);
  f.box(0, 0, 16.62, 109, 17, 0.74, frame);
  for (let i = -18; i <= 18; i++) {
    f.box(i * 2.94, -8.28, 11.37, 0.34, 0.71, 10.3, pale);
    if (i % 3 === 0) f.box(i * 2.94, -8.11, 4.77, 0.66, 0.39, 9.77, steel);
  }
  for (const s of [-1, 1]) {
    for (let j = -2; j <= 2; j++) f.box(s * 54.2, 3.4 * j, 11.41, 0.37, 0.41, 10.8, pale);
    f.box(s * 43, -8.52, 3.12, 9, 1.78, 6.83, 0xa76b49);
    f.box(s * 43, -9.69, 5.9, 10, 2, 0.54, frame);
  }
  porch(f, 0, -9.32, 73, 4.63, 8);
  for (let i = -8; i <= 8; i++) f.box(4 * i, -9.63, 5.14, 0.46, 3.3, 0.61, 0xd6a778);
}

export function Takamatsu(f) {
  // The glass vault faces the harbour and the colonnade wraps the plaza.
  const g = f.offset(19, 0.31, 0);
  vault(g, 38, 16, 14.4, 8.8, 0x7e949d);
  g.box(0, -8.27, 6.13, 37.2, 0.61, 2.13, steel);
  for (const side of [-1, 1]) {
    g.box(16.31 * side, -8.42, 6.91, 2.42, 0.74, 13.7, pale);
    g.beam(18.82 * side, -8.65, 13.71, 12.29 * side, -8.65, 21.09, 0.54, frame);
  }
  f.box(-27, 1, 7.37, 51, 14, 14.91, pale);
  f.box(-26, 1, 15.17, 53, 14.6, 1.34, steel);
  for (let j = 0; j < 14; j++) f.windows(-50 + j * 3.53, -6.07, 10.63, 1.16, 0.21, 4.04, glass);
  pane(f, -24, -6.11, 3.11, 45, 5.91, 11);
  f.windows(47, 1, 5.3, 16, 14, 11.01, sky);
  for (const z of [4.87, 10.71]) f.box(47, 1, z, 16.46, 14.42, 0.7, frame);
  porch(f, 4, -9.42, 96, 4.54, 12);
  for (const x of [-49, -32, 42, 51]) f.tree(x, -7.88, 0, 6.32, 1);
}

export function Kochi(f) {
  // The cedar-lined whale roof and its great open V supports.
  f.windows(0, 2, 5.91, 105, 14, 12.11, glass);
  f.box(0, -1, 5.61, 108, 16, 1.13, pale);
  for (let j = 0; j < 10; j++) {
    const a = (Math.PI * j) / 10,
      b = (Math.PI * (j + 1)) / 10;
    const y = (t) => -10.31 * Math.cos(t),
      z = (t) => 12 + Math.sin(t) * 7.7;
    f.beam(0, y(a), z(a), 0, y(b), z(b), 110, copper, 0.43);
    f.beam(0, y(a), z(a) + 0.37, 0, y(b), z(b) + 0.37, 110.2, slate, 0.35);
    for (const x of [-54.8, 54.8]) f.beam(x, y(a), z(a) - 0.29, x, y(b), z(b) - 0.29, 0.66, wood, 0.56);
  }
  for (let j = -4; j <= 4; j++) {
    const x = j * 11.6;
    for (const s of [-1, 1]) {
      f.beam(x, -8.16, 5.57, x + s * 5.66, -10.33, 12.05, 0.5, steel);
      f.beam(x, -8.22, 5.57, x + s * 3.45, -8.32, 13.85, 0.42, pale);
    }
    f.box(x, -6.14, 2.51, 0.79, 0.84, 5.73, frame);
  }
  f.box(0, -10.37, 12.18, 111, 0.51, 0.73, frame);
}

export function Matsuyama(f) {
  f.box(0, 0, 10.39, 108, 16, 8.8, frame);
  f.windows(0, 0, 2.93, 108, 16, 6.12, slate);
  for (const z of [8.2, 14.76]) f.box(0, 0, z, 109, 16.67, 0.55, pale);
  for (let i = -16; i <= 16; i++) {
    const x = 3.29 * i;
    f.box(x, -8.44, 11.51, 0.27, 1.17, 8.54, steel);
    if (i % 4 === 0) f.box(x, -8.41, 3.34, 0.82, 0.83, 7.19, pale);
  }
  // A long undulating wood soffit at the entrance.
  for (let j = 0; j < 30; j++) {
    const a = (j - 15) * 3.51,
      b = a + 3.51,
      z = (x) => 5.82 + Math.cos(x * 0.14) * 0.9;
    f.beam(a, -9.11, z(a), b, -9.11, z(b), 4.41, wood, 0.55);
    f.beam(a, -11.25, z(a) + 0.23, b, -11.25, z(b) + 0.23, 0.39, slate, 0.92);
  }
  for (const x of [-47, -32, 28, 41, 52]) f.tree(x, -10.68, 0, 5.39, 1, 3);
}

export function Yonago(f) {
  const red = 0x91473a;
  storeys(f.offset(-35, 1, 0), 39, 14, 3, 4.21, pale, glass, 2.92);
  storeys(f.offset(39, 1, 0), 30, 13, 3, 4.56, 0xbfc4b9, sky, 2.27);
  f.box(2, 0.53, 7.76, 57, 15.11, 15.58, dark);
  f.box(2, -1, 10.44, 56.8, 16, 10.83, wood);
  pane(f, 2, -9.07, 10.37, 50.42, 8.08, 18, 2, 0x366061, copper);
  f.box(2, -9.78, 5, 57, 2.08, 0.84, slate);
  f.box(-40, -6.56, 6.37, 29, 2.56, 4.32, red);
  for (const x of [-23, -13, 17, 27]) f.box(x, -8.11, 2.45, 0.85, 0.96, 5.29, copper);
  for (const x of [37, 42, 48]) f.tree(x, -8.14, 0, 7.57, 1);
}

export function Tottori(f) {
  // Low station ribbon behind the looped white sculpture on the square.
  storeys(f.offset(0, 2.8, 0), 105, 12, 2, 4.41, 0xdfdcd2, sky, 2.58);
  f.box(0, 3, 9.06, 106, 13, 0.65, 0x406591);
  f.box(0, -4.81, 4.38, 106, 4.17, 0.66, pale);
  for (let i = -6; i <= 6; i++) f.box(i * 8.41, -5.64, 2.17, 0.48, 0.57, 4.48, frame);
  const g = f.offset(12, -9.12, 0);
  const loop = (t) => [6.14 * Math.sin(t), -1.11 * Math.sin(2 * t), 1.16 + 4.49 * (1 - Math.cos(2 * t))];
  g.box(0, 0, 0.51, 14.11, 4.71, 1.08, steel);
  for (let j = 0; j < 34; j++)
    g.beam(...loop((j * Math.PI) / 17), ...loop(((j + 1) * Math.PI) / 17), 0.72, pale, 0.96);
  for (const x of [-48, -34, -29, -12, 27, 36, 48]) f.tree(x, -8.47, 0, 7.12, 1);
}
