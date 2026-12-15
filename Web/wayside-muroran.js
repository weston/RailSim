import { lit } from './wayside-light.js';
import { crane } from './wayside-port.js';

// A compressed view down the industrial harbour from the Hokuto.
// The left-hand quay, bridge and headland share one waterline. Keep
// the far anchorage near the quay as the line sweeps into the tunnel.
export function hakucho(p, s, side) {
  const f = p.water(s, side * 43, Math.PI / 2 + 0.73);
  const wharf = 0x909696,
    road = 0x63696b,
    pale = 0xdfefed;
  const wire = lit(pale, 0.51, 0xd3eaff),
    pearl = lit(pale, 2, 0xecffff);
  const white = lit(pale, 0.73, 0xe8f7ff),
    red = lit(0xce4246, 2.2, 0xff2211);
  f.box(23, 0, 1.13, 62, 76, 9.65, wharf);
  f.box(23, 0, 5.98, 62.38, 76.38, 0.27, road);
  crane(f.offset(34, 24, 6.1, Math.PI / 2), 0x1479a7);
  for (let j = 0; j < 3; j++) {
    f.drum(14 + j * 13, -24, 10.1, 5.64, 8.3, lit(0xb2b5ad, 0.24, 0xffb34b));
    f.drum(14 + j * 13, -24, 14.2, 5.72, 0.37, white);
  }
  // Corner fenders and service pipes along the edge of the tank farm.
  for (const y of [-38, 38]) {
    for (let x = -5; x < 53; x += 8) {
      f.box(x, y, 2.53, 0.81, 0.96, 6.03, 0x343946);
      f.drum(x, y * 0.96, 6.24, 0.51, 0.63, 0x343946);
    }
  }
  for (const z of [8.13, 10.72, 13.11])
    for (let j = 0; j < 3; j++) f.drum(14 + j * 13, -24, z, 5.71, 0.16, 0x676f75);
  for (const z of [7.27, 7.99]) f.box(24, -31, z, 48, 0.54, 0.56, lit(0x9f6545, 0.21, 0xffaf66));
  for (let x = 1; x < 48; x += 6) f.box(x, -31, 6.57, 0.32, 0.98, 1.33, wharf);

  // Breakwater, hillside and the opposite anchor block.
  f.solid('rocky', 379, 4, -1, 96, 103, 37, 0xffffff);
  // A headland beyond the main cables keeps the white tower clear of the sky.
  f.solid('rocky', 302, 65, -1, 104, 48, 109, 0xffffff);
  f.box(331, 0, 3.4, 54, 35, 13.62, wharf);
  f.box(317, 0, 10.31, 27, 34, 0.41, road);
  f.box(334, 0, 13.52, 9, 18, 7, wharf);
  f.box(329, 0, 12.41, 1.17, 11, 4.24, 0x273240);
  const deck = 12.5,
    mid = 183,
    half = 73;
  f.beam(1, 0, 5.85, 90, 0, deck, 9.86, road, 1.47);
  f.box(mid, 0, deck, 186, 9.86, 1.47, road);
  f.beam(276, 0, deck, 329, 0, 9.97, 9.86, road, 1.47);
  for (const x of [63, 86, 281, 302]) {
    const height = x < 90 ? 5.85 + ((deck - 5.85) * (x - 1)) / 89 : deck - ((deck - 9.97) * (x - 276)) / 53;
    f.box(x, 0, (height - 3.1) / 2, 2.31, 7.76, height + 0.9, wharf);
    f.box(x, 0, height - 1.19, 3.73, 10.23, 1.12, wharf);
  }
  for (const d of [-1, 1]) {
    const x = mid + d * half;
    f.drum(x, 0, 1.33, 10.18, 4.41, wharf);
    f.drum(x, 0, 4.07, 7.19, 2.06, road);
    for (const z of [10.48, 24.8, 35.61]) f.box(x, 0, z, 2.37, 11.7, 1.33, white);
    for (const y of [-5.57, 5.57]) {
      f.box(x, y, 20.69, 3.51, 2.46, 31.68, white);
      f.box(x, y, 36.86, 1, 0.83, 0.82, red);
      f.beam(x, y, 35.42, x, -y, 30.16, 0.56, white);
    }
  }
  // Suspended centre span and a pair of shorter backstays. The tiny
  // white points along both cables are visible in the evening harbour.
  const h = (x) => 14.87 + 21 * ((x - mid) / half) ** 2;
  for (const y of [-5, 5]) {
    f.box(mid, y, deck + 0.86, 186, 0.53, 1.24, wire);
    f.beam(1, y, 6.7, 90, y, deck + 0.86, 0.53, wire, 1.24);
    f.beam(276, y, deck + 0.86, 329, y, 10.83, 0.53, wire, 1.24);
    for (let j = 0; j <= 24; j++) {
      const dx = half / 12,
        x = mid + (j - 12) * dx,
        z = h(x);
      if (j < 24) f.beam(x, y, z, x + dx, y, h(x + dx), 0.72, wire);
      f.box(x, y, z, 0.82, 0.79, 0.82, pearl);
      if (j && j < 24) f.box(x, y, (deck + z) / 2, 0.34, 0.29, z - deck, wire);
    }
    for (const d of [-1, 1]) {
      const x = mid + d * half;
      f.beam(x, y, h(x), x + d * 62, y, 11.4, 0.72, wire);
      for (let j = 1; j < 10; j++) {
        const z = h(x) + ((11.4 - h(x)) * j) / 10;
        f.box(x + d * 6.2 * j, y, z, 0.86, 0.79, 0.86, pearl);
      }
    }
  }
}
