import { lit } from './wayside-light.js';
import { circle } from './wayside-kit.js';
import { block } from './wayside-rail.js';

const white = 0xf2f2e8,
  ink = 0x213848,
  steel = 0x87959a,
  orange = 0xee5732,
  blue = 0x1a64aa;

export function turbines(p, s, side, row = false) {
  for (let j = -1; j <= 1; j++) {
    // Out on the Sarobetsu plain the rotors run in one long rank,
    // unlike the staggered clusters by the strait and at Hokuei.
    const h = row ? 21 : j === 0 ? 30 : 22;
    const distance = row ? 39 : j === 0 ? 78 : 60;
    const f = p.at(s + j * 63, side * distance, -2, side * Math.PI * 0.32);
    f.drum(0, 0, h * 0.5, 1.17, h, white);
    f.drum(0, 0, 2.07, 1.67, 4.2, steel);
    f.box(0, 0, h, 2.88, 6.37, 2.51, white);
    f.oval(0, 0, h + 1.46, 0.45, 0.45, 0.44, lit(orange, 2.34, 0xff3021));
    p.moving(
      f.offset(0, -side * 3.84, h),
      (g) => {
        const r = h * 0.47;
        g.oval(0, 0, 0, 1.76, 1.66, 1.76, white);
        for (let i = 0; i < 3; i++) {
          const a = (i * circle) / 3,
            u = Math.cos(a),
            v = Math.sin(a);
          g.beam(0, 0, 0, r * 0.47 * u, 0, r * 0.47 * v, 1.2, white, 1.56);
          g.beam(r * 0.47 * u, 0, r * 0.47 * v, r * u - 0.5 * v, 0, r * v + 0.5 * u, 0.65, white, 0.82);
          g.beam(
            r * u - 0.5 * v,
            0,
            r * v + 0.5 * u,
            (r + 2.26) * u - 0.51 * v,
            0,
            (r + 2.26) * v + 0.51 * u,
            0.54,
            orange,
            0.72,
          );
        }
      },
      (node, t) => {
        node.rotation.order = 'ZYX';
        node.rotation.y = t * (0.96 - j * 0.08) + j * 0.67;
      },
    );
  }
}

export function approachLights(p, s, side) {
  for (let i = -3; i <= 3; i++) {
    const f = p.at(s + i * 13, side * 19, -0.94);
    f.box(0, 0, 4.85, 0.33, 0.33, 9.82, orange);
    f.box(0, 0, 9.7, 0.34, 9, 0.26, orange);
    for (let j = -2; j <= 2; j++) {
      f.box(0, j * 1.89, 9.97, 0.44, 0.46, 0.41, lit(0xffde74, 2.8, 0xffe4b7));
      f.box(0, 0, 1.88 * j + 5, 0.36, 0.36, 0.79, white);
    }
  }
}
export function controlTower(p, s, side) {
  const f = p.at(s, side * 53, -1, 0.13);
  f.drum(0, 0, 16, 3.49, 32, 0xd1d1c8);
  f.drum(0, 0, 29.4, 4.84, 3.2, steel);
  f.drum(0, 0, 32.44, 6.56, 3.13, white);
  f.drum(0, 0, 34, 6.68, 0.49, ink);
  f.drum(0, 0, 36, 5.71, 4.42, lit(0x1b556e, 0.38, 0x9ee8ff));
  f.drum(0, 0, 38.08, 6.62, 0.61, white);
  for (let i = 0; i < 10; i++) {
    const a = (i * circle) / 10;
    f.drum(5.72 * Math.cos(a), 5.72 * Math.sin(a), 36, 0.17, 4.15, white);
  }
  f.drum(0, 0, 40, 3.69, 3.23, steel);
  f.drum(0, 0, 45, 0.37, 12, orange);
  f.drum(0, 0, 51.33, 0.56, 0.81, lit(orange, 2.73, 0xff2b15));
  f.box(0, 0, 46, 9, 0.28, 0.3, white);
  for (const sign of [-1, 1]) {
    block(f.offset(sign * 52, 0, 0), 66, 33, 3, white);
    f.box(sign * 52, 0, 11, 69, 37, 1.17, steel);
  }
}

