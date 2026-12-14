import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';

export async function postcardTest(browser, url, name) {
  const context = await browser.newContext({
    isMobile: true,
    hasTouch: true,
    acceptDownloads: true,
    viewport: { width: 390, height: 844 },
    deviceScaleFactor: 2,
  });
  try {
    const page = await context.newPage(),
      errors = [];
    page.setDefaultTimeout(30000);
    page.on('pageerror', (e) => errors.push(e.message));
    page.on('console', (m) => {
      if (m.type() === 'error' || /GL_INVALID|WebGL: INVALID_|GL_OUT_OF_MEMORY/.test(m.text()))
        errors.push(m.text().slice(0, 128));
    });
    const tap = (s) => page.locator(s).first().tap();
    const jp = (cmd) => tap('[data-j="' + cmd + '"]');
    const saved = () => page.evaluate((k) => JSON.parse(localStorage.getItem(k)), 'DreamRail.Japan.v1');
    const take = async () => {
      const [picture] = await Promise.all([page.waitForEvent('download'), tap('[data-shot="capture"]')]);
      assert.match(picture.suggestedFilename(), /^DreamRail-N700S-\d+\.jpg$/);
      const bytes = await readFile(await picture.path());
      assert.ok(bytes.byteLength > 16000);
      return bytes;
    };
    await page.goto(url);
    await jp('speed:0');
    const before = await saved();
    await jp('scenic:fuji:0:0');
    await tap('[data-trip=travel]');
    await page.waitForSelector('.film [aria-label=Play]');
    const paused = await saved();
    assert.equal(paused.resume.landmark, 'fuji');
    assert.equal(paused.resume.auto, true);
    const start = paused.lines[0].fleet[0];
    assert.ok(Math.abs(start.precise * 515 - 127.336) < 0.001);
    assert.equal(start.load, before.lines[0].fleet[0].load);
    await page.reload();
    await jp('resume');
    await page.waitForSelector('.film [aria-label=Play]');
    await page.waitForTimeout(250);
    assert.deepEqual(await saved(), paused);
    await take();
    const first = await saved();
    assert.equal(first.rail, paused.rail + 1);
    assert.equal(first.album[0].id, 'fuji');
    assert.match(first.album[0].thumb, /^data:image\/jpeg;base64,/);
    await take();
    assert.equal((await saved()).rail, first.rail);
    await tap('[data-shot=time]');
    await page.waitForTimeout(270);
    await tap('[data-shot=exit]');
    await tap('[data-action=japan]');
    const returned = await saved();
    assert.ok(returned.lines[0].fleet[0].precise > start.precise);
    await page.reload();
    await jp('goals');
    const print = page.locator('.jp-album .jp-stamped img').first();
    await print.scrollIntoViewIfNeeded();
    await print.evaluate((el) => el.decode());
    assert.equal(await print.getAttribute('src'), returned.album[0].thumb);
    await jp('scenic:tokyo');
    await tap('[data-trip=travel]');
    await page.waitForSelector('.film [aria-label=Play]');
    const night = await saved();
    assert.equal(night.resume.sky, 2);
    assert.ok(night.cash > first.cash && night.riders > first.riders);
    assert.ok(night.lines[0].fleet[0].reverse);
    await take();
    assert.equal((await saved()).album.length, 2);
    assert.deepEqual(errors, []);
    console.log(
      name,
      'frozen arrival, restored camera, photo export, album, first stamp, paid return trip passed',
    );
  } finally {
    await context.close();
  }
}
