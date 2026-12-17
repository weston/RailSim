// Each side loads its own WebAssembly, assets and cameras. The only
// changes to the page are the disposable ticket and the hidden HUD.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';

export const sides = ['before', 'after'];
export const { FRAMES = 'BuildLocal/track-frames', OUT = 'Docs/Captures/Track' } = process.env;

export async function matchedRides(tickets) {
  const { BEFORE_BUILD, AFTER_BUILD = 'BuildLocal/Web' } = process.env;
  assert.ok(BEFORE_BUILD, 'Set BEFORE_BUILD to the staged main build');
  assert.notEqual(BEFORE_BUILD, AFTER_BUILD, 'Use independently staged builds');
  await mkdir(FRAMES, { recursive: true });
  await mkdir(OUT, { recursive: true });
  for (const side of sides) {
    process.env.BUILD = side === 'before' ? BEFORE_BUILD : AFTER_BUILD;
    await withGame(async (page, check) => {
      for (const { id, view, sky, reverse, percent, file, train = 'E233', metres, look = [] } of tickets) {
        const shot = await page.evaluate(
          async ({ view, metres, look, ...args }) => {
            await window.loadRide(args);
            return window.capture(view, metres, ...look);
          },
          { id, view, sky, reverse, train, metres, look, full: false, progress: percent / 100 },
        );
        check();
        assert.ok(shot.length > 4000);
        await writeFile(file(side), Buffer.from(shot, 'base64'));
      }
    });
  }
}

// Run in the browser. Both the paused views and the moving sequences
// use the same crop of each train’s windscreen.
export async function comparisonSheet({ cards, title, view, light, train, wideCab, wholeFrame, scale = 1 }) {
  const c = document.createElement('canvas');
  const cab = view === 1 && !wholeFrame;
  // The three raised cabs have a wider view over the front lounge.
  // Centre the crop on each train's own glass. Use the same rectangle
  // on both builds, including every frame of a rolling approach.
  const windows = {
    E5: [308, 95, 880],
    GSE: [104, 43, 1072],
    VSE: [269, 51, 992],
    LSE: [120, 65, 1040],
    D51: [0, 86, 812],
    C11: [0, 70, 824],
    E261: [230, 15, 1040],
  };
  // These E233 tickets use both the side window and the windscreen.
  // The lower edge remains above the destination display.
  const [left, top, width] = wideCab ? [28, 8, 1224] : windows[train] ?? [392, 100, 880];
  const w = cab ? 880 : 800,
    // The steam cab looks down through an open side window as well.
    h = cab ? (train === 'D51' || train === 'C11' ? 424 : 316) : 450,
    pad = 24,
    step = h + 71;
  c.width = 2 * w + 3 * pad;
  c.height = (cards[0].question ? 75 : 126) + cards.length * step;
  const ctx = c.getContext('2d');
  ctx.fillStyle = '#0c1924';
  ctx.fillRect(0, 0, c.width, c.height);
  ctx.imageSmoothingQuality = 'high';
  const text = (msg, x, y, size, color, align = 'left') => {
    ctx.fillStyle = color;
    ctx.font = '600 ' + size + 'px system-ui';
    ctx.textAlign = align;
    ctx.fillText(msg, x, y);
  };
  const accent = '#64e9c7',
    ink = '#eff4f6',
    dim = '#b5c5d4';
  text(title, pad, 52, 38, ink);
  text(train + '   /   ' + light + '   /   HUD hidden', c.width - pad, 49, 23, dim, 'right');
  if (!cards[0].question) {
    text('BEFORE', pad, 105, 20, dim);
    text('AFTER', 2 * pad + w, 105, 20, accent);
  }
  for (const [i, row] of cards.entries()) {
    const y = 122 + i * step;
    for (const [j, data] of row.files.entries()) {
      const img = new Image();
      img.src = 'data:image/jpeg;base64,' + data;
      await img.decode();
      if (img.naturalWidth !== 1280 * scale || img.naturalHeight !== 720 * scale)
        throw Error('Unexpected view size');
      const x = pad + j * (pad + w);
      if (cab) {
        const span = width * scale;
        ctx.drawImage(img, left * scale, top * scale, span, (span * h) / w, x, y, w, h);
      } else ctx.drawImage(img, x, y, w, h);
    }
    if (row.question) {
      text(String(i + 1).padStart(2, '0'), pad, y - 16, 26, accent);
      text(row.question, pad + 55, y - 16, 32, ink);
      text(row.caption, c.width - pad, y - 16, 26, dim, 'right');
      continue;
    }
    text(row.line, pad, y + h + 37, 23, ink);
    text(row.caption, w + pad * 1.5, y + h + 37, 22, dim, 'center');
    text(row.percent + '%', c.width - pad, y + h + 37, 21, accent, 'right');
  }
  return c.toDataURL('image/webp', 0.84).split(',')[1];
}
