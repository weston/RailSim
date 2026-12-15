import * as T from 'three';

// The lounge pianos. Anchor the keys in the same frame as the
// fallboard. Outside the inspection studio they are part of the car.
export function upright(scene, car, trash, invalidate) {
  const { d, side, height, pitch } = car.piano;
  const ray = new T.Raycaster();
  const indices = [];
  const rows = [];
  const pressed = new Map();
  let live = false;
  for (const ebony of [false, true]) {
    const geom = ebony
      ? new T.BoxGeometry(0.092, 0.016, 0.0126)
      : new T.BoxGeometry(0.15, 0.024, pitch - 0.0015);
    const mat = new T.MeshStandardMaterial({
      color: ebony ? 0x202326 : 0xeee9d9,
      roughness: 0.33,
      metalness: 0.087,
    });
    const mesh = new T.InstancedMesh(geom, mat, ebony ? 36 : 52);
    mesh.name = ebony ? 'Black keys' : 'White keys';
    const order = [];
    let note = 0;
    for (let i = 0; i < 52; i++) {
      const pair = i < 51 && i % 7 !== 1 && i % 7 !== 4;
      if (!ebony || pair) {
        const x = -car.offset - d - (ebony ? 0.029 : 0);
        const y = height + (ebony ? 0.008 : -0.012);
        const z = side - (i - 26.5 + (ebony ? 0.5 : 0)) * pitch;
        const base = new T.Matrix4().makeTranslation(x, y, z);
        const index = order.length;
        const key = note + Number(ebony);
        order.push(key);
        mesh.setMatrixAt(index, base);
        mesh.setColorAt(index, new T.Color(1, 1, 1));
        indices[key] = { mesh, index, base, ebony };
      }
      note += 1 + Number(pair);
    }
    mesh.userData.notes = order;
    rows.push(mesh);
    scene.add(mesh);
    trash.add(mesh);
    trash.add(mat);
  }
  const neutral = new T.Color(1, 1, 1);
  const tint = new T.Color();
  const matrix = new T.Matrix4();
  const white = new T.Color(0.23, 0.924, 0.663);
  const black = new T.Color(1.81, 38, 21);
  return {
    get live() {
      return live;
    },
    pick(camera, position) {
      if (!live) return;
      ray.setFromCamera(position, camera);
      const hit = ray.intersectObjects(rows, false)[0];
      return hit && hit.object.userData.notes[hit.instanceId];
    },
    strike(index) {
      if (!indices[index]) return;
      pressed.set(index, performance.now());
      invalidate();
    },
    frame(active) {
      live = active;
      const now = performance.now();
      for (const [key, at] of pressed) {
        const { mesh, index, base, ebony } = indices[key];
        const t = active ? T.MathUtils.smoothstep(now - at, 141, 397) : 1;
        matrix.copy(base);
        matrix.elements[13] -= (1 - t) * (ebony ? 0.008 : 0.011);
        mesh.setMatrixAt(index, matrix);
        mesh.setColorAt(index, tint.copy(ebony ? black : white).lerp(neutral, t));
        mesh.instanceMatrix.needsUpdate = mesh.instanceColor.needsUpdate = true;
        if (t >= 1) pressed.delete(key);
      }
      if (pressed.size) invalidate();
    },
  };
}

// Synthesize on demand. A softer sympathetic string beats against
// the fundamental, with upper partials that die away more quickly.
const tones = new WeakMap();
export function pianoNote(key) {
  return (ctx) => {
    if (!tones.has(ctx)) tones.set(ctx, new Map());
    const bank = tones.get(ctx);
    if (bank.has(key)) return bank.get(key);
    const hz = 27.5 * 2 ** (key / 12);
    const rate = ctx.sampleRate;
    const clip = ctx.createBuffer(1, Math.ceil(rate * 1.725), rate);
    const samples = clip.getChannelData(0);
    const partials = [
      [1, 0.133, 2.3],
      [1.00219, 0.082, 2.93],
      [2.0008, 0.088, 3.81],
      [3.004, 0.048, 5.62],
      [4.01, 0.024, 8.83],
      [6.031, 0.011, 12.7],
    ];
    for (const [n, level, damp] of partials) {
      if (n * hz > 0.46 * rate) break;
      const theta = (n * hz * 2 * Math.PI) / rate,
        loss = Math.exp(-damp / rate);
      const a = 2 * Math.cos(theta) * loss,
        b = loss * loss;
      let u = 0,
        v = (-level * Math.sin(theta)) / loss;
      for (let i = 0; i < samples.length; i++) {
        const w = a * u - b * v;
        samples[i] += u;
        v = u;
        u = w;
      }
    }
    for (let i = 0; i < samples.length; i++)
      samples[i] *= Math.min(1, i / (0.004 * rate), (samples.length - i) / (0.184 * rate));
    if (bank.size >= 20) bank.delete(bank.keys().next().value);
    bank.set(key, clip);
    return clip;
  };
}

// A short original phrase, also playable with the white keys in view.
const phrase = [
  [0, 2],
  [4, 1],
  [7, 1],
  [9, 3],
  [7, 1],
  [4, 2],
  [2, 2],
  [7, 3],
  [4, 1],
  [5, 1],
  [7, 1],
  [12, 2],
  [9, 2],
  [4, 2],
  [2, 2],
  [0, 4],
];
export function musicBox(keyboard, effect, refresh) {
  let next;
  function play(n) {
    keyboard.strike(n);
    effect?.(pianoNote(n));
  }
  function stop() {
    clearTimeout(next);
    next = undefined;
  }
  function beat(i) {
    if (i === phrase.length || document.hidden) {
      stop();
      refresh();
      return;
    }
    const [n, time] = phrase[i];
    play(39 + n);
    next = setTimeout(() => beat(i + 1), time * 166);
  }
  return {
    stop,
    get playing() {
      return next !== undefined;
    },
    toggle() {
      if (next) stop();
      else beat(0);
      refresh();
    },
    tap(key) {
      if (next) {
        stop();
        refresh();
      }
      play(key);
    },
  };
}
