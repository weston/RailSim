import assert from 'node:assert/strict';
import * as T from 'three';
import { OBB } from 'three/addons/math/OBB.js';

const local = new T.Matrix4(),
  placement = new OBB();

// Sweep envelopes over both lines in 8 m increments. A test against the
// entire alignment also catches long props extending out of the cell
// that owns them. The deck and the wire cross-section have different
// widths. The slanted knees on a snow shed must clear each separately.
export function clearance(core, run) {
  const boxes = [];
  const length = run.km * 1000;
  const from = new T.Vector3(),
    to = new T.Vector3(),
    tangent = new T.Vector3(),
    across = new T.Vector3(),
    up = new T.Vector3();
  const rotation = new T.Matrix4();
  function sample(road, i, base, y, p) {
    const j = 1 + i * 6;
    p.set(road[j] + base + y * road[j + 3], road[j + 1] + y * road[j + 4], road[j + 2]);
  }
  for (let base = 0; base < length; base += 160) {
    const road = core.roadside(base / 160);
    for (let i = 0; i < 20; i++) {
      for (let track = 0; track < run.tracks; track++) {
        sample(road, i, base, track * 12, from);
        sample(road, i + 1, base, track * 12, to);
        tangent.subVectors(to, from).normalize();
        across.set(-tangent.y, tangent.x, 0).normalize();
        up.crossVectors(tangent, across);
        rotation.makeBasis(tangent, across, up);
        const centre = from.clone().lerp(to, 0.5);
        function envelope(name, width, lo, hi) {
          const position = centre.clone().addScaledVector(up, (lo + hi) * 0.5);
          const size = new T.Vector3(from.distanceTo(to) * 0.5 + 0.19, width, (hi - lo) * 0.5);
          return { name, obb: new OBB(position, size, new T.Matrix3().setFromMatrix4(rotation)) };
        }
        const limits = [envelope('train', 2.35, -0.1, 4.55)];
        if (!run.wetland) {
          limits.push(envelope('wire', 1.29, 4.55, 7.41));
          const type = run.profile[base / 160][2];
          if ((type === 0 || type === 1) && i % 5 === 0) {
            // The crossarm over the near track and the lower cantilever
            // on the far line have different reach. See World.cpp.
            const bar = envelope('crossarm', track ? 4.06 : 7.76, track ? 6.96 : 7.2, track ? 7.3 : 8.26);
            bar.obb.center
              .copy(from)
              .addScaledVector(across, track ? 3.22 : 2.25)
              .addScaledVector(up, track ? 7.13 : 7.73);
            bar.obb.halfSize.x = 0.25;
            limits.push(bar);
            for (const y of track ? [7.15] : [-5.1, 9.6]) {
              const mast = envelope('mast', 0.16, 0, track ? 7.55 : 8.18);
              mast.obb.center.copy(from).addScaledVector(across, y).addScaledVector(up, mast.obb.halfSize.z);
              mast.obb.halfSize.x = 0.16;
              limits.push(mast);
            }
          }
        }
        boxes.push({ track, s: base + i * 8, centre, limits });
      }
    }
  }
  boxes.sort((a, b) => a.centre.x - b.centre.x);
  let count = 0;
  function test(mesh, chunk, label) {
    const geo = mesh.geometry;
    if (!geo.boundingBox) geo.computeBoundingBox();
    const extents = geo.boundingBox;
    for (let i = 0; i < mesh.count; i++) {
      count++;
      mesh.getMatrixAt(i, local);
      local.premultiply(mesh.matrixWorld);
      local.elements[12] += 160 * chunk;
      placement.fromBox3(extents).applyMatrix4(local);
      // OBB.applyMatrix4 assumes a centred mesh. The terrain primitives
      // and works machinery may have off-centre pivots.
      extents.getCenter(placement.center).applyMatrix4(local);
      const { center, halfSize } = placement;
      halfSize.x = Math.abs(halfSize.x);
      const radius = halfSize.length();
      if (!Number.isFinite(radius + center.x + center.y + center.z))
        assert.fail(label + ' non-finite extent');
      const reach = radius + 14;
      let lo = 0,
        hi = boxes.length;
      while (lo < hi) {
        const mid = (lo + hi) >> 1;
        if (boxes[mid].centre.x < center.x - reach) lo = mid + 1;
        else hi = mid;
      }
      for (let j = lo; j < boxes.length; j++) {
        const { centre, limits, s, track } = boxes[j];
        if (centre.x > center.x + reach) break;
        if (
          Math.abs(centre.y - center.y) > reach ||
          centre.z > center.z + radius + 0.4 ||
          centre.z + 8.6 < center.z - radius
        )
          continue;
        for (const { name, obb } of limits) {
          if (obb.intersectsOBB(placement)) {
            assert.fail(
              label +
                ' fouls ' +
                name +
                ' ' +
                track +
                ' at ' +
                s +
                ' m, centre ' +
                center.toArray() +
                ', half size ' +
                halfSize.toArray(),
            );
          }
        }
      }
    }
  }
  return (group, chunk, label, onlyMoving = false) => {
    group.updateMatrixWorld(true);
    count = 0;
    group.traverse((mesh) => {
      if (mesh.isInstancedMesh && (!onlyMoving || mesh.parent !== group)) test(mesh, chunk, label);
    });
    return count;
  };
}
