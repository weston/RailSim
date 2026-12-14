// Exercise the actual model builders once per site to find which bank
// needs water. A ferry can be on the far side of a fish market. Checking
// just the side of the market would miss a boat stranded on dry ground.
import assert from 'node:assert/strict';
import * as T from 'three';
import { waysideKit } from './wayside-kit.js';
import { woodland } from './woodland.js';
import { sights } from './wayside.js';

const kit = waysideKit(woodland(null));
const flat = new Float32Array(1 + 21 * 6 + 1);
for (let i = 0; i <= 20; i++) flat.set([8 * i, 0, 0, 0, 1, 0], 1 + i * 6);
flat[127] = -8;

function banks(run, { kind, at, side }) {
  const group = new T.Group();
  group.userData.road = flat;
  const p = kit.plot(group, Math.floor(at / 160), run, false);
  const water = p.water,
    used = new Set();
  p.water = (x, y, ...rest) => {
    used.add(Math.sign(y));
    const f = water(x, y, ...rest);
    assert.ok(Number.isFinite(f.z));
    return f;
  };
  sights[kind](p, at - p.start, side);
  return used;
}

export function waterfront(run) {
  const needs = run.scenery.sights.map((site) => banks(run, site));
  return ({ scenery, profile }) => {
    for (const [i, site] of scenery.sights.entries()) {
      const cell = profile[Math.floor(site.at / 160)];
      if (cell[2] === 1 || cell[2] === 4) continue;
      for (const side of needs[i]) {
        const bank = cell[side > 0 ? 6 : 7];
        // Land::Canal, Coast or Shore. A river bridge opens on both sides.
        assert.ok([8, 9, 12].includes(bank), run.service + ' ' + site.kind + ' dry bank at ' + site.at);
      }
    }
  };
}
