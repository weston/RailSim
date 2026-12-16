import * as T from 'three';
import { Sculpt } from './sculpt.js';
import { roomList, roomTour } from './rooms.js';

export function imperialTour(cars) {
  const { rooms, stop } = roomList(cars);
  stop(1, 'Blue booths', 2.688, 2.606, 0, Math.PI, -0.217);
  stop(1, 'Tea kitchen', 11.854, 2.52, 0.331, 2.26, -0.35);
  stop(2, 'Saloon 330', 3.037, 2.552, 0, Math.PI, -0.163);
  stop(2, 'Window seat', 7.169, 2.361, -0.761, 0.923, -0.078);
  stop(3, 'Drawing room', 2.451, 2.744, -0.859, -2.572, -0.459);
  stop(3, 'No. 1', 6.914, 2.759, 0.856, 2.684, -0.339, { place: true });
  stop(3, 'Tea for two', 8.795, 2.308, 0, 0, -0.633, { tea: true });
  stop(3, 'Writing room', 12.482, 2.699, -0.257, -2.939, -0.331);
  stop(4, 'Saloon 340', 8.865, 2.588, 0, 0, -0.179);
  stop(4, 'Indigo seats', 11.025, 2.617, 0.115, Math.PI, -0.208);
  stop(5, 'Power room', 15.917, 2.839, -0.931, -0.599, -0.358);
  stop(5, 'Guard’s desk', 17.813, 2.575, -0.062, -1.106, -0.593);
  return roomTour('No. 1', rooms, {
    startCar: 1,
    firstNumber: 0,
    pass: 'pagoda',
    stopAt: 'tea',
    tea: ['Cherry blossom', 'Red maple', 'Snow plum'],
    serviceSet: 0,
    firstCup: 0,
  });
}

const pi = Math.PI,
  tau = 2 * pi,
  gold = 0xf3b842,
  white = 0xfdf7e7;
const glazes = [
  [0x124887, 0xe97694, 0x812445, 0x99a839],
  [0x912423, 0xe96b19, 0x6c180b, 0xa08b25],
  [0x1c655a, 0xfffbe9, 0x8c3422, 0xe4b547],
];

// A radial profile is swept from the foot, up the outer wall and
// back down the inside. Repeated profiles give a lip or a gold line.
function turn(mesh, x, y, coords, tint, count = 48) {
  mesh.loft(
    coords.map(([z, r, shade]) => [z, x, y, r, r, shade]),
    count,
    tint,
  );
}
function blossoms(mesh, x, y, z, radius, size, [ink, petal, twig, heart], set) {
  const count = 7;
  for (let i = 0; i < count; i++) {
    const a = (tau * i) / count;
    const onGlaze = (v, h, lift) => {
      const b = a + v / radius;
      return [x + Math.cos(b) * (radius + lift), y + Math.sin(b) * (radius + lift), z + h];
    };
    // Five lobes on the plum and cherry, seven points on the maple.
    for (let j = 0; j < (set === 1 ? 7 : 5); j++) {
      const axis = (set === 1 ? 0.216 + j * 0.444 : pi / 2 + (j * tau) / 5) + 0.136 * Math.cos(i);
      mesh.grid(8, 3, (row, col) => {
        const t = row / 7,
          l = (set === 1 ? 0.812 : 0.765) * size * t;
        const w = (col - 1) * size * (set === 1 ? 0.112 : 0.233) * Math.pow(Math.sin(t * pi), 0.615);
        const p = onGlaze(
          l * Math.cos(axis) - w * Math.sin(axis),
          l * Math.sin(axis) + w * Math.cos(axis),
          0.00052,
        );
        mesh.vertex(p, t < 0.2 ? twig : petal, 0, 0, 0, col === 1 ? 1 : 0.778);
      });
    }
    for (let k = 0; k < 3; k++)
      mesh.shell(
        onGlaze((k - 1) * 0.002, -0.001 * Math.abs(k - 1), 0.00083),
        [0.00143, 0.00143, 0.00143],
        heart,
      );
    mesh.shell(onGlaze((pi * radius) / count, -size * 0.35, 0.00018), [0.00249, 0.00249, 0.00357], ink);
    mesh.shell(onGlaze((pi * radius) / count, -size * 0.02, 0.00048), [0.00165, 0.00165, 0.00165], gold);
  }
}

