import * as T from 'three';
import { Sculpt } from './sculpt.js';

const enamel = 0xf5f4eb,
  ink = 0x122349,
  rail = 0xc8d1d6,
  ruby = 0xd53551;
const tau = Math.PI * 2;

// A fold on the wrap, a band around the lid and a little ume flower.
// All the food goes into one mesh, including the thermos and PET caps.
function ekiben(m, x, y, z, paper, band) {
  m.box([x, y, z + 0.026], [0.177, 0.192, 0.052], 0x432c2d, 0.009);
  m.box([x, y, z + 0.051], [0.181, 0.197, 0.018], paper, 0.006);
  m.box([x, y, z + 0.034], [0.186, 0.085, 0.064], band, 0.004);
  m.box([x + 0.094, y, z + 0.036], [0.004, 0.067, 0.035], enamel);
  for (let i = 0; i < 5; i++) {
    const a = (tau * i) / 5;
    m.shell(
      [x + 0.097, y + Math.sin(a) * 0.01, z + 0.036 + Math.cos(a) * 0.01],
      [0.0016, 0.0058, 0.0058],
      ruby,
    );
  }
  m.shell([x + 0.098, y, z + 0.036], [0.002, 0.006, 0.006], 0xfcb730);
}

function drink(m, x, y, z, tint, label, soda) {
  const r = 0.034;
  const shape = (h, radius, shade = 1) => [z + h, x, y, radius, radius, shade];
  m.loft(
    [
      shape(0, 0.028, 0.51),
      shape(0.009, r),
      shape(0.137, r),
      shape(0.155, 0.031),
      shape(0.17, 0.017),
      shape(0.189, 0.017),
    ],
    12,
    tint,
  );
  m.loft([shape(0.019, 0.0344), shape(0.129, 0.0344)], 12, label);
  m.loft([shape(0.037, 0.035), shape(0.047, 0.035)], 12, 0xffdb71);
  m.loft([shape(0.114, 0.035), shape(0.121, 0.035)], 12, enamel);
  m.loft(
    [shape(0.181, 0.02), shape(0.197, 0.02), shape(0.198, 0.018), shape(0.198, 0.0001)],
    12,
    soda ? ruby : enamel,
  );
  m.shell([x + 0.035, y, z + 0.08], [0.002, 0.016, 0.023], enamel);
  m.shell([x + 0.036, y, z + 0.08], [0.002, 0.011, 0.017], soda ? 0xfb9044 : 0x719522);
}

function stainless(m, x, y, h, z0) {
  m.loft(
    [
      [z0, x, y, 0.009, 0.009],
      [h, x, y, 0.009, 0.009],
      [h, x, y, 0, 0],
    ],
    10,
    rail,
  );
}

