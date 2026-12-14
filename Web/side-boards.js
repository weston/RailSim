import * as T from 'three';
import { stationNames } from './wayfinding.js';

// Services here are labels for the player's trip. The destination always
// comes from the ticket, including the return trip and opposing service.
const services = {
  N700S: ['のぞみ', 'NOZOMI', '#eed547'],
  E5: ['はやぶさ', 'HAYABUSA', '#00ad95'],
  E6: ['こまち', 'KOMACHI', '#e34454'],
  E7: ['かがやき', 'KAGAYAKI', '#5090dd'],
  0: ['ひかり', 'HIKARI', '#da3042'],
  100: ['ひかり', 'HIKARI', '#da3042'],
  200: ['やまびこ', 'YAMABIKO', '#208256'],
  300: ['のぞみ', 'NOZOMI', '#efcf38'],
  500: ['こだま', 'KODAMA', '#2876e6'],
  700: ['ひかり', 'HIKARI', '#e12c45'],
  800: ['つばめ', 'TSUBAME', '#b93f54'],
  923: ['検測', 'INSPECTION', '#ffdc32'],
  E4: ['Ｍａｘ', 'MAX', '#db467f'],
  E1: ['Ｍａｘ', 'MAX', '#008e82'],
  E8: ['つばさ', 'TSUBASA', '#975fee'],
  E3: ['つばさ', 'TSUBASA', '#9742c6'],
  E2: ['あさま', 'ASAMA', '#385faa'],
};
const local = ['普 通', 'LOCAL', '#318954'];

function atlas(code, destination, cars) {
  const paper = ['0', '100', '200', '300', '103', '201', '205', 'KiHa40'].includes(code);
  const c = document.createElement('canvas');
  c.width = 1024;
  c.height = 512;
  const g = c.getContext('2d');
  const [label, english, accent] = services[code] ?? local;
  const metal = g.createLinearGradient(0, 0, 0, 164);
  for (const [n, color] of [
    [0, '#65717a'],
    [0.05, '#dce4e8'],
    [0.25, '#788890'],
    [0.91, '#415357'],
    [1, '#d3dce1'],
  ])
    metal.addColorStop(n, color);
  g.fillStyle = metal;
  g.fillRect(0, 0, 1024, 164);
  g.fillStyle = '#141719';
  g.fillRect(7, 6, 1010, 152);
  g.fillStyle = paper ? '#f5eed9' : '#0c1319';
  g.fillRect(10, 10, 1004, 144);
  g.fillStyle = accent;
  g.fillRect(16, 15, 382, 134);
  g.fillStyle = ['923', 'N700S', '300'].includes(code) ? '#10151f' : '#fff';
  g.textAlign = 'center';
  g.textBaseline = 'middle';
  function line(str, x, y, size, w) {
    g.font = 'bold ' + size + 'px system-ui';
    g.fillText(str, x, y, w);
  }
  line(label, 206, 56, 72, 356);
  line(english, 206, 124, 40, 342);
  g.fillStyle = paper ? '#142436' : '#ffedbe';
  line(stationNames[destination] ?? destination, 708, 53, 79, 558);
  line(destination.toUpperCase(), 708, 123, 47, 566);
  if (!paper) {
    g.fillStyle = '#1b0c095f';
    for (let i = 10; i < 1015; i += 7) g.fillRect(i, 10, 1, 144);
    for (let i = 10; i < 155; i += 7) g.fillRect(10, i, 1004, 1);
  }
  // Enamel car numbers share one texture with the destination. A small
  // gutter stops neighbouring tiles bleeding together in the mip chain.
  const tile = (i) => [(i % 8) * 128 + 4, 176 + 128 * Math.floor(i / 8), 120, 120];
  for (let i = 0; i < cars; i++) {
    const [x, y] = tile(i);
    g.fillStyle = '#cad1d2';
    g.fillRect(x, y, 120, 120);
    g.fillStyle = paper ? '#f9f4e3' : services[code] ? '#163960' : '#253038';
    g.fillRect(x + 4, y + 4, 112, 112);
    g.fillStyle = paper ? '#101c2b' : '#ffffff';
    line(i + 1, x + 60, y + 64, 103, 98);
  }
  // Small painted equipment identity below the window line.
  for (let i = 0; i < cars; i++) {
    const x = (i % 8) * 128,
      y = 432 + 40 * Math.floor(i / 8);
    g.fillStyle = '#222e36';
    g.fillRect(x + 1, y + 1, 126, 38);
    g.fillStyle = '#e0e3db';
    line(code + '-' + String(i + 1).padStart(2, '0'), x + 64, y + 21, 26, 116);
  }
  const map = new T.CanvasTexture(c);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  return { map, tile };
}

