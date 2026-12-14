// Intermediate stations are scenery. Their floor follows the outside
// rail, but no station in this list adds a stop to a ticket.
const roofs = { castle: 1, relay: 2, gorge: 3, temporary: 4 };

export function throughSite(plan, sections, length, platform) {
  if (!plan.through) return;
  const [section, percent, roof] = plan.through;
  const first = sections.indexOf(section),
    last = sections.lastIndexOf(section);
  // Avoid the ends of the playable platforms on older tickets that
  // have been resumed with a longer train. Leave an eight-metre bay
  // between the end of a canopy and a portal or bridge.
  const low = Math.ceil(Math.max(platform + 8, first * 160 + 8) / 8);
  const high = Math.floor(Math.min(length - platform - 8, (last + 1) * 160 - 8) / 8);
  if (first < 0 || high - low < 4) return;
  const bays = Math.min(high - low, roof === 'temporary' ? 14 : 36, Math.round(length / 80));
  const middle = (length * percent) / 800;
  const start = Math.min(high - bays, Math.max(low, Math.round(middle - bays / 2)));
  return { begin: start * 8, end: (start + bays) * 8, roof: roofs[roof] };
}

// At least one spline sample of level track beyond each platform end.
// Keep every horizontal bearing, including the bend past Shin-Kobe.
export function levelThrough(knots, site) {
  if (!site) return;
  for (let j = 1; j < knots.length; j++) {
    const a = knots[j - 1],
      b = knots[j];
    if (b[0] > site.begin - 4 && a[0] < site.end + 4) a[2] = b[2] = 0;
  }
}
