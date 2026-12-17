// Rack-driven farm transport in the Izumi hills. The little engine
// and harvest trailers use a single inclined rail through the terraces.
import { grove } from './wayside-farms.js';

const centre = 22.1,
  bearing = 0.697,
  rail = 0x7d898b,
  steel = 0xb5bfbc,
  motor = 0xd62e1b,
  dark = 0x312f2b,
  crate = 0xffb910,
  rise = 0.29;

export function citrus(p) {
  // Orchard retaining courses rise away from the rail.
  for (const side of [-1, 1]) {
    for (let i = 0; i < 16; i++) {
      const s = 5 + 10 * i;
      if (p.byRoad(s, 6)) continue;
      const g = p.at(s, side * 13, -0.98);
      const near = side > 0 && p.near('mikanRail', s, 70);
      const bank = near ? Math.min(1, (70 - Math.abs(p.sight('mikanRail') - s - p.start)) / 38) : 0;
      const extra = 1.37 * bank;
      for (let j = 0; j < 4; j++) {
        const f = g.offset(0, side * j * 7, j * (1.41 + extra));
        const course = j * extra;
        f.box(0, 0, -0.08 - j * 0.71 - course / 2, 10.72, 7.09, 0.48 + j * 1.4 + course,
          j % 2 ? 0x879252 : 0x707d3b);
        const wall = j ? 1.47 + extra : 1.47;
        f.box(0, -side * 3.41, 0.115 - wall / 2, 10.41, 0.23, wall, 0x878370);
        // Follow the diagonal rack across all four terraces, even
        // when its tractor and this tree are in different cells.
        const along = (13 + j * 7 - centre) / Math.tan(bearing);
        if (near && p.near('mikanRail', s + along, 21)) continue;
        f.tree(0, 0, 0, 5.82, 2, 3);
        f.tree(1.3, 0, -0.27, 5.71, 1, 3);
        const count = j ? 3 : 11;
        for (let k = 0; k < count; k++) {
          const a = k * 2.399 + i * 0.8;
          f.oval(
            2.59 * Math.sin(a),
            2.41 * Math.cos(a),
            2.28 + 1.73 * p.random(),
            0.166,
            0.166,
            0.159,
            k % 2 ? 0xff8514 : 0xffac1c,
          );
        }
      }
    }
    grove(p, side, 68);
  }
}

// Stone courses carry the terrace above the loading dock. Above the
// near tree line, let the orange trees break up the top of the bank.
function upperRows(f) {
  for (let tier = 0; tier < 3; tier++) {
    const h = 11.38 + 2.68 * tier;
    const width = 72 - 14 * tier;
    const row = f.offset(-14, tier * 7.22, h);
    row.box(0, 0, -h / 2 - 1, width, 7.51, h + 2, 0x84836a);
    row.box(0, 0, 0.05, width + 0.18, 7.71, 0.32, tier % 2 ? 0x747d38 : 0x87924d);
    for (let j = -3 + tier; j <= 3 - tier; j++) {
      if (!tier && !j) continue;
      const tree = row.offset(j * 10.37, -0.47, 0);
      tree.tree(0, 0, 0, 5.73, 2, 3);
      tree.tree(1.57, 0.26, 0.14, 5.32, 1, 3);
      for (const d of [-1, 1]) tree.oval(0.92 * d, -2.42, 3 + d * 0.41, 0.21, 0.21, 0.2, 0xff9b20);
    }
  }
}

function harvest(f, x, y, z, top = true) {
  f.box(x, y, z + 0.31, 1.07, 0.77, 0.62, crate);
  f.box(x, y, z + 0.6, 1.12, 0.82, 0.11, 0xffdf44);
  f.box(x, y, z + 0.46, 0.45, 0.79, 0.1, 0x9c5311);
  if (!top) return;
  for (const a of [-0.32, 0, 0.32])
    for (const d of [-1, 1]) f.oval(x + a, y + d * 0.16, z + 0.65, 0.17, 0.17, 0.15, 0xff750b);
}