export function runway(p) {
  const side = -1;
  for (let i = 0; i < 8; i++) {
    const f = p.at(i * 20 + 10, side * 64, -0.91);
    f.box(0, 0, 0.21, 20.73, 55, 0.31, 0x666769);
    f.box(0, 0, 0.41, 13, 0.85, 0.046, white);
    for (const d of [-1, 1]) {
      f.box(0, d * 22, 0.43, 20.74, 0.4, 0.09, white);
      f.box(0, d * 23, 0.56, 0.54, 0.48, 0.41, lit(white, 2.15, 0xfff5de));
    }
  }
  for (let i = 0; i < 4; i++) {
    const f = p.at(i * 40 + 20, -side * 93, -1);
    f.box(0, 0, 5.1, 34.7, 31, 10.35, 0xc4cbcf);
    f.box(0, 0, 4.28, 30, 32, 8.4, steel);
    f.box(0, 0, 10.53, 35, 33, 0.67, white);
    for (const x of [-12, 0, 12]) f.box(x, -15.62, 9.46, 1.52, 0.59, 0.6, lit(white, 1.64, 0xffcd82));
  }
}

function airliner(g, accent = blue, parked = false) {
  const cabin = lit(ink, 0.68, 0xffdeb2);
  g.oval(0, 0, 0, 20.2, 2.53, 2.76, white);
  g.oval(13.32, 0, 0.17, 5.6, 1.98, 1.99, white);
  g.oval(16.55, 0, 0.74, 1.49, 1.64, 0.81, ink);
  g.oval(-1, 0, -1.05, 16.32, 2.33, 1.88, 0x9eabb8);
  // Give the blue leading edge its own strip of the fin. A stripe
  // painted over the side flickered from across the apron.
  const span = Math.hypot(4, 7.79);
  function fin(from, to, colour) {
    const mid = (from + to) / (2 * span);
    const x = -14 + 7.79 * mid, z = 4 * mid;
    g.beam(x, 0, z, x - 4, 0, z + 7.79, 0.46, colour, to - from);
  }
  fin(-1.79, 1.1, accent);
  fin(1.1, 1.79, 0x57bce1);
  g.box(13.6, 0, -2.46, 0.27, 0.3, 3.02, steel);
  g.oval(13.6, 0, -4.12, 0.68, 0.48, 0.68, ink);
  for (const sign of [-1, 1]) {
    g.beam(1, 0, -1, -4.7, sign * 12, -0.55, 5.68, white, 0.72);
    g.beam(-3.94, sign * 11, -0.54, -8, sign * 20, 1, 3.18, white, 0.46);
    g.beam(-8, sign * 20, 1, -9, sign * 20.93, 2.79, 1.32, accent, 0.33);
    if (!parked) {
      g.oval(-8, sign * 20, 1.18, 0.38, 0.36, 0.33, lit(white, 2.67, sign > 0 ? 0xff1d13 : 0x36ff8c));
      g.oval(13.94, sign * 0.31, -3.38, 0.29, 0.26, 0.27, lit(white, 2.8, 0xfff4df));
    }
    g.beam(-14, 0, 0.31, -18, sign * 7.44, 1.4, 2.57, white, 0.43);
    g.oval(0.69, sign * 7.5, -2.23, 3.14, 1.53, 1.53, accent);
    g.oval(3.24, sign * 7.5, -2.23, 0.54, 1.33, 1.33, ink);
    g.box(-1.23, sign * 2.3, -2.48, 0.33, 0.33, 2.97, steel);
    g.oval(-1.23, sign * 2.3, -4, 0.81, 0.55, 0.81, ink);
    for (let j = -11; j <= 12; j++) {
      const y = 2.53 * Math.sqrt(1 - (j / 20.2) ** 2);
      g.box(j, sign * y, 0.28, 0.42, 0.19, 0.52, cabin);
    }
  }
}

