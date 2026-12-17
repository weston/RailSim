// Exercise the same ticket, WebAssembly and streamed scenery used on the
// site, without a server or GPU. Run after Scripts/web.sh build.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import * as T from 'three';
import start from '../BuildLocal/Web/core.mjs';
import { routes } from './routes.js';
import { Rides, distanceOf } from './rides.js';
import { rideTrip } from './ride-trip.js';
import { journeys } from './route-scenery.js';
import { clearance } from './route-clearance.mjs';
import { compareShapes } from './route-shape-checks.mjs';
import { checkReflection } from './route-reversal.mjs';
import { terminalPlatform, throughPlatform } from './route-platform-checks.mjs';
import { checkFootprint } from './route-motion-checks.mjs';
import { checkPlantings } from './route-hillside-checks.mjs';
import { checkBranches } from './route-branch-checks.mjs';
import { checkStations } from './route-station-checks.mjs';
import { waterfront, checkDock, checkContainers, checkGreatGate } from './route-water-checks.mjs';
import { checkLoop, checkPassing, loopOffset } from './route-loop-checks.mjs';
import { moments } from './route-sights.mjs';
import { viewpoint } from './route-viewpoints.mjs';
import { shots, galleries } from './route-frames.mjs';
import { shortProfile, plotIndex, contact, beds, panel } from './route-profile.js';
import { profile, terrainGrid } from './survey.js';
import { cameraLocation, skyline, readPeaks, restorePeaks } from './geography.js';
import { unzlibSync } from 'fflate';
import { woodland } from './woodland.js';
import { wayside } from './wayside.js';
import { sleepers } from './route-sleepers.js';
import { checkCrossing, checkHinges } from './route-crossing-checks.mjs';
import { railGeometry } from './sculpt.js';

const core = await start({ wasmBinary: await readFile('BuildLocal/Web/core.wasm') });
const packed = await readFile('BuildLocal/Web/Art/Peaks.bin');
const data = restorePeaks(unzlibSync(packed));
assert.deepEqual(Buffer.from(data), await readFile('Art/Peaks.bin'));
const elevations = data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength);
const peaks = readPeaks(elevations);
assert.equal(peaks.size, 9);
assert.throws(() => readPeaks(elevations.slice(0, -1)));
for (const [name, peak] of peaks) {
  assert.ok(peak.x > 1740 && peak.x < 1870 && peak.y > 720 && peak.y < 860, name);
  const h = Math.max(...peak.data) * 12;
  assert.ok(h > 950 && h < 3100, name);
}
const { models } = core.catalogue();
const local = wayside(woodland(null), undefined, models);
checkStations();
checkContainers();
checkBranches();
checkPlantings();
const shapes = compareShapes(core);
const positions = new Set(),
  sequences = new Set();
let cells = 0,
  instances = 0;
const near = (a, b, eps = 0.0003) => assert.ok(Math.abs(a - b) < eps, a + ' != ' + b);

// The short skyline corrects one strip in Harima. Everything outside
// it, including the small islands on the Bisan run, stays identical.
const national = terrainGrid(),
  horizon = skyline(national);
assert.deepEqual(national, terrainGrid());
assert.deepEqual(horizon.subarray(0, 1499 * 2048 + 751), national.subarray(0, 1499 * 2048 + 751));
assert.deepEqual(horizon.subarray(1499 * 2048 + 767), national.subarray(1499 * 2048 + 767));
assert.ok(Math.max(...horizon.slice(1499 * 2048 + 751, 1499 * 2048 + 767)) < 10);
assert.deepEqual(
  horizon.slice(1482 * 2048 + 774, 1482 * 2048 + 801),
  national.slice(1482 * 2048 + 774, 1482 * 2048 + 801),
);

// Create an isolated, valid test profile using the same unlimited-money
// option and purchase checks as the game. Never open a player's storage.
const fleet = new Rides(models);
fleet.unlimited = true;
while (fleet.offers.length) assert.ok(fleet.build(fleet.offers[0].id));
assert.equal(fleet.s.lines.length, routes.length);
for (const m of models) if (!fleet.s.trains.includes(m.code)) assert.ok(fleet.buyTrain(m.code));
const unlocked = fleet.save();
function testBook(id, reverse, train) {
  const book = new Rides(models);
  assert.ok(book.read(unlocked));
  assert.ok(book.chooseTrain(train));
  assert.ok(book.chooseLine(id));
  if (book.line.reverse !== reverse) assert.ok(book.swap());
  return book;
}

