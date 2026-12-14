import { circle } from './wayside-kit.js';
import { block } from './wayside-rail.js';

const white = 0xf2f2e8,
  ink = 0x213848,
  steel = 0x87959a,
  orange = 0xee5732,
  blue = 0x1a64aa;

export function turbines(p, s, side) {
  for (let j = -1; j <= 1; j++) {
    const h = j === 0 ? 30 : 22;
    const f = p.at(s + j * 63, side * (j === 0 ? 78 : 60), -2, side * Math.PI * 0.32);
    f.drum(0, 0, h * 0.5, 1.17, h, white);
    f.drum(0, 0, 2.07, 1.67, 4.2, steel);
    f.box(0, 0, h, 2.88, 6.37, 2.51, white);
    f.oval(0, 0, h + 1.46, 0.45, 0.45, 0.44, orange);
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
      f.box(0, j * 1.89, 9.97, 0.44, 0.46, 0.41, 0xffde74);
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
  f.drum(0, 0, 36, 5.71, 4.42, 0x1b556e);
  f.drum(0, 0, 38.08, 6.62, 0.61, white);
  for (let i = 0; i < 10; i++) {
    const a = (i * circle) / 10;
    f.drum(5.72 * Math.cos(a), 5.72 * Math.sin(a), 36, 0.17, 4.15, white);
  }
  f.drum(0, 0, 40, 3.69, 3.23, steel);
  f.drum(0, 0, 45, 0.37, 12, orange);
  f.box(0, 0, 46, 9, 0.28, 0.3, white);
  for (const sign of [-1, 1]) {
    block(f.offset(sign * 52, 0, 0), 66, 33, 3, white);
    f.box(sign * 52, 0, 11, 69, 37, 1.17, steel);
  }
}

export function runway(p) {
  const side = -p.direction;
  for (let i = 0; i < 8; i++) {
    const f = p.at(i * 20 + 10, side * 64, -0.91);
    f.box(0, 0, 0.21, 20.73, 55, 0.31, 0x666769);
    f.box(0, 0, 0.41, 13, 0.85, 0.046, white);
    for (const d of [-1, 1]) f.box(0, d * 22, 0.43, 20.74, 0.4, 0.09, white);
  }
  for (let i = 0; i < 4; i++) {
    const f = p.at(i * 40 + 20, -side * 93, -1);
    f.box(0, 0, 5.1, 34.7, 31, 10.35, 0xc4cbcf);
    f.box(0, 0, 4.28, 30, 32, 8.4, steel);
    f.box(0, 0, 10.53, 35, 33, 0.67, white);
  }
}

function airliner(g) {
  g.oval(0, 0, 0, 20.2, 2.53, 2.76, white);
  g.oval(13.32, 0, 0.17, 5.6, 1.98, 1.99, white);
  g.oval(16.55, 0, 0.74, 1.49, 1.64, 0.81, ink);
  g.oval(-1, 0, -1.05, 16.32, 2.33, 1.88, 0x9eabb8);
  g.beam(-14, 0, 0, -18, 0, 7.79, 0.46, blue, 3.58);
  g.beam(-13, 0, 1, -17, 0, 7, 0.48, 0x57bce1, 0.69);
  for (const sign of [-1, 1]) {
    g.beam(1, 0, -1, -4.7, sign * 12, -0.55, 5.68, white, 0.72);
    g.beam(-3.94, sign * 11, -0.54, -8, sign * 20, 1, 3.18, white, 0.46);
    g.beam(-8, sign * 20, 1, -9, sign * 20.93, 2.79, 1.32, blue, 0.33);
    g.beam(-14, 0, 0.31, -18, sign * 7.44, 1.4, 2.57, white, 0.43);
    g.oval(0.69, sign * 7.5, -2.23, 3.14, 1.53, 1.53, blue);
    g.oval(3.24, sign * 7.5, -2.23, 0.54, 1.33, 1.33, ink);
    g.box(-1.23, sign * 2.3, -2.48, 0.33, 0.33, 2.97, steel);
    g.oval(-1.23, sign * 2.3, -4, 0.81, 0.55, 0.81, ink);
    for (let j = -11; j <= 12; j++) {
      const y = 2.53 * Math.sqrt(1 - (j / 20.2) ** 2);
      g.box(j, sign * y, 0.28, 0.42, 0.19, 0.52, ink);
    }
  }
}

export function jet(p, s) {
  const f = p.centre(s).offset(0, 0, 19, -1.22 * p.direction);
  const event = p.start + s - 230;
  // Tie the fly-by to the approach, so even a resumed ride and a long
  // express ticket get the crossing. Only the jet moves, never the sky.
  p.moving(f, airliner, (node, time, a, position = event) => {
    const x = (position - event) * 1.18;
    node.position.set(a.x + x * a.c, a.y + x * a.s, a.z - Math.min(10.8, x * 0.053));
    node.rotation.order = 'ZYX';
    node.rotation.y = 0.053;
  });
}
