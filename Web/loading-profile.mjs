// Measure what a new player waits for on a cold connection. Use Chrome
// DevTools for network shaping. The viewport emulates a phone, the CPU does not.
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';

async function measure(browser, url) {
  const page = await browser.newPage({
    viewport: { width: 390, height: 844 },
    isMobile: true,
    hasTouch: true,
    deviceScaleFactor: 2,
  });
  page.setDefaultTimeout(90000);
  const errors = [];
  page.on('pageerror', (e) => errors.push(e.message));
  try {
    const net = await page.context().newCDPSession(page);
    await net.send('Network.enable');
    await net.send('Network.setCacheDisabled', { cacheDisabled: true });
    await net.send('Network.emulateNetworkConditions', {
      offline: false,
      latency: 65,
      downloadThroughput: 1250000,
      uploadThroughput: 625000,
    });
    await page.addInitScript(() => {
      const times = (window.loadingProfile = {});
      const watch = new MutationObserver(() => {
        if (!document.querySelector('#loading[hidden]')) return;
        if (document.querySelector('#rides:not([hidden]) [data-ride=drive]'))
          times.controls ??= performance.now();
        if (document.querySelector('#rr-bottom .rr-go')) {
          times.cab ??= performance.now();
          watch.disconnect();
        }
      });
      watch.observe(document, { attributes: true, subtree: true, childList: true });
      const draw = CanvasRenderingContext2D.prototype.drawImage;
      CanvasRenderingContext2D.prototype.drawImage = function (image, ...args) {
        const result = draw.apply(this, arguments);
        if (this.canvas.id === 'rr-map' && image.src?.endsWith('/Art/Kanto.png')) {
          times.localMap ??= performance.now();
          CanvasRenderingContext2D.prototype.drawImage = draw;
        }
        return result;
      };
      document.addEventListener(
        'click',
        (e) => {
          if (e.target.closest('[data-ride=drive]')) times.depart = performance.now();
        },
        true,
      );
    });
    await page.goto(url, { waitUntil: 'commit' });
    await page.waitForFunction(() => window.loadingProfile.controls && window.loadingProfile.localMap);
    await page.locator('#rr-main img').evaluate(async (img) => {
      await img.decode();
      window.loadingProfile.ticket = performance.now();
    });
    await page.locator('[data-ride=drive]').tap();
    await page.waitForFunction(() => window.loadingProfile.cab);
    await page.waitForTimeout(250);
    const report = await page.evaluate(() => {
      const t = window.loadingProfile;
      const files = performance.getEntriesByType('resource').map((r) => ({
        name: new URL(r.name).pathname,
        bytes: r.decodedBodySize,
        transfer: r.transferSize,
        start: r.startTime,
        end: r.responseEnd,
      }));
      const total = (list) => list.reduce((b, item) => b + item.bytes, 0);
      const map = files.filter((f) => f.start < t.depart);
      return {
        controlsMs: Math.round(t.controls),
        mapAndTicketMs: Math.round(t.ticket),
        tapToCabMs: Math.round(t.cab - t.depart),
        startToCabMs: Math.round(t.cab),
        mapRequests: map.length,
        mapBytes: total(map),
        totalBytes: total(files),
        files,
      };
    });
    assert.deepEqual(errors, []);
    assert.ok(report.controlsMs && report.startToCabMs && report.tapToCabMs);
    return report;
  } finally {
    await page.close();
  }
}
const server = process.env.SITE
  ? null
  : spawn('python3', ['Scripts/web_server.py', 'serve', '0'], { stdio: ['ignore', 'pipe', 'inherit'] });
const reports = [];
try {
  const url =
    process.env.SITE ||
    (await once(server.stdout, 'data'))[0].toString().match(/http:\/\/127\.0\.0\.1:\d+\//)[0];
  const browser = await launch(chromium);
  try {
    for (let i = 0; i < Number(process.env.REPEATS || 1); i++) {
      const item = await measure(browser, url);
      const { files, ...totals } = item;
      console.log('10 Mbps, 65 ms latency', totals);
      reports.push(item);
    }
    await writeFile('BuildLocal/loading.json', JSON.stringify(reports, null, 2));
  } finally {
    await browser.close();
  }
} finally {
  server?.kill();
}
