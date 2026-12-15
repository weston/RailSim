// The little railway on the old Usui line runs past the brick halls at
// Maruyama. Keep it on its own incline, below the disused masonry viaduct.
import { lit } from './wayside-light.js';
import { house, houses } from './wayside-town.js';
import { grove } from './wayside-farms.js';

const brick = 0xa34d33,
  trim = 0xd4835d,
  coping = 0xcebea4,
  stone = 0x716a60,
  slate = 0x424b55,
  timber = 0x503a2d,
  glass = lit(0x374852, 0.3, 0xffda8e),
  cream = 0xffdf96,
  wine = 0x742d2a,
  red = 0xd54627;

export function maruyama(p) {
  houses(p, 1, true);
  grove(p, -1, 56, true);
  for (let i = 0; i < 5; i++) {
    const s = 16 + 32 * i;
    if (!p.near('sherpa', s, 96)) house(p.at(s, -31, -1, Math.PI), p.random);
  }
}

// Taller central gable, brick piers and tall narrow windows. The
// battery room is downhill from the machinery hall, just as at the pass.
function hall(f, bays, h) {
  const length = 4.14 * (bays * 2 + 1);
  f.box(0, 0, -3.23, length + 1.2, 12.34, 6.98, stone);
  f.box(0, 0, h / 2, length, 10.32, h, brick);
  f.box(0, 0, 0.47, length + 0.47, 10.66, 0.52, coping);
  f.solid('attic', 0, 0, h + 1.51, length, 10.32, 3.12, brick);
  for (const d of [-1, 1]) {
    f.beam(0, 5.96 * d, h - 0.3, 0, 0, h + 3.09, length + 1.02, slate, 0.35);
    f.box(0, 5.73 * d, h - 0.49, length + 1.38, 0.34, 0.37, coping);
    const end = f.offset(d * length / 2, 0, 0, d * Math.PI / 2);
    end.box(0, -0.15, h * 0.54, 4.03, 0.57, h * 1.07, trim);
    end.box(0, -0.48, h * 0.49, 2.72, 0.19, h - 2.51, glass);
    end.box(0, -0.62, h * 0.49, 0.19, 0.15, h - 2.42, timber);
    end.box(0, -0.44, h + 0.15, 3.91, 0.39, 0.33, coping);
    end.oval(0, -0.6, h + 1.34, 0.68, 0.18, 0.68, coping);
  }
  for (let j = -bays; j <= bays; j++) {
    const x = j * 4.14;
    f.box(x - 2.02, 5.18, h / 2, 0.52, 0.62, h, trim);
    f.box(x, 5.23, h * 0.49, 2.15, 0.32, h - 2.67, j ? glass : timber);
    f.box(x, 5.42, h * 0.49, 0.13, 0.11, h - 2.72, timber);
    f.box(x, 5.42, h * 0.63, 2.16, 0.14, 0.18, timber);
    f.box(x, 5.36, 1.16, 2.52, 0.43, 0.24, coping);
    for (const d of [-1, 1]) f.beam(x, 5.37, h - 1.08, x + 1.26 * d, 5.37, h - 1.42, 0.39, trim, 0.27);
  }
  // A shallow pediment above the central pair of doors.
  f.box(0, 5.58, h / 2, 4.69, 0.95, h + 0.56, brick);
  f.box(0, 6.08, 2.23, 3.36, 0.17, 4.11, timber);
  f.box(0, 6.21, h - 1.44, 2.91, 0.14, 1.51, glass);
  f.box(0, 6.19, 4.9, 4.16, 0.39, 0.49, coping);
  f.beam(0, 5.3, 4.71, 0, 7.41, 4.21, 4.41, slate, 0.31);
  f.box(0, 5.73, h + 0.58, 4.31, 1.04, 1.03, trim);
  for (const d of [-1, 1]) {
    f.box(d * 2.38, 5.73, h / 2, 0.51, 0.91, h, trim);
    f.beam(d * 3.15, 5.89, h + 0.34, 0, 5.89, h + 1.25, 1.55, slate, 0.29);
  }
  f.oval(0, 6.36, h + 0.53, 0.52, 0.16, 0.52, coping);
}

function runningGear(f, length, span) {
  f.box(0, 0, 0.85, length, 2.42, 0.46, slate);
  for (const x of [-span, span]) {
    f.axle(x, 0, 0.38, 0.38, 1.43, 0x24232a);
    for (const side of [-1, 1]) f.box(x, side * 0.96, 0.57, 1.86, 0.25, 0.46, 0x343033);
  }
}

function car(f, open) {
  runningGear(f, 10, 3.22);
  f.box(0, 0, 1.54, 9.92, 2.68, 1.03, wine);
  f.box(0, 0, 2.04, 9.94, 2.76, 0.15, cream);
  f.box(0, 0, 3.68, 10.35, 2.91, 0.23, cream);
  f.box(0, 0, 3.85, 10.21, 2.67, 0.13, wine);
  if (!open) f.box(0, 0, 2.86, 9.87, 2.64, 1.44, glass);
  for (const d of [-1, 1]) {
    f.box(0, d * 1.36, 1.37, 9.87, 0.05, 0.15, cream);
    for (let j = -3; j <= 3; j++) f.box(j * 1.6, d * 1.32, 2.82, 0.17, 0.16, 1.58, wine);
    f.box(d * 4.22, d * 1.36, 1.49, 1.11, 0.13, 1.17, red);
    f.box(d * 4.22, d * 1.36, 3.02, 1.11, 0.13, 1.23, red);
    f.box(d * 4.22, d * 1.37, 2.94, 0.69, 0.15, 0.84, glass);
  }
  if (open) {
    f.box(4.78, 0, 2.34, 0.39, 1.17, 2.56, red);
    for (let j = -3; j <= 3; j++) f.box(j * 1.04, 0, 2.08, 0.18, 2.11, 0.58, 0xf7d5a0);
  }
}

