import { lit } from './wayside-light.js';
import { block } from './wayside-rail.js';

const iron = 0x424955,
  cement = 0x94989d,
  clear = 0xf4f3e9,
  seaBlue = 0x158cb4,
  glass = 0x172937;

export function kokura(p) {
  for (const sign of [-1, 1]) {
    for (let i = 0; i < 8; i++) {
      const f = p.at(i * 20 + 10, sign * 16, -0.92);
      f.box(0, 0, 0.06, 20.31, 14, 0.17, 0x525659);
      f.box(0, 0, 0.17, 10, 0.21, 0.03, clear);
      const kerb = sign * 6.23;
      f.box(0, kerb, 0.31, 20.54, 2.16, 0.38, 0xa19f95);
      f.box(0, -kerb, 0.41, 20.54, 1.19, 0.62, 0x878788);
      f.box(0, sign * 4.67, 0.18, 20.44, 0.16, 0.024, clear);
      if (i % 2 === 0) {
        f.oval(0, -kerb, 1, 5.48, 0.81, 0.57, 0x466136);
        f.tree(0, kerb, 0.43, 6.42 + p.random() * 1.8, 1);
      } else {
        f.drum(0, kerb, 2.92, 0.097, 5.84, iron);
        f.beam(0, kerb, 5.7, 0, kerb * 0.55, 6.21, 0.13, iron);
        f.box(0, kerb * 0.55, 6.1, 0.57, 1.24, 0.24, clear);
      }
      if ((i + 2 * sign + p.block) % 4 === 0) {
        const bus = f.offset(0, sign * 2.65, 0, sign === 1 ? 0 : Math.PI);
        const band = sign === 1 ? 0x268773 : seaBlue;
        bus.box(0, 0, 1.74, 9.52, 2.56, 2.31, clear);
        bus.box(0, 0, 1.07, 9.64, 2.63, 0.53, band);
        bus.box(0, 0, 2.21, 9.73, 2.6, 1.22, glass);
        for (let k = -3; k <= 3; k++) bus.box(k * 1.25, 0, 2.22, 0.12, 2.64, 1.34, clear);
        bus.box(0, 0, 3.08, 4.79, 1.58, 0.41, cement);
        bus.box(4.86, 0, 2.61, 0.17, 2.18, 0.35, 0x1c1d1d);
        bus.box(4.96, 0, 2.62, 0.07, 1.36, 0.14, 0xffae33);
        bus.box(-4.83, 0, 2.09, 0.27, 2.19, 1.24, cement);
        bus.box(-4.98, 0, 2.22, 0.09, 1.79, 0.69, glass);
        for (const x of [3.84, -0.74]) {
          bus.box(x, 1.27, 1.57, 1.23, 0.18, 2.37, glass);
          bus.box(x, 1.39, 1.49, 0.11, 0.09, 2.26, iron);
        }
        for (const d of [-1, 1]) {
          bus.box(4.83, 0.84 * d, 1.06, 0.11, 0.36, 0.21, 0xffd37e);
          bus.box(-4.89, d * 0.96, 1, 0.23, 0.37, 0.19, 0x93291e);
          for (const x of [-2.82, 2.86]) {
            bus.oval(x, d * 1.24, 0.62, 0.51, 0.23, 0.51, 0x2b2727);
            bus.oval(x, d * 1.43, 0.62, 0.26, 0.06, 0.26, cement);
          }
        }
      }
      if (i % 2 && !p.near('beamTrain', i * 20, 88))
        block(p.at(i * 20, sign * 115, -1), 29, 23, 6 + Math.floor(11 * p.random()), 0xc5bdac);
    }
  }
}
// A blue beam car rides astride the track, unlike the suspended
// Chiba train. Leave a channel under the floor between the skirts.
function monorail(g) {
  const blue = 0x1263a4,
    glazing = lit(glass, 0.67, 0xffdfa8);
  for (let j = -1.5; j <= 1.5; j++) {
    const h = g.offset(j * 14, 0, 0);
    for (const d of [-1, 1]) {
      h.axle(4.6 * d, 0, 13.09, 0.49, 1.1, iron);
      h.box(0, d * 1.18, 12.08, 13.64, 0.76, 1.04, blue);
      h.box(d * 4.4, 0, 16.49, 3.11, 2.17, 0.42, cement);
    }
    // Stack the bands and glazing. A stripe painted on a second
    // surface over the side wall flickers from the tunnel mouth.
    h.box(0, 0, 13.17, 13.66, 3.11, 1.14, clear);
    h.box(0, 0, 13.89, 13.66, 3.11, 0.3, blue);
    h.box(0, 0, 14.09, 13.66, 3.11, 0.1, 0xf79a28);
    h.box(0, 0, 14.33, 13.66, 3.11, 0.38, clear);
    h.box(0, 0, 15.18, 13.66, 3.09, 1.35, glazing);
    h.box(0, 0, 16.07, 13.72, 3.18, 0.49, clear);
    for (let k = -3; k <= 3; k++) if (Math.abs(k) !== 2) h.box(k * 1.95, 0, 15.2, 0.16, 3.19, 1.45, clear);
    for (const d of [-1, 1]) {
      h.box(d * 3.87, 0, 14.8, 1.33, 3.23, 2.84, 0xccd8de);
      h.box(d * 3.87, 0, 15.19, 0.91, 3.27, 1.22, glazing);
      h.box(d * 3.87, 0, 14.0, 1.38, 3.29, 0.23, blue);
    }
    if (j !== 1.5) h.box(7, 0, 14.62, 0.45, 2.59, 3.07, iron);
    if (Math.abs(j) > 1) {
      const d = Math.sign(j);
      const end = h.offset(d * 6.86, 0, 0);
      end.box(0, 0, 14.48, 0.44, 3.13, 3.41, clear);
      end.box(d * 0.21, 0, 15.11, 0.19, 3.01, 1.74, lit(glass, 0.21, 0xadddef));
      end.box(d * 0.3, 0, 15.15, 0.09, 0.08, 1.73, iron);
      end.box(d * 0.22, 0, 14.03, 0.12, 3.12, 0.3, blue);
      for (const side of [-1, 1])
        end.box(d * 0.27, side * 1.02, 13.63, 0.18, 0.42, 0.29, lit(d > 0 ? 0xffe7b0 : 0xee3210, 1.81));
    }
  }
}

