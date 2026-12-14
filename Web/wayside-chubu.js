import { lit } from './wayside-light.js';
import { grove, produce, barn } from './wayside-farms.js';
import { moat, uzumi } from './wayside-moat.js';
import { block } from './wayside-rail.js';
import { regatta, palm } from './wayside-coast.js';
import { greenhouse } from './wayside-country.js';
import { house } from './wayside-town.js';
import { gate } from './wayside-historic.js';
import {
  kurobe,
  ropeway,
  brickArches,
  switchback,
  terraces,
  paddyHut,
  timberWalk,
  granite,
  rapids,
} from './wayside-mountain.js';
import { stationCourt, tsuzumi, crowCastle } from './wayside-plaza.js';
import { dinosaurPark, longNeck, raptor, fukuisaurus } from './wayside-fukui.js';

const white = 0xf6f1dc,
  iron = 0x485057,
  view = 0x203349,
  yellow = 0xe9a039;

function larches(p) {
  const r = p.random;
  for (const side of [-1, 1]) {
    for (let i = 0; i < 28; i++) {
      const f = p.at(3 + i * 5.69, side * (8 + r() * 5), -1);
      f.tree(0, 0, 0, 10 + r() * 10, 0, i % 4 === 0 ? 2 : 4);
      f.tree(0.9, side * 1.9, 0, 3 + r() * 4, 2, 2);
    }
    grove(p, side, 71, true);
  }
}

function mountainHotel(p, s, side) {
  const f = p.at(s, side * 37, -1, 0.22);
  block(f, 47, 19, 4, 0xc49d6f);
  for (const d of [-1, 1]) {
    f.beam(0, d * 10.91, 13.6, 0, 0, 18.9, 50, 0x963127, 0.67);
    for (let j = -3; j <= 3; j++) f.box(j * 6.91, d * 9.72, 7.33, 0.55, 0.64, 14.82, 0x6f4e36);
  }
  f.box(0, 0, 18.81, 12.42, 8.57, 4.63, white);
  f.box(0, 0, 20.9, 15.11, 10.61, 1.3, iron);
}
function farmstead(p, s, side) {
  const f = p.at(s, side * 65, -1, (side < 0 ? Math.PI : 0) - 0.31);
  for (let j = 0; j < 14; j++) f.tree(j * 2.7 - 17, 10, 0, 18 + p.random() * 4, 0);
  for (const d of [-1, 1]) {
    for (let i = 0; i < 6; i++) f.tree(d * 19, 8 - i * 3, 0, 13 + p.random() * 5, 0);
    house(f.offset(8.04 * d, -1, 0), p.random);
  }
}

export function waterGate(p, s, side) {
  const f = p.water(s, side * 39, (side < 0 ? Math.PI : 0) - side * 0.69);
  gate(f, 2.18, lit(0xe04120, 0.2, 0xff5728));
  for (let j = -3; j <= 3; j++) {
    const g = f.offset(j * 3.25, -7, 0);
    g.drum(0, 0, 0.84, 0.099, 1.93, iron);
    g.oval(0, 0, 1.84, 0.31, 0.31, 0.34, lit(white, 1.36, 0xffc886));
  }
}
export function rafts(p, s, side) {
  for (let k = 0; k < 4; k++) {
    const f = p.water(s, side * (39 + k * 17), 0.19);
    for (let j = -6; j <= 6; j++) {
      for (const d of [-1, 1]) {
        f.drum(j * 3.13, 4.36 * d, 1.23, 0.13, 3.19, 0x705537);
        f.box(j * 3.13, 4.36 * d, 0.53, 1.68, 0.78, 0.66, iron);
      }
      f.box(j * 3.13, 0, 0.91, 0.18, 9.62, 0.18, 0xc6b490);
    }
    for (const d of [-1, 1]) f.box(0, 4.36 * d, 0.89, 39, 0.21, 0.27, 0xc1a276);
  }
}
function geyser(p, s, side) {
  const f = p.water(s, side * 31);
  f.oval(0, 0, 0.13, 7.78, 6.26, 1.37, 0x857868);
  for (let j = 0; j < 3; j++) {
    p.moving(
      f.offset(j - 1, 0, 0.57),
      (g) => {
        for (let i = 0; i < 10; i++) {
          const a = i * 2.4;
          g.beam(
            0,
            0,
            0,
            i * 0.29 * Math.cos(a),
            i * 0.29 * Math.sin(a),
            9 + Math.cos(i) * 4,
            0.33,
            i % 2 ? 0xd8edfa : white,
            0.41,
          );
          g.oval(
            i * 0.29 * Math.cos(a),
            i * 0.29 * Math.sin(a),
            10 + Math.cos(i) * 4,
            0.42,
            0.53,
            0.69,
            0xcde0ee,
          );
        }
      },
      (node, t) => {
        node.scale.z = 0.92 + 0.32 * Math.cos(t * 3.19 + j * 1.72) + 0.32 * Math.sin(0.92 * t);
      },
    );
  }
}

