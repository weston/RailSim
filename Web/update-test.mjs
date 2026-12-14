// Exercise an actual update in an isolated browser origin. Count requests
// at the server so a fetch from an installing worker cannot escape the test.
import { strict as assert } from 'node:assert';
import { createServer } from 'node:http';
import { once } from 'node:events';
import { readFile } from 'node:fs/promises';
import { createHash } from 'node:crypto';

export async function verifyUpdates(browser) {
  const template = await readFile('Web/service-worker.in', 'utf8');
  const data = {
    'sky.bin': await readFile('BuildLocal/Web/Art/Daylight.bin'),
    'ticket.txt': 'Tokyo',
    'coast.txt': 'shoreline',
  };
  const requests = [];
  let version = 1,
    missing = false;
  const server = createServer((req, res) => {
    const name = req.url.slice(1).split('?')[0];
    res.setHeader('Cache-Control', 'no-store');
    if (!name) {
      res.setHeader('Content-Type', 'text/html');
      return res.end('<title>Update test</title>');
    }
    if (name === 'worker.js') {
      res.setHeader('Content-Type', 'text/javascript');
      const hashes = Object.fromEntries(
        Object.entries(data).map(([key, bytes]) => [
          key,
          createHash('sha256').update(bytes).digest('base64'),
        ]),
      );
      return res.end(
        template
          .replace('BUILD_HASH', JSON.stringify('v' + version))
          .replace('BUILD_ASSETS', JSON.stringify(hashes)),
      );
    }
    if (!Object.hasOwn(data, name)) return res.writeHead(404).end();
    requests.push(name);
    if (missing && name === 'ticket.txt') return res.writeHead(503).end();
    res.end(data[name]);
  });
  server.listen(0, '127.0.0.1');
  await once(server, 'listening');
  const url = 'http://127.0.0.1:' + server.address().port + '/';
  const page = await browser.newPage();
  page.setDefaultTimeout(15000);
  const ticket = () => page.evaluate(() => fetch('ticket.txt').then((r) => r.text()));
  async function install(release, success) {
    version = release;
    requests.length = 0;
    await page.evaluate(async () => {
      const reg = await navigator.serviceWorker.ready;
      window.installState = '';
      reg.addEventListener(
        'updatefound',
        () => {
          const worker = reg.installing;
          const read = () => {
            window.installState = worker.state;
          };
          worker.addEventListener('statechange', read);
          read();
        },
        { once: true },
      );
      await reg.update();
    });
    await page.waitForFunction(() => ['redundant', 'installed'].includes(window.installState));
    assert.equal(await page.evaluate(() => window.installState), success ? 'installed' : 'redundant');
  }
  async function activate() {
    await page.evaluate(async () => {
      const reg = await navigator.serviceWorker.ready;
      window.updated = false;
      navigator.serviceWorker.addEventListener(
        'controllerchange',
        () => {
          window.updated = true;
        },
        { once: true },
      );
      reg.waiting.postMessage('activate');
    });
    await page.waitForFunction(
      () => window.updated && navigator.serviceWorker.controller?.state === 'activated',
    );
  }
  try {
    await page.goto(url);
    await page.evaluate(() =>
      navigator.serviceWorker.register('./worker.js', { updateViaCache: 'none' }).then(() => true),
    );
    await page.waitForFunction(() => navigator.serviceWorker.controller?.state === 'activated');
    assert.equal(await ticket(), 'Tokyo');
    assert.deepEqual(requests.sort(), Object.keys(data).sort());
    // A damaged entry must be downloaded again even if its URL is unchanged.
    await page.evaluate(async () => {
      const cache = await caches.open((await caches.keys())[0]);
      await cache.put('coast.txt', new Response('broken'));
    });
    data['ticket.txt'] = 'Yokohama';
    data['new.txt'] = 'train';
    await install(2, true);
    assert.deepEqual(requests.sort(), ['coast.txt', 'new.txt', 'ticket.txt']);
    assert.equal(await ticket(), 'Tokyo');
    await activate();
    assert.equal(await ticket(), 'Yokohama');
    assert.equal(await page.evaluate(() => fetch('coast.txt').then((r) => r.text())), 'shoreline');
    // A partial deployment must never replace a complete playable copy.
    data['ticket.txt'] = 'Chiba';
    missing = true;
    await install(3, false);
    assert.deepEqual(requests, ['ticket.txt']);
    assert.equal(await ticket(), 'Yokohama');
    missing = false;
    await install(3, true);
    assert.deepEqual(requests, ['ticket.txt']);
    await activate();
    assert.equal(await ticket(), 'Chiba');
    assert.deepEqual(await page.evaluate(() => caches.keys()), ['DreamRail:' + url + ':v3']);
    console.log('Offline updates reused the sky, repaired stale data and recovered from a failed deployment');
  } finally {
    await page.close();
    server.close();
    server.closeAllConnections();
  }
}
