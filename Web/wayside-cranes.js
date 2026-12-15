import * as T from 'three';

const white = 0xfffef6,
  black = 0x20252c;
function head(f, x, z) {
  f.oval(x, 0, z, 0.158, 0.12, 0.119, white);
  f.oval(x, 0, z + 0.078, 0.113, 0.104, 0.071, 0xcf2420);
  f.beam(x + 0.053, 0, z, x + 0.4, 0, z - 0.028, 0.063, 0x80735a, 0.059);
}
function crane(f, i) {
  f.oval(0, 0, 0.93, 0.54, 0.284, 0.31, white);
  f.oval(-0.29, 0, 0.86, 0.31, 0.29, 0.26, black);
  f.oval(0.04, 0, 0.966, 0.47, 0.295, 0.277, white);
  for (const side of [-1, 1]) {
    f.beam(side * 0.113, 0, 0.84, side * 0.09, side * 0.065, 0.35, 0.049, black);
    f.beam(side * 0.09, side * 0.065, 0.35, side * 0.14, side * 0.095, -0.1, 0.036, black);
  }
  const z = i ? 1.53 : 1.86;
  f.beam(0.32, 0, 0.97, 0.169, 0, 1.36, 0.17, black);
  f.beam(0.169, 0, 1.35, 0.386, 0, z, 0.124, black);
  head(f, 0.43, z);
}
export function tancho(p, s, side) {
  for (let i = 0; i < 4; i++) {
    const f = p.at(s + i * 2.15, side * (6.46 + (i % 2) * 2.26), -1.3, i * 0.633 + 0.43);
    crane(f, i % 2);
  }
}

// The wings share one geometry and one instanced draw across the flock.
// The black secondaries form the trailing edge of the inner wing. A
// half-turn about the flight axis gives the opposite wing without a
// reflection matrix or a double-sided material.
export function craneWing() {
  const positions = [],
    tints = [];
  const tint = new T.Color();
  function feather(a, b, c, d, color) {
    tint.setHex(color);
    for (const p of [a, b, c, a, c, d]) {
      positions.push(...p);
      tints.push(tint.r, tint.g, tint.b);
    }
  }
  // Span, leading edge, boundary between feathers, trailing edge.
  const sections = [
    [0, 0.28, -0.03, -0.42],
    [0.36, 0.34, -0.06, -0.48],
    [0.74, 0.31, -0.09, -0.55],
    [0.94, 0.19, -0.21, -0.5],
    [1.18, 0.032, -0.37, -0.46],
    [1.33, -0.15, -0.29, -0.34],
  ];
  function points(i, side) {
    const [y, x, m, t] = sections[i];
    const half = 0.074 - 0.048 * y;
    return [
      [x, y, 0],
      [m, y, half * side],
      [t, y, 0],
    ];
  }
  for (let i = 1; i < sections.length; i++) {
    for (const sign of [-1, 1]) {
      const [a, b, c] = points(i - (sign > 0 ? 1 : 0), sign);
      const [d, e, f] = points(i - (sign < 0 ? 1 : 0), sign);
      feather(a, d, e, b, white);
      feather(b, e, f, c, i <= 3 ? black : white);
    }
  }
  const geo = new T.BufferGeometry();
  geo.setAttribute('position', new T.Float32BufferAttribute(positions, 3));
  geo.setAttribute('color', new T.Float32BufferAttribute(tints, 3));
  geo.computeVertexNormals();
  return geo;
}

// Long neck, legs extended behind, red crown against white plumage.
// Stagger the birds in a loose V. Offset the two crossings in opposite
// directions. Like the Narita fly-by, the lead bird passes the track
// just ahead of the train, regardless of cruise speed or a resumed save.
export function flight(p, s) {
  const first = p.start + s < p.length * 0.5;
  const bearing = first ? 1.29 : -1.18;
  const f = p.at(s, 0, 5.64, bearing);
  // Fast trains have longer short tickets. Give the birds more room
  // along the river, and cover less sky per metre travelled by the train.
  const gap = Math.min(82, 0.011 * p.length);
  const advance = Math.min(0.39, 1000 / p.length);
  // Cross far enough ahead that the leading wing clears the cab roof
  // on a portrait display. Keep the same height over the running rails.
  const crossing = p.travel(s) - 76;
  // The two flocks open out at different angles. Keep the rear birds
  // spread across the sky as the leading pair clears the windscreen.
  const skew = first ? 0.79 : -0.62;
  const birds = [];
  const joint = new T.Matrix4();
  let wings;
  p.moving(
    f,
    (g) => {
      function add(x, y, z, j) {
        const h = g.offset(x, y, z);
        h.oval(0, 0, 0, 0.59, 0.23, 0.21, white);
        h.beam(0.4, 0, 0, 1.19, 0, 0.14, 0.125, black);
        head(h, 1.24, 0.14);
        for (const side of [-1, 1]) {
          h.beam(-0.4, 0.076 * side, 0, -1.21, side * 0.082, -0.08, 0.047, black);
          h.solid('wing', 0, side * 0.075, 0.04, 1, 1, 1, white);
        }
        birds.push({ x, y, z, offset: j * 1.64, rate: 6.08 + j * 0.069 });
      }
      for (let j = -4; j <= 4; j++) {
        const x = -Math.abs(j) * 3.66 + j * skew,
          y = j * (first ? 4.06 : 4.51),
          z = 0.37 * Math.sin(j * 2.1) + 0.16 * Math.abs(j);
        add(x, y, z, j);
      }
      // The extra room on long tickets lets a line of three cross
      // before the V. Rotate their offset into the flock's frame so
      // they fly over the same reeds on the return journey.
      if (gap >= 40) {
        const along = first ? -gap : gap;
        const lead = along * Math.cos(bearing) + gap * advance;
        const side = -along * Math.sin(bearing);
        for (let i = -1; i <= 1; i++) add(lead + i * 6.2, side + i * 7.2, 0.74 + i * 0.52, i + 6);
      }
    },
    (node, t, a, position = crossing) => {
      const travel = advance * (position - crossing);
      // Coast level through the crossing before climbing over the reeds.
      const lift = Math.min(12, (Math.hypot(travel, 18) - 18) * 0.054);
      node.position.set(a.x + travel * a.c, a.y + travel * a.s, a.z + lift + 0.12 * Math.cos(t * 6.08));
      if (!wings) {
        wings = node.getObjectByName('wing');
        wings.instanceMatrix.setUsage(T.DynamicDrawUsage);
        // Leave room for the outermost feather through the full wing beat.
        wings.boundingSphere = new T.Sphere().setFromPoints(birds);
        wings.boundingSphere.radius += 1.7;
      }
      let index = 0;
      for (const { x, y, z, offset, rate } of birds) {
        const glide = Math.min(1, 0.81 + 0.61 * Math.sin(t * 1.28 + offset));
        const angle = 0.12 + 0.74 * glide * Math.sin(t * rate + offset);
        for (const sign of [-1, 1]) {
          joint.makeRotationX(sign < 0 ? Math.PI - angle : angle).setPosition(x, y + sign * 0.075, z + 0.04);
          wings.setMatrixAt(index++, joint);
        }
      }
      wings.instanceMatrix.needsUpdate = true;
    },
  );
}
