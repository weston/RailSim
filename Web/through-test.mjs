import assert from 'node:assert/strict';
import { Network, DAY } from './network.js';
import { usage } from './capacity.js';
import { directService, visitors, outAndBack, outward, quotePath, servicePlans } from './through.js';
import { editService, updateEditor, trimService, projectService } from './lineplanner.js';
import { predict } from './timetable.js';
import { tracks } from './dispatch.js';
import { overhead } from './strategy.js';

export function throughChecks(models) {
  const start = new Network(models),
    home = start.lines[0],
    t = home.fleet[0];
  const original = start.save();
  const editor = editService(start, home, t);
  assert.deepEqual(editor.names, ['Tokyo', 'Osaka']);
  const extension = editor.offers.find((v) => v.to === 'Okayama');
  assert.ok(extension);
  updateEditor(start, editor, extension.q);
  assert.equal(editor.q.cash, 164000);
  assert.equal(editor.q.rail, 7);
  assert.equal(editor.q.km, 676);
  assert.deepEqual(editor.names, ['Tokyo', 'Osaka', 'Okayama']);
  const changed = editor.after;
  assert.ok(editor.before.departures > changed.departures);
  assert.ok(changed.units > editor.before.units);
  updateEditor(start, editor, editor.offers.find((o) => o.to === 'Hiroshima').q);
  assert.equal(editor.q.ok, false);
  assert.ok(editor.after);
  assert.equal(start.routeTrain(home, t, editor.q.ids), false);
  trimService(start, editor, false);
  assert.deepEqual(editor.after, changed);
  assert.equal(start.save(), original);
  assert.equal(outAndBack([0, 48], true, start.routes), null);
  for (const ids of [
    [],
    [0],
    [0, 0],
    [0, 48, 48],
    [0, 32],
    [0, 1],
    [0, 34],
    [47, 0],
    [0, 1000],
    [48, 34],
    [0, 0.5],
  ]) {
    assert.equal(start.routeTrain(home, t, ids), false);
    assert.equal(start.save(), original);
  }
  assert.equal(start.routeTrain(home, t, [47, 0], true), false);
  start.s.rail = 6;
  assert.equal(start.routeTrain(home, t, [0, 48]), false);
  assert.equal(start.s.capital, 0);
  start.s.rail = 8;
  const held = { pay: t.pay, ticks: t.ticks, load: t.load };
  assert.ok(start.routeTrain(home, t, [0, 48]));
  assert.equal(start.s.capital, 164000);
  assert.deepEqual({ pay: t.pay, ticks: t.ticks, load: t.load }, held);
  const track = start.byId.get(48);
  assert.equal(track.fleet.length, 0);
  assert.equal(tracks(track), 1);
  assert.equal(visitors(start, track)[0].train, t);
  assert.equal(directService(start, start.trips.get('Tokyo').get('Okayama'), false).t, t);
  assert.equal(directService(start, start.trips.get('Okayama').get('Tokyo'), false).t, t);
  assert.equal(directService(start, start.trips.get('Okayama').get('Tokyo'), true), null);
  assert.equal(usage(start, track).parts[0].services, 1);
  assert.deepEqual(
    start.trips
      .get('Okayama')
      .get('Tokyo')
      .legs.map((v) => v.id),
    [48, 0],
  );
  const board = predict(start, track);
  const actual = [];
  const calls = [];
  let delivered = 0;
  start.onDispatch = (train, edge) => {
    calls.push([edge.id, train.reverse]);
    if (edge === track) actual.push([start.s.clock, train.load, train.reverse]);
  };
  let previous = null;
  for (let i = 0; i < DAY; i++) {
    if (!t.waiting && t.ticks === t.duration - 1) {
      const dest = start.routes[t.edge][t.reverse ? 'a' : 'b'];
      delivered +=
        t.load -
        Object.entries(t.through)
          .filter(([name]) => name !== dest)
          .reduce((a, b) => a + b[1], 0);
    }
    start.step();
    assert.equal(start.s.riders, delivered);
    if (i === 55) previous = start.save();
  }
  assert.deepEqual(calls.slice(0, 4), [
    [48, false],
    [48, true],
    [0, true],
    [0, false],
  ]);
  assert.deepEqual(
    actual,
    board.rows.map((v) => [v.at, v.load, v.reverse]),
  );
  assert.equal(changed.net, start.lines.reduce((total, l) => total + l.profit, 0) - overhead(start));
  assert.equal(changed.units, start.s.riders);
  assert.equal(start.s.transfers, 0);
  const restored = new Network(models);
  assert.ok(restored.restore(previous));
  for (let i = 56; i < DAY; i++) restored.step();
  assert.equal(restored.save(), start.save());

  // A through rider at a timed stop keeps their seat until a block opens.
  const wait = new Network(models),
    l = wait.lines[0],
    a = l.fleet[0];
  assert.ok(wait.routeTrain(l, a, [0, 48]));
  a.through = { Okayama: 15 };
  a.ready = wait.s.clock + 4;
  wait.arrive(a, true);
  assert.ok(a.waiting);
  assert.equal(a.load, 15);
  assert.equal(wait.s.riders, 197);
  assert.ok(restored.restore(wait.save()));
  assert.ok(wait.routeTrain(l, a, [0]));
  assert.ok(a.change);
  assert.ok(restored.restore(wait.save()));
  const corrupt = JSON.parse(wait.save());
  for (const alter of [
    (v) => (v.lines[1].trackOnly = false),
    (v) => (v.lines[0].fleet[0].stops[2].to = 'Tokyo'),
    (v) => v.lines[0].fleet[0].load++,
    (v) => (v.lines[0].fleet[0].change = v.lines[0].fleet[0].stops),
    (v) => (v.lines[0].fleet[0].next = 1),
    (v) => (v.lines[0].fleet[0].edge = 1),
    (v) => (v.lines[0].fleet[0].through.Ueno = 2),
    (v) => v.lines[0].fleet[0].stops.reverse(),
  ]) {
    const bad = structuredClone(corrupt);
    alter(bad);
    assert.equal(restored.restore(JSON.stringify(bad)), false);
    assert.equal(restored.save(), wait.save());
  }
  for (let i = 0; i < DAY && a.change; i++) wait.step();
  assert.ok(!a.change && !a.stops);
  assert.equal(a.edge, 0);
  assert.equal(usage(wait, wait.byId.get(48)).label, 'Idle');
  assert.ok(restored.restore(wait.save()));
  assert.equal(quotePath(wait, l, a, [0, 48], false).cash, 0);
  wait.s.mode = 2;
  assert.ok(wait.order(48, 0));
  assert.ok(!wait.byId.get(48).trackOnly);
  assert.ok(restored.restore(wait.save()));

  // A freight train starts in the middle of the new service. It serves
  // both directions and never books tonnes against a passenger timetable.
  const cargo = new Network(models);
  cargo.s.mode = 2;
  assert.ok(
    cargo.order(
      1,
      models.findIndex((m) => m.code === 'EF210'),
    ),
  );
  const base = cargo.lines[1],
    f = base.fleet[0];
  const path = servicePlans(cargo, base, f, outward(f, base, cargo.routes));
  assert.ok(path.some((v) => v.first && v.to === 'Chiba' && v.q.reverse));
  const q = quotePath(cargo, base, f, [3, 1, 5, 26], true);
  assert.ok(q.ok);
  assert.deepEqual(
    q.path.map((v) => v.from),
    ['Chiba', 'Tokyo', 'Yokohama', 'Shizuoka'],
  );
  const projected = projectService(cargo, base, f, q);
  assert.ok(cargo.routeTrain(base, f, q.ids, q.reverse));
  assert.ok(cargo.shipments.get('Chiba').has('Nagoya'));
  assert.ok(!cargo.trips.get('Chiba').has('Nagoya'));
  for (let i = 0; i < DAY; i++) {
    cargo.step();
    if (i % 6 === 0) assert.ok(restored.restore(cargo.save()));
  }
  assert.equal(cargo.s.tonnes, projected.units);
  assert.equal(cargo.s.transshipments, 0);
  assert.ok(cargo.s.tonnes > 0);
  assert.ok(cargo.lines.slice(1).every((l) => l.tonnes > 0));
  console.log(
    'Through services, two-ended planning, real fares, held seats, freight, save integrity and 24h predictions passed',
  );
}
