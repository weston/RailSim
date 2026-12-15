import { feedingGround } from './wayside-cranes.js';
import { lit } from './wayside-light.js';

const bark = 0x503327,
  plank = 0x975a32,
  ochre = 0xd98a33,
  snow = 0xe9f1f8,
  glass = lit(0x294455, 0.8, 0xffb55a);

// The one-room log station faces the feeding ground. A white gable,
// an amber double door and two ends of a snow-laden roof are visible
// from quite different angles on the way in and the way back.
function shelter(f) {
  const ridge = f.offset(0, 0, 0, Math.PI / 2);
  f.box(0, 0, -1, 7.18, 4.84, 2.42, 0x9b9690);
  f.box(0, 0, 1.71, 6.84, 4.54, 3.03, bark);
  for (const side of [-1, 1]) {
    for (let i = 0; i < 13; i++) {
      const z = 0.33 + i * 0.226;
      const timber = i % 3 ? 0x603c2f : 0x6e4836;
      ridge.axle(side * 2.31, 0, z, 0.133, 7.47, timber);
      f.axle(side * 3.39, 0, z + 0.09, 0.134, 5.26, timber);
    }
    // Recessed panes in a projecting timber frame on each end wall.
    f.box(side * 3.56, 0, 1.7, 0.18, 1.86, 1.59, plank);
    for (const pane of [-1, 1]) f.box(side * 3.665, pane * 0.42, 1.7, 0.083, 0.74, 1.31, glass);
    f.box(side * 3.68, 0, 0.93, 0.38, 2.05, 0.085, snow);
  }
  ridge.solid('attic', 0, 0, 4.16, 4.68, 6.98, 2.03, 0xf0e9d7);
  for (const side of [-1, 1]) {
    f.beam(0, 0, 5.22, side * 4.21, 0, 2.86, 6.5, bark, 0.25);
    f.beam(0, 0, 5.46, side * 4.23, 0, 3.09, 6.51, snow, 0.18);
    f.axle(side * 4.18, 0, 3.1, 0.13, 6.57, snow);
    for (const end of [-1, 1]) {
      const y = 2.365 * end;
      f.box(0, y, 3.13, 7.17, 0.21, 0.24, bark);
      f.box(0, y, 4.13, 0.17, 0.16, 2.06, bark);
      const x = side * 1.28;
      f.box(x, y, 3.77, 0.13, 0.15, 1.24, bark);
      f.beam(0, y, 3.17, x, y, 4.36, 0.16, bark, 0.14);
      f.beam(x, y, 3.17, x * 1.64, y, 3.86, 0.16, bark, 0.12);
    }
  }
  f.axle(0, 0, 5.47, 0.125, 6.58, snow);
  f.box(-1.44, 2.44, 0.04, 2.73, 1.43, 0.36, 0x979693);
  f.box(-1.44, 2.5, 1.34, 2.18, 0.22, 2.31, plank);
  for (const side of [-1, 1]) {
    const x = -1.44 + side * 0.474;
    f.box(x, 2.63, 1.32, 0.91, 0.103, 2.16, ochre);
    f.box(x, 2.696, 1.65, 0.68, 0.072, 1.13, glass);
    f.box(x - side * 0.36, 2.75, 1.12, 0.067, 0.094, 0.31, 0xe9d8a3);
  }
  f.box(1.8, 2.48, 1.39, 1.62, 0.26, 2.33, plank);
  f.box(1.8, 2.625, 1.77, 1.23, 0.091, 1.21, glass);
  // A crane in relief on the waiting room's wooden lintel.
  f.box(-1.29, 2.58, 3.27, 2.93, 0.16, 0.52, plank);
  f.oval(-1.19, 2.69, 3.25, 0.35, 0.057, 0.094, snow);
  f.beam(-1.51, 2.69, 3.23, -2.15, 2.69, 3.32, 0.046, snow, 0.056);
  f.beam(-1.11, 2.69, 3.26, -0.54, 2.69, 3.58, 0.073, snow, 0.14);
  f.beam(-1.22, 2.69, 3.24, -0.61, 2.69, 3.01, 0.073, snow, 0.12);
  f.box(-1.44, 2.59, 2.73, 1.16, 0.18, 0.145, lit(0xffebcb, 1.8, 0xffce6e));
}

// The station once flew a yellow flag when the cranes came to feed.
// Hang it beside the waiting room, well back from the edge of the platform.
export function kayanuma(p, s) {
  shelter(p.at(s, -8.71, 0.72));
  // A folded cloth presents a sliver of yellow from either side as
  // the cab passes the post. Keep it below the height of the lamps.
  const pole = p.at(s + 5.3, -5.39, 0.73);
  pole.drum(0, 0, 1.91, 0.065, 4.07, 0x69584c);
  pole.oval(0, 0, 3.98, 0.091, 0.091, 0.094, ochre);
  const folds = [[0, 0], [0.11, 0.39], [0.04, 0.68], [0.18, 1.12], [0.53, 1.41]];
  for (let i = 1; i < folds.length; i++) {
    const [x, y] = folds[i - 1],
      [u, v] = folds[i];
    pole.beam(x, y, 3.36 - y * 0.12, u, v, 3.36 - v * 0.12, 0.037, 0xf6bd13, 0.87);
  }
  for (const side of [-1, 1]) {
    const g = p.at(s + (side < 0 ? -23 : 19), -5.07, 0.71);
    g.drum(0, 0, 2.08, 0.087, 4.33, 0x655242);
    g.drum(0, 0, 0.31, 0.137, 0.74, 0x5c6461);
    g.drum(0, 0, 1.45, 0.092, 0.48, 0xf0ece0);
    g.drum(0, 0, 1.47, 0.094, 0.16, 0xc84a2d);
    g.beam(0, 0, 4.04, 0, 1.12, 4.29, 0.088, bark);
    g.box(0, 1.18, 4.27, 0.52, 0.91, 0.16, 0x706a63);
    g.box(0, 1.18, 4.16, 0.38, 0.79, 0.1, lit(0xfffdf0, 1.44, 0xffc981));
    g.box(0, 1.18, 4.38, 0.55, 0.94, 0.093, snow);
    for (let i = 0; i < 7; i++) {
      const bank = p.at(s + side * (5.5 + i * 4.33), -6.6, 0.74);
      bank.oval(0, 0, 0, 2.81, 1.16, 0.32 + (i % 3) * 0.12, snow);
    }
  }
  feedingGround(p, s);
}
