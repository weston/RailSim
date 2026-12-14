// Check the actual bounds of every piece against the reserved street
// frontage. AABB is conservative for sloping roofs and turned buildings.
import assert from 'node:assert/strict';
import * as T from 'three';
import { stations, terminal } from './route-stations.js';
import { waysideKit } from './wayside-kit.js';
import { woodland } from './woodland.js';
import { cities } from './routes.js';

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
