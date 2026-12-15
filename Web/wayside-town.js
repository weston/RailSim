import { lit } from './wayside-light.js';
const circle = 2 * Math.PI;

const cream = 0xeee6d6,
  enamel = 0xe2edf1,
  zinc = 0x9faeb4,
  dark = 0x314354,
  glass = 0x315569;
const tile = [0x4c6175, 0x385574, 0x58565b, 0x9a5540, 0x414e54];
const walls = [0xe8e2cf, 0xc6c3ba, 0xd9c6a9, 0xf2eae0, 0xb69c85];
const pick = (rand, colors) => colors[Math.floor(rand() * colors.length)];

// Gabled tiled roofs, projecting eaves, laundry and little compressor units.
export function house(f, rand, close = true) {
  const wall = pick(rand, walls),
    roof = pick(rand, tile);
  const w = 7 + rand() * 2.8,
    d = 6.8 + rand() * 2,
    h = rand() > 0.16 ? 5.9 : 3.1;
  f.solid('home', 0, 0, h / 2, w, d, h, wall);
  f.solid('attic', 0, 0, h + 0.805, w, d, 1.61, wall);
  f.box(0, 0, 0.17, w + 0.24, d + 0.16, 0.42, 0x87827a);
  f.box(0, 0, h, w + 0.92, d + 0.85, 0.28, roof);
  for (const sign of [-1, 1]) {
    f.beam(0, sign * (d / 2 + 0.52), h + 0.14, 0, 0, h + 1.71, w + 0.85, roof, 0.25);
  }
  f.box(0, 0, h + 1.7, w - 1.65, 0.46, 0.39, roof);
  const face = -d / 2;
  for (let j = 0; j < h - 1; j += 2.8) {
    f.box(0, face - 0.25, j + 2.73, w * 0.93, 0.62, 0.12, roof);
  }
  if (!close) return;
  if (h > 5) {
    f.box(0.18, face - 0.63, 3.08, w * 0.84, 1.5, 0.24, wall);
    f.box(0.18, face - 1.29, 3.61, w * 0.84, 0.17, 1.04, zinc);
    f.box(0.18, face - 1.29, 4.15, w * 0.84, 0.09, 0.09, dark);
    if (rand() < 0.55)
      for (let i = 0; i < 3; i++)
        f.box(-1.6 + i * 1.12, face - 1.38, 4.1, 0.82, 0.12, 0.93, [cream, 0x77acde, 0xffb68c][i]);
  }
  f.box(w * 0.4, face - 0.37, 0.58, 1, 0.63, 0.81, enamel);
  f.box(w * 0.4, face - 0.72, 0.58, 0.55, 0.07, 0.55, zinc);
  f.box(0, -6.6, 0.59, w + 0.6, 0.22, 1.18, 0xa09c8e);
  if (rand() < 0.6) f.tree(-w * 0.53, -4, 0, 4 + rand() * 3, 1);
}

export function houses(p, side, sparse = false) {
  const rand = p.fork();
  for (let row = 0; row < (sparse ? 1 : p.compact ? 2 : 3); row++) {
    const count = sparse ? 5 : 11;
    for (let i = 0; i < count; i++) {
      const x = ((i + 0.5) * 160) / count;
      if (sparse && side > 0 && p.near('ohikage', x, 53)) continue;
      const y = 17.2 + row * 19 + rand() * 1.6;
      const f = p.at(x, side * y, -1.08, side < 0 ? Math.PI : 0);
      house(f, rand, !row);
      if (!row && i % 2 === 0) {
        f.drum(5.7, -8.7, 4.92, 0.123, 10, 0x696862);
        f.box(5.7, -8.7, 9.4, 0.21, 2.2, 0.16, dark);
        f.drum(5.7, -8.3, 8.17, 0.28, 0.79, zinc);
      }
      if (sparse) f.tree(6.2, -1, 0, 7 + rand() * 6, rand() < 0.55 ? 1 : 0);
    }
  }
  const trees = p.fork();
  for (let i = 0; i < 32; i++)
    p.at(5 * i + 2, side * (sparse ? 35 + trees() * 10 : 67 + trees() * 18), -1).tree(
      0,
      0,
      0,
      8 + trees() * 10,
      i % 3,
    );
}

export function footbridge(p, s) {
  const f = p.centre(s),
    width = 35 + p.spacing,
    half = width / 2;
  f.box(0, 0, 9.48, 4.6, width, 0.68, 0x87bdc9);
  for (const sign of [-1, 1]) {
    f.box(sign * 2.13, 0, 10.32, 0.16, width, 1.18, zinc);
    f.box(sign * 2.13, 0, 10.97, 0.19, width, 0.1, cream);
    f.box(0, sign * (half - 6.8), 4.19, 1.44, 1.42, 10.3, 0x92a2a8);
    f.beam(0, sign * (half - 2.7), 9.28, sign * 17, sign * (half - 2.7), -0.62, 3.5, 0x87bdc9, 0.87);
  }
}

// Two fixed clock faces span the legs below the moving rim. Their
// amber display uses the same instanced boxes as the warehouse lights.
function clockFace(f, r) {
  const frame = lit(0x8798a1, 0.33, 0x73afff);
  const led = lit(0xffd45a, 2.54, 0xffba54, true);
  for (const side of [-1, 1]) {
    const g = f.offset(0, side * 3, 1.03 * r, side > 0 ? Math.PI : 0);
    g.box(0, 0, 0, 7.91, 0.64, 3.07, dark);
    g.box(0, -1.27, -9.49, 12.61, 0.39, 0.28, frame);
    for (const d of [-1, 1]) {
      g.box(0, 0, 1.54 * d, 8.12, 0.73, 0.21, frame);
      g.box(0, -0.37, d * 0.49, 0.25, 0.14, 0.25, led);
      g.beam(d * 2.49, 0, -1.47, -d * 6.31, -1.27, -9.49, 0.31, frame);
    }
    for (const x of [-2.83, -1.14, 1.14, 2.83]) {
      for (const d of [-1, 1]) {
        g.box(x, -0.36, d * 0.99, 1.19, 0.13, 0.18, led);
        g.box(x + d * 0.53, -0.36, 0, 0.19, 0.13, 1.97, led);
      }
      if (x === -1.14 || x === 2.83) g.box(x, -0.36, 0, 1.23, 0.13, 0.19, led);
    }
  }
}

