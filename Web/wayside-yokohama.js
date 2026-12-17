import { barque } from './wayside-nippon-maru.js';
import { lit } from './wayside-light.js';

const pearl = 0xeeeae1,
  silver = 0xb6c6cb,
  blue = 0x385b76,
  deck = 0x9f6957,
  iron = 0x38404b;
const crown = lit(0xfbfbf9, 0.69, 0xaaccff);
const lamp = lit(pearl, 1.87, 0xffe6ba);

// The straight edge faces the harbour. Make the bowed side out of
// progressively shorter storeys and cap their ends with a curved rim.
function sail(f) {
  f.floors(54, 26, 3, 3.4, silver, blue, 1.13);
  const edge = (j) => -19 + 38 * Math.sqrt(1 - (j / 23) ** 2);
  for (let j = 0; j < 23; j++) {
    const a = edge(j),
      b = edge(j + 1),
      z = 10.2 + 2.84 * j;
    const w = (a + b) * 0.5 + 19;
    if (j < 17) f.solid('office', w / 2 - 19, 0, z + 1.42, w, 15, 2.84, pearl);
    else f.box(w / 2 - 19, 0, z + 1.42, w, 15, 2.84, crown);
    f.beam(a, 0, z, b, 0, z + 2.84, 15.46, crown, 1.81);
  }
  f.box(-19.56, 0, 42.91, 1.44, 15.83, 65.47, crown);
  f.box(-20.3, 0, 42.31, 0.21, 4.4, 64.22, blue);
}

// Preserve the embedded rails of the old freight line along the
// boardwalk. The two rails continue across the short iron spans.
function promenade(p, id) {
  const truss = id % 2 === 0;
  for (let j = 0; j < 8; j++) {
    const s = 10 + 20 * j;
    const a = p.at(s - 10, 27, -0.86),
      b = p.at(s + 10, 27, -0.86);
    a.join(b, 6.74, 0xb88860, 0.21);
    for (const d of [-1, 1]) {
      const y = d * 0.59;
      a.offset(0, y, 0.12).join(b.offset(0, y, 0.12), 0.095, iron, 0.065);
      if (truss && j >= 2 && j < 6) {
        for (const h of [0.29, 3.07])
          a.offset(0, d * 3.14, h).join(b.offset(0, d * 3.14, h), 0.28, 0x50665e, 0.39);
        for (let i = 0; i < 4; i++) {
          const u = i % 2 ? 3 : 0.44;
          const from = p.at(s - 10 + 5 * i, 27 + d * 3.14, u - 0.86);
          const to = p.at(s - 5 + 5 * i, 27 + d * 3.14, 3.44 - u - 0.86);
          from.join(to, 0.19, 0x415c58);
        }
      }
    }
    const g = p.at(s, 43, -1.21);
    g.tree(0, 0, 0, 8 + (j % 3), 1);
    g.tree(7, 9, 0, 6 + (j % 5), 1);
    if (j % 2) {
      g.box(0, -7, 0.77, 4, 0.74, 0.16, deck);
      for (const x of [-1.54, 1.54]) g.box(x, -7, 0.45, 0.21, 0.65, 0.82, iron);
    }
  }
}

function shops(p, id) {
  for (let j = 0; j < 4; j++) {
    const s = 20 + 40 * j;
    const f = p.at(s, -35, -1.45);
    const floors = 2 + ((j + id) % 3);
    f.solid('office', 0, 0, floors * 1.67, 33, 18, 3.34 * floors, j % 2 ? silver : pearl);
    f.box(0, 0, floors * 3.34 + 0.24, 34, 19, 0.49, iron);
    f.box(0, 9.91, 3.45, 31, 2.67, 0.22, j % 2 ? 0x206279 : 0xa23c30);
    f.box(0, 9.07, 1.85, 30, 0.26, 2.78, lit(blue, 0.34, 0xffbe83));
    for (let x = -15; x <= 15; x += 5) f.box(x, 9.17, 1.72, 0.45, 0.34, 3.52, pearl);
    const back = p.at(s, -(76 + 9 * (j % 2)), -3.24);
    const h = 13.36 + ((j * 3 + id) % 5) * 6.68;
    back.solid('office', 0, 0, h / 2, 24, 28, h, silver);
    back.box(0, 0, h + 0.39, 24.6, 29, 0.81, iron);
  }
}

export function minato(p, id, sections) {
  const wheel = p.sight('cosmo');
  const name = sections[id];
  if (name === 'riverside') sail(p.at(80, 86, -1, 1.28));
  else {
    if (name === 'dock') barque(p);
    else promenade(p, id);
    shops(p, id);
  }
  for (const side of [-1, 1]) {
    for (let j = 0; j < 8; j++) {
      const s = 10 + 20 * j;
      const y = side > 0 ? 7.92 : -13;
      const f = p.at(s, y, -0.94);
      // Join the paving at the same road frames as the rails.
      p.at(s - 10, y, -0.96).join(p.at(s + 10, y, -0.96), side > 0 ? 3.7 : 6.8, deck, 0.22);
      if (side < 0 || Math.abs(p.start + s - wheel) > 67) {
        f.box(0, 0, 2.63, 0.15, 0.15, 5.26, iron);
        f.box(0, 0, 5.32, 0.81, 0.81, 0.55, lamp);
        f.box(0, 0, 5.64, 1.11, 1.11, 0.16, iron);
        if (name === 'promenade' || (name === 'dock' && side < 0))
          f.tree(5, side * 1.37, -0.31, 5.73 + (j % 3), 1);
      }
    }
  }
}