function ticket(id, reverse, train, full = false) {
  const book = testBook(id, reverse, train);
  book.s.full = full;
  return rideTrip(book);
}

function resumed(id) {
  let book = testBook(id, false, 'N700S');
  const originals = [];
  for (const [from, to, f] of [
    [routes[id].a, routes[id].b, 0.31],
    [routes[id].b, routes[id].a, 0.68],
  ]) {
    assert.ok(book.chooseJourney(from, to));
    assert.equal(book.line.id, id);
    const run = rideTrip(book);
    const position = run.km * 1000 * f;
    assert.ok(book.update(run.trip, { position, speed: 44, auto: true, view: 3 }));
    originals.push({ from, to, f, run });
  }
  const saved = book.save();
  book = new Rides(models);
  assert.ok(book.read(saved));
  assert.ok(book.chooseTrain('C11'));
  for (const { from, to, f, run } of originals) {
    assert.ok(book.chooseJourney(from, to));
    const trip = rideTrip(book);
    near(trip.progress, f, 1e-8);
    assert.equal(trip.origin, from);
    assert.equal(trip.km, run.km);
    assert.equal(trip.tracks, run.tracks);
    assert.deepEqual(trip.profile, run.profile);
    assert.deepEqual(trip.course, run.course);
    assert.deepEqual(trip.scenery, run.scenery);
    assert.equal(trip.code, 'C11');
    assert.ok(core.beginRun(trip.t.model, trip.limit, trip.t.load, true) && core.useRoute(trip));
    near(core.status().position, f * trip.km * 1000, 0.01);
    core.endRun();
  }
}

// Resume a first-lesson ticket with the longest Shinkansen. The train
// may change, the saved metres and the sites along the way may not.
function longerFormation(id, reverse, metres) {
  const book = testBook(id, reverse, 'E233');
  if (metres > distanceOf(id) * 1000) book.start().metres = metres;
  const trip = rideTrip(book);
  const position = Math.floor(trip.km * 400);
  assert.ok(book.update(trip.trip, { position, speed: 32, auto: true, view: 1 }));
  const restored = new Rides(models);
  assert.ok(restored.read(book.save()));
  assert.ok(restored.chooseTrain('N700S'));
  const run = rideTrip(restored);
  assert.equal(run.km, trip.km);
  near(run.progress * run.km * 1000, position);
  assert.deepEqual(run.scenery, trip.scenery);
  assert.equal(run.code, 'N700S');
  return run;
}

function rail(road, i) {
  return Array.from(road.slice(1 + i * 6, 7 + i * 6));
}

