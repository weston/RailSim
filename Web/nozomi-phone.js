import * as T from 'three';

// A musical postcard at the former public telephone. Each key picks a
// station on the Tokaido line. All sounds are generated locally.
const names = [
  'Tokyo',
  'Shinagawa',
  'Shin-Yokohama',
  'Odawara',
  'Atami',
  'Mishima',
  'Shizuoka',
  'Hamamatsu',
  'Nagoya',
  'Gifu-Hashima',
  'Kyoto',
  'Shin-Osaka',
];
const labels = '123456789*0#';
export function boothView(offset) {
  return {
    phone: true,
    car: 14,
    count: names.length,
    names,
    labels,
    label: 'Play a station chime',
    title: 'Phone',
    start: -offset - 21.316,
    distance: 0,
    eye: 2.418,
    side: 0.391,
    yaw: -Math.PI / 2,
    tilt: -0.205,
    age: 1,
  };
}

const chimes = new WeakMap();
export function stationBell(key) {
  return (ctx) => {
    if (!chimes.has(ctx)) chimes.set(ctx, []);
    const list = chimes.get(ctx);
    if (list[key]) return list[key];
    const rate = ctx.sampleRate;
    const sound = ctx.createBuffer(1, Math.floor(rate * 1.29), rate);
    const wave = sound.getChannelData(0);
    const tones = [0, 2, 4, 7, 9, 12, 14, 16, 19, 21, 24];
    const start = key % 6;
    const motif =
      key < 6 ? [start, start + 1, start + 3, start + 2] : [start + 3, start + 1, start + 2, start];
    motif.forEach((note, i) => {
      const w = 2 * Math.PI * 329.628 * 2 ** (tones[note] / 12);
      for (let k = Math.round(rate * i * 0.192), j = 0; k < wave.length; k++, j++) {
        const t = j / rate,
          a = w * t;
        const ring =
          Math.sin(a) + 0.266 * Math.sin(2.012 * a) * Math.exp(-5 * t) + 0.091 * Math.sin(3.982 * a);
        const attack = Math.min(1, t * 128);
        wave[k] += ring * 0.166 * attack * Math.exp(-6 * t) * Math.min(1, (wave.length - k) / (0.061 * rate));
      }
    });
    return (list[key] = sound);
  };
}

