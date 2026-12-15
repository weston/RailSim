// Exercise the actual model builders once per site to find which bank
// needs water. A ferry can be on the far side of a fish market. Checking
// just the side of the market would miss a boat stranded on dry ground.
import assert from 'node:assert/strict';
import * as T from 'three';
import { waysideKit } from './wayside-kit.js';
import { woodland } from './woodland.js';
import { container } from './wayside-port.js';
import { sights } from './wayside.js';
import { crossingSpans } from './wayside-bridges.js';

const kit = waysideKit(woodland(null));
const flat = new Float32Array(1 + 21 * 6 + 1);
for (let i = 0; i <= 20; i++) flat.set([8 * i, 0, 0, 0, 1, 0], 1 + i * 6);
flat[127] = -8;

// Look down and up through the same spot on a container. At the freight
// yard a corrugated lid and a flat lid once competed for the same pixels.
export function checkContainers() {
  const group = new T.Group();
  group.userData.road = flat;
  const plot = kit.plot(group, 0, { km: 1.6, seed: 0, tracks: 1 }, false);
  const frame = plot.at(40);
  for (const detail of [true, false]) container(frame, detail ? 0 : 8, 0, 0, 0x872f46, detail);
  plot.finish();
  for (const x of [40.17, 48.17]) {
    for (const up of [true, false]) {
      const origin = new T.Vector3(x, 0.31, up ? -1 : 4);
      const ray = new T.Raycaster(origin, new T.Vector3(0, 0, up ? 1 : -1));
      const z = up ? 0 : 2.64;
      const hits = ray.intersectObject(group).filter((hit) => Math.abs(hit.point.z - z) < 0.001);
      assert.equal(hits.length, 1, 'one steel face at each end of a container stack');
    }
  }
  for (const mesh of group.children) if (mesh.isInstancedMesh) mesh.dispose();
}

function banks(run, { kind, at, side, span }) {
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
  sights[kind](p, at - p.start, side, span);
  return used;
}

// Check the real adjacent spans after rounding the coast to cells.
// The houses and lighthouse must pass the open bays, clear of both
// pairs of towers, even for old journeys with a different distance.
function archipelago({ sections, sights }) {
  const first = sections.indexOf('seto') * 160;
  const length = (sections.lastIndexOf('seto') + 1) * 160 - first;
  const { fanEnd, cableStart, towers } = crossingSpans(length);
  assert.equal(fanEnd % 32, 0);
  assert.equal(cableStart % 32, 0);
  assert.ok(fanEnd >= 128 && fanEnd < cableStart);
  assert.ok(cableStart < towers[0] && towers[0] < towers[1] && towers[1] < length);
  const site = (key) => sights.find(({ kind }) => kind === key).at - first;
  assert.ok(site('iwakuro') - 41 >= fanEnd);
  assert.ok(site('nabeshima') + 37 <= cableStart);
  assert.ok(site('nabeshima') - site('yoshima') > 100);
  assert.ok(site('iwakuro') - site('ferry') > 110);
  assert.ok(site('coaster') - site('nabeshima') > 65);
}

// Apply the actual moving model to a straight reference plot. Transform
// its end cars back to route coordinates to check both sight lines and
// the extent of the parallel track on every length of Hamana crossing.
function localTrain(run, course, scenery, at) {
  const n = scenery.sections.length;
  const km = n * 0.16;
  const anchor = Math.floor(at / 160);
  const tangent = course.findIndex(([x], i) => x <= at && course[i + 1]?.[0] > at);
  const [start, heading, grade] = course[tangent];
  const [end, turn, rise] = course[tangent + 1];
  assert.deepEqual([heading, grade, turn, rise], [0, 0, 0, 0], 'Hamana railway tangent');
  const samples = [];
  for (const reverse of [false, true]) {
    const cell = reverse ? n - 1 - anchor : anchor;
    const group = new T.Group();
    group.userData.road = flat;
    const plot = kit.plot(group, cell, { ...run, km, reverse, scenery }, true);
    sights.localService(plot, at - plot.start);
    plot.finish();
    const positions = [];
    for (const position of [0, at, 160 * n]) {
      for (const move of group.userData.motion) move(0, reverse ? 160 * n - position : position);
      const { min, max } = new T.Box3().setFromObject(group);
      assert.ok(max.x - min.x > 57 && max.x - min.x < 60);
      const a = 160 * anchor + (reverse ? 160 - max.x : min.x);
      const b = a + max.x - min.x;
      assert.ok(a >= start && b <= end, 'car off tangent');
      for (const edge of [a, b])
        assert.equal(scenery.sections[Math.floor(edge / 160)], 'benten', 'local beyond bridge');
      positions.push(a, b);
    }
    assert.ok(positions[1] < positions[2] && positions[3] < positions[4], 'local never passes');
    samples.push(positions);
    group.traverse((m) => {
      if (m.isInstancedMesh) m.dispose();
    });
  }
  for (const [i, x] of samples[0].entries())
    assert.ok(Math.abs(x - samples[1][i]) < 0.001, 'local changed position on return');
}

