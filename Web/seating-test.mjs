import assert from 'node:assert/strict';
import * as T from 'three';
import { readFileSync } from 'node:fs';
import { seating, seatRows } from './seating.js';
import { interchange } from './platform.js';
import { readDistant, readHeads, readOutfits } from './portraits.js';
import { distantTraveller, passengers, traveller } from './travellers.js';
import { coachBatches, passengerChair } from './coach.js';
import { Network } from './network.js';

function binary(file) {
  const data = readFileSync(new URL('../Art/' + file, import.meta.url));
  return data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength);
}
function mesh(g) {
  const count = g.attributes.position.count;
  assert.equal(g.index.count % 3, 0);
  assert.ok(g.index.array.every((i) => i < count));
  for (const a of Object.values(g.attributes)) {
    assert.equal(a.count, count);
    assert.ok(a.array.every(Number.isFinite));
  }
  g.computeBoundingBox();
  return g.boundingBox;
}
// This checks the fitted, packaged head. The collar fit used to collapse the
// lower jaw by several centimetres because it used height alone.
function checkJaw(g, standing) {
  const { position, region } = g.attributes;
  let chin = 0,
    lips = 0;
  for (let i = 0; i < position.count; i++) {
    if (region.getX(i) !== 2 || Math.abs(position.getY(i)) > 0.015) continue;
    const z = position.getZ(i) - (standing ? 0.824 : 0);
    if (z > 0.626 && z < 0.652) chin = Math.max(chin, position.getX(i));
    if (z > 0.665 && z < 0.685) lips = Math.max(lips, position.getX(i));
  }
  assert.ok(chin > 0.09 && lips > 0.1 && lips - chin < 0.022, JSON.stringify({ chin, lips }));
}

// Cast vertically from the packed hand vertices to the upper surface of
// the trousers (or the other hand). Allow 5 mm for creases in the clothing.
function lapContact(g, hand, folded) {
  const { position, region } = g.attributes;
  const points = [],
    floor = (i) => (folded ? region.getX(i) === 27 : [20, 21].includes(region.getX(i)));
  for (let i = 0; i < position.count; i++)
    if (region.getX(i) === hand) points.push([position.getX(i), position.getY(i), position.getZ(i)]);
  const faces = g.index.array;
  let gap = Infinity;
  for (let i = 0; i < faces.length; i += 3) {
    const a = faces[i],
      b = faces[i + 1],
      c = faces[i + 2];
    if (!floor(a) || !floor(b) || !floor(c)) continue;
    const ax = position.getX(a),
      ay = position.getY(a),
      az = position.getZ(a);
    const bx = position.getX(b) - ax,
      by = position.getY(b) - ay,
      bz = position.getZ(b) - az;
    const cx = position.getX(c) - ax,
      cy = position.getY(c) - ay,
      cz = position.getZ(c) - az;
    if (az + Math.max(0, bz, cz) < 0.09) continue;
    const area = bx * cy - by * cx;
    if (Math.abs(area) < 1e-12) continue;
    for (const [x, y, z] of points) {
      const u = ((x - ax) * cy - (y - ay) * cx) / area;
      if (u < 0 || u > 1) continue;
      const v = ((y - ay) * bx - (x - ax) * by) / area;
      if (v >= 0 && u + v <= 1) gap = Math.min(gap, z - az - u * bz - v * cz);
    }
  }
  assert.ok(Math.abs(gap) < 0.005, JSON.stringify({ hand, folded, gap }));
}

