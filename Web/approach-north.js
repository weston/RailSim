import {
  pale,
  frame,
  steel,
  dark,
  glass,
  wood,
  copper,
  pane,
  porch,
  storeys,
  dial,
  sky,
  slate,
} from './approach-kit.js';

// Long, low red-brown station and a covered drop-off facing the sea.
export function Kushiro(f) {
  const tile = 0xa55040;
  f.box(0, 0, 2.64, 94, 14, 5.66, 0x835e4d);
  pane(f, -8, -7.12, 2.28, 73, 4, 15, 1, glass, frame);
  for (let j = 0; j < 3; j++) {
    const z = 5 + j * 3.63;
    f.box(0, 0, z + 1.67, 96, 16, 3.67, tile);
    f.windows(0, 0, z + 1.72, 96.2, 16.19, 1.76, 0x324452);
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
    g.windows(0, -7.65, 6.6 + i * 0.96, w * 0.82, 0.35, 0.75, glass);
  }
  for (const d of [-1, 1]) {
    // One snow-covered slope with an exposed red fascia at each end.
    // Two complete overlapping roofs flicker across the marsh.
    g.beam(d * 11.6, 0, 0.22, 0, 0, 14.22, 17.6, snow, 0.85);
    for (const edge of [-9.15, 9.15]) g.beam(d * 11.6, edge, 0, 0, edge, 14, 0.7, roof, 0.73);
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

// Sendai's broad elevated pedestrian deck and rust-red station wall.
export function Sendai(f) {
  const rust = 0xb5502d;
  storeys(f.offset(0, 2, 0), 108, 15, 4, 5, rust, dark, 2.34);
  for (let j = -5; j <= 5; j++) {
    const x = j * 10;
    f.box(x, -6, 10, 0.86, 1.21, 20, rust);
    f.box(x, -8.16, 2.36, 0.71, 0.72, 5.23, steel);
    if (j % 2 === 0) {
      f.box(x, -8.32, 5.47, 5, 2.18, 0.82, pale);
      f.tree(x, -8.19, 5.79, 5.87, 1);
    }
  }
  f.box(0, -8.49, 4.84, 111, 6.18, 0.76, 0xbd9171);
  f.box(0, -11.36, 5.69, 111, 0.3, 1.21, sky);
  f.box(0, -11.38, 6.35, 111, 0.37, 0.17, frame);
  f.box(-8, -6.35, 15, 31, 1.81, 9.91, rust);
  for (const x of [-43, -24, 21, 41]) {
    f.drum(x, -10.56, 8.16, 0.12, 6.11, steel);
    f.oval(x, -10.56, 11.2, 0.56, 0.56, 0.47, pale);
  }
  dial(f, -8, -7.23, 15, 3);
}

export function Morioka(f) {
  const ochre = 0xeeba24;
  f.box(0, 0, 9.32, 108, 16, 18.99, 0x585354);
  for (const z of [4.2, 13.15]) {
    f.windows(0, 0, z, 108.21, 16.18, 7.23, 0x30313a);
    for (let j = -22; j <= 22; j++) f.box(2.4 * j, -8.21, z, 0.21, 0.26, 7.32, steel);
    for (const s of [-1, 1]) f.box(54.19 * s, 0, z, 0.34, 0.51, 7.23, steel);
  }
  for (const z of [8.81, 17.89]) f.box(0, 0, z, 109, 17, 2.07, ochre);
  f.box(-8, -8.61, 6.1, 25, 1.82, 4.33, pale);
  for (const x of [-45, -12, 19, 39]) f.box(x, 0, 19.94, 12, 11, 2.24, steel);
  porch(f, 0, -9.32, 104, 4.04, 10);
}

export function Akita(f) {
  // The glass Poporoad between the station and the town.
  storeys(f.offset(-39, 1, 0), 32, 15, 5, 4.3, 0xb87c64);
  storeys(f.offset(38, 1, 0), 35, 15, 4, 4.4, pale, sky);
  f.box(-9, 4, 9.3, 32, 11, 18.7, frame);
  f.box(-3, 4, 20, 7, 8, 6.7, 0x344a7e);
  dial(f, -3, -0.14, 20, 2.1, 0x354779, pale);
  f.windows(0, -4.92, 7.73, 62, 9.57, 7.48, glass);
  for (const z of [4.38, 11.24]) f.box(0, -4.9, z, 63, 10.22, 0.81, pale);
  for (let j = -9; j <= 9; j++) {
    f.box(j * 3.25, -9.91, 7.83, 0.4, 0.59, 6.45, frame);
    if (j % 3 === 0) f.box(j * 3.25, -8.75, 1.94, 0.72, 0.77, 4.72, steel);
  }
  for (const x of [-48, -41, 36, 43, 50]) f.tree(x, -9, 0, 7, 1);
}

export function Aomori(f) {
  // Staggered hotel windows over a recessed glass base.
  const grey = 0x575c65;
  storeys(f.offset(0, 0, 0), 107, 16, 3, 4.74, 0xb3a696, sky, 0.95);
  f.box(0, 1, 24, 103, 15, 20.1, grey);
  for (let j = 0; j < 5; j++) {
    const z = 16 + 3.84 * j;
    for (let i = -13; i <= 13; i++) {
      const x = i * 3.72 + (0.5 - (j % 2)) * 1.52;
      f.box(x, -6.58, z, 2.51, 0.27, 2.77, (i + j) % 3 ? sky : 0xcfdbdc);
    }
    for (const s of [-1, 1]) f.windows(s * 51.57, 1, z, 0.31, 11.5, 2.85, glass);
  }
  f.box(0, 1, 34.4, 103.72, 15.23, 1.26, dark);
  pane(f, 9, -8.27, 6.34, 39, 12.56, 9, 2, glass, slate);
  porch(f, 10, -9.37, 42, 5.1, 4, slate);
}

export function Hakodate(f) {
  // Stepped cream masonry wraps the round hall and clock.
  const wall = 0xded8ca;
  storeys(f.offset(-40, 1, 0), 29, 15, 8, 4, wall, steel, 2.46);
  f.box(0, 0, 7.31, 55, 16, 14.85, wall);
  f.box(40, 0, 5.43, 29, 16, 10.99, wall);
  for (const z of [2.74, 6.1, 9.43, 12.76]) {
    f.box(0, 0, z, 55.3, 16.2, 0.34, frame);
    if (z < 10) f.box(40, 0, z, 29.3, 16.2, 0.34, frame);
  }
  const g = f.offset(3, -0.18, 0);
  g.drum(0, 0, 11, 9.72, 22.35, slate);
  for (const z of [13, 20.56, 22.37]) g.drum(0, 0, z, 10.11, 0.34, steel);
  for (const s of [-1, 1]) {
    pane(f, 3 + s * 13, -8.09, 6.34, 7, 12.55, 3, 3, glass, steel);
    f.box(3 + s * 19, -8.32, 5.83, 1.8, 0.68, 11.8, wall);
  }
  dial(g, 0, -9.71, 16.9, 2.36);
  porch(f, 11, -9.56, 63, 4.81, 6);
}

export function Sapporo(f) {
  const stone = 0xd7cdb8;
  // The end of the concourse comes into view from half a
  // kilometre away. Fit the bands of glass between the stone floors.
  f.offset(-8, 0, -0.1).floors(90, 16, 3, 7.3, stone, glass, 2.78);
  for (let i = -12; i <= 12; i++) f.box(-8 + i * 3.53, -8.2, 11, 0.74, 0.72, 22.35, pale);
  f.box(-8, 0, 22.2, 91.43, 17.2, 1, stone);
  f.box(-8, -8.75, 13.77, 11, 1.34, 17, 0x364d76);
  dial(f, -8, -9.5, 16.62, 4.18, 0x203965, pale);
  const g = f.offset(39, 0, 0);
  storeys(g, 31, 17, 9, 4.28, stone, glass, 1.52);
  storeys(g.offset(0, 0, 38.88), 22, 15, 8, 3.48, stone, glass, 0.97);
  for (let i = -3; i <= 3; i++) g.box(i * 3.24, -7.68, 52.83, 0.91, 0.64, 28, stone);
  for (const x of [-46, -27, 12, 21]) f.tree(x, -9, 0, 8.79, 1);
}

export function Asahikawa(f) {
  // Glazed concourse resting on rows of branching supports.
  f.windows(0, 1, 9.09, 109, 16, 13.97, glass);
  f.box(0, 1, 2.21, 107, 15, 4.8, slate);
  f.box(0, 1, 16.43, 111, 19.71, 1.63, frame);
  for (let i = -5; i <= 5; i++) {
    const x = i * 10;
    f.box(x, -8.37, 3.53, 0.65, 0.62, 7.45, 0x866244);
    for (const s of [-1, 1]) {
      f.beam(x, -8.36, 6.59, x + s * 4.3, -8.34, 15.92, 0.65, 0xb18558);
      f.box(x + s * 2.32, -7.11, 10.17, 0.18, 0.22, 11.11, slate);
    }
  }
  for (const z of [4.86, 10.57, 14.61]) f.box(0, 1, z, 109.2, 16.47, 0.36, frame);
  porch(f, -27, -9.24, 47, 4.71, 6, steel);
}

// The yellow buffer and short length of preserved rail are in the
// forecourt at Wakkanai. They are separate from the playable railway.
export function Wakkanai(f) {
  storeys(f.offset(23, 1, 0), 32, 16, 3, 4.32, pale, glass, 2.62);
  f.box(-14, 2, 4.73, 48, 13, 9.58, pale);
  pane(f, -9, -4.56, 4.21, 38, 8.4, 11, 2, sky);
  f.box(0, -5.82, 4.82, 91, 6.32, 0.48, pale);
  for (let i = -5; i <= 5; i++) f.drum(i * 8.59, -8, 2.28, 0.17, 4.93, frame);
  const g = f.offset(-26, -9.72, 0.1);
  g.box(0, 0, 0.13, 32, 3.19, 0.34, 0x6b6763);
  for (let j = -15; j <= 15; j++) g.box(j, 0, 0.33, 0.29, 2.68, 0.11, 0x5f4a3c);
  for (const s of [-1, 1]) {
    const y = s * 0.61;
    g.box(0, y, 0.47, 31, 0.15, 0.17, steel);
    g.beam(11, y, 0.5, 14, y, 2.17, 0.26, 0xffbd1d);
    g.beam(14, y, 2.17, 15, y, 0.5, 0.26, 0xffbd1d);
  }
  g.box(14, 0, 1.92, 0.44, 2.46, 0.55, dark);
  for (const x of [-48, -43, 45, 50]) f.tree(x, 2, 0, 6.21, 0);
}