function trolley() {
  const m = new Sculpt();
  m.box([0, 0, 0.102], [0.712, 0.447, 0.055], ink, 0.018);
  m.box([0, 0, 0.461], [0.68, 0.43, 0.687], 0x304477, 0.022);
  for (const k of [-1, 1]) {
    for (const j of [-1, 1]) {
      m.box([0.276 * k, j * 0.166, 0.065], [0.057, 0.064, 0.047], rail, 0.006);
      stainless(m, k * 0.347, j * 0.214, 0.84, 0.115);
      stainless(m, k * 0.38, j * 0.178, 0.899, 0.712);
      m.box([k * 0.367, j * 0.178, 0.716], [0.044, 0.022, 0.044], rail, 0.009);
    }
    m.box([0.38 * k, 0, 0.905], [0.028, 0.378, 0.025], rail, 0.01);
    m.box([0.38 * k, 0, 0.905], [0.031, 0.245, 0.031], ink, 0.013);
    m.box([0, 0.219 * k, 0.418], [0.644, 0.016, 0.511], enamel, 0.006);
    m.box([0, 0.229 * k, 0.399], [0.636, 0.007, 0.046], 0xe99a0e);
    m.box([0, 0.229 * k, 0.254], [0.636, 0.007, 0.239], ink, 0.004);
  }
  // Sandwich drawers. Each shelf is individually stocked and has a
  // raised steel lip along the aisle edge.
  for (let j = 0; j < 3; j++) {
    const z = 0.126 + j * 0.222;
    m.box([0.34, 0, z + 0.104], [0.025, 0.411, 0.213], 0x0b1426, 0.004);
    m.box([0.022, 0, z], [0.714, 0.445, 0.022], rail, 0.006);
    m.box([0.38, 0, z + 0.009], [0.014, 0.434, 0.019], ink, 0.005);
    m.box([0.388, 0, z + 0.009], [0.006, 0.38, 0.005], 0xffb819);
    for (const k of [-1, 1])
      for (let i = 0; i < 3; i++) {
        const c = [0xd0303b, 0xffb628, 0x428470, 0x416db7, 0xe6829d, 0xe2d493];
        const n = (2 * j + i + (k + 1) * 1.5) % c.length;
        ekiben(m, 0.284, 0.102 * k, z + 0.012 + i * 0.067, c[n], c[(n + 2) % c.length]);
      }
  }
  m.box([0, 0, 0.795], [0.719, 0.465, 0.031], enamel, 0.014);
  m.box([0, 0, 0.814], [0.678, 0.423, 0.009], ink, 0.004);
  // Three groups of bottled drinks, stacks of coffee cups and a pair
  // of insulated flasks.
  for (let i = 0; i < 3; i++)
    for (let j = 0; j < 5; j++) {
      const tea = j < 2;
      drink(
        m,
        0.293 - i * 0.079,
        (j - 2) * 0.078,
        0.82,
        tea ? 0x875221 : 0xf8932a,
        tea ? 0x2c834a : j < 4 ? 0xca4659 : 0x2c73c6,
        !tea,
      );
    }
  for (const k of [-1, 1]) {
    const y = k * 0.095;
    for (let i = 0; i < 6; i++) {
      const z = 0.819 + i * 0.011;
      m.loft(
        [
          [z, 0.018, y, 0.032, 0.032],
          [z + 0.084, 0.018, y, 0.044, 0.044],
          [z + 0.087, 0.018, y, 0.045, 0.045],
          [z + 0.088, 0.018, y, 0.041, 0.041],
        ],
        20,
        enamel,
      );
      if (!i)
        m.loft(
          [
            [z + 0.021, 0.018, y, 0.036, 0.036],
            [z + 0.056, 0.018, y, 0.041, 0.041],
          ],
          20,
          ink,
        );
    }
    m.loft(
      [
        [0.819, -0.193, y, 0.066, 0.066],
        [0.83, -0.193, y, 0.073, 0.073],
        [0.963, -0.193, y, 0.073, 0.073],
        [0.99, -0.193, y, 0.049, 0.049],
      ],
      24,
      rail,
    );
    const cap = k === 1 ? ruby : ink;
    m.loft(
      [
        [0.989, -0.193, y, 0.055, 0.055],
        [1.021, -0.193, y, 0.054, 0.054],
        [1.025, -0.193, y, 0.001, 0.001],
      ],
      24,
      cap,
    );
    m.box([-0.269, y, 0.931], [0.048, 0.033, 0.127], cap, 0.012);
    m.box([-0.243, y, 0.994], [0.09, 0.031, 0.041], cap, 0.012);
    m.box([-0.134, y, 0.99], [0.064, 0.036, 0.02], cap, 0.009);
  }
  for (const k of [-1, 1]) {
    m.box([k * 0.346, 0, 0.856], [0.013, 0.436, 0.011], rail, 0.004);
    m.box([0, k * 0.215, 0.856], [0.699, 0.013, 0.011], rail, 0.004);
  }
  return m.finish();
}

