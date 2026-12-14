import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { Network } from './network.js';
import { places, atPlace, stamp, pose } from './landmarks.js';
import { trainsAt, forecast, travel } from './scenic.js';
import { cameraLocation, mercator, readHeights } from './geography.js';
import { terrainGrid, elevation, profile } from './survey.js';
import { backup, decode } from './saves.js';

export function scenicChecks(models) {
  const bytes = readFileSync(new URL('../Art/Highlands.bin', import.meta.url));
  const input = bytes.buffer.slice(bytes.byteOffset, bytes.byteOffset + bytes.byteLength);
  const mountains = readHeights(input);
  assert.deepEqual([mountains.width, mountains.height, mountains.peak], [1280, 1024, 3744]);
  const summit = mercator([138.727, 35.36]);
  assert.ok(Math.hypot(mountains.apex[0] - summit[0], mountains.apex[1] - summit[1]) < 0.4);
  assert.throws(() => readHeights(input.slice(0, -2)));
  assert.throws(() => readHeights(input.slice(0, 11)));
  const invalid = input.slice(0);
  new Uint8Array(invalid)[0] = 0;
  assert.throws(() => readHeights(invalid));
  const grid = terrainGrid();
  const g = new Network(models);
  const route = g.routes[0],
    point = places[0].km * 1000;
  const forward = cameraLocation(route)(point);
  const other = cameraLocation({ ...route, reverse: true })(route.km * 1000 - point);
  assert.ok(Math.abs(Math.abs(forward.heading - other.heading) - Math.PI) < 1e-4);
  assert.ok(Math.hypot(...forward.point.map((v, i) => v - other.point[i])) < 1e-6);
  for (const r of g.routes) {
    for (const p of r.path) {
      const [x, y] = mercator(p);
      const sample = grid[Math.floor(y) * 2048 + Math.floor(x)];
      assert.equal(sample ? (sample - 1) * 12 : -1, elevation(p));
    }
  }
  for (const p of places) {
    const r = g.routes[p.edge];
    assert.ok(p.km > 0 && p.km < r.km);
    for (const rev of [true, false]) {
      const seg = profile(r, rev)[Math.floor(((rev ? r.km - p.km : p.km) * 1000) / 160)];
      if (p.id === 'fuji') assert.ok(seg[5]);
      assert.notEqual(seg[2], 2);
      for (const width of [0.45, 1.7]) assert.equal(pose(p.id, rev, width).length, 6);
    }
  }
  assert.equal(trainsAt(g, 'fuji').length, 1);
  assert.equal(forecast(g, 0, 1, 'fuji'), null);
  const before = g.save();
  const preview = forecast(g, 0, 0, 'fuji');
  assert.equal(preview.minutes, 60);
  assert.equal(g.save(), before);
  const t = travel(g, preview);
  assert.ok(t && atPlace(g, t, 'fuji'));
  assert.equal(g.s.cash, 164000);
  assert.equal(t.load, 212);
  assert.equal(travel(g, preview), null);
  const rail = g.s.rail,
    sample = 'data:image/jpeg;base64,/9j/AAAA';
  assert.equal(stamp(g, t, 0, 'remote'), null);
  assert.ok(stamp(g, t, 0, sample).first);
  assert.ok(!stamp(g, t, 1, sample).first);
  assert.equal(g.s.rail, rail + 1);
  assert.equal(g.s.album.length, 1);
  const paused = g.save(),
    next = forecast(g, 0, 0, 'tokyo');
  assert.equal(g.save(), paused);
  assert.ok(next.reverse);
  const manual = new Network(models);
  assert.ok(manual.restore(paused));
  for (let i = 0; i < next.minutes / 12; i++) manual.step();
  const returnTrain = travel(g, next);
  assert.equal(g.s.cash, manual.s.cash);
  assert.equal(g.s.cash, 164000 + next.cash);
  assert.deepEqual(g.s.today, manual.s.today);
  assert.deepEqual(g.lines[0].queue, manual.lines[0].queue);
  assert.equal(returnTrain.ticks, manual.lines[0].fleet[0].ticks);
  assert.ok(atPlace(g, returnTrain, 'tokyo'));
  assert.equal(stamp(g, returnTrain, 0, sample), null);
  assert.ok(stamp(g, returnTrain, 2, sample).first);
  g.s.resume = { home: 0, slot: 0, view: 6, auto: true, platform: false, sky: 2, landmark: 'tokyo' };
  const restored = new Network(models);
  assert.ok(restored.restore(decode(JSON.stringify(backup(0, g.save()))).data));
  assert.equal(restored.save(), g.save());
  assert.equal(forecast(restored, 0, 0, 'tokyo'), null);
  for (const corrupt of [
    (s) => (s.resume.landmark = 'fuji'),
    (s) => (s.resume.view = 0),
    (s) => (s.album[0].thumb = '"><svg>'),
    (s) => (s.album[0].thumb = sample + 'A'.repeat(51000)),
    (s) => s.album.push(s.album[0]),
    (s) => (s.album[0].model = 1000),
    (s) => (s.album[0].clock = s.clock + 1),
  ]) {
    const s = JSON.parse(g.save());
    corrupt(s);
    assert.ok(!restored.restore(JSON.stringify(s)));
    assert.equal(restored.save(), g.save());
  }
  const busy = new Network(models);
  busy.s.mode = 2;
  assert.ok(busy.order(0, 3, 1));
  assert.equal(trainsAt(busy, 'fuji').length, 2);
  const opposite = forecast(busy, 0, 1, 'fuji');
  assert.ok(opposite.reverse);
  assert.equal(travel(busy, opposite), busy.lines[0].fleet[1]);
  assert.ok(restored.restore(busy.save()));
  console.log('Terrain, summit, return vista, timetable preview, album, rewards and recovery passed');
}