// Each casting has a support and two or three steel rail seats. The streamed
// matrices must agree with the survey every 16 m, and with near-field
// fasteners computed in the current (not the future chunk's) origin.
const castings = Object.values(beds).map((bed) => core.world('sleeper', bed, 0));
const surfaces = core.surfaces(0);
const waterId = surfaces.findIndex((m) => m.name === 'Water');
for (const casting of castings) assert.equal(casting.length, 2);
// Trackwork swaps the fastening geometries in place between tickets.
// Every finish must stay in the same draw slot with three sets of clips.
const ordinary = core.world('clamp', beds.flat, 0);
const shared = core.world('clamp', beds.dual, 0);
assert.deepEqual(
  shared.map((m) => m.id),
  ordinary.map((m) => m.id),
);
for (const [i, mesh] of shared.entries()) {
  assert.equal(mesh.indices.length * 2, ordinary[i].indices.length * 3);
}
const seats = (bed) => castings[bed].find((part) => surfaces[part.id].name === 'Iron');
assert.equal(seats(beds.dual).indices.length * 2, seats(beds.flat).indices.length * 3);
// Put each surface through both detail changes. In particular, a missing
// top would make all timber sleepers vanish beyond the first cell.
const checkedTops = new Set();
const addTies = sleepers(core, (parts) => ({
  children: parts.map((part) => ({ geometry: railGeometry(part), material: surfaces[part.id] })),
}));
function checkTops(chunk, bed, verge) {
  if (checkedTops.has(bed)) return;
  checkedTops.add(bed);
  const group = new T.Group();
  group.userData.road = verge;
  addTies(group, chunk, bed);
  const seats = group.children.find((m) => m.material.name === 'Iron');
  const casting = group.children.find((m) => m !== seats);
  assert.equal(seats.instanceMatrix === casting.instanceMatrix, !panel(bed));
  assert.equal(seats.count * 16, core.sleeperFrames(chunk).length);
  assert.equal(casting.count, panel(bed) ? core.panelFrames(chunk).length / 16 : seats.count);
  // Reusing the native scratch array must leave both visible meshes intact.
  const stored = seats.instanceMatrix.array.slice();
  core.sleeperFrames(chunk + 1);
  assert.deepEqual(seats.instanceMatrix.array, stored);
  const near = casting.geometry;
  for (const phone of [false, true]) {
    group.userData.ties({ x: 1000 }, phone);
    assert.ok(!seats.visible);
    const reduced = casting.geometry;
    const panels = bed === beds.frame ? 5 : panel(bed) ? 3 : 1;
    assert.equal(reduced.index.count, panels * 6, 'distant rail bed ' + bed);
    for (let i = 0; i < reduced.index.count; i++)
      assert.ok(Math.abs(reduced.attributes.position.getZ(reduced.index.getX(i)) + 0.191) < 0.0001);
    group.userData.ties({ x: 80 }, phone);
    assert.ok(seats.visible);
    assert.equal(casting.geometry, near);
  }
  for (const mesh of group.children) mesh.dispose();
}
function checkTies(chunk, run, road, verge, label, base) {
  checkTops(chunk, run.profile[chunk][9], verge);
  const { tracks, openSpacing, course } = run;
  const level = course[0][0],
    length = run.km * 1000,
    rows = 160 / run.railPitch;
  const normal = (m) => Math.hypot(m[0], m[1], m[2]);
  assert.ok(tracks === 1 ? !openSpacing : openSpacing >= 4.4 && openSpacing <= 12);
  if (run.localPair) assert.equal(openSpacing, 12);
  else if (tracks === 2 && level <= 132 && length >= 1280) assert.ok(openSpacing <= 5, label);
  const frames = core.sleeperFrames(chunk);
  const outerCount = rows * tracks * 16;
  let used = outerCount;
  if (run.loop) {
    for (let i = 0; i < rows; i++) {
      const gap = loopOffset(run, chunk * 160 + i * run.railPitch);
      if (Math.abs(gap) < 2.6) continue;
      for (let k = 0; k < 3; k++) {
        const index = 16 * i + k;
        near(frames[used + 12 + k], frames[index + 12] + gap * frames[index + 4], 0.00035);
      }
      near(normal(frames.subarray(used)), 1);
      used += 16;
    }
  }
  if (run.localPair) {
    // The first two columns serve the through and oncoming trains.
    // All full-length inner sleepers follow them in the same buffer.
    const start = 40 * Math.ceil((level + 8) / 40);
    for (let i = 0; i < rows; i++) {
      const s = chunk * 160 + i * run.railPitch;
      const u = Math.min(1, (Math.min(s, length - s) - start) / 120);
      const gap = 4 * u * u * (3 - 2 * u);
      if (u <= 0 || gap < 2.6) continue;
      for (const t of [0, 1]) {
        const index = 16 * (i * 2 + t);
        for (let k = 0; k < 3; k++)
          near(
            frames[used + 12 + k],
            frames[index + 12 + k] + (t ? -gap : gap) * frames[index + 4 + k],
            0.00035,
          );
        near(normal(frames.subarray(used)), 1);
        used += 16;
      }
    }
  }
  assert.equal(frames.length, used, label);
  assert.ok(frames.every(Number.isFinite), label);
  for (let j = 0; j < 10; j++) {
    const p = rail(road, 2 * j),
      outer = rail(verge, 2 * j);
    const s = 160 * chunk + 16 * j,
      d = Math.min(s, length - s);
    const gap = tracks === 1 ? 0 : 12 - 2 * Math.hypot(outer[0] - p[0], outer[1] - p[1]);
    assert.ok(gap + 0.0003 >= openSpacing && gap <= 12, label + ' track spacing');
    if (d <= level) near(gap, tracks === 1 ? 0 : 12);
    if (d >= level + run.approachLength || d === length / 2) near(gap, openSpacing);
    if (['seto', 'tama'].includes(run.scenery.sections[plotIndex(run, chunk)])) near(gap, openSpacing);
    for (let t = 0; t < tracks; t++) {
      // A slab begins half a pitch before the first rail seat. Recover
      // the pose at the same 16 m mark using the two nearest fixings.
      const row = (16 * j) / run.railPitch - (rows === 256 ? 0.5 : 0);
      const first = Math.max(0, Math.floor(row));
      const i = 16 * (first * tracks + t);
      const at = (k) => frames[i + k] + (row - first) * (frames[i + 16 * tracks + k] - frames[i + k]);
      const f = frames.subarray(i, i + 16);
      near(normal(f), 1);
      near(normal(f.subarray(4)), 1);
      near(normal(f.subarray(8)), 1);
      near(f[0] * f[4] + f[1] * f[5] + f[2] * f[6], 0);
      for (let k = 0; k < 3; k++) {
        const sign = t && run.profile[chunk][9] === beds.dual ? -1 : 1;
        if (!t || d <= level || d >= level + run.approachLength) near(at(4 + k), sign * p[k + 3]);
        near(at(12 + k), p[k] + gap * t * p[k + 3], rows === 256 ? 0.001 : 0.0003);
      }
      assert.equal(frames[i + 15], 1);
    }
  }
  // Both views borrow the same scratch buffer. Keep a copy of one tie.
  const last = frames.slice(outerCount - 16 * tracks, outerCount);
  const clips = core.fasteningFrames(rows * (chunk + 1) - 1, 1);
  for (let i = 0; i < last.length; i++)
    near(last[i] + (i % 16 === 12 ? chunk * 160 - base : 0), clips[i], 0.003);
}