// Shared by the Yokohama waterfront and Kagoshima's station roof.
export function wheel(f, r, clock = false) {
  const red = 0xe4412c;
  const count = clock ? 60 : 36;
  const height = r + (clock ? 3.7 : 5);
  // Four fans of light turn with the spokes at Minato Mirai. The
  // rooftop wheel in Kagoshima has a simpler two-colour rim.
  const spokes = (
    clock
      ? [
          0x174cfe, 0x128bff, 0x27cdf7, 0x22cd91, 0x69da32, 0xffce26, 0xff7838, 0xff1e59, 0xf91cab, 0xdd19ff,
          0x8f27fd, 0x6a19ff, 0x4345fc, 0xed1aff, 0xff2965,
        ]
      : [0x38d7db, 0xffcc6a]
  ).map((t) => lit(enamel, 2.86, t));
  for (const sign of [-1, 1])
    for (const leg of [-1, 1])
      f.beam(
        leg * r * 0.51,
        sign * 5,
        0,
        0,
        sign * 2,
        height,
        1.15,
        clock ? lit(0xb7c2c9, 0.62, 0x2571ea) : lit(red, 0.62, 0xff4937),
      );
  f.box(0, 0, 1, r * 1.43, 12, 2, cream);
  if (clock) clockFace(f, r);
  f.plot.moving(
    f.offset(0, 0, height),
    (g) => {
      for (let i = 0; i < count; i++) {
        const a = (i * circle) / count,
          b = ((i + 1) * circle) / count;
        const light = spokes[i % spokes.length];
        const x = r * Math.cos(a),
          z = r * Math.sin(a);
        for (const sign of [-1, 1]) {
          g.beam(x, sign * 1.38, z, r * Math.cos(b), sign * 1.38, r * Math.sin(b), 0.52, light);
          g.beam(0, sign * 1.38, 0, x, sign * 1.38, z, clock ? 0.23 : 0.142, light);
          if (clock)
            for (const t of [0.39, 0.66, 0.85])
              g.beam(
                t * x,
                sign * 1.38,
                t * z,
                t * r * Math.cos(b),
                sign * 1.38,
                t * r * Math.sin(b),
                0.119,
                light,
              );
          g.beam(x, sign * 1.38, z, 0.85 * r * Math.cos(b), sign * 1.38, 0.85 * r * Math.sin(b), 0.182, zinc);
        }
        g.oval(
          x,
          0,
          z,
          clock ? 0.64 : 1.33,
          2.24,
          clock ? 0.72 : 1.58,
          [red, 0x27b4d4, 0xffc239, 0xf26391, 0x4fbd8e, 0x7f5fba][Math.floor((i * 6) / count)],
        );
      }
      g.oval(0, 0, 0, r * 0.18, 2.6, r * 0.18, lit(red, 0.97, 0x77caff));
      g.oval(0, 0, 0, r * 0.13, 2.76, r * 0.13, dark);
    },
    (node, time) => {
      node.rotation.order = 'ZYX';
      node.rotation.y = time * 0.024;
    },
  );
}

export function waterfront(p, s, side) {
  wheel(p.at(s, side * 24, -1, -side * 1.49), 13.45, true);
  // Setback office slabs of Minato Mirai, with a split crown.
  const tower = p.at(s, -side * 106, -1, 0.31);
  for (const d of [-1, 1]) {
    for (let i = 0; i < 8; i++) {
      const w = 13 - i * 0.63;
      const setback = tower.offset(0, d * (w * 0.5 + 1.4), i * 12);
      setback.floors(32 - i * 0.57, w, 3, 4, 0x969c9d, 0x3a5866, 1.68);
    }
    tower.box(0, d * 9, 95, 30, 5, 12, lit(zinc, 0.27, 0xa0d8ff));
    tower.box(d * 12, 0, 74, 2.2, 18, 45, cream);
  }
  tower.box(0, 0, 46, 18, 6, 93, dark);
  for (let i = 0; i < 13; i++) {
    const f = p.at(7 + i * 12, -side * 28, -1);
    f.box(0, 0, 3.8, 11.7, 17, 7.6, 0xb86d50);
    f.box(0, 0, 7.72, 12.2, 18, 0.42, 0x6a757a);
    for (const k of [-1, 1]) {
      f.beam(0, k * 9, 7.97, 0, 0, 10.22, 12.1, 0x544e48, 0.3);
      f.box(k * 5.71, side * 8.6, 3.74, 0.5, 0.42, 7.5, 0xd59571);
    }
    for (const z of [2, 5.5]) {
      for (const x of [-3.62, 0, 3.62]) {
        f.box(x, side * 8.61, z, 2.7, 0.31, 2.51, lit(glass, 0.52, 0xffa04d));
        f.box(x, side * 8.8, z, 0.13, 0.17, 2.58, cream);
        f.box(x, side * 8.8, z + 0.42, 2.74, 0.16, 0.1, cream);
      }
    }
    if (i % 2) f.tree(-4, side * 13, 0, 8.2, 1);
  }
}
