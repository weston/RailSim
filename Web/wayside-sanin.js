import { lit } from './wayside-light.js';
import { house } from './wayside-town.js';
import { grove } from './wayside-farms.js';
import { block } from './wayside-rail.js';

const umber = 0x534636,
  steel = 0x556473,
  orange = 0xe68f25;
const stone = 0x938c84,
  glass = 0x284958,
  white = 0xefebdb;

export function limestone(p) {
  // Ikura's layered cliffs rise straight from the opposite bank, with
  // dark horizontal bedding and light slabs shed into the river.
  const side = -1;
  for (let j = 0; j < 18; j++) {
    const f = p.at(4 + j * 8.73, side * (57 + p.random() * 4), -8, 0.44 * p.random() - 0.21);
    const h = 17 + p.random() * 23;
    const count = 3 + Math.floor(3 * p.random());
    for (let n = 0; n < count; n++) {
      const z = n / count;
      f.solid(
        'granite',
        0,
        side * z * 3,
        h * (z + 0.39 / count),
        5.63,
        10 + p.random() * 4,
        (h * 0.82) / count,
        [0x897f73, 0x9d9a8c, 0x797869, 0xb0b19b][(j * 3 + n) % 4],
      );
      if (n % 2) f.tree(0, side * (z * 3 - 12), h * z, 4 + p.random() * 5, 1);
    }
    f.tree(0, 0, h - 1, 12 + p.random() * 5, 1);
    if (p.near('cave', 4 + j * 8.73, 26)) continue;
    const g = f.offset(0, -side * (13 + p.random() * 5), 0);
    g.solid('granite', 0, 0, 0, 2 + p.random() * 5, 3.41, 2.11 + p.random() * 5, 0xadaba1);
    g.oval(0, 0, 0.11, 4.71, 3.44, 0.21, 0xc5ded6);
  }
}
// The thin fall at Ikura drops beside the entrance, in front of a
// rib of limestone. Keep this slot between the trees and river rocks.
function ikuraFall(p, f) {
  for (let j = -2; j <= 2; j++) {
    const h = 28 + p.random() * 6;
    f.solid('granite', j * 3.48, 4.34, h * 0.46, 4.53, 4.57, h * 0.57, j % 2 ? 0x53554d : 0x76766b);
    if (j !== 0) f.tree(j * 3.41, 3.71, h - 1.84, 6 + p.random() * 4, 1);
  }
  // Fan out over the ledge and strike the river at staggered points.
  // From the rails the thin curtain is seen almost edge on.
  for (let j = -3; j <= 3; j++) {
    const x = j * 0.49;
    const lip = Math.abs(j) * 0.53;
    const ledge = -4.3 + 0.95 * j;
    const hue = [0xc1dfe5, 0xf1fcff, 0x9ec7d9][(j + 3) % 3];
    const z = 19 + p.random() * 2;
    const end = -10.34 + j * 1.37 - p.random() * 0.67;
    f.beam(x * 0.84, 1.84 + lip, 30.1, x, -2.1 + 0.64 * j, z, 0.71, hue, 0.92);
    f.beam(x, -2.1 + 0.64 * j, z, x * 1.41, ledge, 8, 0.79, hue, 1.13);
    f.beam(x * 1.41, ledge, 8, x * 1.94, end, 0.55, 0.93, hue, 1.31);
    f.oval(x * 1.94, end, 0.22, 1.58, 2.37, 0.57, hue);
  }
  p.plume(f.offset(0, -10.71, 0.29), -2.18, 2.8, 1.74);
}

