// A fresh private origin, then shut down the server. Tests the same cached
// game and browser save after losing a connection, including WebGL assets.
import { once } from 'node:events';
import assert from 'node:assert/strict';
import { monitorBank } from './sound-test.mjs';
import { spawn } from 'node:child_process';
import { chromium, webkit } from 'playwright-core';
import { launch } from './launch.mjs';
import { offlineRide } from './offline-rides.mjs';
import { verifyUpdates } from './update-test.mjs';
for (const engine of [chromium, webkit]) {
  if (process.env.BROWSER && process.env.BROWSER !== engine.name()) continue;
  const server = spawn('python3', ['Scripts/web_server.py', 'serve', '0'], {
    stdio: ['ignore', 'pipe', 'inherit'],
  });
  const browser = await launch(engine);
  try {
    await verifyUpdates(browser);
    const url = (server.stdout.read() || (await once(server.stdout, 'data'))[0])
      .toString()
      .match(/http:\/\/127.0.0.1:\d+\//)[0];
    const p = await browser.newPage({
      viewport: { width: 820, height: 1180 },
      isMobile: true,
      hasTouch: true,
    });
    const errors = [];
    p.on('pageerror', (e) => {
      errors.push(e.message);
      console.error(e.message);
    });
    p.on('console', (m) => {
      if (m.type() === 'error') console.log(m.text().slice(0, 180));
    });
    p.setDefaultTimeout(25000);
    const tap = (id) =>
      p
        .locator('[data-j="' + id + '"]')
        .first()
        .tap();
    await monitorBank(p);
    await p.goto(url + '?mode=tycoon');
    await tap('speed:0');
    await tap('line:3');
    await tap('order');
    await tap('saves');
    await tap('offline');
    await p.waitForFunction(() => navigator.serviceWorker.controller?.state === 'activated');
    const stored = await p.evaluate(async () => {
      const cache = await caches.open((await caches.keys()).find((k) => k.startsWith('kaitrain2:')));
      return (await cache.keys()).map((r) => r.url);
    });
    assert.ok(stored.some((v) => v.endsWith('core.wasm')));
    for (const file of ['JapanRelief.bin', 'Highlands.bin', 'Peaks.bin', 'Seto.bin'])
      assert.ok(stored.some((v) => v.endsWith('Art/' + file)));
    for (const file of ['route-profile.js', 'route-stations.js', 'wayside.js', 'route-sleepers.js'])
      assert.ok(stored.some((v) => v.endsWith('/' + file)), file);
    for (const file of ['route-chubu.js', 'approach-west.js', 'wayside-kit.js', 'elevation.js'])
      assert.ok(!stored.some((v) => v.endsWith('/' + file)), file);
    assert.ok(stored.some((v) => v.endsWith('Art/Travellers.bin')));
    for (const file of ['Daylight.bin', 'Clothes.bin', 'Faces.bin', 'inflate.js'])
      assert.ok(stored.some((v) => v.endsWith('/' + file)));
    assert.ok(stored.some((v) => v.endsWith('production.js')));
    assert.ok(!stored.some((v) => v.endsWith('.mp4')));
    assert.ok(stored.some((v) => v.endsWith('Art/Spots/seto.jpg')));
    assert.ok(stored.some((v) => v.endsWith('Art/Spots/winter.jpg')));
    assert.ok(stored.some((v) => v.endsWith('Art/Spots/shonan-yokohama.jpg')));
    assert.ok(stored.some((v) => v.endsWith('Art/Spots/beppu.webp')));
    assert.ok(!stored.some((v) => v.endsWith('Art/Spots/beppu.jpg')));
    assert.ok(stored.some((v) => v.endsWith('Art/Kanto.png')));
    assert.ok(stored.some((v) => v.endsWith('alignments.js')));
    assert.ok(stored.some((v) => v.endsWith('Art/snow_01_diff_1k.jpg')));
    assert.equal(stored.filter((v) => v.includes('/Art/Sound/')).length, 8);
    assert.ok(stored.filter((v) => v.includes('/Art/Fleet/')).length === 65);
    console.log(engine.name(), stored.length, 'assets ready');
    server.kill();
    await once(server, 'exit');
    if (engine === chromium) await p.context().setOffline(true);
    await p.reload();
    await tap('speed:0');
    assert.match(await p.locator('#jp-scroll').innerText(), /Tokyo – Chiba/);
    await tap('fleet');
    await tap('service:0:0');
    await tap('ride:0:0');
    await p.locator('#speed').waitFor();
    await p.waitForFunction(() => +document.getElementById('kph').textContent > 0);
    await p.waitForFunction(() => window.decodedSound >= 5);
    await p.locator('#nav [data-action="japan"]').tap();
    await tap('bank');
    await tap('mode:2');
    await tap('goals');
    for (let i = 0; i < 2; i++) {
      await tap('scenic:seto');
      await p.locator('[data-trip=line]').tap();
      await tap('order');
    }
    await tap('scenic:seto:41:0');
    await p.locator('[data-trip=travel]').tap();
    await p.locator('.film [aria-label=Play]').waitFor();
    const resumed = await p.evaluate(() => JSON.parse(localStorage['kaitrain2.Japan.v1']).resume);
    assert.equal(resumed.landmark, 'seto');
    await offlineRide(p, url);
    assert.equal(
      await p.evaluate(() => JSON.parse(localStorage['kaitrain2.Japan.v1']).resume.landmark),
      'seto',
    );
    assert.deepEqual(errors, []);
    console.log(
      engine.name(),
      'offline ride, train purchase, assembly, autosave, Tycoon map and Inland Sea passed with the server shut down',
    );
  } finally {
    await browser.close();
    if (!server.killed) server.kill();
  }
}
