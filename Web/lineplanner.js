import { Network, DAY } from './network.js';
import { overhead } from './strategy.js';
import { journeys, outward, quotePath, servicePlans, visitors } from './through.js';
import { btn, money, rail, n, pair, img, title } from './playbook.js';
import { icon } from './hud.js';

// A projection counts arrivals at the final destination once. Count departures
// separately on the old corridor, including other trains that call there.
export function projectService(g, home, t, q = null) {
  const sim = new Network(g.models);
  if (!sim.restore(g.save())) return null;
  const line = sim.byId.get(home.id),
    train = line.fleet[home.fleet.indexOf(t)];
  if (!train) return null;
  if (q?.changed) {
    // Even an unaffordable route can be inspected. Ticket yields, operating
    // costs, demand and timetables still use the company's own settings.
    sim.s.cash += q.cash;
    sim.s.rail += q.rail;
    if (!sim.routeTrain(line, train, q.ids, q.reverse)) return null;
  }
  const freight = g.models[t.model].freight;
  const field = freight ? 'tonnes' : 'riders';
  const profit = () => sim.lines.reduce((p, l) => p + l.profit, 0);
  const riders = sim.s[field],
    net = profit();
  let departures = 0;
  sim.onDispatch = (other, edge) => {
    if (edge === line && sim.models[other.model].freight === freight) departures++;
  };
  for (let i = 0; i < DAY; i++) sim.step();
  return { departures, net: profit() - net - overhead(sim), units: sim.s[field] - riders };
}

export function editService(g, home, t) {
  const path = outward(t, home, g.routes);
  const q = quotePath(
    g,
    home,
    t,
    path.map((l) => l.id),
    path[0].reverse,
  );
  if (!q) return null;
  const editor = { home, t, history: [q], index: 0, before: projectService(g, home, t) };
  return updateEditor(g, editor);
}

export function updateEditor(g, e, next = null) {
  if (next) {
    e.history.length = ++e.index;
    e.history.push(next);
  }
  const q = e.history[e.index];
  e.q = q;
  e.names = [q.path[0].from, ...q.path.map((l) => l.to)];
  e.offers = servicePlans(g, e.home, e.t, q.path);
  e.after = q.changed ? projectService(g, e.home, e.t, q) : null;
  return e;
}
export function trimService(g, e, first) {
  const path = first ? e.q.path.slice(1) : e.q.path.slice(0, -1);
  if (!path.length) return;
  const q = quotePath(
    g,
    e.home,
    e.t,
    path.map((leg) => leg.id),
    path[0].reverse,
  );
  if (q) updateEditor(g, e, q);
}

export function serviceButton(g, l, i, compact = false) {
  const t = l.fleet[i];
  if (!t || t.loop || t.next !== null) return '';
  if (t.change) return `<div class="jp-guide">${icon('clock')} Changing at ${nextChange(t)}</div>`;
  const active = t.stops,
    m = g.models[t.model];
  const path = outward(t, l, g.routes);
  const offers = servicePlans(g, l, t, path);
  if (!active && !offers.length) return '';
  const label = active ? 'Edit stops' : 'Add stops';
  const via = active ? path[0].from + ' ↔ ' + path.at(-1).to : offers[0].to;
  if (compact) return btn('stops:' + i, icon('route') + ' ' + label, 'jp-via-short');
  return btn(
    'stops:' + i,
    `<i>${icon('route')}</i><span><b>${active ? via : label}</b><small>${active ? m.code + ' · ' + (path.length + 1) + ' stops · Both ways' : 'Keep your ' + m.code + ' · ' + (offers.length === 1 ? 'Reach ' + via : offers.length + ' possible stops')}</small></span>${active ? '<strong>Edit stops</strong>' : ''}${icon('right')}`,
    'jp-choice jp-via',
  );
}

function nextChange(t) {
  const at = t.stops.findIndex((l) => l.id === t.edge && l.reverse === t.reverse);
  const first = [...t.stops.slice(at + 1), ...t.stops.slice(0, at)].find((l) =>
    t.change.some((v) => v.id === l.id),
  );
  return first?.from || t.change[0].from;
}

