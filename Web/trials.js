// The 18 km proving ground uses the same vehicle and track integrator as
// national services. Times below are in simulated seconds, speeds in km/h.
// Keep one complete fastest run, its predecessor and the most recent run.
export const trialFields = [
  ['elapsed', '18 km'],
  ['sixty', '0–60 km/h'],
  ['kilometre', 'First km'],
  ['peak', 'Top speed'],
  ['braking', '60–0 km/h'],
];
const object = (x) => x && typeof x === 'object' && !Array.isArray(x);
const decimal = (n) => Math.round(n * 10) / 10;
function validRun(r, model) {
  if (
    !object(r) ||
    !trialFields.every(([key]) => Number.isFinite(r[key]) && r[key] >= 0 && decimal(r[key]) === r[key])
  )
    return false;
  if (
    !r.elapsed ||
    !r.kilometre ||
    !r.peak ||
    r.kilometre >= r.elapsed ||
    r.peak > model.speed + 6 ||
    r.braking > 18000 ||
    r.elapsed * r.peak < 17995 * 3.6 ||
    r.kilometre * r.peak < 995 * 3.6 ||
    r.sixty >= r.elapsed
  )
    return false;
  return (
    Array.isArray(r.trace) &&
    r.trace.length === 37 &&
    r.trace[0] === 0 &&
    r.trace[36] === 0 &&
    r.trace.every((v) => Number.isInteger(v) && v >= 0 && v <= Math.ceil(r.peak))
  );
}
export function validTrials(entries, models) {
  if (entries === undefined) return true;
  return (
    object(entries) &&
    Object.entries(entries).every(([id, t]) => {
      const model = models[id];
      return (
        String(+id) === id &&
        Number.isInteger(+id) &&
        model &&
        object(t) &&
        Number.isSafeInteger(t.count) &&
        t.count > 0 &&
        validRun(t.best, model) &&
        validRun(t.last, model) &&
        t.last.elapsed >= t.best.elapsed &&
        Number.isFinite(t.previous) &&
        (!t.previous || t.previous >= t.best.elapsed)
      );
    })
  );
}
export function kindsTested(game) {
  return new Set(Object.keys(game.s.trials ?? {}).map((id) => game.models[id].family)).size;
}
export function fastest(entries, exclude = -1) {
  return Object.keys(entries ?? {})
    .map(Number)
    .filter((i) => i !== exclude)
    .sort((a, b) => entries[a].best.elapsed - entries[b].best.elapsed)[0];
}
export function finishTrial(game, id, trial) {
  if (!Number.isInteger(id) || !game.models[id] || !trial?.finished) return null;
  const run = Object.fromEntries(trialFields.map(([k]) => [k, decimal(trial[k])]));
  run.trace = trial.trace.slice();
  if (!validRun(run, game.models[id])) return null;
  const entries = (game.s.trials ??= {});
  const before = entries[id];
  const best = before?.best;
  const improved = best && run.elapsed < best.elapsed;
  entries[id] = {
    count: (before?.count ?? 0) + 1,
    best: !best || improved ? run : best,
    last: run,
    previous: improved ? best.elapsed : (before?.previous ?? 0),
  };
  game.checkGoals();
  return entries[id];
}
export function trialTime(n) {
  const d = Math.round(n * 10);
  return Math.floor(d / 600) + ':' + String(Math.floor(d / 10) % 60).padStart(2, '0') + '.' + (d % 10);
}
export function trialValue(key, value) {
  if (!value) return '—';
  if (key === 'elapsed') return trialTime(value);
  return value.toFixed(1) + (key === 'peak' ? ' km/h' : key === 'braking' ? ' m' : ' s');
}
