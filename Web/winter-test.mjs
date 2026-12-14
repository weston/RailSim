import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { Network, DAY } from './network.js';
import { approaches, approach, travel } from './scenic.js';
import { winterLine } from './routes.js';

export function winterChecks(models) {
  // A real EF210 on a v3 custom line, generated with 8979f8a. It has
  // through freight, a delivery market and an interrupted stop attempt.
  const previous = readFileSync(new URL('./fixtures/japan-v3-freight.json', import.meta.url), 'utf8');
  const g = new Network(models),
    copy = new Network(models);
  const old = JSON.parse(previous);
  assert.ok(g.restore(previous));
  assert.deepEqual(g.s.custom, old.custom);
  assert.ok(!g.byId.has(winterLine));
  const newId = g.s.resume.home;
  assert.equal(g.routes[newId].b, 'Junction 51');
  const service = g.byId.get(newId).fleet[0];
  assert.equal(service.edge, newId);
  assert.equal(g.s.cash, old.cash);
  assert.equal(g.s.rail, old.rail);
  for (const name in old.towns) assert.deepEqual(g.s.towns[name], old.towns[name]);
  assert.equal(g.s.works.Tokyo.market, newId);
  assert.equal(g.s.stops[0].edge, newId);
  assert.equal(g.s.stops[0].station, 'Junction 51');
  assert.equal(g.s.records.tonnes.route, newId);
  assert.deepEqual(
    service.stops.map((leg) => leg.id),
    [3, newId, newId, 3],
  );
  assert.equal(service.precise, old.lines[1].fleet[0].precise);
  assert.equal(service.pay, old.lines[1].fleet[0].pay);
  assert.ok(copy.restore(g.save()));
  assert.equal(copy.save(), g.save());
  delete g.s.resume;
  g.arrive(service);
  for (let step = 0; step < DAY; step++) g.step();
  assert.ok(g.s.tonnes > old.tonnes);
  assert.ok(g.order(winterLine, 22));
  assert.ok(copy.restore(g.save()));
  assert.equal(copy.save(), g.save());

  const start = new Network(models);
  assert.equal(start.routes[winterLine].km, 48.1);
  assert.ok(!start.order(winterLine, 3));
  assert.ok(!start.order(winterLine, 9));
  assert.ok(!start.order(winterLine, 46));
  assert.ok(!start.order(16, 11));
  const price = start.quote(start.routes[winterLine], 22);
  const [path] = approaches(start, 'winter');
  assert.equal(path.model, 22);
  assert.equal(path.first.id, winterLine);
  assert.equal(path.price.cash, price.cash);
  assert.equal(price.cash, 101311);
  assert.equal(price.rail, 3);
  assert.ok(start.order(winterLine, 22));
  assert.equal(start.s.cash, 164000 - price.cash + 26000);
  assert.equal(start.byId.get(winterLine).fleet[0].wear, 48.1);
  assert.ok(!start.trips.get('Tokyo').has('Shibecha'));
  assert.ok(!start.linked.has('Shibecha'));
  assert.ok(start.trips.get('Shibecha').has('Kushiro'));
  const preview = approach(start, winterLine, 0);
  assert.ok(preview && preview.load > 0);
  const t = travel(start, preview);
  assert.ok(Math.abs(t.precise * 48100 - 47890) < 0.01);
  start.arrive(t);
  assert.ok(copy.restore(start.save()));
  for (let i = 0; i < DAY * 12; i++) {
    start.step();
    if (i % 19 === 0) assert.ok(copy.restore(start.save()));
  }
  assert.ok(start.rewards.find((v) => v.title.endsWith('winter line')).done);
  start.s.mode = 2;
  assert.ok(start.order(16, 11));
  assert.ok(start.trips.get('Sapporo').has('Shibecha'));
  assert.equal(start.targets.find(([city]) => city === 'Sapporo')[1], 0);
  assert.ok(!start.trips.get('Tokyo').has('Shibecha'));
  assert.ok(copy.restore(start.save()));
  for (const id of [2, 8, 9, 11, 12, 13]) assert.ok(start.order(id, start.routes[id].fast ? 0 : 11));
  assert.ok(start.trips.get('Tokyo').has('Shibecha'));
  assert.equal(start.targets.find(([city]) => city === 'Sapporo')[1], 1);
  assert.ok(copy.restore(start.save()));
  console.log('Winter tourist branch, fares, transfers and v3 custom freight checkpoint conversion passed');
}