// Count only the posts which break the surface, clear of the sloping
// bank. The outermost track is on opposite sides of the two runs.
export function checkGreatGate(group, run, plot, label) {
  const at = run.scenery.sights.find((site) => site.kind === 'greatGate').at;
  if (Math.floor(at / 160) !== plot) return;
  const road = group.userData.road;
  const water = road[127];
  assert.ok(Number.isFinite(water), label + ' dry bay');
  const posts = group.children.find((m) => m.name === 'drum');
  const matrix = new T.Matrix4(),
    scale = new T.Vector3();
  const x = at - 160 * plot;
  const i = 1 + 6 * Math.round((run.reverse ? 160 - x : x) / 8);
  let feet = 0;
  for (let j = 0; j < posts.count; j++) {
    posts.getMatrixAt(j, matrix);
    scale.setFromMatrixScale(matrix);
    const m = matrix.elements;
    if (Math.abs(m[14] - water) >= scale.z / 2 || scale.x < 0.5) continue;
    const y = (m[12] - road[i]) * road[i + 3] + (m[13] - road[i + 1]) * road[i + 4];
    const lateral = run.reverse ? -y : y - 12;
    assert.ok(lateral - scale.x > 16, label + ' gate runs aground');
    feet++;
  }
  assert.equal(feet, 6, label + ' two main pillars and four auxiliary posts in the water');
}

// Sample the rendered hull against the actual canal, including on
// curved approaches. The two banks start 12 and 34 metres from the
// edge of the reservation. The hull must touch the native waterline.
export function checkDock(group, reverse, label) {
  const road = group.userData.road;
  assert.ok(Number.isFinite(road[127]), label + ' dry harbour');
  assert.equal(group.children.find((m) => m.name === 'cloth')?.count, 16, label + ' sails');
  const boxes = group.children.find((m) => m.name === 'box');
  const hull = new T.Matrix4(),
    point = new T.Vector3();
  for (let i = 0; i < boxes.count; i++) {
    boxes.getMatrixAt(i, hull);
    point.setFromMatrixScale(hull);
    if (Math.abs(point.x - 64) > 0.01 || Math.abs(point.y - 9.86) > 0.01) continue;
    assert.ok(Math.abs(hull.elements[14] - 1.97 - road[127]) < 0.001, label + ' hull level');
    for (let j = -4; j <= 4; j++) {
      const k = 1 + (10 + (reverse ? -j : j)) * 6;
      for (const side of [-0.5, 0.5]) {
        point.set(j / 8, side, 0).applyMatrix4(hull);
        const lateral = (point.x - road[k]) * road[k + 3] + (point.y - road[k + 1]) * road[k + 4];
        const distance = reverse ? -lateral : lateral - 12;
        assert.ok(distance > 12 && distance < 34, label + ' ship crosses the quay');
      }
    }
    return;
  }
  assert.fail(label + ' missing ship');
}

