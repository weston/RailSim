import assert from 'node:assert/strict';

// Check the actual centreline used to draw the sleepers, not just map
// polylines. Roadside samples include the left axis every eight metres.
export async function rideCurves(page, engine) {
  const result = await page.evaluate(async () => {
    const { Rides, distanceOf } = await import('./rides.js');
    const { rideTrip } = await import('./ride-trip.js');
    const { rideBends } = await import('./ride-bends.js');
    const { routes, winterLine } = await import('./routes.js');
    const core = await (await import('./core.mjs')).default();
    const { models } = core.catalogue();
    const surfaces = core.surfaces(0);
    const book = new Rides(models);
    book.unlimited = true;
    while (book.offers.length) book.build(book.offers[0].id);
    let checked = 0;
    const shapes = new Set();
    for (const route of routes) {
      const normal = distanceOf(route.id);
      const lengths = new Set([normal, ...models.map((m) => Math.max(normal, m.shortMetres / 1000))]);
      for (const km of [...lengths, route.km]) {
        const full = km === route.km;
        const a = rideBends(route, km, full);
        const fail = (label) => {
          throw Error(label + ' on ' + route.name + ' (' + km + ' km)');
        };
        if (Math.max(...a) - Math.min(...a) < 0.22) fail('Too straight');
        const radius = full ? 1200 : Math.max(465, km * 240);
        const margin = full || km >= 3.84 ? 440 : 120;
        for (let i = 0; i < a.length; i++) {
          const x = i * 40;
          if (!Number.isFinite(a[i]) || (i && Math.abs(a[i] - a[i - 1]) > 40 / radius)) fail('Sharp turn');
          if (a[i] && Math.min(x, km * 1000 - x) <= margin) fail('Platform turn');
          if (a[i] && route.id === winterLine && x >= 1200 && x <= 1400) fail('River piers');
          if (a[i] && full && route.id === 41 && x >= 30240 && x <= 44800) fail('Seto towers');
        }
        checked++;
      }
      if (!book.chooseLine(route.id)) throw Error('Unavailable route');
      const headings = (reverse) => {
        book.line.reverse = reverse;
        const run = rideTrip(book);
        if (!core.beginRun(run.t.model, run.limit, run.t.load, true) || !core.useRoute(run))
          throw Error('Invalid dispatch');
        // Check a city shuttle, rice fields, a tunnel and the frozen river.
        // The preflight must cover both sides of the streaming window,
        // including the terrain beyond the stopping marks.
        if (!run.scenery && [1, 4, 13, winterLine].includes(route.id)) {
          const need = core.routeTextures();
          if (route.id === 1 && (need.Canopy || need.Meadow || need.snow_01 || need.Tea))
            throw Error('Starter ride includes unused textures');
          for (let id = -5; id < run.profile.length + 5; id++) {
            for (const part of core.world('route', id, 0)) {
              const { name, map } = surfaces[part.id];
              if (
                need[name] === false ||
                need[map] === false ||
                (!need.Canopy && ['Slope', 'Cedar'].includes(name))
              )
                throw Error('Missing ' + name + ' on ' + route.name + ' at ' + id);
            }
          }
        }
        const values = [];
        for (let i = 0; i < Math.round((run.km * 1000) / 160); i++) {
          const road = core.roadside(i);
          for (let j = i ? 1 : 0; j <= 20; j++) values.push(Math.atan2(-road[j * 6 + 4], road[j * 6 + 5]));
        }
        core.endRun();
        return values;
      };
      const there = headings(false),
        back = headings(true).reverse();
      if (Math.max(...there) - Math.min(...there) < 0.08) throw Error('Straight track ' + route.id);
      if (there.some((angle, i) => Math.abs(angle - back[i]) > 0.00015))
        throw Error('Return alignment ' + route.id);
      shapes.add(there.map((n) => Math.round(n * 1000)).join(','));
    }
    return { routes: routes.length, unique: shapes.size, checked };
  });
  assert.equal(result.routes, 51);
  assert.equal(result.unique, result.routes);
  console.log(
    engine,
    result.unique,
    'distinct alignments, reverse journeys and',
    result.checked,
    'lengths passed',
  );
}
