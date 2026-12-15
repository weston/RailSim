// An independently loaded still cannot reveal a reflection that goes dark
// for six frames while the next cube is being drawn. Cross the real boundary
// at normal speed in Outside and sample the E233 windscreen on both sides.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';

async function follow({ id, reverse, capture }) {
  const { core, scene, release } = window.benchmark;
  const ticket = { id, reverse, train: 'E233', sky: 0, full: false };
  await window.loadRide({ ...ticket, progress: 0 });
  const { profile, km } = window.benchmark.run;
  const metres = km * 1000;
  release();

  // Include a plain origin shift on every ticket as a control. The cell
  // type also changes at both ends of every bridge and tunnel.
  const edges = new Set([160]);
  for (let i = 1; i < metres / 160; i++)
    if (profile[i - 1][2] !== profile[i][2]) edges.add(i * 160);
  const gl = window.benchmarkRenderer.getContext();
  const width = 164,
    height = 91,
    count = width * height;
  const before = new Uint8Array(4 * count),
    after = new Uint8Array(4 * count);
  const results = [];
  for (const cut of edges) {
    if (capture && cut !== capture) continue;
    await window.loadRide({ ...ticket, progress: (cut - 0.1) / metres });
    const shift = window.benchmark.run;
    if (!core.command('view', 3) || !core.command('journeyPower', 1) || !core.command('warp', 1))
      throw Error('Cannot start moving view');
    function draw(dt) {
      const camera = core.step(dt, 0, 0, false, false, 0, 0).slice();
      const state = core.status();
      if (state.view !== 3) throw Error('Outside unavailable');
      state.shift = shift;
      scene.sync(state);
      scene.render(camera, dt, 0, 0, !dt);
      return state.position;
    }
    function read(pixels) {
      if (scene.compact || gl.drawingBufferWidth !== 1056 || gl.drawingBufferHeight !== 594)
        throw Error('The local reflection probe needs the desktop layout');
      // Sample the glass between the pillars, below the destination board.
      gl.readPixels(481, 312, width, height, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
    }
    // Let the first full cube settle, including the initial shadow pass.
    for (let i = 0; i < 7; i++) draw(0);
    const frames = [];
    const save = () => frames.push(gl.canvas.toDataURL('image/png'));
    const start = draw(0);
    if (capture) save();
    read(before);
    const end = draw(1 / 60);
    if (!(start < cut && end >= cut && end - start < 0.75))
      throw Error('Missed boundary ' + JSON.stringify({ id, reverse, cut, start, end }));
    read(after);
    if (capture) {
      save();
      for (let i = 0; i < 6; i++) draw(1 / 60);
      save();
    }
    let changed = 0,
      light = 0;
    for (let i = 1; i < before.length; i += 4) {
      // The green channel carries the most luminance in this blue glass.
      if (Math.abs(before[i] - after[i]) > 22) changed++;
      light += before[i];
    }
    if (!light) throw Error('Blank windscreen');
    const sample = { id, reverse, cut, fraction: changed / count };
    if (capture) sample.frames = frames;
    results.push(sample);
    release();
  }
  return results;
}

// Set BEFORE_BUILD and OUT to save the same three moments from both games.
const { BEFORE_BUILD, BUILD = 'BuildLocal/Web', OUT, ROUTES } = process.env;
const ids = ROUTES?.split(',').map(Number) ?? routes.map((r) => r.id);
const pairs = [];
await withGame(async (page, check) => {
  await page.setViewportSize({ width: 1056, height: 594 });
  for (const id of ids) {
    for (const reverse of [false, true]) {
      pairs.push(...(await page.evaluate(follow, { id, reverse })));
      check();
    }
  }
}, true);
pairs.sort((a, b) => b.fraction - a.fraction);
assert.ok(pairs.length >= 2 * ids.length, 'Missing journeys');
console.log(ids.length * 2, 'journeys', pairs.length, 'moving views, largest changes', pairs.slice(0, 6));
// Allow for a moving bridge upright or a light in the tunnel. Replacing
// the whole reflected scene used to darken most of the glass at once.
assert.ok(pairs[0].fraction < 0.2, 'Reflection flash ' + JSON.stringify(pairs[0]));

if (OUT && BEFORE_BUILD) {
  const rows = [
    [1, 480, 'Tama bridge entrance'],
    [41, 1760, 'Seto Ohashi exit'],
    [4, 1280, 'Tunnel exit above the vineyards'],
  ].map(([id, cut, caption]) => ({
    id,
    cut,
    caption,
    line: routes[id].a + ' → ' + routes[id].b,
    sets: [],
  }));
  assert.notEqual(BEFORE_BUILD, BUILD);
  for (const build of [BEFORE_BUILD, BUILD]) {
    process.env.BUILD = build;
    await withGame(async (page, check) => {
      await page.setViewportSize({ width: 1056, height: 594 });
      for (const row of rows) {
        const [shot] = await page.evaluate(follow, { id: row.id, reverse: false, capture: row.cut });
        check();
        assert.equal(shot.frames.length, 3);
        row.sets.push(shot.frames);
        console.log(row.line, row.cut, (100 * shot.fraction).toFixed(2) + '%');
      }
      if (build === BUILD) {
        const image = await page.evaluate(sheet, rows);
        await mkdir(OUT, { recursive: true });
        await writeFile(OUT + '/Reflections.webp', Buffer.from(image, 'base64'));
      }
    }, true);
  }
}

async function sheet(rows) {
  const canvas = document.createElement('canvas');
  const left = 133,
    w = 486,
    h = 248,
    pitch = 2 * h + 102;
  canvas.width = left + 3 * (w + 14) + 18;
  canvas.height = 168 + rows.length * pitch;
  const ctx = canvas.getContext('2d');
  ctx.fillStyle = '#0d1924';
  ctx.fillRect(0, 0, canvas.width, canvas.height);
  const mint = '#59e1bd',
    white = '#f3f7f9',
    dim = '#bcccdc';
  function text(s, x, y, size, color = white, align = 'left') {
    ctx.fillStyle = color;
    ctx.font = '620 ' + size + 'px system-ui';
    ctx.textAlign = align;
    ctx.fillText(s, x, y);
  }
  text('Reflections in motion', 28, 54, 38);
  const subtitle = 'Outside    /    E233    ·    Short ride    ·    Day    ·    HUD hidden    ·    60 fps';
  text(subtitle, canvas.width - 32, 52, 22, dim, 'right');
  const names = ['One frame before', 'First frame across', 'Six frames later'];
  names.forEach((name, i) => text(name, left + i * (w + 14) + w / 2, 121, 25, mint, 'center'));
  for (const [j, row] of rows.entries()) {
    const y = 154 + j * pitch;
    ctx.fillStyle = '#304353';
    ctx.fillRect(30, y, canvas.width - 60, 2);
    text(row.line, 30, y + 42, 27);
    text(row.caption + '    ·    ' + row.cut + ' m', canvas.width - 32, y + 42, 22, dim, 'right');
    for (const [k, frames] of row.sets.entries()) {
      const top = y + 64 + k * (h + 9);
      text(k ? 'After' : 'Before', 29, top + h / 2 + 7, 23, k ? mint : dim);
      for (const [i, url] of frames.entries()) {
        const img = new Image();
        img.src = url;
        await img.decode();
        ctx.drawImage(img, 313, 103, w, h, left + i * (w + 14), top, w, h);
      }
    }
  }
  return canvas.toDataURL('image/webp', 0.93).split(',')[1];
}
