import * as T from 'three';
import { stationNames } from './wayfinding.js';
import { Sculpt } from './sculpt.js';

// A route-specific LED unit fits over the static Chuo plate. Its geometry
// is shared across both directions while the destination follows the trip.
export function shonanCab(body, trip, disposables) {
  const c = document.createElement('canvas');
  c.width = 768;
  c.height = 144;
  const ctx = c.getContext('2d');
  ctx.fillStyle = '#0c1016';
  ctx.fillRect(0, 0, c.width, c.height);
  ctx.fillStyle = '#144325';
  ctx.fillRect(13, 11, 218, 122);
  ctx.fillStyle = '#68ff8d';
  ctx.textBaseline = 'middle';
  ctx.textAlign = 'center';
  ctx.font = 'bold 60px system-ui';
  ctx.fillText('普 通', 122, 53, 192);
  ctx.font = 'bold 34px system-ui';
  ctx.fillText('LOCAL', 122, 106);
  ctx.fillStyle = '#ffdd97';
  ctx.font = 'bold 70px system-ui';
  ctx.fillText(stationNames[trip.destination], 497, 49, 505);
  ctx.font = '650 38px system-ui';
  ctx.fillText(trip.destination.toUpperCase(), 497, 110, 501);
  ctx.fillStyle = '#0b160c55';
  for (let x = 0; x < 768; x += 6) ctx.fillRect(x, 0, 1, 144);
  for (let y = 0; y < 144; y += 6) ctx.fillRect(0, y, 768, 1);
  const map = new T.CanvasTexture(c);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  const led = new T.MeshBasicMaterial({ map, toneMapped: false });
  const board = new T.Mesh(new T.PlaneGeometry(1.43, 0.281), led);
  board.rotation.order = 'ZXY';
  board.rotation.x = Math.PI / 2;
  board.rotation.z = Math.PI / 2;
  board.position.set(-0.141, 0, 3.55);
  body.add(board);
  const sculpt = new Sculpt(),
    trim = 0x273039,
    steel = 0x889aa3,
    seal = 0x0d1b24;
  sculpt.box([-0.171, 0, 3.55], [0.056, 1.5, 0.312], trim, 0.009);
  for (const side of [-1, 1]) {
    for (const z of [3.441, 3.659])
      sculpt.box([-0.136, 0.731 * side, z], [0.009, 0.012, 0.013], steel, 0.002);
    for (const y of [1.044, 1.242]) {
      sculpt.box([-0.314, side * y, 3.543], [0.068, 0.18, 0.216], seal, 0.023);
      sculpt.box([-0.278, side * y, 3.451], [0.028, 0.162, 0.013], steel, 0.004);
    }
    for (const y of [0.45, 0.99, 1.22]) {
      const x = -(0.026 + (0.148 * y * y) / 2);
      sculpt.box([x - 0.023, side * y, 1.223], [0.035, 0.065, 0.036], steel, 0.006);
    }
  }
  const paint = new T.MeshStandardMaterial({ vertexColors: true, roughness: 0.39, metalness: 0.45 });
  const details = new T.Mesh(sculpt.finish(), paint);
  details.castShadow = details.receiveShadow = true;
  body.add(details);
  disposables.push(map, led, paint);
}