function rig(scene, trash) {
  const group = new T.Group();
  group.rotation.x = -Math.PI / 2;
  group.name = 'Max lift';
  scene.add(group);
  const metallic = new T.MeshStandardMaterial({
    vertexColors: true,
    roughness: 0.32,
    metalness: 0.242,
    side: T.DoubleSide,
  });
  trash.add(metallic);
  function part(geo, parent = group, material = metallic) {
    const o = new T.Mesh(geo, material);
    o.receiveShadow = o.castShadow = material === metallic;
    trash.add(material);
    trash.add(geo);
    parent.add(o);
    return o;
  }
  const carrier = new Sculpt();
  carrier.box([-0.721, 0, -0.026], [1.413, 0.574, 0.051], rail, 0.009);
  for (let i = 0; i < 15; i++) carrier.box([-0.038 - i * 0.095, 0, -0.001], [0.018, 0.549, 0.003], 0x556074);
  carrier.box([-0.023, 0, -0.019], [0.03, 0.568, 0.019], 0xffab25);
  for (const k of [-1, 1]) {
    carrier.box([-0.721, k * 0.271, 0.014], [1.397, 0.035, 0.034], 0x606983, 0.008);
    for (const d of [-0.61, -1.237]) {
      carrier.box([d, k * 0.274, 0.502], [0.074, 0.039, 1.024], rail, 0.008);
      carrier.box([d, k * 0.272, 0.501], [0.061, 0.048, 0.97], ink, 0.007);
    }
  }
  const platform = part(carrier.finish());
  platform.name = 'Cart platform';
  const cart = part(trolley(), platform);
  cart.name = 'Bento trolley';
  // Bake a soft contact patch onto the floor under the wheels. The
  // overhead light in the vestibule is much wider than a wheel.
  const patch = new T.PlaneGeometry(1.086, 0.868, 18, 16);
  const points = patch.attributes.position,
    inked = [];
  for (let i = 0; i < points.count; i++) {
    const x = Math.abs(points.getX(i)),
      y = Math.abs(points.getY(i));
    const soft = 1 - smootherstep(Math.hypot(Math.max(x - 0.239, 0), Math.max(y - 0.09, 0)), 0, 0.302);
    const dark = 1 - smootherstep(Math.hypot(x - 0.276, y - 0.166), 0, 0.12);
    inked.push(0, 0, 0, 0.43 * soft + 0.39 * dark);
  }
  patch.setAttribute('color', new T.Float32BufferAttribute(inked, 4));
  const contact = part(
    patch,
    cart,
    new T.MeshBasicMaterial({ transparent: true, depthWrite: false, vertexColors: true }),
  );
  contact.position.z = 0.006;
  const tire = new Sculpt();
  tire.loft(
    [
      [-0.026, 0, 0, 0.002, 0.002],
      [-0.026, 0, 0, 0.032, 0.032],
      [-0.019, 0, 0, 0.037, 0.037],
      [0.019, 0, 0, 0.037, 0.037],
      [0.026, 0, 0, 0.032, 0.032],
      [0.026, 0, 0, 0.002, 0.002],
    ],
    16,
    0x20212a,
  );
  for (const k of [-1, 1]) {
    tire.shell([0, 0, k * 0.026], [0.018, 0.018, 0.006], rail);
    tire.box([0.009, 0, k * 0.027], [0.019, 0.005, 0.009], ink);
  }
  const wheel = tire.finish(),
    wheels = [];
  for (const k of [-1, 1])
    for (const j of [-1, 1]) {
      const w = part(wheel, cart);
      w.position.set(k * 0.276, j * 0.166, 0.037);
      w.rotation.x = Math.PI / 2;
      wheels.push(w);
    }
  // Two concertina guards fold against the runners behind the cutaway.
  const grille = new Sculpt();
  for (let i = 0; i < 3; i++) grille.box([0, 0.013 + i * 0.087, 0.539], [0.009, 0.008, 1.05], rail, 0.003);
  for (const h of [0.033, 1.057]) grille.box([0, 0.143, h], [0.021, 0.28, 0.028], ink, 0.007);
  grille.box([0, 0.276, 0.539], [0.018, 0.015, 1.05], ink, 0.005);
  grille.box([0.009, 0.276, 0.799], [0.004, 0.013, 0.368], 0xffbf31);
  const guard = grille.finish();
  const gates = [-1, 1].map((k) => {
    const leaf = part(guard);
    leaf.position.set(-0.03, k * 0.284, 1.27);
    leaf.name = 'Cart gate';
    return leaf;
  });
  const dots = new Sculpt();
  for (let i = 0; i < 3; i++) {
    for (const k of [-1, 1])
      dots.box([0.065, k * (0.012 + i * 0.023), 0.031 - i * 0.023], [0.009, 0.023, 0.019], 0xffffff);
  }
  const light = new T.MeshBasicMaterial({ color: 0x7af6ba });
  const bulbs = part(dots.finish(), group, light);
  bulbs.position.z = 3.459;
  return { group, cart, platform, gates, bulbs, wheels, contact };
}

