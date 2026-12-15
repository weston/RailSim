import * as T from 'three';
import { Sculpt } from './sculpt.js';

// Rail-mounted gantry for the inspection track. Train coordinates throughout.
// The bridge straddles both the flat cars and the paved lane beside them.
const lane = -4.98,
  ground = 0.035;
const amber = 0xf4aa16,
  gold = 0xdb7210,
  beam = 0x253649,
  steel = 0x657281;
const zinc = 0xabb8bf,
  black = 0x19222c,
  ivory = 0xfff5da;

function apron(m, length, bays) {
  const x = -length * 0.5;
  m.box([x, -5.54, -0.159], [length + 18, 7.893, 0.33], 0x657583);
  for (const y of [-8.84, 3.68]) {
    m.box([x, y, -0.211], [length + 18, 0.566, 0.127], steel);
    m.box([x, y, -0.104], [length + 18, 0.174, 0.172], beam);
    m.box([x, y, -0.017], [length + 18, 0.198, 0.036], zinc);
  }
  for (const y of [-2.046, -7.994]) {
    m.box([x, y, 0.011], [length + 18, 0.079, 0.01], ivory);
    m.box([x, y - 0.172, 0.011], [length + 18, 0.097, 0.01], amber);
  }
  for (let d = 0; d < length; d += 4.6) {
    m.box([-d, -5.46, 0.007], [0.013, 7.559, 0.0016], beam);
    m.box([-d, -2.657, 0.011], [2.3, 0.052, 0.008], ivory);
    m.box([-d, -7.344, 0.011], [2.3, 0.052, 0.008], ivory);
  }
  for (const { center, length, width } of bays)
    for (const k of [-1, 1])
      for (const j of [-1, 1]) {
        const x = center + k * (length * 0.5 + 0.061),
          y = lane + j * (width * 0.5 + 0.118);
        m.box([x - k * 0.319, y, 0.017], [0.694, 0.072, 0.012], amber);
        m.box([x, y - j * 0.318, 0.017], [0.072, 0.563, 0.012], amber);
        m.box([x - k * 0.208, y - j * 0.217, 0.021], [0.206, 0.191, 0.028], black);
      }
}

// Wheel and brake drum, axis transverse to the rails.
function drum(m, x, y, z, r, w, color) {
  m.loft(
    [
      [-w / 2, x, z, 0.002, 0.002],
      [-w / 2, x, z, r, r],
      [w / 2, x, z, r, r],
      [w / 2, x, z, 0.002, 0.002],
    ],
    18,
    color,
    0,
    (p) => {
      const a = p[1];
      p[1] = y - p[2];
      p[2] = a;
    },
  );
}
function bridge(m) {
  for (const k of [-1, 1]) {
    const girder = k * 3.17;
    for (const y of [-8.84, 3.68]) {
      const foot = k * 6.94,
        span = foot - girder,
        angle = Math.atan2(-span, 7.9);
      for (const j of [-1, 1]) {
        const x = foot + j * 0.599;
        drum(m, x, y, 0.264, 0.265, 0.332, beam);
        drum(m, x, y, 0.264, 0.173, 0.41, steel);
        drum(m, x, y, 0.264, 0.083, 0.438, black);
        m.box([x, y, 0.612], [0.602, 0.533, 0.315], gold, 0.041);
      }
      m.box([foot, y, 0.918], [2.349, 0.58, 0.392], amber, 0.05);
      for (let j = -4; j <= 4; j++) m.box([foot + 0.23 * j, y, 0.918], [0.106, 0.584, 0.392], beam, 0, -0.47);
      m.box([foot, y, 1.21], [1.347, 0.783, 0.226], steel);
      m.box([foot - span * 0.5, y, 5.177], [0.586, 0.548, Math.hypot(span, 7.9)], amber, 0.053, angle);
      m.box(
        [foot - span * 0.5, y - 0.282, 5.177],
        [0.338, 0.024, Math.hypot(span, 7.9) - 0.374],
        gold,
        0,
        angle,
      );
      for (let j = 0; j < 8; j++) {
        const t = (j + 0.5) / 8;
        m.box([foot - span * t, y, 1.227 + t * 7.9], [0.652, 0.584, 0.062], amber, 0.009, angle);
      }
      m.box([girder, y, 8.94], [1.236, 0.916, 0.378], gold, 0.062);
    }
    m.box([girder, -2.58, 9.462], [0.466, 14.652, 0.763], amber, 0.038);
    for (const z of [9.162, 9.767]) m.box([girder, -2.58, z], [0.536, 14.694, 0.07], gold);
    for (let i = 0; i <= 19; i++) m.box([girder, -9.734 + i * 0.757, 9.459], [0.516, 0.048, 0.562], gold);
    m.box([girder, -2.58, 9.886], [0.127, 14.644, 0.098], beam);
    m.box([girder + k * 0.67, -2.58, 9.104], [0.797, 14.639, 0.113], steel);
    for (const z of [9.648, 10.146]) m.box([girder + k * 1.027, -2.58, z], [0.045, 14.674, 0.046], ivory);
    for (let i = 0; i <= 12; i++)
      m.box([girder + k * 1.027, -9.846 + i * 1.209, 9.655], [0.052, 0.046, 1.084], ivory);
  }
  for (const y of [-8.84, 3.68]) {
    m.box([0, y, 9.499], [6.24, 0.514, 0.694], amber, 0.043);
    m.box([0, y, 9.287], [6.26, 0.55, 0.052], gold);
    for (const k of [-1, 1]) {
      m.box([k * 2.713, y, 9.515], [0.348, 0.533, 0.709], beam, 0, -0.37);
      m.box([k * 2.275, y, 9.515], [0.19, 0.533, 0.709], beam, 0, -0.37);
      m.box([k * 2.371, y, 8.98], [0.54, 0.416, 0.293], steel, 0.027);
      m.box([k * 2.371, y, 8.829], [0.482, 0.373, 0.061], ivory, 0.014);
    }
  }
  // Glazed control cabin, walkway and access ladder on the far side.
  m.box([-3.535, 1.133, 7.771], [1.779, 2.027, 2.479], ivory, 0.107);
  m.box([-3.535, 1.133, 7.944], [1.788, 2.045, 1.417], beam, 0.076);
  m.box([-3.535, 1.133, 7.944], [1.807, 2.067, 1.254], 0x255060, 0.123);
  m.box([-3.535, 1.133, 7.944], [1.858, 0.057, 1.337], steel);
  m.box([-3.535, 1.133, 7.944], [0.058, 2.121, 1.337], steel);
  for (const z of [6.717, 8.891]) m.box([-3.535, 1.133, z], [1.877, 2.128, 0.233], amber, 0.059);
  for (const k of [-1, 1]) m.box([-4.317 + k * 0.271, 3.617, 4.512], [0.061, 0.063, 9.25], zinc);
  for (let j = 0; j <= 27; j++) m.box([-4.317, 3.617, 0.197 + j * 0.32], [0.549, 0.047, 0.042], zinc);
}

