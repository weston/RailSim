import assert from 'node:assert/strict';
import { Network, DAY } from './network.js';
import { routes, cities } from './routes.js';

function advance(game, steps) {
  for (let i = 0; i < steps; i++) game.step();
}

export function exercise(models) {
  assert.equal(models.length, 48);
  const g = new Network(models);
  assert.equal(g.count, 1);
  assert.equal(routes.length, 50);
  for (const r of routes) {
    assert.ok(r.path.every((p) => p.length === 2 && p.every(Number.isFinite)));
    assert.equal(r.path[0], cities[r.a]);
    assert.equal(r.path.at(-1), cities[r.b]);
  }
  for (const m of models) {
    for (const stat of ['price', 'running', 'accel', 'length', 'speed', 'capacity']) assert.ok(m[stat] > 0);
    assert.ok(routes.some((r) => !g.compatible(r, m)));
  }
  const l = g.lines[0],
    t = l.fleet[0];
  assert.equal(models[t.model].code, 'N700S');
  const start = g.save();
  assert.ok(!g.order(10, 3)); // disconnected
  assert.ok(!g.order(0, 44, 1)); // cargo on high-speed track
  assert.ok(!g.order(1, 3)); // Shinkansen on conventional track
  assert.ok(!g.order(47, 3)); // cannot afford
  assert.ok(!g.order(1, 9, 1)); // cannot skip a track
  assert.equal(g.save(), start);
  const manifest = t.load,
    net = t.pay - t.cost,
    cash = g.s.cash;
  advance(g, t.duration - 1);
  g.step(t);
  assert.equal(g.s.riders, 0);
  g.step();
  assert.equal(g.s.cash, cash + net);
  assert.equal(g.s.riders, manifest);
  assert.equal(t.reverse, true);
  assert.ok(g.s.towns.Osaka.flow > 0);
  const before = g.demand(routes[1])[0];
  assert.ok(g.order(3, 44));
  assert.ok(g.demand(routes[1])[0] > before);
  assert.ok(g.demand(routes[1])[0] !== g.demand(routes[1], 1, true)[0]);
  const rail = g.s.rail;
  advance(g, DAY * 2);
  assert.ok(g.s.tonnes > 1800 && g.s.rail > rail + 2);
  const ferry = g.lines[1].fleet[0],
    out = ferry.model;
  assert.ok(g.order(3, 9));
  assert.equal(out, ferry.model);
  advance(g, ferry.duration - ferry.ticks);
  assert.equal(ferry.model, 9);
  assert.ok(g.s.today.expenses > 0);
  advance(g, DAY * 5);
  assert.ok(g.order(3, 44, 1));
  const booked = ferry.pay;
  assert.ok(g.setFare(3, 2));
  assert.equal(booked, ferry.pay);
  assert.ok(g.demand(routes[3], 2)[0] < g.demand(routes[3], 0)[0]);
  assert.ok(!g.order(3, 44, 2));

  const circle = new Network(models);
  circle.s.cash = 700000;
  circle.s.rail = 15;
  const ids = [28, 29, 30];
  for (const id of ids) assert.ok(circle.order(id, 9));
  const home = circle.byId.get(28),
    local = home.fleet[0];
  assert.ok(!circle.schedule(home, local, [28, 29, 2]));
  assert.ok(circle.schedule(home, local, ids));
  assert.equal(local.loop[0].from, 'Kyoto');
  for (const id of [29, 30, 28]) {
    advance(circle, local.duration);
    assert.equal(local.edge, id);
  }
  const q = home.queue[0][0],
    prevLoad = local.load;
  assert.ok(circle.schedule(home, local, ids, true));
  assert.ok(Math.abs(home.queue[0][0] - q - prevLoad) < 0.001);
  advance(circle, local.duration);
  assert.equal(local.edge, 30);
  const copy = new Network(models);
  assert.ok(copy.restore(circle.save()));
  advance(copy, DAY * 4);
  advance(circle, DAY * 4);
  assert.equal(copy.save(), circle.save());
  const valid = copy.save();
  for (const bad of [
    '{',
    valid.replace('"from":"Osaka"', '"from":"Tokyo"'),
    valid.replace('"version":1', '"version":2'),
    valid.replace('"model":3', '"model":99'),
  ]) {
    assert.ok(!copy.restore(bad));
    assert.equal(copy.save(), valid);
  }
  assert.ok(circle.schedule(home, local, null));
  assert.equal(local.edge, home.id);
  assert.ok(!local.loop);

  // Earn every purchase from the normal starting position, including two
  // alternative routes to Kyushu. Stop if a change would cause a soft lock.
  for (const earlyFreight of [true, false]) {
    const sim = new Network(models);
    const west = earlyFreight ? [32, 33, 41, 42, 34, 35, 36, 37, 38] : [48, 41, 42, 34, 49, 37, 38];
    const north = [2, 8, 9, 11, 12, 13];
    const order = earlyFreight ? [3, ...west, ...north] : [...north, ...west, 3];
    for (const id of order) {
      const r = routes[id],
        model = r.fast ? 3 : id === 3 ? 44 : 9;
      const q = sim.quote(r, model);
      assert.equal(q.reason, '');
      while (!sim.order(id, model)) {
        if (sim.s.rail < q.rail && sim.s.cash > q.cash + 48000) sim.buyRail();
        else sim.step();
        assert.ok(sim.day < 150, 'No way to pay for ' + r.b);
      }
      assert.ok(sim.s.cash >= 0 && sim.s.rail >= 0);
    }
    advance(sim, DAY * 6);
    assert.ok(sim.s.won);
    assert.equal(sim.s.awards.length, new Set(sim.s.awards).size);
    assert.ok(copy.restore(sim.save()));
    console.log(earlyFreight ? 'Freight first' : 'Passengers first', 'won day', sim.s.won);
  }

  // At full size each corridor can run two services and still round-trip.
  const all = new Network(models);
  all.s.cash = 90000000;
  all.s.rail = 9000;
  for (let i = 0; i < routes.length; i++) {
    for (const r of routes.filter((r) => all.connected(r) && !all.byId.has(r.id))) {
      assert.ok(all.order(r.id, r.fast ? 0 : 9));
    }
  }
  assert.equal(all.hubs.size, Object.keys(cities).length);
  for (const r of routes) assert.ok(all.order(r.id, r.fast ? 3 : r.goods ? 47 : 8, 1));
  const startMS = performance.now();
  advance(all, DAY * 8);
  console.log('100 trains, 8 simulated days in', Math.round(performance.now() - startMS), 'ms');
  assert.ok(copy.restore(all.save()));
}

