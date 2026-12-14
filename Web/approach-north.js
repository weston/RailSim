import { pale, frame, steel, dark, glass, wood, copper, pane, porch } from './approach-kit.js';

// Long, low red-brown station and a covered drop-off facing the sea.
export function Kushiro(f) {
  const tile = 0xa55040;
  f.box(0, 0, 2.64, 94, 14, 5.66, 0x835e4d);
  pane(f, -8, -7.12, 2.28, 73, 4, 15, 1, glass, frame);
  for (let j = 0; j < 3; j++) {
    const z = 5 + j * 3.63;
    f.box(0, 0, z + 1.67, 96, 16, 3.67, tile);
    f.box(0, 0, z + 1.72, 96.2, 16.19, 1.76, 0x324452);
    for (const x of [-46, -31, -18, -9, 7, 22, 37, 46]) f.box(x, -8.1, z + 1.77, 1.28, 0.31, 2, tile);
  }
  f.box(0, 0, 16, 96.27, 16.21, 0.39, pale);
  for (const x of [-43, -22, -2, 22, 37]) f.box(x, 0.4, 16.81, 8, 6, 1.72, frame);
  for (const s of [-1, 1]) {
    f.box(s * 48, 0, 10.44, 0.53, 10.4, 11.1, 0xddd5c5);
    f.box(s * 12, -8.13, 10.41, 0.37, 0.32, 11.16, pale);
  }
  porch(f, -3, -9.34, 90, 4.73, 9, 0x48322c);
  for (let j = 0; j < 10; j++) f.box(-39.3 + j * 8.14, -11.42, 4.39, 4, 0.26, 0.19, 0xffe3aa);
}

// Shibecha's single storey building has an asymmetric timber entrance,
// low red eaves and an open forecourt. Leave the flanks clear of shops.
export function Shibecha(f) {
  const roof = 0xa2442e,
    snow = 0xeceef0;
  f.box(0, -0.52, 0, 115, 21.86, 0.29, snow);
  f.box(-3, 1, 2.52, 61, 13, 5.14, 0xe0d9c9);
  f.box(-3, 1, 5.31, 62, 15, 0.84, roof);
  for (const side of [-1, 1]) f.beam(-3, 1 + side * 7.84, 5.77, -3, 1, 6.84, 62.6, snow, 0.37);
  for (const x of [-27, -19, -11, -4, 22]) pane(f, x, -5.67, 2.48, 5.6, 2.77, 3, 1, glass, steel);
  for (const x of [-31, -15, 26]) f.box(x, -5.88, 2.6, 0.41, 0.54, 5.24, wood);
  const g = f.offset(8, -1, 0);
  g.box(0, 0, 3.02, 14, 16, 6.17, wood);
  pane(g, 0, -8.1, 3, 11.27, 5.97, 5, 2, dark, frame);
  for (let i = 0; i < 8; i++) {
    const w = 12.12 - 1.5 * i;
    g.box(0, 0, 6.6 + i * 0.96, w, 15, 0.99, copper);
    g.box(0, -7.65, 6.6 + i * 0.96, w * 0.82, 0.35, 0.75, glass);
  }
  for (const d of [-1, 1]) {
    g.beam(d * 11.6, 0, 0, 0, 0, 14, 19, roof, 0.73);
    g.beam(d * 11.6, 0, 0.45, 0, 0, 14.45, 19, snow, 0.38);
    g.beam(d * 10.7, -9.41, 0, 0, -9.41, 13, 0.54, wood, 1.84);
    g.box(4.8 * d, -8.5, 3.25, 0.47, 0.56, 6.56, wood);
  }
  g.box(0, -8.58, 5.94, 11, 0.66, 0.58, wood);
  g.box(0, -8.34, 9.75, 0.29, 0.39, 7.39, wood);
  for (const x of [-53, -43, 34, 46, 52]) {
    f.tree(x, 1, 0, x === 46 ? 11.2 : 7.9, 0);
    f.oval(x, -3.5, 0.2, 4.75, 4.01, 1.04, snow);
  }
  for (let i = 0; i < 4; i++) {
    const x = -52 + i * 5;
    f.drum(x, -9.1, 1.65, 0.097, 3.42, roof);
    f.box(x, -9.1, 3.24, 0.57, 0.59, 0.59, snow);
  }
}
