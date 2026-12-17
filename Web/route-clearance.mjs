import assert from 'node:assert/strict';
import * as T from 'three';
import { OBB } from 'three/addons/math/OBB.js';
import { loopOffset } from './route-loop-checks.mjs';
import { contact } from './route-profile.js';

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

  for (let base = 0; base < length; base += 160) {
    const road = core.roadside(base / 160);
    // Reflect the running rail through the middle of the reservation.
    // This follows the opposite line all the way into each platform.
    const verge = core.vergeFrames(base / 160);
    function sample(i, track, p) {
      const j = 1 + i * 6;
      const offset = (k) =>
        run.loop
          ? loopOffset(run, base + 8 * i) * road[j + k + 3]
          : 2 * (verge[j + k] - road[j + k]) + 12 * road[j + k + 3];
      p.set(road[j] + base + track * offset(0), road[j + 1] + track * offset(1), road[j + 2]);
    }
    for (let i = 0; i < 20; i++) {
      const at = base + i * 8;
      const split = run.loop && (loopOffset(run, at) || loopOffset(run, at + 8));
      for (let track = 0; track < (split ? 2 : run.tracks); track++) {
        sample(i, track, from);
        sample(i + 1, track, to);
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
        const index = base / 160,
          cell = run.profile[index];
        const wired = cell[8] !== contact.open;
        if (wired) limits.push(envelope('wire', 1.29, 4.55, 7.41));
        const previous = !i && index ? run.profile[index - 1] : cell;
        const post = cell[2] < 2 && previous[2] < 2 && (wired || previous[8] !== contact.open);
        if (post && i % 5 === 0) {
          // Bound both halves of a lattice portal, including the last
          // support at an unwired section. Allow either side of a single
          // line so both the platform and the open cantilever stay clear.
          const single = run.tracks === 1;
          const bar = envelope('crossarm', single ? 5.15 : 8.15, 5.03, 8.38);
          bar.obb.center
            .copy(from)
            .addScaledVector(across, single ? 0 : track ? -2.98 : 2.98)
            .addScaledVector(up, (5.03 + 8.38) / 2);
          bar.obb.halfSize.x = 0.29;
          limits.push(bar);
          for (const y of single ? [-4.66, 4.66] : [track ? 4.66 : -4.66]) {
            const mast = envelope('mast', 0.26, -0.1, 8.34);
            mast.obb.center.copy(from).addScaledVector(across, y).addScaledVector(up, 4.12);
            mast.obb.halfSize.x = 0.26;
            limits.push(mast);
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