// Show the less expensive option alongside a new train order.
export function reuseOffer(g, r, freight) {
  let option = null;
  for (const home of g.lines) {
    home.fleet.forEach((t, i) => {
      const m = g.models[t.model];
      if (t.loop || t.change || t.next !== null || m.freight !== freight || g.compatible(r, m)) return;
      const path = outward(t, home, g.routes);
      if (![path[0].from, path.at(-1).to].some((v) => v === r.a || v === r.b)) return;
      const match = servicePlans(g, home, t, path).find((v) => v.id === r.id);
      if (match && (!option || match.q.cash < option.q.cash)) option = { m, home, i, ...match };
    });
  }
  if (!option) return '';
  const { m, home, i, q, from, to } = option;
  return btn(
    'reuse:' + home.id + ':' + i + ':' + r.id,
    `<i>${icon('route')}</i><span><b>Extend your ${m.code}</b><small>${from} → ${to} · Same train</small></span>
  <strong>${g.creative ? 'Free' : money(q.cash)}</strong>${icon('right')}`,
    'jp-choice jp-via',
  );
}
function deltas(g, e) {
  const a = e.before,
    b = e.after;
  if (!a || !b) return '';
  const m = g.models[e.t.model];
  const row = (name, key, format = n, unit = '') =>
    `<div class="jp-effect"><span>${name}</span><span>${format(a[key])}${unit}</span>${icon('right')}<strong class="${a[key] > b[key] ? 'is-down' : a[key] === b[key] ? 'is-even' : ''}">${format(b[key])}${unit}</strong></div>`;
  return `<div class="jp-compare-service"><div class="jp-between"><b>Next 24 hours</b><small>Current → Proposed</small></div>
    ${row(title(g.routes[e.home.id]), 'departures', n, ' trips')}
    ${row(m.freight ? 'Tonnes delivered' : 'Riders delivered', 'units')}
    ${row('Company profit', 'net', money)}</div>`;
}
export function planner(g, e) {
  const { t, home, q, offers, index, names, history } = e;
  const m = g.models[t.model];
  const marker = names
    .map((name, i) => {
      const first = i === 0,
        last = i === names.length - 1;
      const edge = first ? q.path[0] : q.path[i - 1];
      const remove = (first || last) && edge.id !== home.id;
      const added = !first && !g.byId.has(edge.id);
      return `<div class="jp-stop ${added ? 'is-proposed' : ''}"><i>${i + 1}</i><b>${name}</b>
      <small>${!i ? '' : n(g.routes[edge.id].km) + ' km'}</small>
      ${remove ? btn('trim:' + Number(first), icon('minus'), 'jp-glyph', false, 'Remove ' + name) : ''}</div>`;
    })
    .join('');
  function add({ from, to, id, q: offer }) {
    const r = g.routes[id],
      l = g.byId.get(id);
    const k = +m.freight;
    const demand = g.demand(r, l?.fare, false)[k] + g.demand(r, l?.fare, true)[k];
    const price = offer.cash - q.cash;
    const amount = g.creative ? 'Free' : price ? money(price) : 'Owned';
    return btn(
      'append:' + id,
      `<i>${icon('plus')}</i><span><b>${to}</b><small>From ${from} · ${n(demand)}${m.freight ? ' t' : ' riders'}/day</small></span>
      <span class="jp-right"><b>${amount}</b><small>${price && !g.creative ? rail(offer.rail - q.rail) + ' rail' : n(r.km) + ' km'}</small></span>`,
      'jp-choice jp-via jp-option-stop',
    );
  }
  const work = q.works
    .map((v) =>
      pair(
        (v.build ? title(g.routes[v.id]) : 'Platforms') + (v.build && v.extension ? ' + platforms' : ''),
        g.creative ? 'Free' : money(v.cash) + ' ' + rail(v.rail),
      ),
    )
    .join('');
  return `<div class="jp-between jp-edit-head">
    ${btn('back', icon('left') + ' Cancel', 'jp-link')}
    <span class="jp-pill">${m.code} · ${n(q.km)} km</span>
    <div>${btn('undoStop', icon('undo'), 'jp-glyph', index === 0, 'Undo stop edit')}${btn('redoStop', icon('redo'), 'jp-glyph', index === history.length - 1, 'Redo stop edit')}</div>
  </div>
  <div class="jp-between"><h2>${names.length} stops</h2><small>${icon('return')} Both ways</small></div>
  <div class="jp-stop-list">${marker}</div>
  ${deltas(g, e)}
  ${offers.length ? '<div class="jp-caption">Add a stop</div>' + offers.map(add).join('') : '<div class="jp-guide">' + icon('check') + ' End of the line</div>'}
  ${work ? '<div class="jp-caption">Construction</div><div class="jp-box">' + work + '</div>' : ''}`;
}

export function commitButton(g, e) {
  const { q } = e;
  if (!q.changed) return '';
  const need =
    g.s.cash < q.cash ? 'Need ' + money(q.cash - g.s.cash) : 'Need ' + (q.rail - g.s.rail) + ' rail';
  const label = q.works.length ? 'Build & run' : 'Save stops';
  const cost = g.creative ? 'Free' : q.cash ? money(q.cash) + ' · ' + rail(q.rail) : 'No cost';
  return btn(
    'runStops',
    `<span>${icon(q.ok ? 'check' : 'lock')}${q.ok ? label : need}</span><span>${cost}</span>`,
    'jp-primary jp-confirm',
    !q.ok,
  );
}
export function visiting(g, l) {
  const calls = visitors(g, l);
  return calls.length
    ? `<div class="jp-caption">Visiting trains</div>${calls
        .map(({ train, home, slot }) => {
          const legs = journeys(train);
          const stops = train.loop ? legs : legs.slice(0, legs.length / 2);
          return btn(
            'service:' + home.id + ':' + slot,
            `${img(g.models[train.model])}<span><b>${g.models[train.model].title}</b><small>${stops[0].from} ${train.loop ? '↻' : '↔'} ${stops.at(-1).to}</small></span>${icon('right')}`,
            'jp-choice jp-owned',
          );
        })
        .join('')}`
    : '';
}
