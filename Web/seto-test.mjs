import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';

// Start with the ordinary company. The crossing is paid for entirely by
// scheduled services, including the first train and the new Sanyo service.
export async function setoTest(browser, url, label) {
  const context = await browser.newContext({
    isMobile: true,
    hasTouch: true,
    acceptDownloads: true,
    viewport: { width: 390, height: 844 },
    deviceScaleFactor: 2,
  });
  try {
    const p = await context.newPage(),
      errors = [];
    p.setDefaultTimeout(40000);
    p.on('pageerror', (e) => errors.push(e.message));
    p.on('console', (m) => {
      if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
        errors.push(m.text().slice(0, 200));
    });
    const tap = (s) => p.locator(s).first().tap();
    const jp = (cmd) => tap('[data-j="' + cmd + '"]');
    const saved = () => p.evaluate(() => JSON.parse(localStorage.getItem('DreamRail.Japan.v1')));
    const fits = async (selector) => {
      const d = await p.locator(selector).evaluate((el) => el.scrollWidth - el.clientWidth);
      assert.ok(d <= 1, selector + ' overflowed by ' + d);
    };
    await p.goto(url);
    await jp('speed:0');
    const initial = await saved();
    await jp('scenic:fuji:0:0');
    await tap('[data-place=seto]');
    await fits('#jp-vista');
    await tap('[data-way="1"]');
    assert.match(await p.locator('[data-trip=line]').textContent(), /Kobe/);
    await tap('[data-way="0"]');
    await tap('[data-trip=line]');
    await jp('saveUp');
    await fits('#jp-funding');
    await tap('[data-fund=close]');
    assert.deepEqual(await saved(), initial);
    for (const id of [48, 41]) {
      const before = await saved();
      if (id === 41) {
        await jp('scenic:seto');
        await tap('[data-trip=line]');
      }
      await jp('saveUp');
      assert.deepEqual(await saved(), before);
      await tap('[data-fund=advance]');
      const earned = await saved();
      assert.equal(earned.rate, 0);
      assert.equal(earned.lines.length, before.lines.length);
      assert.ok(earned.cash > before.cash && earned.riders > before.riders && earned.clock > before.clock);
      await jp('order');
      const built = await saved();
      assert.equal(built.lines.at(-1).id, id);
      assert.equal(built.lines.length, before.lines.length + 1);
      assert.ok(built.cash >= 0 && built.cash < earned.cash);
    }
    const created = await saved();
    const sleeper = created.lines[2].fleet[0];
    assert.equal(sleeper.model, 12);
    await jp('scenic:seto:41:0');
    await tap('[data-trip=travel]');
    await p.waitForSelector('.film [aria-label=Play]');
    const trip = await saved();
    assert.equal(trip.resume.landmark, 'seto');
    assert.equal(trip.resume.sky, 1);
    assert.ok(Math.abs(trip.lines[2].fleet[0].precise * 72 - 39.43) < 0.001);
    await p.reload();
    await jp('resume');
    await p.waitForSelector('.film [aria-label=Play]');
    await p.waitForTimeout(340);
    assert.deepEqual(await saved(), trip);
    const [download] = await Promise.all([p.waitForEvent('download'), tap('[data-shot=capture]')]);
    assert.match(download.suggestedFilename(), /^DreamRail-285-\d+\.jpg$/);
    assert.ok((await readFile(await download.path())).length > 14000);
    const printed = await saved();
    assert.equal(printed.rail, trip.rail + 1);
    assert.equal(printed.album[0].id, 'seto');
    await tap('[data-shot=exit]');
    await tap('[data-action=view][data-value="1"]');
    await p.waitForTimeout(340);
    await tap('[data-action=view][data-value="2"]');
    await p.waitForTimeout(300);
    await tap('[data-action=japan]');
    await p.reload();
    await jp('goals');
    const actual = p.locator('.jp-album .jp-stamped img');
    assert.equal(await actual.getAttribute('src'), printed.album[0].thumb);
    assert.deepEqual(errors, []);
    console.log(
      label,
      'fresh company, route choice, savings, Sunrise, resumed crossing and bridge postcard passed',
    );
  } finally {
    await context.close();
  }
}