export function postTown(p) {
  const timber = 0x593b27,
    clay = 0xc59263,
    r = p.random;
  for (const side of [-1, 1]) {
    const main = side === -1;
    for (let j = 0; j < 11; j++) {
      const f = p.at(7.2 + j * 14.5, side * (main ? 16.3 : 24.2), -1, side < 0 ? Math.PI : 0);
      const h = r() > 0.19 ? 6.34 : 3.92;
      f.box(0, 0, h * 0.5, 13.82, 10, h, j % 3 === 1 ? 0x774b32 : timber);
      f.box(0, -5.1, 1.75, 12, 0.28, 3.13, 0x261e1a);
      for (const d of [-1, 1]) {
        f.beam(0, d * 6.44, h - 0.27, 0, 0, h + 2.16, 14.34, iron, 0.43);
        f.box(d * 6.36, -5.43, h * 0.49, 0.33, 0.39, h, clay);
        f.box(d * 6.39, -5.29, 0.24, 0.54, 0.66, 0.62, 0x978a7c);
      }
      if (h > 5) {
        f.beam(0, -5.12, 4.07, 0, -7.16, 3.31, 13.7, iron, 0.3);
        f.box(0, -5.18, 5.14, 12, 0.24, 1.67, j % 4 ? lit(0xeadac1, 0.14, 0xffbb62) : 0xeadac1);
        for (let i = -11; i <= 11; i++) f.box(i * 0.52, -5.33, 5.17, 0.23, 0.27, 1.67, timber);
      }
      for (const d of [-1, 1]) {
        f.box(d * 3, -5.54, 1.83, 3.84, 0.29, 3.09, 0x99714f);
        for (let k = -3; k <= 3; k++) f.box(d * 3 + k * 0.53, -5.78, 1.72, 0.12, 0.23, 2.97, timber);
      }
      const tone = [0xa92f24, 0x283e60, 0x615b39][j % 3];
      for (let k = -1; k <= 1; k++) f.box(k * 0.59, -5.62, 2.51, 0.54, 0.14, 1.02, tone);
      f.oval(5.59, -6, 2.47, 0.38, 0.42, 0.68, lit(0xe64a2b, 0.93, 0xff4819));
      f.box(0, -7.56, 0.11, 14.7, 0.51, 0.26, 0x77706b);
      if (!main) f.tree(0, -11, 0, 6 + 5 * r(), 1);
    }
    grove(p, side, 45, true);
  }
}
function carPort(p) {
  const colors = [white, iron, white, 0x9baeb9, 0xc03126, white, 0x305b8c];
  const side = -1;
  for (let i = 0; i < 20; i++) {
    const f = p.at(i * 8 + 4, side * 15, -0.94);
    f.box(0, side * 11, 0.039, 0.11, 32, 0.063, white);
    for (let j = 0; j < (p.compact ? 4 : 7); j++) {
      const y = j * 4.17 * side;
      f.box(0, y, 0.73, 4.57, 1.92, 1.13, colors[(i * 4 + j + p.block) % 7]);
      f.box(0, y, 1.56, 2.86, 1.84, 0.68, view);
      f.box(0, y, 1.92, 2.73, 1.81, 0.11, colors[(i + j) % 7]);
      for (const x of [-1.52, 1.49]) f.box(x, y, 0.43, 0.67, 1.96, 0.71, 0x252830);
    }
  }
  for (let j = 0; j < 4; j++) block(p.at(j * 40 + 20, side * 62, -1), 39, 29, 3, 0xbec7c7);
}
function carShip(p, s, side) {
  const f = p.water(s, side * 46, 0.19);
  f.box(0, 0, 4.61, 86, 18, 11.11, 0x224879);
  f.oval(39, 0, 4.45, 12, 8.86, 5.47, 0x224879);
  f.box(-2, 0, 14.83, 81.16, 17.93, 11.77, white);
  f.box(-2, 0, 10.67, 81.3, 18.04, 1.48, yellow);
  f.box(26.21, 0, 21.52, 17.79, 18.66, 5.16, white);
  f.box(26.21, 0, 23.39, 17.98, 18.82, 1.28, view);
  f.box(-32, 0, 23.27, 6, 5.83, 7.16, 0xd7472f);
  for (let i = -9; i <= 9; i++) f.box(i * 3.89, 0, 18.16, 2.16, 18.04, 1.44, view);
}
export const chubuAreas = {
  alpine(p) {
    const side = -1;
    grove(p, side, 113, true);
    // Low wooden fences on the approaches to the ropeway. Keep the
    // clearing under the cabins open from the tunnel portal.
    for (let j = 0; j < 16; j++) {
      const f = p.at(j * 10 + 5, -15, -1);
      f.box(0, 1, 0.04, 10.18, 5.1, 0.18, 0x978c79);
      f.box(0, -2.28, 0.71, 10.14, 0.11, 0.13, 0x644d33);
      f.box(0, -2.28, 1.26, 10.14, 0.11, 0.13, 0x644d33);
      for (const x of [-3.4, 0, 3.4]) f.box(x, -2.28, 0.71, 0.18, 0.18, 1.49, 0x83674d);
      if (j % 2 === 0) {
        f.tree(0, -5, -0.18, 3.4 + p.random() * 2, 1, j % 4 === 2 ? 1 : 0);
        f.oval(2, -4, 0.67, 2.12, 1.51, 1.04, 0x588331);
      }
    }
    for (let j = 0; j < 6; j++) {
      const f = p.at(12 + j * 27, side * (35 + p.random() * 17), -1);
      house(f.offset(0, 0, 0, Math.PI), p.random, true);
      for (const d of [-1, 1]) f.tree(8 * d, 2, 0, 10 + p.random() * 8, 0);
    }
  },
  larches,
  kurobe,
  tulips: (p) => produce(p, 'tulips'),
  stationCourt,
  dinosaurPark,
  suwa(p) {
    for (let i = 0; i < 5; i++) house(p.at(i * 32 + 16, -47, -1, Math.PI), p.random);
    for (let i = 0; i < 10; i++) {
      const f = p.at(i * 16 + 8, -19, -0.99);
      f.box(0, 0, 0.13, 16.33, 7.7, 0.19, 0x6f7475);
      f.box(0, 0, 0.24, 8.42, 0.16, 0.03, white);
      if (i % 3 === 0) f.tree(0, -9, 0, 5, 1, 1);
    }
  },
  glassFarms(p) {
    for (let j = 0; j < 3; j++) greenhouse(p.at(j * 53 + 26, 32, -1));
    grove(p, -1, 178, true);
  },
  moat,
  hamana(p) {
    const side = -1;
    const f = p.water(80, side * 159);
    f.oval(0, 0, -1.44, 91, 37, 4.61, 0xd2bb88);
    for (let j = 0; j < 8; j++) palm(f.offset(j * 14 - 49, -side * 10, 1.29), 7 + p.random() * 6);
  },
  terraces,
  postTown,
  carPort,
};
export const chubuSights = {
  ropeway,
  brickArches,
  mountainHotel,
  farmstead,
  tsuzumi,
  raptor,
  fukuisaurus,
  longNeck,
  regatta,
  waterGate,
  geyser,
  crowCastle,
  uzumi,
  paddyHut,
  switchback,
  rapids,
  granite,
  timberWalk,
  rafts,
  carShip,
  bentenjima: (p, s, side) => gate(p.water(s, side * 22, side < 0 ? 1.26 : -1.49), 2.53),
  teaHouse: (p, s, side) => barn(p.at(s, side * 46, -1), 0x739476),
};
