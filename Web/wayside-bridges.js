import { lit } from './wayside-light.js';
import { rokugo } from './wayside-rokugo.js';
import { causeway } from './wayside-shiwaku.js';

const enamel = 0xe7ece9,
  underside = 0x59636b,
  steel = 0xa8b7bb,
  cable = 0xc5cfd2;
const stone = 0x898475,
  white = 0xe5dfcb,
  vermilion = 0xd24a29;

// A change of structure is as important here as the view through it.
// Condense the Hitsuishi/Iwakuro fans, Yoshima viaduct and Bisan
// suspension spans. Keep each transition on a 32 m transverse frame.
export function crossingSpans(span) {
  const frame = (f) => 32 * Math.round((span * f) / 32);
  const fanEnd = frame(0.29),
    cableStart = frame(0.65);
  const runs = span - cableStart;
  const tower = 16 * Math.round((runs * 0.195) / 16);
  return {
    fanEnd,
    cableStart,
    fanHeight: Math.min(131, Math.max(73, fanEnd * 0.234)),
    cableHeight: Math.min(139, Math.max(87, runs * 0.216)),
    towers: [cableStart + tower, span - tower],
  };
}

function pylon(f, i, y, height, flood) {
  f.box(i, y * 1.21, -16, 19, 12, 22, stone);
  f.box(i, y * 1.21, -4, 13, 9, 4, enamel);
  f.beam(i, y * 1.21, -3, i, y, height + 6, 5.2, flood, 6.3);
  f.box(i, y, height + 5, 7.6, 6, 6, steel);
  f.box(i, y, height + 8, 1.34, 1.31, 1.67, lit(vermilion, 2.26, 0xff3018));
  for (const h of [0.26, 0.55, 0.88]) {
    const z = Math.max(30, height * h);
    if (y > 0) f.box(i, 0, z, 5.36, 29.8, 4.69, flood);
    f.beam(i, y, z - 12, i, Math.sign(y) * 3, z, 2, enamel);
  }
}

// Clip long stays to the chunk that owns each piece. Even a 10 km
// checkpoint can unload the tower while the nearest cables remain.
function fan(f, start, y, span, height, pin) {
  const quarter = span / 4;
  for (const tower of [quarter, 3 * quarter]) {
    if (tower + quarter < start || tower - quarter > start + 160) continue;
    const count = Math.min(12, Math.ceil(quarter / 16));
    for (let k = 1; k <= count; k++) {
      const t = k / count,
        top = height * (0.73 + 0.27 * t);
      for (const sign of [-1, 1]) {
        const anchor = tower + sign * (quarter - 4) * t;
        const a = Math.max(start, Math.min(anchor, tower));
        const b = Math.min(start + 160, Math.max(anchor, tower));
        if (a >= b) continue;
        const at = (x) => 12 + ((top - 12) * (x - anchor)) / (tower - anchor);
        f.beam(a - start, y, at(a), b - start, y, at(b), 0.53, cable);
        if (anchor >= start && anchor < start + 160) f.box(anchor - start, y, 12, 1.2, 1.18, 1.3, pin);
      }
    }
  }
}

