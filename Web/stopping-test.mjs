import assert from 'node:assert/strict';
import { Network, DAY } from './network.js';
import { approach, travel } from './scenic.js';
import { acceptStop, rateStop, starsFor, stationName } from './stopping.js';

export async function stoppingTest(browser, url, label) {
  const context = await browser.newContext({
    isMobile: true,
    hasTouch: true,
    viewport: { width: 390, height: 844 },
    deviceScaleFactor: 2,
  });
  try {
    const p = await context.newPage(),
      errors = [];
    p.setDefaultTimeout(48000);
    p.on('pageerror', (e) => errors.push(e.message));
    p.on('console', (m) => {
      if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
        errors.push(m.text().slice(0, 300));
    });
    const tap = (s) => p.locator(s).first().tap();
    const jp = (id) => tap('[data-j="' + id + '"]');
    const read = () => p.evaluate(() => JSON.parse(localStorage.getItem('DreamRail.Japan.v1')));
    const capture = async (tag, selector) => {
      if (process.env.TRACE_TOUCH) console.log(label, tag);
      assert.ok(
        (await p.locator(selector).evaluate((el) => el.scrollWidth - el.clientWidth)) < 2,
        tag + ' too wide',
      );
      await p.screenshot({ path: 'BuildLocal/' + label + 'Stop' + tag + '.jpg', quality: 91 });
    };
    const aim = async (selector = '.brake-range', fraction = 0.5) => {
      const box = await p.locator(selector).boundingBox();
      await p.touchscreen.tap(box.x + fraction * box.width, box.y + box.height / 2);
    };
    await p.goto(url);
    await jp('speed:0');
    const initial = await read();
    await jp('challenge:0:0');
    await capture('Brief', '#station-briefing');
    await tap('[data-stop=cancel]');
    assert.deepEqual(await read(), initial);
    await jp('challenge:0:0');
    await tap('[data-stop=take]');
    await p.locator('#braking[data-phase=ready]').waitFor();
    await capture('Entry', '#braking');
    const checkpoint = await read();
    assert.ok(checkpoint.resume.approach);
    const train = checkpoint.lines[0].fleet[0];
    assert.equal(train.speed, 54);
    await p.setViewportSize({ width: 844, height: 390 });
    await capture('Wide', '#braking');
    await aim('.brake-field', 1);
    await p.locator('#braking[data-done]').waitFor();
    await capture('Miss', '#braking');
    assert.equal(await p.locator('.stop-result .earned').count(), 0);
    await tap('[data-brake=retry]');
    await p.locator('#braking[data-phase=ready]').waitFor();
    assert.deepEqual(await read(), checkpoint);
    await aim();
    await p.locator('#braking[data-phase=good]').waitFor();
    await p.setViewportSize({ width: 390, height: 844 });
    await p.reload();
    await jp('resume');
    await p.locator('#braking[data-phase=ready]').waitFor();
    assert.deepEqual(await read(), checkpoint);
    await aim();
    await p.locator('#braking[data-step=stop]').waitFor();
    await aim();
    await p.locator('#braking[data-phase=good]').waitFor();
    await capture('Pressure', '#braking');
    await p.locator('#braking[data-done]').waitFor();
    await capture('Mark', '#braking');
    assert.equal(await p.locator('.stop-result .earned').count(), 3);
    assert.deepEqual(await read(), checkpoint);
    await tap('#braking .primary[data-brake=dock]');
    await p.locator('[data-action=continue]').waitFor();
    const arrival = await read();
    assert.ok(!arrival.resume);
    assert.equal(arrival.stops.length, 1);
    assert.ok(Math.abs(arrival.stops[0].cm) <= 25);
    assert.equal(arrival.stops[0].station, 'Osaka');
    assert.equal(arrival.rail, checkpoint.rail + 1);
    assert.equal(arrival.cash, checkpoint.cash + train.pay - train.cost + 6000);
    assert.equal(arrival.riders, checkpoint.riders + train.load);
    await tap('[data-action=leave]');
    await tap('#nav [data-action=japan]');
    await p.reload();
    await jp('goals');
    await p.locator('.station-best').waitFor();
    assert.equal(await p.locator('.station-best .earned').count(), 3);
    assert.deepEqual(await read(), arrival);
    await jp('challenge:0:0');
    await tap('[data-stop=take]');
    await p.locator('#braking[data-phase=ready]').waitFor();
    await tap('#braking .stop-header [data-brake=dock]');
    await p.locator('#braking').waitFor({ state: 'hidden' });
    const handed = await read();
    assert.ok(handed.resume.auto && !handed.resume.approach);
    assert.deepEqual(handed.stops, arrival.stops);
    assert.deepEqual(errors, []);
    console.log(
      label,
      'Station retry, checkpoint, full-brake miss, 3 stars, tickets, step out, driver hand-off passed',
    );
  } finally {
    await context.close();
  }
}

