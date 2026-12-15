import { stationNames } from './wayfinding.js';
import { dispatchChecks } from './dispatch-test.mjs';
import { districtChecks } from './district-test.mjs';
import { coachChecks } from './seating-test.mjs';
import { throughChecks } from './through-test.mjs';
import { scenicChecks } from './scenic-test.mjs';
import { tunnelChecks } from './sound-test.mjs';
import { steelChecks } from './steel-test.mjs';
import { factoryChecks } from './works-test.mjs';
import { stoppingChecks } from './stopping-test.mjs';
import { winterChecks } from './winter-test.mjs';
import { checkRides } from './rides-test.mjs';
import { usage } from './capacity.js';
import { trial } from './playbook.js';
import { backup, decode } from './saves.js';
import assert from 'node:assert/strict';
import { profile } from './survey.js';
import { strategy, industrialLevel } from './strategy.js';
import { Network, DAY } from './network.js';
import { routes, cities } from './routes.js';

function completeLeg(game, t) {
  let wait = 0;
  while (t.waiting && wait++ < DAY) game.step();
  assert.ok(!t.waiting, 'Waiting train starved');
  advance(game, t.duration - t.ticks);
}
function advance(game, steps) {
  for (let i = 0; i < steps; i++) game.step();
}

function expansion(models) {
  const g = new Network(models),
    backup = new Network(models);
  const start = g.save();
  const plan = { a: 'Tokyo', b: [139.2, 35.8], way: [[139.51, 35.85]], fast: false };
  for (const bad of [
    { ...plan, a: 'Kobe' },
    { ...plan, b: 'Tokyo' },
    { ...plan, b: 'Chiba' },
    { ...plan, b: [141, 34] },
    { ...plan, way: [[139.77, 35.68]] },
    { ...plan, way: [[139.3, NaN]] },
  ])
    assert.ok(!g.construct(bad, 9));
  assert.ok(!g.construct(plan, 3));
  assert.equal(g.save(), start);
  const custom = g.propose(plan);
  assert.ok(custom.path.length > 3 && custom.km > 50);
  assert.ok(g.construct(plan, 9));
  assert.deepEqual(g.cities['Junction 51'], plan.b);
  assert.ok(g.trips.get('Junction 51').has('Osaka'));
  assert.ok(g.s.cash < 164000 && g.s.rail < 8);
  assert.ok(backup.restore(g.save()));
  assert.deepEqual(backup.routes, g.routes);
  assert.deepEqual(backup.cities, g.cities);
  assert.deepEqual(profile(custom, true), profile(backup.routes[routes.length], true));
  const changed = JSON.parse(g.save());
  changed.custom[0].way = [[140, 593]];
  assert.ok(!backup.restore(JSON.stringify(changed)));
  assert.equal(backup.save(), g.save());
  const mountain = backup.propose({ a: 'Tokyo', b: [138.73, 35.5], way: [], fast: true });
  assert.ok(mountain.tunnels > 0);
  assert.ok(profile(mountain, false).some((section) => section[2] === 2));
  assert.equal(profile(routes[0], false).length, 3220);

  const legacy = JSON.parse(start);
  legacy.version = 1;
  for (const key of Object.keys(strategy())) delete legacy[key];
  for (const name in legacy.towns) legacy.towns[name] = { flow: 0, growth: 7 };
  delete legacy.lines[0].delayed;
  for (const key of ['wear', 'through', 'pattern', 'waiting', 'ready']) delete legacy.lines[0].fleet[0][key];
  assert.ok(backup.restore(JSON.stringify(legacy)));
  assert.equal(backup.s.towns.Tokyo.growth, 7);
  assert.equal(backup.s.towns.Tokyo.platforms, 1);
  assert.equal(backup.s.version, 4);
  assert.equal(backup.lines[0].fleet[0].load, 212);

  // Follow a specific group via Tokyo. Only completed journeys earn goal credit.
  const p = new Network(models);
  assert.ok(p.order(3, 9));
  const feeder = p.byId.get(3).fleet[0],
    express = p.lines[0].fleet[0];
  const path = p.trips.get('Chiba').get('Osaka');
  assert.deepEqual(
    path.legs.map((l) => l.id),
    [3, 0],
  );
  assert.ok(!p.shipments.get('Chiba').has('Osaka'));
  p.setFare(0, 2);
  assert.ok(p.trips.get('Chiba').get('Osaka').cost > path.cost);
  assert.ok(feeder.waiting && feeder.load === 0);
  p.step();
  assert.ok(!feeder.waiting);
  advance(p, feeder.duration);
  const through = feeder.through.Osaka,
    aboard = feeder.load,
    prior = p.s.riders;
  assert.ok(through > 0);
  advance(p, feeder.duration);
  assert.equal(p.s.riders - prior, aboard - through);
  assert.equal(p.s.towns.Tokyo.wait.Osaka, through);
  assert.equal(p.s.towns.Tokyo.changes, through);
  assert.ok(p.sign(2));
  assert.ok(!p.sign(0));
  assert.ok(p.loan() && !p.loan() && p.repay());
  assert.ok(p.platform('Tokyo'));
  advance(p, DAY * 4);
  assert.equal(p.s.fulfilled, 1);
  assert.ok(p.s.transfers > 650 && express.wear < 3000);
  const carried = p.lines.reduce((n, l) => n + l.riders, 0);
  assert.equal(carried, p.s.riders + p.s.transfers);
  const oldCost = p.service(routes[0], models[3], 1).cost;
  p.s.cash += 100000;
  assert.ok(p.project(0) && !p.project(0));
  assert.ok(p.service(routes[0], models[3], 1).cost < oldCost);

  const f = new Network(models);
  f.s.mode = 2;
  const cash = f.s.cash;
  for (const id of [3, 1, 5]) assert.ok(f.order(id, 44));
  assert.equal(f.s.capital, 0);
  assert.ok(f.s.cash >= cash);
  assert.ok(!f.trips.get('Chiba').has('Yokohama'));
  assert.deepEqual(
    f.shipments
      .get('Chiba')
      .get('Shizuoka')
      .legs.map((l) => l.id),
    [3, 1, 5],
  );
  advance(f, DAY * 7);
  assert.ok(f.s.delays > 0 && f.s.transshipments > 0);
  assert.equal(
    f.lines.reduce((n, l) => n + l.tonnes, 0),
    f.s.tonnes + f.s.transshipments,
  );
  assert.equal(
    Object.values(f.s.towns).reduce((n, t) => n + t.delivered, 0),
    f.s.tonnes,
  );
  assert.ok(industrialLevel(f.s.towns.Tokyo) > 0);
  assert.ok(backup.restore(f.save()));
  advance(f, DAY);
  advance(backup, DAY);
  assert.equal(f.save(), backup.save());

  const timed = new Network(models);
  const t = timed.lines[0].fleet[0];
  assert.ok(timed.setPattern(t, 3));
  advance(timed, 30);
  assert.ok(t.waiting && !t.load);
  assert.ok(backup.restore(timed.save()));
  timed.step();
  assert.ok(!t.waiting && t.load > 0);
  assert.ok(timed.setPattern(t, 2));
  completeLeg(timed, t);
  while (t.waiting) timed.step();
  assert.equal((timed.s.clock - 1) % 6, 0);
  timed.s.mode = 1;
  timed.s.cash = -100000;
  advance(timed, DAY - timed.s.clock);
  assert.ok(timed.s.debt > 0);
  console.log('Terrain survey, save migration, transfers, industry, scheduling and finance passed');
}

