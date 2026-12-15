// Measure the real camera projection after gestures rather than reading a
// control value. A zoom must change magnification without changing pose.
import assert from 'node:assert/strict';

export async function lensTest(browser, url, engine) {
  const p = await browser.newPage({
    viewport: { width: 844, height: 390 },
    isMobile: engine === 'chromium',
    hasTouch: true,
  });
  const errors = [];
  p.on('pageerror', (e) => errors.push(e.message));
  const tap = async (action) =>
    p
      .locator('[data-action="' + action + '"]')
      .first()
      .tap();
  const sample = async (wait = 130) => {
    await p.waitForTimeout(wait);
    return p.evaluate(() => window.railLens);
  };
  try {
    await p.goto(url);
    await p.locator('[data-ride="drive"]').tap();
    await p.waitForSelector('#kph');
    await p.waitForSelector('#loading', { state: 'hidden' });
    await p.evaluate(async () => {
      const { PerspectiveCamera } = await import('three');
      const prototype = PerspectiveCamera.prototype;
      const update = prototype.updateProjectionMatrix;
      prototype.updateProjectionMatrix = function (...args) {
        update.apply(this, args);
        // Short rides fit the cab's near plane to the viewport. Read
        // the projection, including depth, on every zoom.
        if (this.far === 1650 && ((this.near >= 0.035 && this.near <= 0.15) || this.near === 0.35)) {
          window.railLens = [
            this.projectionMatrix.elements[0],
            ...this.position.toArray(),
            ...this.quaternion.toArray(),
            this.near,
          ];
        }
      };
    });
    await p.waitForFunction(() => !!window.railLens);
    const cdp = engine === 'chromium' ? await p.context().newCDPSession(p) : null;
    const pinch = async (a, b) => {
      if (cdp) {
        const points = (size) => [-1, 1].map((sign, i) => ({ id: i + 1, x: 422 + size * sign, y: 170 }));
        const send = (type, touchPoints) => cdp.send('Input.dispatchTouchEvent', { type, touchPoints });
        await send('touchStart', points(a));
        for (let i = 1; i <= 5; i++) await send('touchMove', points(a + ((b - a) * i) / 5));
        await send('touchEnd', []);
      } else {
        // WebKit automation only provides single-touch taps. Use its
        // PointerEvent path, including a stray move after the first lift.
        await p.evaluate(
          ([start, end]) => {
            const canvas = document.querySelector('#world');
            const event = (type, id, x) =>
              canvas.dispatchEvent(
                new PointerEvent(type, {
                  pointerId: id,
                  pointerType: 'touch',
                  bubbles: true,
                  clientX: x,
                  clientY: 160,
                }),
              );
            canvas.setPointerCapture = () => {};
            try {
              event('pointerdown', 5, 422 - start);
              event('pointerdown', 6, 422 + start);
              event('pointermove', 5, 422 - end);
              event('pointermove', 6, 422 + end);
              event('pointerup', 5, 422 - end);
              event('pointermove', 6, 682);
              event('pointerup', 6, 682);
            } finally {
              delete canvas.setPointerCapture;
            }
          },
          [a, b],
        );
      }
    };
    const wheel = async (delta) => {
      await p.mouse.move(422, 175);
      await p.mouse.wheel(0, delta);
    };
    const check = (before, after, scale) => {
      assert.ok(Math.abs(after[0] / before[0] - scale) < 0.045, JSON.stringify([before, after, scale]));
      for (let i = 1; i < before.length; i++)
        assert.ok(
          Math.abs(after[i] - before[i]) < 0.00001,
          'Movement after pinch ' + JSON.stringify([before, after]),
        );
    };
    const driver = await sample();
    assert.ok(driver.at(-1) > 0.07 && driver.at(-1) < 0.15, 'cab depth ' + driver.at(-1));
    await wheel(-185);
    await pinch(50, 100);
    check(driver, await sample(), 1);
    for (const name of ['Outside', 'Fly']) {
      await tap('views');
      await p.waitForSelector('[data-camera="' + name + '"]');
      const base = await sample();
      assert.equal(base.at(-1), name === 'Outside' ? 0.35 : 0.035);
      await pinch(50, 100);
      check(base, await sample(), 2);
      await p.screenshot({ path: 'BuildLocal/' + engine + '-zoom-' + name + '.jpg', quality: 89 });
      await pinch(120, 40);
      check(base, await sample(), 2 / 3);
      await wheel(-200);
      check(base, await sample(420), (2 / 3) * Math.exp(0.4));
      await wheel(200);
      check(base, await sample(420), 2 / 3);
      await p.keyboard.press('0');
      check(base, await sample(390), 1);
    }
    await tap('views');
    check(driver, await sample(), 1);
    assert.deepEqual(errors, []);
    console.log(engine, 'exterior pinch, wheel, reset, camera stability and cab isolation passed');
  } finally {
    await p.close();
  }
}
