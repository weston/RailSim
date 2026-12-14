// The locomotive on Omiya's Railway Garden Promenade is an exhibit.
// Its brick shelter, boiler and four coupled axles use the same instance
// buffers as the adjacent workshops. It never enters the simulation.
import { depot, block } from './wayside-rail.js';

const paint = 0x161c21,
  black = 0x0f1316,
  rim = 0xaeb5ba,
  brass = 0xc5a068;
const brick = 0xb34e37,
  stone = 0x817c70,
  verdigris = 0x64817e;

function drivers(f, x, r) {
  const z = 0.67 + r;
  f.axle(x, 0, z, 0.14, 2.37, paint);
  for (const d of [-1, 1]) {
    f.axle(x, d * 0.81, z, r, 0.17, rim);
    f.axle(x, d * 0.82, z, r - 0.062, 0.2, black);
    f.axle(x, d * 0.99, z, 0.17, 0.21, stone);
  }
}
export function d51(p, s, side) {
  const f = p.at(s, side * 15.74, -0.96, 0.14);
  f.box(0, 0, 0.21, 18.8, 6.73, 0.52, stone);
  for (const d of [-1, 1]) f.box(0, 0.79 * d, 0.54, 18.17, 0.12, 0.26, rim);
  // Locomotive facing Tokyo, number plate and handwheel on the smokebox.
  f.box(0, 0, 2.02, 13.79, 2.97, 0.6, paint);
  const boiler = f.offset(-1, 0, 3.59, Math.PI / 2);
  boiler.axle(0, 0, 0, 1.13, 10.7, paint);
  for (const y of [-3.3, -1.2, 1.1, 3.4, 5.35]) boiler.axle(0, y, 0, 1.17, 0.105, black);
  boiler.axle(0, 5.44, 0, 1.02, 0.14, 0x303332);
  boiler.axle(0, 5.55, 0, 0.187, 0.13, brass);
  boiler.axle(0, 5.62, 0, 0.123, 0.04, paint);
  boiler.axle(0, 5.45, 1.14, 0.28, 0.43, rim);
  f.box(-6.56, 0, 4.17, 0.1, 0.94, 0.32, brass);
  f.drum(-5.42, 0, 4.89, 0.39, 0.93, black);
  f.drum(-5.42, 0, 5.33, 0.43, 0.11, brass);
  f.oval(-0.16, 0, 4.64, 1.38, 0.63, 0.53, paint);
  f.box(5.03, 0, 3.57, 3.12, 3.21, 2.81, black);
  f.box(5.15, 0, 4.41, 2.53, 3.24, 0.83, 0x749296);
  f.box(5.01, 0, 5.11, 3.69, 3.57, 0.23, paint);
  for (const x of [-3.31, -1.65, 0.01, 1.67]) drivers(f, x, 0.78);
  for (const x of [-5.74, 4.89]) drivers(f, x, 0.47);
  for (const d of [-1, 1]) {
    f.box(-4.72, d * 1.46, 3.28, 3.41, 0.12, 2.28, black);
    f.box(-0.4, d * 1.54, 2.16, 12.82, 0.11, 0.12, rim);
    f.box(-0.84, d * 1.11, 1.19, 5.49, 0.13, 0.16, rim);
    f.box(-4.86, d * 1.18, 1.58, 1.65, 0.63, 0.8, paint);
    f.beam(-5.09, d * 1.24, 1.6, -1.65, d * 1.24, 1.19, 0.16, rim);
    f.box(5.07, d * 1.64, 4.37, 0.16, 0.14, 1.04, black);
  }
  f.box(-7.08, 0, 1.78, 0.71, 0.53, 0.45, stone);
  f.box(-6.92, 0, 2.07, 0.29, 3.04, 0.13, rim);
  f.box(0, 3.41, 0.39, 18.46, 0.21, 0.51, brick);
  for (let x = -9; x <= 9; x += 2.25) f.drum(x, 3.42, 0.8, 0.052, 0.78, paint);
  f.box(0, 3.42, 1.2, 18.11, 0.07, 0.07, paint);
  for (const x of [-13, 13]) {
    f.box(x, 0, 0.23, 4.86, 6, 0.56, stone);
    f.oval(x, 0, 0.74, 2.34, 2.91, 0.63, 0x49672d);
    f.tree(x, -1.4, 0.4, 5.9, 0);
  }
  // The shelter curls up behind the display, leaving the cab side open.
  f.box(0, -3.42, 1.89, 18.93, 0.39, 3.91, brick);
  const roof = (a) => [-0.09 - 3.35 * Math.cos(a), 3.83 + 3.36 * Math.sin(a)];
  for (let i = 0; i < 12; i++) {
    const [y, z] = roof(i * 0.18 - 0.008),
      [yy, zz] = roof((i + 1) * 0.18 + 0.008);
    f.beam(0, y, z, 0, yy, zz, 18.93, brick, 0.38);
    for (const x of [-9.52, 9.52]) f.beam(x, y, z, x, yy, zz, 0.29, 0x813931, 0.51);
  }
}

export function works(p, id, sections) {
  depot(p, id, sections);
  for (let i = 0; i < 4; i++) {
    const x = i * 40 + 20;
    // Lay out the inspection roads with clear access to the three shed
    // doors. Wheelsets stand on short parallel racks in the service yard.
    if (!p.near('trainshed', x, 58) && !p.near('d51', x, 33) && !p.near('footbridge', x, 37)) {
      const f = p.at(x, -15, -0.98);
      for (const y of [-0.8, 0.8]) f.box(0, y, 0.31, 21.2, 0.21, 0.72, 0xd8892f);
      for (let j = -4; j <= 4; j++) drivers(f, j * 2.19, 0.58);
      f.box(0, -14.72, 3.38, 29, 13, 6.84, verdigris);
      for (let j = -3; j <= 3; j++) f.box(j * 4, -8.13, 4.79, 3.36, 0.16, 1.48, 0xb1c7cd);
      f.box(0, -14.72, 6.91, 30, 15.7, 0.36, 0x69736c);
    }
    const b = p.at(x, -75, -1.21);
    block(b, 36, 28, i % 2 ? 4 : 3, 0x9b5142);
  }
}
