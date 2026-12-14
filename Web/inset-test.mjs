import assert from 'node:assert/strict';

// Check the actual projected marker, using the browser's layout and fonts.
export async function checkInsets(p, engine) {
  const errors = await p.evaluate(async () => {
    const { rideInset } = await import('./ride-inset.js');
    const { routes } = await import('./routes.js');
    const mount = document.createElement('div');
    mount.id = 'rr-top';
    // This detached HUD does not inherit the game's safe-area variables.
    mount.style.inset = '10px';
    mount.style.visibility = 'hidden';
    document.body.append(mount);
    const inset = rideInset();
    const failures = [];
    try {
      const view = (r, reverse) => {
        inset.attach(mount, {
          edge: r.id,
          reverse,
          origin: reverse ? r.b : r.a,
          destination: reverse ? r.a : r.b,
        });
        const el = mount.querySelector('button');
        el.click();
        const canvas = el.querySelector('canvas').getBoundingClientRect();
        if (canvas.width < 200) throw Error('Inset has no available width');
        const marker = el.querySelector('i');
        return [0, 0.125, 0.5, 0.875, 1].map((f) => {
          inset.update(f);
          const dot = marker.getBoundingClientRect();
          const x = dot.x + dot.width / 2 - canvas.x,
            y = dot.y + dot.height / 2 - canvas.y;
          if (!(x >= 14 && x < canvas.width - 14 && y >= 14 && y < canvas.height - 14))
            failures.push('clipped ' + r.id);
          return [x, y];
        });
      };
      for (const r of routes) {
        const a = view(r, false),
          b = view(r, true).reverse();
        if (a.some(([x, y], i) => Math.hypot(x - b[i][0], y - b[i][1]) > 0.1))
          failures.push('return ' + r.id);
        if (Math.hypot(a[0][0] - a[4][0], a[0][1] - a[4][1]) < 24) failures.push('collapsed ' + r.id);
      }
    } finally {
      mount.remove();
    }
    return failures;
  });
  assert.deepEqual(errors, []);
  console.log(engine, 'live markers match in both directions on all lines');
}
