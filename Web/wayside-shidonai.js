import { lit } from './wayside-light.js';

const beam = 0x556872,
  pale = 0xcbd2cc,
  foot = 0x888b80,
  zinc = 0x939ea7,
  glass = 0x8cadb4,
  strip = lit(0xf5f4de, 1.37, 0xffe8af);

// Each bay belongs to one 8 m road sample. The two snow sheds cover
// the points at either end of the single-track passing place. Carry the
// open side of each shed along the river and screen the uphill side.
function snowShed(p, start) {
  const station = p.start + start;
  const f = p.at(start),
    next = p.at(start + 8);
  for (const side of [-1, 1]) {
    const y = side > 0 ? 8.74 : -5.57;
    const end = station + 8 - p.loop;
    const last = end === -184 || end === 248;
    for (let j = 0; j <= (last ? 8 : 4); j += 4) {
      const post = p.at(start + j);
      post.box(0, y, 3.76, 0.32, 0.28, 9.77, beam);
      post.box(0, y, -0.16, 0.63, 0.62, 2.03, foot);
      post.beam(0, y + side * 0.49, 8.57, 0, 1.584, 10.57, 0.31, pale, 0.4);
      if (j === 8) break;
      const roof = p.at(start + j + 2);
      roof.beam(0, y + side * 0.41, 8.68, 0, 1.584, 10.67, 4.14, zinc, 0.19);
    }
    for (const z of [0.88, 6.18, 8.49]) f.offset(0, y, z).join(next.offset(0, y, z), 0.34, pale, 0.32);
    if (side > 0) {
      for (const z of [2.27, 4.85, 7.3]) {
        const wind = y + 0.16;
        f.offset(0, wind, z).join(next.offset(0, wind, z), 0.15, z === 4.85 ? glass : pale, 2.59);
      }
    } else {
      f.offset(0, y, 0.18).join(next.offset(0, y, 0.18), 0.33, foot, 1.28);
    }
    f.offset(0, y, 6.29).join(p.at(start + 4, y, 8.39), 0.14, beam);
    if (station % 16 === 0) f.box(2, y - side * 0.46, 6.03, 1.58, 0.23, 0.12, strip);
  }
  f.offset(0, 1.58, 10.71).join(next.offset(0, 1.58, 10.71), 0.41, pale, 0.26);
}

export function shidonai(p, name) {
  for (let s = 0; s < 160; s += 8) {
    const d = Math.abs(p.start + s + 4 - p.loop);
    if (d > 184 && d < 248) snowShed(p, s);
    if (name !== 'gorge') continue;
    // Stagger the conifers behind the maples. Keep gaps in the low
    // bank so that the water comes back into view after each shed.
    const n = (p.start + s) / 8;
    const hill = p.at(s + 4, 17 + (n % 3), -1.31);
    hill.tree(0, 0, 0, 9 + (n % 6), 1, n % 3 ? 2 : 4);
    hill.tree(-2, 7, 0, 16 + (n % 4), 0);
    if (n % 9 < 4) p.at(s, -9, -1.74).tree(0, 0, 0, 7 + (n % 3), 1, 2);
  }
}
