import * as T from 'three';

// A souvenir dispenser beside car one's inner door. It uses the model's
// aisle and the real carriage dimensions. No campaign money changes hands.
const slotX = -17.703;
const labels = ['Tokyo', 'Kyoto', 'Fuji'];
const kanji = ['東京', '京都', '富士山'];
const ink = ['#c0391d', '#087346', '#2059a3'];

export function kihaTour(cars) {
  return {
    title: 'Inside',
    icon: 'coach',
    unit: 'Bay',
    label: 'Explore the KiHa 40',
    printer: true,
    choices: [false, false, false],
    motion: {
      id: 'tickets',
      icon: 'ticket',
      title: 'Print',
      back: 'Take ticket',
      duration: 0.902,
      shortcut: 'Tickets',
      everyRow: true,
      target: 0,
      labels,
      cue: ticketSound,
    },
    path(car, mode) {
      if (mode === 'tickets')
        return {
          car: 0,
          mode,
          count: 3,
          hasMotion: true,
          start: slotX,
          distance: 0,
          title: 'Tickets',
          unit: 'Stamp',
          label: 'Choose a station stamp',
          side: 0.204,
          eye: 2.225,
          yaw: Math.PI / 2,
          tilt: -0.11,
        };
      // Sweep along the centre aisle. The two parked driving cabs
      // make an open passage, so the tour crosses the coupler too.
      return {
        car,
        count: 13,
        start: car ? -cars[car].offset + 0.136 : -3.623,
        distance: car ? -17.294 : -17.848,
        yaw: Math.PI - 0.031,
        tilt: -0.148,
        eye: 2.663,
      };
    },
  };
}

function ticketSound(ctx) {
  const rate = ctx.sampleRate;
  const buffer = ctx.createBuffer(1, Math.round(rate * 0.91), rate);
  const out = buffer.getChannelData(0);
  let seed = 143;
  for (let i = 0; i < out.length; i++) {
    const t = i / rate;
    seed = (Math.imul(1664525, seed) + 1013904223) >>> 0;
    const noise = seed / 2147483648 - 1;
    const run = t - 0.13;
    const press = t > 0.741 ? t - 0.741 : t;
    const reel = run > 0 && run < 0.61 ? Math.min(1, run * 31, (0.61 - run) * 21) : 0;
    const phase = run * 2 * Math.PI;
    out[i] =
      (0.258 * noise + 0.164 * Math.sin(1354 * press)) * Math.exp(-67 * press) +
      reel *
        (0.043 * Math.sin(871 * phase + 1.3 * Math.cos(32 * phase)) +
          0.092 * noise * (0.5 + 0.5 * Math.cos(43 * phase))) +
      (t > 0.766 ? 0.124 * Math.sin(7826 * (t - 0.766)) * Math.exp(-32 * (t - 0.766)) : 0);
  }
  return buffer;
}

