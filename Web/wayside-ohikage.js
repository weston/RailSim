// Katsunuma. Follow the old Chuo formation into the brick portal.
// In this frame +Y leads into the hillside, +X is the train side.
const brick = 0x96573f,
  stone = 0xc5b79d,
  timber = 0x674634,
  rust = 0x744330;

function portal(f) {
  // The arch ring runs back to a darkened lining. Fill the spandrels
  // from above to keep the opening clear, even from the side window.
  f.box(0, 5.48, 3.85, 12.86, 2.56, 8.14, brick);
  f.box(0, 3.92, 1.39, 5.86, 0.64, 3.46, 0x110f14);
  f.solid('arch', 0, 3.92, 3.04, 2.94, 0.64, 2.91, 0x110f14);
  f.box(0, 2.81, -2.12, 12.94, 7.69, 4.23, 0x716963);
  for (const d of [-1, 1]) {
    f.box(4.78 * d, 2.71, -0.11, 4.06, 7.93, 0.23, stone);
    for (let j = 0; j < 5; j++) f.box(4.63 * d, -1.09, -0.42 - j * 0.51, 3.71, 0.14, 0.09, 0x594f47);
  }
  f.box(0, 1.93, 7.22, 6.24, 4.21, 1.31, brick);
  for (let i = 0; i < 17; i++) {
    const a = (Math.PI * i) / 17,
      b = (Math.PI * (i + 1)) / 17;
    const x = 3.12 * Math.cos(a),
      z = 3.04 + 3.12 * Math.sin(a),
      u = 3.12 * Math.cos(b),
      v = 3.04 + 3.12 * Math.sin(b);
    const low = (z + v) / 2;
    f.box((x + u) / 2, 2.04, (6.62 + low) / 2, x - u + 0.003, 4.31, 6.62 - low, brick);
    f.beam(x, 1.82, z, u, 1.82, v, 4.11, 0x552f28, 0.68);
    const tint = i === 8 ? stone : i % 2 ? 0x784533 : 0xb87556;
    f.beam(x, -0.43, z, u, -0.43, v, 0.51, tint, i === 8 ? 1.01 : 0.63);
  }
  for (const d of [-1, 1]) {
    f.box(d * 4.62, 2.09, 3.89, 3.62, 4.39, 8, brick);
    for (let i = 0; i < 7; i++)
      f.box(3.11 * d, -0.45, 0.21 + i * 0.43, 0.64, 0.41, 0.42, i % 2 ? 0xb57454 : 0x713d30);
    for (let j = 0; j < 11; j++) f.box(4.67 * d, -0.13, j * 0.65 + 0.25, 2.5, 0.12, 0.075, 0x683f35);
    f.box(5.94 * d, -0.29, 3.91, 0.92, 0.86, 7.9, 0x854a34);
    f.box(5.94 * d, -0.31, 7.62, 1.21, 1.13, 0.47, stone);
    f.box(5.94 * d, -0.31, 0.3, 1.21, 1.13, 0.74, stone);
  }
  f.box(0, -0.29, 7.86, 13.71, 1.08, 0.38, stone);
  f.box(0, -0.33, 7.06, 3.42, 0.53, 0.65, 0x766e60);
  f.box(0, -0.61, 7.06, 3.11, 0.09, 0.45, 0xbeb69b);
}

function footpath(f) {
  f.box(0, -17.6, -2.49, 5.32, 35.16, 4.73, 0x8b7963);
  for (const d of [-1, 1]) {
    for (let j = 0; j < 5; j++) f.box(2.68 * d, -18.21, -0.38 - j * 0.52, 0.08, 33.87, 0.09, 0x71634e);
    for (let j = 0; j < 8; j++) f.box(2.7 * d, -3.13 - j * 4.48, -1.54, 0.13, 0.24, 3.04, 0xa69981);
  }
  // Stone steps down from the former railway to the vineyard path.
  for (let i = 0; i < 14; i++) {
    const h = 3.72 - i * 0.24;
    f.box(0, -35.43 - i * 0.46, h / 2 - 3.91, 4.21, 0.46, h, i % 2 ? 0xb7a996 : stone);
  }
  for (const d of [-1, 1]) {
    f.beam(d * 1.86, -35.04, 1.03, d * 1.86, -41.38, -2.26, 0.15, timber);
    for (let i = 0; i <= 3; i++)
      f.box(d * 1.86, -35.04 - i * 2.11, 0.37 - i * 1.09, 0.14, 0.14, 1.38, timber);
  }
  f.box(0, -17.82, -0.11, 5.39, 34.89, 0.22, 0xd2c8ad);
  f.box(0, -17.83, 0.038, 1.47, 34.88, 0.07, 0xa29881);
  for (let i = 0; i < 32; i++) f.box(0, -1 - i * 1.08, 0.08, 1.96, 0.24, 0.13, timber);
  for (const d of [-1, 1]) {
    f.box(d * 0.57, -15.83, 0.182, 0.093, 38.88, 0.12, rust);
    for (const z of [0.53, 1.08]) f.box(d * 2.41, -17.97, z, 0.11, 34.57, 0.11, timber);
    for (let i = 0; i < 12; i++) f.box(d * 2.41, -0.82 - i * 3.12, 0.55, 0.15, 0.15, 1.22, timber);
    f.box(d * 1.81, 1.97, 1.48, 0.33, 0.38, 2.97, 0x38342d);
    for (let j = -2; j <= 2; j++) f.box(d * 1.81 + j * 0.18, 2.16, 1.46, 0.07, 0.07, 2.94, 0x373a37);
  }
}

function pergola(f) {
  const leaves = [0x446b30, 0x80a22c, 0x6d9133];
  for (const d of [-1, 1]) {
    for (let i = 0; i <= 4; i++) f.box(i * 5 - 10, d * 1.81, 0.43, 0.19, 0.19, 3.99, timber);
    f.box(0, d * 1.81, 2.39, 20.49, 0.23, 0.2, timber);
  }
  for (let j = 0; j < 8; j++) {
    const x = j * 2.51 - 8.78;
    f.solid('vine', x, 0, 2.67, 2.87, 4.71, 0.67, leaves[j % 3]);
    for (const d of [-1, 1]) {
      f.solid('bunch', x + d * 0.53, -2, 1.94, 0.32, 0.32, 0.48, j % 4 ? 0x692e7f : 0xbccb39);
    }
  }
}

export function ohikage(p, s, side) {
  const ledge = p.at(s, side * 18.4, 1.81, 0.15);
  const f = ledge.offset(0, 0, 0, -Math.PI / 2);
  f.solid('rocky', -3.56, 14.1, -2.73, 13.3, 14.5, 18.42, 0xffffff);
  f.solid('rocky', 3.47, 11.16, -2.73, 7.1, 9.68, 10.3, 0xffffff);
  for (const [x, y, h] of [
    [-10, -14, 15],
    [-12, -18, 20],
    [-11, -9, 19],
    [-9, -4, 14],
    [-8, 2, 16],
    [5.2, 9, 18],
    [8.6, 5.6, 14],
    [6, 15, 20],
  ])
    f.solid('sugi', x, y, -4.92, h * 0.41, h * 0.41, h, 0xffffff);
  portal(f);
  footpath(f);
  pergola(p.at(s + 22, side * 13, 0.18));
}