export function stoppingChecks(models) {
  const g = new Network(models),
    h = new Network(models);
  const fresh = g.save();
  assert.equal(approach(g, 42, 0), null);
  assert.equal(approach(g, 0, 3), null);
  const plan = approach(g, 0, 0);
  assert.equal(g.save(), fresh);
  assert.equal(plan.clock, 21);
  assert.equal(plan.minutes, 252);
  assert.equal(plan.cash, 0);
  assert.equal(plan.load, g.lines[0].fleet[0].load);
  g.step();
  const changed = g.save();
  assert.equal(travel(g, plan), null);
  assert.equal(g.save(), changed);
  assert.ok(g.restore(fresh));
  const t = travel(g, plan);
  assert.equal(t.speed, 54);
  assert.equal(stationName(g.routes, t), 'Osaka');
  assert.equal(travel(g, plan), null);
  assert.equal(g.s.riders, 0);
  g.s.resume = { home: 0, slot: 0, view: 1, auto: false, platform: false, sky: 0, approach: true };
  assert.ok(h.restore(g.save()));
  assert.equal(approach(g, 0, 0), null);
  function invalid(bad) {
    const s = JSON.parse(g.save());
    bad(s);
    const prior = h.save();
    assert.ok(!h.restore(JSON.stringify(s)));
    assert.equal(h.save(), prior);
  }
  for (const bad of [
    (s) => (s.resume.auto = true),
    (s) => (s.resume.approach = 1),
    (s) => (s.resume.view = 2),
    (s) => (s.resume.platform = true),
    (s) => (s.lines[0].fleet[0].speed = 44),
    (s) => (s.lines[0].fleet[0].precise -= 0.0001),
    (s) => (s.resume.place = [0, 0]),
  ])
    invalid(bad);
  delete g.s.resume;
  const cash = g.s.cash,
    rail = g.s.rail;
  const q = (cm) => ({ finished: true, rescued: false, remaining: -cm / 100 });
  for (const stop of [{ ...q(0), finished: false }, { ...q(0), rescued: true }, q(301), q(-301), q(NaN)]) {
    assert.equal(acceptStop(g, t, stop).stars, 0);
    assert.equal(g.s.cash, cash);
  }
  for (const [cm, stars, change, total] of [
    [-300, 1, 1, -300],
    [-220, 1, 0, -220],
    [295, 1, 0, -220],
    [101, 1, 0, 101],
    [100, 2, 1, 100],
    [-26, 2, 0, -26],
    [-25, 3, 1, -25],
    [0, 3, 0, 0],
    [1, 3, 0, 0],
  ]) {
    assert.equal(starsFor(cm), stars);
    const before = g.save();
    const rating = rateStop(g, t, q(cm));
    assert.equal(g.save(), before);
    assert.equal(rating.cash, change * 2000);
    assert.deepEqual(acceptStop(g, t, q(cm)), rating);
    assert.equal(g.s.cash, cash + 2000 * stars);
    assert.equal(g.s.rail, rail + Number(stars === 3));
    assert.equal(g.s.stops[0].cm, total);
  }
  assert.ok(h.restore(g.save()));
  for (const bad of [
    (s) => (s.stops = null),
    (s) => s.stops.push(s.stops[0]),
    (s) => (s.stops[0].model = -1),
    (s) => (s.stops[0].station = 'Tokyo'),
    (s) => (s.stops[0].cm = 301),
    (s) => (s.stops[0].cm = 0.5),
    (s) => s.stops[0].clock++,
    (s) => (s.stops[0].edge = 42),
  ])
    invalid(bad);
  const { load, pay, cost } = t;
  g.arrive(t);
  assert.equal(g.s.cash, cash + 6000 + pay - cost);
  assert.equal(g.s.riders, load);
  const back = travel(g, approach(g, 0, 0));
  assert.equal(acceptStop(g, back, q(4)).station, 'Tokyo');
  assert.equal(g.s.stops.length, 2);
  assert.equal(g.s.rail, rail + 2);
  assert.ok(h.restore(g.save()));
  const through = new Network(models);
  assert.ok(through.routeTrain(through.lines[0], through.lines[0].fleet[0], [0, 48]));
  for (const station of ['Osaka', 'Okayama', 'Osaka', 'Tokyo']) {
    const leg = travel(through, approach(through, 0, 0));
    assert.equal(leg.speed, 54);
    assert.equal(acceptStop(through, leg, q(0)).station, station);
    through.arrive(leg);
    assert.ok(h.restore(through.save()));
  }
  assert.equal(through.s.stops.length, 3);
  const f = new Network(models);
  assert.ok(f.order(3, 44));
  for (let i = 0; i < DAY - 2; i++) f.step();
  const freight = approach(f, 3, 0);
  const wagon = travel(f, freight);
  assert.ok(models[wagon.model].freight);
  assert.equal(acceptStop(f, wagon, q(24)).stars, 3);
  f.arrive(wagon);
  assert.ok(h.restore(f.save()));
  assert.ok(h.s.tonnes > 0);
  console.log(
    'Stop preview, retry, upgrades, records, through service, loaded freight and corrupt saves passed',
  );
}

