import assert from 'node:assert/strict';

export async function industryTest(browser, url, label) {
  const context = await browser.newContext({
    isMobile: true,
    hasTouch: true,
    viewport: { width: 390, height: 844 },
    deviceScaleFactor: 2,
  });
  const p = await context.newPage(),
    errors = [];
  p.setDefaultTimeout(25000);
  p.on('pageerror', (e) => errors.push(e.message));
  p.on('console', (m) => {
    if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
      errors.push(m.text().slice(0, 160));
  });
  const tap = (s) => p.locator(s).first().tap();
  const jp = (id) => tap('[data-j="' + id + '"]');
  const modal = (id) => tap('#jp-works [data-works="' + id + '"]');
  const saved = () => p.evaluate(() => JSON.parse(localStorage.getItem('DreamRail.Japan.v1')));
  async function fit(panel = '#jp-scroll') {
    const result = await p.locator(panel).evaluate((el) => {
      const bad = [];
      if (el.scrollWidth > el.clientWidth + 1) bad.push('panel overflow ' + el.scrollWidth);
      for (const b of el.querySelectorAll('button[data-works],select[data-works],.jp-mill-shot button')) {
        const rect = b.getBoundingClientRect();
        if (rect.left < 0 || rect.right > innerWidth + 1 || rect.height < 44) bad.push(b.textContent);
      }
      return bad;
    });
    assert.deepEqual(result, []);
  }
  try {
    await p.goto(url);
    await jp('speed:0');
    await jp('bank');
    await jp('works');
    await jp('freightLine:3');
    await jp('order');
    const opening = await saved();
    assert.equal(opening.lines[1].fleet[0].model, 44);
    await jp('works:Tokyo');
    const choose = p.locator('[data-works=station]');
    await choose.selectOption('Chiba');
    await jp('compareMill');
    await modal('parts');
    await modal('close');
    assert.deepEqual(await saved(), opening);
    await choose.selectOption('Tokyo');
    await jp('compareMill');
    for (const [width, height] of [
      [320, 568],
      [812, 375],
      [820, 1180],
      [390, 844],
    ]) {
      await p.setViewportSize({ width, height });
      await fit('#jp-works');
    }
    await modal('parts');
    await modal('commit');
    const built = await saved();
    assert.equal(built.cash, opening.cash - 42000);
    assert.equal(built.rail, opening.rail - 2);
    assert.equal(built.works.Tokyo.plan, 'parts');
    await fit();
    await jp('yard');
    await modal('close');
    assert.deepEqual(await saved(), built);
    await jp('yard');
    await modal('travel');
    await p.waitForSelector('#loading', { state: 'hidden' });
    await p.locator('#speed').waitFor();
    await p.waitForTimeout(390);
    assert.match(await p.locator('#travel').innerText(), /Chiba/);
    const visit = await saved();
    assert.ok(visit.resume.yard && visit.works.Tokyo.raw >= 240);
    assert.equal(visit.resume.home, 3);
    assert.equal(visit.resume.view, 6);
    assert.equal(visit.resume.auto, false);
    await p.reload();
    await jp('resume');
    await p.waitForSelector('#loading', { state: 'hidden' });
    await p.locator('#speed').waitFor();
    await tap('[data-action=sky]');
    await tap('[data-action=sky]');
    await p.waitForTimeout(250);
    await tap('[data-action=japan]');
    await jp('bank');
    await jp('works');
    assert.equal(await choose.inputValue(), 'Tokyo');
    const runUntil = async (ready) => {
      for (let i = 0; i < 24; i++) {
        if (ready(await saved())) return;
        await jp('day');
      }
      assert.fail('Expected production was not achieved after 24 company days');
    };
    await runUntil((s) => s.works.Tokyo.sold > 0 && s.cash >= 66000 && s.rail >= 3);
    await jp('speed:0');
    await jp('compareMill');
    await modal('rail');
    await modal('commit');
    const upgraded = await saved(),
      w = upgraded.works.Tokyo;
    assert.ok(w.earned > 0 && w.sold > 0 && w.spent > 0);
    assert.equal(w.level, 2);
    assert.equal(w.plan, 'rail');
    await runUntil((s) => s.works.Tokyo.rails > 0);
    await jp('speed:0');
    await tap('#jp-scroll [data-works=parts]');
    const finish = await saved();
    assert.equal(finish.works.Tokyo.plan, 'parts');
    assert.ok(finish.works.Tokyo.rails > 0);
    await p.reload();
    await jp('bank');
    await jp('works');
    assert.deepEqual((await saved()).works, finish.works);
    assert.equal(await p.locator('#jp-scroll [data-works=parts]').getAttribute('aria-pressed'), 'true');
    assert.deepEqual(errors, []);
    console.log(
      label,
      'steelworks purchase, cancel, working yard, saved flight, deliveries, upgraded furnace and rail passed',
    );
  } finally {
    await context.close();
  }
}