function kyusu(set) {
  const pot = new Sculpt(),
    glaze = glazes[set],
    ink = glaze[0];
  turn(
    pot,
    0,
    0,
    [
      [0, 0.044],
      [0.005, 0.046],
      [0.009, 0.044],
      [0.012, 0.055],
      [0.022, 0.064],
      [0.034, 0.072],
      [0.04, 0.074],
      [0.045, 0.074],
      [0.087, 0.074],
      [0.095, 0.072],
      [0.104, 0.065],
      [0.116, 0.046],
      [0.122, 0.045],
      [0.122, 0.001],
    ],
    white,
    60,
  );
  const belt = (h, r, tint, w = 0.002) =>
    turn(
      pot,
      0,
      0,
      [
        [h, r],
        [h + w, r],
      ],
      tint,
      60,
    );
  for (const h of [0.041, 0.086]) belt(h, 0.07431, gold);
  for (const h of [0.044, 0.08]) belt(h, 0.07428, ink, 0.005);
  turn(
    pot,
    0,
    0,
    [
      [0.009, 0.046],
      [0.016, 0.06],
      [0.026, 0.069],
      [0.033, 0.072],
      [0.035, 0.0725],
    ],
    ink,
    60,
  );
  belt(0.032, 0.07276, gold);
  blossoms(pot, 0, 0, 0.064, 0.074, 0.0158, glaze, set);
  turn(
    pot,
    0,
    0,
    [
      [0.095, 0.0721],
      [0.097, 0.073],
      [0.107, 0.064],
      [0.116, 0.046],
      [0.121, 0.046],
      [0.123, 0.049],
    ],
    ink,
    60,
  );
  belt(0.118, 0.047, gold, 0.003);
  turn(
    pot,
    0,
    0,
    [
      [0.123, 0.047],
      [0.126, 0.052],
      [0.131, 0.049],
      [0.136, 0.041],
      [0.141, 0.028],
      [0.143, 0.014],
      [0.143, 0.0001],
    ],
    white,
  );
  belt(0.126, 0.0521, gold);
  turn(
    pot,
    0,
    0,
    [
      [0.142, 0.013],
      [0.15, 0.011],
      [0.156, 0.017],
      [0.162, 0.017],
      [0.167, 0.011],
      [0.168, 0.001],
    ],
    ink,
  );
  belt(0.156, 0.0173, gold);
  pot.shell([0.028, 0.004, 0.141], [0.002, 0.002, 0.001], 0x342118);
  // Sweep the pouring channel up from the low side of the body.
  for (const [color, profile] of [
    [
      white,
      [
        [0.034, -0.058, 0.021],
        [0.045, -0.076, 0.024],
        [0.057, -0.093, 0.021],
        [0.074, -0.103, 0.017],
        [0.092, -0.112, 0.013],
        [0.11, -0.125, 0.012],
        [0.115, -0.132, 0.014],
      ],
    ],
    [
      gold,
      [
        [0.11, -0.125, 0.0124],
        [0.115, -0.132, 0.0144],
        [0.116, -0.132, 0.0096],
      ],
    ],
    [
      0x34251c,
      [
        [0.108, -0.125, 0.003],
        [0.116, -0.132, 0.0096],
      ],
    ],
  ])
    pot.loft(
      profile.map(([z, x, r]) => [z, x, 0, r, r * 0.711]),
      27,
      color,
    );
  // Side handle, flared hollow end, thumb rest and finger stop.
  const handle = (p, color) => {
    pot.grid(
      p.length,
      30,
      (i, j) => {
        const [y, r] = p[i],
          a = (j * tau) / 30;
        pot.vertex([0.01 + r * Math.cos(a), y, 0.061 + 0.154 * y + r * Math.sin(a)], color, 0);
      },
      true,
      true,
    );
  };
  handle(
    [
      [0.047, 0.029],
      [0.081, 0.023],
      [0.098, 0.019],
      [0.151, 0.018],
      [0.174, 0.022],
      [0.183, 0.021],
      [0.186, 0.016],
    ],
    ink,
  );
  handle(
    [
      [0.159, 0.012],
      [0.185, 0.016],
    ],
    0x1c1413,
  );
  handle(
    [
      [0.174, 0.0221],
      [0.18, 0.0221],
    ],
    gold,
  );
  handle(
    [
      [0.089, 0.022],
      [0.092, 0.021],
    ],
    gold,
  );
  return pot;
}

