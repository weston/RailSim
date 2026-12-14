// Compare the two *built* railways. Sample their native frames along
// the boarded E233 route, including its actual ticket length and grade.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';
import { routes } from './routes.js';
import { galleries } from './route-frames.mjs';

const {
  BEFORE_BUILD = 'BuildLocal/Before',
  BUILD = 'BuildLocal/Web',
  OUT = 'Docs/Captures/Routes',
} = process.env;
await mkdir(OUT, { recursive: true });

async function sample(ids) {
  const traces = [];
  const { core, release } = window.benchmark;
  for (const id of ids) {
    await window.loadRide({ id, reverse: false, sky: 0, train: 'E233', full: false, progress: 0 });
    const { km, tracks, profile, wetland, riverStart = 1200 } = window.benchmark.run;
    const length = km * 1000,
      n = length / 160;
    const heading = [],
      level = [],
      spans = [];
    let steepest = 0;
    for (let i = 0; i < n; i++) {
      const row = core.roadside(i);
      for (let j = i ? 1 : 0; j <= 20; j++) {
        const at = 1 + 6 * j;
        heading.push((Math.atan2(-row[at + 3], row[at + 4]) * 180) / Math.PI);
        const height = row[at + 2];
        if (level.length) steepest = Math.max(steepest, Math.abs(height - level.at(-1)) / 8);
        level.push(height);
      }
      const structure = profile[i][2];
      if (!structure) continue;
      const type = structure === 2 ? 'Tunnel' : 'Bridge';
      const prev = spans.at(-1);
      if (prev && prev.type === type && prev.end === i * 160) prev.end += 160;
      else spans.push({ type, start: i * 160, end: (i + 1) * 160 });
    }
    if (wetland) spans.push({ type: 'Bridge', start: riverStart, end: riverStart + 192 });
    traces.push({ id, length, tracks, steepest, heading, height: level.map((z) => z - level[0]), spans });
    release();
  }
  return traces;
}