function trolley(m) {
  for (const k of [-1, 1]) {
    m.box([k * 3.176, 0, 10.157], [0.507, 3.269, 0.345], steel, 0.051);
    m.box([0, k * 1.063, 10.458], [6.965, 0.468, 0.522], beam, 0.047);
    for (const j of [-1, 1]) {
      const x = k * 1.581,
        y = j * 0.679;
      drum(m, x, y, 10.867, 0.31, 0.6, steel);
      for (let i = -3; i <= 3; i++) drum(m, x, y + 0.08 * i, 10.867, 0.328, 0.04, black);
    }
    m.box([k * 2.68, 0, 10.977], [0.631, 1.58, 0.832], amber, 0.082);
    for (let i = -4; i <= 4; i++) m.box([k * 2.68 + i * 0.059, 0, 10.977], [0.026, 1.586, 0.437], steel);
    m.box([k * 3.176, 0, 10.571], [0.317, 0.389, 0.346], gold, 0.081);
  }
  m.box([0, 0, 10.994], [1.844, 1.933, 1.254], amber, 0.081);
  m.box([0, 0, 11.595], [1.94, 2.001, 0.15], ivory, 0.045);
  for (let i = 0; i < 5; i++) m.box([0, 0, 10.748 + i * 0.103], [1.195, 1.955, 0.057], beam);
}

function spreader(m, len, width) {
  m.box([0, 0, 0.371], [Math.min(len - 0.118, 3.927), 1.635, 0.359], gold, 0.048);
  for (const k of [-1, 1]) {
    const x = (len * 0.5 - 0.084) * k;
    m.box([x, 0, 0.17], [0.276, width, 0.284], amber, 0.045);
    m.box([0, k * 0.604, 0.271], [len - 0.128, 0.337, 0.28], amber, 0.05);
    m.box([0, k * 0.604, 0.233], [len - 0.332, 0.362, 0.105], beam, 0.017);
    for (let j = -2; j <= 2; j++)
      m.box([j * 0.326, k * 0.828, 0.368], [0.147, 0.046, 0.343], black, 0, 0.412);
    for (const j of [-1, 1]) {
      const y = j * (width * 0.5 - 0.09);
      m.box([x, y, 0.088], [0.243, 0.193, 0.176], steel, 0.036);
      m.box([x, y, 0.239], [0.255, 0.225, 0.124], amber, 0.017);
      m.box([x, y, 0.329], [0.115, 0.094, 0.069], 0xfa4417, 0.031);
      m.box([x - k * 0.216, y, 0.178], [0.333, 0.185, 0.11], black, 0.034);
      m.box([k * 1.581, j * 0.679, 0.607], [0.421, 0.324, 0.264], steel, 0.048);
      drum(m, k * 1.581, j * 0.679, 0.673, 0.178, 0.366, beam);
      drum(m, k * 1.581, j * 0.679, 0.673, 0.099, 0.394, zinc);
    }
  }
}

