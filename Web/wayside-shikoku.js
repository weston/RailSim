import { lit } from './wayside-light.js';
import { crag } from './wayside-land.js';
import { castle } from './wayside-plaza.js';
import { ship } from './wayside-port.js';
import { grove } from './wayside-farms.js';
import { block, siding } from './wayside-rail.js';
import { house } from './wayside-town.js';

const plaster = 0xe5dfd1,
  top = 0x384347,
  glass = 0x355266,
  iron = 0x556069,
  wood = 0x775033,
  rope = 0x927957;
const concrete = 0x978d81,
  turf = 0x566932,
  yellow = 0xf4a525,
  white = 0xf5f5ec,
  blue = 0x157495;

// The two routes share the departure from the workshops at Tadotsu.
export function tadotsu(p) {
  const side = 1;
  for (let j = 0; j < 2; j++) siding(p.at(80, side * (13 + j * 6), -0.92), j ? 5 : 7, j ? blue : yellow);
  for (let i = 0; i < 4; i++) {
    const f = p.at(20 + 40 * i, side * 48, -1);
    block(f, 37, 32, 2, 0xb9a992);
    for (const d of [-1, 1]) f.beam(0, d * 17, 7, 0, 0, 9.3, 38, top, 0.38);
    for (let k = -3; k <= 3; k++) f.box(k * 4.61, -side * 16.29, 2.3, 3.93, 0.11, 4.82, glass);
  }
  grove(p, -side, 81);
}
export function iyoSea(p) {
  const f = p.water(80, -(166 + p.random() * 162), p.random() * 0.55);
  crag(f, 48 + p.random() * 72, 44, 21 + p.random() * 31);
  for (let j = 0; j < 10; j++) {
    const g = p.at(j * 16 + 8, -9.02, -1);
    g.box(0, 0, 0.53, 16.26, 1.51, 1.12, 0x7c807a);
    g.box(0, 0, 1.07, 16.32, 1.7, 0.24, 0xa6a397);
    if (j % 2 === 1) g.box(0, 0, 1.6, 0.41, 0.44, 1.36, iron);
  }
}
export function inlandShip(p, s, side) {
  ship(p.water(s, side * 48, 0.062), false);
}

