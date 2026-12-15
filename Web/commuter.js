import * as T from 'three';
import { serviceCurtain } from './headboard.js';
import { stationNames, stationSign } from './wayfinding.js';

// Both end cars share a destination and a texture atlas. Each cab has one
// draw for the bilingual LED and the smaller run number below the glass.
export function commuterSigns(coaches, series, destination, disposables, sign) {
  const loop = series === 'E235';
  const rapid = series === 'Chuo';
  const osaka = series === '323';
  const metro400 = series === 'OM400' && coaches.length === 6;
  const yate25 = series === '205' && coaches.length === 11;
  const chuoBlind = series === '201' && coaches.length === 10;
  const farewell = series === '103' && coaches.length === 10;
  const wide = loop || rapid || series === 'E233';
  const printed = ['103', '201', '205', 'KiHa40'].includes(series);
  const c = document.createElement('canvas');
  c.width = 768;
  c.height = 216;
  const ctx = c.getContext('2d');
  ctx.fillStyle = farewell ? '#ede8db' : printed ? '#29312e' : '#0c1016';
  ctx.fillRect(0, 0, c.width, c.height);
  ctx.fillStyle = rapid ? '#9e3b08' : loop ? '#234426' : '#144325';
  ctx.fillRect(13, 11, 218, 122);
  ctx.fillStyle = rapid ? '#fff6cd' : loop ? '#c0ff7e' : '#68ff8d';
  ctx.textBaseline = 'middle';
  ctx.textAlign = 'center';
  ctx.font = 'bold 60px system-ui';
  ctx.fillText(rapid ? '快 速' : '普 通', 122, 53, 192);
  ctx.font = 'bold 34px system-ui';
  ctx.fillText(rapid ? 'RAPID' : 'LOCAL', 122, 106);
  ctx.fillStyle = farewell ? '#232722' : printed ? '#fff7dc' : metro400 ? '#dcecff' : '#ffdd97';
  ctx.font = 'bold 70px system-ui';
  ctx.fillText(stationNames[destination] ?? destination, 497, 49, 505);
  ctx.font = '650 38px system-ui';
  ctx.fillText(destination.toUpperCase(), 497, 110, 501);
  ctx.fillStyle = yate25
    ? '#ffbd63'
    : chuoBlind
      ? '#90cd6d'
      : farewell
        ? '#232722'
        : printed
          ? '#eee9d7'
          : '#b5ddff';
  ctx.font = '500 55px monospace';
  const run = {
    E235: '1431G',
    E233: '1525E',
    Chuo: '1325T',
    G1000: '77',
    G1140: '71',
    OM400: '14',
    KiHa40: '452D',
    103: farewell ? '25' : '125A',
    201: chuoBlind ? '09T' : '64A',
    205: yate25 ? '56G' : '701',
  };
  if (osaka) {
    // The class display is above the central escape door. The smaller
    // windscreen above the guard carries the destination by itself.
    ctx.fillStyle = '#9c1c2f';
    ctx.fillRect(19, 11, 206, 121);
    ctx.fillStyle = '#faf9eb';
    ctx.font = 'bold 66px system-ui';
    ctx.fillText('普 通', 122, 52, 189);
    ctx.font = 'bold 36px system-ui';
    ctx.fillText('LOCAL', 122, 110, 187);
  } else ctx.fillText(run[series], 122, 178);
  // A small six-door notice occupies the unused part of the atlas
  // below the destination blind. Put it on the cab skirt under the glass.
  if (yate25) {
    ctx.fillStyle = '#1b3023';
    ctx.fillRect(303, 145, 217, 71);
    ctx.fillStyle = '#cee1be';
    ctx.fillRect(306, 147, 211, 67);
    ctx.fillStyle = '#2e7240';
    ctx.font = '900 60px system-ui';
    ctx.fillText('6', 332, 180);
    ctx.font = 'bold 31px system-ui';
    ctx.fillText('DOORS', 431, 171);
    for (let i = 0; i < 6; i++) {
      const x = 359 + i * 23;
      ctx.fillRect(x, 190, 8, 16);
      ctx.fillRect(x + 9, 190, 8, 16);
    }
  }
  if (!printed) {
    ctx.fillStyle = '#0b160c55';
    for (let x = 0; x < 768; x += 6) ctx.fillRect(x, 0, 1, c.height);
    for (let y = 0; y < c.height; y += 6) ctx.fillRect(0, y, 768, 1);
  }
  const map = new T.CanvasTexture(c);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  const led = new T.MeshBasicMaterial({ map, toneMapped: false });
  const pos = [],
    uv = [],
    indices = [];
  function display({ x, y, z, width: w, height: h, slope = 0 }, left, u, v, top) {
    const n = pos.length / 3;
    for (const [dy, dz] of [
      [-1, -1],
      [1, -1],
      [1, 1],
      [-1, 1],
    ]) {
      pos.push(x + (dy * w * slope) / 2, y + (dy * w) / 2, z + (dz * h) / 2);
      uv.push(dy < 0 ? left : u, dz < 0 ? v : top);
    }
    indices.push(n, n + 1, n + 2, n, n + 2, n + 3);
  }
  display(sign.destination, wide ? 0 : 237 / 768, 1, 1 / 3, 1);
  if (!metro400) display(sign.number, 0, 244 / 768, osaka ? 1 / 3 : 0, osaka ? 1 : 1 / 3);
  if (yate25) {
    display({ x: 0.005, y: 0.304, z: 2.213, width: 0.471, height: 0.161 }, 303 / 768, 520 / 768, 0, 71 / 216);
  }
  const unit = new T.BufferGeometry();
  unit.setAttribute('position', new T.Float32BufferAttribute(pos, 3));
  unit.setAttribute('uv', new T.Float32BufferAttribute(uv, 2));
  unit.setIndex(indices);
  coaches[0].body.add(new T.Mesh(unit, led));
  if (coaches.length > 1) {
    const rear = coaches.at(-1);
    const board = new T.Mesh(unit, led);
    board.rotation.z = Math.PI;
    board.position.x = -rear.length;
    rear.body.add(board);
  }
  disposables.push(map, led);
  if (chuoBlind) return serviceCurtain(coaches, disposables, true);
}

