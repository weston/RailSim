import assert from 'node:assert/strict';
import { Network, DAY } from './network.js';
import { usage } from './capacity.js';
import {
  ahead,
  canBoard,
  limit,
  progress,
  sections,
  separation,
  tracks,
  upgrade,
  nextWindow,
  priority,
  positions,
} from './dispatch.js';
import { itinerary } from './patterns.js';
import { predict } from './timetable.js';
import { trial } from './playbook.js';
function validate(g) {
  const occupied = g.occupied();
  const interpolated = positions(g, 0.98);
  for (const [id, lanes] of occupied.edges) {
    const l = g.byId.get(id);
    for (const [index, row] of lanes.entries()) {
      if (!row.length) continue;
      assert.ok(index < tracks(l) && row.length <= sections(g, l));
      const direction = row[0].reverse;
      row.sort((a, b) => progress(a) - progress(b));
      for (let i = 0; i < row.length; i++) {
        const t = row[i];
        assert.equal(t.reverse, direction);
        assert.equal(t.track, index);
        assert.equal(t.edge, id);
        assert.ok(progress(t) >= 0 && progress(t) < 1);
        if (i > 0) {
          assert.ok(progress(t) - progress(row[i - 1]) >= separation(g, l) - 1e-8);
          assert.ok(interpolated.get(t) - interpolated.get(row[i - 1]) >= separation(g, l) - 1e-8);
        }
      }
    }
  }
}
export function dispatchChecks(models) {
  const g = new Network(models),
    copy = new Network(models);
  const l = g.lines[0];
  {
    const t = l.fleet[0];
    const progress = 0.12 / t.duration;
    t.precise = progress;
    t.handover = 0.72;
    assert.equal(positions(g, 0.72).get(t), progress);
    assert.equal(positions(g, 0.97, null, t).get(t), progress);
    assert.ok(positions(g, 0.98).get(t) > progress);
    assert.ok(copy.restore(g.save()));
    copy.step();
    assert.equal(copy.lines[0].fleet[0].handover, undefined);
    delete t.precise;
    delete t.handover;
  }
  assert.equal(limit(l), 2);
  assert.equal(tracks(l), 1);
  assert.equal(sections(g, l), 1);
  assert.ok(!g.order(0, 3, 1));
  g.s.cash = 2_600_000;
  g.s.rail = 60;
  assert.ok(g.order(0, 3, 1));
  const estimate = trial(g, l, 0).at(-1);
  assert.match(estimate.label, /signals/);
  assert.ok(estimate.departures > 1);
  assert.equal(tracks(l), 2);
  assert.equal(l.fleet[1].track, 1);
  assert.ok(!g.order(0, 3, 2));
  const next = upgrade(g, l),
    q = g.quote(g.routes[0], 3, 2, true);
  assert.equal(q.cash, next.cash + models[3].price);
  assert.equal(q.rail, next.rail);
  const initial = g.s.rail;
  g.s.rail = 0;
  const before = g.save();
  assert.ok(!g.order(0, 3, 2, true));
  assert.equal(before, g.save());
  g.s.rail = initial;
  assert.ok(g.order(0, 3, 2, true));
  assert.equal(limit(l), 4);
  assert.ok(l.fleet[2].waiting);
  assert.ok(!canBoard(g, l.fleet[2]));
  assert.ok(g.order(0, 3, 3));
  assert.ok(g.signal(l));
  assert.ok(!g.signal(l));
  for (let i = 4; i < 8; i++) assert.ok(g.order(0, 3, i, true));
  assert.equal(l.fleet.length, 8);
  assert.equal(l.signals, 2);
  assert.ok(!g.order(0, 3, 8, true));
  assert.ok(!g.prioritize(l, 3));
  assert.ok(g.prioritize(l, 1));
  const [leader, , follower] = l.fleet;
  assert.ok(g.setPattern(follower, 1));
  for (let i = 0; i < DAY && follower.waiting; i++) g.step();
  assert.ok(!follower.waiting);
  assert.equal(ahead(g, follower).train, leader);
  assert.ok(!canBoard(g, leader));
  const pos = progress(leader);
  for (let i = 0; i < 60; i++) {
    g.step(leader);
    validate(g);
  }
  assert.equal(progress(leader), pos);
  assert.ok(follower.restricted);
  assert.ok(usage(g, l).block >= 12);
  assert.equal(ahead(g, follower).train, leader);
  assert.ok(ahead(g, follower).limit < pos * g.routes[0].km * 1000);
  assert.ok(copy.restore(g.save()));
  assert.equal(copy.save(), g.save());
  for (let i = 0; i < DAY * 4; i++) {
    g.step();
    copy.step();
    validate(g);
  }
  assert.equal(copy.save(), g.save());
  assert.ok(usage(g, l).parts[0].delivered > 6000);
  assert.ok(g.setPhase(leader, 5));
  assert.ok(!g.setPhase(leader, 6));
  assert.equal(nextWindow(leader, g.s.clock) % 6, 5);
  const good = g.save();
  for (const plan of ['current', 'auto', 'space', 'express']) {
    const report = predict(g, l, plan);
    assert.equal(good, g.save());
    assert.ok(copy.restore(good));
    if (plan !== 'current') assert.ok(copy.setFleetPattern(copy.lines[0], plan));
    const times = [];
    copy.onDispatch = (t, edge) => times.push([copy.s.clock, t.reverse, t.load]);
    for (let k = 0; k < DAY; ++k) copy.step();
    copy.onDispatch = null;
    assert.deepEqual(
      times,
      report.rows.map((v) => [v.at, v.reverse, v.load]),
    );
    assert.equal(report.bins.flat(2).length, times.length);
    assert.equal(copy.lines[0].riders - l.riders, report.riders);
    assert.equal((copy.lines[0].delayed - l.delayed) * 12, report.delay);
    assert.equal(copy.lines[0].profit - l.profit, report.net);
  }
  for (const change of [
    (s) => (s.lines[0].signals = 1),
    (s) => (s.lines[0].fleet[0].track = 2),
    (s) => (s.lines[0].fleet[0].phase = -1),
    (s) => (s.lines[0].priority = 8),
    (s) => (s.lines[0].fleet[0].precise = 0.9531),
    (s) => s.lines[0].fleet.push(s.lines[0].fleet[0]),
  ]) {
    const corrupt = JSON.parse(good);
    change(corrupt);
    assert.ok(!g.restore(JSON.stringify(corrupt)));
    assert.equal(g.save(), good);
  }
  // Mixed city movements, scheduled offsets, project changes and exchanges.
  assert.ok(g.order(3, 44));
  const port = g.byId.get(3);
  for (let i = 1; i < 8; ++i) assert.ok(g.order(3, i % 2 ? 9 : 47, i, true));
  assert.ok(g.prioritize(port, 2));
  assert.ok(priority(g, port.fleet[0]) < priority(g, port.fleet[1]));
  for (let i = 0; i < 8; i++) g.setPhase(port.fleet[i], i % 6);
  g.s.mode = 2;
  assert.ok(g.project(1));
  for (let i = 0; i < DAY * 7; i++) {
    g.step();
    validate(g);
    if (i === 300) assert.ok(g.project(3));
    if (i === 500) assert.ok(g.order(3, 9, 0));
    if (i % 72 === 0) assert.ok(copy.restore(g.save()));
  }
  assert.ok(port.riders > 0 && port.tonnes > 0);
  assert.equal(port.fleet[0].model, 9);
  // One physical track in an older network could hold a passing train
  // only virtually. Requeue its manifest without deleting transfers.
  const old = new Network(models);
  old.s.mode = 2;
  for (const i of [28, 29, 30]) assert.ok(old.order(i, 9));
  const data = JSON.parse(old.save());
  const crossing = data.lines[1],
    visitor = data.lines[2].fleet[0];
  Object.assign(visitor, {
    edge: 28,
    reverse: false,
    load: 17,
    through: { Nara: 5 },
    loop: itinerary([29, 30, 28]),
    ticks: 0,
  });
  assert.ok(!copy.restore(JSON.stringify(data)));
  const beforeQueue = crossing.queue[0][0];
  data.version = 2;
  for (const line of data.lines) {
    delete line.signals;
    delete line.priority;
    for (const t of line.fleet) {
      delete t.track;
      delete t.restricted;
      delete t.phase;
    }
  }
  assert.ok(copy.restore(JSON.stringify(data)));
  validate(copy);
  assert.equal(copy.s.version, 4);
  assert.equal(copy.s.towns.Kyoto.wait.Nara, 5);
  assert.equal(copy.lines[1].queue[0][0], beforeQueue + 12);
  assert.equal(copy.lines[2].fleet[0].waiting, true);
  assert.equal(copy.lines[2].fleet[0].load, 0);
  assert.ok(copy.restore(copy.save()));
  data.resume = { home: 29, slot: 0, view: 1, auto: true, sky: 1, platform: false };
  assert.ok(copy.restore(JSON.stringify(data)));
  assert.equal(copy.lines[1].fleet[0].waiting, true);
  assert.equal(copy.lines[2].fleet[0].load, 17);
  assert.ok(copy.restore(copy.save()));
  console.log(
    'Eight-train dispatch, occupied blocks, priority, upgrades, timed slots and v2 migration passed',
  );
}
