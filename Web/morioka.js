import * as T from 'three';

// Create only the two facing cars. Their shorter track shares the
// inspection renderer, contact shadows, rails and environment.
export function joiningDisplay(core, track, stock, pieces) {
  const data = core.showJoining();
  const root = new T.Group();
  const nodes = [];
  for (const car of data.cars) {
    const piece = pieces(car);
    const tip = new T.Group();
    const shell = piece(car.body);
    const left = piece(car.left);
    const right = piece(car.right);
    const head = piece(car.head);
    head.name = 'Coupler face';
    root.add(tip, shell);
    tip.add(left, right, head);
    stock.contact(shell, car.span);
    nodes.push(tip, shell, left, right, head);
    const wheel = piece(car.wheel);
    for (let i = 0; i < 4; i++) {
      const axle = i ? wheel.clone() : wheel;
      nodes.push(axle);
      shell.add(axle);
    }
  }
  for (const node of nodes) node.matrixAutoUpdate = false;
  root.visible = false;
  track.add(root);
  let last, gap;
  function set(time) {
    if (time !== last) {
      const frames = core.joiningFrames(time);
      gap = frames.at(-1);
      for (const [i, node] of nodes.entries()) {
        node.matrix.fromArray(frames, 16 * i);
        node.matrixWorldNeedsUpdate = true;
      }
      last = time;
    }
    return gap;
  }
  return { root, set, seconds: data.seconds };
}

// Short, original impacts for the contact and the latch. A damped
// second strike and the two sides of a pressure release share the same
// mixer and mute setting as the train. Scrubbing never triggers audio.
function fittingSound(latched) {
  const buffers = new WeakMap();
  return (ctx) => {
    if (buffers.has(ctx)) return buffers.get(ctx);
    const rate = ctx.sampleRate;
    const buffer = ctx.createBuffer(2, Math.round(rate * 0.654), rate);
    for (let ear = 0; ear < 2; ear++) {
      const samples = buffer.getChannelData(ear);
      let seed = 129 + ear,
        slow = 0,
        fast = 0;
      for (let i = 0; i < samples.length; i++) {
        seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
        const n = seed / 2147483648 - 1;
        slow += (n - slow) * Math.min(1, 3500 / rate);
        fast += (n - fast) * Math.min(1, 18800 / rate);
        const hiss = fast - slow;
        const t = i / rate;
        const strike = (x, hz, decay) =>
          x <= 0 ? 0 : Math.sin(2 * Math.PI * hz * x) * Math.exp(-x * decay) * Math.min(x * 800, 1);
        const close = t - 0.092 - ear * 0.00021;
        if (latched) {
          samples[i] =
            0.198 * strike(t, 92, 21) +
            0.126 * strike(t, 456, 29) +
            0.056 * strike(t, 1291, 16) +
            0.038 * strike(t, 2241, 38) +
            0.097 * strike(close, 208, 24) +
            0.074 * strike(close, 975, 32) +
            0.41 * hiss * (Math.exp(-t * 89) + (close > 0 ? Math.exp(-close * 168) : 0));
        } else {
          const vent = Math.min(t * 96, 1) * Math.exp(-t * 8.1);
          samples[i] =
            0.045 * strike(t, 392, 38) +
            0.037 * strike(t, 683, 54) +
            0.212 * vent * hiss +
            0.048 * strike(t - 0.232, 238, 30);
        }
        samples[i] *= Math.min((buffer.length - i) / (rate * 0.05), 1);
      }
    }
    buffers.set(ctx, buffer);
    return buffer;
  };
}
export const releaseAir = fittingSound(false);
export const lockCoupler = fittingSound(true);
