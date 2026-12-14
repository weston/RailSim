import { barn, grove } from './wayside-farms.js';

const cream = 0xf8f2db,
  chestnut = 0xa25025,
  dark = 0x24282e,
  pink = 0xd89488;

function muzzle(g, size, coat) {
  const r = size;
  g.oval(0.38 * r, 0, 0, 0.6 * r, 0.34 * r, 0.38 * r, coat);
  g.oval(0.84 * r, 0, 0.01 * r, 0.39 * r, 0.33 * r, 0.46 * r, coat);
  g.oval(1.03 * r, 0, 0.09 * r, 0.23 * r, 0.17 * r, 0.37 * r, cream);
  g.oval(1.17 * r, 0, -0.23 * r, 0.24 * r, 0.31 * r, 0.19 * r, pink);
  for (const d of [-1, 1]) {
    g.oval(0.78 * r, d * 0.38 * r, 0.24 * r, 0.14 * r, 0.24 * r, 0.13 * r, coat);
    g.oval(r, d * 0.28 * r, 0.08 * r, 0.07 * r, 0.07 * r, 0.08 * r, dark);
  }
}

// A cow and calf by the water trough. Only the mother's neck moves.
// The shoulder stays attached to the body as the engine approaches.
function guernsey(p, s, r, angle, calf) {
  const f = p.at(s, calf ? -14.64 : -12.48, -1, angle);
  f.oval(0, 0, 1.17 * r, 1.21 * r, 0.49 * r, 0.62 * r, cream);
  f.oval(-0.62 * r, 0, 1.22 * r, 0.62 * r, 0.51 * r, 0.58 * r, chestnut);
  f.oval(0.53 * r, 0, 1.23 * r, 0.47 * r, 0.53 * r, 0.55 * r, chestnut);
  f.beam(-r, 0, 1.44 * r, -1.33 * r, 0, 0.39 * r, 0.096 * r, chestnut);
  for (const a of [-1, 1])
    for (const d of [-1, 1]) {
      const x = (a * 0.72 + d * 0.11) * r,
        y = d * 0.29 * r;
      f.box(x, y, 0.74 * r, 0.24 * r, 0.26 * r, 0.72 * r, chestnut);
      f.box(x, y, 0.27 * r, 0.17 * r, 0.19 * r, 0.47 * r, cream);
      f.oval(x, y, 0.08 * r, 0.151 * r, 0.15 * r, 0.11 * r, dark);
    }
  const shoulder = f.offset(0.71 * r, 0, 1.34 * r);
  if (calf) return muzzle(shoulder, r, chestnut);
  const at = p.travel(s);
  p.moving(
    shoulder,
    (g) => muzzle(g, r, chestnut),
    (node, time, frame, position = at) => {
      const u = Math.max(0, Math.min(1, (Math.abs(position - at) - 88) / 86));
      const pitch = 1.17 * u * u * (3 - 2 * u);
      node.rotation.set(0, pitch, frame.angle + 0.16 * Math.sin(time * 1.4), 'ZYX');
    },
  );
}

export function silos(p, s, side) {
  const f = p.at(s, side * 40, -1, -0.1);
  barn(f);
  // Space the domes across the slope so one doesn't hide the other.
  for (const y of [-9, 9]) {
    const g = f.offset(-19, y, 0);
    g.drum(0, 0, 8.49, 3.53, 17, 0xc1bcb1);
    for (let i = 0; i < 7; i++) g.drum(0, 0, 0.7 + 2.44 * i, 3.65, 0.24, 0x7d8486);
    g.oval(0, 0, 17, 3.58, 3.58, 3.85, 0xb52e24);
    g.drum(3, 2, 9.35, 0.17, 18.76, cream);
    g.beam(3, 2, 18.63, 1.09, 0.74, 20.25, 0.43, cream);
  }
  guernsey(p, s, 1, 2.68, false);
  guernsey(p, s + 2.45, 0.67, 2.75, true);
  const basin = p.at(s - 4, -12.4, -1);
  basin.box(0, 0, 0.36, 3.61, 1.15, 0.75, 0x929c9f);
  basin.box(0, 0, 0.75, 3.32, 0.91, 0.051, 0x456578);
}

export function pasture(p) {
  const r = p.random;
  for (const side of [-1, 1]) {
    grove(p, side, 104, true);
    for (let j = 0; j < 20; j++) {
      const f = p.at(j * 8 + 4, side * 9, -0.91);
      f.box(-4, 0, 0.76, 0.18, 0.19, 1.54, 0xb1a48c);
      for (const z of [0.56, 1.29]) f.box(0, 0, z, 8.33, 0.12, 0.13, cream);
    }
    // Jitter the herd within separate strips. Leave a gap for the
    // trough, the silo bases and the round bales across the line.
    for (let j = 0; j < 13; j++) {
      const s = 4 + 12 * j + r() * 6;
      if (side < 0 ? p.near('dairySilos', s, 9) : p.near('hay', s, 30)) continue;
      const f = p.at(s, side * (12 + r() * 10), -1, r() * Math.PI * 2);
      const coat = j % 4 ? dark : chestnut;
      const graze = j % 3 !== 1;
      f.oval(0, 0, 1.17, 1.21, 0.49, 0.62, cream);
      f.oval(-0.62, 0, 1.22, 0.62, 0.51, 0.58, coat);
      f.oval(0.38, 0, 1.23, 0.43, 0.54, 0.52, coat);
      f.oval(1.07, 0, graze ? 0.85 : 1.23, 0.41, 0.36, 0.61, coat);
      f.oval(1.43, 0, graze ? 0.57 : 1.39, 0.37, 0.32, 0.4, coat);
      f.oval(1.67, 0, graze ? 0.31 : 1.16, 0.21, 0.31, 0.16, pink);
      for (const x of [-0.76, 0.77]) for (const y of [-0.29, 0.29]) f.box(x, y, 0.51, 0.18, 0.2, 1.06, coat);
    }
  }
}