// Heiwadori's curved canopy faces the tall station frontage at Kokura.
function platform(f, terminal) {
  f.solid('office', 0, 0, 4.47, 65.81, 24.08, 12.98, 0xd5ccc2);
  f.box(0, 0, 11.19, 66.55, 24.57, 0.62, cement);
  const windows = lit(glass, 0.27, 0xfde6ae);
  for (const sign of [-1, 1]) {
    f.box(0, sign * 7.86, 12.11, 66.07, 8.43, 2.89, cement);
    f.box(0, sign * 4.12, 13.59, 66.09, 0.86, 0.13, 0xe4ad35);
    f.box(0, sign * 11.82, 15.77, 65.96, 0.34, 4.43, windows);
    for (let k = -4; k <= 4; k++) f.box(k * 8.11, sign * 11.88, 15.71, 0.37, 0.64, 4.86, clear);
  }
  if (terminal) {
    f.box(0, 0, 18.63, 66.47, 24.69, 1.69, cement);
    f.solid('office', 0, 0, 29.45, 66.14, 24.41, 20.04, 0xeedbc3);
    f.box(0, 0, 39.71, 66.84, 25.06, 0.49, clear);
    f.box(-33.48, 0, 21.59, 1.13, 20.37, 5.74, windows);
    for (let j = -3; j <= 3; j++) f.box(-34.08, j * 2.91, 21.59, 0.22, 0.21, 5.87, clear);
    for (const d of [-1, 1]) {
      f.box(0, d * 7.93, 15.79, 66.42, 8.26, 4.56, iron);
      f.box(-33.59, d * 7.9, 15.8, 0.92, 7.91, 4.59, windows);
      f.box(-34.11, d * 7.9, 13.76, 0.37, 8.48, 0.49, seaBlue);
    }
  } else {
    const curve = (t) => 18.08 + 2.64 * (1 - (t / 12) ** 2);
    for (let y = -12; y < 12; y += 3) f.beam(0, y, curve(y), 0, y + 3, curve(y + 3), 67.46, 0xa4bbca, 0.33);
    for (const d of [-1, 1]) {
      f.box(0, d * 12, 13.16, 66.57, 0.68, 0.61, seaBlue);
      f.box(0, d * 12, 17.87, 66.57, 0.69, 0.59, clear);
    }
  }
}

export function beamTrain(p, s) {
  const f = p.centre(s).offset(0, 0, -1.98, 1.19);
  // On the elevated middle stretch, daylight shows between the two
  // beams. Their lower edges clear the passing Shinkansen and wires.
  for (const d of [-1, 1]) {
    f.box(0, d * 1.94, 11.79, 226, 1.23, 1.38, 0x8899a4);
    f.box(0, d * 1.94, 12.54, 226, 1.29, 0.12, clear);
    const pier = f.offset(d * 36, 0, 0);
    pier.box(0, 0, 3.48, 2.91, 3.28, 12.08, cement);
    for (const side of [-1, 1]) pier.beam(0, 0, 7.79, 0, side * 3.51, 10.81, 2.98, cement, 1.77);
    pier.box(0, 0, 10.84, 3.18, 8.08, 0.71, cement);
    platform(f.offset(d * 84, 0, 0, d > 0 ? 0 : Math.PI), d > 0);
  }
  const event = p.travel(s) - 272;
  p.moving(f.offset(0, 1.94, 0), monorail, (node, t, a, position = event) => {
    const x = 79.6 * Math.tanh((position - event) / 226);
    node.position.set(a.x + a.c * x, a.y + a.s * x, a.z);
  });
}