export function waterfront(run) {
  const needs = run.scenery.sights.map((site) => banks(run, site));
  return ({ scenery, profile, course }) => {
    if (scenery.sections.includes('seto')) archipelago(scenery);
    if (run.edge === 1) {
      const plaza = Math.floor(scenery.sights.find((site) => site.kind === 'cosmo').at / 160);
      assert.equal(scenery.sections[plaza], 'riverside');
      const dock = scenery.sections.indexOf('dock');
      if (dock >= 0) {
        assert.ok(dock > plaza);
        const last = scenery.sections.lastIndexOf('promenade');
        if (last >= plaza + 3) assert.ok(dock >= plaza + 2);
        assert.equal(profile[dock][6], 8);
      }
    }
    for (const [i, site] of scenery.sights.entries()) {
      const cell = profile[Math.floor(site.at / 160)];
      if (site.kind === 'greatGate') {
        // The first and last 48 metres of a cove can still be beach.
        for (const edge of [-64, 64])
          assert.equal(scenery.sections[Math.floor((site.at + edge) / 160)], 'miyajima');
      }
      if (site.kind === 'localService') localTrain(run, course, scenery, site.at);
      if (site.kind === 'gorgeBoat' || site.kind === 'vineWalk') {
        // A ravine has a sloping water surface. The adjacent bridge
        // uses a level pool and a different shore at its approach.
        const radius = site.kind === 'vineWalk' ? 25 : 16;
        for (const offset of [-radius, radius]) {
          const bank = profile[Math.floor((site.at + offset) / 160)];
          assert.equal(bank[2], 0, site.kind + ' off the railway bridge');
          assert.equal(bank[7], 13, site.kind + ' by the gorge');
        }
      }
      if (site.kind === 'turntable') {
        assert.equal(site.side, -1);
        for (const edge of [-25, 25])
          assert.equal(
            scenery.sections[Math.floor((site.at + edge) / 160)],
            'tadotsu',
            'turntable outside works',
          );
      }
      if (site.kind === 'switchback') {
        assert.equal(site.side, 1, 'Obasute platforms are above the line on the left');
        for (const edge of [-96, 72]) {
          const section = profile[Math.floor((site.at + edge) / 160)];
          assert.deepEqual(section.slice(6, 8), [3, 14], 'Obasute shelf opposite the paddies');
        }
      }
      if (site.kind === 'waterGate' || site.kind === 'eri') {
        assert.equal(site.side, 1, 'Lake Biwa should be on the east side');
        assert.equal(cell[6], 9);
        assert.equal(cell[7], 6);
      }
      if (['bentenjima', 'distantGate'].includes(site.kind))
        for (const edge of [-82, 82])
          assert.equal(profile[Math.floor((site.at + edge) / 160)][2], 1, 'launch beyond water');
      if (site.kind === 'fujiSpan') {
        const [lo, hi] = site.span;
        assert.ok(lo * 160 <= site.at && (hi + 1) * 160 > site.at);
        for (let j = lo; j <= hi; j++)
          assert.equal(profile[j][2], 1, run.service + ' parallel bridge over land');
        assert.notEqual(profile[lo - 1][2], 1);
        assert.notEqual(profile[hi + 1][2], 1);
      }
      // The plant's industrial roads finish inside the yard. Check the
      // couplers as well as the vehicle centres at every saved length.
      if (site.kind === 'coal' || site.kind === 'blastFurnace') {
        const ends = site.kind === 'coal' ? [-49, 49] : [-57, 22];
        for (const edge of ends) {
          const district = scenery.sections[Math.floor((site.at + edge + Math.sign(edge) * 6) / 160)];
          assert.equal(district, 'yahata', run.service + ' wagon beyond stop block');
        }
      }
      if (site.kind === 'gamesanPark')
        for (const edge of [-60, 60])
          assert.equal(
            scenery.sections[Math.floor((site.at + edge) / 160)],
            'connection',
            'hall outside station grounds',
          );
      if (site.kind === 'topiary') {
        for (const edge of [-10, 10]) {
          const district = scenery.sections[Math.floor((site.at + edge) / 160)];
          assert.equal(district, 'kitasaito', run.service + ' bear garden outside the lawn');
        }
      }
      if (site.kind === 'ishitani') {
        for (const edge of [-24, 24]) {
          const district = scenery.sections[Math.floor((site.at + edge) / 160)];
          assert.equal(district, 'cedarTown', run.service + ' timber residence crosses river');
        }
      }
      if (cell[2] === 1 || cell[2] === 4) continue;
      for (const side of needs[i]) {
        const bank = cell[side > 0 ? 6 : 7];
        // Land::Canal, Coast or Shore. A river bridge opens on both sides.
        assert.ok([8, 9, 12].includes(bank), run.service + ' ' + site.kind + ' dry bank at ' + site.at);
      }
    }
  };
}

// On the straight reference corridor used by the reversal test, find
// the actual owner of each root or foundation, not just its generating
// cell. Water-based islets and the castle's masonry carry their own
// plantings above or below street level. Test the ones at street level.
export function checkBank(run, id, x, y, z, kind) {
  if (z < -1.45 || z > -0.7) return;
  const cell = id + Math.floor(x / 160);
  const section = run.profile[cell];
  if (!section) return;
  const left = y > 0;
  const d = Math.abs(y) - (left && run.tracks === 2 ? 12 : 0);
  const land = section[left ? 6 : 7];
  // Canal goes from a 10 m towpath to water, then rises back to
  // street level at 49 m. The sea begins past the concrete verge.
  const channel = land === 8 && d > 10 && d < 48;
  const source = run.profile[id];
  const fromLand = source && !source[2] && source[left ? 6 : 7] !== 9;
  const spill = fromLand && id !== cell && (section[2] === 1 || (land === 9 && d > 10));
  if (channel || spill)
    assert.fail(
      run.service +
        ' ' +
        kind +
        ' above water in ' +
        run.scenery.sections[cell] +
        ' at ' +
        (id * 160 + x) +
        ' m, offset ' +
        d,
    );
}