const cupX = -0.099,
  cupY = 0.119,
  potX = 0.097;
function teaSet(set) {
  const plate = new Sculpt(),
    glaze = glazes[set],
    ink = glaze[0];
  const tray = (z, a, b, color, h = 0.005) => {
    plate.loft(
      [
        [z, 0, 0, a, b],
        [z + h, 0, 0, a, b],
        [z + h, 0, 0, 0.0001, 0.0001],
      ],
      64,
      color,
    );
  };
  tray(-0.015, 0.281, 0.347, 0x3b110c, 0.009);
  tray(-0.006, 0.278, 0.344, 0x781714);
  tray(-0.001, 0.267, 0.331, 0x250e14, 0.001);
  plate.loft(
    [
      [0.001, 0, 0, 0.276, 0.342],
      [0.009, 0, 0, 0.28, 0.347],
      [0.011, 0, 0, 0.274, 0.341],
      [0, 0, 0, 0.266, 0.331],
    ],
    64,
    0x962e17,
  );
  plate.loft(
    [
      [0.009, 0, 0, 0.28, 0.347],
      [0.011, 0, 0, 0.279, 0.346],
      [0.011, 0, 0, 0.275, 0.342],
    ],
    64,
    gold,
  );
  turn(
    plate,
    potX,
    0,
    [
      [0, 0.074],
      [0.002, 0.086],
      [0.003, 0.085],
      [0.003, 0.001],
    ],
    0x210d0b,
  );
  for (const sign of [-1, 1]) {
    const y = sign * cupY,
      x = cupX;
    const spin = (p, c) => turn(plate, x, y, p, c);
    spin(
      [
        [0.0003, 0.073],
        [0.0005, 0.087],
        [0.0007, 0.001],
      ],
      0x1a0808,
    );
    spin(
      [
        [0.001, 0.047],
        [0.003, 0.064],
        [0.009, 0.083],
        [0.014, 0.087],
        [0.016, 0.085],
        [0.012, 0.073],
        [0.008, 0.05],
        [0.007, 0.001],
      ],
      ink,
    );
    spin(
      [
        [0.014, 0.0871],
        [0.016, 0.086],
        [0.016, 0.082],
      ],
      gold,
    );
    spin(
      [
        [0.008, 0.028],
        [0.013, 0.027],
        [0.019, 0.038],
        [0.027, 0.044],
        [0.037, 0.047],
        [0.079, 0.047],
        [0.082, 0.048],
        [0.082, 0.043],
        [0.042, 0.042],
        [0.023, 0.03],
        [0.023, 0.001],
      ],
      white,
    );
    spin(
      [
        [0.026, 0.044],
        [0.036, 0.0474],
        [0.041, 0.0474],
      ],
      ink,
    );
    spin(
      [
        [0.041, 0.0475],
        [0.0425, 0.0475],
      ],
      gold,
    );
    spin(
      [
        [0.072, 0.0472],
        [0.079, 0.0472],
      ],
      ink,
    );
    spin(
      [
        [0.079, 0.0472],
        [0.081, 0.0484],
        [0.083, 0.047],
        [0.083, 0.044],
        [0.081, 0.043],
      ],
      gold,
    );
    blossoms(plate, x, y, 0.057, 0.047, 0.014, glaze, set);
    // A hand-shaped sweet in a paper case.
    const sy = sign * 0.238;
    turn(
      plate,
      0.021,
      sy,
      [
        [0, 0.044],
        [0.007, 0.062],
        [0.012, 0.064],
        [0.012, 0.058],
        [0.008, 0.001],
      ],
      white,
      32,
    );
    for (let i = 0; i < 5; i++) {
      const a = (i * tau) / 5;
      plate.shell(
        [0.021 + 0.019 * Math.cos(a), sy + 0.019 * Math.sin(a), 0.026],
        [0.023, 0.022, 0.018],
        glaze[1],
        0,
        14,
      );
    }
    plate.shell([0.021, sy, 0.033], [0.014, 0.014, 0.015], glaze[3], 0, 18);
  }
  return plate;
}

