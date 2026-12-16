import * as T from 'three';
import { Sculpt } from './sculpt.js';

const dishes = [
  ['Shin-Osaka', 'Takoyaki', '新大阪', 0xb23826],
  ['Shin-Kobe', 'Steak', '新神戸', 0x285562],
  ['Okayama', 'Sushi', '岡山', 0xbd5161],
  ['Hakata', 'Rice balls', '博多', 0x264372],
];

// Project the same four room centres as privateRooms() in RailStar.cpp,
// accounting for the half turn of the cab. Each room has its own meal.
export function privateView(car) {
  return {
    box: true,
    car: 7,
    count: 4,
    title: 'Private room',
    label: 'Choose a private room',
    start: -car.offset - car.span + car.start,
    pitch: car.pitch,
    table: 1.046 * car.width,
    side: 0.059,
    eye: 2.439,
    tilt: -0.269,
    yaw: -Math.PI / 2,
    select(n) {
      this.index = n;
      this.x = this.start + (n < 2 ? 3 : 1) * this.pitch;
      this.dir = n % 2 ? -1 : 1;
      this.side = 0.059 * this.dir;
      this.yaw = (-this.dir * Math.PI) / 2;
      this.meal = dishes[n][1];
      this.station = dishes[n][0];
      this.open = false;
      this.progress = 0;
    },
  };
}

