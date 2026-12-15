import * as T from 'three';
import { stationNames } from './wayfinding.js';

// Both end cars share a destination and a texture atlas. Each cab has one
// draw for the bilingual LED and the smaller run number below the glass.
export function commuterSigns(coaches, series, destination, disposables, sign) {
  const loop = series === 'E235';
  const rapid = series === 'Chuo';
  const wide = loop || rapid || series === 'E233';
  const printed = ['103', '201', '205', 'KiHa40'].includes(series);
  const c = document.createElement('canvas');
  c.width = 768;
  c.height = 216;
  const ctx = c.getContext('2d');
  ctx.fillStyle = printed ? '#29312e' : '#0c1016';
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
  ctx.fillStyle = printed ? '#fff7dc' : '#ffdd97';
  ctx.font = 'bold 70px system-ui';
  ctx.fillText(stationNames[destination] ?? destination, 497, 49, 505);
  ctx.font = '650 38px system-ui';
  ctx.fillText(destination.toUpperCase(), 497, 110, 501);
  ctx.fillStyle = printed ? '#eee9d7' : '#b5ddff';
  ctx.font = '500 55px monospace';
  const run = {
    E235: '1431G',
    E233: '1525E',
    Chuo: '1325T',
    G1000: '77',
    OM400: '14',
    KiHa40: '452D',
    103: '125A',
    201: '64A',
    205: '701',
  };
  ctx.fillText(run[series], 122, 178);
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
  function display({ x, y, z, width: w, height: h }, left, u, v, top) {
    const n = pos.length / 3;
    for (const [dy, dz] of [
      [-1, -1],
      [1, -1],
      [1, 1],
      [-1, 1],
    ]) {
      pos.push(x, y + (dy * w) / 2, z + (dz * h) / 2);
      uv.push(dy < 0 ? left : u, dz < 0 ? v : top);
    }
    indices.push(n, n + 1, n + 2, n, n + 2, n + 3);
  }
  display(sign.destination, wide ? 0 : 237 / 768, 1, 1 / 3, 1);
  display(sign.number, 0, 244 / 768, 0, 1 / 3);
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
}