function batchChecks() {
  const train = new T.Group();
  const shell = new T.Group(),
    wheels = new T.Group();
  const opaque = new T.Mesh(new T.BoxGeometry());
  opaque.castShadow = true;
  const glass = new T.Mesh(new T.BoxGeometry(), new T.MeshBasicMaterial({ transparent: true }));
  shell.add(opaque, glass);
  wheels.add(new T.Mesh(new T.SphereGeometry(0.4)), opaque.clone());
  const parts = coachBatches(train, (part) => part, false);
  const cars = Array.from({ length: 6 }, (_, i) => {
    const body = parts.piece(shell, i),
      axle = parts.piece(wheels, i, body);
    body.add(axle);
    train.add(body);
    return { body, axle };
  });
  parts.finish();
  const shared = train.children.filter((m) => m.isInstancedMesh);
  assert.deepEqual(
    shared.map((m) => m.count),
    [4, 4, 4],
  );
  assert.equal(shared[1].instanceMatrix, shared[2].instanceMatrix);
  assert.ok(shared[0].castShadow);
  assert.equal(shared[0].geometry.attributes.position, opaque.geometry.attributes.position);
  assert.equal(shared[0].geometry.index, opaque.geometry.index);
  assert.notEqual(shared[0].material, opaque.material);
  assert.equal(shared[0].material, shared[2].material);
  const windows = cars.map((c) => c.body.children.find((m) => m.material === glass.material));
  assert.ok(windows.every(Boolean) && new Set(windows).size === cars.length);
  assert.equal(cars[0].body.children.filter((n) => n.isMesh).length, 2);
  assert.equal(cars[2].body.children.filter((n) => n.isMesh).length, 1);
  // Rotate on a curve, then reset the floating rail origin.
  for (const x of [160, 0]) {
    cars.forEach(({ body, axle }, i) => {
      body.matrix.makeRotationZ(i / 8).setPosition(x - i * 25, 2 * i, 1);
      axle.matrix.makeRotationY(i + x).setPosition(-3, 0, 0.45);
    });
    parts.update();
    for (let i = 0; i < 4; i++) {
      const { body, axle } = cars[i + 1];
      for (const [mesh, expected] of [
        [shared[0], body.matrix],
        [shared[1], body.matrix.clone().multiply(axle.matrix)],
      ]) {
        const actual = new T.Matrix4();
        mesh.getMatrixAt(i, actual);
        assert.ok(actual.elements.every((v, j) => Math.abs(v - expected.elements[j]) < 1e-5));
        assert.ok(mesh.boundingSphere.containsPoint(new T.Vector3().setFromMatrixPosition(actual)));
      }
    }
  }
  let disposed = 0;
  for (const mesh of shared) mesh.addEventListener('dispose', () => disposed++);
  parts.dispose();
  assert.equal(disposed, shared.length);
  const works = coachBatches(train, (part) => part, true);
  const a = works.piece(shell, 1),
    b = works.piece(shell, 2);
  works.finish();
  assert.notEqual(a.children[0], b.children[0]);
  assert.equal(a.children[0].geometry, b.children[0].geometry);
}

function checkPassengersInFrame(faces) {
  const root = new T.Group();
  root.rotation.x = -Math.PI / 2;
  const crowd = passengers(root, faces);
  const camera = new T.PerspectiveCamera(T.MathUtils.radToDeg(2 * Math.atan(0.5)), 1, 0.035, 1650);
  const eye = new T.Vector3(0, -10, 2),
    aim = new T.Vector3(0, 0, 2);
  camera.position.set(0, 2, 10);
  camera.lookAt(0, 2, 0);
  const pose = new T.Matrix4();
  function frame(xlist) {
    crowd.start(0, 0, false, eye, aim, camera);
    xlist.forEach((x, i) => crowd.add(pose.makeTranslation(x, 0, 1.68), i));
    crowd.finish();
    return root.children.reduce((n, g) => n + (g.visible ? g.count : 0), 0);
  }
  // The nominal visible range at this distance is -5 to +5.
  // Leave a breathing margin so the jaw and arms can overlap the edge.
  assert.equal(frame([-30, -5.13, 0, 5.13, 30]), 3);
  assert.equal(frame([-32, 33]), 0);
  camera.projectionMatrix.elements[8] = 0.5;
  assert.equal(frame([6.87, 7.53]), 2);
  assert.equal(frame([-6.87, -7.53]), 0);
  camera.projectionMatrix.elements[8] = 0;
  camera.lookAt(17, 2, 0);
  aim.x = 17;
  assert.equal(frame([-17, 0, 17]), 1);
  // The seated buffers must not cast additional shadows outside the frame.
  assert.ok(root.children.every((g) => !g.castShadow));
}

