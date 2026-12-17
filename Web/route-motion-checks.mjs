// Exercise the moving instance batches as rendered. A rotated track catches
// local/world axis mistakes which a straight line along X would conceal.
import assert from 'node:assert/strict';
import * as T from 'three';
import { miyajimaFerry } from './wayside-misen.js';
import { mikanRail } from './wayside-mikan.js';
import { lakeCruise } from './wayside-tourboat.js';

const footprints = new Map([
  ['sherpa', ['maruyama', 76]],
  ['kisoArch', ['narai', 14]],
  ['sakuraArch', ['yui', 16]],
  ['shrimpFleet', ['yui', 34]],
  ['sannai', ['apples', 32]],
  ['tulipTower', ['tulips', 34]],
  ['miyajimaFerry', ['miyajima', 64]],
  ['lakeCruise', ['hamana', 52]],
  ['mikanRail', ['citrus', 52]],
]);

export function checkFootprint({ sections }, { kind, at }) {
  if (!footprints.has(kind)) return;
  const [region, radius] = footprints.get(kind);
  for (const end of [at - radius, at + radius])
    assert.equal(sections[Math.floor(end / 160)], region, kind + ' outside ' + region + ' at ' + end);
}

function rack(group, node, advance) {
  // Read the running surface out of the actual static batch. The
  // rack below it is parallel and slightly lower.
  const boxes = group.children.find((o) => o.name === 'box');
  const rails = [];
  for (let i = 0; i < boxes.count; i++) {
    const m = new T.Matrix4();
    boxes.getMatrixAt(i, m);
    const axis = new T.Vector3().setFromMatrixColumn(m, 0);
    if (axis.length() > 40 && axis.z > 8)
      rails.push({ axis, centre: new T.Vector3().setFromMatrixPosition(m) });
  }
  assert.equal(rails.length, 2);
  const { axis, centre } = rails.sort((a, b) => b.centre.z - a.centre.z)[0];
  const half = axis.length() / 2;
  axis.normalize();
  let min = Infinity,
    max = -Infinity;
  for (let time = 0; time <= 80; time += 0.5) {
    advance(time);
    const heading = new T.Vector3(1, 0, 0).applyQuaternion(node.quaternion);
    assert.ok(heading.distanceTo(axis) < 1e-6, 'tractor lost the grade');
    const delta = node.position.clone().sub(centre);
    const distance = axis.dot(delta);
    assert.ok(delta.addScaledVector(axis, -distance).length() < 1e-5, 'tractor slid off the rack');
    assert.ok(Math.abs(distance) + 6.92 < half, 'end of a trailer overhangs the rack');
    min = Math.min(min, distance);
    max = Math.max(max, distance);
  }
  assert.ok(min < -14 && max > 14, 'tractor did not reach both landings');
}

function cruise(plot, node, advance, lateral) {
  const event = plot.travel(80);
  const centre = plot.at(80, lateral);
  const bow = new T.Vector3(1, 0, 0).applyQuaternion(node.quaternion);
  let last = -Infinity;
  for (let d = -1000; d <= 1000; d += 10) {
    advance(d / 10, event + d);
    const delta = node.position.clone().sub(centre);
    assert.ok(Math.abs(node.position.z + 13) <= 0.047, 'hulls left the surveyed waterline');
    delta.z = 0;
    const along = delta.dot(bow);
    assert.ok(along > last && Math.abs(along) <= 21, 'boat outside the channel or moving astern');
    assert.ok(delta.addScaledVector(bow, -along).length() < 1e-6, 'sideways wake');
    if (d === -1000) assert.ok(along < -20);
    last = along;
  }
  assert.ok(last > 20);
  advance(0, event);
  const start = node.position.clone();
  advance(9, event + 360);
  advance(0, event);
  assert.ok(node.position.equals(start), 'boat position changed on resume');
}

// At the inshore end even the V of foam behind the loading ramp
// must clear the start of the sea surface, 16 m past the outer rail.
function offBeach(plot, node, advance) {
  const bank = plot.at(80, 16);
  advance(0, plot.travel(80) - 1000);
  const { min, max } = new T.Box3().setFromObject(node);
  for (const x of [min.x, max.x])
    for (const y of [min.y, max.y])
      assert.ok((y - bank.y) * bank.c - (x - bank.x) * bank.s > 0, 'wake runs up the beach');
}

export function checkCarriers(kit, road, reverse) {
  for (const [region, build, lateral] of [
    ['citrus', mikanRail],
    ['hamana', lakeCruise, -39],
    ['miyajima', miyajimaFerry, 73],
  ]) {
    const group = new T.Group();
    const survey = new Float32Array(128);
    survey.set(road);
    survey[127] = -13;
    group.userData.road = survey;
    const run = { km: 0.16, tracks: 2, seed: 37, reverse, scenery: { sections: [region] } };
    const plot = kit.plot(group, 0, run, false);
    build(plot, 80, 1);
    plot.finish();
    assert.equal(group.userData.motion.length, 1);
    const node = group.children.find((o) => o.isGroup);
    assert.ok(node.children.length <= 3 && node.children.every((o) => o.isInstancedMesh));
    const [advance] = group.userData.motion;
    if (region === 'citrus') rack(group, node, advance);
    else {
      cruise(plot, node, advance, lateral);
      if (region === 'miyajima') offBeach(plot, node, advance);
    }
    group.traverse((mesh) => {
      if (mesh.isInstancedMesh) mesh.dispose();
      else mesh.geometry?.dispose();
    });
  }
}