// The freight door on one side of the works takes rolls of paper.
// Raw logs lie under the conveyor, off the other end of the shed.
export function millYard(p, side) {
  for (let i = 0; i < 8; i++) {
    const f = p.at(10 + 20 * i, side * 14, -0.96);
    for (const d of [-1, 1]) f.box(0, d * 0.71, 0.11, 20.29, 0.15, 0.21, iron);
    if (i % 4) {
      f.box(0, 0, 0.87, 16.8, 2.74, 0.51, top);
      for (const d of [-1, 1]) f.box(d * 6, 0, 0.41, 3, 2.11, 0.85, iron);
      if (i % 3) {
        for (let j = -2; j < 3; j++) {
          const x = j * 3.04;
          if (side < 0 && i % 2 !== 0) {
            // At Mishima, a row of reels lies in low timber cradles.
            for (const sign of [-1, 1]) f.box(x + sign * 0.88, 0, 1.36, 0.49, 2.57, 0.49, wood);
            f.axle(x, 0, 2.42, 1.29, 2.52, white);
            f.axle(x, 0, 2.42, 1.32, 0.19, blue);
            f.axle(x, 0, 2.42, 0.42, 2.61, 0xb78f53);
            f.axle(x, 0, 2.42, 0.28, 2.62, top);
          } else {
            f.drum(x, 0, 2.31, 1.25, 2.43, i % 2 ? 0xe1c090 : plaster);
            f.drum(x, 0, 3.56, 0.34, 0.09, wood);
            f.drum(x, 0, 2.13, 1.29, 0.21, 0x14718b);
          }
        }
      } else {
        for (let j = -1; j <= 1; j++)
          for (let k = 0; k < 3 - Math.abs(j); k++) {
            f.beam(
              -7.68,
              0.82 * j,
              1.52 + 0.77 * k,
              7.68,
              0.82 * j,
              1.52 + 0.77 * k,
              0.82,
              k % 2 ? wood : 0xa6733e,
            );
          }
        for (const d of [-1, 1])
          for (const k of [-1, 1]) f.box(d * 4, k * 1.31, 2.28, 0.16, 0.17, 2.69, iron);
      }
    }
    const g = p.at(i * 20 + 10, side * 81, -1);
    // The window band is visible end-on from the other bank. Give it
    // its own opening so there is no second face just behind the glass.
    g.box(0, 0, 3.21, 20.53, 31, 6.95, 0x9dabae);
    g.box(0, 0, 8.26, 20.53, 31, 3.15, i % 3 ? lit(glass, 0.31, 0xffdfae) : glass);
    g.box(0, 0, 11.67, 20.53, 31, 3.67, 0x9dabae);
    g.box(0, 0, 13.76, 20.67, 33, 0.76, 0x646765);
    g.box(0, -side * 15.61, 3.46, 8.61, 0.29, 6.96, iron);
    g.drum(0, side * 22, 13, 6.51, 26, concrete);
    if (i % 2 === 0) g.box(0, side * 22, 28, 6.31, 6.91, 5, plaster);
  }
}
export function mill(p, s, side) {
  const f = p.at(s, side * 39, -1, 0.04);
  for (const d of [-1, 1]) {
    const stack = f.offset(d * 26, 0, 0);
    const h = d < 0 ? 57 : 43;
    for (let k = 0; k < 8; k++)
      stack.drum(0, 0, (h * (k + 0.5)) / 8, 4.41 - 0.31 * k, h / 8 + 0.12, 0xd9d6c5);
    stack.drum(0, 0, h, 2.57, 1.02, top);
    for (const sign of [-1, 1]) stack.box(sign * 2.48, 0, h, 0.49, 0.57, 0.49, lit(0xd93528, 1.84));
    p.plume(stack.offset(0, 0, h), 40, 12.37, 25);
    for (let k = 0; k < 4; k++) {
      const g = stack.offset(15 * d + k * 7 * d, 0, 0);
      g.drum(0, 0, 10, 3.19, 20, k % 2 ? 0x647e8a : 0xafada7);
      g.drum(0, 0, 20, 3.42, 1.16, plaster);
      g.drum(0, 0, 13, 3.51, 0.76, top);
      g.box(0, -side * 3.4, 11, 0.54, 0.61, 22.36, iron);
    }
  }
  for (let i = 0; i < 4; i++) {
    const g = f.offset(0, 0, 0, (Math.PI * i) / 2);
    for (let j = 0; j < 7; j++) {
      const h = j * 6;
      const r = 6.52 - j * 0.61,
        end = r - 0.61;
      g.beam(r, r, h, end, end, h + 6, 0.63, iron);
      g.beam(-r, r, h, end, end, h + 6, 0.38, iron);
      g.box(0, r, h, 2 * r, 0.41, 0.46, blue);
    }
    g.drum(1.36, 1.36, 22, 1.16, 44, top);
  }
  p.plume(f.offset(1, 1, 44), 28, 9, 17);
  for (let k = -6; k <= 6; k++) {
    const g = f.offset(k * 12, -side * 12, 0);
    g.box(0, 0, 4, 0.56, 3.71, 8.04, iron);
    g.box(0, 0, 8, 12.41, 4.12, 0.58, iron);
    for (const d of [-1, 1]) g.box(0, d, 9, 12.44, 1.39, 1.42, 0xc0b3a1);
    g.box(0, -side * 1.87, 7.65, 1.68, 0.39, 0.29, lit(white, 1.67, 0xffdc94));
  }
}

