import { lit } from './wayside-light.js';
import { taxi } from './wayside-traffic.js';
import { house } from './wayside-town.js';
import { block } from './wayside-rail.js';

const slate = 0x384558,
  steel = 0xb8c1c4,
  stone = 0x837c71;
const timber = 0x542d22,
  plaster = 0xe9d6b8,
  glass = 0x34526b;

// The big opening in the station facade is crossed by a curving steel
// grid. Face the tower towards the line, across a lower row of shops.
function concourse(p, s) {
  const f = p.at(s, -26, -1);
  const bar = lit(steel, 0.21, 0xd6eaff);
  const height = (t) => 10.36 + 5.25 * Math.cos((t * Math.PI) / 86);
  for (let i = -9; i < 9; i++) {
    const a = 4.5 * i,
      b = a + 4.5;
    const h = height(a),
      k = height(b);
    const g = f.offset(a + 2.25, 0, 0);
    g.box(0, 0, 1.78, 4.53, 10.26, 3.76, stone);
    g.box(0, 0, (h - 3.7) / 2 + 3.6, 4.51, 9.82, h - 3.7, lit(glass, i % 3 ? 0.15 : 0.3, 0x94c9ff));
    g.box(0, 5.17, 2.04, 3.85, 0.32, 2.8, lit(0x192d46, 0.45, 0xffce7b));
    f.beam(a, 0, h, b, 0, k, 12.57, slate, 0.63);
    f.box(a, 5.12, h * 0.5, 0.31, 0.34, h, bar);
    f.beam(a, 5.22, h, b, 5.22, k, 0.32, bar);
    f.beam(a, 5.22, h - 4.52, b, 5.22, k - 4.52, 0.32, bar);
    f.beam(a, 5.22, h - 4.52, b, 5.22, k, 0.24, bar);
    f.beam(a, 5.22, h, b, 5.22, k - 4.52, 0.24, bar);
  }
  f.box(0, 6.07, 3.76, 81.46, 2.53, 0.38, bar);
}

// A tiled earthen wall wraps the temple garden. The wall follows the
// survey even on the tightest ticket. A timber gate interrupts it.
function wall(p, x, entrance) {
  const f = p.at(x + 4, 17.7, -1);
  if (entrance) {
    for (const d of [-1, 1]) {
      f.box(2.93 * d, 0, 2.28, 0.58, 1.62, 4.74, timber);
      f.box(2.33 * d, 0, 1.77, 0.89, 0.68, 3.76, timber);
      f.beam(0, d * 2.78, 4.37, 0, 0, 5.63, 10.35, slate, 0.41);
      f.oval(2.87 * d, -1.04, 3.21, 0.36, 0.36, 0.63, lit(0xe4a644, 1.34, 0xff953a));
    }
    f.box(0, 0, 4.13, 8.45, 3.21, 0.93, timber);
    f.box(0, 0, 0.13, 8.13, 11.87, 0.34, stone);
    return;
  }
  for (const [z, w, h, paint] of [
    [0.39, 1.76, 1.02, stone],
    [1.81, 1.27, 2.08, plaster],
    [2.9, 2.09, 0.41, slate],
    [3.17, 0.74, 0.22, slate],
  ])
    p.at(x, 17.7, z - 1).join(p.at(x + 8, 17.7, z - 1), w, paint, h);
}