export function cave(p, s, side) {
  const f = p.at(s, side * 43, -8, Math.PI);
  ikuraFall(p, f.offset(-15, -6, 0));
  f.solid('granite', 0, 5, 8, 14.21, 7.19, 16.3, 0x959086);
  f.oval(0, -2.14, 11, 4.54, 2.68, 5.42, 0x212421);
  for (let j = 0; j <= 12; j++) {
    const a = (j * Math.PI) / 12;
    f.solid(
      'granite',
      5.13 * Math.cos(a),
      -3.39,
      9 + 7.58 * Math.sin(a),
      1.71,
      1.47,
      1.38,
      j % 2 ? 0xb3aba1 : stone,
    );
  }
  // A climbing green walkway to the cave. The railway itself
  // crosses the channel on the two larger red trusses.
  const deck = (t) => 8.05 + 2.31 * t;
  const span = (t) => -35 + 31 * t;
  f.beam(0, span(0), deck(0), 0, span(1), deck(1), 4.66, 0x266d52, 0.93);
  for (const t of [0.26, 0.69]) {
    f.drum(0, span(t), deck(t) * 0.5, 0.85, deck(t) + 0.67, 0xc7c1ac);
    f.box(0, span(t), deck(t) - 0.97, 4.69, 1.54, 1.32, stone);
  }
  for (const d of [-1, 1]) {
    const x = d * 2.21;
    for (let i = 0; i <= 15; i++) {
      const t = i / 15;
      f.box(x, span(t), deck(t) + 1.27, 0.18, 0.19, 1.74, 0x287450);
    }
    for (const dz of [0.82, 1.41, 2.09])
      f.beam(x, span(0), deck(0) + dz, x, span(1), deck(1) + dz, 0.19, 0x3a9967);
    f.drum(d * 1.88, -5.68, 12.38, 0.089, 3.82, steel);
  }
  // A concrete landing joins the riverbank. The walkway starts well
  // above the sloping water, so step down along the bank on both sides.
  f.box(0, -35.54, 3.87, 7.91, 5.13, 8.35, 0x9b9892);
  f.box(0, -35.61, 8.26, 8.21, 5.29, 0.52, 0xd6c8b2);
  for (const d of [-1, 1]) {
    for (let j = 0; j < 9; j++) {
      const top = 8.52 - (j + 1) * 0.17;
      f.box(d * (4.26 + j * 0.34), -36.78, top / 2, 0.36, 2.56, top, stone);
    }
    f.beam(d * 3.84, -35.38, 9.61, d * 7.3, -35.38, 7.98, 0.13, steel);
    for (const t of [0, 0.5, 1])
      f.box(d * (3.84 + 3.46 * t), -35.38, 8.94 - 1.63 * t, 0.12, 0.12, 1.42, steel);
    f.drum(d * 2.7, -34, 10.21, 0.17, 3.5, 0x266d52);
  }
  f.box(0, -34, 11.98, 6.06, 0.41, 0.44, 0x266d52);
  f.box(0, -5.85, 14.31, 4.91, 2.27, 0.22, 0x367151);
  f.box(0, -6, 14.03, 3.21, 0.97, 0.24, lit(white, 1.15, 0xffdc92));
  for (let j = 0; j < 6; j++) f.oval(-7.4 + j * 3.1, -5, 0, 3.8, 4, 1.47, stone);
  for (const x of [-21, -18, 7.49, 11, 14.3, 17, 21]) {
    const h = 5 + p.random() * 7;
    f.solid('granite', x, -0.61, h * 0.4, 3.47, 4.5, h * 0.63, 0x697056);
    f.tree(x, -2.42, h * 0.74, 8 + p.random() * 4, 1);
  }
}
export function quarry(p) {
  const side = 1;
  for (let j = 0; j < 8; j++) {
    const f = p.at(10 + j * 20, side * 13, -1);
    f.box(0, 0, 0.72, 20.38, 1.43, 1.59, stone);
    for (let i = -1; i <= 1; i++) {
      const g = f.offset(i * 6, side * 56, 0, p.random() * 0.78);
      g.solid('granite', 0, 0, 0, 6, 10, 7 + 12 * p.random(), i ? 0xbab5a4 : 0xafa79d);
      g.solid('granite', 0, side * 22, 4, 9, 17, 12 + 20 * p.random(), i ? 0x98988b : 0xa59e91);
      g.tree(0, side * 29, 28, 9, 0);
    }
    f.oval(0, side * 11, 0, 7.34, 6.72, 3 + p.random() * 4, 0xaca797);
  }
}
export function conveyor(p, s, side) {
  const f = p.at(s, side * 44, -1);
  for (const k of [-1, 0, 1]) {
    const g = f.offset(k * 12, 0, 0);
    g.drum(0, 0, 13, 5.31, 23, 0xc7bb9a);
    g.drum(0, 0, 23, 5.41, 3.26, 0x951a21);
    g.drum(0, 0, 25.13, 5.56, 1.21, stone);
    g.drum(0, 0, 13, 5.44, 0.83, steel);
    for (const d of [-1, 1]) {
      g.box(d * 4, 0, 3, 1.27, 6.92, 6, stone);
      g.box(d * 0.67, -side * 5.61, 13.51, 0.19, 0.19, 27, orange);
    }
  }
  for (const d of [-1, 1]) {
    const a = f.offset(d * 68, 0, 0);
    a.box(0, 0, 4.91, 28, 22, 9.97, 0x856a51);
    a.box(0, 0, 6.62, 28.3, 22.31, 3.17, glass);
    a.box(0, 0, 10.26, 30, 24, 0.49, steel);
    f.beam(0, 0, 28, d * 68, 0, 11, 4.51, steel, 2.74);
    f.beam(0, 0, 29.33, d * 68, 0, 12.33, 4.82, 0x953a29, 0.53);
    for (let i = 2; i < 6; i++) {
      const x = 10 * i,
        height = 27 - x * 0.25;
      f.box(d * x, 0, height * 0.5, 0.57, 3.68, height, steel);
    }
  }
  p.plume(f.offset(0, 0, 28), 8, 4.71, 6.27);
}

