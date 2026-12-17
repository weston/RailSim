import { cedarSteps } from './wayside-sugi.js';
import { sannai } from './wayside-sannai.js';
import { appleBarn } from './wayside-apples.js';
import { silos, pasture } from './wayside-nasu.js';
import { yui, sakuraArch, shrimpFleet } from './wayside-yui.js';
import { lit } from './wayside-light.js';
import { houses, house } from './wayside-town.js';
import { works, d51 } from './wayside-omiya.js';
import { highTown, flyover, truss, fujiSpan, depot, trainshed, gallery, conduit } from './wayside-rail.js';
import { pagoda, torii, kyotoTower, brickStation, bricktown } from './wayside-historic.js';
import {
  grove,
  windbreak,
  produce,
  polyhouse,
  orchard,
  orchardHouse,
  hay,
  cedars,
  timberStacks,
  autumn,
  blossoms,
} from './wayside-farms.js';
import { turbines, approachLights, controlTower, runway, jet, apron, terminal } from './wayside-sky.js';
import { seaRocks, beacon, boats, breakwater, fishMarket, reedIsland } from './wayside-coast.js';

const scarlet = 0xd34621,
  ivory = 0xfff8e5,
  iron = 0x40505c;

export function redArch(p, s, side) {
  // A road across a steep ravine, seen from below. Piers are tucked
  // behind the near edge of the channel.
  const f = p.centre(s).offset(0, 0, 0, side * 1.23);
  f.box(24, 0, 19.6, 150, 8.52, 2.19, scarlet);
  const height = (x) => 16.38 - 17 * ((x - 11) / 45) ** 2;
  for (const d of [-1, 1]) {
    f.box(24, d * 4.11, 21.33, 150, 0.46, 1.4, ivory);
    f.box(24, d * 4.44, 18.48, 150, 0.56, 0.42, iron);
    for (let i = -34; i < 56; i += 5) {
      const z = height(i);
      f.beam(i, d * 3.61, z, i + 5, d * 3.61, height(i + 5), 1.09, scarlet, 1.33);
      f.box(i, d * 3.61, (z + 19) / 2, 0.49, 0.44, 19 - z, scarlet);
    }
    f.box(11 + d * 45, 0, 1.5, 3.8, 8.6, 34.5, 0x8b8e84);
  }
}

function carpStreamers(p, s, side) {
  const f = p.centre(s).offset(0, 0, 0, 0.28 * side);
  const high = (y) => 12.96 + 0.0036 * y * y;
  for (const d of [-1, 1]) f.drum(0, d * 49, 4.83, 0.24, 34.5, iron);
  const flags = [0xc5272c, 0x222d41, 0x1e7ca6, 0xed8c21, 0xf56e88, 0x218b70];
  for (let j = -8; j <= 8; j++) {
    const y = j * 5.65,
      z = high(y);
    f.beam(0, y - 2.85, high(y - 2.85), 0, y + 2.85, high(y + 2.85), 0.051, iron);
    const g = f.offset(0.3, y, z - 0.26, 0.61);
    const color = flags[(j + 9) % flags.length];
    g.oval(2, 0, -0.41, 2.84, 0.69, 0.8, color);
    g.oval(-0.31, 0, -0.32, 0.22, 0.7, 0.84, ivory);
    for (const d of [-1, 1]) {
      g.oval(0.61, d * 0.54, -0.28, 0.33, 0.12, 0.32, ivory);
      g.oval(0.68, d * 0.63, -0.28, 0.17, 0.09, 0.17, iron);
      g.beam(4, 0, -0.52, 5.91, 0, -0.32 + d * 0.74, 0.22, color, 0.71);
      for (let i = 0; i < 3; i++)
        g.oval(1.81 + i * 0.69, d * (0.687 - 0.039 * i), -0.29, 0.15, 0.041, 0.49, ivory);
    }
  }
}
function festival(p, s, side) {
  const lantern = [lit(ivory, 0.93, 0xffcd71), lit(scarlet, 1.15, 0xff2714)];
  // Follow the curve through the market. Each short string is hung
  // between two poles, lower in the middle and clear of the booths.
  for (let j = -4; j <= 4; j++) {
    const x = s + j * 11;
    const pole = p.at(x, side * 10.8, -0.96);
    pole.drum(0, 0, 2.38, 0.087, 4.84, iron);
    if (j === 4) continue;
    const mid = p.at(x + 5.5, side * 10.8, 3.23);
    const walk = (t) => p.at(t, side * 14.81, -0.87);
    walk(x).join(walk(x + 11), 12.4, 0xbfa88a, 0.19);
    pole.offset(0, 0, 4.74).join(mid, 0.058, iron);
    mid.join(p.at(x + 11, side * 10.8, 3.78), 0.058, iron);
    for (let k = 0; k < 4; k++) {
      const h = 3.23 + 0.55 * Math.abs((k - 1.5) / 2);
      const g = p.at(x + 1.375 + k * 2.75, side * 10.8, h);
      g.drum(0, 0, -0.45, 0.32, 0.82, lantern[k % 2]);
      for (const z of [-0.89, -0.06]) g.drum(0, 0, z, 0.22, 0.13, iron);
    }
  }
  for (let i = -4; i <= 4; i++) {
    const f = p.at(s + i * 6.63, side * 17.5, -1);
    const tone = [0xcf4443, 0xed9644, 0x38668a][(i + 4) % 3];
    for (const d of [-1, 1]) {
      f.beam(0, d * 2.71, 3.34, 0, 0, 4.76, 6.21, tone, 0.33);
      for (const sign of [-1, 1]) f.box(d * 2.7, sign * 2.28, 1.67, 0.118, 0.124, 3.44, iron);
    }
    f.box(0, 0, 0.71, 5.85, 4.2, 1.41, ivory);
    f.box(0, side * 2.17, 2.12, 5.62, 0.13, 1.41, lit(ivory, 0.32, 0xffbc65));
    // Trays on the counter under the awning.
    for (let k = -2; k <= 2; k++) {
      f.box(k, -side * 1.24, 1.5, 0.76, 0.89, 0.19, 0x724d34);
      f.oval(k, -side * 1.24, 1.7, 0.33, 0.38, 0.19, (i + k) % 2 ? 0xffbd53 : 0xd75323);
    }
    f.box(0, 0, 2.82, 6.02, 5.12, 0.87, tone);
    for (const k of [-1, 0, 1])
      f.oval(k * 2.1, -side * 2.62, 2.53, 0.3, 0.32, 0.41, lantern[Math.abs((k + i) % 2)]);
  }
  for (const d of [-1, 1]) {
    for (let i = 0; i < 3; i++) {
      // The benches sit under paper parasols at both ends.
      const f = p.at(s + d * (37 + 9 * i), side * 18.2, -0.93);
      f.drum(0, 0, 1.78, 0.079, 3.67, iron);
      f.oval(0, 0, 3.56, 2.71, 2.71, 0.47, i === 1 ? ivory : scarlet);
      for (const sign of [-1, 1]) {
        f.box(0, 1.21 * sign, 0.55, 3.03, 0.66, 0.19, 0x96472f);
        for (const leg of [-1, 1]) f.box(leg, 1.21 * sign, 0.12, 0.27, 0.53, 0.73, iron);
      }
    }
  }
}

