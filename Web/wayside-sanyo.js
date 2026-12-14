import { lit } from './wayside-light.js';
import { castle } from './wayside-plaza.js';
import { gate } from './wayside-historic.js';
import { siding } from './wayside-rail.js';
import { crag } from './wayside-land.js';
import { ship } from './wayside-port.js';
import { grove } from './wayside-farms.js';

const red = 0xe34820,
  roof = 0x403738,
  grey = 0x827b72,
  plaster = 0xf9f3df,
  teal = 0x287b82;
const slate = 0x363e4a,
  rust = 0xba4732,
  chrome = 0xb7c3c5;

export function platform(p, side, color) {
  for (let j = 0; j < 10; j++) {
    const f = p.at(j * 16 + 8, side * 12.38, -0.91);
    f.box(0, 0, 1.05, 16.21, 7, 2.19, grey);
    f.box(0, 0, 2.06, 16.3, 7.24, 0.28, plaster);
    f.box(0, -side * 2.81, 2.221, 16.41, 0.46, 0.041, 0xfcbf2c);
    f.box(0, 0, 4.71, 0.43, 0.42, 5.11, chrome);
    for (const d of [-1, 1]) {
      f.beam(0, 0, 6.88, 0, d * 3.83, 7.61, 16.32, chrome, 0.28);
      f.beam(0, 0, 5.41, 0, d * 3.42, 7.29, 0.37, slate);
      f.box(0, d * 3.67, 7.54, 16.32, 0.34, 0.47, color);
    }
    if (j % 2) {
      f.box(0, 0, 5.91, 4.2, 0.16, 1.42, plaster);
      f.box(0, 0, 5.58, 4.17, 0.19, 0.36, color);
    } else {
      for (const d of [-1, 1]) {
        f.box(d * 3.41, 0, 2.84, 4.82, 0.91, 0.25, color);
        f.box(d * 3.41, 0.37 * side, 3.22, 4.82, 0.17, 0.79, color);
        f.box(d * 3.41, 0, 2.53, 3.93, 0.27, 0.69, slate);
      }
    }
  }
}
export function fukuyama(p) {
  platform(p, 1, 0x296fa4);
  for (let j = 0; j < 8; j++) {
    const f = p.at(j * 20 + 10, -17, -0.96);
    f.box(0, 0, 1.63, 20.53, 4.41, 3.4, grey);
    f.box(0, 0, 3.83, 20.42, 2, 1.46, plaster);
    f.box(0, 0, 4.71, 20.46, 2.63, 0.42, slate);
    for (let k = -2; k <= 2; k++) f.box(k * 4, 0, 3.98, 0.44, 2.18, 0.47, slate);
    if (j % 3 === 1) f.tree(0, -5, 0, 8, 1);
  }
  grove(p, -1, 85);
}
export function fukuyamaKeep(p, s, side) {
  const f = p.at(s, side * 43, -1, (side < 0 ? Math.PI : 0) + 0.12);
  castle(f, false, 4);
  // The dark reverse of the keep is covered by iron plates.
  for (let k = 0; k < 4; k++) {
    const b = 10 - k * 1.41;
    f.box(0, 0.8 * b + 0.27, 10.33 + 5.36 * k, 2 * b, 0.41, 4.06, 0x313137);
    for (let i = -2; i <= 2; i++)
      f.box(i * 0.37 * b, 0.8 * b + 0.51, 11.21 + k * 5.36, 0.75, 0.18, 1.04, plaster);
  }
  for (let i = -3; i <= 3; i++) f.tree(37, -i * 3, 0, 7 + i * 0.69, 1, 1);
}

export function dryDock(p, s, side) {
  // An unfinished hull in an Onomichi building berth. The red gantry
  // straddles open ribs and the blue slipway reaches the channel.
  const f = p.water(s, side * 43, 0.09);
  f.box(0, 0, 1.18, 103, 43, 3, grey);
  f.box(0, 3 * side, 2.69, 100, 20, 0.21, teal);
  f.box(-4, 0, 6.18, 67, 13.31, 6.98, slate);
  f.box(-4, 0, 4.21, 69, 13.59, 2.07, rust);
  for (let i = 0; i < 14; i++) {
    const x = -32 + 4.87 * i;
    for (const d of [-1, 1]) {
      f.beam(x, d * 5, 6.9, x, d * 6.21, 12.61, 0.47, rust, 0.64);
      f.box(x, d * 6.4, 10.17, 4.96, 0.51, 2.36, slate);
    }
  }
  for (const x of [-25, 13]) {
    const g = f.offset(x, 0, 0);
    g.box(0, 0, 23, 3.5, 41, 3.12, rust);
    for (const d of [-1, 1]) {
      g.beam(0, 16 * d, 23, -5, d * 19, 3, 1.41, rust, 1.84);
      g.beam(0, 16 * d, 23, 5, d * 19, 3, 1.41, rust, 1.84);
      g.box(0, d * 19, 3.43, 12, 2.38, 2.24, slate);
      g.box(d * 0.84, 3, 18, 0.13, 0.19, 8, slate);
    }
    g.box(0, 3, 21.57, 4.28, 5.59, 2.83, plaster);
    g.box(0, 3, 14.33, 2.17, 4.33, 1.12, 0xfab23d);
  }
  crag(f.offset(5, 165 * side, -1), 102, 53, 43);
  ship(f.offset(16, 62 * side, 0, 0.46), false);
}

