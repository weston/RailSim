import { lit } from './wayside-light.js';
const navy = 0x1d394d,
  steel = 0x6c7b84,
  pearl = 0xd5dbd9,
  orange = 0xe4562a,
  safety = 0xffbb35;
const boxes = [0x88384d, 0x9a3d50, 0x872f46, 0x305875, 0xd1cfbd, 0x318d8c];

export function towpath(p) {
  const side = -1;
  for (let j = 0; j < 20; j++) {
    const x = j * 8;
    // The promenade follows the far bank. Retain it down to the water
    // even where a climbing railway leaves the level canal well below.
    const f = p.at(x + 4, side * 37.5, -1.62);
    const path = (s) => p.at(s, side * 37.5, -1.8);
    path(x).join(path(x + 8), 6.9, 0x948e83, 0.4);
    const depth = f.z - p.water(x + 4, side * 34).z + 0.36;
    f.box(0, 0, -depth / 2 - 0.12, 8.71, 6.72, depth, 0x6e7475);
    f.tree(0, side * 12.14, 0.54, 5 + p.random() * 5, 1);
    if (j % 4 === 0) {
      f.drum(0, -side * 2.64, 2.44, 0.1, 5.12, steel);
      f.oval(0, -side * 2.64, 5.14, 0.34, 0.34, 0.43, lit(pearl, 2.27, 0xffdc93));
    }
    if (j % 2) f.oval(0, side * 4.61, 0.3, 4.56, 2.94, 2.2, 0x607530);
  }
  for (let j = 0; j < 5; j++) {
    const f = p.at(16 + j * 32, side * 71, -1);
    const h = 7 + p.random() * 10;
    f.box(0, 0, h * 0.5, 27, 26, h, j % 2 ? 0x9ba7ac : 0xd8cfc1);
    f.box(0, 0, h, 28, 27, 0.65, steel);
    f.box(0, 0, h * 0.76, 27.2, 26.3, 2, j % 3 === 0 ? navy : lit(navy, 0.15, 0xffdb99));
    f.box(3, 1, h + 1.3, 8, 7, 2.8, pearl);
    for (let k = -1; k <= 1; k++) f.box(k * 7.5, 0, 2.3, 6.36, 26.4, 4.7, 0x67787e);
  }
}

export function container(f, x, y, z, color, detail) {
  f.solid(detail ? 'cargo' : 'box', x, y, z + 1.32, 6, 2.45, 2.64, color);
  if (!detail) return;
  for (const d of [-1, 1]) {
    for (const edge of [-1, 1]) f.box(x + d * 3.045, y + edge * 0.48, z + 1.32, 0.13, 0.084, 2.58, pearl);
    f.box(x, y, z + 1.32 + d * 1.25, 6.05, 2.53, 0.14, steel);
  }
  f.box(x - 1.49, y, z + 1.73, 1.59, 2.61, 0.49, pearl);
}

export function yard(p, side, tracks) {
  const r = p.fork();
  for (let row = 0; row < (p.compact ? 3 : 5); row++) {
    const distance = 11 + row * 5.6;
    for (let j = 0; j < 8; j++) {
      const x = 10 + j * 20;
      const f = p.at(x, side * distance, -0.91);
      if (row < 2 && tracks) {
        for (const k of [-1, 1]) f.box(0, k * 0.73, 0.09, 20.16, 0.16, 0.16, steel);
        if (j === 7 || (row === 0 && j === 3)) continue;
        f.box(0, 0, 1.02, 19.62, 2.72, 0.36, 0x343e40);
        for (const k of [-1, 1]) {
          f.box(k * 6.48, 0, 0.59, 3.4, 1.97, 0.76, navy);
          for (const w of [-1, 1]) f.oval(k * 6.48 + w, 0, 0.57, 0.51, 1.04, 0.51, 0x23282a);
        }
      }
      const car = tracks && row < 2;
      if (!car) f.box(0, 0, -0.27, 19.91, 3.85, 0.54, 0x8f9292);
      const level = car ? 1 : 1 + Math.floor(r() * 3);
      // Keep the seeded gaps but always place the next load directly
      // on the one below, or on the concrete apron / flat wagon.
      const heights = [0, 0, 0];
      for (let a = 0; a < level; a++)
        for (let i = -1; i <= 1; i++) {
          if (r() < 0.13) continue;
          const tier = heights[i + 1]++;
          container(
            f,
            6.26 * i,
            0,
            tier * 2.64 + (car ? 1.2 : 0),
            boxes[Math.floor(r() * boxes.length)],
            row === 0 && tier === 0,
          );
        }
    }
  }
  for (let j = 0; j < 3; j++) {
    const f = p.at(26 + 53 * j, side * 56, -1);
    f.box(0, 0, 5, 47, 27, 10, pearl);
    f.box(0, 0, 10, 49, 29, 0.58, steel);
    f.box(0, 0, 8.61, 47.18, 27.2, 1.03, lit(navy, 0.24, 0xffd390));
    for (let i = -3; i <= 3; i++) f.box(i * 6, 0, 3.44, 4.6, 27.19, 6.96, steel);
  }
}

