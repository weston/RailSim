import { grove } from './wayside-farms.js';

const brick = [0x6f6d64, 0x736c62, 0x565455, 0x8e8b7c, 0x77746b];
const lacquer = 0xd6331e,
  bronze = 0x353936,
  cedar = 0x674334;

// Matsumoto's low embankment. Seat each course on the actual water
// plane. The opposite shore of this canal rises from 34 m to 49 m.
export function moat(p) {
  grove(p, 1, 19);
  const castle = p.sight('crowCastle'),
    bridge = p.sight('uzumi');
  for (let i = 0; i < 20; i++) {
    const s = 4 + i * 8,
      f = p.at(s, -34, -1);
    const foot = p.water(s, -34).z - f.z - 0.22;
    const rows = 5,
      rise = (0.62 - foot) / rows;
    for (let k = 0; k < rows; k++) {
      const z = foot + (k + 0.5) * rise,
        y = -1.22 - 0.43 * k;
      f.box(0, y - 2.91, z, 8.83, 8.02, rise + 0.02, 0x515044);
      for (let j = 0; j < 3; j++) {
        const x = (j - 1) * 2.83 + (k % 2 ? -0.37 : 0.37);
        f.box(
          x,
          y + 1.07 + p.random() * 0.13,
          z,
          2.78,
          0.4,
          rise * 0.96,
          brick[Math.floor(p.random() * brick.length)],
        );
      }
    }
    f.box(0, -10, 0.42, 8.97, 15.87, 0.59, 0x749148);
    f.box(0, -8, 0.73, 8.91, 3, 0.12, 0xc6b798);
    const open = Math.abs(p.start + s - bridge) < 7 || Math.abs(p.start + s - castle) < 36;
    if (!open) {
      f.oval(0, -4, 1.07, 4.6, 1.72, 0.93, 0x4a6728);
      if (i % 2 === 1) f.tree(0, -5, 0.68, 6.7 + p.random() * 2.2, 1, i % 4 === 1 ? 1 : 0);
    }
  }
  grove(p, -1, 93);
}

// The red Uzumibashi footbridge. Shallow camber, capped posts and
// long timber piles instead of a span resting on the water's surface.
export function uzumi(p, s) {
  const f = p.at(s, -9.24, -0.91, -Math.PI / 2);
  const base = p.water(s, -23).z - f.z;
  const height = (i) => 0.11 + 0.083 * i + 1.04 * Math.sin((i * Math.PI) / 8);
  for (let i = 0; i <= 8; i++) {
    const x = i * 4,
      h = height(i);
    for (const side of [-1, 1]) {
      const y = side * 1.96;
      if (i > 0 && i < 8) {
        f.drum(x, y, 0.5 * (base + h), 0.22, h - base + 0.48, cedar);
        f.beam(x, y, base, x, -y, h - 0.41, 0.19, cedar);
      }
      f.drum(x, y, h + 0.64, 0.173, 1.71, lacquer);
      f.oval(x, y, h + 1.57, 0.204, 0.204, 0.31, bronze);
      if (i === 8) continue;
      for (const level of [0.21, 0.75, 1.2])
        f.beam(x, y, h + level, x + 4, y, height(i + 1) + level, 0.15, lacquer);
      for (let j = 1; j < 6; j++)
        f.box(x + (4 * j) / 6, y, height(i + j / 6) + 0.53, 0.087, 0.12, 0.93, lacquer);
    }
    if (i === 8) break;
    f.beam(x, 0, h - 0.16, x + 4, 0, height(i + 1) - 0.16, 4.45, cedar, 0.39);
  }
}
