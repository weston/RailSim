import { barriers } from './route-profile.js';
import { lit } from './wayside-light.js';
import { kuze } from './wayside-nara.js';
import { waitingTraffic } from './wayside-traffic.js';

const stripe = 0x262932,
  marigold = 0xffba0a,
  steel = 0xa4a299,
  amber = 0xe2830c;

function crossbuck(f) {
  f.box(0, 0, -0.38, 0.53, 0.53, 1.42, steel);
  for (let i = 0; i < 14; i++) f.drum(0, 0, 0.17 + i * 0.325, 0.107, 0.326, i % 2 ? marigold : stripe);
  f.box(0, 0, 1.21, 0.49, 0.44, 0.69, stripe);
  for (const d of [-1, 1]) {
    for (let i = -2; i <= 2; i++) {
      const a = (i - 0.5) * 0.287,
        b = a + 0.288;
      f.beam(a, 0.14 * d, 4.06 + d * a, b, 0.14 * d, 4.06 + d * b, 0.109, i % 2 ? stripe : marigold, 0.31);
    }
  }
  f.box(0, 0, 2.62, 0.25, 0.27, 1.08, stripe);
  for (const h of [2.35, 2.94]) {
    f.axle(0, 0, h, 0.272, 0.42, stripe);
    f.axle(0, 0, h, 0.194, 0.44, 0x41191b);
    f.box(0, 0, h + 0.218, 0.43, 0.79, 0.061, stripe);
  }
}

function boom(p, f, span, state) {
  f.box(0, 0, -0.42, 0.94, 0.68, 1.24, steel);
  f.box(0, 0, 0.57, 0.63, 0.48, 1.04, amber);
  for (let i = 0; i < 3; i++) f.box(0, 0, 0.33 + i * 0.28, 0.65, 0.49, 0.14, stripe);
  f.axle(0, 0, 1.11, 0.23, 0.7, stripe);
  const count = Math.ceil(span / 0.36);
  const width = span / count;
  p.moving(
    f.offset(0, 0.27, 1.11),
    (g) => {
      g.box(-0.32, 0, 0, 0.71, 0.23, 0.26, stripe);
      for (let i = 0; i < count; i++)
        g.box((i + 0.5) * width, 0, 0, width, 0.118, 0.115, i % 2 ? stripe : marigold);
      for (const t of [0.32, 0.67, 0.93]) g.box(t * span, 0, -0.14, 0.23, 0.1, 0.24, 0xfbf0e2);
    },
    (node, time, anchor, position) =>
      node.rotation.set(0, -1.46 * (1 - state(position)), anchor.angle, 'ZYX'),
  );
}

// Paired height bars like those over an electrified field road at
// Futomi. The open Soya crossing instead has tall snow poles.
function fieldRoad(f, kind) {
  for (const side of [-1, 1]) {
    if (kind === 'tractor') {
      const g = f.offset(0, side * 18.76, 0);
      for (const sign of [-1, 1])
        for (let i = 0; i < 12; i++)
          g.box(4.16 * sign, 0, i * 0.5 - 0.61, 0.23, 0.22, 0.501, i % 2 ? stripe : marigold);
      for (let i = 0; i < 34; i++)
        g.box((i - 16.5) * 0.25, 0, 5.16, 0.253, 0.28, 0.33, i % 2 ? stripe : marigold);
    }
    if (kind === 'milk') {
      for (const sign of [-1, 1])
        for (let i = 0; i < 5; i++) {
          const g = f.offset(sign * 3.65, side * (10.57 + 11.5 * i), i > 1 ? -0.84 : 0);
          g.drum(0, 0, 1.12, 0.057, 2.63, 0xebe6ce);
          g.drum(0, 0, 2.64, 0.086, 0.53, 0xd24727);
        }
    }
    if (kind === 'onions' || kind === 'mikan') {
      // Orange roadside convex mirror, low concrete culvert and hedge.
      const g = f.offset(-side * 4.81, side * 14.11, 0, side * 0.61);
      g.drum(0, 0, 1.11, 0.066, 4.1, amber);
      g.axle(0, 0, 3.05, 0.548, 0.16, 0xe66e14);
      g.axle(0, 0, 3.05, 0.466, 0.19, 0x809cab);
      f.box(side * 4.33, side * 20, -0.62, 0.37, 16, 1.27, steel);
    }
  }
}

// The traffic stays on its own side. Only the bars and a pair of red
// lenses move. Moving both lenses together needs one draw per crossing.
export function levelCrossing(p, shift, fleet) {
  const { crossing } = shift.scenery;
  const foot = crossing.kind === 'kuze';
  const half = foot ? 1.57 : 3.24;
  const state = barriers(shift, fleet);
  const f = p.centre(p.gate);
  const room = Math.min(crossing.at, p.length - crossing.at);
  const onLead = room < shift.course[0][0] + shift.approachLength + 8;
  const setback = !p.spacing ? 4.54 : onLead ? 9.86 : 7.04;
  const masts = [];
  for (const side of [-1, 1]) {
    const yaw = side > 0 ? 0 : Math.PI;
    const x = side * (half + 0.41),
      y = side * setback;
    const mast = f.offset(-side * (half + 0.85), y, 0, yaw - 0.91);
    crossbuck(mast);
    masts.push([-side * (half + 0.85), y, yaw - 0.91]);
    boom(p, f.offset(x, y, 0, Math.PI - yaw), 2 * half + 0.55, state);
    // Two low striped pipe guards flank the mechanisms.
    for (const d of [-1, 1]) {
      const g = f.offset(side * d * (half + 0.64), y + side * 0.71, 0, yaw);
      for (const t of [0, 1.3]) g.drum(0, t, -0.06, 0.086, 1.64, amber);
      for (let i = 0; i < 5; i++)
        g.box(0, 0.13 + i * 0.26, 0.78, 0.15, 0.266, 0.16, i % 2 ? stripe : marigold);
    }
  }
  p.moving(
    f,
    (g) => {
      for (const [x, y, a] of masts)
        g.offset(x, y, 2.35, a).axle(0, 0, 0, 0.177, 0.472, lit(0xff1808, 2.7, 0xff1808, true));
    },
    (node, time, anchor, position) => {
      node.visible = state(position) > 0;
      node.position.z = anchor.z + (Math.floor(time * 2.4) % 2) * 0.59;
    },
  );
  if (foot) kuze(f);
  else {
    fieldRoad(f, crossing.kind);
    waitingTraffic(f, crossing.kind, crossing.side);
  }
}
