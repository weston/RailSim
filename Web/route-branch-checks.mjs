// Check the moving branch services independently of their positioning
// functions. Read rail heads and cars from the rendered buffers.
import assert from 'node:assert/strict';
import * as T from 'three';
import { woodland } from './woodland.js';
import { waysideKit } from './wayside-kit.js';
import { switchback } from './wayside-obasute.js';
import { checkMonorail } from './route-monorail-checks.mjs';
import { checkLift } from './route-lift-checks.mjs';
import { blastFurnace } from './wayside-works.js';
import { turntable } from './wayside-tadotsu.js';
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

function checkSwitchback(kit, reverse) {
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  // An incline on the through line should leave the platforms level.
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, (10 - i) * (reverse ? -0.16 : 0.16), 0, 1, 0], 1 + i * 6);
  const plot = kit.plot(
    group,
    reverse ? 3 : 6,
    { tracks: 1, km: 1.6, seed: 24, reverse, scenery: { sections: Array(10).fill('overlook') } },
    true,
  );
  switchback(plot, 64, 1);
  plot.finish();
  const [local] = group.children.filter((obj) => obj.isGroup);
  const centre = reverse ? 96 : 64;
  const sign = reverse ? -1 : 1;
  const move = group.userData.motion[0];
  const heights = [];
  const matrix = new T.Matrix4();
  for (const mesh of group.children) {
    if (!mesh.isInstancedMesh) continue;
    for (let i = 0; i < mesh.count; i++) {
      mesh.getMatrixAt(i, matrix);
      const size = scratch.setFromMatrixScale(matrix);
      if (Math.abs(size.y - 4.45) < 0.001 && Math.abs(size.z - 0.19) < 0.001) {
        assert.equal(matrix.elements[2], 0);
        heights.push(matrix.elements[14]);
      }
    }
  }
  assert.equal(heights.length, 2);
  assert.equal(heights[0], heights[1]);
  let outgoing = false,
    returned = false,
    stationary = 0,
    last;
  for (let pos = 0; pos <= 1600; pos += 4) {
    move(0, pos);
    const x = sign * (local.position.x - centre);
    assert.ok(x - 19.3 > -91 && x + 19.3 < 67, 'past the buffers');
    assert.ok(Math.abs(local.position.z + 1.04 - heights[0]) < 1e-5, 'local left the level road');
    assert.ok(Math.abs(local.position.y * sign - 18) < 1e-5);
    if (x < -66 && x === last) stationary++;
    if (x < last) {
      assert.ok(!returned && last - x < 2.5);
      outgoing = true;
    }
    if (x > last) {
      assert.ok(outgoing && stationary >= 20 && x - last < 2.5);
      returned = true;
    }
    last = x;
  }
  assert.ok(returned && last > 15);
  group.traverse((mesh) => {
    if (mesh.isInstancedMesh) mesh.dispose();
  });
}

function checkTurntable(kit, reverse) {
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 1 + 6 * i);
  const plot = kit.plot(
    group,
    reverse ? 8 : 1,
    { tracks: 2, km: 1.6, seed: 42, reverse, scenery: { sections: Array(10).fill('tadotsu') } },
    true,
  );
  turntable(plot, 48, -1);
  plot.finish();
  const [bridge] = group.children.filter((obj) => obj.isGroup);
  const pivot = bridge.position.clone();
  const rotate = group.userData.motion[0];
  const centre = plot.travel(48) - 98;
  let previous;
  for (let s = -225; s <= 225; s++) {
    rotate(0, centre + s);
    group.updateMatrixWorld();
    assert.equal(bridge.position.distanceTo(pivot), 0, 'turntable changed pivot');
    const yaw = bridge.rotation.z - (reverse ? Math.PI : 0);
    if (s % 225 === 0) assert.ok(Math.abs(yaw - ((1 + s / 225) * Math.PI) / 2) < 1e-6, 'table missed a lead');
    if (previous !== undefined)
      assert.ok(yaw >= previous && yaw - previous < 0.012, 'discontinuous turntable');
    previous = yaw;
    const bounds = new T.Box3().setFromObject(bridge);
    const clearance = reverse ? bounds.min.y - 12 : -bounds.max.y;
    assert.ok(clearance > 7, 'rotating car outside the yard');
  }
  group.traverse((mesh) => {
    if (mesh.isInstancedMesh) mesh.dispose();
  });
}

export function checkBranches() {
  const kit = waysideKit(woodland(null));
  for (const reverse of [false, true]) {
    checkMonorail(kit, reverse);
    checkLift(kit, reverse);
    checkYahata(kit, reverse);
    checkSwitchback(kit, reverse);
    checkTurntable(kit, reverse);
    // Include the initial bend, an intermediate angle and the wide
    // view from the E5. Both bogies must sit on the same rails.
    for (const length of [1600, 2400, 7360]) checkAirport(kit, reverse, length);
  }
}

// The main clearance sweep covers the two running lines. At Yahata
// the furnace also has to fit between the works siding (14 m out)
// and the elevated supply pipes (69 m). Measure the actual instances
// on a tangent in each direction, leaving room for the bend.
function checkYahata(kit, reverse) {
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 1 + i * 6);
  const shift = { tracks: 2, km: 1.6, seed: 36, reverse, scenery: { sections: Array(10).fill('yahata') } };
  const plot = kit.plot(group, reverse ? 6 : 3, shift, false);
  blastFurnace(plot, 80, -1);
  plot.finish();
  const bounds = new T.Box3();
  // Trees use a shader-driven card whose unit mesh sits at the origin.
  for (const mesh of group.children) if (mesh.isInstancedMesh) bounds.expandByObject(mesh);
  const { min, max } = bounds;
  const [near, far] = reverse ? [min.y - 12, max.y - 12] : [-max.y, -min.y];
  assert.ok(near > 17 && near < far, 'Furnace at the works siding ' + near);
  assert.ok(far < 65, 'Workshop at the pipe rack ' + far);
  group.traverse((mesh) => {
    if (mesh.isInstancedMesh) mesh.dispose();
  });
}

function checkAirport(kit, reverse, length) {
  const site = length * 0.32;
  const cells = length / 160;
  const block = Math.floor(site / 160);
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 1 + i * 6);
  const plot = kit.plot(
    group,
    reverse ? cells - block - 1 : block,
    { tracks: 2, km: length / 1000, seed: 31, reverse, scenery: { sections: Array(cells).fill('branch') } },
    true,
  );
  airportSpur(plot, site - block * 160);
  plot.finish();
  const rails = railHeads(group);
  const cars = group.children.filter((obj) => obj.isGroup);
  assert.equal(cars.length, 4);
  const at = (car, x, y, z) => new T.Vector3(x, y, z).applyMatrix4(car.matrixWorld);
  let first, last;
  for (let position = 0; position <= length; position += 5) {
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