// A short two-note cue over the sound of the leaf tracks, played through
// the game mixer. Only the explicit interior test triggers the chime.
function doorCue(opening) {
  const cache = new WeakMap();
  return (ctx) => {
    if (cache.has(ctx)) return cache.get(ctx);
    const rate = ctx.sampleRate;
    const out = ctx.createBuffer(1, Math.ceil(rate * 1.13), rate);
    const channel = out.getChannelData(0);
    let seed = 323;
    let rumble = 0;
    const ring = (t, hz, decay) =>
      t <= 0 ? 0 : Math.min(250 * t, 1) * Math.exp(-decay * t) * Math.sin(t * hz * 2 * Math.PI);
    for (let i = 0; i < channel.length; i++) {
      const t = i / rate;
      seed = (Math.imul(1664525, seed) + 1013904223) >>> 0;
      rumble += (seed / 2147483648 - 1 - rumble) * Math.min(1, 4050 / rate);
      const travel = Math.sin(Math.PI * Math.min(1, Math.max(0, (t - 0.071) / 0.84)));
      const latch = t - (opening ? 0.917 : 0.846);
      channel[i] =
        (0.141 * (ring(t, opening ? 622 : 830, 8.6) + ring(t - 0.173, opening ? 830 : 622, 8.6)) +
          0.069 * rumble * travel +
          0.036 * ring(t, 162, 27) +
          0.122 * ring(latch, 129, 26) +
          0.055 * ring(latch - 0.035, 231, 31)) *
        Math.min(1, (channel.length - i) / (rate * 0.052));
    }
    cache.set(ctx, out);
    return out;
  };
}
export const openChime = doorCue(true);
export const closeChime = doorCue(false);

