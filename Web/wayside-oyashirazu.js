// At Oyashirazu there is hardly any land between the cliff, the old
// railway and the sea. The Hokuriku Expressway swings out over the water.
import { lit } from './wayside-light.js';
import { highwayCoach, tanker } from './wayside-traffic.js';

// Height of the road surface above the local sea plane.
const height = 7.72;
const deck = 0xc7c7bd,
  edge = 0xe2dfcd,
  column = 0xa5a398,
  asphalt = 0x626b73,
  rock = 0x666c60,
  lamp = lit(0xffefc3, 2.35, 0xffb45a);

function portal(f) {
  // Let the entire coach pass behind the headland before its centre
  // reaches the end of the road. The mouth faces the open span.
  f.oval(-7, 0, -5.25, 14.18, 17.92, 23.71, rock);
  f.oval(-8.1, -6.34, 8.16, 12.95, 10.63, 9.71, 0x435a35);
  f.oval(-6.5, 4.7, 10.12, 8.6, 11.43, 8.54, 0x35512e);
  f.oval(2.7, 0, 8.61, 7.95, 11.9, 4.41, 0x506038);
  for (const d of [-1, 1]) {
    f.oval(4.08, 13.5 * d, -7.44, 8.38, 4.14, 14.53, rock);
    f.oval(3.73, 12.9 * d, 5.68, 5.81, 3.48, 3.9, 0x465a37);
    f.oval(11.23, 12.7 * d, -9.92, 6.19, 4.43, 6.59, 0x757465);
    f.oval(13.11, 13.4 * d, 0.08 - height, 7.17, 4.78, 0.19, 0xd0ded9);
  }
  f.box(7.24, 0, -1.25, 0.53, 19.87, 14.62, 0x222a2d);
  f.box(8.28, 0, -7.28, 6.49, 21.28, 14.13, rock);
  f.box(9.11, 0, 6.48, 6.27, 22.41, 1.33, deck);
  for (const d of [-1, 1]) {
    f.box(9, 10.05 * d, 2.8, 5.97, 1.31, 6.89, column);
    f.box(9.08, d * 4.83, 5.73, 0.72, 3.12, 0.19, lamp);
    f.beam(9, 7.06 * d, 6.18, 9, 10.15 * d, 3.15, 6.13, deck, 0.83);
  }
  f.box(8.91, 0, 2.9, 5.87, 0.62, 5.88, deck);
  f.box(12.24, 0, 6.59, 0.22, 22.65, 0.31, edge);
}

// A moving vehicle belongs to the cell under its centre. Adjacent cells
// sample one path and one clock, including on the return journey.
function traffic(p, frames, start, pitch, side, phase, build) {
  const path = frames.map((f) => f.offset(0, side * 5.16, 0));
  const origin = phase * pitch - start;
  const velocity = side > 0 ? 20.25 : -17.5;
  p.moving(path[0], build, (node, time) => {
    const u = origin + time * velocity;
    const x = u - pitch * Math.floor(u / pitch);
    node.visible = x < 160;
    if (!node.visible) return;
    const i = Math.floor(x / 8);
    const t = x / 8 - i;
    const a = path[i], b = path[i + 1];
    node.position.set(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), a.z);
    node.rotation.z = Math.atan2(side * (a.s + t * (b.s - a.s)), side * (a.c + t * (b.c - a.c)));
  });
}

export function oyashirazu(p, id, sections) {
  const first = sections.indexOf('oyashirazu');
  const start = (id - first) * 160;
  const length = (sections.lastIndexOf('oyashirazu') + 1 - first) * 160;
  // Ease both ends to follow the cliff. The same span runs level over
  // the sea even where the adjacent railway descends to a tunnel.
  const bow = Math.min(6.5, length ** 2 / 5200);
  const frames = [];
  for (let s = 0; s <= 160; s += 8) {
    const a = Math.PI * (start + s) / length;
    const y = -26.5 - bow * Math.sin(a) ** 2;
    const tangent = -Math.atan((Math.PI * bow * Math.sin(2 * a)) / length);
    frames.push(p.water(s, y, tangent, height));
  }
  for (let i = 0; i < 20; i++) {
    const f = frames[i], g = frames[i + 1];
    const span = (y, z, width, height, tint) => f.offset(0, y, z).join(g.offset(0, y, z), width, tint, height);
    span(0, -0.26, 17.44, 0.52, asphalt);
    span(0, 0.39, 0.51, 0.94, deck);
    for (const d of [-1, 1]) {
      span(4.19 * d, -1.21, 4.17, 1.41, column);
      span(8.32 * d, 0.34, 0.88, 1.33, edge);
      span(8.31 * d, -0.61, 1.16, 0.65, deck);
      f.box(0, 8.32 * d, 0.11, 0.55, 0.93, 1.86, deck);
      if (!(i % 2)) f.box(0, 4.11 * d, 0.019, 5.48, 0.14, 0.026, edge);
    }
    if (i % 5 === 2) {
      f.box(0, 0, -height / 2 - 0.66, 3.47, 6.68, height - 0.37, column);
      f.box(0, 0, -2.27, 4.92, 14.15, 1.53, deck);
      f.box(0, 0, 0.26 - height, 7.36, 10.52, 2.37, rock);
      for (const d of [-1, 1])
        f.oval(0, 5.09 * d, 0.07 - height, 4.81, 1.66, 0.13, 0xb1d5da);
      for (const d of [-1, 1]) f.beam(0, 2.71 * d, -5.6, 0, 6.19 * d, -2.37, 3.39, column, 1.58);
    }
    if (i % 10 === 5) {
      f.drum(0, 0, 4.36, 0.11, 8.04, column);
      for (const d of [-1, 1]) {
        f.beam(0, 0, 7.38, 0, 2.58 * d, 8.83, 0.18, column);
        f.box(0, 2.71 * d, 8.81, 0.48, 1.59, 0.29, lamp);
      }
    }
  }
  if (!start) portal(frames[0]);
  if (start + 160 === length) portal(frames.at(-1).offset(0, 0, 0, Math.PI));
  // The two coaches are on the shore side. The tanker comes towards
  // them on the outer carriageway. One pitch covers at least one cell.
  const pitch = length / Math.ceil(length / 320);
  traffic(p, frames, start, pitch, -1, 0.315, tanker);
  traffic(p, frames, start, pitch, 1, 0.62, (f) => highwayCoach(f, 0xec711a, 0xfef5c3));
  traffic(p, frames, start, pitch, 1, 0.23, (f) => highwayCoach(f, 0x268daf, 0xf5ffff));
}
