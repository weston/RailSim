// On the old Tokaido at Yui, two sakura shrimp face one another over
// the road into town. Make the curved shell, tail and antennae visible
// from either end of the street without relying on lettering.
import { lit } from './wayside-light.js';
import { pickup } from './wayside-traffic.js';
import { house } from './wayside-town.js';
import { fishingBoat } from './wayside-coast.js';

const white = 0xfff4e2,
  navy = 0x143456,
  blue = 0x216499,
  asphalt = 0x585d66,
  road = -17.6;
const shell = lit(0xff8d80, 0.87, 0xff776e);
const band = lit(0xf1463b, 0.63, 0xf84428);
const whisker = lit(0xffaa8d, 1.03, 0xffac71);

function shrimp(f, d) {
  // The abdomen curls down from the head, tapering to a splayed fan.
  const curve = [
    [2.36, 11.38, 1.02],
    [2.64, 10.35, 1.13],
    [3.14, 9.45, 0.99],
    [3.91, 8.69, 0.83],
    [4.76, 8.15, 0.73],
    [5.61, 7.83, 0.61],
    [6.32, 7.79, 0.51],
  ];
  for (const [i, [y, z, r]] of curve.entries()) {
    f.oval(0, d * y, z, r * 0.84, r * 0.97, r, i % 2 ? 0xff6e5d : shell);
    if (i < 2) continue;
    f.beam(0, d * (y - r * 0.44), z - 0.42, 0, d * (y + 0.25), z + r * 0.85, 1.67 * r, band, 0.11);
  }
  for (const [y, z] of [[7.94, 7.8], [7.84, 8.42], [7.4, 8.86]])
    f.beam(0, 6.29 * d, 7.8, 0, y * d, z, 0.46, band, 0.38);
  f.beam(0, 2.32 * d, 11.61, 0, 1.21 * d, 13.08, 0.33, shell, 0.29);
  for (const a of [-1, 1]) {
    f.oval(0.78 * a, 1.99 * d, 11.54, 0.28, 0.33, 0.36, 0x2b172b);
    f.oval(1.01 * a, 1.91 * d, 11.67, 0.083, 0.1, 0.1, white);
    let y = 1.65;
    let z = 11.58;
    for (let i = 1; i <= 9; i++) {
      const t = i / 9;
      const next = 1.65 + 5.3 * t * t;
      const up = 11.58 + (10.6 + 0.89 * a) * t - 10.83 * t * t;
      f.beam(0.23 * a, y * d, z, 0.23 * a, next * d, up, 0.096, whisker);
      y = next;
      z = up;
    }
    for (let j = 0; j < 3; j++) {
      const y = 1.07 + j * 0.52;
      const z = 9.86 - j * 0.6;
      f.beam(a * 0.42, d * (y + 1.37), z + 0.23, a * 0.73, y * d, z, 0.15, band);
      f.beam(a * 0.73, y * d, z, a * 0.71, d * (y - 0.28), z - 0.79, 0.11, shell);
    }
  }
}

export function sakuraArch(p, s) {
  const f = p.at(s, road, -0.94);
  const paint = lit(blue, 0.35, 0x71baff);
  for (const side of [-1, 1]) {
    f.drum(0, side * 7.37, 2.82, 0.26, 7.06, paint);
    f.drum(0, side * 7.37, 0.39, 0.39, 1.38, navy);
    f.beam(0, side * 7.37, 6.31, 0, side * 6.89, 6.87, 0.47, paint);
    f.beam(0, side * 5.99, 6.83, 0, side * 3.76, 7.71, 0.28, paint);
    f.beam(0, side * 3.76, 7.71, 0, 0, 7.86, 0.28, paint);
    shrimp(f, side);
  }
  f.box(0, 0, 6.87, 0.51, 13.85, 0.48, paint);
  // A red and white knot under the two shrimp.
  for (const d of [-1, 1]) {
    f.beam(0, 0, 7.71, 0, d * 1.96, 9.16, 0.59, d > 0 ? band : white, 0.54);
    f.beam(0, 0, 7.74, 0, d * 2.03, 8.38, 0.58, d > 0 ? white : band, 0.32);
  }
  f.oval(0, 0, 7.85, 0.48, 0.59, 0.52, shell);
}

// Pink and blue roller shutters and stacks of white fish boxes.
function depot(f) {
  f.box(0, 0, 2.74, 13.7, 10.91, 6.82, 0xede5ce);
  f.box(0, 0, 6.3, 14.21, 12.68, 0.45, navy);
  for (const x of [-3.21, 3.21]) {
    f.box(x, 5.54, 1.02, 5.36, 0.31, 2.63, 0x7fc1d9);
    f.box(x, 5.54, 3.61, 5.36, 0.31, 2.55, 0xf3a1ad);
    f.box(x, 5.59, 5.25, 5.78, 0.61, 0.52, 0x485566);
    f.box(x, 5.95, 5.34, 2.65, 0.18, 0.26, lit(white, 1.46, 0xffeebe));
    for (let j = 0; j < (x > 0 ? 3 : 2); j++) {
      f.box(x, 6.73, 0.23 + j * 0.48, 1.74, 1.22, 0.41, white);
      f.box(x, 6.73, 0.44 + j * 0.48, 1.86, 1.29, 0.09, 0xabc9cc);
    }
  }
}