// Three small, original station stamps. Draw the same icon on the key
// and the ticket so a non-reader can match each one.
function stamp(c, index, x, y, size, color, bg) {
  c.save();
  c.translate(x, y);
  c.scale(size / 100, size / 100);
  c.fillStyle = bg;
  c.beginPath();
  c.arc(0, 0, 49, 0, 2 * Math.PI);
  c.fill();
  c.strokeStyle = color;
  c.fillStyle = color;
  c.lineWidth = 3.4;
  c.lineCap = 'round';
  c.lineJoin = 'round';
  function path(points, solid = false) {
    c.beginPath();
    for (const [x, y] of points) c.lineTo(x, y);
    solid ? c.fill() : c.stroke();
  }
  c.beginPath();
  c.arc(0, 0, 47, 0, 2 * Math.PI);
  c.stroke();
  path([
    [-28, 28],
    [28, 28],
  ]);
  if (!index) {
    path([
      [-22, 28],
      [-11, 6],
      [-6, -13],
      [0, -38],
      [6, -13],
      [11, 6],
      [22, 28],
    ]);
    path([
      [-14, 28],
      [-7, 18],
      [0, 15],
      [7, 18],
      [14, 28],
    ]);
    for (const [w, z] of [
      [16, 5],
      [9, -14],
    ])
      c.fillRect(-w, z, 2 * w, 5);
    for (const k of [-1, 1]) {
      path([
        [k * 11, 26],
        [k * 16, 17],
        [k * 10, 10],
        [-k * 6, -11],
      ]);
      c.fillRect(28 * k - 2, 8, 4, 17);
    }
  } else if (index === 1) {
    c.fillRect(-1.8, -37, 3.6, 21);
    for (let i = 0; i < 4; i++) {
      const z = -21 + i * 12,
        w = 13 + i * 3.6;
      c.fillRect(-w * 0.534, z, w * 1.068, 11);
      c.fillStyle = bg;
      for (let j = -1; j <= 1; j++) c.fillRect(j * 5 - 1, z + 4, 2, 6);
      c.fillStyle = color;
      path(
        [
          [-w - 3, z + 3],
          [-5, z - 2],
          [0, z - 5],
          [6, z - 2],
          [w + 3, z + 3],
          [w - 3, z + 5],
          [-w + 3, z + 5],
        ],
        true,
      );
    }
    c.fillRect(-19, 25, 38, 3);
  } else {
    c.beginPath();
    c.arc(18, -18, 9, 0, Math.PI * 2);
    c.fill();
    path(
      [
        [-38, 16],
        [-26, 9],
        [-9, -19],
        [4, -19],
        [21, 8],
        [37, 16],
      ],
      true,
    );
    c.fillStyle = bg;
    path(
      [
        [-17, 0],
        [-9, -14],
        [3, -14],
        [12, 0],
        [2, -6],
        [-2, -1],
        [-8, -6],
      ],
      true,
    );
    path([
      [-23, 21],
      [4, 21],
    ]);
    path([
      [13, 21],
      [28, 21],
    ]);
  }
  c.restore();
}

function texture(width, height, draw, trash) {
  const c = document.createElement('canvas');
  c.width = width;
  c.height = height;
  draw(c.getContext('2d'));
  const map = new T.CanvasTexture(c);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  trash.add(map);
  return map;
}
function receipt(ctx, index, serial) {
  const color = ink[index],
    paper = '#fcf4dd';
  ctx.fillStyle = paper;
  ctx.fillRect(0, 0, 768, 464);
  ctx.fillStyle = '#242c30';
  ctx.fillRect(24, 23, 720, 8);
  ctx.fillRect(24, 377, 720, 5);
  ctx.textBaseline = 'middle';
  ctx.textAlign = 'left';
  ctx.font = 'bold 31px monospace';
  ctx.fillText('KAI   /   40  2001', 37, 68);
  ctx.font = 'bold 92px system-ui';
  ctx.fillText(kanji[index], 32, 187);
  ctx.font = 'bold 64px system-ui';
  ctx.fillText(labels[index].toUpperCase(), 37, 303);
  ctx.font = 'bold 37px monospace';
  ctx.fillText('No. ' + String(serial).padStart(4, '0'), 41, 422);
  ctx.fillStyle = color;
  ctx.font = 'bold 32px system-ui';
  ctx.textAlign = 'right';
  ctx.fillText('kaitrain2   /   記念券', 734, 421);
  ctx.save();
  ctx.translate(558, 198);
  ctx.rotate(-0.107);
  stamp(ctx, index, 0, 0, 302, color, paper);
  ctx.restore();
  for (let i = 0; i < 28; i++) {
    ctx.fillRect(355, i * 17, 2, 8);
    ctx.fillStyle = '#a69e8a';
  }
  // Tiny ink gaps on the rubber seal and fibre in the ticket stock.
  for (let i = 0; i < 2117; i++) {
    ctx.fillStyle = i % 3 ? '#fff9e262' : '#67360030';
    ctx.fillRect((i * 17 + Math.floor(i / 37) * 71) % 768, (i * 223 + Math.floor(i / 53) * 29) % 464, 2, 1.5);
  }
}