// Exercise the public keyboard and standard controller event paths separately
// from touch. A held button must produce one edge even across a scene change.
export async function stopInputTest(browser, url) {
  const page = await browser.newPage({ viewport: { width: 1280, height: 720 } });
  const errors = [];
  page.on('pageerror', (e) => errors.push(e.message));
  try {
    await page.addInitScript(() => {
      const pad = {
        mapping: 'standard',
        axes: [0, 0, 0, 0],
        buttons: Array.from({ length: 17 }, () => ({ pressed: false })),
      };
      Object.defineProperty(navigator, 'getGamepads', { value: () => [pad] });
    });
    const button = (i, pressed) =>
      page.evaluate(
        ([index, value]) => (navigator.getGamepads()[0].buttons[index].pressed = value),
        [i, pressed],
      );
    await page.goto(url);
    await page.locator('[data-j="speed:0"]').first().click();
    await page.locator('[data-j="challenge:0:0"]').first().click();
    await page.locator('[data-stop=take]').click();
    await page.locator('#braking[data-phase=ready]').waitFor();
    await button(0, true);
    await page.locator('#braking[data-phase=more]').waitFor();
    await button(0, false);
    await button(3, true);
    await page.locator('#braking[data-phase=ready]').waitFor();
    await page.keyboard.press('ArrowRight');
    await page.locator('#braking[data-phase=more]').waitFor();
    await button(3, false);
    await page.evaluate(() => (navigator.getGamepads()[0].axes[0] = 1));
    await page.waitForFunction(() => parseInt(document.querySelector('.brake-footer b').textContent) > 85);
    await page.evaluate(() => (navigator.getGamepads()[0].axes[0] = 0));
    await page.keyboard.press('r');
    await page.locator('#braking[data-phase=ready]').waitFor();
    await button(1, true);
    await page.locator('#jp-clock').waitFor();
    assert.deepEqual(errors, []);
    console.log('Stop challenge keyboard and simulated standard gamepad passed');
  } finally {
    await page.close();
  }
}
