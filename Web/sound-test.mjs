import assert from 'node:assert/strict';
import { bands, darkness, daylight } from './underground.js';
import { portalLocation } from './wayfinding.js';
import { perspective } from './acoustics.js';
import { profile } from './survey.js';
import { Network } from './network.js';

export function tunnelChecks(models) {
  const g = new Network(models);
  for (const route of g.routes) {
    const f = profile(route, false),
      r = profile(route, true);
    for (let i = 0; i < f.length; i++) {
      const j = f.length - 1 - i;
      // Inland Sea spans occupy full intervals [i,i+1). A reversed
      // interval starts at j-1, unlike a point sample for a portal.
      if (f[i][2] === 3 || r[j][2] === 3) {
        if (f[i][2] === 3) assert.equal(r[j - 1][2], 3);
        if (r[j][2] === 3) assert.equal(f[i - 1][2], 3);
        assert.notEqual(f[i][2], 2);
        assert.notEqual(r[j][2], 2);
      } else assert.equal(f[i][2], r[j][2], route.a + ' ↔ ' + route.b + ' structure mismatch');
      if (f[i][2] === 2 && f[i - 1]?.[2] !== 2)
        assert.deepEqual(portalLocation({ profile: f }, i), portalLocation({ profile: r, reverse: true }, j));
    }
  }
  const segments = profile(g.routes[0], false);
  const entry = 856 * 160;
  assert.deepEqual(portalLocation({ profile: segments }, 856), { number: 3, length: 3200 });
  const lights = bands(segments, 856, new Float32Array(30));
  assert.equal(lights[14], 0);
  assert.equal(lights[15], 2400);
  assert.equal(lights[12], 2400);
  assert.equal(darkness(segments, entry - 1), 0);
  assert.equal(darkness(segments, entry), 0);
  assert.ok(darkness(segments, entry + 0.001) < 1e-7);
  assert.ok(darkness(segments, entry + 3200 - 0.001) < 1e-7);
  assert.ok(darkness(segments, entry + 9) > 0.4 && darkness(segments, entry + 9) < 0.6);
  assert.equal(darkness(segments, entry + 200), 1);
  assert.equal(darkness(segments, entry + 3200), 0);
  for (const [metres, light] of [
    [0, 1],
    [320, 1],
    [480, 0.5],
    [640, 0],
    [1600, 0],
  ]) {
    assert.equal(daylight(segments, entry + metres), light);
    assert.equal(daylight(segments, entry + 3200 - metres), light);
  }
  const frame = new Float32Array(19);
  frame[3] = frame[8] = frame[13] = 1;
  const state = {
    position: entry + 60,
    speed: 280,
    onboard: true,
    view: 2,
    door: 0,
    shift: { profile: segments, sky: 3 },
    design: { series: 3, cars: 4, nose: 1100 },
  };
  const at = (x, y = 0) => perspective(state, [x, y, 2.6, x + 1, y, 2.6], frame, models);
  const first = at(-12),
    last = at(-83);
  assert.equal(first.air, 1);
  assert.equal(first.rain[0], 0);
  assert.equal(last.air, 0);
  assert.ok(last.rain[0] && last.hikari[0]);
  state.shift.sky = 5;
  assert.equal(at(-83).rain[0], 0);
  state.shift.sky = 3;
  state.shift.wetland = true;
  assert.equal(at(-83).rain[0], 0);
  state.shift.trip = {};
  assert.ok(at(-83).rain[0]);
  delete state.shift.wetland;
  delete state.shift.trip;
  state.view = 4;
  const ahead = at(40, -4),
    behind = at(-30, -4);
  assert.ok(ahead.pass[2] > behind.pass[2] && ahead.pass[0] < behind.pass[0]);
  assert.ok(ahead.cutoff > first.cutoff);
  assert.equal(ahead.hikari[0], 0);
  assert.equal(ahead.traffic[0], 0);
  state.shift.passing = [[0, state.position - 15, true, 75, true]];
  assert.ok(at(4).traffic[0] > 0.45 && at(4).traffic[1] < 0);
  assert.ok(at(4).traffic[0] > at(300).traffic[0]);
}

