import * as T from 'three';
import { lit } from './wayside-light.js';

// Tottori's sightseeing lift. Two straight runs joined by semicircles
// inside the loading sheds. The chairs stay plumb over both grades.
const run = 96,
  radius = 3.2,
  turn = radius * Math.PI;
const low = 8.1,
  rise = 8.42,
  speed = 1.34;
const chairCount = 22,
  loop = 2 * (run + turn);
const rope = 0x413d41,
  steel = 0x48616e,
  aluminium = 0xb4b6a9;

function cableHeight(x) {
  // Flatten out at the pulleys and allow a little sag between supports.
  const u = x / run + 0.5;
  return low + rise * u * u * (3 - 2 * u) - 0.29 * Math.sin(Math.PI * 4 * u) ** 2;
}
function pose(frame, i, seconds) {
  const offset = ((loop * i) / chairCount + speed * seconds) % loop;
  const d = offset < run + turn ? 1 : -1;
  const along = d > 0 ? offset : offset - run - turn;
  const angle = Math.max(0, along - run) / radius;
  frame.x = d * (Math.min(run, along) - run / 2 + radius * Math.sin(angle));
  frame.y = -d * radius * Math.cos(angle);
  frame.angle = angle + (d > 0 ? 0 : Math.PI);
  frame.z = cableHeight(Math.min(run / 2, Math.max(-run / 2, frame.x)));
}

function chair(f) {
  const red = 0xcd4b60;
  // Curved hanger, pink sunshade, slatted back and footrest.
  f.beam(0, 0, 0, 0, -0.81, -0.32, 0.103, rope);
  f.beam(0, -0.81, -0.32, 0, -1.09, -1.07, 0.11, rope);
  f.beam(0, -1.09, -1.07, 0, 0, -1.84, 0.108, rope);
  f.box(0, 0, -1.84, 1.87, 2.4, 0.136, 0xf47a84);
  f.box(0, 0, -3.41, 1.07, 2.19, 0.15, red);
  f.box(-0.49, 0, -2.96, 0.14, 2.17, 0.79, red);
  f.box(-0.48, 0, -3.12, 0.17, 2.24, 0.088, rope);
  for (const d of [-1, 1]) {
    f.box(-0.43, d * 1.06, -2.64, 0.082, 0.087, 1.65, rope);
    f.beam(-0.42, d * 1.03, -3.41, 0.83, d * 1.03, -4.03, 0.09, rope);
  }
  f.box(0.81, 0, -4.04, 0.31, 2.28, 0.13, steel);
}

function carriers(p, f) {
  const frame = {},
    parts = [],
    hub = new T.Matrix4(),
    piece = new T.Matrix4();
  let batch;
  p.moving(
    f,
    (g) => {
      for (let i = 0; i < chairCount; i++) {
        pose(frame, i, 0);
        chair(g.offset(frame.x, frame.y, frame.z, frame.angle));
      }
    },
    (node, t) => {
      // All chairs share one box draw. Recover one chair in local space
      // once, then move the copies from the absolute clock on every pass.
      if (!batch) {
        batch = node.getObjectByName('box');
        batch.instanceMatrix.setUsage(T.DynamicDrawUsage);
        batch.boundingSphere = new T.Sphere(new T.Vector3(0, 0, low + rise / 2), 54);
        pose(frame, 0, 0);
        hub.makeTranslation(-frame.x, -frame.y, -frame.z);
        for (let i = 0; i < batch.count / chairCount; i++) {
          batch.getMatrixAt(i, piece);
          parts.push(new T.Matrix4().multiplyMatrices(hub, piece));
        }
      }
      let n = 0;
      for (let i = 0; i < chairCount; i++) {
        pose(frame, i, t);
        hub.makeRotationZ(frame.angle).setPosition(frame.x, frame.y, frame.z);
        for (const part of parts) batch.setMatrixAt(n++, piece.multiplyMatrices(hub, part));
      }
      batch.instanceMatrix.needsUpdate = true;
    },
  );
}