// A single reversible path keeps the four top fittings in contact throughout
// the carry. The spreader always returns above the next box before travelling.
export function transfer(t, deck, height) {
  const p = (a, b) => T.MathUtils.smootherstep(t, a, b);
  const across = lane * p(0.371, 0.604);
  const clearance = 6.973 - height;
  const floor = deck + (clearance - deck) * p(0.166, 0.368) - (clearance - ground) * p(0.61, 0.852);
  const clamp =
    floor + height + (5.702 - deck - height) * (1 - p(0, 0.149)) + (5.702 - ground - height) * p(0.866, 1);
  return { across, floor, clamp };
}

export function cargoYard(track, trash, length, bays) {
  const root = new T.Group();
  track.add(root);
  const enamel = new T.MeshStandardMaterial({ vertexColors: true, metalness: 0.267, roughness: 0.443 });
  trash.add(enamel);
  function part(build, parent = root) {
    const m = new Sculpt();
    build(m);
    const mesh = new T.Mesh(m.finish(), enamel);
    mesh.castShadow = mesh.receiveShadow = true;
    parent.add(mesh);
    return mesh;
  }
  part((m) => apron(m, length, bays)).castShadow = false;
  const crane = part(bridge);
  const cart = part(trolley, crane);
  const lamp = new T.PointLight(0xfff5e1, 0, 15);
  lamp.position.set(0, -8.166, 8.794);
  crane.add(lamp);
  const panel = part((m) => {
    for (const k of [-1, 1]) {
      for (const y of [-8.84, 3.68]) m.box([k * 2.371, y, 8.795], [0.482, 0.373, 0.049], ivory, 0.014);
      m.box([k * 2.686, -9.136, 9.611], [0.136, 0.086, 0.144], 0xff792a, 0.039);
    }
    m.box([-3.535, 1.133, 7.944], [1.811, 2.073, 1.254], 0xffd791, 0.123);
  }, crane);
  panel.castShadow = false;
  panel.material = new T.MeshBasicMaterial({ vertexColors: true });
  trash.add(panel.material);
  const ropes = part((m) => {
    for (const k of [-1, 1])
      for (const j of [-1, 1])
        for (const sign of [-1, 1]) {
          m.box([k * 1.581 + sign * 0.139, j * 0.679, 0.5], [0.029, 0.029, 1], black);
        }
  }, cart);
  const frame = part((m) => spreader(m, bays[0].length, bays[0].width), cart);
  frame.name = 'Spreader';
  let prior = -1,
    last = -1;
  const ray = new T.Raycaster(),
    range = new T.Box3(),
    hit = new T.Vector3();
  return {
    pose(yard, dark) {
      lamp.intensity = dark ? 179 : 0;
      panel.visible = dark;
      if (prior === (yard?.i ?? -1) && (!yard || last === yard.time)) return false;
      root.visible = !!yard;
      prior = yard?.i ?? -1;
      last = yard?.time ?? 0;
      for (const [i, bay] of bays.entries()) {
        const t = i === prior ? last : Number(!!yard?.off.has(i));
        const { across, floor, clamp } = transfer(t, bay.deck, bay.height);
        bay.node.position.set(bay.x, across, floor);
        bay.node.updateMatrix();
        if (i !== prior) continue;
        crane.position.x = bay.center;
        cart.position.y = across;
        frame.position.z = clamp;
        ropes.position.z = clamp + 0.668;
        ropes.scale.z = 10.879 - ropes.position.z;
      }
      return true;
    },
    pick(camera, px, py) {
      ray.setFromCamera({ x: px, y: py }, camera);
      ray.ray.applyMatrix4(new T.Matrix4().copy(track.matrixWorld).invert());
      let nearest = Infinity,
        touched = -1;
      for (const [i, b] of bays.entries()) {
        const { y, z } = b.node.position,
          half = b.length * 0.5,
          side = b.width * 0.5;
        range.min.set(b.center - half, y - side, z);
        range.max.set(b.center + half, y + side, z + b.height);
        if (ray.ray.intersectBox(range, hit)) {
          const d = hit.distanceToSquared(ray.ray.origin);
          if (d < nearest) {
            nearest = d;
            touched = i;
          }
        }
      }
      return touched;
    },
  };
}
