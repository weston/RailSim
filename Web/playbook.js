import { levels, usage, bottleneck } from './capacity.js';
import { icon } from './hud.js';
import { file } from './files.js';
import { Network, DAY } from './network.js';
import { projects } from './strategy.js';
import { canBoard, upgrade } from './dispatch.js';
import { visitors } from './through.js';
import { places, tours } from './landmarks.js';
import { winterLine } from './routes.js';

export const n = (x) => Math.round(x).toLocaleString('en-US');
export const money = (x) =>
  (x < 0 ? '−' : '') +
  '¥' +
  (Math.abs(x) >= 1000
    ? (Math.abs(x) / 1000).toLocaleString('en-US', { maximumFractionDigits: 1 }) + 'm'
    : n(Math.abs(x)) + 'k');
const short = (x) => (x >= 10000 ? (x / 1000).toFixed(1) + 'k' : n(x));
const sign = (x) => (x > 0 ? '+' : '') + money(x);
export const btn = (id, label, cls = '', disabled = false, aria = '') =>
  `<button data-j="${id}" ${aria ? 'aria-label="' + aria + '"' : ''} class="${cls}" ${disabled ? 'disabled' : ''}>${label}</button>`;
export const glyph = (id, key, label, cls = '') => btn(id, icon(key), 'jp-glyph ' + cls, false, label);
export const pair = (label, value) => `<div class="jp-pair"><span>${label}</span><b>${value}</b></div>`;
export const bar = (v, max = 1, color = '') =>
  `<span class="jp-bar"><i style="width:${Math.min(100, Math.max(0, (100 * v) / (max || 1)))}%;background:${color}"></i></span>`;
export const img = (m) =>
  `<img src="${file('Art/Fleet/' + m.code + '.jpg')}" alt="${m.title}" draggable="false">`;
export const title = (r) => r.a + ' – ' + r.b;
export const capacity = (m) => n(m.capacity) + (m.freight ? ' t' : ' riders');
export const rail = (x) => `<span class="jp-rails">${icon('tracks')}${x}</span>`;
export const metric = (value, label) => `<span><b>${value}</b>${label}</span>`;
const tag = (data) =>
  `<span class="jp-tag" style="--color:${levels[data.level].ink};--dot:${levels[data.level].color}"><i></i>${data.label}</span>`;
