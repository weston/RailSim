import assert from 'node:assert/strict';

// Check the live buttons, requestAnimationFrame clock and persistent save.
export async function paceTest(page) {
  const result = await page.evaluate(async () => {
    const click = (name) => document.querySelector('[data-j="' + name + '"]').click();
    const read = () => JSON.parse(localStorage.getItem('kaitrain2.Japan.v1'));
    const at = () => read().clock + (read().phase ?? 0);
    click('speed:0');
    const start = at(),
      time = performance.now();
    click('speed:1');
    await new Promise((resolve) => setTimeout(resolve, 1320));
    click('speed:0');
    const stopped = at(),
      elapsed = performance.now() - time;
    await new Promise((resolve) => setTimeout(resolve, 120));
    const held = at();
    click('day');
    return [((stopped - start) * 1000) / elapsed, held - stopped, at() - held, read().riders];
  });
  assert.ok(result[0] > 0.08 && result[0] < 0.37, JSON.stringify(result));
  assert.ok(result[1] === 0 && Math.abs(result[2] - 120) < 1e-7 && result[3] > 0);
  console.log('Company ticks per second, paused drift, +1 day ticks and riders', result);
}

// Measure the same matrices that drive the renderer, across a floating
// origin, grade changes and 60/90/120 Hz render cadence.
export async function comfortTest(page) {
  const rows = await page.evaluate(async () => {
    const core = await (await import('./core.mjs')).default();
    const { routes } = await import('./routes.js');
    const { profile } = await import('./survey.js');
    const r = routes[0];
    const survey = profile(r, false);
    const result = [];
    for (const [name, view, km, speed, scale] of [
      ['seat', 2, 0.053, 282, 1],
      ['cab', 1, 0.053, 271, 1],
      ['aisle', 0, 126.4, 277, 1],
      ['mountain window', 2, 134.969, 281, 8],
      ['cab at speed', 1, 320.69, 278, 32],
    ]) {
      if (
        !core.beginRun(3, 285, 212, false) ||
        !core.useRoute({
          km: r.km,
          seed: 1,
          tracks: 1,
          profile: survey,
          start: 3,
          end: 4,
          progress: km / r.km,
          resumeSpeed: speed,
          platform: false,
        })
      )
        throw Error('Cab unavailable');
      core.assemble(0);
      core.command('view', view);
      core.command('warp', scale);
      let prev,
        ref,
        excursion = 0,
        spike = 0,
        direction = 0,
        bank = 0;
      for (let i = 0; i < 300; i++) {
        const dt = [0.0165, 0.0169, 0.0082, 0.00842, 0.01113, 0.01093, 0.01123][i % 7];
        const cam = core.step(dt, 0, 0, false, false, 0, 0).slice();
        const s = core.status(),
          p = core.pose(0);
        const axis = (v) => [3, 7, 11].map((a) => p[a] * v[0] + p[a + 1] * v[1] + p[a + 2] * v[2]);
        const eye = axis([cam[0] - p[15], cam[1] - p[16], cam[2] - p[17]]);
        const aim = axis([cam[3] - cam[0], cam[4] - cam[1], cam[5] - cam[2]]);
        const up = axis(cam.length > 7 ? cam.slice(7, 10) : [0, 0, 1]);
        const delta = (a, b) => Math.hypot(...a.map((x, k) => x - b[k]));
        ref ??= { eye, aim };
        excursion = Math.max(excursion, delta(eye, ref.eye));
        direction = Math.max(direction, delta(aim, ref.aim));
        bank = Math.max(bank, delta(up, [0, 0, 1]));
        const world = cam[0] + Math.floor(s.position / 160) * 160;
        if (km < 0.1 && prev) {
          const expected = (((s.speed + prev.speed) * 0.5) / 3.6) * dt;
          spike = Math.max(spike, Math.abs(world - prev.world - expected));
        }
        prev = { world, speed: s.speed };
      }
      result.push({ name, mmMoved: excursion * 1000, aim: direction, roll: bank, mmJolt: spike * 1000 });
      core.endRun();
    }
    return result;
  });
  console.log('Camera movement relative to car and straight-track timing error', rows);
  for (const r of rows) {
    assert.ok(r.mmMoved < 0.001, r.name + ' eye moved ' + r.mmMoved + ' mm');
    assert.ok(r.aim < 0.000004 && r.roll < 0.000004, r.name + ' mounting rotated');
    assert.ok(r.mmJolt < 0.51, r.name + ' uneven pacing of ' + r.mmJolt + ' mm');
  }
}
