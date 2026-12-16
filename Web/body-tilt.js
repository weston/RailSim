import { Matrix4, MathUtils } from 'three';

// Roll the saloon about a virtual pivot, keeping the two trucks
// and their axles on the track plane. Matrices are in car metres, Z up.
// The driver camera has its own level horizon in Journey.
// The 885 uses a roller tilting system with the virtual pivot higher
// than the E353 air springs. These are game tuning values in metres.
export const tiltDegrees = (pendulum) => (pendulum ? 4.5 : 1.5);
const motion = new Matrix4();
function roll(matrix, angle, pivot) {
  matrix.makeRotationX(angle);
  matrix.elements[13] = pivot * Math.sin(angle);
  matrix.elements[14] = pivot * (1 - Math.cos(angle));
}
export function suspension(coach, fraction, pendulum = false) {
  const { body, trucks } = coach;
  if (!trucks) return;
  const pivot = pendulum ? 1.81 : 0.897;
  const angle = fraction * MathUtils.degToRad(tiltDegrees(pendulum));
  roll(motion, angle, pivot);
  body.matrix.multiply(motion);
  body.matrixWorldNeedsUpdate = true;
  trucks.matrixAutoUpdate = false;
  roll(trucks.matrix, -angle, pivot);
  trucks.matrixWorldNeedsUpdate = true;
}

// Estimate lateral acceleration from the change in heading between
// the cars on either side. The arc length and headings are invariant
// to a change of floating origin. Always read the track frames before
// moving a body so identical curves have identical lean in both directions.
export function followCurve(coaches, speed, pendulum = false) {
  const last = coaches.length - 1;
  if (last < 1) return;
  for (let i = 0; i <= last; i++) {
    const a = coaches[Math.max(i - 1, 0)].body.matrix.elements;
    const b = coaches[Math.min(i + 1, last)].body.matrix.elements;
    const d = Math.hypot(a[12] - b[12], a[13] - b[13], a[14] - b[14]);
    const lateral = (speed * speed * (b[0] * a[1] - b[1] * a[0])) / Math.max(1, d);
    coaches[i].tilt = -Math.sign(lateral) * MathUtils.smoothstep(Math.abs(lateral), 0.048, 0.89);
  }
  for (const coach of coaches) suspension(coach, coach.tilt, pendulum);
}