// Lacquered bentwood tray, a chopstick sleeve and a rice divider. These
// are in table coordinates with z pointing up and y towards the glass.
function meal(index) {
  const s = new Sculpt();
  const drop = (x, y, z, w, d, h, tint, n = 14) => s.shell([x, y, z], [w, d, h], tint, 0, n);
  const box = (x, y, z, w, d, h, tint, r = 0.001) => s.box([x, y, z], [w, d, h], tint, r);
  const dark = 0x4d2317,
    wood = 0xc78542,
    rim = 0xe6b773,
    red = dishes[index][3];
  box(0, 0, 0.009, 0.307, 0.214, 0.014, dark, 0.004);
  box(0, 0, 0.018, 0.297, 0.202, 0.012, wood);
  for (const k of [-1, 1]) {
    box(0, 0.103 * k, 0.039, 0.307, 0.009, 0.058, red, 0.003);
    box(k * 0.149, 0, 0.039, 0.009, 0.204, 0.058, red, 0.003);
    box(0, 0.103 * k, 0.068, 0.306, 0.009, 0.003, rim);
    box(k * 0.149, 0, 0.068, 0.009, 0.203, 0.003, rim);
    box(-0.013, -0.146 + 0.009 * k, 0.016, 0.248, 0.006, 0.006, rim, 0.002);
  }
  box(0.059, -0.146, 0.016, 0.142, 0.033, 0.008, 0xfff2cc, 0.002);
  box(0.011, -0.146, 0.02, 0.017, 0.033, 0.002, red);
  box(0.077, 0, 0.041, 0.006, 0.201, 0.048, wood);
  box(0.112, 0.026, 0.041, 0.061, 0.005, 0.048, wood);
  // Pickled radish, red cherry tomato, rolled egg and broccoli.
  drop(0.108, 0.063, 0.039, 0.024, 0.024, 0.024, 0xe32617, 20);
  for (let i = 0; i < 4; i++) {
    const a = (i * Math.PI) / 2;
    drop(0.108 + 0.008 * Math.cos(a), 0.063 + 0.008 * Math.sin(a), 0.062, 0.007, 0.008, 0.002, 0x5d8c31, 8);
  }
  for (let i = 0; i < 3; i++) {
    const y = -0.084 + 0.013 * i;
    box(0.112, y, 0.043, 0.052, 0.016, 0.037, i % 2 ? 0xf4be2c : 0xec9821, 0.004);
    box(0.115, y, 0.062, 0.037, 0.002, 0.001, 0x995524);
  }
  for (let i = 0; i < 11; i++) {
    const a = i * 2.4,
      r = Math.sqrt(i) * 0.007;
    drop(
      0.112 + r * Math.cos(a),
      -0.013 + r * Math.sin(a),
      0.045 - 0.001 * i,
      0.013,
      0.013,
      0.014,
      i % 2 ? 0x5c8d22 : 0x428438,
      10,
    );
  }
  for (let i = 0; i < 4; i++) drop(0.094 + 0.012 * i, 0.008, 0.049, 0.008, 0.018, 0.008, 0xf5db63);
  if (index === 0) {
    // Takoyaki with a dark glaze, scallions and a narrow lattice.
    for (const x of [-0.107, -0.038, 0.031])
      for (const y of [-0.052, 0.049]) {
        drop(x, y, 0.045, 0.034, 0.034, 0.027, 0xca6a17, 24);
        drop(x, y, 0.061, 0.029, 0.029, 0.012, 0x782910, 20);
        for (let j = -1; j <= 1; j++) {
          const y1 = y + 0.012 * j;
          for (let a = -4; a <= 4; a++) {
            const t = 0.006 * a;
            const h = 0.061 + 0.012 * Math.sqrt(Math.max(0, 1 - (t * t + 0.000144 * j * j) / 0.000841));
            drop(x + t, y1 + t * 0.143, h, 0.005, 0.0017, 0.0014, 0xffecc1, 8);
          }
        }
        for (let i = 0; i < 11; i++) {
          const a = i * 2.4,
            r = Math.sqrt(i) * 0.005;
          drop(
            x + r * Math.cos(a),
            y + r * Math.sin(a),
            0.075,
            0.003,
            0.002,
            0.0014,
            i % 2 ? 0x648a32 : 0x92a436,
            8,
          );
        }
      }
  } else if (index === 1) {
    box(-0.034, 0, 0.034, 0.208, 0.189, 0.021, 0xfff2da, 0.01);
    for (let j = 0; j < 7; j++) {
      const x = -0.122 + j * 0.028;
      const long = 0.176 - 0.006 * (j - 3) ** 2;
      box(x, 0.007, 0.051, 0.026, long, 0.019, 0x812613, 0.006);
      box(x, 0.007, 0.061, 0.017, long - 0.019, 0.003, 0xbc5739);
      for (let i = -2; i <= 2; i++) box(x, 0.007 + i * 0.162 * long, 0.063, 0.022, 0.0036, 0.0017, 0x492412);
    }
    for (let i = 0; i < 7; i++)
      drop(-0.103 + 0.019 * i, -0.071 + 0.009 * (i % 2), 0.06, 0.011, 0.022, 0.005, 0x55863a);
  } else if (index === 2) {
    // Nigiri and thick maki, each with a rice core and nori skin.
    for (let j = 0; j < 3; j++) {
      const x = -0.108 + j * 0.072;
      drop(x, 0.044, 0.044, 0.025, 0.041, 0.019, 0xffefdd);
      const tint = [0xfb7948, 0xc63333, 0xe8b031][j];
      drop(x, 0.044, 0.059, 0.028, 0.047, 0.008, tint, 22);
      for (let k = -2; k <= 2; k++)
        drop(
          x,
          0.044 + k * 0.014,
          0.066 - 0.0007 * k * k,
          0.023,
          0.002,
          0.0017,
          j === 2 ? 0xfdd657 : 0xffc599,
          10,
        );
      const mac = [
        [0.024, 0.027],
        [0.032, 0.027],
        [0.036, 0.026],
        [0.037, 0.023],
        [0.036, 0.001],
      ];
      s.loft(
        mac.map(([h, r]) => [h, x, -0.05, r, r]),
        24,
        0x25362b,
      );
      drop(x, -0.05, 0.041, 0.026, 0.026, 0.021, 0x29352d, 22);
      drop(x, -0.05, 0.056, 0.023, 0.023, 0.009, 0xffead7, 22);
      drop(x - 0.006, -0.05, 0.065, 0.008, 0.009, 0.002, 0xf4803a, 12);
      drop(x + 0.007, -0.05, 0.065, 0.006, 0.011, 0.002, 0x87a63a, 12);
    }
  } else {
    for (const x of [-0.088, 0.013]) {
      s.loft(
        [
          [0.022, x, 0, 0.037, 0.061],
          [0.032, x, 0, 0.045, 0.081],
          [0.049, x, 0, 0.044, 0.078],
          [0.06, x, 0, 0.036, 0.061],
          [0.061, x, 0, 0.001, 0.001],
        ],
        36,
        0xfff4d9,
        0,
        (pt, co, si) => {
          const f = 1 - 0.143 * si * (4 * si * si - 3);
          pt[0] = x + (pt[0] - x) * f;
          pt[1] *= f;
        },
      );
      for (let j = 0; j < 121; j++) {
        const a = j * 2.4,
          r = Math.sqrt(j / 121);
        drop(
          x + 0.034 * r * Math.cos(a),
          0.055 * r * Math.sin(a),
          0.0615,
          0.0034,
          0.0021,
          0.0017,
          j % 3 ? 0xffefd1 : 0xfff9e6,
          8,
        );
      }
      box(x, -0.044, 0.063, 0.074, 0.046, 0.0024, 0x1e3223);
      drop(x, 0.014, 0.064, 0.015, 0.015, 0.006, 0xc62c28, 16);
    }
  }
  return s.finish();
}

