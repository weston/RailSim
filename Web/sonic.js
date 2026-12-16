import * as T from 'three';
import { file } from './files.js';
import { veneer } from './finish.js';
import { roomList, roomTour } from './rooms.js';

// SM11 starts with twelve Green seats and a separate seven-row
// ordinary saloon, both in the same car. The last car faces back.
export function sonicTour(cars) {
  const { rooms, stop } = roomList(cars);
  const front = cars[0];
  stop(0, 'Green Car', front.greenStart - 0.449, 2.358, 0.252, Math.PI - 0.018, -0.178);
  stop(0, 'Front row', front.greenStart + 0.025, 2.486, 0.036, 0, 0.107, { partition: true });
  stop(0, 'Window table', front.greenStart + 2 * front.greenPitch + 0.028, 2.319, 0.95, -0.274, -0.671, {
    table: true,
  });
  for (const [i, c] of cars.entries()) {
    const rear = i === 5;
    const from = rear ? c.span - c.start - (c.rows - 1) * c.pitch : c.start;
    const side = i % 2 ? 1 : -1;
    if (i === 2 || i === 4) stop(i, 'Gallery', 1.467, 2.32, -0.842, -Math.PI / 2, -0.049, { gallery: true });
    stop(i, i === 2 ? 'Quiet car' : 'Ordinary', from - 0.206, 2.36, 0, Math.PI, -0.183);
    stop(i, 'Window seat', from + 3 * c.pitch - 0.053, 2.343, side * 0.979, side * 1.127, -0.159);
  }
  return roomTour('885 White Sonic', rooms, {
    tilting: true,
    pendulum: true,
    stopAt: 'partition',
    pass: 'beppu',
  });
}

// The single seats have one semicircular leaf against the wall. Each
// pair shares a two-sided pedestal. Rotate the two halves in opposite
// directions and keep the rim of each cup inset on the moving surface.
export function sonicTables(car, body, dispose) {
  const wood = veneer({ name: 'Sonic table', rgb: 0xc9853d, rough: 0.32, metal: 0.026 });
  const trim = new T.MeshStandardMaterial({ color: 0x888278, roughness: 0.28, metalness: 0.8 });
  const outline = new T.Shape();
  outline.moveTo(-0.207, 0);
  outline.lineTo(0.207, 0);
  outline.bezierCurveTo(0.221, 0.209, 0.112, 0.304, 0, 0.304);
  outline.bezierCurveTo(-0.112, 0.304, -0.221, 0.209, -0.207, 0);
  const slab = new T.ExtrudeGeometry(outline, {
    depth: 0.014,
    curveSegments: 12,
    bevelEnabled: true,
    bevelSegments: 2,
    bevelSize: 0.004,
    bevelThickness: 0.003,
  });
  slab.translate(0, 0, -0.007);
  const rim = new T.TorusGeometry(0.046, 0.0025, 6, 40);
  rim.translate(0.055, 0.122, 0.011);
  const hinge = new T.CylinderGeometry(0.012, 0.012, 0.37, 10);
  hinge.rotateZ(Math.PI / 2);
  const meshes = [slab, rim, hinge].map((g, i) => {
    const m = new T.InstancedMesh(g, i ? trim : wood, 12);
    m.receiveShadow = m.castShadow = true;
    m.boundingSphere = new T.Sphere(new T.Vector3(-7, 0, 1.84), 3.46);
    body.add(m);
    dispose(m);
    dispose(m.material);
    return m;
  });
  const board = meshes[0];
  meshes[1].instanceMatrix = meshes[2].instanceMatrix = board.instanceMatrix;
  const transform = new T.Matrix4(),
    fold = new T.Matrix4();
  let last;
  function setTable(state) {
    if (last === state) return false;
    last = state;
    const t = T.MathUtils.smoothstep(state, 0, 1);
    const a = Math.PI * 0.5 * (t - 1);
    fold.makeRotationX(a);
    board.name = t === 1 ? 'Sonic tables open' : t === 0 ? 'Sonic tables down' : 'Sonic tables moving';
    for (let i = 0; i < 12; i++) {
      const single = i % 3 === 0,
        side = i % 3 === 1 ? -1 : 1;
      const x = car.greenStart + Math.floor(i / 3) * car.greenPitch;
      const y = (single ? -1.397 : 0.769) * car.width;
      transform.makeRotationZ(side === 1 ? 0 : Math.PI).multiply(fold);
      transform.setPosition(-x + 0.32, y + side * 0.063, 1.855);
      board.setMatrixAt(i, transform);
    }
    board.instanceMatrix.needsUpdate = true;
    return true;
  }
  setTable.hit = (ray) => ray.intersectObject(board).length > 0;
  return setTable;
}