export function hokuei(p) {
  for (let j = 0; j < 10; j++) {
    if (p.byRoad(j * 16 + 8, 8.6)) continue;
    const f = p.at(j * 16 + 8, 33, -1);
    f.solid('crop', 0, 0, 0, 16.42, 43, 0.78, j % 2 ? 0x81a148 : 0x60743b);
    f.tree(0, 17, 0, 4 + p.random() * 3, 0);
    if (j % 5 === 1) house(p.at(j * 16 + 8, -35, -1), p.random, false);
    const g = p.at(j * 16 + 8, -17, -1);
    g.solid('crop', 0, 0, 0, 16.24, 15, 0.66, j % 2 ? 0xbd993b : 0x7c8f3a);
  }
  grove(p, -1, 129);
  grove(p, 1, 114, true);
}

// Low horizontal pear trellises, bagged golden pears and picking ladders.
export function pears(p) {
  for (const side of [-1, 1]) {
    grove(p, side, 69);
    for (let j = 0; j < 16; j++) {
      const f = p.at(5 + j * 10, side * 10, -1);
      f.box(0, side * 17, 3.39, 0.13, 37, 0.14, steel);
      for (let k = 0; k < 4; k++) {
        const g = f.offset(0, side * (k * 9 + 2), 0);
        g.box(0, 0, 3.37, 10.58, 0.14, 0.12, steel);
        g.box(-3.43, 0, 1.81, 0.18, 0.19, 3.61, 0x938b78);
        g.box(0, 0, 1.47, 0.47, 0.44, 2.87, umber);
        g.oval(0, 0, 3.59, 4.91, 3.68, 0.78 + p.random() * 0.42, k % 2 ? 0x4a7028 : 0x627c32);
        for (const d of [-1, 1]) g.beam(0, 0, 1.27, d * 2.72, 0, 3.52, 0.24, umber);
        if (k === 0)
          for (let i = -4; i <= 4; i++) {
            g.oval(
              i * 0.89,
              -side * (2.81 - 0.087 * i * i),
              2.89 + p.random() * 0.49,
              0.27,
              0.25,
              0.29,
              i % 3 ? 0xe2cf50 : 0xf1dfad,
            );
          }
      }
    }
  }
}
export function pearStand(p, s, side) {
  const f = p.at(s, side * 46, -1);
  block(f, 15, 9, 1, 0xb69e76);
  for (const d of [-1, 1]) f.beam(0, 0, 6, 0, d * 5.39, 3.49, 17, 0xc63729, 0.43);
  for (let k = 0; k < 4; k++) {
    const g = p.at(s + k * 19 - 26, side * 8, -1);
    for (const d of [-1, 1]) g.beam(d * 0.79, 0, 0, d * 0.6, side * 1.65, 3.57, 0.13, orange);
    for (let i = 1; i < 7; i++) g.box(0, i * 0.22 * side, i * 0.46, 1.48, 0.26, 0.1, white);
    g.box(2.43, 0, 0.37, 1.86, 1.12, 0.83, orange);
    for (let n = -2; n <= 2; n++) g.oval(2.43 + n * 0.32, 0, 0.83, 0.21, 0.25, 0.21, 0xe6ce5a);
  }
}