const height = 1.847;
function display(center, scene, trash) {
  const place = new T.Group();
  place.position.copy(center);
  place.rotation.x = -pi / 2;
  place.name = 'Tea service';
  scene.add(place);
  function finish(options) {
    const material = new T.MeshStandardMaterial({ side: T.DoubleSide, ...options });
    trash.add(material);
    return material;
  }
  function attach(geometry, material, parent = place, solid = true) {
    trash.add(geometry);
    const obj = new T.Mesh(geometry, material);
    parent.add(obj);
    obj.castShadow = obj.receiveShadow = solid;
    return obj;
  }
  const china = finish({ vertexColors: true, roughness: 0.231, metalness: 0.112 });
  const sencha = finish({ color: 0x9db528, roughness: 0.157, metalness: 0.118 });
  const flow = finish({
    color: 0xb1be32,
    transparent: true,
    opacity: 0.72,
    roughness: 0.131,
    depthWrite: false,
  });
  const pieces = [];
  function service(index) {
    let group = pieces[index];
    if (!group) {
      group = new T.Group();
      group.name = 'Glazed tea set ' + index;
      place.add(group);
      attach(teaSet(index).finish(), china, group);
      group.pot = attach(kyusu(index).finish(), china, group);
      pieces[index] = group;
    }
    for (const el of pieces) if (el) el.visible = el === group;
    return group.pot;
  }
  const meniscus = new Sculpt();
  turn(
    meniscus,
    0,
    0,
    [
      [0, 0.04],
      [0.003, 0.042],
      [0.001, 0.039],
      [0.0004, 0.001],
    ],
    0xffffff,
  );
  const tea = meniscus.finish();
  const cups = [1, -1].map((sign) => {
    const cup = attach(tea, sencha, place, false);
    cup.name = sign > 0 ? 'Tea left' : 'Tea right';
    cup.position.set(cupX, sign * cupY, 0.024);
    return cup;
  });
  const stream = attach(new T.CylinderGeometry(1, 1, 1, 12), flow, place, false);
  const mist = new T.MeshBasicMaterial({
    color: 0xfffaf2,
    transparent: true,
    depthWrite: false,
    side: T.DoubleSide,
    opacity: 0.134,
  });
  const plume = new T.PlaneGeometry(0.006, 0.091, 1, 21);
  // Fade the last few centimetres instead of ending the steam abruptly.
  const position = plume.attributes.position;
  const colors = [];
  for (let i = 0; i < position.count; i++) {
    const t = i / (position.count - 1);
    colors.push(1, 1, 1, 0.072 + Math.sin(t * pi));
  }
  plume.setAttribute('color', new T.Float32BufferAttribute(colors, 4));
  mist.vertexColors = true;
  trash.add(mist);
  const wisps = cups.map((cup) =>
    [-1, 1].map((sign) => {
      const p = attach(plume, mist, place, false);
      p.position.copy(cup.position);
      p.position.y += sign * 0.012;
      p.rotation.set(pi * 0.5, pi * 0.5, 0, 'ZXY');
      return p;
    }),
  );
  const lip = new T.Vector3(),
    tip = new T.Vector3(),
    arc = new T.Vector3(),
    up = new T.Vector3(0, 1, 0);
  const ease = T.MathUtils.smootherstep;
  function pour(index, first, motion) {
    const teapot = service(index);
    const active = motion > 1 ? 1 - first : first;
    const t = motion > 1 ? motion - 1 : motion;
    const y = cups[active].position.y;
    const lift = ease(t, 0, 0.237) - ease(t, 0.747, 1);
    const tilt = ease(t, 0.122, 0.384) - ease(t, 0.617, 0.835);
    const off = ease(t, 0.016, 0.298) - ease(t, 0.719, 0.991);
    teapot.position.set(potX - 0.04 * off, y * off, 0.003 + 0.111 * lift + 0.049 * tilt);
    teapot.rotation.set(0, -0.809 * tilt, 0.118 * (1 - off), 'ZYX');
    lip.set(-0.139, 0, 0.115).applyQuaternion(teapot.quaternion).add(teapot.position);
    let w = ease(t, 0.267, 0.348) - ease(t, 0.66, 0.731);
    stream.visible = w > 0.002;
    let showSteam = false;
    for (let i = 0; i < 2; i++) {
      const f = ease(motion - (first === i ? 0 : 1), 0.291, 0.746);
      const cup = cups[i];
      cup.visible = f > 0.008;
      cup.position.z = 0.025 + f * 0.0455;
      cup.scale.setScalar(0.72 + 0.28 * Math.min(1, f * 2.493));
      for (const p of wisps[i]) {
        p.visible = f > 0.348;
        p.position.z = cup.position.z + 0.056;
        showSteam ||= p.visible;
      }
    }
    if (showSteam) {
      for (let j = 0; j <= 21; j++) {
        const t = j / 21;
        const ripple = 0.009 * (1 - t) * Math.sin(t * 9.1 + motion * 18);
        const width = 0.002 + 0.001 * Math.sin(t * 7 + motion * 19);
        position.setX(j * 2, ripple - width);
        position.setX(j * 2 + 1, ripple + width);
      }
      position.needsUpdate = true;
    }
    if (stream.visible) {
      tip.copy(cups[active].position);
      arc.subVectors(tip, lip);
      stream.position.copy(lip).lerp(tip, 0.5);
      const r = w * (0.00361 + 0.00034 * Math.sin(motion * 117));
      stream.scale.set(r, arc.length(), r);
      stream.quaternion.setFromUnitVectors(up, arc.normalize());
    }
  }
  return { place, pour };
}