export function tickets(scene, trash, tour) {
  const display = new T.Group();
  display.position.x = slotX;
  scene.add(display);
  const keys = [];
  const plane = (geometry, map) => {
    const paper = new T.MeshBasicMaterial({ map, side: T.DoubleSide, toneMapped: false });
    const mesh = new T.Mesh(geometry, paper);
    trash.add(geometry);
    trash.add(paper);
    display.add(mesh);
    return mesh;
  };
  for (let i = 0; i < 3; i++) {
    const map = texture(
      240,
      300,
      (c) => {
        c.fillStyle = ink[i];
        c.fillRect(0, 0, 240, 300);
        stamp(c, i, 120, 113, 206, '#fff6df', ink[i]);
        c.fillStyle = '#fff6df';
        c.font = '700 45px system-ui';
        c.textAlign = 'center';
        c.textBaseline = 'middle';
        c.fillText(labels[i], 120, 249, 217);
      },
      trash,
    );
    const key = plane(new T.PlaneGeometry(0.173, 0.218), map);
    key.position.set((i - 1) * 0.2, 2.342, -0.724);
    key.name = 'Stamp key ' + labels[i];
    keys.push(key);
  }

  // Feed a flexible strip past the lip of the slot. Only the exposed
  // portion gets geometry and its part of the printed side.
  const card = texture(768, 464, (c) => receipt(c, 0, 1), trash);
  const strips = 16;
  const sheet = plane(new T.PlaneGeometry(0.343, 0.209, 1, strips), card);
  sheet.visible = false;
  let previous = 0,
    city = -1,
    serial = 0,
    removing = false;
  function move(index, t) {
    display.visible = index >= 0;
    if (!display.visible) {
      previous = 0;
      city = -1;
      removing = false;
      return;
    }
    const changing = index !== city;
    if (changing || previous === 0) removing = false;
    else if (t < previous) removing = true;
    else if (t > previous) removing = false;
    if ((changing || previous === 0) && t > 0) {
      serial = (serial % 9999) + 1;
      sheet.name = 'Ticket ' + serial + ' ' + labels[index];
      receipt(card.image.getContext('2d'), index, serial);
      card.needsUpdate = true;
    }
    city = index;
    previous = t;
    for (const [i, key] of keys.entries()) {
      key.material.color.setScalar(i === index ? 1 : 0.724);
      key.position.z =
        -0.723 - (i === index && !removing && t < 0.18 ? 0.014 * Math.sin((Math.PI * t) / 0.18) : 0);
    }
    const out = removing ? 1 : T.MathUtils.smoothstep(t, 0.117, 0.845);
    sheet.visible = t > 0 && out > 0.003;
    if (!sheet.visible) return;
    const take = removing ? T.MathUtils.smoothstep(1 - t, 0, 0.75) : 0;
    const { position, uv } = sheet.geometry.attributes;
    for (let i = 0; i <= strips; i++) {
      const v = (out * i) / strips;
      const z = -0.686 + 0.029 * (1 - Math.exp(-10 * v)) + 0.038 * v * v + 0.321 * take;
      const y = 2.128 - 0.207 * v - 0.356 * take * take;
      for (let j = 0; j <= 1; j++) {
        position.setXYZ(2 * i + j, (j - 0.5) * 0.343 + 0.097 * take, y + (j - 0.5) * 0.064 * take, z);
        uv.setXY(2 * i + j, j, out - v);
      }
    }
    position.needsUpdate = uv.needsUpdate = true;
    sheet.geometry.computeBoundingSphere();
  }
  function pick(camera, ndc) {
    const ray = new T.Raycaster();
    ray.setFromCamera(ndc, camera);
    const point = ray.ray.intersectPlane(new T.Plane(new T.Vector3(0, 0, 1), 0.723), new T.Vector3());
    if (!point || Math.abs(point.x - slotX) > 0.349) return;
    if (point.y > 2.203 && point.y < 2.526)
      return Math.round(T.MathUtils.clamp((point.x - slotX) / 0.2 + 1, 0, 2));
    if (point.y >= 1.72 && point.y <= 2.203 && city >= 0) return city;
  }
  return { move, pick };
}
