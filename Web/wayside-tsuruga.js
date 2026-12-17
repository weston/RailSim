// The inspection shops south of Tsuruga. Bring the far side of the
// terminus into the short approach and compress the 500 m building.
import * as T from 'three';
import { depot, block } from './wayside-rail.js';

const ivory = 0xf3f1e9,
  blue = 0x125398,
  copper = 0xb75a2a,
  pane = 0x122a41,
  grey = 0x798591,
  aluminium = 0xc1c9cf;

// A stationary inspection set under the high doors. Face the tunnel
// exit. The pilot and the cab taper separately above the bogie.
function cab(f) {
  for (const [x, length, windowStart, count] of [
    [1, 23, -4.56, 10],
    [20.8, 16, 14.82, 9],
  ]) {
    f.box(x, 0, 2.34, length, 3.38, 3.46, ivory);
    f.box(x, 0, 3.99, length + 0.06, 3.4, 0.52, blue);
    f.box(x, 0, 3.63, length + 0.08, 3.48, 0.27, copper);
    f.box(x, 0, 1.71, length + 0.08, 3.43, 0.18, blue);
    f.box(x, 0, 1.48, length + 0.08, 3.43, 0.19, copper);
    for (let j = 0; j < count; j++) f.box(windowStart + j * 1.52, 0, 2.78, 0.85, 3.44, 1, pane);
  }
  f.box(-7.1, 0, 2.45, 1.19, 3.46, 2.55, aluminium);
  f.box(-7.1, 0, 2.86, 0.79, 3.5, 0.91, pane);
  for (const x of [-8, 8, 16, 26]) {
    f.box(x, 0, 0.65, 3.76, 2.68, 0.67, 0x393b3e);
    for (const d of [-1, 1]) f.axle(x + d * 1.09, 0, 0.43, 0.43, 3.04, 0x252938);
  }
  f.solid('nose', 0, 0, 0, 1, 1, 1, 0xffffff);
  for (const d of [-1, 1]) f.oval(-18.4, 0.87 * d, 2.13, 0.64, 0.27, 0.19, 0xffebb7);
}

// Follow the cross sections from the tip to the cab door. Colour the
// shell itself so the bands and windscreen follow the taper at any LOD.
export function inspectionCab() {
  const rings = [
    // distance, half-width, floor, copper shoulder, roof
    [-20.7, 0, 1.54, 1.62, 1.72],
    [-20.52, 0.61, 1.15, 1.66, 2.04],
    [-19.67, 1.05, 0.84, 1.85, 2.32],
    [-17.2, 1.38, 0.64, 2.13, 2.79],
    [-15.18, 1.53, 0.61, 2.64, 3.28],
    [-13.25, 1.648, 0.61, 3.26, 4.04],
    [-11.71, 1.68, 0.61, 3.75, 4.25],
    [-10.41, 1.69, 0.61, 3.75, 4.25],
  ];
  const positions = [],
    colors = [],
    indices = [],
    tint = new T.Color();
  for (const side of [-1, 1]) {
    let previous;
    for (const [x, width, base, shoulder, roof] of rings) {
      const h = shoulder - base,
        w = side * width;
      const section = [
        [x, 0, base],
        [x, 0.76 * w, base],
        [x, 0.96 * w, base + 0.17 * h],
        [x, w, base + 0.25 * h],
        [x, w, base + 0.31 * h],
        [x, w, base + 0.38 * h],
        [x, w, shoulder - 0.08 * h],
        [x, 0.96 * w, shoulder],
        [x, 0.82 * w, roof - 0.36 * (roof - shoulder)],
        [x, 0.62 * w, roof - 0.1 * (roof - shoulder)],
        [x, 0, roof],
      ];
      const glass = x > -15 && x < -11 ? pane : blue;
      const bands = [ivory, ivory, ivory, copper, blue, ivory, copper, blue, glass, glass];
      if (previous)
        bands.forEach((color, j) => {
          const i = positions.length / 3;
          positions.push(...previous[j], ...previous[j + 1], ...section[j + 1], ...section[j]);
          tint.setHex(color);
          for (let k = 0; k < 4; k++) tint.toArray(colors, colors.length);
          if (side > 0) indices.push(i, i + 1, i + 2, i, i + 2, i + 3);
          else indices.push(i, i + 2, i + 1, i, i + 3, i + 2);
        });
      previous = section;
    }
  }
  const mesh = new T.BufferGeometry();
  mesh.setIndex(indices);
  mesh.setAttribute('position', new T.Float32BufferAttribute(positions, 3));
  mesh.setAttribute('color', new T.Float32BufferAttribute(colors, 3));
  mesh.computeVertexNormals();
  return mesh;
}

