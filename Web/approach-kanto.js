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

// Compress the long Marunouchi elevation into two domed octagonal
// pavilions and the ceremonial entrance. The end elevations wrap back
// so the recesses and stone quoins are visible looking along the street.
export function Tokyo(f) {
  const brick = 0x9d4332,
    stone = 0xe6d8c1,
    roof = 0x414049;
  f.box(0, 0, 8.36, 108, 13.8, 16.9, brick);
  for (const z of [0.6, 5.62, 11.18, 16.67]) f.box(0, 0, z, 108.2, 14.2, z < 1 ? 1.48 : 0.52, stone);
  for (const side of [-1, 1]) {
    f.beam(0, 7.5 * side, 16.94, 0, side * 3.5, 20.78, 109, roof, 0.38);
    for (let i = 0; i < 8; i++) {
      const x = side * (10.7 + i * 4.42);
      for (const z of [3.22, 8.36, 13.92]) {
        if (!f.plot.compact) f.box(x, -6.99, z, 2.42, 0.22, 3.3, stone);
        f.box(x, -7.12, z, 1.77, 0.17, 2.81, dark);
      }
      if (i % 2) f.box(x + side * 2.18, -7.08, 8.43, 0.62, 0.46, 16.3, stone);
    }
    const g = f.offset(47.4 * side, 0, 0);
    for (let i = 0; i < 4; i++) {
      const bay = g.offset(0, 0, 0, (Math.PI * i) / 4);
      bay.box(0, 0, 9.78, 7.82, 18.82, 19.8, brick);
      for (const z of [1, 6.36, 12.22, 19.5]) bay.box(0, 0, z, 8.16, 19.44, z > 19 ? 1.43 : 0.67, stone);
      for (const d of [-1, 1]) {
        bay.box(d * 3.74, -9.46, 9.42, 0.73, 0.59, 18.81, stone);
        bay.box(d * 3.74, 9.46, 9.42, 0.73, 0.59, 18.81, stone);
        for (const z of [3.58, 9.44, 15.66]) bay.box(d * 1.71, 0, z, 1.96, 19.04, 3.75, dark);
      }
    }
    g.drum(0, 0, 20.53, 8.74, 1.64, roof);
    g.oval(0, 0, 21.14, 8.64, 8.64, 6.21, roof);
    g.drum(0, 0, 27.66, 1.45, 2.66, stone);
    g.oval(0, 0, 28.97, 1.64, 1.64, 1.17, roof);
    g.drum(0, 0, 30.53, 0.14, 3.8, steel);
    f.beam(0, -0.15, 27.61, side * 10.4, -0.15, 17.06, 17.45, roof, 0.84);
    f.beam(0, -8.96, 26.76, side * 9.28, -8.96, 17.12, 0.5, stone, 0.66);
    f.box(7.61 * side, -8.45, 9.4, 1.22, 1.65, 19.13, stone);
  }
  f.box(0, 0, 20.72, 96, 7.22, 0.56, roof);
  f.box(0, 0, 8.67, 16.67, 17.16, 17.64, brick);
  for (let j = 0; j < 6; j++) f.box(0, 0, 17.8 + 1.42 * j, 16.87 - 2.77 * j, 17.21, 1.49, brick);
  for (let i = -1; i <= 1; i++) {
    f.box(i * 4, -8.72, 6, 3.04, 0.58, 10.65, dark);
    f.oval(i * 4, -8.72, 11.19, 1.52, 0.29, 1.49, dark);
  }
  f.box(0, -9.1, 6, 16, 2.8, 0.45, stone);
  dial(f, 0, -8.56, 18.2, 2.21, stone, slate);
}

// JR Yokohama Tower — slender high block, strips of contrasting cladding
// and a tall glazed void facing the square.
export function Yokohama(f) {
  storeys(f.offset(-28, 1, 0), 54, 16, 6, 4.16, 0xc7c6c0, sky, 2.41);
  const tower = f.offset(-34, 2, 25.22);
  storeys(tower, 34, 14, 15, 3.72, 0xacb1b6, glass, 0.58);
  for (let i = -7; i <= 7; i++) tower.box(i * 2.27, -7.2, 28, 0.31, 0.42, 56, pale);
  f.box(26, 1, 14.3, 53.82, 17, 29, pale);
  pane(f, 25, -7.52, 14, 40, 26.8, 12, 6, 0x438194, 0x788990);
  for (const x of [2, 12, 38, 50]) f.box(x, -7.73, 14.2, 0.48, 0.81, 27.5, copper);
  for (const x of [-46, -28, -10]) {
    f.box(x, -7.58, 12, 1.22, 1.25, 24, frame);
    f.box(x, 0, 25, 16, 11, 1.72, 0x48643c);
  }
  f.box(54.32, 1, 14, 3.5, 16.4, 28.4, slate);
  for (let i = 0; i < 5; i++) f.box(56.1, 1, 4.26 + i * 4.55, 0.24, 15, 2.87, sky);
  porch(f, 0, -9.32, 77, 5.34, 8);
}

