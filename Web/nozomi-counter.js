import * as T from 'three';
import { Sculpt } from './sculpt.js';

// A miniature tasting at the short-lived service counter in car 7.
// The cartons use original labels, with no historical brand artwork.
const choices = [
  ['Vanilla', 'バニラ', '#203d86', 0xffe9bc],
  ['Matcha', '抹茶', '#285c36', 0xa3b460],
  ['Strawberry', 'いちご', '#ad2949', 0xf6a69e],
];
const center = 20.713;
export function counterView(car) {
  return {
    box: true,
    counter: true,
    car: 6,
    count: choices.length,
    title: 'Ice cream',
    label: 'Choose an ice cream',
    eye: 2.735,
    side: -0.984,
    yaw: -Math.PI / 2,
    tilt: -0.26,
    select(n) {
      this.x = -car.offset - center;
      this.index = n;
      this.station = choices[n][0];
      this.meal = choices[n][0];
      this.open = false;
      this.progress = 0;
    },
  };
}

function printed(i) {
  const c = document.createElement('canvas');
  c.width = c.height = 512;
  const g = c.getContext('2d');
  const [name, script, color] = choices[i];
  const circle = (r, fill) => {
    g.beginPath();
    g.arc(256, 256, r, 0, Math.PI * 2);
    g.fillStyle = fill;
    g.fill();
  };
  circle(264, color);
  circle(224, '#f1ba61');
  circle(218, '#fff8e4');
  circle(204, color);
  g.fillStyle = '#fff8e4';
  g.beginPath();
  g.moveTo(126, 174);
  g.lineTo(331, 174);
  g.bezierCurveTo(309, 141, 278, 128, 249, 128);
  g.lineTo(126, 128);
  g.closePath();
  g.fill();
  g.fillStyle = color;
  for (let j = 0; j < 4; j++) g.fillRect(135 + j * 26, 137, 17, 17);
  g.beginPath();
  g.moveTo(241, 137);
  g.lineTo(277, 137);
  g.lineTo(304, 154);
  g.lineTo(249, 154);
  g.fill();
  g.fillStyle = '#fff8e4';
  g.fillRect(123, 184, 259, 5);
  g.textAlign = 'center';
  g.font = 'bold 66px sans-serif';
  g.fillText(script, 256, 265);
  g.font = 'italic 59px Georgia, serif';
  g.fillText(name, 256, 329, 314);
  g.fillStyle = '#ffe4aa';
  g.font = 'bold 21px sans-serif';
  g.fillText('I C E   C R E A M', 256, 385);
  const t = new T.CanvasTexture(c);
  t.colorSpace = T.SRGBColorSpace;
  return t;
}