// Two or three narrow machiya share a paved strip between the
// modern blocks and the station. The lower eaves shade the lattice.
function machiya(f, count) {
  f.box(0, 0, -0.13, 30, 18, 0.58, stone);
  const step = 27 / count;
  const pane = lit(0x382e2a, 0.39, 0xffbd6f);
  for (let i = 0; i < count; i++) {
    const g = f.offset((i + 0.5) * step - 13.5, 0, 0);
    const w = step - 0.38,
      h = 5.24 + 0.38 * ((i + count) % 3);
    g.box(0, 0, 1.32, w, 12, 2.54, timber);
    g.box(0, 0, (2.55 + h) / 2, w - 0.1, 11.9, h - 2.55, plaster);
    g.box(0, 0, h + 0.35, w - 0.12, 6.17, 0.91, timber);
    for (const d of [-1, 1]) g.beam(0, 0, h + 1.53, 0, d * 6.86, h - 0.26, w + 0.15, slate, 0.3);
    g.box(0, 0, h + 1.54, w + 0.16, 0.63, 0.39, slate);
    // The gable ends face the cab on both approaches.
    if (i === 0 || i === count - 1) {
      const d = i === 0 ? -1 : 1;
      const x = (d * w) / 2;
      for (const y of [-5.82, -2.2, 2.2, 5.82])
        g.box(x, y, h / 2, 0.21, 0.19, h, timber);
      for (const side of [-1, 1])
        g.beam(x, 0, h + 1.46, x, side * 6.32, h - 0.24, 0.22, timber, 0.25);
      g.box(x, 0, 2.65, 0.23, 12.13, 0.25, timber);
      g.box(x, 0, h - 1.17, 0.3, 3.48, 1.04, pane);
      for (const y of [-1.2, -0.4, 0.4, 1.2]) g.box(x + d * 0.16, y, h - 1.17, 0.17, 0.16, 1.15, timber);
    }
    g.beam(0, 5.84, 3.12, 0, 7.29, 2.66, w + 0.14, slate, 0.21);
    g.box(0, 6.1, h - 1.29, w - 1.69, 0.39, 1.31, pane);
    g.box(-0.16 * w, 6.16, 1.37, w * 0.55, 0.5, 1.88, pane);
    g.box(0.29 * w, 6.13, 1.32, w * 0.23, 0.46, 2.27, pane);
    for (const x of [-0.45, 0, 0.45]) g.box(w * x, 6.43, h / 2, 0.24, 0.27, h, timber);
    for (let j = 0; j < 10; j++)
      g.box(w * (0.09 - 0.055 * j), 6.48, 1.38, 0.12, 0.18, 2.15, timber);
  }
}

// Seen from an Osaka-bound train, the station and its tower are on
// the right. The five dark roofs appear on the left after the station.
export function kyoto(p) {
  const tower = p.sight('kyotoTower') - p.start;
  const temple = p.sight('toji') - p.start;
  const rand = p.fork();
  const station = tower + 66;
  if (station >= 0 && station < 160) concourse(p, station);
  for (let i = 0; i < 20; i++) {
    const x = 8 * i,
      s = x + 4;
    const corner = s - (temple - 42);
    if (Math.abs(s - temple) < 127) {
      wall(p, x, corner >= -4 && corner < 4);
      const g = p.at(s, 54 + rand() * 9, -1.2);
      g.tree(0, 0, 0, 9 + rand() * 9, i % 3);
      if (i % 2 === 0 && Math.abs(s - temple) > 24 && Math.abs(corner) > 8)
        p.at(s, 22 + rand() * 5, -1.3).tree(0, 0, 0, 4.7 + rand() * 3.9, 0);
    } else if (i % 2 === 0) house(p.at(s, 31, -1), rand, false);
    for (const side of [-1, 1]) {
      const curb = side * 12.89;
      p.at(x, curb, -0.88).join(p.at(x + 8, curb, -0.88), 6.86, 0x646668, 0.21);
      const f = p.at(s, curb, -0.8);
      f.box(0, 0, 0.05, 3.91, 0.14, 0.06, 0xf4f0df);
      if (Math.abs(s - station) < 52 && side < 0 && i % 3 !== 0)
        taxi(f.offset(0, -1.71, 0.026, Math.PI), i % 4 ? 0x212737 : 0xfcf2d5);
    }
  }
  for (let i = 0; i < 5; i++) {
    const s = 16 + 32 * i;
    // Keep the office skyline behind the low roofs on the tower side.
    for (const side of [-1, 1]) {
      block(
        p.at(s, side * (85 + rand() * 19), -1.3),
        26,
        21,
        (side < 0 && s < tower ? 6 : 4) + Math.floor(rand() * 5),
        i % 3 ? 0xc6b6a7 : 0xbababa,
      );
    }
    if (Math.abs(s - tower) <= 36 || Math.abs(s - station) <= 58) continue;
    if (Math.abs(s - tower) < 170) machiya(p.at(s, -26, -1), rand() < 0.5 ? 2 : 3);
    else block(p.at(s, -51, -1), 24, 20, 3 + Math.floor(rand() * 3), 0xd3cebf);
  }
}