const stops = (r, t) => (t.reverse ? [r.b, r.a] : [r.a, r.b]);
function trainProgress(r, t, home, index) {
  const pct = 100 * (t.waiting ? 0 : (t.precise ?? t.ticks / t.duration));
  const [from, to] = stops(r, t);
  return `<div class="jp-progress"><b>${from}</b>
    <span class="jp-way" data-motion="${home}:${index}:${+t.reverse}" style="--progress:${pct}%"><i></i><em>${icon('right')}</em></span><b>${to}</b></div>`;
}
export function controls(l, i, labels = true) {
  const t = l.fleet[i];
  if (t.waiting) return btn('depart:' + l.id + ':' + i, icon('clock') + ' Run until departure', 'jp-flat');
  return `<div class="jp-actions jp-ride">${btn('drive:' + i + ':' + l.id, icon('cab') + ' Drive', 'jp-primary')}
    ${btn('ride:' + i + ':' + l.id, icon('seat') + ' Ride')}
    ${labels ? btn('board:' + i + ':' + l.id, icon('walk') + ' Board') : ''}
    ${btn('challenge:' + l.id + ':' + i, icon('star') + ' Challenge', 'jp-challenge')}</div>`;
}
export function cover(g, l, i = 0, compact = false, viewed = l) {
  if (!l.fleet.length) {
    const call = visitors(g, l)[0];
    if (call) return cover(g, call.home, call.slot, compact, l);
    return `<section class="jp-cover jp-parked"><b>${title(g.routes[l.id])}</b>
      <span>${icon('tracks')} Idle track</span>
      ${btn('line:' + l.id, icon('plus') + ' Start a service', 'jp-primary')}</section>`;
  }
  const t = l.fleet[i],
    m = g.models[t.model],
    r = g.routes[t.edge];
  const label = compact ? 'line:' + viewed.id : 'service:' + l.id + ':' + i;
  const service = t.stops ? t.stops[0].from + ' ↔ ' + t.stops[t.stops.length / 2 - 1].to : title(r);
  const heading = compact && viewed !== l ? title(g.routes[viewed.id]) : service;
  const life = t.waiting
    ? 'Waiting'
    : m.freight
      ? n(t.load) + ' t' + (t.parts ? ' · ' + n(t.parts) + ' t parts' : '')
      : n(t.load) + ' riders';
  const vista = places.find((p) => p.edge === t.edge) ?? places.find((p) => tours(t, p));
  return `<section class="jp-cover ${compact ? 'is-compact' : ''}">
    ${btn(
      label,
      `${r.id === winterLine && m.code === 'C11' ? `<img src="${file('Art/Spots/winter.jpg')}" alt="C11 on the winter line">` : img(m)}
    <span class="jp-live ${t.waiting || t.restricted ? 'is-paused' : ''}"><i></i>${t.waiting ? 'Waiting' : t.restricted ? 'Signal hold' : 'In service'}</span>
    <span class="jp-cover-text"><small>${m.title} · ${viewed === l ? life : 'Visiting service'}</small><b>${heading}</b></span>${icon('right')}`,
      'jp-photo',
    )}
    ${m.freight ? btn('works:' + (g.s.works?.[r.b] && !g.s.works?.[r.a] ? r.b : r.a), icon('works') + 'Steelworks', 'jp-scenic jp-yard-badge') : vista ? btn('scenic:' + vista.id + ':' + l.id + ':' + i, icon('camera') + vista.short, 'jp-scenic', false, 'Photograph ' + vista.name) : ''}
    ${trainProgress(r, t, l.id, i)}
    ${controls(l, i, canBoard(g, t))}</section>`;
}
export function suggestion(g, r, model, from = r.a) {
  const end = from === r.a ? r.b : r.a;
  const m = g.models[model],
    q = g.quote(r, model);
  const d = g.demand(r),
    other = g.demand(r, 1, true);
  const total = m.freight ? short(d[1] + other[1]) + ' t' : short(d[0] + other[0]);
  return btn(
    'line:' + r.id,
    `<i class="jp-picto ${m.freight ? 'is-freight' : ''}">${icon(m.freight ? 'goods' : 'people')}</i>
    <span><b>${from} → ${end}</b><small>${total}${m.freight ? '' : ' riders'}/day · ${r.km} km</small></span>
    <span class="jp-right"><b class="${q.ok ? '' : 'is-locked'}">${g.creative ? 'Free' : money(q.cash)}</b><small>${rail(q.rail)} rail</small></span>
    ${icon('right')}`,
    'jp-choice',
  );
}
export function winterOffer(g, model) {
  const r = g.routes[winterLine];
  const price = g.quote(r, model);
  const people = g.demand(r)[0] + g.demand(r, 1, true)[0];
  return btn(
    'line:' + r.id,
    `<img src="${file('Art/Spots/winter.jpg')}" alt="">
    <span class="jp-snow-label">${icon('snow')} Hokkaido · C11</span>
    <span class="jp-snow-quote">
      <span><b>${title(r)}</b><small>${n(people)} riders/day · ${r.km} km</small></span>
      <span class="jp-right"><b>${g.creative ? 'Free' : money(price.cash)}</b><small>${rail(price.rail)} rail</small></span>
      ${icon('right')}
    </span>`,
    'jp-snow-offer',
  );
}
export function winterProgress(g) {
  const task = g.winterOrder;
  return `<div class="jp-winter-goal">
    <span class="jp-snowflake">${icon(task.done ? 'check' : 'snow')}</span>
    <span><b>${task.done ? 'Winter line complete' : n(task.value) + ' / ' + n(task.max) + ' riders'}</b>
    ${bar(task.value, task.max)}</span>
    <strong>${task.done ? 'Earned ' : '+'}${money(task.cash)}<small>+${task.rail} rail</small></strong>
  </div>`;
}
export function lineRow(g, l, data = usage(g, l)) {
  const r = g.routes[l.id],
    part = data.parts[data.focus],
    m = g.models[l.fleet[0]?.model ?? visitors(g, l)[0]?.train.model],
    trains = data.parts[0].services + data.parts[1].services;
  return btn(
    'line:' + l.id,
    `${m ? img(m) : icon('tracks')}<span><b>${title(r)}</b><small>${trains} train${trains === 1 ? '' : 's'} · ${sign(data.net)}</small></span>
    <span class="jp-right">${tag(data)}${bar(part.fill, 1, levels[data.level].color)}</span>${icon('right')}`,
    'jp-choice jp-owned',
  );
}
export function operations(g) {
  const items = g.lines
    .map((l) => ({ l, d: usage(g, l) }))
    .sort((a, b) => b.d.level - a.d.level || b.d.delay - a.d.delay);
  return `<div class="jp-between"><h2>Line capacity</h2><span class="jp-pill">${g.count} lines</span></div>
  <div class="jp-scale">${['Spare', 'Steady', 'Busy', 'Full'].map((name, i) => `<span><i style="background:${levels[i].color}"></i>${name}</span>`).join('')}</div>
  ${items
    .map(({ l, d }) =>
      btn(
        'usage:' + l.id,
        `<div class="jp-between"><b>${title(g.routes[l.id])}</b>${tag(d)}</div>
    ${d.parts
      .map((p) =>
        !p.services
          ? ''
          : `<div class="jp-load-row">${icon(p.freight ? 'goods' : 'people')}${bar(p.fill, 1, levels[Math.max(0, p.severity)].color)}<strong>${p.capacity ? Math.round(p.fill * 100) + '%' : '–'}</strong>
      <span>${n(p.waiting[0] + p.waiting[1])}${p.freight ? ' t' : ''} waiting</span></div>`,
      )
      .join('')}
    <div class="jp-between"><small>${d.delay ? d.delay + ' min held' : 'No delays'}</small><strong>Improve line ${icon('right')}</strong></div>`,
        'jp-card jp-load-card',
      ),
    )
    .join('')}`;
}
export function capacityCard(g, l, focus, full) {
  const d = usage(g, l),
    kind = focus ?? d.focus,
    p = d.parts[kind],
    r = g.routes[l.id];
  const reason = bottleneck(g, l, d, kind);
  const pct = p.capacity ? Math.round(p.fill * 100) + '%' : '–';
  const loadColor = levels[Math.max(0, p.severity)].color;
  if (!full)
    return btn(
      'usage:' + l.id,
      `<div class="jp-between"><b>Line capacity</b>${tag(d)}</div>
    <div class="jp-load-row">${icon(p.freight ? 'goods' : 'people')}${bar(p.fill, 1, loadColor)}<b>${pct}</b>
    <span>${n(p.waiting[0] + p.waiting[1])}${kind ? ' t' : ''} waiting</span></div>
    <div class="jp-between"><small>${d.delay ? d.delay + ' min held' : 'Last 24 hours'}</small><strong>Optimize ${icon('right')}</strong></div>`,
      'jp-card jp-load-card',
    );
  const max = Math.max(...p.trend.map((b) => b[1]), 1),
    unit = kind ? ' t' : '';
  const tripChart = p.trend
    .map(
      (b) =>
        `<span style="height:${Math.max(3, (100 * b[1]) / max)}%"><i style="height:${(100 * b[0]) / (b[1] || 1)}%;background:${b[0] === b[1] ? '#fcb745' : '#1fbea0'}"></i></span>`,
    )
    .join('');
  return `<div class="jp-between"><h2>${title(r)}</h2>${tag(d)}</div>
    <div class="jp-actions jp-kind">${d.parts.map((v, i) => btn('measure:' + i, icon(v.freight ? 'goods' : 'people') + (i ? ' Freight' : ' Riders'), kind === i ? 'jp-picked' : '', !v.services && (!r.goods || r.fast))).join('')}</div>
    <div class="jp-stats">${metric(pct, kind ? 'Load' : 'Seats filled')}${metric(short(p.delivered) + unit, 'Carried')}${metric(n(p.waiting[0] + p.waiting[1]) + unit, 'In queue')}</div>
    <div class="jp-box">
    <div class="jp-between"><b>${kind ? 'Cargo' : 'Riders'} / capacity</b><span>${n(p.load)} / ${n(p.capacity)}${unit}</span></div>
    <div class="jp-chart">${tripChart}</div>
    <div class="jp-between"><small>24h ago</small><small>${n(p.trips)} departures</small><small>Now</small></div>
    ${pair('Full with a queue', p.left + ' trips') + pair('Turned away', n(p.lost) + unit)}
    </div>
    <div class="jp-between jp-caption">Pressure points</div>
    <div class="jp-box">
      ${pair(r.a + ' → ' + r.b, n(p.waiting[0]) + unit + ' waiting')}
      ${pair(r.b + ' → ' + r.a, n(p.waiting[1]) + unit + ' waiting')}
      ${pair('Busy track', n(d.block) + ' min') + pair('Busy platform', n(d.platform) + ' min')}
    </div>
    ${reason.kind === 'free' ? '' : `<div class="jp-guide">${icon('up')} ${reason.label}</div>`}`;
}
// A preview runs an isolated copy of the actual simulation. Neither money,
// schedules, awards nor the current set of passengers are touched.
export function trial(g, l, kind) {
  const route = g.routes[l.id],
    option = bottleneck(g, l, usage(g, l), kind);
  const source = g.save();
  function run(label, action, change, railCost = 0) {
    const sim = new Network(g.models);
    if (!sim.restore(source)) return null;
    const line = sim.byId.get(l.id),
      before = sim.s.capital;
    const prior = line.profit,
      delivered = line[kind ? 'tonnes' : 'riders'],
      delay = line.delayed;
    let departures = 0;
    sim.onDispatch = (t, edge) => {
      if (edge === line && Number(g.models[t.model].freight) === kind) departures++;
    };
    sim.s.cash += 2000000;
    sim.s.rail += 200;
    if (change && !change(sim, line)) return null;
    const capital = sim.s.capital - before,
      rail = sim.creative ? 0 : railCost;
    for (let i = 0; i < DAY; i++) sim.step();
    return {
      label,
      action,
      capital,
      rail,
      departures,
      delay: (line.delayed - delay) * 12,
      net: line.profit - prior,
      units: line[kind ? 'tonnes' : 'riders'] - delivered,
    };
  }
  const base = run('As scheduled', '');
  if (!base) return [];
  const options = [base];
  const suitable = l.fleet.findIndex((t) => +g.models[t.model].freight === kind);
  if (suitable >= 0) {
    const t = l.fleet[suitable];
    const efficient = t.pattern === 1 ? 0 : 1;
    options.push(
      run(
        (efficient ? 'Express' : 'Auto') + (l.fleet.length > 1 ? ' · #' + (suitable + 1) : ''),
        'timing:' + suitable + ':' + efficient,
        (s, v) => s.setPattern(v.fleet[suitable], efficient),
      ),
    );
    if (!kind) {
      const target = l.fare === 0 ? 1 : 0;
      options.push(
        run(target ? 'Standard fares' : 'Value fares', 'fare:' + target, (s) => s.setFare(l.id, target)),
      );
    }
  }
  if (l.fleet.length > 1) {
    for (const [label, plan] of [
      ['Stagger slots', 'space'],
      ['Express fleet', 'express'],
      ['Auto fleet', 'auto'],
    ]) {
      if (
        (plan === 'auto' && l.fleet.every((t) => t.pattern === 0)) ||
        (plan === 'express' && l.fleet.every((t) => t.pattern === 1))
      )
        continue;
      options.push(run(label, 'spacing:' + plan, (s, v) => s.setFleetPattern(v, plan)));
    }
    if (route.goods && l.priority !== kind + 1 && l.fleet.some((t) => +g.models[t.model].freight !== kind)) {
      options.push(
        run(kind ? 'Freight first' : 'Riders first', 'priority:' + (kind + 1), (s, v) =>
          s.prioritize(v, kind + 1),
        ),
      );
    }
  }
  if (option.kind === 'platform')
    options.push(
      run(option.origin + ' platform', 'addPlatform:' + option.origin, (s) => s.platform(option.origin), 2),
    );
  if (option.kind === 'blocks') {
    options.push(run('More signal blocks', 'signal', (s, v) => s.signal(v), upgrade(g, l).rail));
  }
  if ((option.kind === 'signals' || option.kind === 'blocks') && !g.has('control')) {
    const i = projects.findIndex((p) => p.id === 'control');
    options.push(run('Digital signaling', 'project:' + i, (s) => s.project(i), projects[i].rail));
  }
  const slot = l.fleet.length < 8 ? l.fleet.length : suitable;
  if (slot >= 0) {
    const best = g.models
      .map((m, i) => ({ m, i }))
      .filter(({ m, i }) => +m.freight === kind && !g.quote(route, i, slot, true).reason)
      .sort(
        (a, b) =>
          b.m.capacity / g.service(route, b.m, l.fare).duration -
          a.m.capacity / g.service(route, a.m, l.fare).duration,
      )[0];
    if (best)
      options.push(
        run(
          (slot < l.fleet.length ? 'Replace with ' : 'Add ') +
            best.m.code +
            (g.quote(route, best.i, slot, true).signal ? ' + signals' : ''),
          'compare:' + slot + ':' + best.i,
          (s) => s.order(l.id, best.i, slot, true),
          g.quote(route, best.i, slot, true).rail,
        ),
      );
  }
  return options.filter(Boolean);
}
export function trialPanel(result, kind, g) {
  if (!result?.length) return btn('trial', icon('chart') + ' Compare the next 24 hours', 'jp-primary');
  const biggest = Math.max(...result.map((v) => v.units), 1);
  return `<div class="jp-caption">Next 24 hours · ${kind ? 'tonnes' : 'riders'}</div>${result
    .map((v, i) => {
      const delta = v.units - result[0].units;
      const content = `<div class="jp-between"><b>${v.label}</b><b>${n(v.units)}${delta ? ' (' + (delta > 0 ? '+' : '') + n(delta) + ')' : ''}</b></div>
      ${bar(v.units, biggest, i ? '#1aa98a' : '#99adba')}
      <div class="jp-between"><small>${n(v.departures)} departures</small><small>${n(v.delay)} min held</small></div>
      <div class="jp-between"><small>${sign(v.net)} operating</small><strong>${v.action ? (v.action.startsWith('compare') ? 'View ' + money(v.capital) + ' order' : v.capital ? 'Buy · ' + money(v.capital) + ' / ' + v.rail + ' rail' : 'Apply') : 'Current'}</strong></div>`;
      return i
        ? btn(
            v.action,
            content,
            'jp-card jp-load-card',
            !v.action.startsWith('compare') && !g.creative && (g.s.cash < v.capital || g.s.rail < v.rail),
          )
        : `<div class="jp-box">${content}</div>`;
    })
    .join('')}`;
}
