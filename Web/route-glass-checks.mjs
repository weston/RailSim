// Compare two settled renders at a change of world origin. A catenary
// mast could flash in the glass of the two Kintetsu cabs. At Hiroshima
// it was the glazing on the tram, visible behind the departing train.
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
import { trainMetres, withGame } from './route-browser.mjs';
import { panelViews, sameView } from './route-seam.mjs';
import { distanceOf } from './rides.js';

const { BEFORE_BUILD, BUILD = 'BuildLocal/Web', OUT } = process.env;
const glass = process.env.TRAMS === '1'
  ? {
      title: 'Windows on the tram',
      line: 'Hiroshima → Kokura',
      site: '320 m from Hiroshima',
      id: 35,
      reverse: false,
      cut: 320,
      file: 'TramWindows.webp',
      rows: [
        { train: 'G1140', name: 'Ginza Retro', tests: [] },
        { train: 'E5', name: 'E5', tests: [] },
      ],
    }
  : {
      title: 'The mast in the glass',
      line: 'Yokohama → Tokyo',
      site: '640 m from Yokohama',
      id: 1,
      reverse: true,
      cut: 640,
      file: 'Glass.webp',
      rows: [
        { train: 'K50000', name: 'Shimakaze', tests: [] },
        { train: 'K80000', name: 'Hinotori', tests: [] },
      ],
    };
const later = process.env.PANELS === '2';
const panels = later || process.env.PANELS === '1';
const test = panels
  ? {
      title: later ? 'Along the line' : 'At the change of origin',
      line: later ? '285 and 885' : 'E233',
      camera: 'Driver and Outside',
      site: 'Distance from departure',
      file: later ? 'Edges.webp' : 'Panels.webp',
      rows: panelViews.filter((p) => (p.train !== 'E233') === later).map((p) => ({ ...p, tests: [] })),
    }
  : glass;
const { rows } = test;
const capture = Boolean(BEFORE_BUILD && OUT);
assert.notEqual(BEFORE_BUILD, BUILD);
for (const build of [BEFORE_BUILD, BUILD].filter(Boolean)) {
  process.env.BUILD = build;
  await withGame(
    async (page, check, { device }) => {
      assert.equal(device, 'desktop', 'The compact renderer skips the reflection probe');
      await page.setViewportSize({ width: 1056, height: 594 });
      for (const { train, tests, id = test.id, cut = test.cut, reverse = test.reverse, view = 3 } of rows) {
        const length = Math.max(await trainMetres(page, train), 1000 * distanceOf(id));
        assert.ok(cut < length);
        const site = { id, length, reverse, cut, view, train, capture };
        const change = await page.evaluate(sameView, site);
        check();
        const { x, y, patch, traffic } = change;
        console.log(train, id, view, build, { x, y, patch, traffic });
        if (!panels) assert.ok(traffic > 0);
        assert.ok(change.diff < 0.01);
        if (build === BUILD) {
          // The original screen-wide test permits 95 pixels. At this
          // specific location even one third of a square is conspicuous.
          assert.ok(patch < 48, train + ' flash near ' + x + ',' + y);
          if (tests.length) assert.ok(patch < tests[0].patch, train + ' unchanged');
        }
        tests.push(change);
      }
      if (build === BUILD && capture) {
        const image = await page.evaluate(sheet, test);
        await mkdir(OUT, { recursive: true });
        await writeFile(OUT + '/' + test.file, Buffer.from(image, 'base64'));
      }
    },
    true,
    true,
  );
}

async function sheet({ rows, title, line, site, camera = 'Outside' }) {
  const canvas = document.createElement('canvas');
  canvas.width = 1552;
  canvas.height = 158 + 480 * rows.length;
  const g = canvas.getContext('2d');
  g.fillStyle = '#0c1924';
  g.fillRect(0, 0, canvas.width, canvas.height);
  const mint = '#64e9c7',
    white = '#f2f7f9',
    dim = '#bdcbdc';
  function text(label, x, y, size, color = white, align = 'left') {
    g.fillStyle = color;
    g.font = '600 ' + size + 'px system-ui';
    g.textAlign = align;
    g.fillText(label, x, y);
  }
  text(title, 32, 56, 38);
  text(line + '     /     ' + camera + '     /     Day     /     HUD hidden', 1520, 54, 23, dim, 'right');
  text(site, 32, 114, 26);
  text('0.2 mm before', 912, 114, 24, mint, 'center');
  text('0.2 mm beyond', 1320, 114, 24, mint, 'center');
  for (const [index, { name, tests }] of rows.entries()) {
    const top = 143 + 480 * index;
    // The plane's tail is close to the left edge of the frame.
    const left = Math.max(0, Math.min(1056 - 100, tests[0].x - 44));
    const topEdge = Math.max(0, Math.min(594 - 52, tests[0].y - 20));
    g.fillStyle = '#354959';
    g.fillRect(32, top, canvas.width - 64, 2);
    text(name, 32, top + 44, 28);
    for (const [k, test] of tests.entries()) {
      const yy = top + 18 + k * 224;
      text(k ? 'After' : 'Before', 688, yy + 109, 22, k ? mint : dim, 'right');
      for (const [j, src] of test.photos.entries()) {
        const img = new Image();
        img.src = src;
        await img.decode();
        if (!j && !k) {
          g.imageSmoothingEnabled = true;
          g.drawImage(img, 32, top + 65, 560, 315);
          const scale = 560 / img.width;
          g.strokeStyle = mint;
          g.lineWidth = 2;
          g.strokeRect(32 + scale * left, top + 65 + scale * topEdge, scale * 100, scale * 52);
        }
        // Keep the crop centred on the original fault in all four shots.
        g.imageSmoothingEnabled = false;
        g.drawImage(img, left, topEdge, 100, 52, 712 + j * 408, yy, 400, 208);
      }
    }
    text('Largest change in any 12 × 12 square', 32, top + 419, 22, dim);
    text(tests[0].patch + ' pixels  →  ' + tests[1].patch + ' pixels', 32, top + 454, 25, mint);
  }
  return canvas.toDataURL('image/webp', 0.97).split(',')[1];
}
