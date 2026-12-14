import assert from 'node:assert/strict';
import { monitorBank } from './sound-test.mjs';
import { pathToFileURL } from 'node:url';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';
import { offlineRide } from './offline-rides.mjs';

for (const engine of [chromium, webkit]) {
  const browser = await launch(engine);
  try {
    // Offline emulation in WebKit also blocks file: navigation, even to a text file.
    // Deny all network routes explicitly in both browser engines.
    const page = await browser.newPage({
      offline: engine === chromium,
      viewport: { width: 1180, height: 780 },
    });
    await page.route(/^https?:/, (route) => route.abort());
    // Verify the embedded decoder without native stream support as well.
    if (engine === webkit)
      await page.addInitScript(() =>
        Object.defineProperty(window, 'DecompressionStream', { value: undefined }),
      );
    await monitorBank(page);
    const errors = [];
    page.on('pageerror', (error) => {
      console.error(error);
      errors.push(error);
    });
    page.on('request', (r) => {
      if (/^https?:/.test(r.url())) errors.push(r.url());
    });
    await page.goto(pathToFileURL('BuildLocal/DreamRail.html').href + '?mode=tycoon');
    await page.locator('[data-j="guide"]').click({ timeout: 20000 });
    assert.match(await page.innerText('#jp-scroll'), /Kansai loop/);
    await page.waitForFunction(() => [...document.images].every((img) => img.complete));
    const tap = (id) =>
      page
        .locator('[data-j="' + id + '"]')
        .first()
        .click();
    await tap('speed:0');
    await tap('map');
    await tap('expand');
    await tap('build:');
    await tap('dest:Narita');
    assert.match(await page.innerText('#jp-scroll'), /60 km/);
    await tap('map');
    await tap('line:0');
    await tap('ride:0:0');
    await page.waitForSelector('#speed');
    assert.match(await page.innerText('#travel'), /Osaka|Tokyo/);
    await page.locator('#nav [data-action="japan"]').click();
    await tap('map');
    await tap('scenic:fuji:0:0');
    await page.locator('#jp-vista figure img').evaluate((img) => img.decode());
    await page.locator('[data-trip="travel"]').click();
    await page.waitForSelector('.film [aria-label="Play"]');
    assert.match(await page.textContent('#travel'), /387\.7|127\.3/);
    await page.locator('[data-shot="exit"]').click();
    await page.locator('#nav [data-action="japan"]').click();
    await tap('fleet');
    await page.locator('[data-j="test"]').click({ timeout: 20000 });
    await page.locator('[data-action="gallery"]').click();
    await page.locator('[data-action="group"][data-value="1"]').click();
    await page.waitForFunction(() =>
      [...document.querySelectorAll('.card img')].every((img) => img.naturalWidth),
    );
    await page.locator('[data-action="select"][data-value="20"]').click();
    await page.locator('[data-action="finish"]').click();
    await page.locator('[data-action="action"]').click();
    await page.locator('[data-action="view"][data-value="1"]').click();
    await page.locator('[data-action="auto"]').click();
    await page.waitForFunction(() => Number(document.getElementById('kph').textContent) > 2);
    await page.waitForFunction(() => window.decodedSound === 8);
    await offlineRide(page, pathToFileURL('BuildLocal/DreamRail.html').href);
    assert.deepEqual(errors, []);
    console.log(
      engine.name(),
      'offline ride, purchase, assembly, autosave, route survey, Fuji lookout and D51 passed without network requests',
    );
  } finally {
    await browser.close();
  }
}
