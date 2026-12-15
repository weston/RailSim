// Check the two moving scenes in the actual instanced batches, including a
// return trip on a track rotated relative to the world axes.
import assert from 'node:assert/strict';
import * as T from 'three';
import { sherpa } from './wayside-usui.js';
import { oyashirazu } from './wayside-oyashirazu.js';

function placements(group, kind) {
  const mesh = group.children.find((item) => item.name === kind);
  return Array.from({ length: mesh.count }, (_, i) => {
    const m = new T.Matrix4();
    mesh.getMatrixAt(i, m);
    return m;
  });
}

const centre = (m) => new T.Vector3().setFromMatrixPosition(m);
const axis = (m, i) => new T.Vector3().setFromMatrixColumn(m, i);

function incline(group) {
  const rails = placements(group, 'box').filter((m) => axis(m, 0).length() > 140 && axis(m, 1).length() < 0.15);
  assert.equal(rails.length, 3); // two rail heads and a handrail
  rails.sort((a, b) => centre(a).z - centre(b).z);
  const base = centre(rails[0]).lerp(centre(rails[1]), 0.5);
  const along = axis(rails[0], 0);
  const limit = along.length() / 2;
  along.normalize();
  const up = axis(rails[0], 2).normalize();
  base.addScaledVector(up, axis(rails[0], 2).length() / 2);
  // A flat approach at the departure is the limiting case. Grass here
  // is 0.94 m below the main track, and the tallest sleeper is 0.31 m.
  assert.ok(base.z - limit * Math.abs(along.z) > -0.5, 'grass covers the downhill sleepers');
  const car = group.children.find((item) => item.isGroup);
  const axles = placements(car, 'drum');
  assert.equal(axles.length, 6);
  let low = Infinity, high = -Infinity;
  for (let step = 0; step <= 120; step++) {
    group.userData.motion[0](step / 2);
    car.updateMatrix();
    for (const axle of axles) {
      const delta = centre(axle).applyMatrix4(car.matrix).sub(base);
      const x = delta.dot(along);
      assert.ok(Math.abs(x) + 4 < limit, 'trolley ran beyond a buffer stop');
      delta.addScaledVector(along, -x).addScaledVector(up, -axis(axle, 0).length());
      assert.ok(delta.length() < 0.0002, 'trolley wheels left the incline');
      low = Math.min(x, low);
      high = Math.max(x, high);
    }
  }
  assert.ok(low < -60 && high > 60);
}

// The road crosses two separately streamed cells. There should be just
// one copy of each vehicle even as ownership moves to the next cell.
function traffic(parts) {
  for (const direction of [0, 1, 2]) {
    let previous, joins = 0;
    for (let step = 0; step < 2400; step++) {
      const visible = [];
      for (const { group, plot } of parts) {
        group.userData.motion[direction](step / 60);
        const car = group.children.filter((o) => o.isGroup)[direction];
        if (!car.visible) continue;
        const frame = plot.at(0);
        const dx = car.position.x - frame.x;
        const dy = car.position.y - frame.y;
        const x = plot.start + dx * frame.c + dy * frame.s;
        const y = dy * frame.c - dx * frame.s;
        assert.ok(Math.abs(car.position.z + 5.28) < 1e-6 && y < -19 && y > -46);
        visible.push({ block: plot.block, x, y, heading: car.rotation.z });
      }
      assert.equal(visible.length, 1);
      const [car] = visible;
      if (previous && Math.abs(previous.x - car.x) < 160) {
        const dx = (car.x - previous.x) * (direction ? 1 : -1);
        assert.ok(dx > 0.23 && dx < 0.4 && Math.abs(car.y - previous.y) < 0.11, 'road traffic jumped');
        assert.ok(Math.cos(car.heading - previous.heading) > 0.9999, 'sharp turn at a road joint');
        if (previous.block !== car.block) joins++;
      }
      previous = car;
    }
    assert.ok(joins >= 2);
  }
}

export function checkMountainTraffic(kit, road, reverse) {
  const survey = new Float32Array(128);
  survey.set(road);
  survey[127] = -13;
  for (const [name, count] of [['maruyama', 1], ['oyashirazu', 2]]) {
    const sections = Array(count).fill(name);
    const run = { km: count * 0.16, tracks: 2, seed: 31, reverse, scenery: { sections } };
    const parts = sections.map((_, id) => {
      const group = new T.Group();
      group.userData.road = survey;
      const plot = kit.plot(group, id, run, false);
      if (count === 1) sherpa(plot, 80);
      else oyashirazu(plot, plot.block, sections);
      plot.finish();
      return { group, plot };
    });
    if (count === 1) incline(parts[0].group);
    else traffic(parts);
    for (const { group } of parts) group.traverse((mesh) => {
      if (mesh.isInstancedMesh) mesh.dispose();
    });
  }
}