// Compare real curved, graded vertices as well as anchor points. Native
// meshes are track-major, instanced frames interleave the two tracks.
function compareSleepers(chunk, run, parts, label) {
  const { tracks } = run;
  const bed = run.profile[chunk][9],
    rows = 160 / run.railPitch;
  const count = panel(bed) ? 32 : rows;
  const casting = castings[bed];
  const original = core.world('route', chunk, 0);
  const total = (pieces) => pieces.reduce((sum, m) => sum + m.indices.length, 0);
  const expected = casting.reduce(
    (n, piece) => n + piece.indices.length * (surfaces[piece.id].name === 'Iron' ? rows : count),
    0,
  );
  const columns = run.localPair ? 4 : tracks;
  // The switching section adds only the ties beyond the long bearers.
  const extra = run.loop ? core.sleeperFrames(chunk).length / 16 - rows : 0;
  const added = extra * casting.reduce((n, part) => n + part.indices.length, 0);
  assert.equal(total(original) - total(parts), expected * columns + added, label);
  // All other surfaces must survive the change in element width exactly.
  for (const part of parts) {
    if (casting.some((piece) => piece.id === part.id)) continue;
    const source = original.find((piece) => piece.id === part.id);
    assert.equal(source.indices.BYTES_PER_ELEMENT, 4);
    assert.deepEqual(new Uint32Array(part.indices), source.indices, label + ' triangle order');
  }
  const id = surfaces.findIndex((m) => m.name === (bed === beds.timber ? 'Timber' : 'Sleeper'));
  const concrete = casting.find((m) => m.id === id).vertices;
  const dense = original.find((m) => m.id === id).vertices;
  const ties = panel(bed) ? core.panelFrames(chunk) : core.sleeperFrames(chunk);
  assert.equal(ties.length, 16 * (count * columns + extra));
  for (let t = 0; t < tracks; t++)
    for (const n of [0, Math.floor(count / 2), count - 1]) {
      const start = 16 * (n * tracks + t);
      const base = (count * t + n) * concrete.length;
      for (let j = 0; j < concrete.length; j += 8)
        for (let k = 0; k < 3; k++) {
          const i = start + k;
          near(
            dense[base + j + k],
            ties[i] * concrete[j] +
              ties[i + 4] * concrete[j + 1] +
              ties[i + 8] * concrete[j + 2] +
              ties[i + 12],
          );
        }
    }
}