export function katsuyama(p) {
  const side = 1;
  for (let i = 0; i < 10; i++) {
    const g = p.at(i * 16 + 8, -side * 11, -1);
    g.box(0, 0, 0.07, 16.36, 6.36, 0.25, 0xa9947a);
    for (const d of [-1, 1]) {
      g.box(0, d * 3.11, 0.32, 16.41, 0.33, 0.71, concrete);
      if (i % 2 === 0) g.tree(d * 5.41, d * 3.87, 0, 4.32 + 1.9 * p.random(), 1, 1);
    }
    const f = p.at(i * 16 + 8, side * 57, -1);
    house(f, p.random, false);
    f.tree(0, -side * 9, 0, 7, 1, 1);
  }
  grove(p, -side, 154);
}

// The hilltop donjon overlooks a short chairlift up the planted slope.
export function matsuKeep(p, s, side) {
  const f = p.at(s, side * 83, -1, (side < 0 ? Math.PI : 0) + 0.32);
  for (let i = 0; i < 6; i++) {
    const z = i * 2.51;
    f.oval(0, 0, z, 64 - i * 3.6, 46 - i * 4.71, 5.2, i % 2 ? turf : 0x4d652b);
    if (i > 2) f.box(0, 0, z + 1.51, 89 - 3 * i, 49 - 4 * i, 4.42, concrete);
  }
  castle(f.offset(0, 0, 16.03), false, 3);
  for (let j = 0; j < 170; j++) {
    const a = p.random() * 6.283;
    const r = 0.73 + p.random() * 0.27;
    const x = 66 * r * Math.cos(a),
      y = 45 * r * Math.sin(a);
    if (y < 0 && Math.abs(x + 19) < 9) continue;
    f.tree(x, y, (1 - r) * 28, 5 + p.random() * 8, 1, j % 7 === 0 ? 1 : 0);
  }
  const line = f.offset(-19, -56, 0.21);
  for (let j = 0; j <= 3; j++) {
    const y = 13 * j,
      z = 6.51 + j * 5;
    line.box(0, y, z * 0.51, 0.52, 0.53, z, iron);
    line.box(0, y, z, 7.41, 0.38, 0.36, iron);
    for (const d of [-1, 1]) {
      if (j < 3) line.beam(d * 3, y, z, d * 3, y + 13, z + 5, 0.15, top);
      line.drum(d * 3, y, z, 0.54, 0.34, iron);
    }
  }
  for (let k = 0; k < 9; k++) {
    const y = k * 4.67;
    const g = line.offset(k % 2 ? 3 : -3, y, 6.5 + (y * 5) / 13);
    g.box(0, 0, -1.64, 0.11, 0.12, 3.3, iron);
    g.box(0, 0, -3.28, 2.58, 1.34, 0.26, k % 2 ? yellow : blue);
    g.box(0, 0.59, -2.87, 2.51, 0.17, 0.83, k % 2 ? yellow : blue);
  }
}

export function oboke(p) {
  const side = -1;
  // Broken pale schist slabs angle into the water below the tree line.
  for (let j = 0; j < 42; j++) {
    const x = p.random() * 160,
      h = 2 + p.random() * 7;
    const f = p.at(x, side * (48 + p.random() * 8), -8, p.random() - 0.5);
    f.solid(
      'granite',
      0,
      0,
      h * 0.31,
      3 + p.random() * 5,
      2 + p.random() * 3,
      h,
      [0x7e8a80, 0x848877, 0x606658, 0xb2b3a8, 0xada99a][j % 5],
    );
    f.oval(0, 0, 0.06, 5.39, 3.12, 0.29, 0xd1e5dc);
    f.tree(0, side * 1.61, h * 0.89, 3 + p.random() * 9, j % 2 ? 1 : 2);
    f.solid('granite', 2, -side * 3, 0.61, 2.34, 3.59, h * 0.83, j % 2 ? 0x928e82 : 0x797968);
  }
}