export function gantry(p, s, side) {
  const f = p.at(s, side * 24.68, -1);
  for (const w of [-1, 1]) {
    for (const d of [-1, 1]) {
      f.beam(w * 5, d * 16, 0, w * 2.3, d * 14, 15, 0.93, safety);
      f.box(w * 5, d * 16, 0.65, 3.3, 1.63, 1.3, navy);
    }
    f.box(w * 2.21, 0, 15, 1.3, 37, 1.74, orange);
  }
  f.box(0, side * 6, 16.1, 6, 6, 2.3, safety);
  f.box(3.7, side * 6, 15, 2.53, 3, 2.6, navy);
  f.box(3.71, side * 6, 15.22, 2.67, 3.08, 1.21, lit(navy, 0.65, 0xfbe4b7));
  for (const x of [-2, 2]) f.box(x, side * 6, 12, 0.094, 0.25, 7, steel);
  container(f, 0, side * 6, 6.6, 0xd1973c, true);
}
export function crane(f, paint = orange) {
  // Contrasting bands let the long jib read against hills or sky.
  for (const x of [-1, 1]) {
    for (const y of [-1, 1]) {
      f.beam(x * 6, y * 9, 0, x * 3, y * 6, 21, 1.42, paint);
      f.box(x * 6, y * 9, 0.9, 4, 2.8, 1.79, steel);
    }
    f.beam(x * 3, -6, 21, x * 1.3, 0, 36, 0.95, paint);
    f.beam(x * 3, 6, 21, x * 1.3, 0, 36, 0.95, paint);
    f.beam(x * 1.3, 0, 36, x * 2.35, -28, 21, 0.16, steel);
    f.beam(x * 1.3, 0, 36, x * 2.35, 15, 21, 0.16, steel);
    for (let i = 0; i < 8; i++) f.box(x * 2.35, 13 - i * 5.8, 21, 1.3, 5.8, 1.88, i % 2 ? pearl : paint);
    f.box(x * 2, -19, 15.3, 0.1, 0.1, 11.46, steel);
  }
  f.box(0, 8, 22, 7, 9, 6, pearl);
  f.box(0, 8, 23, 7.1, 9.1, 1.2, lit(navy, 0.55, 0xffd69a));
  // Hang the trolley under the two girders. Its sides used to share
  // the same plane as the white stripe on the boom.
  f.box(0, -19, 19.01, 5.6, 4, 2.1, paint);
  f.box(0, -19, 10, 6.6, 3.4, 0.59, safety);
  f.box(0, 0, 36, 4, 2.6, 0.9, paint);
  f.box(0, 0, 36.75, 0.63, 0.63, 0.66, lit(orange, 2, 0xff331a));
  for (const x of [-2.35, 2.35])
    for (const y of [-29, -11, 6]) f.box(x, y, 19.91, 0.94, 1.16, 0.32, lit(pearl, 1.86, 0xffebbc));
}
export function ship(f, ferry = true) {
  const hull = ferry ? pearl : navy;
  f.box(0, 0, 0.95, 32, 8, 2.26, hull);
  f.oval(15, 0, 0.99, 6, 4, 1.15, hull);
  f.box(0, 0, 0.39, 32.11, 8.07, 0.44, orange);
  f.box(-10, 0, 4, 8, 7.6, 4.1, pearl);
  f.box(-10, 0, 5.2, 8.22, 7.81, 0.92, lit(navy, 0.36, 0xffcc7e));
  f.box(-12, 0, 7, 2.46, 2.6, 3, orange);
  f.box(-12, 0, 8.6, 2.51, 2.69, 0.36, navy);
  f.drum(-8, 0, 7, 0.134, 6, pearl);
  f.box(-8, 0, 10.11, 0.45, 0.45, 0.43, lit(pearl, 2.15, 0xffebcb));
  if (ferry) {
    f.box(0, 0, 3.34, 28, 7.85, 2.7, pearl);
    f.box(0, 0, 3.5, 28.17, 8.05, 1.39, lit(navy, 1.14, 0xffcc8e));
    for (let i = -7; i <= 7; i++) f.box(1.8 * i, 0, 3.5, 0.19, 8.12, 1.61, pearl);
    f.box(2, 0, 5, 27, 8.23, 0.49, pearl);
    f.box(9, 0, 6.34, 7, 7.33, 2.31, pearl);
    f.box(9, 0, 6.47, 7.2, 7.55, 1.24, lit(navy, 0.58, 0xffebce));
  } else
    for (let i = 0; i < 3; i++)
      for (let k = -1; k <= 1; k++) container(f, -3 + i * 6.3, k * 2.51, 2.11, boxes[i + 2], false);
}
