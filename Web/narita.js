import * as T from 'three';
import { Sculpt } from './sculpt.js';

export function naritaTour(cars) {
  const { luggage } = cars[0];
  return {
    title: 'Inside',
    icon: 'coach',
    label: 'Move along the Narita Express',
    unit: 'Row',
    luggage,
    choices: [false, false, false],
    motion: {
      id: 'bags',
      icon: 'bags',
      title: 'Stow bag',
      back: 'Pick up',
      duration: 1.19,
      shortcut: 'Bags',
      everyRow: true,
      target: 0,
    },
    path(car, mode) {
      if (mode === 'bags')
        return {
          car: 0,
          mode,
          title: 'Luggage',
          label: 'Choose a suitcase',
          unit: 'Bag',
          count: 3,
          hasMotion: true,
          start: luggage.x - 0.241,
          distance: 0,
          side: -0.548,
          yaw: -1.346,
          eye: 2.168,
          tilt: -0.604,
        };
      const { offset, rows, span, pitch, start, style } = cars[car];
      const first = style ? start : span - start - (rows - 1) * pitch;
      return {
        car,
        title: style ? 'Inside' : 'Green Car',
        start: -offset - first + 0.361,
        count: rows,
        distance: -(rows - 1) * pitch,
        eye: 2.512,
        side: 0,
        tilt: -0.185,
        yaw: Math.PI - 0.148,
      };
    },
  };
}

const rubber = 0x262530,
  silver = 0xbabdc4;
function shell(w, d, h, paint, rim, flutes, index) {
  const s = new Sculpt();
  const z = h * 0.5 + 0.027;
  const lid = d * 0.5;
  s.box([0, 0, z], [w - 0.012, d - 0.023, h - 0.073], rubber, 0.02);
  for (const k of [-1, 1]) {
    // Twin moulded cases meet at a wrap-around zipper. Wheels sit in
    // individual hard corner caps. A strap loops across the short side.
    s.box([0, k * (d + 0.014) * 0.25, z], [w, d * 0.5 - 0.007, h - 0.054], paint, 0.033);
    s.box([0, k * 0.024, z], [w + 0.002, 0.009, h - 0.053], rim, 0.004);
    s.box([k * (w * 0.5 - 0.016), 0, z], [0.048, 0.032, 0.146], rim, 0.009);
    s.box([k * (w * 0.5 + 0.005), 0, z], [0.017, 0.021, 0.124], rubber, 0.007);
    for (const t of [-1, 1]) {
      const x = k * (w * 0.5 - 0.037),
        y = t * (lid - 0.037);
      s.box([x, y, 0.068], [0.063, 0.067, 0.056], rubber, 0.014);
      for (const off of [-1, 1]) s.shell([x + off * 0.013, y, 0.028], [0.011, 0.029, 0.028], rubber, 0, 10);
      s.shell([x + 0.02 * k, y, 0.028], [0.006, 0.012, 0.012], silver);
    }
  }
  for (let i = 0; i < flutes; i++) {
    const x = (i / (flutes - 1) - 0.5) * (w - 0.106);
    for (const k of [-1, 1]) s.box([x, k * lid, z], [0.017, 0.017, h - 0.149], paint, 0.008);
  }
  s.box([0, 0, h + 0.006], [0.118, 0.028, 0.021], rubber, 0.009);
  for (const k of [-1, 1]) s.box([0.052 * k, 0, h + 0.001], [0.021, 0.031, 0.029], silver, 0.005);
  // A contrasting paper baggage tag and one, two or three little
  // windows on the metal badge, also readable without colour.
  s.box([-0.034, 0.049, h - 0.041], [0.011, 0.114, 0.115], rubber, 0.003);
  s.box([-0.034, 0.089, h - 0.036], [0.073, 0.009, 0.119], 0xfffaf3, 0.003);
  for (let i = 0; i < 10; i++)
    s.box([-0.06 + 0.006 * i, 0.095, h - 0.067], [i % 3 ? 0.002 : 0.005, 0.004, 0.031], rubber);
  s.box([0, lid + 0.013, h - 0.117], [0.091, 0.008, 0.043], rim, 0.003);
  for (let i = 0; i <= index; i++)
    s.box([0.024 * (i - 0.5 * index), lid + 0.019, h - 0.117], [0.013, 0.004, 0.019], silver);
  return s.finish();
}
function handle() {
  const s = new Sculpt();
  for (const side of [-1, 1]) {
    s.box([0.065 * side, 0, -0.162], [0.016, 0.021, 0.326], silver, 0.006);
    s.box([0.065 * side, 0, -0.013], [0.022, 0.028, 0.042], rubber, 0.008);
  }
  s.box([0, 0, 0], [0.154, 0.029, 0.027], rubber, 0.012);
  s.box([0, 0, 0.012], [0.043, 0.019, 0.008], silver, 0.003);
  return s.finish();
}

export function suitcaseService(scene, trash, tour) {
  const { x, y, shelf, floor } = tour.luggage;
  const mat = new T.MeshStandardMaterial({
    vertexColors: true,
    side: T.DoubleSide,
    roughness: 0.361,
    metalness: 0.189,
  });
  const grip = handle();
  trash.add(mat);
  const cases = [
    [0.309, 0.371, 0.568, 0xe64533, 0x642431, 6],
    [0.318, 0.388, 0.617, 0x0b8287, 0x284d5c, 5],
    [0.296, 0.361, 0.489, 0xf8ad14, 0x764625, 4],
  ];
  const luggage = cases.map(([w, d, h, paint, rim, flutes], i) => {
    const bag = new T.Mesh(shell(w, d, h, paint, rim, flutes, i), mat);
    const pull = new T.Mesh(grip, mat);
    bag.rotation.x = -Math.PI / 2;
    bag.name = 'Airport suitcase ' + (i + 1);
    pull.name = 'Luggage handle ' + (i + 1);
    pull.userData.bag = bag.userData.bag = i;
    bag.add(pull);
    scene.add(bag);
    return { bag, pull, d, h };
  });
  // Hit test only on release. Use the exact projected shape, even if a
  // child has turned the camera, zoomed in or stopped midway through a lift.
  function pick(camera, point) {
    const ray = new T.Raycaster();
    ray.setFromCamera(point, camera);
    const items = luggage.map(({ bag }) => bag).filter((bag) => bag.visible);
    return ray.intersectObjects(items, true)[0]?.object.userData.bag;
  }
  function move(current, motion) {
    for (const [i, { bag, pull, d, h }] of luggage.entries()) {
      // Finish stowing the previous bag before starting a new one.
      const t = i === current ? motion : Number(tour.choices[i]);
      bag.visible = i === current || t > 0;
      if (!bag.visible) continue;
      // Retract, lift, line up in the aisle, push back and set down.
      const go = (a, b) => T.MathUtils.smoothstep(t, a, b);
      const rise = go(0.16, 0.46);
      const slide = go(0.47, 0.88);
      bag.position.set(
        x + 0.353 * (1 - i) * go(0.21, 0.516),
        floor + (shelf - floor + 0.051) * rise - 0.047 * go(0.84, 1),
        0.157 + (y - 0.157) * slide,
      );
      bag.rotation.z = 0.125 * (1 - go(0.14, 0.5));
      pull.position.set(0, 0.5 * d - 0.053, h + 0.019 + 0.291 * (1 - go(0, 0.22)));
    }
  }
  return { move, pick };
}