function label(index) {
  const [name, , kanji, color] = dishes[index];
  const c = document.createElement('canvas');
  c.width = 640;
  c.height = 420;
  const g = c.getContext('2d'),
    accent = '#' + color.toString(16).padStart(6, '0');
  g.fillStyle = '#f3e6c9';
  g.fillRect(0, 0, 640, 420);
  g.fillStyle = accent;
  for (const y of [18, 394]) g.fillRect(0, y, 640, 8);
  for (let i = 0; i < 62; i++) {
    g.fillStyle = i % 3 ? '#ae783a14' : '#7139090f';
    g.fillRect(0, i * 7, 640, 1 + (i % 4));
  }
  g.textAlign = 'center';
  g.font = 'bold 80px serif';
  g.fillStyle = accent;
  g.fillText(kanji + '  駅弁', 320, 131, 580);
  g.font = 'bold 44px system-ui';
  g.fillText(name, 320, 194);
  // A different sky and sun over the same sweeping train on each lid.
  g.fillStyle = accent;
  g.beginPath();
  g.arc(525, 275, 54, 0, Math.PI * 2);
  g.fill();
  g.beginPath();
  g.moveTo(0, 329);
  for (let i = 0; i <= 128; i++)
    g.lineTo(5 * i, 302 + 12 * Math.sin(0.187 * i + index) + 26 * Math.cos(0.081 * i - 2 * index));
  g.lineTo(640, 386);
  g.lineTo(0, 386);
  g.fill();
  g.fillStyle = '#f8f6ee';
  g.beginPath();
  g.moveTo(0, 291);
  g.lineTo(339, 291);
  g.bezierCurveTo(436, 292, 422, 324, 539, 338);
  g.quadraticCurveTo(593, 371, 535, 371);
  g.lineTo(0, 371);
  g.fill();
  g.fillStyle = '#232636';
  g.fillRect(0, 305, 319, 24);
  for (let i = 0; i < 11; i++) {
    g.fillStyle = '#c4d6db';
    g.fillRect(3 + i * 29, 309, 20, 15);
  }
  g.fillStyle = '#e99b2e';
  g.fillRect(0, 329, 319, 8);
  g.fillStyle = '#292836';
  g.beginPath();
  g.moveTo(380, 301);
  g.lineTo(428, 325);
  g.lineTo(388, 325);
  g.fill();
  const map = new T.CanvasTexture(c);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  return map;
}

// Keep a single set of serving pieces in memory and make the lunch on
// demand. A single draw holds even the separate grains on the onigiri.
export function ekiben(scene, trash) {
  const root = new T.Group(),
    tray = new T.Group();
  scene.add(root);
  root.add(tray);
  tray.rotation.x = -Math.PI / 2;
  const keep = (item) => {
    trash.add(item);
    return item;
  };
  const finish = keep(
    new T.MeshStandardMaterial({ vertexColors: true, roughness: 0.493, side: T.DoubleSide }),
  );
  const plate = keep(new T.MeshStandardMaterial({ color: 0xe4c193, roughness: 0.553 }));
  const stamp = keep(new T.MeshStandardMaterial({ roughness: 0.687 }));
  const s = new Sculpt();
  s.box([0, -0.107, 0.007], [0.316, 0.219, 0.016], 0xffffff, 0.006);
  const lid = new T.Mesh(keep(s.finish()), plate);
  const sheet = new T.Mesh(keep(new T.PlaneGeometry(0.305, 0.206)), stamp);
  sheet.position.set(0, -0.107, 0.0158);
  lid.name = 'Ekiben lid';
  lid.add(sheet);
  lid.position.set(0, 0.107, 0.078);
  tray.add(lid);
  const shadow = document.createElement('canvas');
  shadow.width = shadow.height = 64;
  const context = shadow.getContext('2d');
  context.filter = 'blur(3px)';
  context.fillStyle = '#000';
  context.fillRect(7, 8, 50, 47);
  const dark = new T.Mesh(
    keep(new T.PlaneGeometry(0.46, 0.32)),
    keep(
      new T.MeshBasicMaterial({
        transparent: true,
        map: keep(new T.CanvasTexture(shadow)),
        opacity: 0.476,
        depthWrite: false,
      }),
    ),
  );
  dark.position.z = 0.001;
  tray.add(dark);
  const orders = [];
  let previous;
  return {
    set(view) {
      root.visible = !!view?.box;
      if (!root.visible) return;
      const { index, progress, x, dir, table } = view;
      if (index !== previous) {
        const order = (orders[index] ??= {
          map: keep(label(index)),
          dish: new T.Mesh(keep(meal(index)), finish),
        });
        if (previous !== undefined) tray.remove(orders[previous].dish);
        tray.add(order.dish);
        order.dish.name = 'Bento ' + index;
        order.dish.castShadow = order.dish.receiveShadow = true;
        stamp.map = order.map;
        stamp.needsUpdate = true;
        previous = index;
      }
      root.position.set(x, 2.052, dir * (table - 0.117));
      root.rotation.y = dir > 0 ? Math.PI : 0;
      lid.rotation.x = -progress * 2.049;
    },
    hit(ray) {
      const local = ray.clone().applyMatrix4(tray.matrixWorld.clone().invert());
      if (local.direction.z >= -0.0001) return false;
      const p = local.at((0.084 - local.origin.z) / local.direction.z, new T.Vector3());
      return Math.abs(p.x) < 0.201 && p.y > -0.163 && p.y < 0.195;
    },
  };
}