// The stair wraps back on itself on two parallel flights. Keep its
// upper landing beside the chairs, clear of the end of the loop.
function stairs(f, height) {
  const flight = height / 3;
  for (let i = 0; i < 3; i++) {
    const d = i % 2 ? -1 : 1;
    const y = i % 2 ? -9.53 : -7.56;
    const bottom = i * flight;
    f.beam(-5 * d, y, bottom - 0.34, 5 * d, y, bottom + flight - 0.34, 1.91, 0x837464, 0.53);
    for (let j = 1; j <= 20; j++)
      f.box(d * (j * 0.5 - 5.25), y, bottom + ((j - 0.5) * flight) / 20, 0.51, 1.93, flight / 19, aluminium);
    f.box(d * 6.07, -8.55, bottom + flight - 0.14, 2.18, 4.27, 0.28, 0xa8a19a);
    const edge = y - d * 0.91;
    f.beam(-5 * d, edge, bottom + 1.13, 5 * d, edge, bottom + flight + 1.13, 0.12, steel);
    for (let j = -2; j <= 2; j++)
      f.box(j * 2.5 * d, edge, bottom + (flight * (j + 2)) / 4 + 0.51, 0.094, 0.097, 1.31, steel);
  }
  for (const d of [-1, 1]) {
    const h = d > 0 ? height : height - flight;
    f.box(d * 6.1, -9.44, h / 2, 0.48, 0.49, h + 0.19, steel);
  }
}

function terminal(f, h) {
  const platform = h - 4.19;
  const upper = h > low + 1;
  const wall = 0xe4dac7;
  if (upper) {
    stairs(f, platform);
    // The viewing room stands in the dune. Keep the high sand off
    // the cable and leave its windows clear on the railway side.
    f.solid('dune', 1, 8, 0.13, 21, 15, 9.47, 0xffffff);
    for (let i = 0; i < 7; i++) f.tree(9 + i * 1.64, 6 + 4 * Math.sin(i), -0.33, 9 + (i % 3), 1);
  }
  // Stack the sill and glazing without a second wall just behind the glass.
  const base = platform - (upper ? 7 : 3);
  f.box(0, 0, (base - 1) / 2, 13.78, 13.06, base + 1, wall);
  f.box(0, 0, platform - 2.01, 13.78, 13.06, 2, lit(0x284650, 0.24, 0xffce80));
  if (upper) {
    f.box(0, 0, platform - 3.9, 13.78, 13.06, 1.8, wall);
    f.box(0, 0, platform - 5.9, 13.78, 13.06, 2.2, 0x445660);
  }
  const h0 = upper ? 6.51 : 2.49;
  for (const sign of [-1, 1]) {
    for (let j = -3; j < 4; j++) {
      f.box(2.24 * j, 6.71 * sign, platform - h0 / 2 - 0.54, 0.19, 0.17, h0, wall);
      f.box(7.04 * sign, 2.12 * j, platform - h0 / 2 - 0.54, 0.16, 0.18, h0, wall);
    }
  }
  f.box(0, 0, platform - 3.14, 14.61, 13.99, 0.37, 0x497674);
  f.box(0, 0, platform - 0.61, 14.31, 13.77, 0.84, 0x315455);
  f.box(0, 0, platform - 0.07, 14.09, 13.33, 0.14, 0xe6dbb7);
  f.drum(0, 0, h, radius, 0.29, steel);
  f.drum(0, 0, h + 0.59, 0.83, 1.24, steel);
  f.box(0, 0, h + 1.31, 15.63, 14.57, 0.37, 0x216970);
  for (const d of [-1, 1])
    for (const end of [-1, 1]) f.box(end * 6.26, d * 5.96, h - 1.49, 0.36, 0.36, 5.51, aluminium);
}

export function sandLift(p, s, side) {
  const f = p.at(s, side * 57, -1, -side * 0.72);
  for (const d of [-1, 1]) {
    const y = d * radius;
    for (let x = -run / 2; x < run / 2; x += 3)
      f.beam(x, y, cableHeight(x), x + 3, y, cableHeight(x + 3), 0.124, rope);
    terminal(f.offset((d * run) / 2, 0, 0), cableHeight((d * run) / 2));
  }
  for (const x of [-24, 0, 24]) {
    const h = cableHeight(x);
    f.box(x, 0, h / 2, 0.84, 0.83, h + 0.29, steel);
    f.box(x, 0, h - 0.31, 1.41, 6.03, 0.36, steel);
    for (const d of [-1, 1]) f.axle(x, d * radius, h - 0.26, 0.29, 0.36, aluminium);
  }
  carriers(p, f);
}