function train(f) {
  car(f.offset(9.18, 0, 0), true);
  car(f.offset(-1.31, 0, 0), false);
  const cab = f.offset(-11.04, 0, 0);
  runningGear(cab, 8.2, 2.53);
  cab.box(0, 0, 1.1, 8.33, 2.71, 0.41, red);
  cab.box(0, 0, 1.94, 7.31, 2.22, 1.43, wine);
  cab.box(-1.85, 0, 3.11, 2.53, 2.54, 1.37, glass);
  cab.box(-1.85, 0, 3.89, 2.85, 2.89, 0.3, red);
  for (const d of [-1, 1]) {
    cab.box(-1.85, 1.27 * d, 2.16, 2.54, 0.21, 1.53, wine);
    cab.box(0, 1.24 * d, 1.59, 8.18, 0.11, 0.09, cream);
    for (const x of [-2.99, -0.72]) cab.box(x, 1.27 * d, 3.29, 0.19, 0.19, 1.21, wine);
    cab.box(-4.14, d * 0.78, 1.12, 0.19, 0.36, 0.28, lit(0xfff1b9, 1.4));
  }
  f.box(-0.5, 0, 0.72, 19.2, 0.73, 0.19, slate);
}

// A little stop and a flower bed under the old substation.
function halt(f, rise) {
  const top = (x) => x * rise + 0.87;
  f.beam(-73, -4.5, top(-73) - 1.98, -32, -4.5, top(-32) - 1.98, 5.77, stone, 3.52);
  f.beam(-73, -4.5, top(-73) - 0.15, -32, -4.5, top(-32) - 0.15, 5.89, coping, 0.31);
  f.beam(-73, -2.06, top(-73), -32, -2.06, top(-32), 0.21, cream, 0.03);
  for (let x = -65; x <= -47; x += 6) {
    f.box(x, -5.84, top(x) + 1.75, 0.25, 0.25, 3.68, timber);
    f.box(x, -4.69, top(x) + 3.21, 0.39, 4.41, 0.28, timber);
    f.box(x, -4.26, top(x) + 2.97, 0.44, 1.02, 0.24, lit(0xffe8a3, 1.7));
  }
  f.beam(-67, -4.48, top(-67) + 3.52, -45, -4.48, top(-45) + 3.52, 5.19, slate, 0.36);
  f.beam(-43, -6.57, -2.19, 43, -6.57, -2.03, 4.05, stone, 3.28);
  f.box(0, -5.76, -0.34, 86, 2.35, 0.41, coping);
  const plants = [0xfae5ef, 0xff7ca3, 0xc7356f];
  for (let j = 0; j < 27; j++) {
    const x = j * 2.26 - 23;
    f.oval(x, -5.19, 0.01, 1.63, 0.86, 0.66, j % 3 ? 0x648340 : 0x839d3b);
    for (let i = 0; i < 4; i++)
      f.oval(x + i * 0.52 - 0.73, -4.86 - (j % 2) * 0.31, 0.57 + (i % 3) * 0.11, 0.29, 0.23, 0.19,
        plants[(i + j) % plants.length]);
  }
}

// A single straight track with a real grade. Translate in the original
// track frame, then pitch the cars so the wheel rims touch the rail heads.
export function sherpa(p, s) {
  const f = p.at(s, -15.6, 2.73, -0.028);
  const rise = 0.037;
  for (const d of [-1, 1]) {
    const y = 0.61 * d;
    f.beam(-74, y, -74 * rise - 0.06, 74, y, 74 * rise - 0.06, 0.11, slate, 0.12);
    f.beam(-74, d * 1.96, -74 * rise - 0.64, 74, d * 1.96, 74 * rise - 0.64, 0.38, 0x457461, 0.88);
  }
  for (let i = -73; i <= 73; i++) {
    f.box(i, 0, i * rise - 0.21, 0.29, 2.42, 0.19, timber);
    if (i % 9 === 0) f.box(i, 1.88, i * rise + 0.29, 0.11, 0.11, 1.01, slate);
  }
  f.beam(-74, 0, -74 * rise - 0.46, 74, 0, 74 * rise - 0.46, 3.91, 0x81ad89, 0.32);
  f.beam(-73, 1.88, -73 * rise + 0.79, 73, 1.88, 73 * rise + 0.79, 0.09, cream);
  for (const x of [-72, -48, -24, 0, 24, 48, 72]) {
    f.box(x, 0, x * rise - 5.27, 2.21, 3.69, 8.8, stone);
    f.box(x, 0, x * rise - 0.91, 2.93, 4.28, 0.59, coping);
    if (Math.abs(x) === 72) {
      f.box(x, 0, x * rise - 3.56, 5.36, 5.37, 6.55, stone);
      for (const d of [-1, 1]) {
        f.box(x, d * 0.88, x * rise + 0.49, 0.37, 0.35, 1.22, timber);
        f.box(x, d * 0.84, x * rise + 1.1, 0.31, 0.39, 0.29, cream);
      }
      f.box(x, 0, x * rise + 0.77, 0.47, 2.39, 0.36, red);
    }
  }
  halt(f, rise);
  hall(f.offset(-23, -14, -0.74), 4, 7.82);
  hall(f.offset(21, -14, 0.19), 5, 9.43);
  p.moving(f, train, (node, time) => {
    const x = 53 * Math.sin(0.109 * time - 0.08);
    node.position.set(f.x + x * f.c, f.y + x * f.s, f.z + x * rise);
    node.rotation.set(0, -Math.atan(rise), f.angle, 'ZYX');
  });
}
