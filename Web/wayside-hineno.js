import { siding } from './wayside-rail.js';
import { lit } from './wayside-light.js';

const blue = 0x12468b,
  white = 0xf3f5ee,
  iron = 0x424b56,
  concrete = 0x999c98,
  glass = 0x162b3e;
const axis = -30,
  halfSpacing = 2.31,
  radius = 194,
  start = -48;
const lamp = lit(white, 1.56, 0xffecc5),
  passengerWindow = lit(glass, 0.54, 0xffe7ba),
  fascia = lit(white, 0.27, 0xb8d5ed);

// Distance on the branch, starting on the level at Hineno. The airport
// line leaves the station on a rising right curve. Offset across the
// normal so the two pairs of rails keep their gauge all the way round.
function airportRoad(s, y = 0) {
  const arc = Math.max(0, s - start) / radius;
  const run = Math.max(0, s + 64),
    transition = Math.min(run, 40);
  return {
    x: Math.min(s, start) + (radius + y) * Math.sin(arc),
    y: axis + y - (radius + y) * (1 - Math.cos(arc)),
    z: 0.042 * ((transition * transition) / 80 + run - transition),
    angle: -arc,
  };
}

function canopy(f) {
  const g = f.offset(-104, axis, 0);
  g.box(0, 0, 7.34, 82, 12.39, 0.56, iron);
  // Fluorescent light falls on the white edge and top of each platform.
  // The entrance building closes the back of the covered platforms.
  g.box(0, 0, -3.18, 81, 12.55, 5.21, concrete);
  g.box(-39.86, 0, 3.23, 2.42, 12.6, 7.36, white);
  g.box(-40.8, 0, 4.36, 0.73, 12.81, 2.97, lit(glass, 0.32, 0xffdfb1));
  g.box(-40.8, 0, 2.69, 0.83, 12.83, 0.47, blue);
  for (let y = -5; y <= 5; y += 2.5) g.box(-41.21, y, 4.38, 0.19, 0.19, 3.2, white);
  for (const side of [-1, 1]) {
    const y = side * 5.15;
    g.box(0, side * 6.17, 1.85, 81, 0.08, 0.08, iron);
    g.box(0, side * 6.17, 2.32, 81, 0.08, 0.07, iron);
    for (let x = -40; x <= 40; x += 4) g.box(x, side * 6.17, 1.76, 0.08, 0.09, 1.22, iron);
    g.box(0, y, 0.05, 81, 2.33, 2.15, concrete);
    g.box(0, y, 1.15, 81, 2.51, 0.16, fascia);
    g.box(0, side * 4.26, 1.24, 81, 0.23, 0.07, 0xe2ab39);
    g.box(0, side * 6.19, 6.98, 82, 0.22, 1.31, fascia);
    g.box(0, side * 6.33, 7.19, 82, 0.12, 0.39, blue);
    for (let x = -38; x <= 38; x += 9.5) {
      g.box(x, y, 4.13, 0.35, 0.39, 6.04, iron);
      g.box(x, y, 6.92, 4.23, 0.29, 0.16, lamp);
    }
  }
  // Recess both ends into the white fascia. A flush blue face
  // flickers as the track origin moves past the airport platforms.
  g.box(40, 0, 6.84, 1.2, 12.24, 0.74, blue);
  g.box(40, 0, 7.47, 1.23, 12.61, 0.58, fascia);
}