// Low hummocks inland of the dunes. Slatted fences trap moving sand.
export function dunes(p) {
  const side = 1;
  for (let i = 0; i < 10; i++) {
    const s = 8 + 16 * i;
    const f = p.at(s, side * 11, -1);
    // Leave a path from the sand fence to the observation deck stairs.
    const stairs = p.near('sandLift', s - 30, 18);
    f.box(0, side * 49, -0.05, 18, 105, 0.47, 0xc5a069);
    if (!stairs) f.solid('dune', 0, side * 15, 0.11, 22, 13, 0.65 + p.random() * 2.78, 0xffffff);
    if (i % 2 === 1 && !p.near('sandLift', s, 105))
      f.solid('dune', 0, side * 69, 0.24, 53, 25, p.random() * 6 + 6, 0xffffff);
    for (let k = 0; k < 16; k++) {
      const x = p.random() * 16 - 8,
        y = side * (3 * p.random() - 1),
        h = 1 + p.random();
      f.tree(x, y, 0.18, h, 3, 4);
      if (k % 5 === 0) f.oval(x, y, 0.15, 2.7, 1.41, 0.44, 0x7c813a);
    }
    for (let k = 0; !stairs && k < 2; k++) {
      const g = f.offset(k * 4, side * (6 + 19 * k), 0, p.random() * 0.14);
      g.box(0, 0, 0.91, 15.33, 0.13, 0.19, umber);
      g.box(0, 0, 1.41, 15.33, 0.13, 0.17, umber);
      for (let j = -4; j <= 4; j++) g.box(j * 1.83, 0, 0.82, 0.19, 0.26, 1.74, 0x826345);
    }
    if (i % 4 === 2 && !p.near('sandLift', s, 63)) f.tree(0, side * 2.41, 0.27, 3 + p.random() * 4, 1);
    const g = p.at(i * 16 + 8, -side * 35, -0.99);
    g.solid('dune', 0, 7 * side, 0, 24 + p.random() * 8, 17, 3 + p.random() * 4, 0xffffff);
    for (let k = -3; k <= 3; k++) g.tree(2 * k, -side * 1.74, 0, 6 + p.random() * 6, 0);
  }
  grove(p, -side, 61, true);
}

// The older freight crossing is downstream, on the left toward
// Tottori. Its low plate girders and short masonry piers are visible
// between the diagonals of the passenger railway's through truss.
export function chiyo(p, id, sections) {
  const paint = 0xadbfcb,
    dark = 0x637d93,
    green = 0x3d796d;
  const top = 8.91,
    foot = -0.62;
  const first = sections[id - 1] !== 'chiyo';
  const last = sections[id + 1] !== 'chiyo';
  function pier(f, s) {
    const bed = p.water(s, 18).z - f.z - 1;
    f.box(0, 0, (bed - 2.2) / 2, 2.99, 5.61, -bed - 2.2, stone);
    f.box(0, 0, -2.54, 3.38, 6.04, 0.58, 0xb0ae9e);
  }
  for (let i = 0; i < 20; i++) {
    const a = p.centre(i * 8),
      b = p.centre(i * 8 + 8);
    const start = i === 0 && first,
      end = i === 19 && last;
    const high = i % 2 === 1;
    for (const side of [-1, 1]) {
      const y = side * 4.69;
      a.offset(0, y, foot).join(b.offset(0, y, foot), 0.49, dark, 0.63);
      a.offset(0, y, high ? top : foot).join(b.offset(0, y, high ? foot : top), 0.36, paint, 0.41);
      if (!start && !end) {
        a.offset(0, y, top).join(b.offset(0, y, top), 0.52, paint, 0.68);
        a.offset(0, y, top).join(b.offset(0, -y, top), 0.098, dark, 0.141);
      }
      if (start) continue;
      a.box(0, y, top, 0.67, 0.68, 0.79, dark);
      if (high) {
        a.box(0, y, (top + foot) / 2, 0.17, 0.24, top - foot, paint);
        a.beam(0, y, top - 2.11, 0, y * 0.54, top, 0.29, paint);
      }
    }
    if (high) a.box(0, 0, top, 0.47, 9.66, 0.41, paint);

    const old = a.offset(0, 18, 0),
      next = b.offset(0, 18, 0);
    old.offset(0, 0, -1.34).join(next.offset(0, 0, -1.34), 4.68, green, 1.91);
    for (const y of [-1, 1]) {
      old.offset(0, y * 0.54, -0.29).join(next.offset(0, y * 0.54, -0.29), 0.11, steel, 0.25);
      old.offset(0, y * 2.18, 0.57).join(next.offset(0, y * 2.18, 0.57), 0.096, dark);
      old.box(0, y * 2.18, 0.09, 0.11, 0.11, 1, dark);
      if (end) next.box(0, y * 2.18, 0.09, 0.11, 0.11, 1, dark);
    }
    if (i % 2 === 0) pier(start ? old.offset(1.64, 0, 0) : old, i * 8);
    if (end) pier(next.offset(-1.64, 0, 0), 160);
  }
}

export function strand(p, s, side) {
  const f = p.at(s, side * 141, -0.97);
  f.solid('dune', 0, 0, 0, 104, 49, 23, 0xffffff);
  f.solid('dune', -71, 55 * side, 0, 114, 58, 31, 0xffffff);
  f.solid('dune', 51, 66 * side, 0, 101, 58, 21, 0xffffff);
}
