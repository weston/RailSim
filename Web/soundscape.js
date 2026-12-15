import { file } from './files.js';
import { ambience, perspective } from './acoustics.js';
import { machineLoops } from './tooling-sound.js';

const muteKey = 'kaitrain2.muted';
const clips = ['opening', 'closing', 'hikari', 'metal', 'pass', 'cicadas', 'rain', 'evening'];

// Seam on decoded samples, well inside the MP3 encoder delay and padding.
// Blend the final half second into the unused attack before wrapping.
function blend(context, decoded) {
  const margin = Math.round(decoded.sampleRate * 0.12);
  const count = decoded.length - 2 * margin;
  const length = Math.min(count >> 2, Math.round(decoded.sampleRate * 0.57));
  const loop = context.createBuffer(decoded.numberOfChannels, count - length, decoded.sampleRate);
  for (let c = 0; c < decoded.numberOfChannels; c++) {
    const from = decoded.getChannelData(c).subarray(margin, margin + count);
    const out = loop.getChannelData(c);
    out.set(from.subarray(length));
    for (let j = 0; j < length; j++) {
      const i = out.length - length + j;
      const a = (Math.PI * 0.5 * j) / (length - 1);
      out[i] = out[i] * Math.cos(a) + from[j] * Math.sin(a);
    }
  }
  return loop;
}

export async function soundBank(context, accept, names = clips) {
  const bank = {};
  await Promise.all(
    names.map(async (name) => {
      try {
        const response = await fetch(file('Art/Sound/' + name + '.mp3'));
        if (!response.ok) return;
        const decoded = await context.decodeAudioData(await response.arrayBuffer());
        bank[name] = name === 'opening' || name === 'closing' ? decoded : blend(context, decoded);
        accept?.(name, bank[name]);
      } catch {
        // A missing codec or partial download should never block a departure.
      }
    }),
  );
  return bank;
}

function voice(ctx, destination, buffer, offset) {
  const gain = ctx.createGain();
  gain.gain.value = 0;
  const pan = ctx.createStereoPanner();
  gain.connect(pan).connect(destination);
  const source = ctx.createBufferSource();
  if (buffer) {
    source.buffer = buffer;
    source.loop = true;
    source.connect(gain);
    source.start(0, offset);
  }
  return {
    input: gain,
    set([level, balance = 0, pitch = 1], time) {
      gain.gain.setTargetAtTime(level, time, 0.043);
      pan.pan.setTargetAtTime(balance, time, 0.041);
      if (buffer) source.playbackRate.setTargetAtTime(pitch, time, 0.036);
    },
  };
}

// Short lateral reflections give the first echoes a direction. Low-pass
// feedback produces a diffuse tail without a long mobile convolution.
function reflections(ctx, bus, mix) {
  const wet = ctx.createGain();
  wet.gain.value = 0;
  wet.connect(mix);
  for (const [t, pan, k] of [
    [0.019, -0.85, 0.5],
    [0.031, 0.85, 0.45],
    [0.073, 0.17, 0.36],
  ]) {
    const wall = ctx.createDelay(0.2);
    wall.delayTime.value = t;
    const loss = ctx.createGain();
    loss.gain.value = k;
    const air = ctx.createBiquadFilter();
    air.frequency.value = 5400;
    const position = ctx.createStereoPanner();
    position.pan.value = pan;
    bus.connect(wall).connect(air).connect(loss);
    loss.connect(wall);
    loss.connect(position).connect(wet);
  }
  return wet.gain;
}

export function studio(ctx, bank = {}) {
  const limiter = ctx.createDynamicsCompressor();
  limiter.threshold.value = -12;
  limiter.knee.value = 8;
  limiter.ratio.value = 8;
  limiter.attack.value = 0.0025;
  limiter.release.value = 0.18;
  limiter.connect(ctx.destination);
  const main = ctx.createGain();
  main.gain.value = 0;
  main.connect(limiter);
  const rail = ctx.createBiquadFilter();
  rail.type = 'lowpass';
  rail.Q.value = -3;
  rail.connect(main);
  const wet = reflections(ctx, rail, main);
  const motor = voice(ctx, rail);
  const door = voice(ctx, rail);
  const layers = { motor, door };
  function add(name, clip) {
    if (name === 'opening' || name === 'closing') {
      bank[name] = clip;
      return;
    }
    layers[name] = voice(
      ctx,
      ['cicadas', 'rain', 'evening', 'hikari'].includes(name) ? main : rail,
      clip,
      name === 'traffic' ? 1.73 : 0,
    );
    if (name === 'pass') add('traffic', clip);
  }
  for (const name in bank) add(name, bank[name]);
  let machines,
    tooling = false;
  let playing = false,
    previous,
    oneShot;
  return {
    add,
    motor: motor.input,
    effect(buffer, time = ctx.currentTime) {
      const part = ctx.createBufferSource();
      part.buffer = buffer;
      part.connect(limiter);
      part.start(time);
    },
    cue(notes, time = ctx.currentTime) {
      for (const [i, pitch] of notes.entries()) {
        const at = time + 0.115 * i;
        for (const [frequency, gain] of [
          [pitch, 0.088],
          [pitch * 2.006, 0.023],
          [pitch * 3.01, 0.008],
        ]) {
          const voice = ctx.createOscillator(),
            env = ctx.createGain();
          voice.frequency.value = frequency;
          env.gain.setValueAtTime(0, at);
          env.gain.linearRampToValueAtTime(gain, at + 0.009);
          env.gain.exponentialRampToValueAtTime(0.00003, at + 0.59);
          voice.connect(env).connect(limiter);
          voice.start(at);
          voice.stop(at + 0.6);
        }
      }
    },
    quiet(time = ctx.currentTime) {
      if (playing) main.gain.setTargetAtTime(0, time, 0.009);
      playing = false;
      previous = undefined;
      if (oneShot) {
        oneShot.stop(time + 0.045);
        oneShot = undefined;
      }
    },
    set(data, open, time = ctx.currentTime) {
      if (!playing) main.gain.setTargetAtTime(0.87, time, 0.03);
      playing = true;
      rail.frequency.setTargetAtTime(Math.min(data.cutoff, ctx.sampleRate * 0.5), time, 0.045);
      wet.setTargetAtTime(data.air * 0.56, time, 0.067);
      for (const name in layers) layers[name].set(data[name], time);
      if (data.tools) {
        machines ??= machineLoops(ctx).map((buffer) => voice(ctx, rail, buffer, 0));
        for (const [i, voice] of machines.entries()) voice.set(data.tools[i], time);
        tooling = true;
      } else if (tooling) {
        for (const voice of machines) voice.set([0], time);
        tooling = false;
      }
      if (previous !== undefined && previous !== open) {
        const clip = bank[open ? 'opening' : 'closing'];
        if (clip) {
          oneShot?.stop(time);
          oneShot = ctx.createBufferSource();
          oneShot.buffer = clip;
          oneShot.connect(door.input);
          oneShot.start(time);
        }
      }
      previous = open;
    },
  };
}

