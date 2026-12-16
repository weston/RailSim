import assert from 'node:assert/strict';
import { Network } from './network.js';
import { testTrip } from './production.js';
import { finishTrial, kindsTested, trialTime, fastest } from './trials.js';
import { buildTime, installation, welding, dolly } from './works-motion.js';

export function factoryChecks(models) {
  const g = new Network(models);
  for (let k = 0; k <= 1800; k++) {
    const t = k * 0.01;
    const frame = installation(t);
    const { lift, raise, arc, release, gate } = frame;
    assert.ok(lift >= 0 && lift <= 2.32);
    if (raise) assert.equal(release, 1);
    if (release) assert.equal(lift, 0);
    if (gate) assert.ok(lift === 0 && release === 1);
    if (arc) {
      assert.equal(lift, 2.32);
      for (const width of [1.36, 1.65, 1.73]) {
        const { theta, base, elbow, wrist } = welding(t, 0.057, width);
        const r =
          2.51 * Math.cos(base) + 2.23 * Math.cos(base + elbow) + 0.9 * Math.cos(base + elbow + wrist);
        const y = -5.31 + r * Math.sin(theta);
        assert.ok(Math.abs(y + width + 0.03) < 0.001);
      }
    }
  }
  const end = installation(buildTime);
  assert.ok(end.coating === 1 && end.gate === 1 && end.raise === 1);
  for (const [i, model] of models.entries()) {
    const run = testTrip(model, i);
    assert.equal(run.profile.length, 114);
    assert.equal(run.t.model, i);
    assert.ok(run.factory && !run.order);
    for (const aspect of [0.46, 1.33, 1.78, 2.17]) {
      for (let t = 0; t <= buildTime; t += 0.25) {
        const shot = dolly(t, model, aspect);
        assert.ok(shot.every(Number.isFinite));
        assert.ok(shot[6] >= 45 && shot[6] <= 80);
      }
    }
  }
  assert.equal(trialTime(59.99), '1:00.0');
  const cash = g.s.cash,
    rail = g.s.rail;
  const run = {
    elapsed: 570,
    peak: 155.2,
    sixty: 17,
    kilometre: 47.61,
    braking: 152,
    finished: true,
    trace: [0, ...new Array(35).fill(120), 0],
  };
  assert.ok(!finishTrial(g, 0, { ...run, finished: false }));
  assert.ok(!finishTrial(g, 0, { ...run, peak: 560 }));
  assert.ok(!finishTrial(g, 100, run));
  for (const [i, t] of [
    [0, 572],
    [0, 570],
    [0, 590],
    [3, 568],
    [12, 660],
  ]) {
    const peak = Math.min(155, models[i].speed);
    const record = finishTrial(g, i, { ...run, elapsed: t, peak });
    assert.equal(record.last.elapsed, t);
    assert.equal(g.s.cash, cash);
  }
  assert.equal(g.s.trials[0].previous, 572);
  assert.equal(g.s.trials[0].best.elapsed, 570);
  assert.equal(g.s.trials[0].count, 3);
  assert.equal(fastest(g.s.trials), 3);
  assert.equal(fastest(g.s.trials, 3), 0);
  assert.equal(kindsTested(g), 2);
  assert.ok(finishTrial(g, 9, { ...run, elapsed: 830, peak: 100, trace: [0, ...new Array(35).fill(99), 0] }));
  assert.equal(g.s.cash, cash + 22000);
  assert.equal(g.s.rail, rail + 3);
  const h = new Network(models);
  assert.ok(h.restore(g.save()));
  assert.deepEqual(h.s.trials, g.s.trials);
  h.checkGoals();
  assert.equal(h.s.rail, rail + 3);
  for (const bad of [
    (s) => (s.trials = null),
    (s) => (s.trials['01'] = s.trials[3]),
    (s) => (s.trials[3].count = -1),
    (s) => (s.trials[3].last.peak = -12),
    (s) => (s.trials[3].best.trace[3] = 'x'),
    (s) => s.trials[0].last.trace.pop(),
  ]) {
    const s = JSON.parse(g.save());
    bad(s);
    assert.ok(!h.restore(JSON.stringify(s)));
    assert.equal(h.save(), g.save());
  }
  console.log('Assembly timeline, crane clearance, arm reach, trial records, reward and recovery passed');
}