function catenary(x, span, { cableStart, cableHeight, towers }) {
  const mid = (span + cableStart) / 2;
  const d = Math.min(x - cableStart, span - x),
    pier = towers[0] - cableStart;
  if (d < pier) return 13 + (cableHeight - 13) * (d / pier) ** 1.54;
  return 17 + (cableHeight - 17) * ((mid - x) / (mid - towers[0])) ** 2;
}
export function seto(p, id, sections) {
  const first = sections.indexOf('seto'),
    last = sections.lastIndexOf('seto');
  const span = (last - first + 1) * 160;
  const f = p.centre(0); // A single tangent between Kojima and Sakaide.
  const start = (id - first) * 160;
  const spans = crossingSpans(span);
  causeway(p);
  const { fanEnd, cableStart, fanHeight, cableHeight, towers } = spans;
  // White beads trace the cable against the sky from shore. From the
  // lower deck, see the blue-white steel and amber pools under the road.
  const w = 13.1;
  const flood = lit(enamel, 0.135, 0xc3dfff);
  const pin = lit(enamel, 2.9, 0xfff2d9);
  const deckLight = lit(white, 1.52, 0xffd597);
  const walkwayLight = lit(0xa88e55, 1.64, 0xffad38);
  // Open web between the lower railway and upper expressway.
  f.box(80, 0, 10.84, 160, 25.2, 1.05, underside);
  f.box(80, 0, 11.52, 160, 25, 0.39, 0x49515a);
  for (let k = -2; k <= 2; k++) f.box(80, k * 5, 10.03, 160, 0.37, 0.63, steel);
  for (const side of [-1, 1]) {
    const y = w * side;
    for (const z of [-1.58, 10.38]) f.box(80, y, z, 160, 1.1, 1.43, enamel);
    f.box(80, side * 12.55, 12.25, 160, 0.43, 1.43, enamel);
    if (start < fanEnd) {
      fan(f, start, y, fanEnd, fanHeight, pin);
      for (const x of [fanEnd / 4, (3 * fanEnd) / 4])
        if (x >= start && x < start + 160) pylon(f, x - start, y, fanHeight, flood);
    }
    for (let bay = 0; bay < 160; bay += 16) {
      const x = start + bay;
      // Recess the first and last bents behind the catenary on land.
      const i = x === 0 ? 3 : bay;
      const far = x + 16 === span ? bay + 13 : bay + 16;
      if (side === 1) f.box(i, 0, 9.81, 0.78, 27.1, 1.2, steel);
      if (x % 32 === 0) {
        f.box(i, side * 8.6, 9.09, 0.62, 1.46, 0.24, underside);
        f.box(i, side * 8.6, 8.93, 0.49, 1.25, 0.17, deckLight);
        f.box(i, y - side * 0.56, 2.87, 0.75, 0.36, 0.67, underside);
        f.box(i, y - side * 0.66, 2.84, 0.79, 0.38, 0.37, walkwayLight);
      }
      const viaduct = x >= fanEnd && x < cableStart;
      // The island approach rests on box girders with open bays.
      // Each lamp under the road still has a crossbeam to hang from.
      if (viaduct) {
        f.box(bay + 8, y, -2.66, 16, 1.48, 3.46, steel);
        f.box(bay + 8, y, 9.81, 16, 1.48, 1.95, steel);
        if (x % 32 === 0) {
          f.box(i, y, 4.69, 1.65, 1.25, 12.4, enamel);
          f.box(i, y, -15.3, 4.2, 3.53, 27, stone);
          f.box(i, y, -4.23, 7.4, 4.38, 2.93, enamel);
        }
      } else {
        f.box(i, y, 4.69, 0.74, 0.95, 12.4, enamel);
        f.beam(i, y, x % 32 ? -1 : 10, far, y, x % 32 ? 10 : -1, 0.75, flood, 0.94);
      }
      if (viaduct && x % 32) f.box(i, side * 11.73, 8.91, 0.38, 0.32, 1, steel);
      else f.beam(i, y, 6.3, i, side * 9.8, 9.77, 0.62, steel, 0.54);
      f.box(i, y, 9.52, 1.91, 1.39, 1.73, enamel);
      if (x >= cableStart) {
        const z = catenary(x, span, spans),
          end = catenary(x + 16, span, spans);
        f.beam(i, y, z, far, y, end, 0.91, cable);
        f.box((i + far) / 2, y, (z + end) / 2 + 0.43, 1, 1.11, 0.88, pin);
        f.box(i, y, (z + 11) / 2, 0.14, 0.15, z - 11, cable);
      }
      if (towers.includes(x)) {
        pylon(f, i, y, cableHeight, flood);
      } else if (
        x === 0 ||
        x === cableStart ||
        (x > cableStart && x % 160 === 0 && (x < towers[0] || x > towers[1]))
      ) {
        f.box(i, y, -15, 5, 4, 31, steel);
        f.box(i, y, -4, 8, 6, 3.2, enamel);
      }
      if (x + 16 === span) {
        f.box(far, y, 4.69, 0.74, 0.95, 12.4, enamel);
        f.box(far, y, -15, 5, 4, 31, steel);
        f.box(far, y, -4, 8, 6, 3.2, enamel);
        f.box(far, y, 11.91, 0.63, 0.72, 2.44, cable);
      }
    }
  }
}