export async function campaignTest(page, shot) {
  const click = (id) =>
    page
      .locator('[data-j="' + id + '"]')
      .first()
      .click();
  const read = () => page.evaluate(() => JSON.parse(localStorage.getItem('DreamRail.Japan.v1')));
  await click('speed:0');
  const models = await page.evaluate(async () => {
    const core = await (await import('./core.mjs')).default();
    const saved = core.save();
    if (!core.beginRun(44, 95, 51, false)) throw Error('Dispatch failed');
    for (let i = 0; i < 1400; i++) core.step(0.1, 0, 0, false, false, 0, 0);
    const s = core.status();
    core.endRun();
    if (s.position < 1278 || s.speed !== 0 || core.save() !== saved)
      throw Error('Dispatch or restore failed');
    return core.catalogue().models;
  });
  exercise(models);
  await shot('Japan');
  await click('guide');
  assert.match(await page.innerText('#jp-scroll'), /Kansai loop/);
  await click('line:28');
  await click('back');
  await click('map');
  await click('layer');
  await click('line:3');
  await page.getByText('Tokyo → Chiba', { exact: true }).first().waitFor();
  await page.getByText('Chiba → Tokyo', { exact: true }).first().waitFor();
  await click('choose');
  await click('filter:5');
  const first = page.locator('.jp-option').first();
  assert.ok((await first.boundingBox()).height > 200);
  await click('model:44');
  await click('order');
  assert.equal((await read()).lines.length, 2);
  await click('speed:12');
  await page.waitForFunction(() => document.querySelector('#jp-clock b').textContent.includes('Day 2'));
  await click('speed:0');
  assert.ok((await read()).tonnes > 0);
  await click('ride:0');
  await page.waitForFunction(() => Number(document.getElementById('kph')?.textContent) > 1);
  assert.match(await page.innerText('#speed'), /EF210/);
  await page.locator('#nav [data-action="japan"]').click();
  await page.reload();
  await page.waitForSelector('#jp-panel');
  assert.equal((await read()).lines.length, 2);
  assert.match(await page.innerText('#jp-scroll'), /Tokyo – Chiba/);
  assert.equal(await page.evaluate(() => localStorage.getItem('DreamRail.Midori.company-v2')), null);
  console.log('Campaign planning, service, 3D handoff and autosave passed');
}
