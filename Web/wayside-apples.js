import { pickup } from './wayside-traffic.js';
import { lit } from './wayside-light.js';

const pine = 0xdaa266,
  cedar = 0xaa6735,
  sky = 0xc3d3dd,
  iron = 0x486478;

// Wooden field boxes stacked on a low pallet. Only the top layers
// need individual apples. The undersides stay in the shared box batch.
function bins(f, columns, layers) {
  f.box(0, 0, 0.09, columns * 0.84, 1.18, 0.19, cedar);
  for (let col = 0; col < columns; col++) {
    const x = (col - (columns - 1) / 2) * 0.84;
    for (let j = 0; j < layers; j++) {
      const h = 0.38 + j * 0.42;
      f.box(x, 0, h, 0.79, 1.1, 0.39, (j + col) % 2 ? pine : 0xe3b276);
      for (const d of [-1, 1]) f.box(x, 0.547 * d, h + 0.051, 0.33, 0.049, 0.087, cedar);
    }
    const h = layers * 0.42 + 0.17;
    for (let i = -1; i <= 1; i++)
      for (const d of [-1, 1])
        for (const y of [0.142, 0.411])
          f.oval(x + 0.25 * i, d * y, h, 0.123, 0.126, 0.136, i ? 0xcf1920 : 0xf04420);
  }
}

function ladder(f) {
  f.beam(-0.94, 0, 0, 0, 0, 3.91, 0.074, iron);
  for (const sign of [-1, 1]) f.beam(1, sign * 0.57, 0, 0, sign * 0.35, 3.91, 0.089, sky);
  for (let i = 1; i <= 11; i++) f.box(1 - i / 11, 0, i * 0.355, 0.18, 1.15 - 0.04 * i, 0.092, sky);
}

// A break in the rows opens onto a packing yard. The near ladders
// and collection truck remain at the orchard edge on the way back.
export function appleBarn(p, s, side) {
  const f = p.at(s, side * 28, -1, -0.18);
  const roof = 0x476f8c;
  f.box(0, 0, 3.44, 26, 13, 7, 0xe7dfc9);
  for (const d of [-1, 1]) {
    f.beam(0, 7.43 * d, 6.9, 0, 0, 9.76, 28, roof, 0.45);
    for (let j = 0; j < 6; j++) f.box(13 * d, 0, 7.06 + j * 0.44, 0.115, 12.86 - 2.11 * j, 0.56, 0xd9cdb9);
    f.box(13.06 * d, 0, 2.23, 0.16, 8, 4.57, iron);
    f.box(13.16 * d, 0, 3.91, 0.14, 7.93, 1.14, sky);
    f.box(13.18 * d, 0, 5.31, 0.16, 9.78, 0.95, lit(iron, 0.36, 0xffd576));
    bins(f.offset(d * 14, 1, 0, Math.PI / 2), 3, 5);
  }
  // A low eave shades the sorting tables and stacked boxes. Leave
  // the end doors open for the little farm truck.
  f.beam(0, 6.37, 5.13, 0, 10.91, 4.33, 27.13, roof, 0.19);
  for (let j = -2; j <= 2; j++) f.box(6.44 * j, 10.55, 2.15, 0.24, 0.24, 4.41, iron);
  for (const j of [-9.62, -3.22, 3.22, 9.62]) {
    f.box(j, 6.54, 2.02, 5.84, 0.14, 4.07, 0x393639);
    bins(f.offset(j, 7.83, 0), 4, 5);
  }
  pickup(p.at(s - 11, side * 11.89, -1, 0.52), 'apples');
  // A second collection point in the opposite row stays visible past
  // the E5's left windscreen pillar on the return from Aomori.
  const stand = p.at(s + 12, -side * 10.25, -1);
  pickup(stand.offset(0, 0, 0, Math.PI), 'apples');
  // Sorting shade over the packed bins, open on the side of the lane.
  const shed = stand.offset(5.86, 0, 0);
  for (const x of [-3.61, 3.61]) {
    shed.box(x, -1.38, 1.77, 0.15, 0.15, 3.59, iron);
    shed.box(x, 1.38, 1.59, 0.15, 0.15, 3.17, iron);
    shed.beam(x, 1.38, 2.09, x, 0.1, 3.27, 0.13, iron);
  }
  shed.beam(0, -1.72, 3.61, 0, 1.72, 3.09, 8.47, roof, 0.19);
  shed.box(0, -1.72, 3.5, 8.51, 0.1, 0.32, sky);
  bins(stand.offset(5, 0.32, 0), 4, 5);
  bins(stand.offset(8.21, -0.18, 0, -0.16), 3, 4);
  ladder(stand.offset(11.73, 0.13, 0, Math.PI));
  bins(stand.offset(-6.27, 0.2, 0, 0.17), 5, 4);
  for (const d of [-1, 1]) {
    const edge = p.at(s + 27 * d, side * 12.64, -1);
    ladder(edge.offset(5 * d, 0, 0, d > 0 ? Math.PI : 0));
    bins(edge, 4, 4);
    bins(edge.offset(-3.51 * d, 0.5, 0, 0.4), 3, 2);
    edge.drum(-2.24 * d, 1.7, 0.39, 0.45, 0.79, 0x168abd);
  }
}