// Make the two end lobbies into a small gallery of Kyushu trains.
// Use the game's own shop photos. Only load pictures when visiting.
const prints = [
  ['800', '800 Tsubame', 'Shinkansen'],
  ['Hito', 'SL Hitoyoshi', '58654'],
  ['Kamome', 'Kamome', 'N700S'],
  ['Stars', 'Seven Stars', 'Kyushu'],
  ['885', 'White Sonic', '885 series'],
  ['KiHa40', 'KiHa 40', 'Local'],
];
export function sonicGallery(coaches, trash, invalidate) {
  const albums = new Map();
  let disposed = false;
  trash.add({
    dispose() {
      disposed = true;
    },
  });
  function print(i) {
    if (albums.has(i)) return albums.get(i);
    const [code, name, line] = prints[i];
    const canvas = document.createElement('canvas');
    canvas.width = 512;
    canvas.height = 617;
    const ctx = canvas.getContext('2d');
    ctx.fillStyle = '#f6f2e6';
    ctx.fillRect(0, 0, 512, 617);
    ctx.textAlign = 'center';
    ctx.fillStyle = '#142b4b';
    ctx.font = '500 22px system-ui';
    ctx.fillText('K Y U S H U', 256, 63);
    ctx.fillRect(231, 83, 50, 3);
    ctx.font = '600 40px system-ui';
    ctx.fillText(name, 256, 465);
    ctx.font = '23px system-ui';
    ctx.fillText(line, 256, 514);
    ctx.fillStyle = '#ae4233';
    ctx.fillRect(235, 550, 42, 6);
    const texture = new T.CanvasTexture(canvas);
    texture.colorSpace = T.SRGBColorSpace;
    texture.anisotropy = 4;
    trash.add(texture);
    const material = new T.MeshStandardMaterial({
      name: 'Sonic photo ' + code,
      map: texture,
      emissiveMap: texture,
      emissive: 0x7f7a79,
      roughness: 0.68,
    });
    trash.add(material);
    albums.set(i, material);
    const image = new Image();
    image.onload = () => {
      if (disposed) return;
      ctx.drawImage(image, 31, 111, 450, 280);
      texture.needsUpdate = true;
      invalidate();
    };
    image.src = file('Art/Fleet/' + code + '.jpg');
    return material;
  }
  const panel = new T.PlaneGeometry(0.642, 0.799);
  const pairs = new Map();
  let active;
  function display(room, page) {
    active = undefined;
    if (!room?.gallery) return;
    const i = room.car;
    if (!pairs.has(i)) {
      const pair = [];
      for (let j = 0; j < 2; j++) {
        const m = new T.Mesh(panel, print((page * 2 + j) % prints.length));
        m.name = 'Sonic print';
        m.rotation.set(Math.PI / 2, Math.PI, 0);
        m.position.set(-1.467 + (j ? -0.62 : 0.62), -1.27 * coaches[i].width, 2.232);
        coaches[i].body.add(m);
        pair.push(m);
      }
      pairs.set(i, pair);
    }
    active = pairs.get(i);
    active.forEach((m, j) => (m.material = print((page * 2 + j) % prints.length)));
  }
  display.hit = (ray) => active && ray.intersectObjects(active).length > 0;
  return display;
}