export async function soundChecks(page) {
  const cue = await page.evaluate(async () => {
    const { studio } = await import('./soundscape.js');
    const ctx = new OfflineAudioContext(2, 44100 * 2, 44100);
    const mix = studio(ctx, {});
    mix.quiet();
    mix.cue([988, 740], 0.05);
    mix.cue([554, 659, 831, 1109], 0.86);
    const samples = (await ctx.startRendering()).getChannelData(0);
    const level = (a, b) =>
      samples.subarray(a * 44100, b * 44100).reduce((v, x) => Math.max(v, Math.abs(x)), 0);
    return [level(0.05, 0.5), level(0.86, 1.6), level(1.94, 2)];
  });
  assert.ok(cue[0] > 0.04 && cue[0] < 0.8 && cue[1] > 0.04 && cue[1] < 0.8 && cue[2] === 0);
  const latch = await page.evaluate(async () => {
    const { studio } = await import('./soundscape.js');
    const { releaseAir, lockCoupler } = await import('./morioka.js');
    const rate = 48000;
    const ctx = new OfflineAudioContext(2, rate * 2, rate);
    const mix = studio(ctx);
    mix.effect(releaseAir(ctx), 0.125);
    mix.effect(lockCoupler(ctx), 1);
    const out = await ctx.startRendering();
    const peak = (a, b) =>
      out
        .getChannelData(0)
        .subarray(a * rate, b * rate)
        .reduce((v, s) => Math.max(v, Math.abs(s)), 0);
    return [peak(0, 0.1), peak(0.125, 0.8), peak(0.875, 1), peak(1, 1.2), peak(1.75, 2)];
  });
  assert.ok(latch[1] > 0.01 && latch[3] > latch[1] && latch[3] < 0.9);
  assert.ok(latch[0] === 0 && latch[2] === 0 && latch[4] === 0);
  const result = await page.evaluate(async () => {
    const { soundBank, studio } = await import('./soundscape.js');
    const { perspective } = await import('./acoustics.js');
    const rate = 44100;
    const ctx = new OfflineAudioContext(2, rate * 7, rate);
    const bank = await soundBank(ctx);
    const mix = studio(ctx, bank);
    const frame = new Float32Array(19);
    frame[3] = frame[8] = frame[13] = 1;
    const models = [{ cars: 4, length: 101.65, family: 0 }];
    const state = {
      view: 0,
      speed: 0,
      onboard: false,
      position: 0,
      door: 1,
      design: { series: 0, cars: 4, nose: 1100 },
      shift: { sky: 0 },
    };
    const sample = () => perspective(state, [-12, 3, 2.2, -11, 3, 2.2], frame, models);
    mix.set(sample(), true, 0);
    mix.set(sample(), false, 1);
    state.onboard = true;
    state.view = 2;
    state.door = 0;
    state.speed = 280;
    mix.set(sample(), false, 2.5);
    state.view = 3;
    mix.set({ ...sample(), air: 1 }, false, 4);
    mix.quiet(6);
    const buffer = await ctx.startRendering();
    const left = buffer.getChannelData(0),
      right = buffer.getChannelData(1);
    function stats(from, to) {
      let sum = 0,
        max = 0,
        spread = 0;
      const lo = Math.round(from * rate),
        hi = Math.round(to * rate);
      for (let i = lo; i < hi; i++) {
        sum += left[i] ** 2 + right[i] ** 2;
        spread += Math.abs(right[i] - left[i]);
        max = Math.max(max, Math.abs(left[i]), Math.abs(right[i]));
      }
      return { rms: Math.sqrt(sum / (hi - lo) / 2), peak: max, spread: spread / (hi - lo) };
    }
    return {
      clips: Object.keys(bank).length,
      platform: stats(0.25, 0.9),
      door: stats(1.5, 2.2),
      moving: stats(3, 3.9),
      enclosed: stats(4.36, 5.9),
      all: stats(0, 7),
      silence: stats(6.4, 7),
    };
  });
  assert.equal(result.clips, 8);
  assert.ok(result.platform.rms > 0.001 && result.platform.spread > 0.0001);
  assert.ok(result.door.peak > result.platform.peak * 1.8);
  assert.ok(result.moving.rms > result.platform.rms * 2);
  assert.ok(result.enclosed.spread > 0.001);
  assert.ok(result.all.peak < 0.98 && result.silence.peak < 0.00001);
  console.log('Stereo render and pause passed', result.all);
  const hall = await page.evaluate(async () => {
    const [{ studio }, { testTrip }, { installation, dolly }, { perspective }] = await Promise.all(
      ['./soundscape.js', './production.js', './works-motion.js', './acoustics.js'].map((key) => import(key)),
    );
    const rate = 24000;
    const ctx = new OfflineAudioContext(2, rate * 19, rate);
    const mix = studio(ctx);
    const model = { length: 101.65, cars: 4, family: 0, wheelFocus: -4.7, worksFocus: -4.7 };
    const shift = testTrip(model, 0);
    const pose = new Float32Array(19);
    pose[3] = pose[8] = pose[13] = 1;
    for (let i = 0; i < 540; i++) {
      const t = i / 30;
      shift.seconds = t;
      shift.install = installation(t);
      const state = {
        view: 0,
        position: 0,
        speed: 0,
        door: 0,
        onboard: false,
        shift,
        design: { series: 0, cars: 4, nose: 1100 },
      };
      const data = perspective(state, dolly(t, model, 1.77), pose, [model]);
      mix.set(data, false, t);
    }
    mix.quiet(18);
    const rendered = await ctx.startRendering();
    const L = rendered.getChannelData(0),
      R = rendered.getChannelData(1);
    const stats = (a, b) => {
      let squared = 0,
        spread = 0,
        peak = 0;
      for (let i = rate * a; i < rate * b; i++) {
        peak = Math.max(peak, Math.abs(L[i]), Math.abs(R[i]));
        squared += L[i] ** 2 + R[i] ** 2;
        spread += Math.abs(L[i] - R[i]);
      }
      return { peak, rms: Math.sqrt(squared / ((b - a) * rate * 2)), spread: spread / ((b - a) * rate) };
    };
    return [stats(0, 1), stats(4, 6), stats(8, 11), stats(12, 14), stats(18.5, 19)];
  });
  assert.ok(hall[1].rms > 2 * hall[0].rms);
  for (const v of hall.slice(1, 4)) assert.ok(v.peak < 0.98 && v.spread > 0.001 && v.rms > 0.01);
  assert.ok(hall.at(-1).peak < 0.00001);
  console.log('Stereo welding, winch, spray and pause passed');
}

// Observe actual game decodes in a fresh automation context, including
// embedded blob URLs on file: URLs. The game has no instrumentation hooks.
export async function monitorBank(page) {
  await page.addInitScript(() => {
    window.decodedSound = 0;
    const original = AudioContext.prototype.decodeAudioData;
    AudioContext.prototype.decodeAudioData = function (...args) {
      const decoding = original.apply(this, args);
      decoding.then(
        (b) => {
          if (b.length > 0) window.decodedSound++;
        },
        () => {},
      );
      return decoding;
    };
  });
}
