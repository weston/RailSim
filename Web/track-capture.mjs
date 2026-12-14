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
      for (const { id, view, sky, reverse, percent, file, train = 'E233' } of tickets) {
        const shot = await page.evaluate(
          async ({ view, ...args }) => {
            await window.loadRide(args);
            return window.capture(view);
          },
          { id, view, sky, reverse, train, full: false, progress: percent / 100 },
        );
        check();
        assert.ok(shot.length > 4000);
        await writeFile(file(side), Buffer.from(shot, 'base64'));
      }
    });
  }
}