// Removable platform on the inspection track. Build only on the first
// door test. One batch for the steelwork, tiles, seats and tactile paving.
export function inspectionStop(origin, destination, code, trash) {
  const root = new T.Group();
  root.name = 'Test platform';
  const matrix = new T.Matrix4();
  const parts = [];
  const line =
    code === '323' ? 0xed5e21 : code === 'G1000' ? 0xef9211 : code === 'OM400' ? 0x0dbc69 : 0x87bf32;
  // Match the platform to the narrower Ginza body.
  if (code === 'G1000') root.position.y = -0.262;
  if (code === 'OM400') root.position.y = -0.146;
  const block = (finish, x, y, z, w, d, h, rake = 0) => {
    matrix
      .makeRotationX(rake)
      .scale(new T.Vector3(w, d, h))
      .setPosition(x, y, z);
    parts.push([matrix.clone(), new T.Color(finish)]);
  };
  const rail = 0x55606c;
  block(0x49565a, 0, 3.695, 1.036, 17.94, 4.13, 0.35);
  block(0x323e40, 0, 5.651, 2.552, 17.94, 0.151, 2.711);
  for (let i = -7; i <= 7; i++) {
    const x = i * 1.197;
    block(0xd3d8d2, x, 5.539, 2.504, 1.187, 0.101, 2.476);
    block(0xc6c6bb, x, 3.798, 1.219, 1.189, 3.786, 0.027);
    block(0xe9ece9, x, 1.744, 1.219, 1.188, 0.22, 0.048);
    block(0x768184, x, 1.875, 1.217, 1.189, 0.047, 0.023);
    block(0xe7b62f, x, 2.297, 1.236, 1.189, 0.296, 0.012);
    for (let j = -5; j <= 5; j++)
      for (let k = -1; k <= 1; k++)
        block(0xf6c43a, x + j * 0.106, 2.297 + k * 0.079, 1.244, 0.035, 0.034, 0.007);
  }
  block(line, 0, 5.483, 2.377, 17.95, 0.025, 0.11);
  block(rail, 0, 5.448, 1.373, 17.95, 0.128, 0.282);
  block(0x959f9d, 0, 5.44, 2.142, 17.95, 0.048, 0.036);
  for (let i = -3; i <= 3; i++) {
    const x = (i + 0.5) * 2.394;
    block(rail, x, 5.29, 2.531, 0.221, 0.292, 2.608);
    block(0xa4aead, x, 5.132, 2.534, 0.176, 0.058, 2.598);
  }
  for (let i = -2; i <= 2; i++) {
    const x = i * 0.489;
    block(0x444e57, x, 4.904, 1.482, 0.156, 0.334, 0.526);
    block(0x29495a, x, 4.887, 1.669, 0.473, 0.463, 0.078);
    block(0x466777, x, 5.127, 1.899, 0.473, 0.079, 0.453, -0.18);
    for (let j = 0; j < 5; j++) block(0x344751, x, 4.722 + j * 0.062, 1.712, 0.429, 0.011, 0.008);
    block(0x788083, x, 5.039, 2.065, 0.449, 0.016, 0.029);
  }
  block(rail, 0, 5.308, 2.765, 2.267, 0.199, 0.724);
  block(0xd3dad9, 0, 5.205, 2.77, 2.202, 0.027, 0.663);
  const metal = new T.MeshStandardMaterial({ roughness: 0.527, metalness: 0.23 });
  const fitting = new T.InstancedMesh(new T.BoxGeometry(), metal, parts.length);
  parts.forEach(([placement, color], i) => {
    fitting.setMatrixAt(i, placement);
    fitting.setColorAt(i, color);
  });
  fitting.receiveShadow = true;
  root.add(fitting);
  const map = new T.CanvasTexture(
    stationSign(
      document.createElement('canvas'),
      origin,
      destination,
      code === 'G1000' ? '#b35001' : undefined,
    ),
  );
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  const lit = new T.MeshBasicMaterial({ map, toneMapped: false });
  const sign = new T.Mesh(new T.PlaneGeometry(2.15, 0.605), lit);
  sign.rotation.x = Math.PI / 2;
  sign.position.set(0, 5.185, 2.77);
  root.add(sign);
  for (const resource of [metal, map, lit]) trash.add(resource);
  return root;
}