export function coachChecks(models) {
  batchChecks();
  const heads = readHeads(binary('Commuters.bin')),
    outfits = readOutfits(binary('Outfits.bin')),
    detail = binary('Travellers.bin'),
    distant = readDistant(detail);
  assert.equal(heads.length, 4);
  assert.equal(outfits.length, 4);
  assert.equal(distant.length, 4);
  assert.throws(() => readDistant(detail.slice(0, -1)));
  checkPassengersInFrame({ heads, outfits, distant });
  for (const [i, head] of heads.entries())
    for (const standing of [true, false]) {
      const person = traveller(standing, i, head, outfits[i]);
      const proxy = distantTraveller(person, distant[i]);
      assert.ok(proxy.index.count < person.index.count * 0.25);
      assert.equal(proxy.attributes.position, person.attributes.position);
      const parts = (g) => new Set(g.index.array.map((v) => g.attributes.region.getX(v)));
      assert.deepEqual(parts(proxy), parts(person));
      checkJaw(person, standing);
      if (!standing) {
        lapContact(person, 26, i === 1);
        lapContact(person, 27, false);
      }
      for (const model of [person, proxy]) {
        const box = mesh(model);
        assert.ok(box.max.z < (standing ? 1.9 : 1) && box.min.z > (standing ? -0.1 : -0.62));
        assert.ok(
          box.min.x > -0.31 && box.max.x < 0.661 && box.max.y < 0.4 && box.min.y > -0.4,
          JSON.stringify({ box, i, standing }),
        );
      }
    }
  for (const near of [true, false]) mesh(passengerChair(near));
  const layout = new Float32Array([
    -3, -1.2, 1.8, 0, -3, 0.68, 1.8, 0, -3, -0.68, 1.8, 0, -3, 1.2, 1.8, 0, -4, -1.2, 1.8, 0, -4, 1.2, 1.8, 0,
  ]);
  const scene = seating([null, layout], 6, 17);
  assert.equal(scene.fill(0).count, 0);
  assert.equal(scene.fill(3).count, 3);
  const mask = scene.cars[1].map((s) => s.occupied);
  assert.equal(scene.fill(6, 1, 4).count, 5);
  assert.ok(!scene.cars[1][4].occupied);
  scene.fill(3);
  assert.deepEqual(
    mask,
    scene.cars[1].map((s) => s.occupied),
  );
  const rows = seatRows(scene.cars[1], 0);
  assert.equal(rows.rows.length, 2);
  assert.deepEqual(
    rows.rows[0].map((s) => s.index),
    [3, 1, 2, 0],
  );
  const g = new Network(models),
    copy = new Network(models);
  const shift = { crowd: 212, km: 515, done: false };
  const sceneState = { shift, position: 0, design: { nose: 1100 }, openDoor: true, door: 1 };
  const step = interchange();
  const start = g.save();
  let stream = step(sceneState, 0);
  assert.equal(stream.walking.length, 8);
  assert.equal(stream.onboard, 204);
  const frozen = structuredClone(stream);
  assert.deepEqual(step(sceneState, 0), frozen);
  stream = step(sceneState, 1);
  assert.ok(stream.walking[0].y < 3.4);
  stream = step({ ...sceneState, openDoor: false, door: 0.48 }, 1);
  assert.equal(stream.onboard, 212);
  assert.equal(stream.walking.length, 0);
  shift.done = true;
  sceneState.position = 515000;
  stream = step({ ...sceneState, openDoor: false, door: 0 }, 0.01);
  assert.equal(stream.onboard, 212);
  stream = step(sceneState, 2);
  assert.ok(stream.walking.length > 0 && stream.onboard < 212);
  assert.equal(step(sceneState, 20).onboard, 0);
  assert.equal(step({ ...sceneState, shift: { crowd: 0 } }, 0.5).walking.length, 0);
  assert.equal(g.save(), start);
  const save = JSON.parse(start);
  save.resume = { home: 0, slot: 0, platform: false, auto: true, view: 2, sky: 0, place: [1, 18] };
  assert.ok(copy.restore(JSON.stringify(save)));
  for (const v of [[-1, 0], [1, 1.1], [99, 22], [1, 500], {}, null, '', []]) {
    save.resume.place = v;
    assert.ok(!copy.restore(JSON.stringify(save)));
  }
  console.log('Character meshes, occupancy, carriage map, boarding, alighting and seat resume passed');
}
