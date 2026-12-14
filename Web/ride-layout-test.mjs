// Check what the canvas actually paints, including clipped small viewports.
import assert from 'node:assert/strict';
import { routes } from './routes.js';
import { checkInsets } from './inset-test.mjs';

async function chooseRoutes(p, home, sizes) {
  const state = () => p.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']));
  const ticket = () => p.locator('.rr-city b').allTextContents();
  const current = () => p.locator('#rr-main [aria-pressed=true]').getAttribute('data-ride');
  assert.deepEqual(await p.locator('#rr-tools button').allTextContents(), ['Build', 'Train shop']);
  assert.equal(await p.locator('#rr-panel [data-ride="tracks"], #rr-panel [data-ride="trains"]').count(), 0);
  assert.equal(await p.locator('[data-ride="mine"] .rr-change').textContent(), 'Change train');
  await home('mine');
  assert.deepEqual(
    await p.locator('#rr-modal .rr-model').evaluateAll((els) => els.map((el) => el.dataset.ride)),
    ['train:E233', 'train:C11'],
  );
  await home('train:E233');
  assert.equal((await state()).train, 'E233');
  await home('settings');
  await home('unlimited');
  await home('close');
  await home('tracks');
  await home('preview:50');
  await home('build:50');
  assert.deepEqual(await ticket(), ['Kushiro', 'Shibecha']);
  await home('nextRoute');
  assert.deepEqual(await ticket(), ['Tokyo', 'Yokohama']);
  await home('prevRoute');
  assert.equal((await state()).route, 50);
  await p.keyboard.press('ArrowLeft');
  assert.deepEqual(await ticket(), ['Chiba', 'Tokyo']);
  assert.equal((await state()).train, 'E233');
  await p.keyboard.press('ArrowRight');
  const original = await state();
  assert.equal(original.route, 50);
  await home('lines');
  assert.equal(await current(), 'route:50');
  await home('route:1');
  assert.equal(await current(), 'route:1');
  assert.deepEqual(await state(), original);
  assert.deepEqual(await p.locator('#rr-actions button').allTextContents(), ['Select route']);
  await home('home');
  assert.deepEqual(await ticket(), ['Kushiro', 'Shibecha']);
  await home('lines');
  await home('route:3');
  await p.reload();
  await p.locator('[data-ride="drive"]').waitFor();
  assert.deepEqual(await ticket(), ['Kushiro', 'Shibecha']);
  await home('lines');
  await home('route:1');
  await home('selectRoute');
  assert.deepEqual(await ticket(), ['Tokyo', 'Yokohama']);
  assert.equal((await state()).route, 1);
  for (const [width, height] of sizes) {
    await p.setViewportSize({ width, height });
    const bad = await p.evaluate(() => {
      const controls = document.querySelectorAll('#rr-tools button, #rr-panel button');
      return [...controls]
        .filter((el) => {
          const r = el.getBoundingClientRect();
          return (
            r.width < 44 ||
            r.height < 44 ||
            r.left < -1 ||
            r.right > innerWidth + 1 ||
            r.bottom > innerHeight + 1 ||
            !el.contains(document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2))
          );
        })
        .map((el) => el.dataset.ride);
    });
    assert.deepEqual(bad, [], 'Reachable targets at ' + width + '×' + height);
  }
}

