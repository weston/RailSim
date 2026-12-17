// A grove can be rooted across a cell boundary from a portal. Use
// the actual instancing path and make sure only the near grove is removed.
import assert from 'node:assert/strict';
import * as T from 'three';
import { woodland } from './woodland.js';
import { waysideKit } from './wayside-kit.js';
import { checkMountainTraffic } from './route-mountain-checks.mjs';
import { checkCarriers } from './route-motion-checks.mjs';
import { waterwheels } from './wayside-asakura.js';

const road = new Float32Array(1 + 21 * 6);
const a = 0.28,
  c = Math.cos(a),
  s = Math.sin(a);
for (let i = 0; i <= 20; i++) road.set([8 * i * c, 8 * i * s, 0, -s, c, 0], 1 + 6 * i);

function hillside(woods, kind, side, reverse, compact, id) {
  const run = { km: 0.32, tracks: 2, reverse, seed: 32, profile: [] };
  const start = id ? 8 : 144;
  const bank = reverse ? -side : side;
  const points = [];
  for (const y of [25 * bank, -25 * bank, 62 * bank]) {
    const d = y + (y > 0 ? 12 : 0);
    for (const [along, across] of [
      [start, d],
      [start + 8, d],
      [start + 8, d + 1],
      [start, d + 1],
    ]) {
      points.push(along * c - across * s, along * s + across * c, 3);
    }
  }
  const geometry = new T.BufferGeometry();
  geometry.setAttribute('position', new T.Float32BufferAttribute(points, 3));
  function plant(at) {
    const group = new T.Group();
    group.userData.road = road;
    group.children.push({ geometry, material: { name: 'Cedar' } });
    run.scenery = at ? { sights: [{ kind, at, side }] } : undefined;
    woods.add(group, run, id, compact);
    const forest = group.children[1].geometry;
    const data = forest.attributes;
    forest.dispose();
    return data;
  }
  const forest = plant(0);
  for (const at of [159, 161]) {
    const trimmed = plant(at);
    for (const name of ['centre', 'seed']) {
      const all = forest[name].array;
      assert.ok(all.length > 0 && all.length % 3 === 0);
      assert.deepEqual(trimmed[name].array, all.subarray(all.length / 3), kind + ' in cell ' + id);
    }
  }
  geometry.dispose();
}

function wheels(kit, reverse) {
  const group = new T.Group();
  group.userData.road = road;
  const run = { km: 0.16, tracks: 2, seed: 29, reverse, scenery: { sections: ['asakura'] } };
  const plot = kit.plot(group, 0, run, false);
  waterwheels(plot, 80, 1);
  plot.finish();
  const rotors = group.children.filter((node) => node.isGroup);
  assert.equal(rotors.length, 3);
  const speeds = [];
  for (const time of [0, 1]) {
    for (const advance of group.userData.motion) advance(time);
    speeds.push(rotors.map((rotor) => rotor.rotation.y));
  }
  // The axle is transverse even on a bend. The three wheels have
  // different angular speeds, with the same velocity at their rims.
  assert.deepEqual(speeds[0], [0, 0, 0]);
  for (const [i, rotor] of rotors.entries()) {
    assert.equal(rotor.children.length, 1, 'one draw per turning wheel');
    assert.equal(rotor.rotation.order, 'ZYX');
    const v = speeds[1][i] * (rotor.position.z + 0.34);
    assert.ok(Math.abs(v - 0.94) < 0.00001, 'wheel ' + i + ' lost the current');
    if (i) assert.ok(speeds[1][i] > speeds[1][i - 1]);
    assert.ok(Math.abs(Math.sin(rotor.rotation.z - a + 0.71)) < 0.00001);
  }
  group.traverse((mesh) => {
    if (mesh.isInstancedMesh) mesh.dispose();
  });
}

export function checkPlantings() {
  const woods = woodland(null);
  const kit = waysideKit(woods);
  for (const reverse of [false, true]) {
    for (const compact of [false, true]) {
      for (const id of [0, 1]) {
        hillside(woods, 'ohikage', 1, reverse, compact, id);
        hillside(woods, 'shirahige', -1, reverse, compact, id);
      }
    }
    wheels(kit, reverse);
    checkCarriers(kit, road, reverse);
    checkMountainTraffic(kit, road, reverse);
  }
  woods.material.dispose();
  kit.material.dispose();
}