const { smootherstep } = T.MathUtils;
export function cartLift(scene, trash) {
  let parts, lastMotion, lastStop;
  const hitbox = new T.Box3();
  return {
    position(room, t) {
      if (!room?.lift) {
        if (!parts?.group.visible) return false;
        parts.group.visible = false;
        lastStop = null;
        return true;
      }
      if (lastMotion === t && room === lastStop) return false;
      lastMotion = t;
      lastStop = room;
      parts ??= rig(scene, trash);
      const { group, platform, cart, gates, bulbs, wheels, contact } = parts;
      const { x, boarding, lower, upper } = room.lift;
      group.position.x = x;
      group.visible = true;
      // Roll in, close the gates, travel upstairs. Visit the saloon
      // below before opening the gates and rolling back to the shop.
      const roll = smootherstep(t, 0, 0.42) - smootherstep(t, 2.48, 3);
      const closed = smootherstep(t, 0.42, 0.58) - smootherstep(t, 2.28, 2.48);
      const z =
        boarding +
        (upper - boarding) * smootherstep(t, 0.58, 1) +
        (lower - upper) * smootherstep(t, 1, 2) +
        (boarding - lower) * smootherstep(t, 2, 2.28);
      platform.position.z = z;
      cart.position.x = 0.493 - 1.008 * roll;
      contact.scale.y = 1 - 0.298 * roll;
      for (const wheel of wheels) wheel.rotation.z = (1.008 * roll) / 0.037;
      for (const [index, gate] of gates.entries()) {
        gate.scale.y = (index === 1 ? -1 : 1) * (0.039 + 0.961 * closed);
        gate.position.z = boarding;
      }
      const rising = t < 1 || t > 2;
      bulbs.material.color.setHex(Number.isInteger(t) ? 0x7af6ba : 0xffb72b);
      bulbs.scale.z = rising ? 1 : -1;
      const d = x + cart.position.x;
      hitbox.min.set(d - 0.469, z - 0.043, -0.319);
      hitbox.max.set(d + 0.471, z + 1.091, 0.319);
      return true;
    },
    follow() {
      const floor = parts.platform.position.z;
      return { floor, near: parts.cart.position.x };
    },
    hit(ray) {
      return parts?.group.visible && ray.intersectsBox(hitbox);
    },
  };
}

// Small, original two-note arrival signal. It is played when a landing
// is reached, so it stays in sync even when the tab was hidden mid-ride.
const recordings = new WeakMap();
export function liftChime(ctx) {
  if (recordings.has(ctx)) return recordings.get(ctx);
  const rate = ctx.sampleRate;
  const clip = ctx.createBuffer(1, Math.ceil(rate * 0.86), rate),
    samples = clip.getChannelData(0);
  for (const [start, f] of [
    [0, 1174.66],
    [0.139, 880],
  ]) {
    for (let i = Math.ceil(rate * start); i < samples.length; i++) {
      const t = i / rate - start,
        a = tau * f * t;
      samples[i] +=
        (Math.sin(a) + 0.2 * Math.sin(2.014 * a)) * Math.min(t * 551, 1) * 0.104 * Math.exp(-6.28 * t);
    }
  }
  recordings.set(ctx, clip);
  return clip;
}
