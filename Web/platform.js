// Animate a small sample at the active door. Tickets belong to the company
// manifest throughout the dwell. A cut to another camera never sells them.
export function interchange() {
  let run,
    leaving,
    seconds = 0;
  const flow = { onboard: 0, walking: [], door: 0 };
  return function step(s, dt) {
    const shift = s.shift;
    flow.walking.length = 0;
    if (!shift) {
      run = null;
      return flow;
    }
    if (shift !== run || leaving !== shift.done) {
      run = shift;
      leaving = shift.done;
      seconds = 0;
    }
    const total = shift.crowd;
    const atDoor = leaving || s.position < 0.2;
    if (leaving && seconds === 0 && !s.openDoor) {
      flow.onboard = total;
      return flow;
    }
    if (!atDoor || !total || (s.door < 0.95 && !s.openDoor)) {
      flow.onboard = leaving ? 0 : total;
      seconds = Infinity;
      return flow;
    }
    const sample = Math.min(total, Math.ceil(Math.sqrt(total)), 8);
    flow.door = (leaving ? shift.km * 1000 : 0) - s.design.nose * 0.01 - 1.6;
    const ready = s.door >= 0.96;
    if (ready) seconds += dt;
    let outside = 0;
    for (let n = 0; n < sample; n++) {
      const u = seconds * 1.24 - n * 1.11;
      // Follow the platform lane to the door, then turn towards the aisle.
      // Start alighting from the same point after the doors open.
      const v = leaving ? u : 3.46 - u;
      if (v < 0) continue;
      if (leaving && !ready) continue;
      if (v > 1.02) outside++;
      if (v > 19) continue;
      const bend = Math.max(0, Math.min(1, (v - 2.25) / 0.84));
      const x = flow.door - Math.max(0, v - 2.64);
      const y = 0.69 + Math.min(v, 2.64) + 0.2 * bend;
      const angle = -Math.PI * 0.5 + bend * Math.PI * 0.5 + (leaving ? Math.PI : 0);
      flow.walking.push({ x, y, angle, n });
    }
    const unloaded = leaving ? Math.floor(total * Math.min(1, seconds / (0.94 * sample + 1.07))) : 0;
    flow.onboard = Math.max(0, total - Math.max(outside, unloaded));
    return flow;
  };
}
