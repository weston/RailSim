// The outer islands sit well back from the bridge. The inhabited
// rock at Iwakuro and the little Nabeshima light pass much closer.
import { lit } from './wayside-light.js';
import { crag } from './wayside-land.js';
import { circle } from './wayside-kit.js';

const white = 0xf4f1e5,
  stone = 0x948d81,
  slate = 0x3b4854,
  leaf = 0x3a6237;

function shore(p, s, side, distance) {
  return p.water(s, side * distance, side < 0 ? Math.PI : 0);
}

export function islet(p, s, side) {
  const r = p.random;
  const radius = 76 + r() * 24;
  const bank = shore(p, s, side, 132 + r() * 46);
  crag(bank, radius, radius * 0.66, radius * (0.42 + 0.32 * r()));
}

function terrace(f, count) {
  // Stone retaining wall, plaster gables and a walkway in front.
  const width = 11 * count;
  f.box(0, 0, -5, width, 12, 10, stone);
  f.box(0, 0, 0, width + 0.4, 12.6, 0.6, 0xc1b498);
  const lamps = lit(0x253f4b, 0.67, 0xffc16e);
  for (let i = 0; i < count; i++) {
    const x = (i + 0.5) * 11 - width / 2;
    const roof = (i + count) % 3 ? slate : 0xab5534;
    const h = i % 3 === 0 ? 4.7 : 6.95;
    f.box(x, 0.95, h / 2, 9.81, 7.24, h, i % 2 ? white : 0xe1c594);
    for (const sign of [-1, 1]) {
      f.beam(x, 0.95, h + 1.9, x, 0.95 + sign * 4.35, h, 10.7, roof, 0.46);
      f.box(x + sign * 2.35, -2.74, h - 1.73, 3.56, 0.18, 1.88, lamps);
    }
    f.box(x, -2.77, 1.48, 2, 0.2, 2.77, 0x674f3e);
    f.box(x, -3.02, 3.05, 5, 1.13, 0.25, roof);
  }
}

export function iwakuro(p, s, side) {
  const hill = shore(p, s, side, 75);
  crag(hill, 82, 49, 62, -0.53);
  const front = hill.offset(0, -54, 0);
  front.box(0, 6, 0.38, 81, 26, 2.86, stone);
  terrace(front.offset(0, 0, 2.2), 7);
  terrace(front.offset(-4, 11, 11.9), 6);
  terrace(front.offset(1, 22, 21.6), 5);
  // Tied fishing boats sit against the concrete quay.
  for (let j = -1; j <= 1; j++) {
    const x = j * 19;
    front.oval(x, -10, 0.24, 6.5, 1.68, 0.99, white);
    front.oval(x, -10, 0.87, 4.67, 1.27, 0.6, j ? 0x3179a4 : 0x529c98);
    front.box(x - 1, -10, 1.69, 3.51, 2.24, 1.45, white);
    front.box(x - 1, -10, 2.01, 3.64, 2.3, 0.61, slate);
    front.drum(x - 1, -10, 3.91, 0.085, 3.16, white);
  }
}

// A foot causeway joins the two islands. On an express or a saved
// ride it can extend several cells. Stream only this cell's portion.
export function causeway(p) {
  const from = p.sight('yoshima'),
    to = p.sight('nabeshima');
  const a = Math.max(p.start, from),
    b = Math.min(p.start + 160, to);
  if (a >= b) return;
  const f = p.water(0, 25);
  const y = (x) => (72 * (to - x)) / (to - from);
  f.beam(a - p.start, y(a), 1, b - p.start, y(b), 1, 5, stone, 3);
  f.beam(a - p.start, y(a), 2.51, b - p.start, y(b), 2.51, 4.95, 0xd8d0c0, 0.23);
}

export function nabeshima(p, s, side) {
  const f = shore(p, s, side, 19);
  // Nabeshima resembles an upturned bowl. The tower stands on top
  // of it, with the lantern about 29 m above the water.
  f.oval(0, 8, -1, 37, 22, 18, stone);
  f.oval(0, 8, 2, 34.6, 20.7, 18, leaf);
  f.drum(0, 1, 17.7, 9.82, 4.9, 0xa79a83);
  for (let i = 0; i < 16; i++) {
    const a = (i * circle) / 16,
      x = Math.cos(a),
      y = Math.sin(a);
    const h = 5 + 3 * p.random();
    f.tree(x * 23, 8 + y * 13, 13.3, h, i % 2);
    f.oval(x * 33, 8 + y * 19, 0, 3.2, 3.3, 4.2, i % 2 ? stone : 0x746f6a);
  }
  const tower = f.offset(0, 1, 20.1);
  const masonry = lit(white, 0.28, 0xffebc8);
  tower.drum(0, 0, 3.05, 3.14, 6.14, masonry);
  tower.drum(0, 0, 0.31, 3.42, 0.66, masonry);
  tower.drum(0, 0, 5.87, 3.52, 1.05, masonry);
  tower.drum(0, 0, 6.42, 4.01, 0.48, masonry);
  for (const end of [-1, 1]) {
    tower.box(end * 4.4, 0, 1.97, 4.47, 4.36, 3.94, masonry);
    tower.box(end * 4.61, 0, 4.03, 4.38, 4.73, 0.34, 0x98aaa3);
    tower.box(end * 4.88, -2.21, 1.32, 1.46, 0.16, 2.64, slate);
  }
  tower.box(0, -3.11, 2.31, 0.91, 0.22, 1.37, slate);
  tower.box(0, -3.12, 3.93, 0.96, 0.17, 0.46, slate);
  tower.drum(0, 0, 7.14, 1.81, 1.34, slate);
  tower.drum(0, 0, 8.77, 1.7, 2.27, lit(0x315a6c, 2.93, 0xff4134));
  for (let i = 0; i < 10; i++) {
    const angle = (i * circle) / 10;
    const x = Math.cos(angle),
      y = Math.sin(angle);
    tower.drum(x * 1.69, y * 1.69, 8.78, 0.093, 2.39, white);
    tower.drum(x * 3.77, y * 3.77, 7.08, 0.081, 1.18, slate);
    tower.beam(
      3.77 * x,
      3.77 * y,
      7.58,
      3.77 * Math.cos(angle + circle / 10),
      3.77 * Math.sin(angle + circle / 10),
      7.58,
      0.119,
      slate,
    );
  }
  tower.oval(0, 0, 9.97, 2.14, 2.14, 1.26, white);
  tower.drum(0, 0, 11.3, 0.13, 1.32, slate);
}

export function yoshima(p, s, side) {
  const f = shore(p, s, side, 82);
  crag(f, 94, 59, 47, -0.81);
  terrace(f.offset(8, -55, 4), 5);
}
