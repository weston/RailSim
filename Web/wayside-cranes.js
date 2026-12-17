import * as T from 'three';

const white = 0xfffef6,
  black = 0x20252c;
function head(f, x, z) {
  f.oval(x, 0, z, 0.158, 0.12, 0.119, white);
  f.oval(x, 0, z + 0.078, 0.113, 0.104, 0.071, 0xcf2420);
  f.beam(x + 0.053, 0, z, x + 0.4, 0, z - 0.028, 0.063, 0x80735a, 0.059);
}

// A dark throat, a white stripe behind the eye, and black secondary
// feathers showing below the folded wing. The feeding birds bend the
// neck twice to reach the ground without moving their feet.
function crane(f, pose) {
  f.oval(-0.39, 0, 0.83, 0.31, 0.246, 0.21, black);
  f.oval(0.02, 0, 0.94, 0.55, 0.284, 0.302, white);
  f.oval(-0.13, 0, 1.01, 0.455, 0.299, 0.252, white);
  for (const side of [-1, 1]) {
    f.beam(side * 0.091, 0, 0.84, side * 0.09, side * 0.065, 0.35, 0.049, black);
    f.beam(side * 0.09, side * 0.065, 0.35, side * 0.14, side * 0.095, -0.08, 0.036, black);
  }
  const feeding = pose === 2;
  const x = feeding ? 0.871 : pose ? 0.68 : 0.49;
  const z = feeding ? 0.272 : pose ? 1.51 : 1.81;
  if (feeding) {
    f.beam(0.34, 0, 0.96, 0.57, 0, 0.81, 0.21, white);
    f.beam(0.54, 0, 0.84, 0.76, 0, 0.69, 0.154, black);
    f.beam(0.737, 0, 0.71, 0.69, 0, 0.34, 0.118, black);
    f.beam(0.664, 0, 0.37, x, 0, z, 0.113, black);
  } else {
    f.beam(0.28, 0, 0.97, 0.49, 0, 1.21, 0.184, white);
    f.beam(0.47, 0, 1.18, x - 0.21, 0, z - 0.18, 0.14, black);
    f.beam(x - 0.21, 0, z - 0.23, x - 0.057, 0, z, 0.108, black);
    f.beam(x - 0.254, 0, z - 0.172, x - 0.133, 0, z, 0.091, white, 0.048);
  }
  f.oval(x, 0, z, 0.158, 0.112, 0.112, black);
  f.oval(x - 0.074, 0, z + 0.04, 0.107, 0.114, 0.063, white);
  f.oval(x + 0.017, 0, z + 0.091, 0.09, 0.085, 0.049, 0xd02618);
  f.beam(x + 0.068, 0, z, x + (feeding ? 0.277 : 0.417), 0, z - (feeding ? 0.276 : 0.06), 0.048, 0x78653d, 0.051);
}

export function tancho(p, s, side) {
  for (let i = 0; i < 4; i++) {
    const f = p.at(s + i * 2.15, side * (6.46 + (i % 2) * 2.26), -1.3, i * 0.633 + 0.43);
    crane(f, i % 2);
  }
}

// Opposite the platform at Kayanuma. Leave space between families.
// Two birds face one another, opening their wings over the still snow.
// All four wings share the flock's geometry and a single draw call.
export function feedingGround(p, s) {
  for (const [along, across, angle, pose] of [
    [-37, 8.8, 1.2, 0],
    [-34, 10.7, -0.9, 2],
    [-32, 9.3, -2.4, 1],
    [-21, 14.3, 0.4, 1],
    [-18, 13.7, 2.7, 2],
    [-12, 8.5, 1.8, 0],
    [-9, 10.3, -2.1, 2],
    [8, 10.9, -1.6, 1],
    [11, 8.6, 2.2, 2],
    [16, 14.3, -0.8, 0],
    [29, 12.1, 1.6, 1],
    [32, 10.3, -1.1, 2],
    [35, 8.4, 2.7, 0],
  ])
    crane(p.at(s + along, across, -1.27, angle), pose);

  const pair = p.at(s, 9.1, -1.27, 0.24);
  for (const side of [-1, 1])
    crane(pair.offset(1.56 * side, 0, 0, side < 0 ? 0 : Math.PI), 0);
  const joint = new T.Matrix4(),
    roll = new T.Matrix4();
  let wings;
  p.moving(
    pair,
    (f) => {
      for (const side of [-1, 1])
        for (const hand of [-1, 1]) f.solid('wing', 1.56 * side, hand * 0.09, 1.04, 1, 1, 1, white);
    },
    (node, time) => {
      if (!wings) {
        wings = node.getObjectByName('wing');
        wings.instanceMatrix.setUsage(T.DynamicDrawUsage);
        wings.boundingSphere = new T.Sphere(new T.Vector3(0, 0, 1), 3.3);
      }
      let i = 0;
      for (const side of [-1, 1]) {
        const beat = time * 2.8 + side * 0.72;
        const angle = 0.55 + 0.66 * Math.sin(beat) + 0.11 * Math.sin(beat * 2);
        for (const hand of [-1, 1]) {
          joint.makeRotationZ(side < 0 ? 0 : Math.PI);
          joint.multiply(roll.makeRotationX(hand < 0 ? Math.PI - angle : angle));
          joint.setPosition(1.56 * side, -hand * side * 0.09, 1.04);
          wings.setMatrixAt(i++, joint);
        }
      }
      wings.instanceMatrix.needsUpdate = true;
    },
  );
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
  // The leading trio needs a clear stretch of river before the larger
  // V reaches the top of the raised observation cabs. Faster tickets
  // leave more room and cover less sky per metre travelled by the train.
  const gap = Math.max(55, Math.min(82, 0.011 * p.length));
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
      // Rotate the offset into the flock's frame so the trio crosses
      // the same reeds on the return journey.
      const along = first ? -gap : gap;
      const lead = along * Math.cos(bearing) + gap * advance;
      const side = -along * Math.sin(bearing);
      for (let i = -1; i <= 1; i++) add(lead + i * 6.2, side + i * 7.2, 0.74 + i * 0.52, i + 6);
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
