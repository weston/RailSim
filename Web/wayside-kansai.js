import { kyoto } from './wayside-kyoto.js';
import { block, siding, truss } from './wayside-rail.js';
import { grove, barn } from './wayside-farms.js';
import { houses } from './wayside-town.js';
import { palm, boats } from './wayside-coast.js';
import { ship } from './wayside-port.js';
import { inari, shrineGate, ujiBridge, matcha, deerPark, deer } from './wayside-nara.js';
import { portTower, sails, suma, akashi, ijokaku, whiteHeron } from './wayside-hyogo.js';

const silver = 0xc2cbd0,
  grey = 0x838886,
  blue = 0x155795,
  cream = 0xf1ead9,
  iron = 0x3e4b54,
  clay = 0xb4653b,
  dark = 0x192a35,
  wood = 0x9e6a42;

function sekigahara(p) {
  const side = -1;
  grove(p, side, 76, true);
  for (const d of [-1, 1]) {
    for (let j = 0; j < 10; j++) {
      const f = p.at(8 + 16 * j, d * 6.43);
      f.box(0, 0, -0.42, 16.32, 0.39, 0.33, iron);
      f.box(0, 0, -0.19, 16.32, 0.21, 0.19, silver);
      f.drum(0, 0, 0.36, 0.13, 1.83, 0x356b8e);
      f.drum(0, 0, 1.24, 0.24, 0.29, 0xf8a82c);
      const nozzle = f.offset(0, 0, 1.39, -d * 1.54);
      nozzle.beam(0, 0, 0, 0.36, 0, 0.27, 0.12, silver);
      p.plume(nozzle, -1.93, 1.24, 6.5);
      // Snow depth stakes beside the clearing pipe.
      if (j % 3 === 1)
        for (let i = 0; i < 7; i++)
          f.box(2, d * 0.61, i * 0.51 - 0.46, 0.24, 0.21, 0.52, i % 2 ? cream : 0xca4329);
    }
  }
  for (let i = 0; i < 6; i++) {
    const f = p.at(13 + i * 26, side * 34, -0.97);
    f.box(0, 0, 0, 24.8, 41, 0.26, i % 2 ? 0x8b9e48 : 0xa6a450);
    f.tree(-11, side * 23, 0, 10 + p.random() * 9, 0);
  }
}
function kilns(p, s, side) {
  const f = p.at(s, side * 37, -1, (side < 0 ? Math.PI : 0) - 0.17);
  for (let j = -1; j <= 1; j++) {
    const g = f.offset(j * 18, 0, 0);
    g.box(0, 0, 6.5, 17.87, 16, 13.3, clay);
    g.box(0, 0, 1.6, 18, 16.31, 3.53, 0x7d4536);
    for (const d of [-1, 1]) {
      g.beam(0, 9 * d, 13, 0, 0, 18.33, 18.4, iron, 0.51);
      for (let i = 0; i < 9; i++) g.box(0, 0, 13.29 + i * 0.54, 17.87, 16.83 - i * 1.87, 0.62, clay);
      for (let k = -2; k <= 2; k++) {
        for (const a of [4, 9]) g.box(k * 3.46, 8 * d, a, 2.41, 0.22, 3.68, dark);
        g.box(k * 3.46, 8.02 * d, 10, 2.57, 0.24, 0.16, cream);
      }
    }
    if (j) {
      for (let k = 0; k < 9; k++) {
        g.box(0, 0, 16.64 + k * 0.67, 10 - k * 0.68, 10 - k * 0.68, 0.79, iron);
      }
      g.drum(0, 0, 23.29, 2.09, 3.11, 0xe5d8a4);
      g.oval(0, 0, 25, 2.81, 2.81, 1.02, 0x43625c);
    }
  }
  f.drum(31, 0, 19, 2.35, 38, 0x954932);
  for (let j = 0; j < 3; j++) f.drum(31, 0, 36 + j, 2.47, 0.31, cream);
  p.plume(f.offset(31, 0, 38), 19, 4.8, 8);
  for (let i = -3; i <= 3; i++) {
    const a = f.offset(i * 7.56, 18, 0);
    a.drum(0, 0, 9.74, 3.62, 19.49, 0xc1babe);
    a.oval(0, 0, 19.52, 3.61, 3.61, 1.95, silver);
    for (let k = 0; k < 5; k++) a.drum(0, 0, k * 3.9, 3.73, 0.19, iron);
  }
}
function casks(p, s, side) {
  const f = p.at(s, side * 15, -1, side < 0 ? Math.PI : 0);
  barn(f.offset(0, 15, 0), 0x896048);
  // The casks sit on timber sleepers above the verge. The stack narrows
  // by one at each level, with the hoops resting on the pair below.
  f.box(0, 0, -0.24, 38.64, 4.2, 1.03, grey);
  for (const d of [-1, 1]) {
    f.box(0, 1.16 * d, 0.42, 38.54, 0.42, 0.3, 0x643e2c);
    f.box(18.89 * d, 0, 0.95, 0.38, 3.2, 0.89, iron);
  }
  for (let j = 0; j < 3; j++) {
    for (let k = j - 7; k <= 7; k++) {
      const x = (k - j * 0.5) * 2.51;
      const z = 1.68 + j * 2.03;
      f.axle(x, 0, z, 1.15, 2.23, wood);
      for (const d of [-1, 1]) {
        f.axle(x, 1.16 * d, z, 1.19, 0.21, iron);
        f.axle(x, 1.71 * d, z, 0.99, 1.05, wood);
        if (!p.compact) f.axle(x, d * 2.16, z, 1.01, 0.13, iron);
      }
      f.axle(x, -2.24, z, 0.85, 0.09, k % 2 ? 0xc0874c : 0xb87f45);
      if (!p.compact) f.axle(x, -2.31, z + 0.52, 0.08, 0.09, dark);
    }
  }
}