function sheet({ title, rows }) {
  const canvas = document.createElement('canvas'),
    ctx = canvas.getContext('2d');
  const left = 452,
    right = 1160,
    width = 654,
    top = 212,
    row = 212,
    graph = 141;
  canvas.width = 1860;
  canvas.height = top + row * rows.length + 57;
  const white = '#f3f7f9',
    muted = '#bcccdc',
    before = '#a1b1c8',
    ink = '#59e1bd';
  const bands = { Tunnel: '#c8a5ff', Bridge: '#59b6f4' };
  function rect(x, y, w, h, color) {
    ctx.fillStyle = color;
    ctx.fillRect(x, y, w, h);
  }
  function text(label, x, y, size = 21, color = muted, align = 'left', weight = 570) {
    ctx.font = weight + ' ' + size + 'px system-ui';
    ctx.fillStyle = color;
    ctx.textAlign = align;
    ctx.fillText(label, x, y);
  }
  function path(points, color, line = 1, pattern = []) {
    ctx.beginPath();
    for (const [x, y] of points) ctx.lineTo(x, y);
    ctx.lineWidth = line;
    ctx.strokeStyle = color;
    ctx.lineJoin = 'round';
    ctx.setLineDash(pattern);
    ctx.stroke();
  }
  rect(0, 0, canvas.width, canvas.height, '#0d1924');
  text(title, 42, 57, 38, white, 'left', 690);
  text('DreamRail   /   E233    ·    Short ride    ·    Outbound', 1814, 55, 22, muted, 'right');
  for (const [x, old, label] of [
    [44, true, 'Before'],
    [228, false, 'After'],
  ]) {
    path(
      [
        [x, 106],
        [x + 61, 106],
      ],
      old ? before : ink,
      old ? 3 : 5,
      old ? [9, 6] : [],
    );
    text(label, x + 78, 113, 21, white);
  }
  text('Shading on the new route', left, 113);
  for (const [x, name] of [
    [757, 'Bridge'],
    [917, 'Tunnel'],
  ]) {
    rect(x, 94, 28, 23, bands[name] + '55');
    rect(x, 94, 28, 4, bands[name]);
    text(name, x + 43, 113, 21, white);
  }
  text('One sample every 8 m   ·   Matched scales', 1814, 113, 21, muted, 'right');
  text('Ride and steepest grade', 42, 178, 23, white);
  text('Heading from departure', left, 178, 23, white);
  text('Height above or below departure', right, 178, 23, white);
  function chart(x, y, key, max, min, ticks, item) {
    const at = (v) => y + (graph * (max - v)) / (max - min);
    rect(x, y, width, graph, '#11212f');
    for (const span of item.new.spans) {
      const a = x + (width * span.start) / item.new.length,
        w = (width * (span.end - span.start)) / item.new.length;
      rect(a, y, w, graph, bands[span.type] + '27');
      rect(a, y, w, 4, bands[span.type]);
    }
    for (let j = 0; j <= 4; j++) {
      const h = x + (width * j) / 4;
      path(
        [
          [h, y],
          [h, y + graph],
        ],
        '#ffffff20',
      );
      text(j * 25 + '%', h, y + graph + 26, 17, '#a7bbcd', j === 0 ? 'left' : j === 4 ? 'right' : 'center');
    }
    for (const [v, label] of ticks) {
      path(
        [
          [x, at(v)],
          [x + width, at(v)],
        ],
        v ? '#ffffff17' : '#ffffff4a',
      );
      text(label, x - 11, at(v) + 5, 16, muted, 'right');
    }
    for (const old of [true, false]) {
      const values = (old ? item.old : item.new)[key];
      const points = values.map((v, i) => [x + (width * i) / (values.length - 1), at(v)]);
      path(points, old ? before : ink, old ? 3 : 4.6, old ? [9, 6] : []);
    }
  }
  rows.forEach((item, i) => {
    const y = top + i * row;
    const { id, length, tracks, steepest } = item.new;
    path(
      [
        [40, y - 17],
        [1814, y - 17],
      ],
      '#345064',
    );
    text(String(id).padStart(2, '0') + '     ' + (length / 1000).toFixed(2) + ' km', 42, y + 29, 22, ink);
    text(item.ride, 42, y + 72, 25, white, 'left', 650);
    text(tracks === 1 ? 'Single track' : 'Double track', 42, y + 115, 21);
    text(steepest < 0.00001 ? 'Level' : (100 * steepest).toFixed(1) + '% steepest grade', 42, y + 149, 21);
    chart(
      left,
      y,
      'heading',
      25,
      -25,
      [
        [20, '20° L'],
        [0, '0°'],
        [-20, '20° R'],
      ],
      item,
    );
    chart(
      right,
      y,
      'height',
      25,
      -15,
      [
        [20, '+20'],
        [0, '0 m'],
        [-10, '−10'],
      ],
      item,
    );
  });
  text(
    'Read left to right. The horizontal axis shows progress on the ticket. A flat heading means straight track.',
    42,
    canvas.height - 31,
    21,
  );
  return canvas.toDataURL('image/webp', 0.91).split(',')[1];
}

let before;
for (const build of [BEFORE_BUILD, BUILD]) {
  process.env.BUILD = build;
  await withGame(async (page, check) => {
    const data = await page.evaluate(
      sample,
      routes.map((r) => r.id),
    );
    check();
    for (const item of data) {
      assert.equal(item.length / 8 + 1, item.heading.length);
      assert.ok(item.heading.every((x) => Math.abs(x) < 25));
      assert.ok(item.height.every((z) => z > -15 && z < 25));
      assert.equal(item.height.length, item.heading.length);
      if (before) {
        assert.equal(item.length, before[item.id].length);
        assert.ok(item.spans.every((s) => s.start >= 0 && s.end <= item.length && s.end > s.start));
      }
    }
    if (!before) {
      before = data;
      return;
    }
    for (const [region, title, lines] of galleries) {
      const rows = lines.map(([id]) => ({
        ride: routes[id].a + ' → ' + routes[id].b,
        old: before[id],
        new: data[id],
      }));
      const image = await page.evaluate(sheet, { title, rows });
      await writeFile(OUT + '/Track-' + region + '.webp', Buffer.from(image, 'base64'));
    }
  }, true);
}
