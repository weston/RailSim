// Check the actual bounds of every piece against the reserved street
// frontage. AABB is conservative for sloping roofs and turned buildings.
import assert from 'node:assert/strict';
import * as T from 'three';
import { stations, terminal } from './route-stations.js';
import { waysideKit } from './wayside-kit.js';
import { woodland } from './woodland.js';
import { cities } from './routes.js';

function checkTram(group, city, length, base) {
  const car = group.children.find((o) => o.isGroup);
  assert.equal(group.userData.motion.length, 1, city);
  assert.equal(car.children.length, 1, city);
  assert.ok(car.children[0].isInstancedMesh, city);
  const move = group.userData.motion[0];
  // Visit the two stops and seek straight back to departure. The wheel
  // housings should reach the rails and the collector should touch the wire.
  for (const [phase, x] of [
    [0, 100],
    [0.5, 138],
    [1.5, 62],
    [0, 100],
  ]) {
    move((phase * Math.PI) / 0.103);
    car.updateMatrixWorld(true);
    const { min, max } = new T.Box3().setFromObject(car);
    assert.ok(Math.abs((max.x + min.x) / 2 - x) < 0.001 && min.x > 45 && max.x < 155, city);
    assert.ok(Math.abs(max.x - min.x - length) < 0.01 && max.y - min.y <= 2.5, city);
    assert.ok(Math.abs(min.z - base - 0.2) < 0.02 && Math.abs(max.z - base - 4.92) < 0.02, city);
  }
}

export function checkStations() {
  assert.deepEqual(Object.keys(stations).sort(), Object.keys(cities).sort());
  const kit = waysideKit(woodland(null));
  const flat = new Float32Array(1 + 21 * 6);
  for (let i = 0; i <= 20; i++) flat.set([i * 8, 0, 0, 0, 1, 0], 1 + i * 6);
  const distinct = new Set();
  for (const [city, [side]] of Object.entries(stations)) {
    assert.ok(city in cities && Math.abs(side) === 1, city);
    const group = new T.Group();
    group.userData.road = flat;
    const p = kit.plot(group, 0, { km: 0.16, seed: 1, tracks: 1 }, false);
    terminal(p, { origin: city, reverse: false });
    p.finish();
    group.updateMatrixWorld(true);
    if (city === 'Hiroshima') checkTram(group, city, 18.6, -0.94 + 5.91);
    if (city === 'Toyama') checkTram(group, city, 18.4, -0.94);
    const piece = new T.Matrix4(),
      box = new T.Box3(),
      shape = [];
    group.traverse((mesh) => {
      if (!mesh.isInstancedMesh) {
        if (mesh.geometry) mesh.geometry.dispose();
        return;
      }
      if (!mesh.geometry.boundingBox) mesh.geometry.computeBoundingBox();
      for (let i = 0; i < mesh.count; i++) {
        mesh.getMatrixAt(i, piece);
        piece.premultiply(mesh.matrixWorld);
        box.copy(mesh.geometry.boundingBox).applyMatrix4(piece);
        const { min, max } = box;
        assert.ok(
          min.x >= 40 &&
            max.x <= 160 &&
            (side > 0 ? min.y >= 24 && max.y <= 47 : min.y >= -47 && max.y <= -24),
          city + ' overhangs another lot ' + min.toArray() + ' to ' + max.toArray(),
        );
        shape.push(...piece.elements);
      }
      mesh.dispose();
    });
    // A second coat of paint must not count as a different building.
    assert.ok(shape.length >= 16 * 12, city);
    distinct.add(JSON.stringify(shape));
  }
  assert.equal(distinct.size, Object.keys(stations).length);
}
