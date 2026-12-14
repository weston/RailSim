import { pale, frame, steel, glass, sky, pane, porch, vault } from './approach-kit.js';

export function Okayama(f) {
  // The bright, closely spaced fins on the east frontage and tram plaza.
  f.box(0, 0, 8.29, 108, 16, 16.7, pale);
  for (const z of [3.17, 7.12, 14.1]) f.box(0, 0, z, 108.16, 16.12, z < 4 ? 5.9 : 2.56, glass);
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
  for (let j = 0; j < 14; j++) f.box(-50 + j * 3.53, -6.07, 10.63, 1.16, 0.21, 4.04, glass);
  pane(f, -24, -6.11, 3.11, 45, 5.91, 11);
  f.box(47, 1, 5.3, 16, 14, 11.01, sky);
  for (const z of [4.87, 10.71]) f.box(47, 1, z, 16.46, 14.42, 0.7, frame);
  porch(f, 4, -9.42, 96, 4.54, 12);
  for (const x of [-49, -32, 42, 51]) f.tree(x, -7.88, 0, 6.32, 1);
}