export function Chiba(f) {
  storeys(f.offset(0, 1, 0), 109, 15, 5, 4.56, 0xe4dfd7, steel, 3.46);
  // Glazed head house and open mall with pale fins and a rooftop garden.
  pane(f, 11, -6.64, 9, 54, 17.5, 13, 3, 0x548b92, slate);
  for (const side of [-1, 1]) {
    const x = side * 46;
    f.box(x, -6.7, 14.08, 14, 1.31, 11.68, pale);
    for (let j = -4; j <= 4; j++) f.box(x + 1.49 * j, -7.54, 14.08, 0.37, 0.63, 11.56, frame);
    f.box(x, -7, 5.5, 14, 2.5, 0.91, steel);
    f.box(x, 0, 23.1, 17, 13, 1.7, 0x547536);
  }
  for (let j = -3; j <= 3; j++) {
    const x = 11 + j * 8.71;
    f.box(x, -7.9, 6.31, 1.03, 2.86, 13.46, pale);
    f.box(x, -7.56, 16.23, 0.39, 0.58, 6, frame);
  }
  for (const z of [6.48, 12.64, 18.66]) f.box(11, -7.26, z, 56, 3.48, 0.66, pale);
  f.box(-29, -7, 10.4, 20, 1.4, 20.91, 0xaa9074);
  pane(f, -29, -7.79, 6, 16, 12, 4, 2);
  for (const x of [-50, -44, -41, 43, 47, 52]) f.tree(x, -2, 23.72, 5.3);
  porch(f, 8, -9.1, 72, 5.03, 7);
}

// Kōshū Yume Kōji beside the north exit. Tiled merchant houses,
// the reconstructed bell tower, and a ridge of dark stone.
export function Kofu(f) {
  f.box(0, 0, 0.41, 114, 20.7, 1.22, 0x858078);
  for (const [x, w, h] of [
    [-47, 17, 7.6],
    [-28, 19, 9.7],
    [-10, 15, 6.9],
    [26, 21, 8.6],
    [46, 17, 7.4],
  ]) {
    const g = f.offset(x, 0, 0.93);
    g.box(0, 0, h / 2, w, 14, h, x === 26 ? 0xa16946 : pale);
    for (const side of [-1, 1]) {
      g.beam(0, 0, h + 3, 0, side * 8.44, h, w + 1.47, slate, 0.48);
      for (let j = 0; j < 4; j++)
        g.box(side * w * 0.49, 0, h + 0.43 + j * 0.71, 0.76, 13.62 - 3.38 * j, 0.73, pale);
      g.box(side * w * 0.46, -7.12, h * 0.5, 0.42, 0.54, h, wood);
    }
    g.box(0, 0, h + 3, w + 0.84, 0.52, 0.61, slate);
    pane(g, 0, -7.08, 2.03, w - 1.36, 3.31, 6, 1, dark, wood);
    g.beam(0, -7, 4.81, 0, -9.34, 4.12, w + 0.6, slate, 0.35);
    for (let i = -1; i <= 1; i++) g.box(i * w * 0.27, -7.08, h * 0.76, 2.3, 0.43, 1.7, dark);
  }
  const b = f.offset(6.5, -0.45, 1);
  for (let j = 0; j < 7; j++) {
    const d = 10.32 - 0.64 * j;
    b.box(0, 0, 1.54 + j * 2.96, d, d, 3, 0x714833);
    b.box(0, 0, 0.27 + j * 2.96, d + 0.56, d + 0.56, 0.36, 0x432d25);
    if (!f.plot.compact)
      for (let i = -2; i <= 2; i++) b.box((d * i) / 5, -d * 0.5, 1.52 + j * 2.96, 0.14, 0.24, 2.78, copper);
  }
  for (let i = 0; i < 4; i++) {
    const g = b.offset(0, 0, 0, (i * Math.PI) / 2);
    g.beam(5.37, -5.37, 0, 2.66, -2.66, 24, 0.54, dark);
    g.box(0, -3.66, 16.1, 1.69, 0.23, 3.07, pale);
    g.box(0, -3.81, 16.1, 1.15, 0.26, 2.54, dark);
    g.beam(0, -5.81, 24, 0, 0, 26, 11.62, slate, 0.51);
  }
  b.drum(0, 0, 22.57, 1.3, 2.6, 0x74663d);
  b.box(0, 0, 20.97, 8, 8, 0.68, dark);
  for (const x of [-55, -18, 15, 37, 52]) f.tree(x, -8.83, 1, 5.7, 1);
}
