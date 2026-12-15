// The same clock drives every crane, the paint finish, spark lifetime,
// sound and camera. Scrubbing does not step company or train physics.
export const buildTime = 18;
export const pieces = [
  'Factory',
  'Bridge',
  'Cradle',
  'Ropes',
  'Gate',
  'Pedestal',
  'Turret',
  'Boom',
  'Forearm',
  'Welder',
  'Cart',
  'Fork',
];
export const steps = [
  [0, 'Assembly hall'],
  [3.35, 'Joining the frame'],
  [7.65, 'Fitting the wheels'],
  [11.84, 'Final paint'],
  [15.26, 'Ready for testing'],
];
const clamp = (x, low = 0, high = 1) => Math.min(high, Math.max(low, x));
const smooth = (a, b, t) => {
  const f = clamp((t - a) / (b - a));
  return f * f * (3 - 2 * f);
};
const mix = (a, b, f) => a + (b - a) * f;
export const carLength = (m) => (m.length - 0.55 * (m.cars - 1)) / m.cars;
export function installation(seconds) {
  const lift = 2.32 * (1 - smooth(7.44, 11.45, seconds));
  const release = smooth(11.56, 12.37, seconds);
  const raise = smooth(12.45, 15.76, seconds);
  const coating = smooth(11.8, 15.14, seconds);
  const hot = smooth(3.31, 3.52, seconds) * (1 - smooth(6.31, 6.55, seconds));
  const arc = hot * (0.78 + 0.16 * Math.cos(96 * seconds) + 0.06 * Math.cos(32 * seconds));
  return { lift, release, raise, coating, arc, gate: smooth(14.68, 17.87, seconds) };
}
export function welding(t, phase = 0, width = 1.65) {
  const active = smooth(1.68, 3.31, t) * (1 - smooth(6.55, 7.44, t));
  const pass = smooth(3.16, 6.62, t);
  // Theta is measured from +X in the horizontal plane. Positive
  // elevation raises the end of a link. The last .9 m is the torch.
  const theta = Math.PI * 0.5 + mix(0.91, 0.317 * (1 - 2 * pass) + phase, active);
  const toolAngle = mix(-1.27, 0.67 + 0.036 * Math.sin(t * 11), active);
  const radius = mix(1.064, (5.28 - width) / Math.sin(theta), active) - 0.9 * Math.cos(toolAngle);
  const height =
    mix(0.74, 3.756 + 0.085 * Math.sin(pass * 2 * Math.PI), active) - 1.64 - 0.9 * Math.sin(toolAngle);
  const upper = 2.51,
    lower = 2.23;
  const cosine = clamp(
    (radius * radius + height * height - upper * upper - lower * lower) / (2 * upper * lower),
    -1,
    1,
  );
  const elbow = -Math.acos(cosine);
  const base =
    Math.atan2(height, radius) - Math.atan2(lower * Math.sin(elbow), upper + lower * Math.cos(elbow));
  const wrist = toolAngle - base - elbow;
  return { theta, base, elbow, wrist };
}
export function dolly(t, m, aspect, delivery = false) {
  const length = delivery ? m.rideBody : carLength(m);
  const weld = -0.685 * length;
  const stage = steps.findLastIndex(([s]) => s <= t);
  const f = clamp((t - steps[stage][0]) / ((steps[stage + 1]?.[0] ?? buildTime) - steps[stage][0]));
  const narrow = aspect < 0.69;
  // The field of view is horizontal. On a phone held sideways the wheel
  // sets and low Shinkansen noses would fall under the playback controls.
  const wide = smooth(1.29, 1.97, aspect);
  switch (stage) {
    case 0:
      return [15 - f * 7, -7.16, 7.2 - f * 3.12, -length * 0.27, 0.41, 4.37 - f * 0.78, narrow ? 62 : 57];
    case 1:
      return [
        weld + 4.83 - f * 0.99,
        -3.55 - f * 0.97,
        1.92 + f * 0.74,
        weld - 0.96 + f * 2.1,
        -1.72,
        3.64,
        narrow ? 65 : 51,
      ];
    case 2: {
      const x = delivery ? m.wheelFocus : m.worksFocus;
      return [
        x + 4.65 - f * 1.43,
        -2.9 - f * 0.31,
        0.77 + f * 0.065,
        x - 0.33,
        -0.86,
        1.63 - 0.83 * f - wide * (0.54 - 0.4 * f),
        narrow ? 61 : 49 + 10 * wide,
      ];
    }
    case 3:
      return [
        -length * 0.42 + f * (length * 0.42 + 7.3),
        -7.86 + 1.62 * f,
        3.29 - 0.86 * f,
        -length * 0.535 + f * length * 0.39,
        0.16,
        2.02 - 0.57 * wide * smooth(0.22, 0.75, f),
        61 + 7 * wide,
      ];
    default:
      return [
        7.52 - f * 2.76 + wide,
        5.88 + 0.52 * wide,
        3.47 - f * 0.62,
        -5.8,
        0.85,
        1.96 - 0.52 * wide,
        mix(narrow ? 64 : 57, 70, smooth(0.44, 1, f)) + 5 * wide,
      ];
  }
}