function tractor(f) {
  f.box(0, 0, 0.26, 13.76, 0.32, 0.21, dark);
  const engine = -5.64;
  for (const d of [-1, 1]) {
    f.axle(engine + 0.83 * d, 0, 0.22, 0.15, 0.48, dark);
    f.axle(engine + 0.83 * d, 0, 0.22, 0.08, 0.52, steel);
  }
  f.box(engine, 0, 0.47, 2.56, 1.81, 0.21, motor);
  const g = f.offset(engine, 0, 0.59);
  g.box(0, 0, 0.51, 2.23, 1.32, 1.02, motor);
  g.box(-0.24, 0, 1.26, 1.47, 1.24, 0.49, 0xf54623);
  g.box(-0.77, 0, 1.57, 0.27, 0.26, 0.13, dark);
  g.axle(-0.28, 0, 0.65, 0.47, 1.49, dark);
  g.axle(-0.28, 0, 0.65, 0.31, 1.54, steel);
  for (const v of [-0.54, -0.18, 0.18, 0.54]) g.box(-1.13, v, 0.54, 0.1, 0.15, 0.66, dark);
  for (const d of [-1, 1]) {
    g.box(0.98, d * 0.73, 1.43, 0.13, 0.12, 2.91, dark);
    g.box(-1.02, d * 0.73, 1.51, 0.13, 0.12, 2.84, motor);
  }
  g.box(0, 0, 2.91, 2.44, 1.83, 0.23, motor);
  g.beam(0.77, 0, 0.77, 1.32, 0, 2.02, 0.13, dark);
  g.axle(1.32, 0, 2.02, 0.09, 1.32, dark);
  for (const x of [-2.82, 0, 2.82, 5.64]) {
    f.box(x, 0, 0.47, 2.56, 1.81, 0.21, steel);
    for (const d of [-1, 1]) {
      f.axle(x + 0.83 * d, 0, 0.22, 0.15, 0.48, dark);
      f.box(x, d * 0.89, 0.91, 2.56, 0.11, 0.77, 0xe59424);
      f.box(x, d * 0.91, 1.94, 2.53, 0.08, 0.13, crate);
      for (const j of [-1.19, 1.19]) f.box(x + j, d * 0.87, 1.25, 0.14, 0.11, 1.55, rail);
      for (const j of [-0.56, 0.56]) {
        harvest(f, x + j, d * 0.41, 0.58, false);
        harvest(f, x + j, d * 0.41, 1.32, false);
        harvest(f, x + j, d * 0.41, 2.06);
      }
    }
  }
}

export function mikanRail(p, s, side) {
  upperRows(p.at(s, side * 41.27, -0.95));
  const f = p.at(s, side * centre, -0.95, Math.PI - side * bearing);
  const height = (x) => 7.94 + rise * x;
  const end = 22;
  f.beam(-end, 0, height(-end), end, 0, height(end), 0.19, steel, 0.18);
  f.beam(-end, 0, height(-end) - 0.14, end, 0, height(end) - 0.14, 0.14, rail, 0.12);
  for (let x = -21; x <= 21; x += 3) {
    const h = height(x);
    f.drum(x, 0, h / 2 - 0.58, 0.12, h + 0.84, rail);
    f.box(x, 0, h - 0.27, 0.42, 0.41, 0.22, dark);
    if (x > -6) f.beam(x, -side * 1.94, -0.46, x, 0, h - 0.51, 0.13, steel);
  }
  // At the top the track reaches a loading ledge above the high row.
  const dock = f.offset(19, -side * 3.26, height(19));
  dock.box(0, 0, -0.5 * (height(19) + 1.69), 7.12, 4.21, height(19) + 1.54, 0x8b826e);
  dock.box(0, 0, 0.05, 7.34, 4.33, 0.26, 0xc8bfab);
  for (let j = -2; j <= 2; j++) harvest(dock, j * 1.18, -side * 0.24, 0.21);
  // A small open sorting shelter leaves the rail side free for unloading.
  const back = -side * 1.91;
  for (const x of [-3.18, 3.18]) {
    dock.box(x, back, 1.61, 0.15, 0.15, 2.94, steel);
    dock.box(x, -back, 1.79, 0.15, 0.15, 3.27, steel);
    dock.beam(x, back, 1.94, x, -side * 0.81, 3.14, 0.14, steel);
  }
  for (const z of [0.72, 1.21]) dock.box(0, back, z, 6.38, 0.13, 0.12, rail);
  dock.beam(0, -side * 2.27, 3.08, 0, side * 2.27, 3.43, 7.46, 0x477b86, 0.23);
  dock.box(0, side * 2.24, 3.37, 7.48, 0.13, 0.29, 0xced4ca);
  p.moving(f, tractor, (node, time, a) => {
    // A gentle reversal keeps the end axles on the rail. Tilt around
    // the local axle before applying the heading of the orchard.
    const x = 13.85 * Math.sin(0.086 * time - 0.23);
    node.rotation.order = 'ZYX';
    node.rotation.y = -Math.atan(rise);
    node.position.set(a.x + a.c * x, a.y + a.s * x, a.z + height(x));
  });
}