function measure(run) {
  const name = run.origin + '–' + run.destination + ' ' + run.code + ' ' + run.km + 'km';
  const length = run.km * 1000;
  assert.ok(core.beginRun(run.t.model, run.limit, run.t.load, true) && core.useRoute(run), name);
  const base = Math.floor(core.status().position / 160) * 160;
  const textures = core.routeTextures();
  assert.ok(textures.Canopy, name + ' wayside tree texture');
  if (run.loop) checkLoop(run, models, core);
  if (run.code === 'E233') checkPassing(run, models, core);
  const inspect = clearance(core, run);
  const intermediate = throughPlatform(run, surfaces, name);
  const reach = models[run.t.model].ridePlatform;
  assert.ok(reach >= 110 && run.course[0][0] >= reach + 8, name);
  const points = [];
  let pool;
  for (let chunk = 0; chunk < length / 160; chunk++) {
    const road = core.roadside(chunk);
    const label = name + ' cell ' + chunk;
    const [, , type, , , , left, right] = run.profile[chunk];
    const water = [1, 4].includes(type) || [left, right].some((side) => [8, 9, 12].includes(side));
    assert.equal(road.length, water ? 128 : 127, label + ' waterline');
    if (water && pool !== undefined) near(road[127], pool);
    pool = road[127];
    for (let i = 0; i <= 20; i++) {
      const sample = rail(road, i);
      sample[0] += chunk * 160;
      assert.ok(sample.every(Number.isFinite), label);
      const [x, y, z, lx, ly] = sample;
      near(Math.hypot(lx, ly), 1);
      if (points.length) {
        const prev = points.at(-1);
        if (!i) {
          for (let j = 0; j < 6; j++) near(sample[j], prev[j]);
          continue;
        }
        near(Math.hypot(x - prev[0], y - prev[1], z - prev[2]), 8, 0.001);
        assert.ok(Math.abs(z - prev[2]) < 0.25, label + ' grade');
        assert.ok(Math.abs(lx - prev[3]) < 0.018, label + ' abrupt turn');
      }
      const at = points.length * 8;
      if (at <= reach + 8 || at >= length - reach - 8) near(lx, 0);
      points.push(sample);
    }
    cells++;
    const verge = core.vergeFrames(chunk);
    near(verge.length, road.length);
    checkTies(chunk, run, road, verge, label, base);
    const group = new T.Group();
    group.userData.road = verge;
    local.add(group, run, chunk, run.reverse);
    if (run.scenery.sections[plotIndex(run, chunk)] === 'dock') checkDock(group, run.reverse, label);
    if (run.edge === 35) checkGreatGate(group, run, plotIndex(run, chunk), label);
    group.userData.motion?.forEach((move) => move(0));
    instances += inspect(group, chunk, label);
    // Sample articulated scenery through its range of movement. This
    // includes a passing aircraft driven by progress and cable cars that
    // can occupy either end of the line when a ride is resumed.
    if (group.userData.motion)
      for (let step = 1; step <= 24; step++) {
        const t = step * 2.85,
          position = chunk * 160 + (step - 12) * 30;
        group.userData.motion.forEach((move) => move(t, position));
        inspect(group, chunk, label + ' motion ' + step, true);
      }
    const compare = run.code === 'E233' && chunk === Math.floor(length / 320);
    const fromEnd = length - 160 * (chunk + 1);
    if (run.code === 'E233' || type || intermediate?.covers(chunk) || chunk === 0 || fromEnd < reach) {
      const meshes = core.world('route', chunk, 1);
      intermediate?.inspect(meshes, chunk, road, verge);
      if (fromEnd < reach) terminalPlatform(meshes, surfaces, road, fromEnd, reach, label);
      if (compare) compareSleepers(chunk, run, meshes, label);
      if (water) {
        const waterMesh = meshes.find((m) => m.id === waterId);
        assert.ok(waterMesh, label + ' missing water');
        for (let i = 2; i < waterMesh.vertices.length; i += 8) near(waterMesh.vertices[i], pool);
      }
      assert.ok(meshes.length > 0, label);
      for (const entry of meshes) {
        const surface = surfaces[entry.id];
        for (const key of [surface.name, surface.map])
          assert.notEqual(textures[key], false, label + ' missing texture for ' + surface.name);
        assert.ok(entry.vertices.every(Number.isFinite), label + ' vertices');
        const width = entry.vertices.length / 8 <= 65535 ? 2 : 4;
        assert.equal(entry.indices.BYTES_PER_ELEMENT, width, label + ' element size');
        assert.ok(
          entry.indices.every((i) => i < entry.vertices.length / 8),
          label + ' indices',
        );
      }
    }
    group.traverse((o) => {
      if (!o.userData.shared) o.geometry?.dispose();
      if (o.isInstancedMesh) o.dispose();
    });
  }
  intermediate?.finish();
  const depth = 1 + Math.floor((reach + 8) / 8);
  for (const side of [points.slice(0, depth), points.slice(-depth)])
    for (const sample of side) near(sample[2], side[0][2]);
  assert.ok(
    points.some((sample) => Math.abs(sample[3]) > 0.025),
    name + ' straight',
  );
  // Finish each short service in the actual simulation. A different
  // alignment must still bring the train to rest on its original mark.
  assert.ok(core.command('journeyPower', 1));
  core.command('warp', 8);
  let at = 0;
  for (let t = 0; t < 480; t++) {
    const pose = core.step(0.125, 0, 0, false, false, 0, 0);
    assert.ok(pose.every(Number.isFinite), name + ' camera');
    const status = core.status();
    assert.ok(status.position >= at && status.position <= length + 0.01, name + ' position');
    at = status.position;
    if (!status.speed && at >= length - 2) break;
  }
  assert.ok(at >= length - 2 && core.status().speed === 0, name + ' finish');
  core.endRun();
  return points;
}