function shop(f, start, finish) {
  const mid = (finish + start) / 2,
    length = finish - start;
  for (const d of [-1, 1]) {
    const e = f.offset(mid, d * 18, 0);
    e.box(0, 0, 2.1, length, 0.6, 5.72, aluminium);
    e.windows(0, 0, 5.82, length, 0.6, 1.72, pane);
    e.box(0, 0, 8.86, length, 0.6, 4.36, ivory);
    e.box(0, 0, 11.38, length, 0.71, 0.83, grey);
    for (let x = start + 5; x < finish; x += 9.2) f.box(x, d * 18.39, 5.47, 0.36, 0.38, 12.21, grey);
    f.beam(mid, 0, 12.91, mid, d * 19.35, 11.81, length + 1.23, ivory, 0.5);
  }
  // The near side stays open to reveal the inspection train.
  f.box(finish, 0, 5.33, 0.79, 36, 12.39, 0x3e4850);
  f.box(start, 0, 10.35, 1.4, 36.4, 3.9, ivory);
  for (const y of [-17.8, -6, 6, 17.8]) {
    f.box(start, y, 4.46, 1.63, 1.62, 10.83, grey);
    f.box(start - 0.87, y, 4.73, 0.47, 1.8, 7.63, blue);
    f.box(start - 1.09, y, 8.29, 0.5, 1.01, 0.42, 0xffcb42);
    // Project the gallery past the end of the glazing. A flush end
    // puts their faces in the same plane beside the station platform.
    f.box(mid, y, 5.42, length + 0.18, 2.2, 0.41, grey);
    for (const d of [-1, 1]) f.box(mid, y + d * 1.02, 6.71, length, 0.08, 0.16, 0xf3ad22);
    for (let x = start + 3; x < finish; x += 4) f.box(x, y, 6.12, 0.12, 0.12, 1.31, aluminium);
  }
  for (let x = start + 6; x < finish; x += 11) f.box(x, 0, 10, 0.72, 36, 0.86, grey);
}
export function tsurugaYard(p, id, sections) {
  depot(p, id, sections);
  const first = sections[id - 1] !== sections[id];
  const f = p.at(80, -26.6, -0.94);
  f.box(0, 0, -0.81, 146, 37.5, 3.51, 0x727479);
  for (const y of [-12, 0, 12]) {
    for (const d of [-1, 1]) f.box(0, y + 0.75 * d, 1.09, 144, 0.19, 0.31, aluminium);
    f.box(-71.6, y, 1.64, 0.77, 3.34, 1.41, grey);
    f.box(-72, y, 1.98, 0.24, 3.36, 0.41, 0xf3a63e);
    f.box(-72.06, y, 2.31, 0.19, 1.52, 0.28, 0xd13626);
  }
  if (first) {
    // Leave room between the tunnel mouth and the noses, even on the
    // shortest ticket. They come into view as the cab clears the portal.
    cab(f.offset(27, 12, 1.23));
    cab(f.offset(36, 0, 1.23));
  }
  shop(f, first ? 39 : -64, 68);
  // The longer twin-roofed hall stands behind the short servicing bays.
  f.box(0, -33, 5.92, 141, 26, 15.2, ivory);
  f.windows(0, -19.94, 8.24, 140.62, 0.27, 3.92, pane);
  f.box(0, -19.88, 12.21, 141, 0.44, 1.22, grey);
  for (const d of [-1, 1]) f.beam(0, -33, 15.64, 0, -33 + 14 * d, 13.69, 143, ivory, 0.45);
  for (let x = -69; x < 71; x += 11) f.box(x, -19.45, 6.89, 0.53, 0.52, 14.13, aluminium);
  for (let j = 0; j < 4; j++) {
    const a = p.at(20 + j * 40, -93, -1.32);
    block(a, 32, 18, 3, ivory);
    a.tree(12, 14, 0, 8.4, 0);
    a.tree(-9, 15, 0, 11.6, 0);
  }
}
