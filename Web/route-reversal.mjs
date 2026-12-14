// Isolate the model transform from grade and curvature. The native
// spline is checked on each actual ride. On this tangent an entire
// reversed placement can be compared, right down to individual beams.
import assert from 'node:assert/strict';
import * as T from 'three';

const flat = new Float32Array(1 + 21 * 6);
for (let i = 0; i <= 20; i++) flat.set([8 * i, 0, 0, 0, 1, 0], 1 + 6 * i);
const before = new T.Matrix4(),
  after = new T.Matrix4();
function block(wayside, run, id) {
  const group = new T.Group();
  group.userData.road = flat;
  wayside.add(group, run, id, false);
  if (run.reverse) {
    group.rotation.z = Math.PI;
    group.position.set(160, run.tracks === 2 ? 12 : 0, 0);
  }
  group.updateMatrixWorld(true);
  const meshes = [];
  group.traverse((n) => {
    if (n.isMesh) meshes.push(n);
  });
  return meshes;
}

function close(a, b, label) {
  if (!(Math.abs(a - b) < 0.00008)) assert.fail(label + ' reversed placement ' + a + ' != ' + b);
}

export function checkReflection(wayside, out, back) {
  const count = out.scenery.sections.length;
  for (let id = 0; id < count; id++) {
    const a = block(wayside, out, id);
    const b = block(wayside, back, count - 1 - id);
    const tag = out.service + ' cell ' + id;
    assert.equal(a.length, b.length, tag);
    for (let j = 0; j < a.length; j++) {
      const x = a[j],
        y = b[j];
      if (x.isInstancedMesh) {
        assert.equal(x.geometry, y.geometry, tag);
        assert.equal(x.count, y.count, tag);
        assert.deepEqual(x.instanceColor.array, y.instanceColor.array, tag);
        for (let k = 0; k < x.count; k++) {
          x.getMatrixAt(k, before);
          y.getMatrixAt(k, after);
          before.premultiply(x.matrixWorld);
          after.premultiply(y.matrixWorld);
          for (let v = 0; v < 16; v++) close(before.elements[v], after.elements[v], tag);
        }
        x.dispose();
        y.dispose();
      } else {
        // Foliage roots and vapour emitters use per-instance attributes.
        const ax = x.geometry.attributes,
          ay = y.geometry.attributes;
        const p = ax.centre ?? ax.vent,
          q = ay.centre ?? ay.vent;
        assert.equal(p.count, q.count, tag);
        for (let k = 0; k < p.count; k++) {
          close(p.getX(k), 160 - q.getX(k), tag);
          close(p.getY(k), (out.tracks === 2 ? 12 : 0) - q.getY(k), tag);
          close(p.getZ(k), q.getZ(k), tag);
        }
        x.geometry.dispose();
        y.geometry.dispose();
      }
    }
  }
}