function capacityChecks(models) {
  const g = new Network(models),
    copy = new Network(models);
  const e233 = models.findIndex((m) => m.code === 'E233');
  const cargo = models.findIndex((m) => m.code === 'EF210');
  assert.ok(g.order(1, e233));
  const l = g.byId.get(1);
  const startRiders = l.riders,
    startProfit = l.profit;
  advance(g, DAY);
  const d = usage(g, l);
  assert.equal(d.level, 3);
  assert.equal(d.net, l.profit - startProfit);
  assert.equal(d.parts[0].delivered, l.riders - startRiders);
  assert.equal(
    d.parts[0].trend.reduce((n, b) => n + b[1], 0),
    d.parts[0].capacity,
  );
  assert.ok(d.parts[0].left > 1 && d.parts[0].lost > 0);
  assert.equal(d.parts[1].services, 0);
  assert.equal(d.parts[1].load, 0);
  const original = g.save();
  const options = trial(g, l, 0);
  assert.equal(g.save(), original);
  assert.ok(options[1].units > options[0].units);
  assert.ok(options.at(-1).rail > 0);
  assert.ok(copy.restore(original));
  const old = copy.lines[1].riders;
  advance(copy, DAY);
  assert.equal(copy.lines[1].riders - old, options[0].units);
  assert.ok(copy.restore(original));
  copy.setPattern(copy.lines[1].fleet[0], 1);
  advance(copy, DAY);
  assert.equal(copy.lines[1].riders - old, options[1].units);
  assert.ok(copy.restore(original));
  const mixed = copy.lines[1];
  copy.s.mode = 2;
  assert.ok(copy.order(1, cargo, 1));
  advance(copy, 12 * DAY);
  const after = usage(copy, mixed);
  assert.ok(after.parts.every((p) => p.trips && p.services === 1 && p.load > 0 && p.load <= p.capacity));
  assert.ok(mixed.usage.length <= DAY + 1);
  assert.ok(g.restore(copy.save()));
  assert.deepEqual(usage(g, g.lines[1]), after);
  const corrupt = JSON.parse(g.save());
  corrupt.lines[1].usage[0][1] = 1e7;
  assert.ok(!g.restore(JSON.stringify(corrupt)));
  assert.equal(g.save(), copy.save());
  const file = backup(0, g.save());
  assert.deepEqual(decode(JSON.stringify(file)), file);
  assert.throws(() => decode(JSON.stringify({ ...file, data: original })));
  assert.throws(() => decode('['));
  assert.ok(copy.restore(decode(g.save()).data));
  assert.deepEqual(copy.s, g.s);
  console.log('Rolling capacity, mixed traffic, 24-hour forecasts, history limits and save integrity passed');
}