const ids = Object.keys(journeys).map(Number);
// A child can resume even the shortest older ticket in a 16-car train.
// Keep a whole platform and its approach steps clear in either direction.
const platformCells = Math.ceil((Math.max(...models.map((m) => m.ridePlatform)) + 4) / 160);
const driverViews = galleries.flatMap(([, , rows]) => rows);
assert.deepEqual(
  driverViews.map(([id]) => id).sort((a, b) => a - b),
  ids,
  'Two Driver views for every route',
);
for (const [id, out, back, phone] of driverViews)
  for (const point of [out, back, phone])
    assert.ok(Number.isInteger(point) && point > 0 && point < 100, 'Driver view on ' + id);
assert.deepEqual(
  ids,
  routes.map((route) => route.id),
  'Every ride must have a journey',
);
assert.deepEqual(
  moments.map(([id]) => id),
  routes.map(({ id }) => id),
);
assert.equal(new Set(moments.map(([, keys]) => keys)).size, routes.length);
for (const [id, keys, out, back, returning = keys] of moments) {
  const { sights, places } = journeys[id];
  for (const key of new Set((keys + ' ' + returning).split(' ')))
    assert.ok(
      journeys[id].loop?.[1] === key || [...sights, ...places].some(([, name]) => name === key),
      id + ' ' + key,
    );
  for (const point of [out, back]) assert.ok(point > 0 && point < 100);
}

// Exercise the cab guide even in the headless ride tests. A different
// window may need an earlier picture of the same subject. Check that
// both proposed views belong to this ticket before rendering them.
function checkViewpoints(id, code, { km, scenery }) {
  const metres = Math.round(km * 1000);
  const present = new Set([...scenery.sections, ...scenery.sights.map((s) => s.kind)]);
  if (scenery.meet) present.add(scenery.meet.code);
  if (present.has('kayanuma')) present.add('feedingGround');
  for (const reverse of [false, true]) {
    const label = code + ' route ' + id + (reverse ? ' back' : ' out');
    const wide = viewpoint(code, id, reverse, metres);
    const portrait = viewpoint(code, id, reverse, metres, 'phone');
    assert.equal(wide.keys, portrait.keys, label);
    for (const key of wide.keys.split(' ')) assert.ok(present.has(key), label + ' missing ' + key);
    for (const { percent } of [wide, portrait]) assert.ok(percent > 0 && percent < 100, label);
  }
}

let lengths = 0,
  compatible = 0;