export function gorgeBoat(p, s, side) {
  // The floor of both gorges follows the grade eight metres below the
  // line. Give the hull enough draught at the bow and both stern corners.
  const f = p.at(s, side * 32, -8, -0.14);
  f.oval(0, 0, 0.23, 7.61, 2.15, 1.02, top);
  f.box(0, 0, 0.82, 11, 3.6, 0.24, wood);
  for (const d of [-1, 1]) {
    f.box(0, d * 1.71, 0.97, 11.61, 0.22, 0.66, 0xb04126);
    f.beam(0, d * 2, 2.91, 0, 0, 3.61, 11, white, 0.28);
    for (let i = -2; i <= 2; i++) {
      f.box(i * 2.59, d * 1.61, 1.82, 0.16, 0.14, 2.2, iron);
      f.box(i * 2.17, d * 0.99, 1.13, 0.69, 1.23, 0.36, 0x884530);
    }
    f.beam(-4.6, d * 1.36, 0.09, -14.6, d * 4.16, 0.12, 0.48, 0xdaeeeb, 0.14);
    f.oval(-5.3, d * 1.3, 0.08, 2.2, 0.44, 0.19, white);
  }
}

const liana = lit(rope, 0.55, 0xffb94e);
const cedar = lit(wood, 0.21, 0xf59a42);

function landing(f, k, side, z) {
  const g = f.offset(k * 25, 0, 0);
  for (const d of [-1, 1]) {
    g.box(0, d * 1.9, 3.63, 0.72, 0.78, 20.6, cedar);
    for (const q of [8.3, 11.83, 12.61]) g.drum(0, d * 1.9, q, 0.64, 0.51, liana);
    g.beam(0, d * 1.9, 13.64, k * 3.91, d * 1.9, -2, 0.45, cedar);
  }
  g.box(0, 0, 13.48, 1.13, 6.55, 0.91, cedar);
  g.solid('granite', 0, 0, -1, 4.01, 5, 6.39, concrete);
  g.solid('granite', k * 2, 0, 0, 2.61, 3.71, 6.45, 0x686961);
  g.oval(k, 0.65, 5.85, 2.5, 3.05, 0.71, turf);
  g.box(k * 1.43, 0, z - 0.28, 3.12, 3.77, 0.76, wood);
  if (k > 0) {
    g.tree(1, 4.67, 1.6, 13, 2);
    g.beam(2.91, 0, z - 0.3, 13.7, 0, z - 0.06, 3.37, concrete, 0.67);
    g.solid('granite', 6, 0, 1.05, 4.71, 3.16, 5.97, concrete);
    return;
  }
  // At the railway bank turn the footpath along the contour. The
  // steps descend behind the fence, leaving the running line clear.
  const trail = g.offset(-1.74, 0, 0, -side * 1.12);
  trail.box(-0.49, 0, z - 0.27, 3.16, 2.34, 0.7, wood);
  for (let i = 0; i < 16; i++) {
    const top = z - 0.28 * (i + 1);
    trail.box(-2.19 - i * 0.53, 0, (top - 1.54) / 2, 0.54, 2.33, top + 1.54, i % 2 ? 0x8c887c : concrete);
  }
  for (const d of [-1, 1]) {
    trail.beam(-1.91, d * 1.06, z + 1, -10.53, d * 1.06, z - 3.49, 0.14, cedar);
    for (let j = 0; j < 5; j++)
      trail.box(-1.91 - j * 2.12, d * 1.06, z + 0.48 - j * 1.12, 0.14, 0.17, 1.23, wood);
  }
  trail.solid('granite', -9.91, -0.33, -0.7, 3.68, 2.51, 3.58, 0x767c75);
  trail.oval(-9.46, -1.57, 2, 3.27, 1.21, 0.76, turf);
}

