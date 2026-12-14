// Isolate the model transform from grade and curvature. The native
// spline is checked on each actual ride. On this tangent an entire
// reversed placement can be compared, right down to individual beams.
import assert from 'node:assert/strict';
import * as T from 'three';
import { checkBank } from './route-water-checks.mjs';

const flat = new Float32Array(1 + 21 * 6);
for (let i = 0; i <= 20; i++) flat.set([8 * i, 0, 0, 0, 1, 0], 1 + 6 * i);
const before = new T.Matrix4(),
  after = new T.Matrix4();
function block(wayside, run, id, compact = false) {
  const group = new T.Group();
  group.userData.road = flat;
  wayside.add(group, run, id, compact);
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

// The lightweight build may skip rows, but cannot shift a house,
// recolour a landmark or reseed the next forest when a row disappears.
function subset(dense, light, tag) {
  const rgb = new T.Color(),
    tint = new T.Color();
  let j = 0;
  for (const small of light) {
    const large = dense[j++];
    assert.ok(large && large.material === small.material, tag);
    const rows = (mesh) =>
      mesh.instanceMatrix ?? mesh.geometry.attributes.centre ?? mesh.geometry.attributes.vent;
    const a = rows(large),
      b = rows(small);
    assert.ok(large.matrixWorld.equals(small.matrixWorld), tag);
    if (small.isInstancedMesh) assert.ok(large.geometry === small.geometry, tag);
    let next = 0;
    for (let k = 0; k < b.count; k++) {
      const same = (i) => {
        if (small.isInstancedMesh) {
          large.getMatrixAt(i, before);
          small.getMatrixAt(k, after);
          large.getColorAt(i, rgb);
          small.getColorAt(k, tint);
          return before.equals(after) && rgb.equals(tint);
        }
        return a.getX(i) === b.getX(k) && a.getY(i) === b.getY(k) && a.getZ(i) === b.getZ(k);
      };
      while (next < a.count && !same(next)) next++;
      if (next === a.count)
        assert.fail(tag + ' displaced in compact mode ' + (small.name || small.material.name) + ' ' + k);
      next++;
    }
    if (small.isInstancedMesh) small.dispose();
    else small.geometry.dispose();
  }
}

// Check the actual Float32 attributes sent to the GPU. The integer
// multiples of two store night light. The remaining fraction must
// still be valid daytime paint. Glazed surfaces use a separate shader.
function checkPaint(mesh, tag) {
  const data = mesh.instanceColor.array;
  const windows = ['glazing', 'office', 'home', 'bay'].includes(mesh.name);
  for (let k = 0; k < data.length; k++) {
    const channel = data[k];
    const limit = windows ? 1 : k % 3 ? 255 : 511;
    if (!(channel >= 0 && channel <= limit && channel % 2 <= 1))
      assert.fail(tag + ' invalid ' + mesh.name + ' paint at ' + k + ' = ' + channel);
  }
}

export function checkReflection(wayside, out, back) {
  const count = out.scenery.sections.length;
  // The village extends past the stopping mark as far as the next
  // two cells. Test the same homes when pulling out on the return.
  const first = out.scenery.sections[0] === 'hamlet' ? -2 : 0;
  const end = out.scenery.sections.at(-1) === 'hamlet' ? count + 2 : count;
  for (let id = first; id < end; id++) {
    const a = block(wayside, out, id);
    const b = block(wayside, back, count - 1 - id);
    const tag = out.service + ' cell ' + id;
    subset(a, block(wayside, out, id, true), tag);
    assert.equal(a.length, b.length, tag);
    for (let j = 0; j < a.length; j++) {
      const x = a[j],
        y = b[j];
      if (x.isInstancedMesh) {
        assert.equal(x.geometry, y.geometry, tag);
        assert.equal(x.count, y.count, tag);
        assert.deepEqual(x.instanceColor.array, y.instanceColor.array, tag);
        checkPaint(x, tag);
        for (let k = 0; k < x.count; k++) {
          x.getMatrixAt(k, before);
          y.getMatrixAt(k, after);
          before.premultiply(x.matrixWorld);
          after.premultiply(y.matrixWorld);
          if (x.name === 'office' || x.name === 'home') {
            const m = before.elements;
            checkBank(out, id, m[12], m[13], m[14] - m[10] / 2, x.name);
          }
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
          if (ax.centre) checkBank(out, id, p.getX(k), p.getY(k), p.getZ(k), 'tree');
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