for (const id of ids) {
  const route = routes[id];
  const plan = journeys[id];
  const checkWater = waterfront(ticket(id, false, 'E233'));
  if (plan.peak) assert.ok(peaks.has(plan.peak), plan.peak);
  assert.ok(plan.focus >= 0 && plan.focus <= 1 && Number.isFinite(plan.bearing ?? 0));
  assert.equal(shots(id).length, 12, route.name + ' comparison frames');
  resumed(id);
  assert.ok(plan.sights.length > 0 && plan.places.length >= 3, route.name);
  for (const series of [plan.bends, plan.places]) {
    for (let i = 1; i < series.length; i++) assert.ok(series[i][0] > series[i - 1][0], route.name + ' order');
    assert.ok(series[0][0] >= 0 && series.at(-1)[0] < 100);
  }
  // Check all real ticket lengths. Three train classes get a second pass
  // through the native track builder and both versions of the scenery.
  const alignments = new Map();
  const distances = new Set([distanceOf(id)]);
  const trains = new Set(['E233', 'N700S', 'C11']);
  for (const { code } of models) {
    const run = ticket(id, false, code);
    checkViewpoints(id, code, run);
    if (alignments.has(run.km))
      assert.deepEqual(run.course, alignments.get(run.km), 'train-dependent course');
    else {
      alignments.set(run.km, run.course);
      shapes.check(id, run, ticket(id, true, code));
    }
    const platform = models[run.t.model].ridePlatform;
    const count = run.scenery.sections.length;
    for (let j = 0; j < Math.ceil((platform + 4) / 160); j++) {
      assert.equal(run.profile[j][2], 0, 'structure at ' + run.origin + ' for ' + code);
      assert.equal(run.profile[count - 1 - j][2], 0, 'structure at ' + run.destination + ' for ' + code);
    }
    if (process.env.ALL_LENGTHS && !distances.has(run.km)) trains.add(code);
    distances.add(run.km);
    if (plan.crossing) {
      checkHinges(run, models);
      checkHinges(ticket(id, true, code), models);
    }
    if (run.scenery.meet) {
      if (run.scenery.meet.waiting) checkLoop(run, models);
      else assert.equal(run.tracks, 2, 'passing train on a single track');
      assert.ok(models.some((m) => m.code === run.scenery.meet.code));
    }
  }
  lengths += distances.size;
  // Also include historical train lengths. The save reader accepts
  // every 160 m step above the original length through 10.24 km.
  for (let m = distanceOf(id) * 1000; m <= 10240; m += 160) {
    const km = m / 1000;
    compatible++;
    if (process.env.SAVED_LENGTHS && m > distanceOf(id) * 1000) {
      for (const reverse of [false, true]) measure(longerFormation(id, reverse, m));
    }
    const a = shortProfile(route, km, false),
      b = shortProfile(route, km, true);
    checkWater(a);
    for (const run of [a, b]) {
      for (let i = 0; i < platformCells; i++)
        assert.equal(run.profile[i][2], 0, route.name + ' platform obstruction at ' + m + ' m');
    }
    checkCrossing(plan, a, b, route, m);
    assert.deepEqual(a.through, b.through);
    assert.equal(!!a.loop, id === 10);
    assert.equal(a.loop, b.loop);
    assert.equal(a.tracks, b.tracks);
    assert.equal(a.openSpacing, b.openSpacing);
    for (const r of [a, b]) assert.equal(!!r.localPair, id === 28, 'four tracks at Yamazaki');
    assert.equal(a.approachLength, b.approachLength);
    assert.equal(a.tracks, [10, 15, 16, 24, 43, 45, 50].includes(id) ? 1 : 2);
    assert.equal(
      a.profile.some((k) => k[8] === contact.open),
      !!plan.unwired,
      route.name,
    );
    assert.equal(a.profile.length, Math.round((km * 1000) / 160) + 1);
    for (let i = 0; i < a.profile.length - 1; i++) {
      const x = a.profile[i],
        y = b.profile.at(-i - 2);
      assert.equal(x[2], y[2]);
      assert.equal(x[6], y[7]);
      assert.equal(x[7], y[6]);
      assert.equal(x[8], y[8]);
      assert.equal(x[9], y[9]);
      assert.ok(Object.values(beds).includes(x[9]));
      assert.equal(x[9] === beds.dual, id === 12, 'shared rails only on the short Seikan ride');
      assert.ok(Object.values(contact).includes(x[8]));
      if (id === 28) assert.equal(x[8], contact.truss, 'one portal over all four tracks');
      if (a.tracks === 1) assert.ok(x[8] === contact.open || x[8] === contact.bracket);
    }
    for (const run of [a, b]) {
      for (const sight of run.scenery.sights) {
        checkFootprint(run.scenery, sight);
        const index = Math.floor(sight.at / 160);
        const group = run.profile[run === b ? run.scenery.sections.length - 1 - index : index];
        assert.notEqual(group[2], 2, route.name + ' at ' + km + ' km buried ' + sight.kind);
        if (sight.kind === 'dryDock') {
          const { sections } = run.scenery;
          // From Hiroshima the tunnel must open before the dock fills
          // the windscreen, even after rounding the portal to a cell.
          const portal = sections.indexOf('tunnel', index) * 160;
          assert.ok(portal - sight.at >= 200, 'Onomichi gantries hidden by the portal at ' + m);
          for (const x of [-52, 52])
            assert.equal(sections[Math.floor((sight.at + x) / 160)], 'channel', 'Slipway beyond the quay');
        }
        if (sight.kind === 'deer')
          for (const s of [sight.at - 25, sight.at + 25])
            assert.equal(run.scenery.sections[Math.floor(s / 160)], 'deerPark', 'herd outside the lawn');
        if (sight.kind === 'boreHood')
          for (const s of [sight.at - 31, sight.at + 31]) {
            const cell = Math.floor(s / 160);
            const location = run === b ? run.scenery.sections.length - 1 - cell : cell;
            assert.notEqual(run.profile[location][2], 2, route.name + ' gallery crosses tunnel wall');
          }
      }
      for (const [j, k] of run.course.entries()) {
        assert.ok(k.every(Number.isFinite));
        if (j) assert.ok(k[0] > run.course[j - 1][0], route.name + ' ordered course');
      }
    }
  }
  for (const reverse of [false, true]) {
    measure(longerFormation(id, reverse));
    const survey = profile(route, reverse);
    for (const code of ['E233', 'N700S', 'C11']) {
      const full = ticket(id, reverse, code, true);
      assert.equal(full.km, route.km);
      assert.deepEqual(full.profile, survey);
      assert.equal(full.tracks, id === 50 ? 1 : 2);
      assert.ok(!full.course && !full.scenery);
      full.progress = 0.5;
      assert.ok(core.beginRun(full.t.model, full.limit, full.t.load, true) && core.useRoute(full));
      near(core.status().position, route.km * 500, 0.01);
      assert.ok(core.step(0, 0, 0, false, false, 0, 0).every(Number.isFinite));
      for (const f of [0, 0.25, 0.5, 0.75, 1]) {
        const chunk = Math.floor((route.km * 1000 * f) / 160);
        assert.ok(core.roadside(chunk).every(Number.isFinite));
      }
      core.endRun();
    }
  }
  for (const train of trains) {
    const out = ticket(id, false, train),
      back = ticket(id, true, train);
    const n = out.km * 1000;
    assert.equal(n % 160, 0);
    assert.deepEqual(out.course, back.course);
    assert.equal(out.scenery.peak, plan.peak);
    assert.deepEqual(out.scenery, shortProfile(route, out.km, false).scenery);
    assert.deepEqual(out.scenery.sections, back.scenery.sections);
    assert.deepEqual(out.scenery.sights, back.scenery.sights);
    if (out.scenery.meet) near(out.scenery.meet.at + back.scenery.meet.at, n);
    for (let i = 0; i < n / 160; i++) assert.equal(plotIndex(out, i), plotIndex(back, n / 160 - 1 - i));
    for (const f of out.scenery.sights) {
      assert.notEqual(out.profile[Math.floor(f.at / 160)][2], 2, route.name + ' buried ' + f.kind);
    }
    if (train === 'E233') {
      checkReflection(local, out, back);
      positions.add(JSON.stringify(out.course));
      sequences.add(JSON.stringify([out.scenery.sections, out.scenery.sights.map((v) => v.kind)]));
    }
    const a = measure(out),
      b = measure(back).reverse();
    const geo = cameraLocation(out),
      rev = cameraLocation(back);
    for (let i = 0; i < a.length; i++) {
      near(a[i][0] + b[i][0], n);
      near(a[i][1], -b[i][1]);
      near(a[i][2], b[i][2]);
      near(a[i][3], b[i][3]);
      const forward = geo(a[i][0], a[i][1]),
        reverse = rev(b[i][0], b[i][1]);
      for (const k of [0, 1]) near(forward.point[k], reverse.point[k], 1e-8);
      near(forward.heading, geo(0).heading);
    }
  }
}
if (ids.length === routes.length) assert.equal(checkedTops.size, Object.keys(beds).length);
assert.equal(positions.size, ids.length);
assert.equal(sequences.size, ids.length);
if (process.env.SHAPES === '1') console.log(shapes.results);
console.log(
  ids.length +
    ' routes in both directions, ' +
    lengths +
    ' current lengths, ' +
    compatible +
    ' compatible lengths and full surveys, ' +
    cells +
    ' cells, ' +
    instances +
    ' instances passed',
);