export function iceCream(shell, shop, trash) {
  const keep = (item) => {
    trash.add(item);
    return item;
  };
  const frame = new T.Group();
  frame.position.x = -center;
  frame.rotation.z = Math.PI;
  shell.add(shop, frame);
  const surface = keep(
    new T.MeshStandardMaterial({ vertexColors: true, roughness: 0.64, side: T.DoubleSide }),
  );
  function piece(parent, geometry, mat, x = 0, y = 0, z = 0) {
    const m = new T.Mesh(keep(geometry), mat);
    m.position.set(x, y, z);
    m.castShadow = m.receiveShadow = true;
    parent.add(m);
    return m;
  }
  const tray = new Sculpt();
  tray.box([0, -0.062, 2.344], [0.723, 0.336, 0.021], 0xc39867, 0.006);
  tray.box([0, -0.062, 2.356], [0.703, 0.316, 0.005], 0xfff0cd, 0.002);
  for (const k of [-1, 1]) {
    tray.box([k * 0.356, -0.062, 2.36], [0.009, 0.336, 0.021], 0x815026, 0.003);
    tray.box([0, -0.062 + 0.163 * k, 2.36], [0.71, 0.009, 0.021], 0x815026, 0.003);
  }
  piece(frame, tray.finish(), surface);
  const lids = [],
    desserts = [],
    bites = [];
  const places = [-0.212, 0, 0.212];
  const shadow = keep(
    new T.MeshBasicMaterial({ color: 0x682a13, transparent: true, opacity: 0.369, depthWrite: false }),
  );
  for (const [i, [, , color, flavor]] of choices.entries()) {
    const x = places[i],
      y = -0.068,
      z = 2.359;
    piece(frame, new T.CircleGeometry(0.078, 36), shadow, x + 0.006, y + 0.003, z);
    const cup = new Sculpt(),
      paint = parseInt(color.slice(1), 16);
    const ring = (s, points, tone) =>
      s.loft(
        points.map(([r, h]) => [h, 0, 0, r, r]),
        44,
        tone,
      );
    ring(
      cup,
      [
        [0.057, 0],
        [0.06, 0.003],
        [0.059, 0.012],
        [0.07, 0.079],
        [0.071, 0.088],
        [0.067, 0.089],
      ],
      0xfaf1d8,
    );
    ring(
      cup,
      [
        [0.06, 0.013],
        [0.07, 0.073],
      ],
      paint,
    );
    for (const h of [0.02, 0.065]) {
      const r = 0.0585 + 0.167 * h;
      ring(
        cup,
        [
          [r, h],
          [r + 0.0008, h + 0.004],
        ],
        0xffd572,
      );
    }
    for (let j = 0; j < 28; j++) {
      let a = (j * Math.PI) / 14;
      cup.shell([0.065 * Math.sin(a), 0.065 * Math.cos(a), 0.044], [0.003, 0.003, 0.004], 0xf8d288, 0, 8);
    }
    // Helical ridges from the nozzle. The cup gets a slight hollow
    // under the tip of the spoon. The seeds are set into the ridges.
    function fold(r, angle) {
      const wave = angle + r * 273;
      return (
        0.0844 +
        0.0019 * Math.cos(wave) * Math.sin(r * 46) +
        0.00041 * Math.sin(13 * angle + 871 * r) -
        0.0031 * Math.pow(r / 0.068, 6) -
        0.0065 * Math.exp((-r * r) / 0.00028)
      );
    }
    cup.grid(
      31,
      56,
      (j, n) => {
        const r = 0.068 - (0.06799 * j) / 30,
          a = (n * Math.PI) / 28;
        cup.vertex(
          [r * Math.cos(a), r * Math.sin(a), fold(r, a)],
          flavor,
          0,
          0,
          0,
          0.967 + 0.045 * Math.cos(a + r * 273) - 0.145 * Math.exp((-r * r) / 0.00026),
        );
      },
      true,
    );
    const flecks = i === 0 ? 0x99683b : i === 1 ? 0x457c32 : 0xc53936;
    for (let n = 1; n < 40; n++) {
      const a = 2.39996 * n,
        r = 0.06 * Math.sqrt(n / 40),
        w = i === 0 ? 0.0006 : i === 1 ? 0.0012 : 0.0026;
      cup.shell([r * Math.cos(a), r * Math.sin(a), fold(r, a)], [w, w * 0.751, w * 0.721], flecks, 0, 8);
    }
    piece(frame, cup.finish(), surface, x, y, z);
    const lid = new T.Group();
    lid.position.set(x, y + 0.073, z + 0.083);
    frame.add(lid);
    const rim = new Sculpt();
    ring(
      rim,
      [
        [0.07, 0],
        [0.074, 0],
        [0.075, 0.009],
        [0.074, 0.013],
        [0.071, 0.014],
        [0.068, 0.012],
        [0.067, 0.009],
        [0.000001, 0.009],
      ],
      0xf0c379,
    );
    piece(lid, rim.finish(), surface, 0, -0.073);
    const paper = keep(new T.MeshStandardMaterial({ map: keep(printed(i)), roughness: 0.459 }));
    const cap = piece(lid, new T.CircleGeometry(0.07, 48), paper, 0, -0.073, 0.011);
    cap.name = 'Ice cream ' + i;
    lids.push(lid);
    const spoon = new Sculpt();
    spoon.box([0, 0, 0], [0.021, 0.139, 0.004], 0xe7bd86, 0.002);
    spoon.shell([0, 0.082, 0], [0.016, 0.025, 0.002], 0xf0cb8d, 0, 20);
    spoon.shell([0, -0.066, 0], [0.011, 0.009, 0.002], 0xe7bd86, 0, 14);
    const handle = new T.Group();
    frame.add(handle);
    piece(handle, spoon.finish(), surface, 0, -0.082, 0);
    const bite = new Sculpt();
    bite.shell([0, 0, 0.009], [0.015, 0.02, 0.012], flavor, 0, 26);
    for (let j = 0; j < 19; j++) {
      const a = (j * 2 * Math.PI) / 19;
      bite.shell(
        [0.012 * Math.cos(a), 0.018 * Math.sin(a), 0.008 + 0.0025 * Math.sin(a * 4)],
        [0.004, 0.005, 0.005],
        flavor,
        0,
        10,
      );
      if (j % 3 === 1)
        bite.shell([0.009 * Math.cos(a), 0.013 * Math.sin(a), 0.016], [0.0015, 0.0014, 0.0011], flecks, 0, 8);
    }
    const scoop = piece(handle, bite.finish(), surface);
    scoop.name = 'Spoonful ' + i;
    bites.push(scoop);
    desserts.push(handle);
  }
  return {
    set(view) {
      shop.visible = frame.visible = !!view?.counter;
      if (!frame.visible) return;
      for (let i = 0; i < lids.length; i++) {
        const t = i === view.index ? view.progress : 0;
        lids[i].rotation.x = -2.064 * t;
        const spoon = desserts[i];
        const u = T.MathUtils.smoothstep(t, 0.112, 0.723),
          v = T.MathUtils.smoothstep(t, 0.706, 1);
        spoon.position.set(
          places[i] + 0.09 * (1 - u) + 0.007 * v,
          -0.022 - 0.046 * u - 0.006 * v,
          2.364 + 0.073 * u + 0.089 * Math.sin(u * Math.PI) + 0.054 * v,
        );
        spoon.rotation.set(-0.472 * u + 0.156 * v, 0, -0.14 + 0.943 * u + 0.297 * v, 'ZXY');
        bites[i].visible = t > 0.672;
        bites[i].scale.setScalar(T.MathUtils.smoothstep(t, 0.672, 0.827));
      }
    },
    hit(ray) {
      if (!frame.visible) return;
      const local = ray.clone().applyMatrix4(frame.matrixWorld.clone().invert());
      if (local.direction.z >= -0.001) return;
      const point = local.at((2.448 - local.origin.z) / local.direction.z, new T.Vector3());
      const i = places.findIndex((x) => Math.abs(point.x - x) < 0.105);
      return i >= 0 && Math.abs(point.y + 0.068) < 0.183 ? i : undefined;
    },
  };
}