function stall(f) {
  f.box(0, 0, 2.29, 13.17, 9.86, 5.61, 0xe8e3d2);
  f.box(0, 0, 5.24, 13.82, 11.46, 0.48, 0x394661);
  f.box(0, 4.97, 1.84, 11.42, 0.35, 3.77, navy);
  for (let j = -2; j <= 2; j++) {
    const x = j * 2.49;
    f.beam(x, 4.76, 4.52, x, 7.43, 3.76, 2.49, j % 2 ? white : 0xe44437, 0.28);
    f.box(x, 7.3, 3.35, 2.41, 0.19, 0.79, 0x284e7c);
    f.box(x, 6.38, 0.49, 2.24, 1.53, 1.13, white);
    f.box(x, 6.38, 1.09, 2.12, 1.47, 0.14, 0xf68f82);
    if (!(j % 2)) f.oval(x, 7.44, 3.12, 0.25, 0.27, 0.42, lit(0xff8d64, 1.8, 0xff7951));
  }
}

// Turn inland between the last houses at both ends of the strip.
function turn(p, origin, sign) {
  const bend = (a) => p.at(origin + sign * 9 * Math.sin(a), road - 9 * (1 - Math.cos(a)), -1.37);
  let f = bend(0);
  for (let j = 1; j <= 5; j++) {
    const next = bend((Math.PI * j) / 10);
    f.join(next, 12.8, asphalt, 1.03);
    // Close the small wedge at the outside of each turn below the paving.
    next.drum(0, 0, 0.19, 6.39, 0.58, asphalt);
    f = next;
  }
  f.join(p.at(origin + sign * 9, -77, -1.37), 12.8, asphalt, 1.03);
}

export function yui(p, block, sections) {
  const random = p.fork();
  for (let s = 0; s < 160; s += 16) {
    if (!s && sections[block - 1] !== 'yui') {
      turn(p, s + 16, -1);
      continue;
    }
    if (s === 144 && sections[block + 1] !== 'yui') {
      turn(p, s, 1);
      continue;
    }
    const a = p.at(s, road, -1.37);
    const b = p.at(s + 16, road, -1.37);
    a.join(b, 12.8, asphalt, 1.03);
    for (const side of [-1, 1])
      a.offset(0, 6.86 * side, 0.14).join(b.offset(0, 6.86 * side, 0.14), 1.4, 0xa6adb3, 1.1);
    a.offset(4, 0, 0.59).join(b.offset(-4, 0, 0.59), 0.17, white, 0.09);
    const f = p.at(s + 8, -32.76, -0.91);
    const fromArch = s + 8 + p.start - p.sight('sakuraArch');
    if (fromArch >= -32 && fromArch < -16) {
      depot(f);
      pickup(p.at(s + 8, road - 4.7, -0.839, Math.PI), 'fish');
    } else if (fromArch >= -16 && fromArch < 16) stall(f);
    else if (Math.abs(fromArch) > 70 && random() < 0.23) f.tree(0, 0, 0, 8, 1);
    else house(f, random);
    p.at(s + 6, -46, -1.14).tree(0, 0, 0, 9 + 4 * random(), 2);
  }
}

// The boats in Yui tie up bow first. Cluster the yellow floats at
// the bows. The masts, hulls and mooring lines share the surveyed sea.
export function shrimpFleet(p, s, side) {
  const dock = p.water(s, side * 24);
  dock.box(0, 0, 0.43, 55.6, 4.7, 2.17, 0x75716a);
  dock.box(0, -side * 8.87, 1.28, 3.2, 17.1, 0.52, 0xa39f96);
  for (let j = -2; j <= 2; j++) {
    const x = j * 10;
    const boat = dock.offset(x, side * 12.1, 0, -1.39 * side);
    fishingBoat(boat, 0xe5e6dd);
    boat.box(1.69, 0, 4.62, 4.67, 3.61, 0.17, white);
    boat.drum(-0.27, 0, 10.12, 0.096, 2.63, navy);
    boat.box(-1.29, 0, 10.51, 2.02, 0.12, 1.33, j % 2 ? 0x1482af : 0xe43d23);
    boat.box(-1.19, 0, 10.51, 1.61, 0.15, 0.29, white);
    dock.drum(x + 2.3, side, 1.64, 0.27, 0.59, navy);
    dock.offset(x + 2.3, side, 1.77).join(boat.offset(6.55, 0, 2.09), 0.09, white);
    for (const d of [-1, 1])
      for (let k = 0; k < 3; k++)
        boat.oval(3.76 + k, 2.15 * d, 1.3, 0.51, 0.51, 0.62, 0xffca36);
  }
}