function viaduct(f) {
  const at = (s, y = 0, z = 0) => {
    const a = airportRoad(s, y);
    return f.offset(a.x, a.y, a.z + z, a.angle);
  };
  for (let s = -144; s < 168; s += 8) {
    // Cover the tiny wedge on the outer edge of a curved deck joint.
    const band = (y, z, w, h, paint) => {
      const lap = s >= start ? 0.011 * w : 0;
      at(s - lap, y, z).join(at(s + 8 + lap, y, z), w, paint, h);
    };
    band(0, -1.06, 10.83, 1.37, concrete);
    for (const d of [-1, 1]) {
      for (const rail of [-0.75, 0.75]) band(halfSpacing * d + rail, -0.11, 0.098, 0.22, iron);
      band(halfSpacing * d, -0.28, 3.09, 0.18, 0x726f64);
      band(halfSpacing * d, 5.3, 0.06, 0.06, iron);
      if (s >= -64) {
        band(d * 5.23, 0.29, 0.34, 1.45, white);
        if (s % 24 === 0) at(s, d * 4.89).box(0, 0, 3.38, 0.24, 0.24, 7.16, iron);
      }
    }
    if (s < -64) continue;
    if (s % 24 === 0) {
      const p = at(s);
      p.box(0, 0, 6.82, 0.28, 10.18, 0.33, iron);
      for (const d of [-1, 1]) p.box(0, d * halfSpacing, 6.07, 0.14, 0.14, 1.63, iron);
    }
    if (s % 32 === 0) {
      const p = at(s),
        h = p.z - f.z;
      p.box(0, 0, -h / 2 - 2.55, 2.91, 5.12, h + 1.34, concrete);
      p.box(0, 0, -2.03, 4.15, 10.28, 0.88, concrete);
    }
  }
  // Carry the line into a cutting beyond the row of sheds.
  const end = at(168);
  for (const d of [-1, 1]) {
    end.box(16, d * 10, -3, 37, 8, 22, concrete);
    end.box(14, d * 17, -3, 36, 12, 23, 0x596d43);
  }
  end.box(17, 0, -5, 34, 14, 9.51, concrete);
  end.box(24, 0, 3.34, 8, 13, 8.6, 0x20292a);
  end.box(23, 0, 8.5, 26, 29, 3.21, 0x606f46);
  for (let j = -4; j <= 4; j++) end.tree(21 + (j % 3) * 4, j * 4, 9.7, 12 + ((j * j) % 7), 0);
}

// A white airport express with a dark wraparound windscreen. All parts
// of a car share one instanced draw. No second train simulation.
function coach(g, n) {
  const cab = n === 3 ? 1 : n === 0 ? -1 : 0;
  g.box(0, 0, 2.32, 16.58, 2.89, 2.85, white);
  g.box(0, 0, 1.15, 16.7, 2.92, 0.57, blue);
  g.box(0, 0, 3.78, 15.94, 2.76, 0.26, concrete);
  g.box(0, 0, 0.73, 15.71, 2.62, 0.5, iron);
  for (const x of [-5.83, 5.83]) {
    g.box(x, 0, 0.41, 3.65, 2.61, 0.81, glass);
    g.box(x, 0, 4.02, 2.83, 2.03, 0.34, iron);
  }
  for (const side of [-1, 1]) {
    const y = side * 1.46;
    for (let k = -3; k <= 3; k++) g.box(k * 1.73, y, 2.68, 1.59, 0.051, 1.12, passengerWindow);
    g.box(-side * 6.95, y, 2.23, 1.08, 0.079, 2.21, concrete);
    g.box(-side * 6.95, side * 1.51, 2.62, 0.72, 0.059, 0.96, passengerWindow);
  }
  if (!cab) return;
  const nose = g.offset(cab * 7.27, 0, 0, cab === 1 ? 0 : Math.PI);
  nose.box(0.13, 0, 3.12, 2.01, 2.96, 1.32, glass);
  nose.box(1.04, 0, 2.02, 0.3, 2.74, 1.18, white);
  nose.box(1.12, 0, 1.02, 0.27, 2.31, 0.57, blue);
  for (const y of [-0.9, 0.9])
    nose.box(1.23, y, 1.96, 0.12, 0.5, 0.27, cab === 1 ? lamp : lit(0xce251b, 1.91, 0xff1109));
}