export function greatGate(p, s, side) {
  // The floating O-torii has four auxiliary pillars either side of the
  // two main trunks. Its separate island is visible through the arch.
  const f = p.water(s, side * 39, 1.23),
    scale = 2.63;
  const lacquer = lit(red, 0.39, 0xff5614);
  gate(f, scale, lacquer);
  for (const d of [-1, 1]) {
    f.box(d * 3 * scale, 0, 11.45, 1.82, 15.47, 1.26, lacquer);
    f.box(d * 3 * scale, 0, 14.49, 1.94, 15.39, 0.92, lacquer);
    for (const k of [-1, 1]) {
      f.drum(d * 3 * scale, k * 5.91, 7.34, 0.96, 15.26, lacquer);
      f.drum(d * 3 * scale, k * 5.91, 15.21, 1.21, 0.46, slate);
    }
  }
  f.box(0, 0, 20.18, 2.68, 2.09, 4.27, lit(0xe4ae33, 0.51, 0xffb23c));
  f.box(0, 0, 20.18, 2.06, 2.17, 3.64, roof);
  crag(p.water(s, side * 184, 0.37), 88, 61, 59);
}
export function seaShrine(p, s, side) {
  const f = p.water(s, side * 63, side < 0 ? Math.PI : 0);
  const posts = lit(red, 0.28, 0xff491b);
  for (let i = -4; i <= 4; i++) {
    const g = f.offset(i * 9, 0, 0);
    for (const d of [-1, 1]) {
      for (const k of [-1, 1]) {
        g.drum(k * 2.29, d * 3.42, 1.73, 0.26, 3.91, grey);
        g.box(k * 2.29, d * 3.42, 6.58, 0.38, 0.41, 6.21, posts);
      }
      g.box(0, d * 3.42, 4.73, 9.16, 0.24, 0.31, posts);
      g.box(0, d * 3.42, 8.23, 9.09, 0.43, 0.83, posts);
      g.box(0, d * 3.42, 7.43, 0.63, 0.73, 0.91, lit(plaster, 1.14, 0xffcd84));
      g.beam(0, 0, 11.91, 0, d * 5.72, 8.86, 9.24, roof, 0.53);
    }
    g.box(0, 0, 3.44, 9.18, 8.12, 0.67, posts);
    g.box(0, 0, 3.78, 9.19, 8.32, 0.21, plaster);
  }
  const g = f.offset(0, 9, 0);
  g.box(0, 0, 7.55, 24, 15, 12.59, lit(red, 0.1, 0xff491b));
  for (const d of [-1, 1]) g.beam(0, 0, 20, 0, d * 10, 13.18, 29, roof, 0.76);
  g.box(0, 0, 20.36, 31, 1.28, 1.38, roof);
}
export function nunobiki(p) {
  const side = 1;
  platform(p, side, teal);
  grove(p, -side, 112);
  for (let j = 0; j < 16; j++) {
    const g = p.at(j * 10 + 5, -side * 10, -1);
    g.box(0, 0, 0.12, 10.42, 3.4, 0.31, 0xa09083);
    const distance = Math.abs(p.start + j * 10 + 5 - p.sight('falls'));
    if (distance < 187) {
      // Leave a gap between the cherry trees at the viewing terrace.
      g.box(0, -side * 3.08, 0.18, 10.31, 4.25, 0.39, 0xbab3a7);
      for (const k of [-1, 1]) {
        g.box(3.27 * k, -side * 5, 0.95, 0.16, 0.16, 1.33, roof);
        g.box(0, -side * 5, 0.94 + 0.31 * k, 10.43, 0.12, 0.14, roof);
      }
      if (j % 2) g.oval(0, 0, 0.37, 3.27, 1.29, 0.41, 0x455f2c);
    } else if (j % 3 === 1) {
      g.box(0, 0, 0.49, 4.9, 2.18, 0.64, grey);
      g.oval(0, 0, 0.91, 2.91, 1.33, 0.64, 0x57682c);
      g.tree(0, 0, 0.87, 4.42 + p.random() * 2, 1, 1);
    } else {
      g.tree(0, -side * 4, 0, 5 + p.random() * 6, 1);
      for (let k = -1; k <= 1; k++) g.oval(3 * k, -side * 2, 0.34, 2, 1.23, 0.49 + p.random(), 0x455e32);
    }
  }
}
export function falls(p, s, side) {
  // Nunobiki ravine framed by the two Shin-Kobe portals. The water
  // tumbles from ledge to ledge into a pool behind the trees.
  const f = p.at(s, side * 49, -1, (side < 0 ? Math.PI : 0) + 0.98);
  crag(f.offset(3, 37, 0), 39, 33, 52);
  for (let j = -4; j <= 4; j++) {
    const x = j * 7;
    const h = j === 0 ? 23 : 17 + p.random() * 18;
    f.solid('granite', x, 7, h * 0.36, 6, 6, h * 0.64, 0x67645d);
    f.tree(x, 3, h * 0.88, 7 + p.random() * 6, 1);
    if (Math.abs(j) > 1) f.tree(x, -2, 0, 10 + p.random() * 7, 1);
  }
  f.oval(0, -9, 0, 20.51, 9.38, 0.67, teal);
  for (let j = 0; j < 38; j++) {
    const x = (j % 2 ? -1 : 1) * (6 + p.random() * 15);
    const y = 1 - p.random() * 13;
    const h = 1.43 + p.random() * Math.max(1, 13 + y);
    const g = f.offset(x, y, 0, p.random() * 2);
    g.solid('granite', 0, 0, h * 0.27, 2.31 + p.random() * 2, 2.52, h, j % 3 === 0 ? 0x585746 : 0x554f48);
    if (j % 3 === 1) g.tree(0, 0, h * 0.52, 4 + p.random() * 6, 1);
  }
  const ledges = [
    [3, 2, 21],
    [0, -2, 13],
    [1, -5, 10],
    [-4, -9, 1],
  ];
  for (let j = 0; j < 3; j++) {
    const [x, y, z] = ledges[j],
      [a, b, c] = ledges[j + 1];
    f.solid('granite', x, y + 3.84, z * 0.42, 6.43, 4.61, z * 0.56, 0x4e5248);
    if (j < 2) {
      f.solid('granite', a, b + 2.17, c - 2.12, 7.64, 5.14, 2.33, 0x475142);
      f.solid('granite', a - 5, b + 0.67, c - 2.18, 3, 4, 3, 0x424137);
      f.solid('granite', a + 4, b + 1.71, c - 1.74, 3.24, 3.96, 3.8, 0x4b4742);
    }
    for (let i = -5; i <= 5; i++) {
      const off = i * 0.44;
      const lip = y - 0.29 - p.random(),
        foot = b - 1 - p.random() * 1.07;
      const lower = a + off * 1.52 + p.random() * 0.52;
      const scale = 0.49 + p.random() * 0.63;
      const foam = [0x97bbbc, 0xe1efef, 0xabcaca, 0xb5dddd][(i + 5) % 4];
      f.beam(
        x + off,
        lip - 0.76,
        z + 0.83,
        (lower + x + off) * 0.5,
        (lip + foot) * 0.5 - 1.15,
        (z + c) * 0.5,
        scale,
        foam,
        0.51,
      );
      f.beam(
        (lower + x + off) * 0.5,
        (lip + foot) * 0.5 - 1.15,
        (z + c) * 0.5,
        lower,
        foot,
        c,
        scale * 1.28,
        foam,
        0.73,
      );
      f.oval(lower, foot, c, 0.4 + p.random() * 0.84, 0.79, 0.12 + p.random() * 0.41, 0xb2d6d1);
    }
    p.plume(f.offset(a, b - 1.64, c), 4.5, 3.9, 1.12);
    if (j < 2) {
      f.oval(a, b - 1.91, c, 5.61, 1.93, 0.79, 0xa9d0d3);
      f.oval(a, b - 1.91, c + 0.45, 4.84, 1.61, 0.6, 0xe4f2f3);
    }
  }
  f.box(0, -18, 3.34, 48, 4.19, 1.21, rust);
  for (const d of [-1, 1]) {
    f.box(0, -18 + d * 1.91, 4.99, 48, 0.26, 0.21, rust);
    for (let i = -6; i <= 6; i++) f.box(i * 3.89, -18 + d * 1.91, 4.29, 0.17, 0.19, 1.46, rust);
    f.box(d * 20, -18, 1.79, 2.69, 4, 3.58, grey);
    f.beam(d * 24, -18, 3.71, d * 32, -18, 0.12, 4.21, grey, 0.68);
  }
}

export function relayTrain(p, s, side) {
  siding(p.at(s, side * 18, -0.81), 6, 0x148987);
  const f = p.at(s, side * 39, -1);
  f.box(0, 0, 4.37, 117, 16, 8.83, chrome);
  f.box(0, 0, 5.76, 117.23, 16.21, 3.71, 0x426479);
  f.box(0, 0, 9.13, 119, 18, 0.72, slate);
  for (let i = -6; i <= 6; i++) f.box(i * 9.14, 0, 4.49, 0.6, 16.3, 8.97, plaster);
}
