import { alignments } from './alignments.js';
import { winterLine } from './routes.js';
import { sample } from './survey.js';

// A map trace has corners and survey noise. Measure the bearing over a
// stretch of track, then remove the regional bearing already used to
// orient the distant landscape. All samples are from the A end. The core
// reads them backwards on the return, even after a save or a train swap.
export function rideBends(route, km, full) {
  const length = Math.round(km * 1000);
  const count = Math.round(length / 40);
  const at = sample(alignments[route.id] ?? route.path);
  const angles = new Float64Array(count + 1);
  const bearing = (t, half) => {
    const p = at(t - half),
      q = at(t + half);
    return Math.atan2(q[1] - p[1], (q[0] - p[0]) * Math.cos(((p[1] + q[1]) * Math.PI) / 360));
  };
  const window = full ? 540 / length : 0.085;
  const normal = bearing(0.5, 0.5);
  const radius = full ? (route.fast ? 2150 : 1260) : Math.max(470, length * 0.245);
  const station = full || length >= 3840 ? 440 : 120;
  const ramp = full ? 6 : Math.max(2, Math.round(length / 1300));
  for (let i = 0; i <= count; i++) {
    const metres = i * 40;
    // Leave room to come out of the bend before a platform, the Seto
    // towers or the piers of the Kushiro bridge. Reserve the filter width.
    let room = Math.min(metres, length - metres) - station;
    if (full && route.id === 41) room = Math.min(room, Math.max(29600 - metres, metres - 45440));
    if (route.id === winterLine) room = Math.min(room, Math.max(1120 - metres, metres - 1480));
    const bound = (room - ramp * 40) / radius;
    if (bound <= 0) continue;
    const t = i / count;
    const baseline = full ? bearing(t, 3900 / length) : normal;
    const delta = bearing(t, window) - baseline;
    const local = Math.atan2(Math.sin(delta), Math.cos(delta));
    const angle = 0.39 * Math.tanh(local * (full ? 2.9 : 3.6));
    angles[i] = Math.max(-bound, Math.min(bound, angle));
  }
  // Enforce the steering limit from both directions so a turn never
  // needs a snap back to straight at the next station or bridge.
  const step = 40 / radius;
  const limit = (angle, last) => Math.max(last - step, Math.min(last + step, angle));
  for (let i = 1; i <= count; i++) angles[i] = limit(angles[i], angles[i - 1]);
  for (let i = count - 1; i >= 0; i--) angles[i] = limit(angles[i], angles[i + 1]);
  // A triangular filter eases into the curve. Its weights sum to one,
  // preserving the minimum radius, and the padding protects the platforms.
  const eased = new Float32Array(count + 1);
  for (let i = ramp; i <= count - ramp; i++) {
    let total = 0;
    for (let j = -ramp; j <= ramp; j++) total += angles[i + j] * (ramp + 1 - Math.abs(j));
    // Keep points on the station and bridge tangents exactly level in
    // spite of the rounding accumulated by the two steering passes.
    if (Math.abs(total) > 1e-10) eased[i] = total / (ramp + 1) ** 2;
  }
  return eased;
}
