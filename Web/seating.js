// The economic capacity includes standing room on suburban trains. Keep the
// same manifest when changing camera, car or graphics quality. Occupied seats
// are a proportional sample of ticket holders bounded by real seat anchors.
function tumble(x) {
  x = Math.imul(x ^ (x >>> 16), 0x7feb352d);
  x = Math.imul(x ^ (x >>> 15), 0x846ca68b);
  return (x ^ (x >>> 16)) >>> 0;
}

export function seating(layouts, capacity, seed) {
  const cars = layouts.map((anchors, car) => {
    const places = [];
    if (!anchors) return places;
    for (let i = 0; i < anchors.length; i += 4) {
      const [x, y, z, yaw] = anchors.subarray(i, i + 4);
      const index = i / 4;
      const key = tumble(seed * 257 + car * 1024 + index + 1);
      places.push({ car, index, x, y, z, yaw, key, level: z > 2 ? 1 : z < 1.4 ? 2 : 0, occupied: false });
    }
    return places;
  });
  const ordered = cars.flat().sort((a, b) => a.key - b.key);
  let current;
  function fill(tickets, chosenCar = -1, chosenIndex = -1) {
    const player = cars[chosenCar]?.[chosenIndex];
    const count = Math.min(
      ordered.length - (player ? 1 : 0),
      tickets,
      Math.round((ordered.length * tickets) / Math.max(capacity, 1)),
    );
    if (current?.player === player && current?.count === count) return current;
    let seated = 0;
    for (const seat of ordered) {
      seat.occupied = seat !== player && seated < count;
      if (seat.occupied) seated++;
    }
    current = { count: seated, player };
    return current;
  }
  return { cars, fill };
}

export function seatRows(car, level) {
  const seats = car.filter((s) => s.level === level);
  const byOffset = new Map();
  const largest = Math.max(0, ...seats.map((s) => s.y));
  const double = seats.some((s) => largest - Math.abs(s.y) > 0.25);
  const bench = seats.some((s) => Math.abs(Math.sin(s.yaw)) > 0.5);
  for (const s of seats) {
    const row = byOffset.get(s.x) || [];
    row.push(s);
    byOffset.set(s.x, row);
  }
  const rows = Array.from(byOffset.entries())
    .sort(([a], [b]) => b - a)
    .map(([, row]) => row.sort((a, b) => b.y - a.y));
  return { rows, double, bench };
}