export function exercise(models) {
  dispatchChecks(models);
  districtChecks();
  coachChecks(models);
  throughChecks(models);
  scenicChecks(models);
  tunnelChecks(models);
  steelChecks(models);
  factoryChecks(models);
  stoppingChecks(models);
  winterChecks(models);
  checkRides(models);
  capacityChecks(models);
  expansion(models);
  assert.equal(models.length, 61);
  const g = new Network(models);
  assert.equal(g.count, 1);
  assert.equal(routes.length, 51);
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
  assert.equal(g.s.records.riders.value, manifest);
  assert.equal(g.s.records.distance.value, 515);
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
    completeLeg(circle, local);
    assert.equal(local.edge, id);
  }
  const q = home.queue[0][0],
    prevLoad = local.load - Object.values(local.through).reduce((a, b) => a + b, 0);
  assert.ok(circle.schedule(home, local, ids, true));
  assert.ok(Math.abs(home.queue[0][0] - q - prevLoad) < 0.001);
  completeLeg(circle, local);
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
    valid.replace('"version":4', '"version":9'),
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
      assert.ok(all.order(r.id, r.b === 'Shibecha' ? 22 : r.fast ? 0 : 9));
    }
  }
  assert.equal(all.hubs.size, Object.keys(cities).length);
  for (const r of routes)
    assert.ok(all.order(r.id, r.b === 'Shibecha' ? 11 : r.fast ? 3 : r.goods ? 47 : 8, 1));
  const startMS = performance.now();
  advance(all, DAY * 8);
  console.log(
    all.lines.reduce((sum, l) => sum + l.fleet.length, 0) + ' trains, 8 simulated days in',
    Math.round(performance.now() - startMS),
    'ms',
  );
  assert.ok(copy.restore(all.save()));
}