export function tama(p, id, sections) {
  if (sections[id - 1] !== 'tama' && sections[id + 4] === 'tama') rokugo(p);
  // Alongside Rokugo, a separate green line skims the floodplain.
  const f = p.at(0, -38);
  for (const side of [-1, 1]) {
    if (sections[id + side] === 'tama') continue;
    // Seat the end span on the levee. Return the wing walls into the
    // bank and stop the contact wire on a final portal over the joint.
    const x = side < 0 ? 0 : 160;
    f.box(x, 0, -4.79, 5.11, 11.27, 7.51, stone);
    f.box(x, 0, -1.41, 5.39, 11.57, 0.87, steel);
    for (const edge of [-1, 1]) {
      f.box(x + side * 1.7, edge * 5.17, -1.39, 7.6, 0.77, 3.01, stone);
      f.box(x, edge * 4.4, 3.33, 0.17, 0.21, 8, underside);
      f.box(x, edge * 1.88, 6.21, 0.087, 0.085, 1.45, underside);
    }
    f.box(x, 0, 7, 0.21, 9.1, 0.31, underside);
  }
  for (let j = 0; j < 5; j++) {
    const x = 16 + j * 32;
    f.drum(x, 0, -4.6, 2.08, 8.8, 0x948f7f);
    f.box(x, 0, -1.61, 4.08, 11, 1.19, 0xb2ada5);
    f.box(x, 0, -0.67, 32, 9, 0.75, 0x477867);
    for (const y of [-4.4, 4.4]) {
      f.box(x, y, -0.71, 32, 0.53, 1.77, 0x438e79);
      f.box(x, y, 3.33, 0.17, 0.21, 8, underside);
    }
    f.box(x, 0, 7, 0.21, 9.1, 0.31, underside);
    for (const sign of [-1, 1]) {
      f.beam(x, sign * 4.4, 5.38, x, sign * 3.16, 7, 0.16, underside);
      f.box(x, sign * 1.88, 6.21, 0.087, 0.085, 1.45, underside);
      f.drum(x, sign * 1.88, 6.61, 0.16, 0.46, enamel);
    }
  }
  for (const y of [-1.88, 1.88]) {
    f.box(80, y, 5.5, 160, 0.039, 0.038, underside);
    // Recessed concrete under the rails touches the green crossbeams.
    f.box(80, y, -0.18, 160, 2.64, 0.26, underside);
    for (const d of [-0.59, 0.59]) f.box(80, y + d, 0.055, 160, 0.115, 0.22, steel);
  }
  // A narrow service walk stands just behind each girder.
  for (const y of [-4.4, 4.4]) {
    f.box(80, y, 0.95, 160, 0.074, 0.083, steel);
    f.box(80, y, 0.56, 160, 0.061, 0.064, steel);
    for (let x = 2; x < 160; x += 4) f.box(x, y, 0.54, 0.083, 0.091, 0.85, steel);
  }
  for (const side of [-1, 1]) {
    const g = p.water(80, side * 187);
    g.oval(0, 0, -0.43, 105, 65, 2.42, 0x74803b);
    for (let i = 0; i < 16; i++)
      g.tree((p.random() - 0.5) * 151, (p.random() - 0.5) * 50, 0.5, 4 + p.random() * 6, 2);
  }
}