export function teaService(cars, scene, trash) {
  const center = new T.Vector3(-cars[3].offset - 8.33, height, 0);
  const targets = [1, -1].map(
    (sign) => new T.Sphere(center.clone().add(new T.Vector3(cupX, 0.066, -cupY * sign)), 0.088),
  );
  const pot = new T.Sphere(center.clone().add(new T.Vector3(potX, 0.105, 0)), 0.134);
  let tray, oldSet, oldT;
  return {
    set(active, t, index, first) {
      if (!active && !tray) return false;
      tray ??= display(center, scene, trash);
      const changed = tray.place.visible !== !!active;
      tray.place.visible = !!active;
      if (!active) return changed;
      if (!changed && oldSet === index && oldT === t) return false;
      oldSet = index;
      oldT = t;
      tray.pour(index, first, t);
      return true;
    },
    hit(ray) {
      if (!tray?.place.visible) return;
      const i = targets.findIndex((sphere) => ray.intersectsSphere(sphere));
      if (i >= 0) return i;
      if (ray.intersectsSphere(pot)) return 'pot';
    },
  };
}

const recordings = new WeakMap();
export function pourSound(ctx) {
  if (recordings.has(ctx)) return recordings.get(ctx);
  const rate = ctx.sampleRate;
  const clip = ctx.createBuffer(1, Math.ceil(rate * 2.21), rate),
    data = clip.getChannelData(0);
  // Damped bubbles rise in pitch as the air column above the tea shrinks.
  let seed = 364;
  const random = () => (seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0) / 4294967296;
  function ping(start, pitch, volume, decay, chirp = 0) {
    for (let i = Math.ceil(rate * start); i < data.length && i < rate * (start + 8 / decay); i++) {
      const t = i / rate - start;
      data[i] +=
        Math.sin(tau * (pitch + t * chirp) * t) * volume * Math.exp(-t * decay) * Math.min(1, t * 2557);
    }
  }
  for (let j = 0; j < 192; j++) {
    const t = random();
    ping(
      0.546 + 0.848 * t,
      576 + (373 + 506 * t) * random() + 352 * t,
      0.027 + 0.038 * random(),
      84 + random() * 79,
      5941,
    );
  }
  ping(1.425, 1148, 0.058, 41, 2314);
  ping(1.898, 1346, 0.105, 24);
  ping(1.901, 2804, 0.048, 15);
  recordings.set(ctx, clip);
  return clip;
}
