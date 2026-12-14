// Short cab gallery for review, using the same paused frames as the
// comparison sheets. Use one fixed windscreen crop per cab and screen size.
import { chromium } from 'playwright-core';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { galleries, highlight } from './route-frames.mjs';
import { routes } from './routes.js';
import { journeys } from './route-scenery.js';
import { launch } from './launch.mjs';

const { BEFORE, AFTER = 'BuildLocal/after', OUT = 'Docs/Captures/Routes' } = process.env;
const { PHONE, LONGER, PASSING } = process.env;
const sheets = [...galleries];
if (BEFORE) {
  // These five outbound highlights are already in both comparison sets.
  const rows = [1, 3, 4, 41, 50].map((id) => [id, highlight(id, false)]);
  sheets.push(['Five', 'Five short rides', rows]);
}
if (LONGER) {
  // Choose the sighting point independently for the narrower N700S cab.
  const rows = [
    [1, 52],
    [3, 73],
    [4, 64],
    [41, 34],
    [50, 71],
  ].map(([id, point]) => [id, highlight(id, false), point]);
  sheets.push(['Lengths', 'Five short rides at two lengths', rows]);
}
if (PHONE) {
  const rows = galleries.flatMap(([, , group]) => group).sort(([a], [b]) => a - b);
  sheets.push(['Phone', 'The view in portrait', rows]);
}
if (PASSING) {
  const rows = routes.filter(({ id }) => journeys[id].meet).map(({ id }) => [id]);
  sheets.push(['Passing', 'Passing trains', rows]);
}
await mkdir(OUT, { recursive: true });
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const [region, title, rows] of sheets) {
    const passing = region === 'Passing',
      phone = region === 'Phone' || passing,
      compare = region === 'Five',
      lengths = region === 'Lengths';
    const cards = [];
    let columns = [AFTER, AFTER];
    if (passing) columns = [PASSING, PASSING];
    else if (phone) columns = [PHONE];
    else if (lengths) columns[1] = LONGER;
    else if (compare) columns[0] = BEFORE;
    for (const [id, out, back, narrow] of rows) {
      const { a, b } = routes[id];
      for (const [index, directory] of columns.entries()) {
        const reverse = !compare && !lengths && index === 1;
        const fast = lengths && index === 1;
        const point = phone ? narrow : reverse || fast ? back : out;
        const name = passing
          ? id + (reverse ? '-back' : '-out') + '.jpg'
          : id + (reverse ? '-back' : '') + '-' + point + '-1.jpg';
        const bytes = await readFile(directory + '/' + name);
        cards.push({
          id: String(id).padStart(2, '0'),
          from: reverse ? b : a,
          to: reverse ? a : b,
          label: passing ? journeys[id].meet[1] : point + '%',
          fast,
          image: 'data:image/jpeg;base64,' + bytes.toString('base64'),
        });
      }
    }
    const data = await page.evaluate(
      async ({ title, cards, phone, compare, lengths, passing }) => {
        const c = document.createElement('canvas');
        const width = phone ? 390 : 912,
          height = phone ? 265 : 316,
          columns = phone && !passing ? 3 : 2,
          top = phone ? 67 : 105,
          gap = 20,
          row = height + 59;
        c.width = (width + gap) * columns + gap;
        c.height = top + row * Math.ceil(cards.length / columns) + gap;
        const ctx = c.getContext('2d');
        const ink = '#f3f7f9',
          accent = '#59e1bd',
          secondary = '#bccddd';
        ctx.fillStyle = '#0d1924';
        ctx.fillRect(0, 0, c.width, c.height);
        function text(msg, x, y, size, color, align = 'left') {
          ctx.font = '600 ' + size + 'px system-ui';
          ctx.fillStyle = color;
          ctx.textAlign = align;
          ctx.fillText(msg, x, y);
        }
        text(title, gap, 48, 36, ink);
        text(
          passing
            ? 'E233   /   Driver   ·   Day   ·   Both ways'
            : lengths
              ? 'kaitrain2   /   Driver   ·   Day   ·   Short ride'
              : 'kaitrain2   /   E233   ·   Driver   ·   Day   ·   Short ride',
          c.width - gap,
          46,
          21,
          secondary,
          'right',
        );
        if (!phone) {
          text(lengths ? 'E233' : compare ? 'BEFORE' : 'OUTBOUND', gap, 98, 18, ink);
          text(lengths ? 'N700S' : compare ? 'AFTER' : 'RETURN', width + gap * 2, 98, 18, accent);
        }
        for (const [i, card] of cards.entries()) {
          const x = gap + (i % columns) * (width + gap);
          const y = top + Math.floor(i / columns) * row;
          const color = !phone && i % 2 ? accent : ink;
          const frame = new Image();
          frame.src = card.image;
          await frame.decode();
          if (frame.naturalWidth !== (phone ? 390 : 1280) || frame.naturalHeight !== (phone ? 844 : 720))
            throw Error('Wrong screen size on ' + title + ' from ' + card.from);
          text(card.id, x, y + 37, phone ? 17 : 22, phone ? accent : secondary);
          text(card.from + ' → ' + card.to, x + (phone ? 39 : 52), y + 37, phone ? 19 : 26, color);
          text(card.label, x + width, y + 37, phone ? 17 : 21, secondary, 'right');
          if (card.fast) ctx.drawImage(frame, 380, 134, 684, 237, x, y + 52, width, height);
          else
            ctx.drawImage(frame, phone ? 0 : 356, phone ? 139 : 147, width, height, x, y + 52, width, height);
        }
        return c.toDataURL('image/webp', 0.85).split(',')[1];
      },
      { title, cards, phone, compare, lengths, passing },
    );
    await writeFile(OUT + '/Driver-' + region + '.webp', Buffer.from(data, 'base64'));
  }
} finally {
  await browser.close();
}
