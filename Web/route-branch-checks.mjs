// Survey the airport service independently of its positioning function.
// Read the rail heads and the four cars straight from the rendered buffers.
import assert from 'node:assert/strict';
import * as T from 'three';
import { woodland } from './woodland.js';
import { waysideKit } from './wayside-kit.js';
import { airportSpur } from './wayside-hineno.js';

const scratch = new T.Vector3();
function railHeads(group) {
  const rails = [];
  const matrix = new T.Matrix4();
  for (const mesh of group.children) {
    if (!mesh.isInstancedMesh) continue;
    for (let i = 0; i < mesh.count; i++) {
      mesh.getMatrixAt(i, matrix);
      const { y, z } = scratch.setFromMatrixScale(matrix);
      if (Math.abs(y - 0.098) > 0.00001 || Math.abs(z - 0.22) > 0.00001) continue;
      const end = (x) => new T.Vector3(x, 0, 0.5).applyMatrix4(matrix);
      rails.push(new T.Line3(end(-0.5), end(0.5)));
    }
  }
  assert.equal(rails.length, 4 * 39);
  return rails;
}

export function checkAirportBranch() {
  const kit = waysideKit(woodland(null));
  for (const reverse of [false, true]) {
    const group = new T.Group();
    const road = (group.userData.road = new Float32Array(1 + 21 * 6));
    for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 1 + i * 6);
    const plot = kit.plot(
      group,
      reverse ? 6 : 3,
      { tracks: 2, km: 1.6, seed: 31, reverse, scenery: { sections: Array(10).fill('branch') } },
      true,
    );
    airportSpur(plot, 32);
    plot.finish();
    const rails = railHeads(group);
    const cars = group.children.filter((obj) => obj.isGroup);
    assert.equal(cars.length, 4);
    const at = (car, x, y, z) => new T.Vector3(x, y, z).applyMatrix4(car.matrixWorld);
    let first, last;
    for (let position = 0; position <= 1600; position += 5) {
      for (const move of group.userData.motion) move(0, position);
      group.updateMatrixWorld();
      const lead = cars.at(-1).position;
      first ??= lead.clone();
      if (last) assert.ok(last.distanceTo(lead) < 4, 'airport train jumped');
      last = lead.clone();
      for (const [i, car] of cars.entries()) {
        // A wheel centre can be at most half a head width off the
        // rendered eight-metre chord around the tightest bend.
        for (const x of [-5.83, 5.83])
          for (const y of [-0.75, 0.75]) {
            const contact = at(car, x, y, 0);
            assert.ok(
              rails.some(
                (line) => line.closestPointToPoint(contact, true, scratch).distanceTo(contact) < 0.049,
              ),
              'airport wheels off the rails at ' + position,
            );
          }
        if (i)
          for (const y of [-1.48, 1.48]) {
            const gap = at(car, -8.29, y, 2.3).distanceTo(at(cars[i - 1], 8.29, y, 2.3));
            assert.ok(gap > 0.34 && gap < 0.73, 'airport cars separated or overlapping');
          }
      }
    }
    assert.ok(last.z - first.z > 7 && first.distanceTo(last) > 190, 'train did not climb onto the viaduct');
    group.traverse((mesh) => {
      if (mesh.isInstancedMesh) mesh.dispose();
    });
  }
}