export async function rideLayout(browser, url, engine) {
  const p = await browser.newPage({
    isMobile: true,
    hasTouch: true,
    reducedMotion: 'reduce',
    deviceScaleFactor: 1,
    viewport: { width: 320, height: 568 },
  });
  const errors = [];
  p.on('pageerror', (e) => errors.push(e.message));
  try {
    await p.addInitScript(() => {
      const k = 'kaitrain2.Rides.v1';
      localStorage[k] ??= JSON.stringify({
        kind: 'kaitrain2.Rides',
        version: 1,
        train: 'E233',
        trains: ['E233'],
        route: 1,
        lines: [{ id: 1, rides: 8, reverse: false }],
        cash: 800,
        stamp: Date.now(),
        passive: 0,
        sky: 0,
        full: false,
      });
      const write = CanvasRenderingContext2D.prototype.fillText;
      const fill = CanvasRenderingContext2D.prototype.fill;
      window.mapDraws = 0;
      CanvasRenderingContext2D.prototype.fill = function (path, rule) {
        if (this.canvas.id === 'rr-map' && rule === 'evenodd') {
          const { a, d, e, f } = this.getTransform();
          window.projection = [a, d, e, f];
          window.mapDraws++;
          window.land = path;
        }
        return fill.apply(this, arguments);
      };
      window.labels = [];
      CanvasRenderingContext2D.prototype.fillText = function (text, x, y, ...args) {
        if (this.canvas.id === 'rr-map') window.labels.push(text);
        return write.call(this, text, x, y, ...args);
      };
    });
    await p.goto(url);
    const home = (name) =>
      p
        .locator('[data-ride="' + name + '"]')
        .first()
        .tap();
    await home('settings');
    await home('unlimited');
    await home('close');
    assert.equal(await p.locator('#rr-cash b').innerText(), '∞');
    await home('tracks');
    await home('preview:3');
    await home('build:3');
    await home('trains');
    await home('train:C11');
    await home('buy:C11');
    assert.equal(await p.locator('.rr-opening,.rr-new,#assembly-tour:not([hidden])').count(), 0);
    await p.reload();
    await home('settings');
    assert.equal(await p.locator('[data-ride="unlimited"]').getAttribute('aria-checked'), 'true');
    await home('unlimited');
    await home('close');
    assert.equal(await p.locator('#rr-cash b').innerText(), '¥800');
    assert.match(await p.locator('#rr-main').innerText(), /C11/);
    // Use an actual touch on the unselected Tokyo–Yokohama alignment,
    // following a manual zoom off centre. The geography must not jump.
    await home('focus');
    const [x, y, projection] = await p.evaluate(async () => {
      const { alignments } = await import('./alignments.js');
      const map = document.querySelector('#rr-map');
      const rect = map.getBoundingClientRect();
      const draws = window.mapDraws;
      for (let i = 0; i < 8; ++i)
        map.dispatchEvent(
          new WheelEvent('wheel', { deltaY: -8, clientX: 110, clientY: rect.top + 97, cancelable: true }),
        );
      await new Promise(requestAnimationFrame);
      if (window.mapDraws !== draws + 1) throw new Error('Expected one draw for a burst of wheel events');
      const [a, d, e, f] = window.projection;
      const line = alignments[1],
        [lon, lat] = line[Math.floor(0.62 * line.length)];
      return [rect.left + a * lon + e, rect.top - d * lat + f, window.projection];
    });
    await p.touchscreen.tap(x, y);
    await p.waitForTimeout(120);
    assert.equal(await p.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']).route), 1);
    assert.deepEqual(await p.evaluate(() => window.projection), projection);
    await home('start');
    assert.equal(await p.locator('[data-ride^="from:"]').count(), 3);
    await home('from:Chiba');
    assert.equal(await p.locator('[data-ride^="to:"]').count(), 1);
    await home('to:Tokyo');
    const own = p.locator('#rr-modal .rr-model');
    assert.equal(await own.count(), 2);
    assert.equal(await p.locator('#rr-modal select, [data-ride="train:N700S"]').count(), 0);
    await home('train:E233');
    const selected = await p.evaluate(() => JSON.parse(localStorage['kaitrain2.Rides.v1']));
    assert.equal(selected.route, 3);
    assert.ok(selected.lines[1].reverse);
    assert.equal(selected.train, 'E233');
    assert.equal(selected.cash, 800);
    await home('start');
    await home('from:Tokyo');
    assert.equal(await p.locator('[data-ride^="to:"]').count(), 2);
    await home('to:Yokohama');
    await home('train:C11');
    assert.match(await p.locator('#rr-main').innerText(), /C11/);
    const sizes = [
      [320, 568],
      [375, 667],
      [390, 844],
      [568, 320],
      [844, 390],
      [820, 1180],
      [1180, 820],
    ];
    await chooseRoutes(p, home, sizes);
    await home('tracks');
    for (const [width, height] of sizes) {
      await p.setViewportSize({ width, height });
      const bad = await p.evaluate(async () => {
        const { routes } = await import('./routes.js');
        if (!window.previewMap) {
          const { Rides } = await import('./rides.js');
          const { rideMap } = await import('./ride-map.js');
          // Isolate all 51 previews from the live game state and its save.
          const book = new Rides([]);
          book.s.lines[0].rides = 2;
          const source = document.getElementById('rr-map'),
            canvas = source.cloneNode();
          source.replaceWith(canvas);
          window.previewBook = book;
          window.previewHits = [];
          window.previewMap = rideMap(canvas, book, (id) => window.previewHits.push(id));
          const { coast } = await import('./coast.js');
          window.reference = new Path2D();
          for (const ring of coast) {
            ring.forEach(([x, y], i) =>
              i ? window.reference.lineTo(x, -y) : window.reference.moveTo(x, -y),
            );
            window.reference.closePath();
          }
        }
        const map = window.previewMap;
        map.resize();
        const bad = [];
        const canvas = document.getElementById('rr-map');
        const g = document.createElement('canvas').getContext('2d');
        for (const r of routes) {
          window.labels.length = 0;
          map.show(r.id);
          if (!window.labels.includes(r.a) || !window.labels.includes(r.b)) bad.push([r.id, r.a, r.b]);
          // Compare the projected land mask to the entire source polygon,
          // including the edges of the map after jumping between regions.
          const [a, d, e, f] = window.projection;
          for (const u of [0.01, 0.24, 0.73, 0.99])
            for (const v of [0.01, 0.37, 0.67, 0.99]) {
              const x = (canvas.width * u - e) / a,
                y = (canvas.height * v - f) / d;
              if (
                g.isPointInPath(window.land, x, y, 'evenodd') !==
                g.isPointInPath(window.reference, x, y, 'evenodd')
              )
                bad.push([r.id, 'coastline', x, y]);
            }
        }
        return bad;
      });
      if (bad.length) console.log(engine, width, height, JSON.stringify(bad));
      if (await p.locator('#rr-panel').evaluate((el) => el.scrollWidth > el.clientWidth + 1))
        errors.push('panel overflow ' + width);
      if (bad.length) errors.push('station label or coast mismatch at ' + width);
    }
    console.log(engine, 'checked', sizes.length * routes.length, 'map layouts');
    // Both Tokaido tickets follow the same rails here. A tap anywhere on
    // the return arrow belongs to Nagoya–Kyoto, including after zooming.
    const marker = await p.evaluate(async () => {
      const canvas = document.getElementById('rr-map');
      const g = canvas.getContext('2d');
      const arc = g.arc;
      let point;
      g.arc = function (x, y, radius, ...args) {
        if (radius === 16) point = [x, y];
        return arc.call(this, x, y, radius, ...args);
      };
      window.previewBook.s.lines.push({ id: 0 }, { id: 27, reverse: true });
      window.previewMap.show(27);
      window.previewMap.zoom(1.18, point);
      await new Promise(requestAnimationFrame);
      g.arc = arc;
      const r = canvas.getBoundingClientRect();
      return [r.left + point[0], r.top + point[1]];
    });
    for (const [dx, dy] of [
      [0, 0],
      [9, 0],
      [0, 9],
      [-9, 0],
      [0, -9],
    ])
      await p.touchscreen.tap(marker[0] + dx, marker[1] + dy);
    assert.deepEqual(await p.evaluate(() => window.previewHits), [27, 27, 27, 27, 27]);
    await checkInsets(p, engine);
    assert.deepEqual(errors, []);
  } finally {
    await p.close();
  }
}
