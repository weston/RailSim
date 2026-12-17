import { lit } from './wayside-light.js';
import { castle } from './wayside-plaza.js';
import { crag } from './wayside-land.js';
import { ship } from './wayside-port.js';
import { grove } from './wayside-farms.js';

const red = 0xe34820,
  roof = 0x403738,
  grey = 0x827b72,
  plaster = 0xf9f3df,
  teal = 0x287b82;
const slate = 0x363e4a,
  rust = 0xba4732;

export function fukuyama(p) {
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

const lacquer = lit(red, 0.39, 0xff5614),
  gold = lit(0xf3bb49, 0.47, 0xffb23c),
  patina = 0x578880;

export function greatGate(p, s, side) {
  // Miyajima's two camphor trunks each have a pair of smaller props
  // fore and aft. All six tide marks share the native sea level.
  const f = p.water(s, side * 35, 1.23);
  for (const d of [-1, 1]) {
    const x = d * 7;
    f.drum(x, 0, 10.4, 1.46, 16.42, lacquer);
    f.drum(x, 0, 0.76, 1.58, 2.89, 0x59362a);
    f.drum(x, 0, 18.28, 1.76, 0.59, lacquer);
    f.box(x, 0, 9.31, 1.11, 13.51, 0.88, lacquer);
    f.box(x, 0, 11.78, 1.22, 13.44, 0.93, lacquer);
    for (const y of [-5.4, 5.4]) {
      f.drum(x, y, 7.3, 0.79, 10.22, lacquer);
      f.drum(x, y, 0.76, 0.86, 2.89, 0x59362a);
      f.drum(x, y, 12.44, 1.13, 0.52, lacquer);
      f.drum(x, y, 12.83, 1.42, 0.34, roof);
      f.box(x, y + Math.sign(y) * 0.84, 10.48, 0.42, 0.32, 1.53, gold);
    }
    // The dark lintel rises in two stages at each end. A narrow
    // green edge follows it all the way out to the projecting tips.
    f.beam(d * 6, 0, 20.38, d * 13, 0, 20.9, 2.63, roof, 1.34);
    f.beam(d * 13, 0, 20.9, d * 16, 0, 21.52, 2.63, roof, 1.35);
    f.beam(d * 6, 0, 21.12, d * 13, 0, 21.64, 3.29, patina, 0.39);
    f.beam(d * 13, 0, 21.64, d * 16.48, 0, 22.36, 3.29, patina, 0.39);
  }
  f.box(0, 0, 15.25, 25.3, 1.37, 1.59, lacquer);
  f.box(0, 0, 19.3, 27.62, 2.16, 1.73, lacquer);
  f.box(0, 0, 20.38, 12.08, 2.63, 1.34, roof);
  f.box(0, 0, 21.12, 12.08, 3.29, 0.39, patina);
  // Frame the plaque with four strips. Overlapping front faces
  // shimmer when the plaque is only a few pixels across the bay.
  f.box(0, 0, 16.99, 1.86, 1.78, 2.8, 0x25262a);
  for (const d of [-1, 1]) {
    f.box(d * 1.07, 0, 16.99, 0.28, 1.96, 2.8, gold);
    f.box(0, 0, 16.99 + d * 1.54, 2.42, 1.96, 0.28, gold);
  }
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
export { falls } from './wayside-nunobiki.js';