export async function winterTest(browser, url, label) {
  const context = await browser.newContext({
    isMobile: true,
    hasTouch: true,
    acceptDownloads: true,
    viewport: { width: 390, height: 844 },
    deviceScaleFactor: 2,
  });
  try {
    const page = await context.newPage();
    const errors = [];
    page.setDefaultTimeout(55000);
    page.on('pageerror', (e) => errors.push(e.message));
    page.on('console', (m) => {
      if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
        errors.push(m.text().slice(0, 240));
    });
    const tap = (selector) => {
      if (process.env.TRACE_TOUCH) console.log(label, 'winter', selector);
      return page.locator(selector).first().tap();
    };
    const jp = (cmd) => tap('[data-j="' + cmd + '"]');
    const act = (cmd, val) =>
      tap('[data-action="' + cmd + '"]' + (val === undefined ? '' : '[data-value="' + val + '"]'));
    const saved = () => page.evaluate(() => JSON.parse(localStorage.getItem('kaitrain2.Japan.v1')));
    const fits = async (selector) => {
      const d = await page.locator(selector).evaluate((el) => el.scrollWidth - el.clientWidth);
      assert.ok(d <= 1, selector + ' overflowed by ' + d);
    };
    await page.goto(url);
    await jp('speed:0');
    const init = await saved();
    await jp('expand');
    await fits('#jp-scroll');
    await tap('.jp-snow-offer');
    assert.match(await page.locator('.jp-pick-train').textContent(), /C11/);
    await jp('choose');
    await page.locator('[data-j="model:22"]').waitFor();
    assert.equal(await page.locator('[data-j="model:3"]').count(), 0);
    await jp('model:22');
    assert.deepEqual(await saved(), init);
    await jp('order');
    const bought = await saved();
    const t = bought.lines[1].fleet[0];
    assert.equal(t.model, 22);
    assert.equal(t.edge, winterLine);
    assert.equal(bought.cash, init.cash - 101311 + 26000);
    assert.equal(bought.rail, init.rail - 3 + 2);
    assert.ok(t.pay > t.cost && t.load > 0);
    await jp('scenic:winter:50:0');
    await fits('#jp-vista');
    await tap('[data-trip=travel]');
    await page.waitForSelector('.film [aria-label=Play]');
    const checkpoint = await saved();
    assert.equal(checkpoint.resume.landmark, 'winter');
    assert.ok(Math.abs(checkpoint.lines[1].fleet[0].precise * 48.1 - 1.302) < 0.001);
    await page.reload();
    await jp('resume');
    await page.waitForSelector('.film [aria-label=Play]');
    assert.deepEqual(await saved(), checkpoint);
    const [photo] = await Promise.all([page.waitForEvent('download'), tap('[data-shot=capture]')]);
    assert.match(photo.suggestedFilename(), /^kaitrain2-C11-\d+\.jpg$/);
    assert.ok(readFileSync(await photo.path()).length > 14000);
    const printed = await saved();
    assert.equal(printed.album[0].id, 'winter');
    assert.equal(printed.rail, checkpoint.rail + 1);
    await tap('[data-shot=exit]');
    await act('view', 3);
    for (let n = 0; n < 3; n++) await act('sky');
    await page.locator('[data-action=sky]').filter({ hasText: 'Snow' }).waitFor();
    await act('view', 2);
    await act('view', 1);
    assert.equal(await page.locator('[data-action=warp]').count(), 0);
    await act('auto');
    await act('view', 3);
    for (const n of [8, 32, 96]) await act('warp', n);
    await page.locator('[data-action=continue]').waitFor();
    const arrived = await saved();
    assert.ok(!arrived.resume);
    assert.equal(arrived.lines[1].riders, t.load);
    assert.equal(arrived.lines[1].profit, t.pay - t.cost);
    assert.ok(arrived.lines[1].fleet[0].reverse);
    await act('japan');
    await page.reload();
    await jp('goals');
    const card = page.locator('.jp-album [data-j="scenic:winter"] img');
    assert.equal(await card.getAttribute('src'), printed.album[0].thumb);
    await jp('fleet');
    await jp('service:50:0');
    assert.match(await page.locator('.jp-winter-goal').textContent(), new RegExp(t.load + ' / 1,000'));
    assert.deepEqual(errors, []);
    console.log(
      label,
      'C11 purchase, winter postcard, resumed trip, snowfall, paid arrival and goal progress passed',
    );
  } finally {
    await context.close();
  }
}
