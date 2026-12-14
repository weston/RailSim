// In metres, relative to the centre of the works. One crane alternates
// between the furnaces. The magnet, cables and load follow a single pose.
const ease = (t, a, b) => {
  const v = Math.min(1, Math.max(0, (t - a) / (b - a)));
  return v * v * (3 - 2 * v);
};
export function gantry(seconds, level) {
  const leg = 18,
    period = leg * level;
  const t = seconds % leg,
    lane = Math.floor(seconds / leg) % level;
  const side = lane ? -1 : 1;
  const grab = ease(t, 1, 3) - ease(t, 3.1, 5.2);
  const release = ease(t, 9.4, 11.5) - ease(t, 11.6, 13.6);
  const travel = ease(t, 5.2, 9.4);
  const reset = ease(t, 13.6, 18);
  const next = level === 2 ? -side : side;
  const x = side * (17.5 - 14 * travel) + (next * 17.5 - side * 3.5) * reset;
  const y = -47 - 1.9 * Math.sin(Math.PI * travel) ** 2;
  const z = 7.4 - (grab + release) * (7.4 - 2.925);
  function work(i) {
    const d = (t + (lane === i ? 0 : leg)) % period;
    const sign = i ? -1 : 1;
    // Stock feeds from the outside roller, rises vertically and cools
    // on its way down the return line. Swap loads deep inside the shed.
    if (d < 3) return [sign * 17.5, -78 + 31 * ease(d, -2.7, 3), 2.75];
    if (d <= 11.6) return [x, y, z - 0.175];
    if (d >= period - 2.7) return [sign * 17.5, -78 + 31 * ease(d - period, -2.7, 3), 2.75];
    return [sign * 3.5, -47 - 31 * ease(d, 11.6, Math.min(17.9, period - 2.7)), 2.75];
  }
  return { x, y, z, slabs: level === 1 ? [work(0)] : [work(0), work(1)] };
}
