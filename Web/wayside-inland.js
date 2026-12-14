import { hoist, hamamatsu, nagoya } from './wayside-tokaido.js';
import {
  tadotsu,
  iyoSea,
  inlandShip,
  millYard,
  mill,
  katsuyama,
  matsuKeep,
  oboke,
  gorgeBoat,
  vineWalk,
} from './wayside-shikoku.js';
import {
  limestone,
  cave,
  quarry,
  conveyor,
  hokuei,
  pears,
  pearStand,
  dunes,
  strand,
  sandLift,
} from './wayside-sanin.js';
import { chizuPiers, hillVillage, loveStation, koiShelters, cedarTown, ishitani } from './wayside-chizu.js';
import { grove } from './wayside-farms.js';
import { block, truss } from './wayside-rail.js';
import { sailboat } from './wayside-coast.js';
import { circle } from './wayside-kit.js';
import { house } from './wayside-town.js';

const steel = 0x596c79,
  white = 0xecebdc,
  windows = 0x274960,
  teal = 0x14848c,
  grey = 0x888987;

// A parallel railway and its holiday traffic cross the shallow lake.
function benten(p) {
  const side = p.direction;
  for (let j = 0; j < 8; j++) {
    const f = p.at(10 + 20 * j, side * 62, -8);
    f.box(0, 0, 6, 21, 7.49, 1.03, steel);
    f.box(0, 0, 6.68, 20.86, 7.72, 0.24, grey);
    f.drum(0, 0, 2.91, 1.43, 6.89, grey);
    for (const d of [-1, 1]) {
      f.box(0, d * 2.49, 7.86, 21, 0.19, 0.26, white);
      f.box(0, d * 2.49, 7.39, 0.19, 0.19, 1.21, white);
    }
    if (j % 3) {
      f.box(0, 0, 8.28, 15.31, 2.81, 2.62, white);
      f.box(0, 0, 8.69, 15.41, 2.91, 1.13, windows);
      f.box(0, 0, 7.75, 15.47, 3.11, 0.33, teal);
      for (let i = -3; i <= 3; i++) f.box(i * 2, 0, 8.21, 0.24, 3.1, 2, white);
    }
    if (j % 2) {
      f.box(0, side * 3.41, 10, 0.26, 0.22, 6.7, steel);
      f.box(0, side * 1, 13, 0.23, 5.17, 0.26, steel);
    }
  }
  sailboat(p.at(51, side * 113, -8, 0.29), 1.4);
}
function meieki(p) {
  const side = p.direction;
  for (let i = 0; i < 8; i++) {
    const s = i * 20 + 10;
    for (const d of [-1, 1]) {
      const f = p.at(s, d * 16, -1);
      f.box(0, 0, 0.06, 20.23, 12, 0.25, 0x5c6267);
      f.box(0, 0, 0.22, 10, 0.17, 0.04, white);
      f.tree(0, -d * 6, 0, 5 + (i % 4), 1);
      if (i % 3) {
        f.box(0, d * 3, 0.86, 5.81, 2.53, 1.3, i % 2 ? white : teal);
        f.box(0, d * 3, 1.96, 3.34, 2.31, 1.1, windows);
      }
    }
    block(p.at(s, side * 48, -1), 17, 32, 6 + Math.floor(p.random() * 7), i % 2 ? 0xcdc9bd : 0x95a8b3);
    if (i % 2) block(p.at(s, -side * 147, -1), 35, 41, 9 + Math.floor(p.random() * 15));
  }
}

// The hotel and office tower make a pair of curved, ribbed silhouettes
// above the common station concourse. The connecting block is much lower.
function centralTowers(p, s, side) {
  const f = p.at(s, side * 67, -1, 0.19);
  block(f, 114, 47, 4, white);
  for (const d of [-1, 1]) {
    const g = f.offset(27 * d, 0, 13);
    const h = d < 0 ? 44 : 51;
    g.drum(0, 0, h / 2, 16.43, h, windows);
    for (let j = 0; j < 28; j++) {
      const a = (j * circle) / 28;
      const r = g.offset(0, 0, 0, a);
      r.box(16.32, 0, h / 2, 0.92, 0.71, h, white);
      if (j % 7 === 0) r.box(16.81, 0, h / 2, 2.65, 2.31, h, white);
    }
    for (let k = 0; k < h; k += 3.4) g.drum(0, 0, k, 16.63, 0.46, white);
    g.drum(0, 0, h, 16.81, 1.47, white);
    g.drum(0, 0, h + 2.13, 13.81, 2.49, steel);
  }
  f.box(0, -side * 22, 9.14, 117.1, 10, 5.93, steel);
  f.box(0, -side * 25, 9.62, 117.2, 6, 3.52, windows);
  for (let i = -11; i <= 11; i++) f.box(i * 5.13, -side * 27, 9.36, 0.43, 2.36, 6.23, white);
  f.box(0, -side * 28, 5.6, 119, 10, 0.61, white);
  for (const i of [-4, -3, -2, -1, 0, 1, 2, 3, 4]) f.box(i * 14, -side * 31, 2.63, 0.52, 0.59, 5.73, grey);
}

export const inlandAreas = {
  hamamatsu,
  nagoya,
  tadotsu,
  iyoSea,
  katsuyama,
  oboke,
  limestone,
  quarry,
  hokuei,
  pears,
  dunes,
  chizuPiers,
  loveStation,
  cedarTown,
  benten,
  meieki,
  paper(p) {
    millYard(p, -p.direction);
    for (let i = 0; i < 7; i++) house(p.at(11 + i * 23, p.direction * 24, -1), p.random, false);
    grove(p, p.direction, 51);
  },
  fujiMills(p) {
    millYard(p, p.direction);
    for (let j = 0; j < 8; j++) {
      const g = p.at(10 + j * 20, -p.direction * 26, -1);
      g.solid('crop', 0, 0, 0, 18, 34, 0.61, j % 2 ? 0x7a9a44 : 0xabb850);
    }
  },
  hakubi: (p) => truss(p, 0x6c4335, true),
  yoshino: (p) => {
    for (const d of [-1, 1]) {
      for (let j = 0; j < 9; j++) {
        const f = p.at(9 + 17 * j, d * (39 + 17 * p.random()), -8);
        f.solid('granite', 0, 0, 0, 4.31, 4.76, 3 + p.random() * 5, d < 0 ? 0x9d9e8d : 0xb3bfa6);
        f.oval(0, 0, 0.13, 7.8, 5.4, 0.37, 0xb9d8cb);
      }
    }
  },
};
export const inlandSights = {
  hoist,
  inlandShip,
  mill,
  matsuKeep,
  gorgeBoat,
  vineWalk,
  cave,
  conveyor,
  pearStand,
  strand,
  sandLift,
  hillVillage,
  koiShelters,
  ishitani,
  centralTowers,
  fujiStacks(p, s, side) {
    for (const x of [-51, 4, 45]) {
      const f = p.at(s + x, side * 37, -1);
      block(f, 26, 22, 3, 0xc1c2b7);
      const h = x === 4 ? 47 : 28;
      f.drum(0, 0, h / 2, 2.39, h, 0xc7bcaa);
      f.drum(0, 0, h, 2.51, 1.33, steel);
      p.plume(f.offset(0, 0, h), 14, 7, 12);
    }
  },
};
