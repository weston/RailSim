// A two-deck sightseeing catamaran on the inland side of Lake
// Hamana. The two bows leave separate wakes under the open deck.
import { lit } from './wayside-light.js';

const white = 0xfff9e8,
  stripe = 0xd62f3d,
  navy = 0x175192,
  foam = 0xcfe6df,
  panes = lit(0x203e51, 0.41, 0xffd276);

function hibiscus(f) {
  for (const side of [-1, 1]) {
    const y = 3.04 * side;
    f.box(-1.61, y, 0.43, 23.28, 2.12, 2.07, white);
    f.oval(9.68, y, 0.54, 4.09, 1.08, 0.95, white);
    f.box(-1.49, y, 0.51, 23.11, 2.18, 0.25, stripe);
    f.oval(-17.12, y, 0.07, 8.49, 1.28, 0.17, foam);
    for (let i = 0; i < 3; i++) {
      const x = 8 - i * 10;
      f.beam(x, y + side * (1 + i * 2), 0.14, x - 10, y + side * (3 + i * 2), 0.09, 0.82, foam, 0.14);
    }
  }
  f.box(-0.36, 0, 1.87, 25.76, 8.36, 0.92, white);
  f.box(0.46, 0, 2.53, 21.28, 7.59, 0.45, navy);
  f.box(0.46, 0, 3.51, 21.06, 7.42, 1.51, panes);
  f.box(-0.31, 0, 4.52, 25.57, 8.23, 0.52, white);
  f.box(-0.29, 0, 4.92, 25.41, 8.16, 0.35, navy);
  f.box(8.32, 0, 5.67, 5.44, 6.49, 1.18, white);
  f.box(8.32, 0, 6.94, 5.44, 6.43, 1.38, panes);
  f.box(8.31, 0, 7.74, 5.75, 6.96, 0.26, white);
  for (const side of [-1, 1]) {
    for (let j = -5; j <= 5; j++)
      f.box(0.42 + j * 2.07, side * 3.66, 3.5, 0.16, 0.22, 1.51, white);
    // The paired red frames run diagonally through both decks.
    for (const x of [-8.87, 7.63])
      f.beam(x + 1.48, side * 4.11, 2.17, x - 1.86, side * 4.11, 7.56, 0.42, stripe, 0.77);
    f.box(-3.58, side * 3.81, 5.69, 17.66, 0.11, 0.11, white);
    f.box(-3.58, side * 3.81, 6.18, 17.66, 0.13, 0.13, white);
    for (let j = 0; j <= 7; j++) {
      const x = -12.21 + j * 2.44;
      f.box(x, side * 3.81, 5.67, 0.11, 0.11, 1.19, white);
      f.box(x, side * 2, 5.46, 0.78, 2.2, 0.78, navy);
    }
    for (const x of [-10.76, -2.59, 5.51]) f.box(x, side * 3.51, 6.23, 0.18, 0.18, 2.29, white);
  }
  f.box(-2.67, 0, 7.51, 16.86, 7.59, 0.27, white);
  f.box(7.56, 0, 8.72, 0.19, 0.19, 1.78, navy);
  f.box(7.56, 0, 9.49, 0.24, 1.73, 0.26, white);
  f.box(7.56, 0, 9.85, 0.31, 0.31, 0.48, lit(0xff4131, 1.51));
}

export function lakeCruise(p, s) {
  sail(p, s, p.water(s, -39, 0.81), hibiscus);
}

// Keep both wakes in their channels on every ticket. Locating the
// boat by distance also keeps a resumed crossing in sync.
export function sail(p, s, anchor, build) {
  const event = p.travel(s);
  p.moving(anchor, build, (node, time, f, position = event) => {
    const along = 21 * Math.tanh((position - event + 63) / 142);
    node.position.set(f.x + f.c * along, f.y + f.s * along, f.z + 0.046 * Math.sin(time * 1.58));
  });
}