export const northernAreas = {
  highTown,
  depot,
  works,
  redTruss: (p) => truss(p),
  vermilion: (p) => truss(p, scarlet, true),
  temple: (p) => {
    grove(p, 1, 78);
    grove(p, -1, 62);
  },
  fishing: (p) => houses(p, -1, true),
  yui,
  pools: (p) => grove(p, 1, 38),
  runway,
  terminal,
  leeks: (p) => produce(p, 'leeks'),
  bricktown,
  dairy: pasture,
  peaches: (p) => orchard(p, 'peaches'),
  sakura: (p) => {
    blossoms(p, 1);
    blossoms(p, -1);
  },
  autumn: (p) => {
    autumn(p, -1);
    autumn(p, 1);
  },
  cedars,
  apples: (p) => orchard(p, 'apples'),
  windCoast: (p) => grove(p, 1, 130),
  seikan(p, id, sections) {
    // Undersea service conduits follow the falling and rising grade.
    for (let j = 0; j < 20; j++) {
      const [f, length] = conduit(p, id, sections, j);
      for (const side of [-1, 1]) {
        f.box(0, side * 11.26, 0.74, length, 0.21, 0.29, 0x20a5d3);
        f.box(0, side * 11.08, 0.88, length, 0.12, 0.081, 0xa3eafb);
        f.box(0, side * 11.27, 2.82, length, 0.22, 0.12, 0xf58825);
        if (j % 4 === 2) {
          f.box(0, side * 10.83, 1.73, 0.17, 0.22, 2.31, 0x829299);
          f.box(0, side * 10.67, 1.84, 0.15, 0.14, 0.93, 0x35ced4);
        }
      }
    }
  },
};
export const northernSights = {
  flyover,
  fujiSpan,
  pagoda,
  toji: (p, s, side) => pagoda(p, s, side, true),
  kyotoTower,
  trainshed,
  d51,
  seaRocks,
  beacon,
  boats,
  shrimpFleet,
  sakuraArch,
  breakwater,
  reedIsland,
  approachLights,
  jet,
  apron,
  controlTower,
  windbreak,
  polyhouse,
  brickStation,
  dairySilos: silos,
  hay,
  orchardHouse,
  torii,
  carpStreamers,
  festival,
  shed: gallery,
  maples: (p, s, side) => {
    const f = p.at(s, side * 45, -15);
    f.oval(0, 0, 0, 13, 9, 6, 0x76654f);
    for (let i = -1; i <= 1; i++) f.tree(i * 4, 0, 4, 11 + i, 1);
  },
  redArch,
  cedarSteps,
  cedarLodge: (p, s, side) => house(p.at(s, side * 22, -1, side < 0 ? Math.PI : 0), p.random),
  timberStacks,
  fishMarket,
  appleBarn,
  sannai,
  windTurbines: turbines,
  otonrui: (p, s, side) => turbines(p, s, side, true),
  boreHood: (p, s, side) => gallery(p, s, side, true),
};