// One draw call for both sides of all cars. Bake each small plate into
// its own coach frame. Only update positions when that frame changes.
export function carriageSigns(parent, coaches, code, destination, disposables) {
  if (!coaches[0]?.entries && coaches[0]?.doorCenter == null) return;
  const { map, tile } = atlas(code, destination, coaches.length);
  const led = new T.MeshBasicMaterial({ map, toneMapped: false });
  const points = [],
    uv = [],
    faces = [],
    ranges = [];
  for (const [i, coach] of coaches.entries()) {
    const start = points.length;
    const rear = i === coaches.length - 1;
    const sign = rear ? -1 : 1;
    const gates = coach.entries ?? [coach.doorCenter];
    const first = gates[0];
    function mark(x, z, w, h, [u, v, s, t]) {
      for (const side of [-1, 1]) {
        const n = points.length / 3;
        for (const [a, b] of [
          [0, 0],
          [1, 0],
          [1, 1],
          [0, 1],
        ]) {
          points.push(x + side * (0.5 - a) * w, side * coach.width * 1.678, z + (b - 0.5) * h);
          uv.push((u + 1 + a * (s - 2)) / 1024, 1 - (v + 1 + (1 - b) * (t - 2)) / 512);
        }
        faces.push(n, n + 1, n + 2, n, n + 2, n + 3);
      }
    }
    const city = !!coach.entries;
    const deck = code === 'E4' || code === 'E1' || (code === '100' && i !== 0 && !rear);
    // Clear an outward sliding door in its open position. On the Max and
    // Series 100 place the board above the steps, outside both window rows.
    const offset = city ? 1.49 : deck ? 0 : 2.874;
    mark(first - offset * sign, deck ? 3.624 : 3.316, 1.204, 0.213, [0, 0, 1024, 164]);
    for (const x of gates) {
      const pos = city ? [x + sign * 0.861, 2.933] : deck ? [x + 0.814, 3.624] : [x - sign * 2.109, 3.316];
      mark(...pos, 0.183, 0.183, tile(i));
    }
    mark(first - sign * (city ? 1.143 : deck ? 0.86 : 2.31), deck ? 1.89 : 1.338, 0.451, 0.121, [
      (i % 8) * 128 + 1,
      432 + 40 * Math.floor(i / 8) + 1,
      126,
      38,
    ]);
    ranges.push({ body: coach.body, start, end: points.length, last: new T.Matrix4().makeScale(0, 0, 0) });
  }
  const geom = new T.BufferGeometry();
  const position = new T.BufferAttribute(new Float32Array(points.length), 3).setUsage(T.DynamicDrawUsage);
  geom.setAttribute('position', position);
  geom.setAttribute('uv', new T.Float32BufferAttribute(uv, 2));
  geom.setIndex(faces);
  const boards = new T.Mesh(geom, led);
  boards.frustumCulled = false;
  parent.add(boards);
  disposables.push(map, led);
  const temp = new T.Vector3();
  return () => {
    let changed = false;
    for (const { body, start, end, last } of ranges) {
      if (last.equals(body.matrix)) continue;
      last.copy(body.matrix);
      for (let j = start; j < end; j += 3)
        temp.fromArray(points, j).applyMatrix4(last).toArray(position.array, j);
      changed = true;
    }
    if (changed) position.needsUpdate = true;
  };
}