// Parts use the booth axes in C37.cpp. Across grows to the right
// facing the unit, depth into the wall, and the rails define z = 0.
export function publicPhone(shell, booth, trash) {
  shell.add(booth);
  const frame = new T.Group();
  frame.position.x = -21.099;
  frame.rotation.z = Math.PI;
  shell.add(frame);
  const keep = (item) => {
    trash.add(item);
    return item;
  };
  const paint = (color, metalness = 0.03, roughness = 0.317) =>
    keep(new T.MeshStandardMaterial({ color, metalness, roughness }));
  const green = paint(0x25a65a),
    trim = paint(0x135e42),
    rubber = paint(0x1d2731),
    steel = paint(0xb4babb, 0.63);
  const ivory = paint(0xf1efe6),
    lit = paint(0xffcc69);
  lit.emissive.setHex(0xc96c12);
  function part(owner, shape, mat, x, y, z) {
    const mesh = new T.Mesh(keep(shape), mat);
    mesh.position.set(x, y, z);
    mesh.castShadow = mesh.receiveShadow = true;
    owner.add(mesh);
    return mesh;
  }
  function tube(owner, points, radius, mat) {
    const path = new T.CatmullRomCurve3(points.map((a) => new T.Vector3(...a)));
    return part(owner, new T.TubeGeometry(path, 36, radius, 12), mat, 0, 0, 0);
  }
  const receiver = new T.Group();
  receiver.name = 'Telephone receiver';
  frame.add(receiver);
  const grip = tube(
    receiver,
    [
      [0, 0.051, -0.157],
      [0, 0.013, -0.128],
      [0, 0, -0.073],
      [0, 0, 0.064],
      [0, 0.013, 0.123],
      [0, 0.048, 0.158],
    ],
    0.028,
    green,
  );
  grip.scale.x = 1.272;
  for (const sign of [-1, 1]) {
    const end = sign * 0.168;
    const bell = part(receiver, new T.SphereGeometry(0.053, 32, 16), green, 0, 0.042, end);
    bell.scale.set(1.048, 1.201, 1.131);
    part(receiver, new T.CylinderGeometry(0.054, 0.047, 0.027, 32), green, 0, 0.084, end);
    part(receiver, new T.CylinderGeometry(0.045, 0.046, 0.007, 32), trim, 0, 0.099, end);
    part(receiver, new T.CylinderGeometry(0.039, 0.041, 0.003, 32), rubber, 0, 0.104, end);
    for (let i = -2; i <= 2; i++) {
      part(
        receiver,
        new T.BoxGeometry(0.065 - 0.004 * i * i, 0.002, 0.006),
        green,
        0,
        0.106,
        end + i * 0.012,
      );
    }
  }
  // Coil and flexible neck share an anchor at the lower mouthpiece.
  const V = T.Vector3;
  const coil = [];
  for (let j = 0; j <= 250; j++) {
    const u = j / 250,
      a = u * Math.PI * 52;
    coil.push(new V(-0.16 + 0.061 * u + 0.014 * Math.cos(a), 0.868 + 0.014 * Math.sin(a), 2.075 - 0.389 * u));
  }
  part(frame, new T.TubeGeometry(new T.CatmullRomCurve3(coil), 352, 0.0064, 6), trim, 0, 0, 0);
  tube(
    frame,
    [
      [-0.099, 0.881, 1.688],
      [-0.073, 0.924, 1.633],
      [0.021, 0.951, 1.65],
      [0.039, 1.151, 2.076],
    ],
    0.008,
    trim,
  );
  const cable = tube(
    frame,
    [
      [0, 0, 0],
      [0.013, -0.069, 0.208],
      [0.04, -0.067, 0.615],
      [0, 0, 1],
    ],
    0.008,
    trim,
  );
  cable.position.copy(coil[0]);
  const vertical = new V(0, 0, 1),
    neck = new V();
  part(frame, new T.BoxGeometry(0.494, 0.019, 0.554), green, 0.222, 1.039, 2.363);
  part(frame, new T.BoxGeometry(0.306, 0.009, 0.373), ivory, 0.295, 1.023, 2.251);
  part(frame, new T.BoxGeometry(0.132, 0.018, 0.282), trim, 0.058, 1.024, 2.38);
  part(frame, new T.BoxGeometry(0.294, 0.015, 0.167), rubber, 0.297, 1.025, 2.551);
  for (let k = 0; k < 7; k++) {
    const y = 2.448 - 0.014 * k;
    part(frame, new T.BoxGeometry(0.083, 0.009, 0.006), rubber, 0.057, 1.013, y);
  }
  for (const x of [0.003, 0.442])
    for (const h of [2.1, 2.609]) {
      const head = part(frame, new T.CylinderGeometry(0.009, 0.009, 0.006, 12), steel, x, 1.028, h);
      part(head, new T.BoxGeometry(0.013, 0.003, 0.003), rubber, 0, -0.002, 0).rotation.y = h * 11 + x * 4;
    }
  const card = part(frame, new T.BoxGeometry(0.151, 0.119, 0.004), steel, 0.297, 0.93, 2.476);
  const stripe = part(frame, new T.BoxGeometry(0.151, 0.009, 0.0046), trim, 0.297, 0.902, 2.476);
  const c = document.createElement('canvas');
  c.width = 512;
  c.height = 1024;
  const g = c.getContext('2d');
  const atlas = keep(new T.CanvasTexture(c));
  atlas.colorSpace = T.SRGBColorSpace;
  atlas.anisotropy = 4;
  const ink = keep(new T.MeshBasicMaterial({ map: atlas, transparent: true, toneMapped: false }));
  function sign(parent, x, y, z, w, h, u, v, s, t) {
    const plane = new T.PlaneGeometry(w, h),
      uv = plane.attributes.uv;
    for (let i = 0; i < uv.count; i++)
      uv.setXY(i, (u + uv.getX(i) * s) / c.width, 1 - (v + (1 - uv.getY(i)) * t) / c.height);
    const mesh = part(parent, plane, ink, x, y, z);
    mesh.rotation.x = Math.PI / 2;
    mesh.castShadow = false;
  }
  sign(frame, 0.297, 1.009, 2.565, 0.25, 0.08, 0, 0, 512, 160);
  const keys = [];
  const outline = new T.Shape();
  outline.moveTo(-0.028, -0.03);
  outline.lineTo(0.028, -0.03);
  outline.quadraticCurveTo(0.032, -0.03, 0.032, -0.026);
  outline.lineTo(0.032, 0.026);
  outline.quadraticCurveTo(0.032, 0.03, 0.028, 0.03);
  outline.lineTo(-0.028, 0.03);
  outline.quadraticCurveTo(-0.032, 0.03, -0.032, 0.026);
  outline.lineTo(-0.032, -0.026);
  outline.quadraticCurveTo(-0.032, -0.03, -0.028, -0.03);
  const cap = new T.ExtrudeGeometry(outline, {
    depth: 0.021,
    bevelSegments: 3,
    bevelThickness: 0.005,
    bevelSize: 0.004,
    curveSegments: 3,
  });
  cap.translate(0, 0, -0.0105);
  cap.rotateX(Math.PI / 2);
  g.textBaseline = 'middle';
  g.textAlign = 'center';
  g.font = '700 96px system-ui';
  for (let i = 0; i < 12; i++) {
    const col = i % 3,
      row = Math.floor(i / 3),
      x = 0.295 + (col - 1) * 0.083,
      z = 2.248 + (1.5 - row) * 0.086;
    part(frame, new T.BoxGeometry(0.078, 0.009, 0.075), rubber, x, 1.012, z);
    const key = part(frame, cap, ivory, x, 0.996, z);
    key.name = 'Phone key ' + labels[i];
    keys.push(key);
    const u = col * 160,
      v = 176 + row * 160;
    g.fillStyle = '#1d2835';
    g.fillText(labels[i], u + 80, v + 82);
    sign(key, 0, -0.016, 0, 0.069, 0.065, u, v, 160, 160);
  }
  g.fillStyle = '#ebf3ee';
  g.fillRect(0, 828, 512, 134);
  g.fillStyle = '#143e79';
  g.fillRect(0, 843, 512, 6);
  g.fillRect(0, 935, 512, 19);
  g.font = 'italic 900 66px system-ui';
  g.fillText('700', 134, 896);
  g.font = 'bold 32px system-ui';
  g.fillText('のぞみ', 358, 874);
  g.fillText('NOZOMI', 358, 912);
  sign(frame, 0.057, 1.012, 2.299, 0.116, 0.032, 0, 828, 512, 134);
  function display(index) {
    g.fillStyle = '#0d241f';
    g.fillRect(0, 0, 512, 160);
    g.fillStyle = '#89ffd9';
    g.font = 'bold 54px monospace';
    g.fillText('♫ ' + labels[index] + '   ' + names[index].toUpperCase(), 256, 83, 484);
    g.fillStyle = '#06161174';
    for (let y = 0; y < 160; y += 5) g.fillRect(0, y, 512, 1);
    atlas.needsUpdate = true;
  }
  let previous;
  return {
    move(view, tall) {
      const visible = !!view?.phone;
      booth.visible = frame.visible = visible;
      if (!visible) return;
      const { age, key } = view;
      if (key !== previous) {
        display(key);
        previous = key;
      }
      const lift = view.lift ?? 0;
      receiver.position.set(
        0.057 - (0.16 - 0.113 * tall) * lift,
        0.872 - (0.081 - 0.023 * tall) * lift,
        2.383 - 0.038 * lift,
      );
      receiver.rotation.set(0.043 * lift, 0.147 * lift, -1.154 * lift);
      neck
        .set(0, 0.046, -0.215)
        .applyQuaternion(receiver.quaternion)
        .add(receiver.position)
        .sub(cable.position);
      cable.scale.z = neck.length();
      cable.quaternion.setFromUnitVectors(vertical, neck.normalize());
      card.position.y = 0.949 + 0.048 * lift;
      stripe.position.y = card.position.y - 0.032;
      keys.forEach((k, i) => {
        k.position.y = 0.996 + (i === key ? 0.014 * Math.sin(Math.min(1, age * 4) * Math.PI) : 0);
        k.material = i === key ? lit : ivory;
      });
    },
    pick(ray) {
      const local = ray.clone().applyMatrix4(frame.matrixWorld.clone().invert());
      if (local.direction.y <= 0.001) return;
      const point = local.at((0.986 - local.origin.y) / local.direction.y, new V());
      // Include the gaps between buttons on a touch screen.
      const col = Math.round((point.x - 0.295) / 0.083 + 1);
      const row = Math.round(1.5 - (point.z - 2.248) / 0.086);
      if (col >= 0 && col < 3 && row >= 0 && row < 4) return row * 3 + col;
    },
  };
}
