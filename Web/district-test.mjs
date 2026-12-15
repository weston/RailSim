import assert from 'node:assert/strict';
import { neighborhood, stride } from './neighborhood.js';

function frames() {
  const data = new Float32Array(1 + 21 * 6);
  data[0] = 1;
  for (let i = 0; i <= 20; i++) {
    data[6 * i + 1] = i * 8;
    data[6 * i + 5] = 1;
  }
  return data;
}

export function districtChecks() {
  const road = frames();
  const run = {
    origin: 'Tokyo',
    destination: 'Osaka',
    km: 515,
    tracks: 1,
    start: 3,
    end: 3,
    industry: [0, 0],
    seed: 1,
  };
  const data = neighborhood(road, run, 0);
  assert.ok(data.buildings >= 36);
  assert.ok(data.vertices.length % stride === 0 && data.indices.length % 3 === 0);
  assert.ok(data.lights.length >= 10 * 7 && data.lights.every(Number.isFinite));
  assert.ok(data.vertices.every(Number.isFinite));
  assert.ok(data.indices.every((n) => n >= 0 && n * stride < data.vertices.length));
  for (let i = 0; i < data.vertices.length; i += stride) {
    const size = Math.hypot(...data.vertices.subarray(i + 3, i + 6));
    assert.ok(Math.abs(1 - size) < 1e-4);
  }
  assert.deepEqual(neighborhood(road, { ...run, seed: 17 }, 0), data);
  assert.equal(neighborhood(new Float32Array(127), run, 0), null);
  // Compare the window positions at Tokyo when approaching from Osaka.
  // 515 km does not divide evenly into 160-metre chunks.
  function skyline(d, sign = 1, offset = 0) {
    const v = d.vertices;
    const observed = [];
    for (let i = 0; i < v.length; i += stride) {
      if (![1, 2, 3, 4].includes(v[i + 11])) continue;
      const x = offset + sign * v[i],
        y = sign * v[i + 1];
      // Stay away from the outer edge of lots owned by the next chunk.
      if (x < 4 || x > 156) continue;
      observed.push([x, y, v[i + 2], v[i + 11]].map((a) => Math.round(a * 100)).join('/'));
    }
    return observed.sort();
  }
  // For the same shopping street, printing onto the sign box should
  // remove exactly one backing quad per label. Check the winding too.
  const previous = neighborhood(road, run, 1);
  const street = neighborhood(road, { ...run, scenery: { sections: ['city', 'city'] } }, 1);
  assert.equal(street.buildings, previous.buildings);
  assert.deepEqual(street.lights, previous.lights);
  const { vertices: v, indices } = street;
  let labels = 0,
    east = 0,
    west = 0;
  for (let i = 0; i < indices.length; i += 3) {
    const a = stride * indices[i],
      b = stride * indices[i + 1],
      c = stride * indices[i + 2];
    if (v[a + 11] !== 7) continue;
    const cross = (p, q) =>
      (v[b + p] - v[a + p]) * (v[c + q] - v[a + q]) - (v[c + p] - v[a + p]) * (v[b + q] - v[a + q]);
    assert.ok(cross(1, 2) * v[a + 3] + cross(2, 0) * v[a + 4] > 0, 'inward-facing shop sign');
    if (v[a + 3] > 0.9) east++;
    if (v[a + 3] < -0.9) west++;
    labels++;
  }
  assert.ok(east > 0 && east === west);
  assert.equal(previous.indices.length - indices.length, labels * 3);

  const layout = skyline(data);
  assert.ok(layout.length > 500);
  const reverse = { ...run, origin: 'Osaka', destination: 'Tokyo' };
  const arriving = [3217, 3218]
    .flatMap((id) => skyline(neighborhood(road, reverse, id), -1, 515000 - id * 160))
    .sort();
  assert.deepEqual(arriving, layout);
  assert.deepEqual(skyline(neighborhood(road, run, 0, true)), layout);
  assert.notDeepEqual(skyline(neighborhood(road, { ...run, origin: 'Nagoya' }, 0)), layout);
  assert.ok(neighborhood(road, { ...run, industry: [1, 1] }, 0).buildings < data.buildings);
  const district = neighborhood(road, { ...run, works: [1, 0] }, 0);
  assert.ok(district.buildings < data.buildings);
  // Keep towers out of the rolling mill, including a return journey that
  // straddles two chunks. A second furnace fits inside the original site.
  function obstructions(d, offset = 0) {
    const v = d.vertices;
    for (let i = 0; i < v.length; i += stride) {
      const x = offset ? offset - v[i] : v[i],
        y = v[i + 1];
      if (x > 4 && x < 156 && y < -25 && y > -116 && v[i + 2] > 2) return true;
    }
    return false;
  }
  assert.ok(obstructions(data));
  assert.ok(!obstructions(district));
  assert.deepEqual(neighborhood(road, { ...run, works: [2, 0] }, 0), district);
  for (const id of [3217, 3218]) {
    const town = neighborhood(road, { ...reverse, works: [0, 2] }, id);
    assert.ok(!obstructions(town, 515000 - id * 160));
  }
  const town = { ...run, start: 0 };
  assert.ok(neighborhood(road, town, 0).buildings < data.buildings);
  console.log('City geometry, independent lots, growth, yard clearances and matching return journey passed');
}
