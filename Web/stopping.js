// A driver's mark belongs to the destination. Different services may
// improve the same mark, but can never pay for the same star twice.
export const entryDistance = 210;
export const entrySpeed = 54;
export const starsFor = (cm) =>
  Math.abs(cm) <= 25 ? 3 : Math.abs(cm) <= 100 ? 2 : Math.abs(cm) <= 300 ? 1 : 0;
export const stationName = (routes, t) => routes[t.edge][t.reverse ? 'a' : 'b'];
export const personal = (game, name) => game.s.stops?.find((record) => record.station === name);
export function validStops(records, state, routes, models) {
  if (records === undefined) return true;
  if (!Array.isArray(records) || records.length > routes.length * 2) return false;
  const unique = new Set();
  for (const x of records) {
    if (
      !x ||
      !Number.isInteger(x.edge) ||
      !state.lines.some((l) => l.id === x.edge) ||
      typeof x.reverse !== 'boolean' ||
      !Number.isInteger(x.model) ||
      !models[x.model] ||
      !Number.isInteger(x.cm) ||
      Math.abs(x.cm) > 300 ||
      unique.has(x.station) ||
      !Number.isSafeInteger(x.clock) ||
      x.clock < 0 ||
      x.clock > state.clock ||
      x.station !== stationName(routes, x)
    )
      return false;
    unique.add(x.station);
  }
  return true;
}
export function validAttempt(resume, train, routes) {
  if (resume.approach === undefined) return true;
  const r = routes[train.edge];
  return (
    resume.approach === true &&
    !resume.auto &&
    !resume.platform &&
    resume.view === 1 &&
    resume.landmark === undefined &&
    resume.yard === undefined &&
    resume.place === undefined &&
    train.speed === entrySpeed &&
    Math.abs((1 - train.precise) * r.km * 1000 - entryDistance) < 0.01
  );
}
export function rateStop(game, t, stop) {
  const station = stationName(game.routes, t),
    prior = personal(game, station);
  const cm = Math.round(-stop.remaining * 100);
  const stars = stop.finished && !stop.rescued && Number.isFinite(cm) ? starsFor(cm) : 0;
  const before = prior ? starsFor(prior.cm) : 0;
  const improved = stars > 0 && (!prior || Math.abs(cm) < Math.abs(prior.cm));
  const cash = 2000 * Math.max(0, stars - before);
  return { station, cm, stars, cash, rail: +(stars === 3 && before < 3), improved };
}
export function acceptStop(game, t, stop) {
  const result = rateStop(game, t, stop);
  if (!result.improved || t.waiting) return result;
  const { station, cm } = result;
  const record = { station, cm, model: t.model, edge: t.edge, reverse: t.reverse, clock: game.s.clock };
  const old = personal(game, station);
  if (old) Object.assign(old, record);
  else (game.s.stops ??= []).push(record);
  game.s.cash += result.cash;
  game.s.rail += result.rail;
  return result;
}