export async function worksTest(browser, url, label) {
  const context = await browser.newContext({
    isMobile: true,
    hasTouch: true,
    viewport: { width: 390, height: 844 },
    deviceScaleFactor: 2,
  });
  try {
    const p = await context.newPage(),
      errors = [];
    p.setDefaultTimeout(45000);
    p.on('pageerror', (e) => errors.push(e.message));
    p.on('console', (m) => {
      if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
        errors.push(m.text().slice(0, 300));
    });
    const tap = (s) => p.locator(s).first().tap();
    const jp = (id) => tap('[data-j="' + id + '"]');
    const act = (id) => tap('[data-action="' + id + '"]');
    const capture = async (tag, selector) => {
      if (process.env.TRACE_TOUCH) console.log(label, tag);
      const width = await p.locator(selector).evaluate((el) => el.scrollWidth - el.clientWidth);
      assert.ok(width < 2, tag + ' too wide by ' + width);
      await p.screenshot({ path: 'BuildLocal/' + label + 'Works' + tag + '.jpg', quality: 91 });
    };
    const read = () => p.evaluate(() => JSON.parse(localStorage.getItem('kaitrain2.Japan.v1')));
    const test = async () => {
      await tap('[data-take=finish]');
      await act('runTest');
      await p.waitForFunction(() => Number(document.getElementById('kph')?.textContent) > 5);
      await p.locator('[data-action=warp]').filter({ hasText: '32×' }).waitFor();
      await act('warp');
      await p.locator('#test-score').waitFor();
    };
    await p.goto(url);
    await jp('speed:0');
    const initial = await read();
    await jp('fleet');
    await jp('trainworks');
    await capture('Menu', '#jp-chooser');
    assert.equal(await p.locator('.factory-item').count(), 67);
    await jp('factoryType:0');
    await jp('make:3');
    await tap('[data-take=toggle]');
    const range = p.locator('#assembly-tour input');
    for (const v of [5.1, 14.2, 8.2]) {
      await range.evaluate((el, x) => {
        el.value = x;
        el.dispatchEvent(new Event('input'));
      }, v);
      await p.waitForTimeout(165);
      assert.equal(await range.inputValue(), String(v));
    }
    await capture('Assembly', '#assembly-tour');
    assert.deepEqual(await read(), initial);
    await test();
    await capture('First', '#test-score');
    let s = await read();
    assert.equal(s.cash, initial.cash);
    assert.equal(s.clock, initial.clock);
    assert.equal(s.trials[3].count, 1);
    assert.ok(s.trials[3].best.peak >= 290 && s.trials[3].best.braking > 90);
    await tap('#test-score [data-result=next]');
    await jp('factoryType:-2');
    await jp('results:3');
    await tap('#test-score [data-result=close]');
    await jp('close');
    await jp('map');
    await jp('expand');
    await jp('start:Tokyo');
    await jp('line:1');
    await jp('choose');
    await jp('model:9');
    await jp('prototype');
    await test();
    await capture('Compare', '#test-score');
    assert.equal(await p.locator('#test-score polyline').count(), 2);
    assert.equal(await p.locator('#test-score select').inputValue(), '3');
    await p.setViewportSize({ width: 844, height: 390 });
    await capture('Rotate', '#test-score');
    await tap('#test-score [data-result=next]');
    assert.equal((await read()).lines.length, 1);
    await jp('order');
    s = await read();
    assert.equal(s.lines[1].fleet[0].model, 9);
    assert.ok(s.trials[9].last.elapsed > s.trials[3].best.elapsed);
    await p.reload();
    await jp('fleet');
    await jp('trainworks');
    await jp('factoryType:-2');
    assert.equal(await p.locator('.factory-item').count(), 2);
    await jp('make:3');
    await tap('[data-take=finish]');
    await act('action');
    await tap('[data-action=view][data-value="2"]');
    await act('places');
    await tap('#coach-plan [data-car="1"]');
    await tap('#coach-plan [data-seat="37"]');
    await act('japan');
    await jp('fleet');
    await jp('trainworks');
    await jp('make:20');
    await tap('[data-take=back]');
    assert.deepEqual(await read(), s);
    assert.deepEqual(errors, []);
    console.log(
      label,
      'Factory scrub, two completed runs, compare, order, saved results, seat and cancellation passed',
    );
  } finally {
    await context.close();
  }
}
