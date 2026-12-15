import assert from 'node:assert/strict';
import { cities, routes } from './routes.js';
import { alignments, hubs } from './alignments.js';
import { rideTrip } from './ride-trip.js';
import { conditions } from './weather.js';
import { cameraLocation, mercator } from './geography.js';
import { Rides, distanceOf, rideKm, endpoints, passiveLimit, minute, fare, trackPrice } from './rides.js';

export function checkRides(models) {
  assert.equal(alignments.length, routes.length);
  for (const r of routes) {
    const short = { ...r, km: distanceOf(r.id), short: true };
    const out = cameraLocation(short);
    const back = cameraLocation({ ...short, reverse: true });
    for (let x = 0; x < short.km * 1000; x += 37) {
      const a = out(x),
        b = out(x + 1),
        c = back(short.km * 1000 - x);
      const p = mercator(a.point),
        q = mercator(b.point);
      const distance = Math.hypot(q[0] - p[0], q[1] - p[1]) / p[2];
      assert.ok(Math.abs(distance - 1) < 0.001, r.name + ' terrain scale ' + distance);
      assert.equal(a.heading, b.heading);
      assert.ok(Math.abs(c.heading - a.heading - Math.PI) < 1e-10);
      assert.ok(Math.hypot(a.point[0] - c.point[0], a.point[1] - c.point[1]) < 1e-10);
    }
    const price = trackPrice(r);
    if (r.id === 1) assert.equal(price, 0);
    else assert.ok(price >= r.km * 5 && price < r.km * 5 + 10);
    const p = alignments[r.id];
    assert.deepEqual(p[0], hubs[r.a]);
    assert.deepEqual(p.at(-1), hubs[r.b]);
    assert.ok(p.length > 20);
    let length = 0;
    for (let i = 1; i < p.length; ++i) {
      const [x, y] = p[i - 1],
        [u, v] = p[i];
      length += Math.hypot((u - x) * 90, (v - y) * 111);
    }
    // City hubs include local connectors to the high speed stations.
    assert.ok(Math.abs(length / r.km - 1) < 0.2, r.name);
  }
  const origin = 1_800_000_000_000,
    game = new Rides(models, origin),
    other = new Rides(models);
  let now = origin;
  const skies = conditions.map((_, i) => i);
  for (const sky of skies) {
    const runs = new Set();
    for (let i = 0; i < skies.length - 1; i++) {
      const railway = new Rides(models, origin);
      const ticket = railway.start(() => (sky + 0.5) / skies.length);
      assert.equal(ticket.sky, sky);
      assert.equal(rideTrip(railway).sky, sky);
      assert.equal(
        railway.start(() => assert.fail('Resume must not roll weather')),
        ticket,
      );
      railway.update(ticket, { position: rideKm(1, ticket) * 1000, speed: 0 });
      assert.equal(railway.finish(ticket, now), fare);
      runs.add(railway.start(() => (i + 0.5) / (skies.length - 1)).sky);
    }
    assert.deepEqual(runs, new Set(skies.filter((n) => n !== sky)));
  }
  const later = (m) => (now += minute * m);
  const check = () => {
    assert.ok(other.read(game.save()));
    assert.deepEqual(game.s, other.s);
    assert.ok(game.s.cash >= 0);
  };
  const finish = () => {
    const l = game.line,
      start = endpoints(l),
      p = game.start();
    const position = rideKm(l.id, p) * 1000 - 1;
    assert.equal(game.finish(p, now), 0);
    game.update(p, { position, speed: 7 });
    assert.equal(game.finish(p, now), 0);
    game.update(p, { position, speed: 0 });
    const cash = game.s.cash;
    assert.equal(game.finish(p, now), fare);
    assert.equal(game.finish(p, now), 0);
    assert.equal(game.s.cash, cash + fare);
    assert.equal(game.s.passive, 0);
    assert.deepEqual(endpoints(l), start.reverse());
    check();
  };
  check();
  assert.equal(game.s.cash, 0);
  const test = new Rides(models, origin);
  // Before W9 was a separate model, the eight-car 500 had a 300 km/h
  // limit. Keep both directions of a paid ride, even if one is parked.
  const old500 = new Rides(models, origin);
  old500.line.rides = 8;
  old500.s.cash = 800;
  assert.ok(old500.buyTrain('500'));
  assert.equal(old500.s.cash, 100);
  const ticket500 = old500.start();
  Object.assign(ticket500, { position: 1392, speed: 300 });
  old500.line.back = { ...ticket500, position: 503, speed: 297 };
  const updated = new Rides(models, origin);
  assert.ok(updated.read(old500.save()));
  assert.equal(updated.model.code, '500');
  assert.equal(updated.s.cash, 100);
  assert.equal(updated.count, 8);
  assert.deepEqual(updated.line.trip, { ...ticket500, speed: 285 });
  assert.deepEqual(updated.line.back, { ...old500.line.back, speed: 285 });
  assert.ok(!updated.s.trains.includes('500W'));
  const previousGSE = new Rides(models, origin);
  previousGSE.line.rides = 8;
  previousGSE.s.cash = 800;
  assert.ok(previousGSE.buyTrain('GSE'));
  const oldSeat = previousGSE.start();
  Object.assign(oldSeat, { position: 1031, speed: 120 });
  previousGSE.line.back = { ...oldSeat, position: 372, speed: 79 };
  const newSeat = new Rides(models, origin);
  assert.ok(newSeat.read(previousGSE.save()));
  assert.deepEqual(newSeat.line.trip, { ...oldSeat, speed: 110 });
  assert.deepEqual(newSeat.line.back, previousGSE.line.back);
  assert.equal(newSeat.s.cash, previousGSE.s.cash);
  oldSeat.speed = 129;
  assert.ok(!newSeat.read(previousGSE.save()));
  // Same name and top speed, separate tickets and ownership. Buy H5
  // while the E5 is still away, then save one trip in each direction.
  const pair = new Rides(models, origin);
  pair.line.rides = 14;
  pair.s.cash = 1400;
  assert.ok(pair.buyTrain('E5'));
  const south = pair.start();
  assert.equal(south.train, 'E5');
  assert.ok(pair.update(south, { position: 813, speed: 103 }));
  assert.ok(pair.buyTrain('H5'));
  assert.equal(pair.s.cash, 0);
  assert.ok(pair.chooseJourney('Yokohama', 'Tokyo'));
  const north = pair.start();
  assert.equal(north.train, 'H5');
  assert.ok(pair.update(north, { position: 716, speed: 97 }));
  const twins = new Rides(models, origin);
  assert.ok(twins.read(pair.save()));
  assert.deepEqual(twins.s.trains, ['E233', 'E5', 'H5']);
  assert.equal(twins.model.code, 'H5');
  assert.deepEqual(twins.line.trip, north);
  assert.deepEqual(twins.line.back, south);
  assert.ok(twins.chooseJourney('Tokyo', 'Yokohama') && twins.chooseTrain('E5'));
  assert.deepEqual(twins.start(), south);
  const kyushu = new Rides(models, origin);
  kyushu.line.rides = 9;
  kyushu.s.cash = 900;
  assert.ok(kyushu.buyTrain('N700S') && kyushu.buyTrain('Kamome'));
  const y1 = kyushu.start();
  assert.equal(y1.train, 'Kamome');
  assert.ok(kyushu.update(y1, { position: 41, speed: 65 }));
  const port = new Rides(models, origin);
  assert.ok(port.read(kyushu.save()));
  assert.deepEqual(port.s.trains, ['E233', 'N700S', 'Kamome']);
  assert.equal(port.model.code, 'Kamome');
  assert.equal(rideTrip(port).limit, 260);
  const local = new Rides(models, origin);
  local.line.rides = 4;
  local.s.cash = 400;
  assert.ok(local.buyTrain('Chuo'));
  assert.equal(local.s.cash, 0);
  const t1 = local.start();
  assert.equal(t1.train, 'Chuo');
  assert.ok(local.update(t1, { position: 28, speed: 22 }));
  const tokyo = new Rides(models, origin);
  assert.ok(tokyo.read(local.save()));
  assert.deepEqual(tokyo.s.trains, ['E233', 'Chuo']);
  assert.equal(tokyo.model.code, 'Chuo');
  assert.equal(rideTrip(tokyo).limit, 120);
  ticket500.speed = 309;
  assert.equal(updated.read(old500.save()), null);
  assert.ok(!test.unlimited);
  test.unlimited = true;
  assert.ok(test.shops && test.build(0) && test.buyTrain('N700S'));
  assert.ok(test.s.cash === 0 && test.line.paid === 0);
  assert.ok(other.read(test.save()) && other.unlimited);
  const express = rideTrip(other);
  assert.ok(express.km > 6 && express.km < 8);
  assert.equal(express.limit, 300);
  assert.ok(other.update(express.trip, { position: 2950, speed: 300, auto: true }));
  assert.equal(other.finish(express.trip), 0);
  const halfway = new Rides(models);
  assert.ok(halfway.read(other.save()));
  assert.equal(rideTrip(halfway).km, express.km);
  assert.ok(halfway.chooseTrain('E233'));
  const swapped = rideTrip(halfway);
  assert.equal(swapped.km, express.km);
  assert.equal(swapped.resumeSpeed, 120);
  assert.equal(swapped.trip.position, 2950);
  assert.ok(halfway.chooseJourney('Osaka', 'Tokyo'));
  halfway.s.full = true;
  assert.equal(rideTrip(halfway).km, routes[0].km);
  assert.ok(other.read(test.save()));
  assert.equal(other.collect(origin + 100 * minute), 100);
  other.unlimited = false;
  assert.ok(!other.buyTrain('C11') && !other.build(2));
  assert.ok(test.read(other.save()));
  assert.ok(!test.unlimited && test.shops && test.chooseLine(0) && test.chooseTrain('N700S'));
  assert.equal(test.s.cash, 100);
  for (const invalid of [
    null,
    { enabled: 'yes', trains: [] },
    { enabled: true, trains: ['N700S', 'N700S'] },
    { enabled: true, trains: ['C11'] },
  ]) {
    assert.ok(!other.read(JSON.stringify({ ...test.s, testing: invalid })));
  }
  test.unlimited = true;
  while (test.offers.length) assert.ok(test.build(test.offers[0].id));
  for (const m of models) if (!test.s.trains.includes(m.code)) assert.ok(test.buyTrain(m.code));
  test.unlimited = false;
  assert.ok(other.read(test.save()));
  assert.deepEqual(other.s, test.s);
  assert.equal(other.s.cash, 100);
  assert.deepEqual(endpoints(game.line), ['Tokyo', 'Yokohama']);
  assert.equal(game.s.train, 'E233');
  assert.equal(game.departures('Yokohama').length, 0);
  assert.ok(!game.chooseJourney('Yokohama', 'Tokyo'));
  assert.deepEqual(game.offers, []);
  assert.ok(!game.swap() && !game.build(0) && !game.chooseTrain('N700S'));
  finish();
  assert.ok(!game.shops && !game.swap());
  finish();
  assert.ok(game.shops);
  assert.ok(!game.buyTrain('N700S') && !game.build(0));
  assert.equal(game.s.cash, 200);
  assert.deepEqual(game.offers.slice(0, 2).map(trackPrice), [150, 200]);
  const early = new Rides(models);
  assert.ok(early.read(game.save()));
  assert.ok(early.build(3));
  assert.equal(early.s.cash, 0);
  assert.equal(early.line.paid, 200);
  assert.ok(other.read(early.save()));
  assert.deepEqual(
    early.departures('Tokyo').map((d) => d.to),
    ['Yokohama', 'Chiba'],
  );
  assert.deepEqual(
    early.departures('Chiba').map((d) => d.to),
    ['Tokyo'],
  );
  assert.ok(!early.chooseJourney('Chiba', 'Yokohama') && !early.chooseJourney('Tokyo', 'Osaka'));
  assert.ok(early.chooseJourney('Chiba', 'Tokyo'));
  const inbound = early.start();
  early.update(inbound, { position: 51, speed: 10, view: 3, auto: true });
  assert.ok(early.chooseJourney('Tokyo', 'Chiba'));
  const outbound = early.start();
  assert.notEqual(outbound.sky, inbound.sky);
  assert.equal(outbound.position, 0);
  assert.ok(!early.update(inbound, { position: 400, speed: 87 }));
  early.update(outbound, { position: 810, speed: 0, view: 1, auto: false });
  assert.ok(other.read(early.save()));
  assert.equal(other.start().position, 810);
  assert.ok(other.chooseJourney('Chiba', 'Tokyo'));
  const saved = other.start();
  assert.deepEqual(saved, inbound);
  other.update(saved, { position: distanceOf(3) * 1000, speed: 0 });
  assert.equal(other.finish(saved, now), fare);
  assert.equal(other.finish(saved, now), 0);
  assert.deepEqual(other.start(), outbound);
  assert.equal(other.s.cash, fare);
  finish();
  finish();
  assert.ok(game.buyTrain('N700S'));
  assert.equal(game.s.cash, 0);
  assert.ok(!game.buyTrain('N700S'));
  assert.equal(game.collect(now + minute - 1), 0);
  assert.equal(game.collect(later(2.5)), 2);
  check();
  assert.equal(game.collect(origin), 0);
  assert.equal(game.collect(later(0.5)), 1);
  assert.equal(game.collect(later(10000)), passiveLimit - 3);
  check();
  assert.equal(other.collect(later(10000)), 0);
  assert.equal(game.collect(now), 0);
  finish();
  assert.equal(game.collect(now), 0);
  assert.equal(game.collect(later(3000)), passiveLimit);
  finish();
  assert.ok(!game.build(45));
  assert.ok(game.build(2));
  assert.equal(game.s.cash, 250);
  assert.equal(game.line.paid, 150);
  assert.ok(!game.build(2));
  for (const [id, price] of [
    [2, 400],
    [4, 500],
    [0, 600],
  ]) {
    const old = JSON.parse(game.save());
    old.lines[0].rides = 10;
    old.lines[1] = { id, reverse: false, rides: 0 };
    old.route = id;
    old.cash = 1000 - 400 - price + 200;
    assert.ok(other.read(JSON.stringify(old)));
    assert.equal(other.s.cash, old.cash);
    other.collect(now + 100 * minute);
    assert.ok(other.build(3));
    const next = other.save();
    assert.ok(other.read(next));
    assert.equal(other.save(), next);
  }
  const trip = game.start();
  assert.ok(game.update(trip, { position: 600, speed: 160, view: 6 }));
  assert.ok(!game.swap() && !game.update(trip, { position: Infinity, speed: 0 }));
  check();
  for (const legacy of [
    { view: 4, running: true },
    { view: 2, place: [0, 2], running: true },
    { view: 0, running: false },
    { view: 0, position: 0, speed: 0, running: false, platform: true },
  ]) {
    const old = JSON.parse(game.save());
    const saved = Object.assign(old.lines[1].trip, legacy);
    delete saved.metres;
    delete saved.sky;
    assert.ok(other.read(JSON.stringify(old)));
    assert.deepEqual(rideTrip(other).trip, {
      position: saved.position,
      speed: saved.speed,
      running: saved.running,
      train: saved.train,
      full: saved.full,
      sky: old.sky,
      view: legacy.view === 4 ? 3 : 1,
    });
    assert.equal(other.s.cash, old.cash);
  }
  assert.ok(game.chooseLine(1));
  assert.ok(game.chooseTrain('E233'));
  assert.ok(game.chooseLine(2));
  assert.equal(game.start().position, 600);
  assert.equal(game.start().speed, 120);
  assert.equal(game.start().place, undefined);
  // Older checkpoints predate the explicit Go / Stop command.
  assert.ok(rideTrip(game).running);
  game.update(trip, { position: 610, speed: 75, view: 1, auto: false });
  check();
  assert.ok(!rideTrip(other).running);
  assert.equal(rideTrip(other).resumeSpeed, 75);
  game.update(trip, { position: 640, speed: 0, view: 1, auto: true });
  check();
  assert.ok(rideTrip(other).running);
  check();
  const before = other.save();
  for (const damage of [
    (s) => (s.cash = 1e10),
    (s) => s.trains.push('N700S'),
    (s) => s.lines.push(s.lines[0]),
    (s) => (s.route = 0),
    (s) => (s.lines[1].id = 45),
    (s) => (s.lines[1].paid = 1),
    (s) => (s.lines[1].trip.speed = -1),
    (s) => (s.lines[1].trip.sky = 6),
    (s) => (s.lines[1].trip.sky = '1'),
    (s) => (s.lines[1].back = { ...s.lines[1].trip, sky: -1 }),
    (s) => (s.lines[1].trip.metres = 160),
    (s) => (s.lines[1].trip.metres = 6401),
    (s) => (s.lines[1].trip.metres = 32000),
    (s) => (s.lines[1].back = { ...s.lines[1].trip, position: 1e20 }),
    (s) => (s.lines[1].trip.running = 'false'),
    (s) => (s.lines[1].trip.platform = true),
    (s) => (s.lines[1].trip.train = 'Nonsense'),
    (s) => (s.stamp = null),
    (s) => (s.passive = 101),
    (s) => (s.train = 'Nope'),
    (s) => (s.sky = 6),
    (s) => (s.kind = 'Japan'),
  ]) {
    const broken = JSON.parse(before);
    damage(broken);
    assert.ok(!other.read(JSON.stringify(broken)), damage.toString());
    assert.equal(other.save(), before);
  }
  while (game.offers.length) {
    const r = game.offers[0];
    for (let n = 0; !game.build(r.id); n++) {
      assert.ok(n < Math.ceil(trackPrice(r) / fare));
      finish();
    }
  }
  assert.equal(game.s.lines.length, routes.length);
  assert.equal(game.stations.size, Object.keys(cities).length);
  for (const m of models) {
    if (game.s.trains.includes(m.code)) continue;
    for (let n = 0; !game.buyTrain(m.code); n++) {
      assert.ok(n < 8);
      finish();
    }
  }
  assert.equal(game.s.trains.length, models.length);
  check();
  let combinations = 0;
  for (const r of routes) {
    assert.ok(game.chooseLine(r.id));
    for (const m of models) {
      assert.ok(game.chooseTrain(m.code));
      assert.equal(game.start().train, m.code);
      const p = game.line.trip;
      // A swap underway must preserve the old span, even on a faster set.
      if (p.position === 0 && m.code !== 'E233')
        assert.ok(rideKm(r.id, p) * 1000 >= m.shortMetres - 0.01, r.name + ' ' + m.code);
      game.update(p, { position: rideKm(r.id, p) * 1000, speed: 0 });
      assert.equal(game.finish(p, now), fare);
      combinations++;
    }
  }
  check();
  console.log(
    'Opening shuttle, capped passive income, recovery, ' +
      combinations +
      ' choices and ticket accounting passed',
  );
}
