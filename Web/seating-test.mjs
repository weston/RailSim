import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { seating, seatRows } from './seating.js';
import { interchange } from './platform.js';
import { readDistant, readHeads, readOutfits } from './portraits.js';
import { distantTraveller, traveller } from './travellers.js';
import { passengerChair } from './coach.js';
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

export function coachChecks(models) {
  const heads = readHeads(binary('Commuters.bin')),
    outfits = readOutfits(binary('Outfits.bin')),
    detail = binary('Travellers.bin'),
    distant = readDistant(detail);
  assert.equal(heads.length, 4);
  assert.equal(outfits.length, 4);
  assert.equal(distant.length, 4);
  assert.throws(() => readDistant(detail.slice(0, -1)));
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