function osakaLoop(p) {
  houses(p, 1, true);
  for (let i = 0; i < 6; i++) {
    const f = p.at(13 + i * 26, -14, -0.96);
    f.box(0, 0, 1.72, 26.24, 5.41, 3.48, 0x6d6860);
    f.box(0, 0, 3.56, 26.31, 5.56, 0.26, silver);
    for (let j = -2; j <= 2; j++) f.box(j * 5, 0, 1.6, 3.2, 5.75, 2.91, dark);
  }
}
function harukas(p, s, side) {
  const f = p.at(s, side * 53, -1, -0.28);
  for (let i = 0; i < 3; i++) {
    const g = f.offset(i * 6, i * 5, 29 * i);
    const len = 69 - 15 * i,
      width = 55 - i * 11;
    // The window shader supplies the mullions. Form horizontal reveals
    // with actual courses through each of the three offset glazed volumes.
    g.floors(len, width, 9, 3, 0xabbfc7, 0x669ec1, 0.35);
    for (const d of [-1, 1])
      for (const k of [-1, 1])
        g.box(d * (len / 2 - 0.12), k * (width / 2 - 0.12), 13.6, 0.61, 0.61, 27.2, 0x284962);
    g.box(0, 0, 28, len + 0.4, width + 0.51, 1.95, 0x304b5f);
    g.box(0, 0, 29, len + 0.91, width + 0.94, 0.74, silver);
    if (i < 2) for (let k = -4; k < 5; k++) g.tree(k * len * 0.1, -width * 0.39, 29.11, 4, 1);
  }
}
function airportSpur(p, s) {
  const f = p.centre(s);
  // Allow the main line to bend back towards the 47 m canopy of
  // the Hineno branch, including on a saved 1.76 km return trip.
  const y = (x) => -29 - 0.00233 * (x + 98) ** 2;
  const z = (x) => -0.54 + (x + 98) * 0.044;
  for (let x = -98; x < 142; x += 8) {
    const a = y(x),
      b = y(x + 8);
    f.beam(x, a, z(x) - 0.65, x + 8, b, z(x + 8) - 0.65, 9, grey, 1.62);
    if ((x + 98) % 32 === 0) {
      f.box(x, a, (z(x) - 2.42) / 2, 3.05, 5, z(x) + 0.4, silver);
      f.box(x, a, z(x) - 1.39, 4.2, 9.5, 0.96, grey);
    }
    for (const d of [-1, 1]) {
      f.beam(x, a + d * 4.16, z(x) + 0.61, x + 8, b + d * 4.16, z(x + 8) + 0.61, 0.29, cream, 1.29);
      f.beam(x, a + d * 0.73, z(x) + 0.29, x + 8, b + d * 0.73, z(x + 8) + 0.29, 0.089, iron, 0.18);
      if ((x + 98) % 24 === 0) {
        f.box(x, a + 3.72 * d, z(x) + 3.8, 0.19, 0.19, 7.82, iron);
        f.box(x, a, z(x) + 7.61, 0.25, 7.65, 0.22, iron);
      }
    }
    f.beam(x, a, z(x) + 6.3, x + 8, b, z(x + 8) + 6.3, 0.05, iron);
  }
  // Carry the siding out of a covered platform and land the far
  // end of the viaduct on a tree-lined embankment.
  const hub = f.offset(-106, y(-98), -0.94);
  hub.box(0, 0, -0.71, 47, 13.41, 3.07, grey);
  for (const d of [-1, 1]) hub.box(0, d * 0.73, 0.81, 47, 0.15, 0.24, iron);
  hub.box(0, 0, 8.62, 47, 14, 0.73, iron);
  for (const d of [-1, 1]) {
    hub.box(0, d * 5.37, 1.1, 46, 2.2, 0.71, cream);
    hub.box(0, d * 5.37, 1.53, 46.1, 2.29, 0.16, 0xe2a938);
    for (let x = -22; x < 23; x += 7.4) hub.box(x, 5.61 * d, 4.16, 0.35, 0.42, 8.57, iron);
    hub.box(0, 6.81 * d, 8.06, 47, 0.4, 1.49, cream);
    hub.box(0, 7.09 * d, 8.19, 47, 0.25, 0.53, blue);
    hub.box(23.42, d * 4.83, 3.83, 0.69, 1.63, 8.41, silver);
  }
  hub.box(23.5, 0, 7.26, 0.97, 13.72, 2.4, blue);
  hub.box(-23, 0, 1.52, 0.61, 11.3, 2.4, grey);
  const h = f.offset(142, y(142), -1, -0.84);
  h.box(22, 0, 3.97, 48, 15, 8.38, grey);
  h.box(22, 0, 8.33, 48, 16, 1, 0x65753b);
  for (let i = 0; i < 27; i++) h.tree(p.random() * 29 + 5, p.random() * 12 - 6, 8, 15 + 8 * p.random(), 0);
  // The blue window band turns away on the Hineno branch. Each car
  // follows the curve on its own tangent.
  for (let i = -2; i <= 2; i++) {
    const x = 8 + i * 16.7;
    siding(f.offset(x, y(x), z(x) + 0.19, Math.atan(-0.00466 * (x + 98))), 1, blue);
  }
}
export function citrus(p) {
  // Orchard retaining courses rise away from the rail.
  for (const side of [-1, 1]) {
    for (let i = 0; i < 16; i++) {
      if (p.byRoad(5 + 10 * i, 6)) continue;
      const g = p.at(5 + 10 * i, side * 13, -0.98);
      for (let j = 0; j < 4; j++) {
        const f = g.offset(0, side * j * 7, j * 1.41);
        f.box(0, 0, -0.08 - j * 0.71, 10.72, 7.09, 0.48 + j * 1.4, j % 2 ? 0x879252 : 0x707d3b);
        f.box(0, -side * 3.41, -0.62, 10.41, 0.23, 1.47, 0x878370);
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
function mikanHut(p, s, side) {
  const f = p.at(s, side * 54, -1);
  barn(f, 0xab5b2f);
  for (const d of [-1, 1]) palm(f.offset(d * 17, 0, 0), 14);
}

export const kansaiAreas = {
  kyoto,
  sekigahara,
  yamazaki(p) {
    grove(p, -1, 71, true);
    grove(p, 1, 51);
  },
  yodo: (p) => truss(p, 0x547b78),
  osakaLoop,
  deerPark,
  inari,
  matcha,
  branch(p) {
    houses(p, 1, true);
    grove(p, -1, 98);
    for (let i = 0; i < 4; i++) block(p.at(20 + 40 * i, -122, -1), 26, 14, 2 + (i % 2), cream);
  },
  citrus,
  blueSpan: (p) => truss(p, blue, true),
  portApproach(p) {
    suma(p, true);
    grove(p, -1, 95);
    for (let i = 0; i < 16; i++) {
      const f = p.at(5 + 10 * i, -16, -0.94);
      f.box(0, 0, 0.06, 10.5, 4, 0.13, 0xd0b595);
      for (const side of [-1, 1]) f.box(0, side * 3.55, 0.5, 9.82, 1.94, 0.95, 0x597641);
      if (i % 3 === 0) {
        f.box(0, 0, 0.54, 4, 1.01, 0.79, 0x946345);
        f.box(0, -0.54, 0.98, 4, 0.16, 1.1, 0x935731);
      }
      if (i % 2) f.tree(0, -(25 + p.random() * 11), 0, 8, 1);
    }
    for (let i = 0; i < 4; i++) block(p.at(20 + i * 40, -72, -1), 28, 17, 4 + (i % 2));
  },
  kobeQuay(p) {
    suma(p, true);
  },
  suma,
  heron(p) {
    grove(p, -1, 84);
    grove(p, 1, 51);
  },
};
export const kansaiSights = {
  kilns,
  casks,
  harukas,
  deer,
  shrineGate,
  ujiBridge,
  airportSpur,
  mikanHut,
  fishingSkiff: boats,
  dryingHouse(p, s, side) {
    barn(p.at(s, side * 60, -1), 0x52796a);
  },
  kobeFerry(p, s, side) {
    ship(p.water(s, side * 68, -0.33));
  },
  portTower,
  sails,
  akashi,
  ijokaku,
  whiteHeron,
};