export function jet(p, s) {
  const f = p.centre(s).offset(0, 0, 15.6, -1.22);
  // Let the whole tail clear the upper edge of the driver's window
  // before the nose passes the approach lights.
  const event = p.travel(s) - 319;
  // Tie the fly-by to the approach, so even a resumed ride and a long
  // express ticket get the crossing. Only the jet moves, never the sky.
  p.moving(f, airliner, (node, time, a, position = event) => {
    const x = (position - event) * 1.18;
    // A larger airliner on final approach than the one at the stand.
    // Ease the slope to zero over 72 m once it has cleared the railway.
    const flare = Math.max(0, Math.min(1, (x - 138) / 72));
    const drop = 0.053 * (Math.min(210, x) - 36 * flare * flare);
    node.scale.setScalar(1.28);
    node.position.set(a.x + x * a.c, a.y + x * a.s, a.z - drop);
    node.rotation.order = 'ZYX';
    node.rotation.y = 0.053 * (1 - flare);
  });
}

// The line passes first the approach lamps, then the far side of the
// airfield. The parked plane, stairs and its baggage train occupy just
// one stand, regardless of the duration of the ticket.
export function apron(p, s, side) {
  const f = p.at(s, 47 * side, -0.94, -side * 1.31);
  airliner(f.offset(0, 0, 4.82), 0xc13d33, true);
  // Wheeled steps at the forward door. Face away from the wing.
  const g = f.offset(12.6, 3.41, 0);
  g.box(0, 0, 2.21, 2.3, 1.91, 4.46, white);
  for (let i = 0; i < 12; i++) {
    g.box(0, 1.2 + i * 0.54, 4.18 - i * 0.337, 2.25, 0.54, 0.29, white);
  }
  for (const d of [-1, 1]) {
    g.beam(d * 1.14, 0.48, 4.24, d * 1.14, 7.54, 0.03, 0.11, steel, 0.42);
    g.beam(d * 1.1, 0.48, 5.33, d * 1.1, 7.54, 1.12, 0.1, orange);
    for (const y of [0.48, 3.99, 7.54]) g.box(d * 1.1, y, 5.08 - y * 0.6, 0.1, 0.1, 1.16, steel);
  }
  // The ground equipment stays on the service road in front of the stand.
  const cart = p.at(s, 15.8 * side, -0.94);
  cart.box(-9, 0, 0.72, 3.61, 1.92, 1.11, white);
  cart.box(-9.6, 0, 1.87, 1.91, 1.94, 1.32, ink);
  cart.box(-9.6, 0, 2.6, 2.11, 2.11, 0.17, white);
  cart.drum(-9.6, 0, 2.89, 0.23, 0.45, lit(orange, 2.68, 0xff9822));
  for (let x = -9; x < 14; x += 4.5) {
    if (x > -9) {
      cart.box(x - 2.2, 0, 0.55, 1.84, 0.27, 0.21, steel);
      cart.box(x, 0, 0.69, 3.46, 2.57, 0.38, 0xe2ac29);
      cart.box(x, 0, 1.98, 3.33, 2.43, 2.27, white);
      cart.box(x, 0, 1.99, 2.97, 2.46, 1.87, 0xa4b2ba);
      cart.box(x, 0, 2.62, 3.34, 2.51, 0.29, 0xc13d33);
    }
    for (const a of [-1.1, 1.1]) cart.box(x + a, 0, 0.35, 0.69, x === -9 ? 2.08 : 2.66, 0.71, ink);
  }
}

export function terminal(p) {
  for (let j = 0; j < 10; j++) {
    const a = p.at(j * 16, 15.8, -0.91);
    const b = p.at((j + 1) * 16, 15.8, -0.91);
    a.join(b, 9.2, 0x7c8283, 0.055);
    for (const y of [-4.24, 4.24]) a.offset(0, y, 0.052).join(b.offset(0, y, 0.052), 0.21, white, 0.021);
    const f = p.at(j * 16 + 8, 21, -0.94);
    if (j % 2 === 0) {
      f.drum(0, 0, 0.45, 0.19, 0.93, orange);
      f.drum(0, 0, 0.96, 0.18, 0.16, lit(white, 2.32, 0x4593ff));
    }
    if (j % 5 === 0) {
      f.drum(0, 0, 7.91, 0.22, 15.95, steel);
      f.box(0, 0, 16.25, 3.47, 0.52, 0.81, ink);
      f.box(0, 0, 16.27, 3.19, 0.56, 0.58, lit(white, 2.09, 0xffe8b9));
    }
  }
}