export async function campaignTest(page, shot) {
  const click = (id) =>
    page
      .locator('[data-j="' + id + '"]')
      .first()
      .click();
  const read = () => page.evaluate(() => JSON.parse(localStorage.getItem('kaitrain2.Japan.v1')));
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
    const { routes } = await import('./routes.js');
    const { profile } = await import('./survey.js');
    const route = routes[0];
    const trace = {
      km: route.km,
      seed: 1,
      tracks: 2,
      profile: profile(route, false),
      start: 3,
      end: 4,
      industry: [1, 0],
      progress: 0,
      platform: false,
    };
    if (!core.beginRun(3, 285, 212, false) || !core.useRoute(trace))
      throw Error('Cannot start Tokyo service');
    core.passing(1, 0, 240, true, 60, true);
    core.passing(2, 3, 360, false, 21, false);
    core.assemble(2);
    const leader = core.pose(2);
    if (leader[3] < 0.98 || Math.abs(leader[15] - 360) > 0.1 || Math.abs(leader[16]) > 0.1)
      throw Error('Following train left its track');
    core.assemble(1);
    const pose = core.pose(1);
    if (pose[3] > -0.98 || Math.abs(pose[15] - 240) > 0.1 || Math.abs(pose[16] - 12) > 0.1)
      throw Error('Opposing train left its track');
    core.command('warp', 96);
    core.authority(1950);
    for (let i = 0; i < 18; ++i) core.step(0.25, 0, 0, false, false, 0, 0);
    const held = core.status();
    if (held.position > 1950 || held.position < 1948 || held.speed !== 0 || !held.auto)
      throw Error('Driver did not stop for the train ahead');
    core.authority(-1);
    for (let i = 0; i < 365; ++i) core.step(0.25, 0, 0, false, false, 0, 0);
    const at = core.status();
    if (at.position < 514998 || at.speed !== 0 || !core.command('leave', 0)) throw Error('Missed Osaka');
    for (let i = 0; i < 40; ++i) core.step(0.1, 0, 0, false, false, 0, 0);
    if (core.status().onboard) throw Error('Cannot disembark');
    core.endRun();
    if (core.save() !== saved) throw Error('A national trip overwrote Midori');
    return core.catalogue().models;
  });
  exercise(models);
  for (const hub of Object.keys(cities)) assert.ok(stationNames[hub]);
  await shot('Japan');
  await click('stops:0');
  await click('append:48');
  await shot('MoreStops');
  assert.match(await page.innerText('#jp-scroll'), /Hiroshima/);
  await click('back');
  await click('map');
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
  await click('day');
  await page.waitForFunction(() => document.querySelector('#jp-clock b').textContent.includes('Day 2'));
  await click('speed:0');
  assert.ok((await read()).tonnes > 0);
  await click('ride:0:3');
  await page.waitForFunction(() => Number(document.getElementById('kph')?.textContent) > 1);
  assert.match(await page.innerText('#speed'), /EF210/);
  await page.locator('#nav [data-action="japan"]').click();
  await page.reload();
  await page.waitForSelector('#jp-panel');
  assert.equal((await read()).lines.length, 2);
  assert.match(await page.innerText('#jp-scroll'), /Tokyo – Chiba/);
  assert.equal(await page.evaluate(() => localStorage.getItem('kaitrain2.Midori.company-v2')), null);
  await click('bank');
  await click('mode:2');
  await click('project:0');
  await click('sign:2');
  await click('map');
  await click('expand');
  await click('build:');
  await click('dest:Narita');
  await shot('Build');
  await click('order');
  await click('city:Tokyo');
  await click('upgrade');
  await click('find:Tokyo');
  await click('from:Narita');
  await click('to:Osaka');
  assert.match(await page.innerText('#jp-scroll'), /Narita → Tokyo/);
  await click('traffic:1');
  assert.match(await page.innerText('#jp-scroll'), /No freight/);
  await click('traffic:0');
  await shot('Journey');
  await click('speed:12');
  const before = (await read()).clock;
  await click('day');
  await page.waitForFunction(
    (clock) => JSON.parse(localStorage.getItem('kaitrain2.Japan.v1')).clock > clock + 100,
    before,
  );
  await click('speed:0');
  const after = await read();
  assert.ok(after.transfers > 0);
  assert.equal(after.custom.length, 1);
  assert.equal(after.towns.Tokyo.platforms, 2);
  await page.reload();
  await page.waitForSelector('#jp-panel');
  await click('speed:0');
  assert.deepEqual(await read(), after);
  await click('line:51');
  await click('page:1');
  await click('timing:0:1');
  if ((await read()).lines.at(-1).fleet[0].waiting) {
    await click('speed:1');
    await page.locator('[data-j="board:0:51"]:enabled').click();
  } else await click('board:0:51');
  await page.waitForSelector('#speed');
  await shot('Platform');
  await page.locator('[data-action="action"]').first().click();
  await page.waitForSelector('[data-action="view"][data-value="1"]');
  await page.locator('[data-action="view"][data-value="1"]').click();
  await page.locator('[data-action="auto"]').click();
  await page.waitForFunction(() => +document.getElementById('kph').textContent > 0);
  await page.locator('[data-action="warp"]').click();
  for (let i = 0; i < 3; i++) await page.locator('[data-action="sky"]').click();
  await shot('WetCab');
  await page.locator('[data-action="view"][data-value="2"]').click();
  await shot('WetSeat');
  await page.locator('[data-action="view"][data-value="3"]').click();
  await shot('WetChase');
  await page.locator('#nav [data-action="japan"]').click();
  const resumed = await read();
  assert.ok(resumed.lines.at(-1).fleet[0].precise > 0 && resumed.records.speed.value > 0);
  await click('goals');
  assert.match(await page.innerText('#jp-scroll'), /Company records/);
  console.log('Campaign planning, service, 3D handoff and autosave passed');
}
