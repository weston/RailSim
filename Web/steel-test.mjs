import assert from 'node:assert/strict';
import { Network, DAY } from './network.js';
import { usage, connectionsWaiting } from './capacity.js';
import {
  batch,
  intake,
  inTransit,
  freightCalls,
  idle,
  pricePerTonne,
  buildMill,
  quoteMill,
  setProduct,
  outputLimit,
} from './steel.js';
import { outlook, yardTrip } from './steel-plan.js';
import { travel } from './scenic.js';
import { gantry } from './gantry.js';
import { backup, decode } from './saves.js';

export function steelChecks(models) {
  for (const count of [1, 2]) {
    let last = gantry(0, count);
    for (let frame = 1; frame <= 36 * 60; frame++) {
      const pose = gantry(frame / 60, count);
      assert.ok(Math.abs(pose.x) <= 17.501 && pose.y >= -49 && pose.y <= -47);
      assert.ok(Math.abs(last.x - pose.x) < 0.13 && Math.abs(last.z - pose.z) < 0.06);
      for (const [x, y, z] of pose.slabs) {
        assert.ok(z >= 2.749 && z <= 7.226);
        // The hoist has positive contact with every slab above the rollers.
        if (z > 2.751) assert.ok(x === pose.x && y === pose.y && Math.abs(z + 0.175 - pose.z) < 0.0001);
      }
      last = pose;
    }
  }
  function step(g, n) {
    for (let i = 0; i < n; i++) g.step();
  }
  function until(g, condition) {
    for (let i = 0; i < DAY * 4 && !condition(); i++) g.step();
    assert.ok(condition());
  }
  function restored(g) {
    const copy = new Network(models);
    assert.ok(copy.restore(decode(JSON.stringify(backup(0, g.save()))).data));
    assert.equal(copy.save(), g.save());
    return copy;
  }

  const g = new Network(models);
  assert.equal(quoteMill(g, 'Tokyo'), null);
  assert.ok(!buildMill(g, 'Tokyo')); // The high-speed service carries people.
  assert.equal(yardTrip(g, 'Tokyo'), null);
  assert.ok(!buildMill(g, 'constructor'));
  assert.ok(!setProduct(g, '__proto__', 'rail'));
  assert.ok(g.order(3, 44));
  const opening = g.save(),
    quote = quoteMill(g, 'Tokyo'),
    budget = g.s.cash;
  assert.equal(quote.market, 3);
  const trial = outlook(g, 'Tokyo', 3);
  assert.ok(trial.rail.rails > 0 && trial.parts.sold > 0);
  assert.ok(!buildMill(g, 'Tokyo', 'parts', 4));
  assert.equal(g.save(), opening);
  for (const plan of ['rail', 'parts']) {
    const sim = restored(g);
    assert.ok(buildMill(sim, 'Tokyo', plan));
    assert.equal(sim.s.cash, budget - quote.cash);
    const cash = sim.s.cash;
    step(sim, DAY * 2);
    const w = sim.s.works.Tokyo,
      p = trial[plan];
    assert.deepEqual(
      [w.rails, w.lots, w.stock, w.sold, w.earned - w.spent, sim.s.cash - cash],
      [p.rails, p.lots, p.stock, p.sold, p.margin, p.cash],
    );
    restored(sim);
  }
  assert.ok(buildMill(g, 'Tokyo', 'parts'));
  const test = restored(g),
    beforeTour = test.save();
  const tour = yardTrip(test, 'Tokyo');
  assert.ok(tour.lit && tour.minutes > 0 && tour.destination === 'Chiba');
  assert.equal(beforeTour, test.save());
  const trip = travel(test, tour);
  assert.equal(trip, test.byId.get(3).fleet[0]);
  assert.equal(trip.ticks, 0);
  assert.equal(test.s.cash, g.s.cash + tour.cash);
  assert.equal(test.s.rail, g.s.rail + tour.rail);
  assert.equal(idle(test, test.s.works.Tokyo), '');
  assert.equal(travel(test, tour), null);
  const simulated = restored(g);
  step(simulated, tour.minutes / 12);
  assert.equal(test.save(), simulated.save());
  assert.ok(!buildMill(g, 'Tokyo'));
  assert.ok(!setProduct(g, 'Tokyo', 'parts', 0));
  const v = g.byId.get(3),
    t = v.fleet[0],
    w = g.s.works.Tokyo;
  until(g, () => t.parts > 0);
  assert.equal(w.earned, 0);
  assert.equal(t.parts, inTransit(w));
  assert.equal(w.stock + t.parts, batch);
  assert.equal(usage(g, v).parts[1].waiting[0], Math.floor(v.queue[0][1]) + w.stock);
  assert.equal(connectionsWaiting(g, v, true, true), 0);
  const recalled = restored(g),
    l = recalled.byId.get(3);
  assert.ok(recalled.schedule(l, l.fleet[0], null));
  assert.equal(recalled.s.works.Tokyo.sold, 0);
  restored(recalled);
  const snap = g.save();
  for (const corrupt of [
    (s) => (s.works.Tokyo.raw = -1),
    (s) => (s.works.Tokyo.plan = 'money'),
    (s) => (s.works.Tokyo.heat = 60),
    (s) => (s.works.Tokyo.built = s.clock + 1),
    (s) => s.works.Tokyo.lots++,
    (s) => (s.works.Tokyo.level = 9),
    (s) => (s.works.Tokyo.market = 0),
    (s) => (s.works.Tokyo.spent += 1),
    (s) => (s.works.Tokyo.earned = 500),
    (s) => (s.works = null),
    (s) => s.lines[1].fleet[0].parts++,
    (s) => (s.lines[1].fleet[0].pay = 0),
    (s) => (s.lines[0].fleet[0].parts = 12),
    (s) => delete s.works,
  ]) {
    const s = JSON.parse(snap);
    corrupt(s);
    assert.ok(!g.restore(JSON.stringify(s)));
    assert.equal(g.save(), snap);
  }
  const copy = restored(g);
  step(g, DAY);
  step(copy, DAY);
  assert.equal(g.save(), copy.save());
  until(g, () => g.s.works.Tokyo.sold >= 500);
  assert.ok(g.steelOrder.done);
  assert.equal(g.events.filter((v) => v.includes('Ship 500 t')).length, 1);
  const upgraded = outlook(g, 'Tokyo', 3, true);
  const sample = restored(g);
  assert.ok(buildMill(sample, 'Tokyo'));
  step(sample, DAY * 2);
  assert.equal(sample.s.works.Tokyo.sold - g.s.works.Tokyo.sold, upgraded.parts.sold);
  assert.equal(sample.events.filter((v) => v.includes('Ship 500 t')).length, 0);

  const f = new Network(models);
  f.s.mode = 2;
  assert.ok(f.order(3, 44) && f.order(2, 44));
  assert.ok(buildMill(f, 'Tokyo', 'parts', 3));
  assert.ok(buildMill(f, 'Chiba', 'rail'));
  const b = f.byId.get(3).fleet[0],
    works = f.s.works.Tokyo;
  until(f, () => b.parts > 0);
  const amount = b.parts,
    invoice = b.pay;
  assert.ok(setProduct(f, 'Tokyo', 'parts', 2));
  assert.equal(b.pay, invoice);
  const end = f.s.towns.Chiba,
    prior = end.delivered,
    store = f.s.works.Chiba.raw;
  f.arrive(b);
  assert.equal(f.s.works.Chiba.raw, store + end.delivered - prior - amount);
  assert.equal(works.earned, amount * pricePerTonne(f.routes[3]));
  assert.ok(buildMill(f, 'Tokyo') && !buildMill(f, 'Tokyo'));
  assert.equal(works.level, 2);
  assert.equal(works.market, 2);
  restored(f);

  // Replacing the only carrier with a passenger train stops outbound sales.
  // The other line still supplies the plant. Reserve stock for recalled loads.
  assert.ok(f.order(2, 9));
  step(f, DAY * 6);
  assert.ok(!freightCalls(f).get('Tokyo').outbound.has(2));
  assert.equal(idle(f, works), 'storage');
  assert.ok(works.stock + batch > outputLimit(works) && works.stock <= outputLimit(works));
  const stalled = works.stock;
  step(f, DAY);
  assert.equal(works.stock, stalled);
  const held = restored(f);
  assert.ok(setProduct(held, 'Tokyo', 'parts', 3));
  until(held, () => held.s.works.Tokyo.sold > works.sold);
  assert.ok(setProduct(held, 'Tokyo', 'rail'));
  until(held, () => held.s.works.Tokyo.rails > 0);
  assert.ok(held.s.works.Tokyo.raw >= 0 && intake * held.s.works.Tokyo.rails <= held.s.towns.Tokyo.delivered);
  restored(held);

  const linear = new Network(models);
  linear.s.mode = 2;
  linear.order(3, 44);
  const home = linear.byId.get(3);
  assert.ok(linear.routeTrain(home, home.fleet[0], [3, 2], true));
  assert.ok(buildMill(linear, 'Tokyo', 'parts', 2));
  step(linear, DAY * 6);
  assert.ok(linear.s.works.Tokyo.sold > 0);
  restored(linear);
  console.log(
    'Steelworks forecasts, inventory, shipment, buyer changes, blocked yards, through freight and recovery passed',
  );
}
