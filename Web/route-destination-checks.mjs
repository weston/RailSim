// Inspect the actual painted signs on trains that meet, including the
// Komachi that stays in the same loop when our ticket is reversed.
import assert from 'node:assert/strict';
import { withGame } from './route-browser.mjs';
import { journeys } from './route-scenery.js';
import { routes } from './routes.js';

async function signs(ticket) {
  await window.loadRide(ticket);
  const { core, scene, run, release } = window.benchmark;
  const ctx = CanvasRenderingContext2D.prototype;
  const renderer = window.benchmarkRenderer;
  const draw = ctx.fillText;
  const render = renderer.render;
  const destinations = [],
    roll = [],
    curtains = new Set();
  try {
    if (!core.command('view', 1)) throw Error('Driver unavailable');
    const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
    // Read the English destination row of the shared carriage atlas,
    // independent of each model's service name and car numbering.
    ctx.fillText = function (label, x, y, ...rest) {
      if (this.canvas.width === 1024 && x === 708 && y === 123) destinations.push(label);
      if (this.canvas.width === 768 && [600, 1000].includes(this.canvas.height) && /^[A-Z ]+$/.test(label))
        roll.push(label.replaceAll(' ', ''));
      return draw.call(this, label, x, y, ...rest);
    };
    renderer.render = function (world, ...rest) {
      world.traverse((node) => {
        if (node.name === 'Service curtain' && node.material.map) curtains.add(node);
      });
      return render.call(this, world, ...rest);
    };
    scene.sync({ ...core.status(), shift: run });
    scene.render(camera, 0, 0, 0, true);
    const sheets = new Set([...curtains].map((c) => c.material.map));
    return { destinations, roll, ends: curtains.size, sheets: sheets.size };
  } finally {
    ctx.fillText = draw;
    renderer.render = render;
    release();
  }
}

await withGame(async (page, check, browser) => {
  // Steam and freight workings have no passenger destination. Seven
  // Stars leads with the DF200 and its fixed number plate.
  const fleet = await page.evaluate(() => window.benchmark.core.catalogue().models);
  const unmarked = new Set(fleet.filter((m) => m.family === 1 || m.freight).map((m) => m.code));
  unmarked.add('Stars');
  let count = 0;
  const crossings = routes.filter(({ id }) => journeys[id].loop || journeys[id].meet);
  assert.equal(crossings.length, 14);
  for (const train of (process.env.TRAINS ?? 'E233,LSE').split(',')) {
    for (const { id, a, b } of crossings) {
      const { loop, meet } = journeys[id];
      const [percent, other] = loop ?? meet;
      for (const reverse of [false, true]) {
        const progress = (reverse ? 100 - percent : percent) / 100;
        const result = await page.evaluate(signs, { id, train, reverse, progress, sky: 0, full: false });
        check();
        const [origin, destination] = reverse ? [b, a] : [a, b];
        // The LSE's service blind replaces the destination board. The
        // 201 has a separate class blind below its route destination.
        const lse = train === 'LSE',
          chuo = train === '201';
        const destinations = lse || unmarked.has(train) ? [] : [destination.toUpperCase()];
        if (!unmarked.has(other)) destinations.push((loop ? a : origin).toUpperCase());
        const roll = lse ? ['HAKONE', 'SAGAMI', 'ENOSHIMA'] : chuo ? ['HOLIDAYRAPID'] : [];
        assert.deepEqual(
          result,
          { destinations, roll, ends: lse || chuo ? 2 : 0, sheets: lse || chuo ? 1 : 0 },
          `${train} from ${origin} to ${destination} alongside ${other}`,
        );
        count++;
      }
    }
  }
  console.log(browser.device, count, 'tickets with matching player and passing train signs');
}, true);