// The departure end at Hineno opens between the airport ramp on
// the right and the depot on the left. Set two stabled formations
// back from one another so both ends show on the Hanwa curve.
export function hinenoYard(p) {
  const f = p.at(80, 17, -0.76);
  const ballast = 0x716f69,
    zinc = 0xb5bfbe;
  f.box(0, 7, -1.54, 144, 23, 3.02, ballast);
  for (const i of [0, 1]) {
    const track = f.offset(0, i * 5.6, 0);
    const centre = i ? -19 : 23,
      cars = i ? 4 : 3;
    siding(track.offset(centre, 0, 0), cars, i ? 0x2286c8 : 0x3979ae);
    for (const d of [-1, 1]) {
      const edge = centre + d * 8.5 * cars;
      const middle = (edge + d * 70) / 2,
        length = Math.abs(d * 70 - edge);
      track.box(middle, 0, 0.12, length, 3.42, 0.24, 0x746f68);
      for (const side of [-1, 1]) {
        const y = side * 0.74;
        track.box(middle, y, 0.31, length, 0.08, 0.18, iron);
        track.beam(d * 68, y, 0.39, d * 70, y, 1.29, 0.19, iron);
      }
      track.box(70 * d, 0, 1.3, 0.38, 2.39, 0.37, 0xb43521);
      track.box(70 * d, 0, 1.32, 0.43, 1.94, 0.133, white);
    }
    track.box(0, 0, 5.7, 137, 0.053, 0.051, iron);
  }
  for (let x = -68; x <= 68; x += 34) {
    for (const y of [-3.4, 9]) f.box(x, y, 3.55, 0.27, 0.27, 7.91, zinc);
    for (const y of [0, 5.6]) f.box(x, y, 6.27, 0.14, 0.12, 1.21, iron);
    for (const h of [6.84, 7.52]) f.box(x, 2.8, h, 0.22, 12.7, 0.16, iron);
    for (let j = 0; j < 8; j++) {
      const y = -3.4 + j * 1.55,
        rise = j % 2 ? 0.68 : 0;
      f.beam(x, y, 6.84 + rise, x, y + 1.55, 7.52 - rise, 0.105, iron);
    }
  }
  const shed = f.offset(3, 14.8, 0);
  shed.box(0, 0, 3.68, 86, 7.3, 7.63, white);
  shed.box(0, 0, 7.61, 87, 7.8, 0.4, zinc);
  for (let x = -39; x <= 39; x += 6.5) shed.box(x, -3.71, 5.7, 5.8, 0.2, 1.85, passengerWindow);
  for (const d of [-1, 1]) {
    shed.box(d * 43.08, 0, 2.8, 0.19, 4.9, 5.61, iron);
    shed.box(d * 43.17, 0, 5.92, 0.23, 5, 0.18, lamp);
    shed.box(d * 43.17, 0, 7.06, 0.27, 7.42, 0.44, blue);
  }
}

export function airportSpur(p, s) {
  // Bring the tail lamps into the narrow windscreen as the train
  // comes out from under the canopy. On a longer ticket the through
  // line curves more gently, so turn the ramp in and start earlier.
  // Even the tightest curve needs a small angle here to swing the
  // far end of the 82 m canopy clear of the Hanwa crossarms.
  const approach = Math.min(1, Math.max(0, (p.length - 1600) / 1600));
  const f = p.centre(s).offset(0, 6 + 2 * approach, 0, 0.07 + 0.088 * approach);
  canopy(f);
  viaduct(f);
  // Each end of a car follows the track at its own bogie. Even when
  // the player stops or resumes, the same cars occupy the same curve.
  const event = p.travel(s) - 150 - 53 * approach;
  // The outer rail describes a slightly larger circle than the centre of the deck.
  const axle = (distance) =>
    airportRoad(
      distance <= start ? distance : start + ((distance - start) * radius) / (radius + halfSpacing),
      halfSpacing,
    );
  for (let i = 0; i < 4; i++) {
    p.moving(
      f,
      (g) => coach(g, i),
      (node, time, anchor, position = event) => {
        const centre = 11 + 111 * Math.tanh((position - event) / 142);
        const along = centre + (i - 1.5) * 17.14;
        const a = axle(along - 5.83),
          b = axle(along + 5.83);
        const x = (a.x + b.x) / 2,
          y = (a.y + b.y) / 2;
        const run = Math.hypot(b.x - a.x, b.y - a.y);
        node.position.set(
          anchor.x + x * anchor.c - y * anchor.s,
          anchor.y + x * anchor.s + y * anchor.c,
          anchor.z + (a.z + b.z) / 2,
        );
        node.rotation.set(
          0,
          -Math.atan2(b.z - a.z, run),
          anchor.angle + Math.atan2(b.y - a.y, b.x - a.x),
          'ZYX',
        );
      },
    );
  }
}