// Unlock in a user gesture. Play the same generated locomotive audio as the
// native player in short blocks. All the other voices run on the audio thread.
export function audio(samples, models) {
  let ctx,
    mix,
    timer,
    suspend,
    playing = false,
    muted = false,
    horn = false,
    cursor = 0,
    updateAt = 0,
    lastOpen;
  try {
    muted = localStorage.getItem(muteKey) === 'true';
  } catch {
    /* Session only. */
  }

  function queue() {
    if (!mix || ctx.state !== 'running' || !playing || muted || document.hidden) return;
    const now = ctx.currentTime;
    cursor = Math.max(now, cursor);
    while (cursor < now + 0.085) {
      const pcm = samples(ctx.sampleRate, horn);
      const buffer = ctx.createBuffer(1, pcm.length, ctx.sampleRate);
      buffer.copyToChannel(pcm, 0);
      const source = ctx.createBufferSource();
      source.buffer = buffer;
      source.connect(mix.motor);
      source.start(cursor);
      cursor += buffer.duration;
    }
  }
  function unlock() {
    if (muted || document.hidden || !window.AudioContext) return;
    clearTimeout(suspend);
    if (!ctx) {
      try {
        ctx = new AudioContext();
        mix = studio(ctx);
      } catch {
        return;
      }
    }
    if (ctx.state !== 'running') ctx.resume().catch(() => {});
  }
  // Map chimes are synthesized. Wait for a departure before fetching any
  // recordings and keep each loop for later rides and changes of weather.
  const requested = new Set();
  let prepared = false,
    sky;
  function prepare(shift) {
    if (!mix || muted || document.hidden) return;
    prepared = shift;
    sky = shift?.sky;
    const weather = ambience(shift);
    const missing = clips.filter((name) => !requested.has(name) && weather[name] !== false);
    if (!missing.length) return;
    for (const name of missing) requested.add(name);
    soundBank(ctx, mix.add, missing).then((bank) => {
      // Allow a retry on the next departure after a temporary network loss.
      for (const name of missing) if (!bank[name]) requested.delete(name);
    });
  }
  function stop() {
    mix?.quiet();
    if (playing) clearInterval(timer);
    playing = false;
    updateAt = 0;
  }
  function park() {
    stop();
    clearTimeout(suspend);
    if (ctx) suspend = setTimeout(() => ctx.suspend().catch(() => {}), 80);
  }
  return {
    unlock,
    prepare,
    stop,
    park,
    effect(make) {
      unlock();
      if (!mix || muted || document.hidden) return;
      const clip = make(ctx);
      mix.effect(clip);
      if (!playing) suspend = setTimeout(() => ctx.suspend().catch(() => {}), clip.duration * 1000 + 145);
    },
    cue(notes) {
      if (!mix || muted || document.hidden) return;
      mix.cue(notes);
      if (!playing) {
        clearTimeout(suspend);
        // A map chime lasts 590 ms after the final note starts.
        suspend = setTimeout(() => ctx.suspend().catch(() => {}), 650 + 115 * notes.length);
      }
    },
    get muted() {
      return muted;
    },
    toggle() {
      muted = !muted;
      try {
        localStorage.setItem(muteKey, String(muted));
      } catch {
        /* Session only. */
      }
      if (muted) park();
      else unlock();
    },
    update(s, cam, frame, whistle) {
      if (!mix || muted || !frame) return;
      if (s.shift !== prepared || s.shift?.sky !== sky) prepare(s.shift);
      horn = whistle;
      if (!playing) {
        clearTimeout(suspend);
        timer = setInterval(queue, 25);
      }
      playing = true;
      if (ctx.currentTime < updateAt && lastOpen === s.openDoor) return;
      mix.set(perspective(s, cam, frame, models), s.openDoor);
      updateAt = ctx.currentTime + 0.025;
      lastOpen = s.openDoor;
    },
  };
}