export function vineWalk(p, s, side) {
  const f = p.at(s, side * 35, -3.86, side * 1.12);
  const z = (x) => 4.08 + 0.0051 * x * x,
    h = (x) => 6.74 + 0.0112 * x * x;
  for (const k of [-1, 1]) landing(f, k, side, z(25));
  // The load-bearing vines sag more than the planks. Interleave the
  // ties with the lighter woven handrail just above foot level.
  for (let i = -25; i < 25; i++) {
    f.box(i + 0.5, 0, z(i + 0.5), 0.87, 3.47, 0.31, cedar);
    for (const d of [-1, 1]) {
      const y = 1.58 * d;
      f.beam(i, y, z(i), i + 1, y, z(i + 1), 0.29, liana, 0.31);
      f.beam(i, y, h(i), i + 1, y, h(i + 1), 0.42, cedar, 0.47);
      const loop = i % 2 === 0 ? i + 0.41 : i - 0.41;
      f.beam(i, y, z(i), loop, y, h(loop), 0.16, liana);
      f.beam(i, y, z(i) + 1.16, i + 1, y, z(i + 1) + 1.16, 0.21, liana);
      f.beam(i, y, z(i), i + 1, y, z(i + 1) + 1.16, 0.11, cedar);
      if (i % 4 === 0) f.drum(i, y, h(i), 0.33, 0.67, liana);
    }
  }
}

// The centre bay of the second Yoshino bridge has an arched top chord,
// open triangular sides and a much narrower section than the city spans.
// Join the two ends of each member in the local frames of the curved deck.
function riverTruss(p) {
  const blue = 0x4c92ac,
    trim = 0x84b4c5;
  const crown = (j) => (j && j < 12 ? 10 - 0.112 * (j - 6) ** 2 : -0.62);
  for (let j = 0; j < 12; j++) {
    const f = p.centre(32 + 8 * j),
      g = p.centre(40 + 8 * j);
    const z = crown(j),
      h = crown(j + 1);
    for (const d of [-1, 1]) {
      const y = 4.47 * d;
      f.offset(0, y, z).join(g.offset(0, y, h), 0.43, blue, 0.52);
      f.offset(0, y, -0.62).join(g.offset(0, y, -0.62), 0.58, blue, 0.64);
      if (j && j < 11) {
        f.offset(0, y, j % 2 ? z : -0.62).join(g.offset(0, y, j % 2 ? -0.62 : h), 0.31, blue, 0.39);
        f.offset(0, y, z).join(g.offset(0, -y, h), 0.12, trim, 0.17);
      }
      if (!j) continue;
      f.box(0, y, z, 0.73, 0.59, 0.71, blue);
      f.box(0, y, (z - 0.62) / 2, 0.13, 0.17, z + 0.62, trim);
      if (j % 2) f.beam(0, y, z - 1.86, 0, y * 0.61, z, 0.23, blue);
    }
    if (j) f.box(0, 0, z, 0.33, 9.19, 0.38, blue);
  }
}

export function yoshino(p, id, sections) {
  if (sections[id - 1] !== 'yoshino') riverTruss(p);
  for (const d of [-1, 1]) {
    for (let j = 0; j < 9; j++) {
      const f = p.water(9 + 17 * j, d * (39 + 17 * p.random()));
      f.solid('granite', 0, 0, 0, 4.31, 4.76, 3 + p.random() * 5, d < 0 ? 0x9d9e8d : 0xb3bfa6);
      f.oval(0, 0, 0.13, 7.8, 5.4, 0.37, 0xb9d8cb);
    }
    for (let j = 0; j < 18; j++) {
      const f = p.water(4 + 8.87 * j, d * (51 + 4 * p.random()));
      const h = 3.2 + 4 * p.random();
      f.solid('granite', 0, 0, h * 0.23, 5.1, 4.8, h, j % 2 ? 0x717b6b : 0x939487);
      f.tree(0, 0, h * 0.58, 5 + p.random() * 13, 2);
    }
  }
}
