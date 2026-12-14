// Each crossing belongs to one particular field along a conventional line.
// Reserve space between the same two supports on the outward and return
// journeys. Both slots are also exact samples of the streamed verge.
export function crossingSite(plan, sections, length) {
  if (!plan.crossing) return;
  const [percent, district, kind, side] = plan.crossing;
  const target = (percent * length) / 100;
  let best = Infinity,
    at;
  for (let i = 1; i < sections.length - 1; i++) {
    if (sections[i] !== district) continue;
    for (const slot of [56, 104]) {
      const s = 160 * i + slot;
      if (plan.sights.some(([mark]) => Math.abs((mark * length) / 100 - s) < 38)) continue;
      if (Math.abs(s - target) < best) {
        at = s;
        best = Math.abs(s - target);
      }
    }
  }
  if (at !== undefined) return { at, kind, side };
}

// Share the position of the returning local service with the render loop.
// The second train travels towards smaller distances from the boarding stop.
export const passingRate = 0.85;
export const passingPosition = (meet, position) => meet.at + (meet.at - position) * passingRate;

function closed(distance, length) {
  // Positive distance is still to run. Leave a margin after the last car.
  const t = Math.max(0, Math.min(1, (300 - distance) / 170, (length + 93 + distance) / 80));
  return t * t * (3 - 2 * t);
}

// The hinges are a pure function of position. Re-entering a streamed cell
// or resuming a journey therefore needs no separate animation checkpoint.
export function barriers(shift, fleet) {
  const { crossing, meet } = shift.scenery;
  const point = shift.reverse ? shift.km * 1000 - crossing.at : crossing.at;
  const spec = fleet?.[shift.t.model];
  const length = spec?.rideLength ?? shift.course[0][0];
  const other = meet && fleet?.find((m) => m.code === meet.code);
  return (position = 0) =>
    Math.max(
      closed(point - position, length),
      meet ? closed(passingPosition(meet, position) - point, other?.length ?? 110) : 0,
    );
}
