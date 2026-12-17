import { asakura, waterwheels } from './wayside-asakura.js';
import { miyajimaFerry } from './wayside-misen.js';
import { gamesanPark } from './wayside-yatsushiro.js';
import { house, houses } from './wayside-town.js';
import { fukuyama, fukuyamaKeep, dryDock, greatGate, seaShrine, nunobiki, falls } from './wayside-sanyo.js';
import { blastFurnace, yahata, refinery, oilTanks, distillation } from './wayside-works.js';
import { kokura, beamTrain } from './wayside-kokura.js';
import {
  dome,
  liftBridge,
  chikugo,
  kumamoto,
  musha,
  fiesta,
  balloons,
  romon,
  bayIslets,
  kagoFerry,
  kagoPalms,
  springs,
  bathhouse,
  ryokan,
} from './wayside-kyushu.js';
import { grove } from './wayside-farms.js';
import { ship, container } from './wayside-port.js';

import { conduit } from './wayside-rail.js';

function kanmon(p, id, sections) {
  for (let i = 0; i < 20; i++) {
    const [f, length] = conduit(p, id, sections, i);
    for (const d of [-1, 1]) {
      f.box(0, 11.45 * d, 1.61, length, 0.29, 0.56, 0x315264);
      f.box(0, 11.29 * d, 1.75, length, 0.12, 0.13, 0xe3d18e);
      f.box(0, 11.46 * d, 3.61, length, 0.22, 0.26, 0xa24825);
      if (i % 5 === 0) {
        f.box(0, 11.07 * d, 2.31, 1.36, 0.45, 2.16, 0x9eb6b3);
        f.box(0, 10.74 * d, 2.71, 1.13, 0.36, 0.62, 0x128573);
      }
    }
  }
}
export const westAreas = {
  asakura,
  chikugo,
  fukuyama,
  yahata,
  kumamoto,
  nunobiki,
  refinery,
  fiesta,
  kanmon,
  springs,
  kokura,
  channel(p) {
    for (let j = 0; j < 9; j++) {
      house(p.at(j * 17 + 9, 66, -1), p.random, false);
      const f = p.at(j * 17 + 9, 14, -1);
      if (j % 4 === 0) continue;
      for (const x of [-3.2, 3.2]) {
        container(f, x, 0, 0, j % 2 ? 0x85284e : 0x378caf, true);
        if (j % 3 === 0) container(f, x, 0, 2.64, 0xbf582b, false);
      }
    }
  },
  stadium(p) {
    const side = -1;
    grove(p, side, 162);
    for (let j = 0; j < 10; j++) {
      const f = p.at(j * 16 + 8, side * 11, -1);
      f.box(0, 0, 0.07, 16.25, 5.3, 0.24, 0xbba995);
      f.box(0, side * 3.67, 0.38, 16.42, 1.71, 0.93, 0x5b722f);
      if (j % 3 === 1) f.tree(0, side * 3.67, 0, 5.2 + p.random() * 2, 1);
      if (j % 2 === 0) {
        f.drum(0, -side * 2.41, 2.71, 0.12, 5.61, 0x474c53);
        f.box(0, -side * 1.82, 4.52, 0.11, 1.19, 2.36, j % 4 ? 0xffb51f : 0x192231);
      }
    }
  },
  bay(p) {
    grove(p, 1, 59);
  },
  onsenGate(p) {
    houses(p, 1, true);
    grove(p, -1, 61);
  },
};
export const westSights = {
  waterwheels,
  fukuyamaKeep,
  dryDock,
  miyajimaFerry,
  greatGate,
  seaShrine,
  blastFurnace,
  dome,
  liftBridge,
  musha,
  gamesanPark,
  balloons,
  romon,
  bayIslets,
  bathhouse,
  ryokan,
  falls,
  oilTanks,
  distillation,
  beamTrain,
  kagoPalms,
  coal(p, s, side) {
    for (let i = -3; i <= 3; i++) {
      const f = p.at(s + i * 13, side * 29, -1);
      f.oval(0, 0, 1.24, 9.41, 4.48, 3.12 + (i % 2) * 0.49, 0x332f2c);
      for (const d of [-1, 1]) f.box(0, d * 4.71, 1.37, 13.43, 0.37, 3.01, 0x979490);
    }
  },
  kagoFerry,
  freighter(p, s, side) {
    ship(p.water(s, side * 42, -0.36), false);
  },
};
