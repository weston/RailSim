// Read the geometry used by the game on a straight chunk. Follow one
// chair through both return pulleys and confirm all copies reappear
// in the same places when the streamer rebuilds a chunk mid-circuit.
import assert from 'node:assert/strict';
import * as T from 'three';
import { sandLift } from './wayside-lift.js';

function dispose(group) {
  group.traverse((mesh) => {
    if (mesh.isInstancedMesh) mesh.dispose();
    if (!mesh.userData.shared) mesh.geometry?.dispose();
  });
}

function build(kit, reverse) {
  const group = new T.Group();
  const road = (group.userData.road = new Float32Array(1 + 21 * 6));
  for (let i = 0; i <= 20; i++) road.set([8 * i, 0, 0, 0, 1, 0], 6 * i + 1);
  const plot = kit.plot(
    group,
    reverse ? 2 : 7,
    {
      tracks: 1,
      km: 1.6,
      reverse,
      seed: 45,
      scenery: { sections: Array(10).fill('dunes') },
    },
    true,
  );
  sandLift(plot, 80, 1);
  plot.finish();
  const carrier = group.children.find((obj) => obj.isGroup);
  assert.equal(carrier.children.length, 1, 'a single batch for the whole lift');
  const [chairs] = carrier.children;
  assert.equal(chairs.count, 22 * 12);
  const advance = group.userData.motion[0];
  return { group, chairs, advance };
}

export function checkLift(kit, reverse) {
  const { group, chairs, advance } = build(kit, reverse);
  const initial = chairs.instanceMatrix.array.slice();
  const matrix = new T.Matrix4(),
    pos = new T.Vector3(),
    last = new T.Vector3();
  const bounds = new T.Box3();
  let moved = 0;
  for (let frame = 0; frame <= 680; frame++) {
    const time = frame / 4;
    advance(time);
    // First box is at the cable grip. Verify speed, height and both
    // straight runs independently of the lift's spline function.
    chairs.getMatrixAt(0, matrix);
    pos.setFromMatrixPosition(matrix);
    bounds.expandByPoint(pos);
    if (frame) {
      const step = pos.distanceTo(last);
      assert.ok(step > 0.31 && step < 0.41, 'discontinuous lift at ' + time);
      moved += step;
    }
    last.copy(pos);
    if (frame === 239) {
      const rebuilt = build(kit, reverse);
      rebuilt.advance(time);
      assert.deepEqual(rebuilt.chairs.instanceMatrix.array, chairs.instanceMatrix.array);
      dispose(rebuilt.group);
    }
  }
  const span = bounds.getSize(pos);
  assert.ok(span.x > 102 && span.y > 7 && span.z > 8 && moved > 224);
  advance(0);
  const home = chairs.instanceMatrix.array;
  for (let i = 0; i < home.length; i++)
    assert.ok(Math.abs(initial[i] - home[i]) < 0.00001, 'lift start pose');
  dispose(group);
}
