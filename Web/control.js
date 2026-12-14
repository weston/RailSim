import { icon } from './hud.js';
import { btn, bar, money, rail, n, metric } from './playbook.js';
import { directions, tracks, sections, along, nextWindow, kinds, upgrade, limit } from './dispatch.js';
import { clockText } from './strategy.js';

export function selector(g, l, slot) {
  if (l.fleet.length < 2) return '';
  return `<div class="jp-roster" style="--cols:${Math.min(4, l.fleet.length)}">${l.fleet
    .map((t, i) => {
      const m = g.models[t.model];
      const paused = t.waiting || t.restricted;
      return btn(
        'slot:' + i,
        `<span><b>${i + 1}</b>${m.code}</span>${bar(t.waiting ? 1 : t.load, m.capacity, paused ? '#fdbb50' : t.load === m.capacity ? '#ff8271' : '#25c9a8')}`,
        i === slot ? 'jp-picked' : '',
        false,
        'Train ' + (i + 1) + ' · ' + m.title + (paused ? ' · Waiting' : ''),
      );
    })
    .join('')}</div>`;
}

export function diagram(g, l, slot) {
  const r = g.routes[l.id],
    lanes = Array.from({ length: tracks(l) }, () => []);
  const parked = [];
  const first = g.s.clock;
  for (const home of g.lines)
    home.fleet.forEach((t, i) => {
      if (t.edge !== l.id) return;
      const row = { home, t, i };
      if (t.waiting) parked.push(row);
      else lanes[t.track].push({ ...row, position: t.reverse ? 1 - along(t) : along(t) });
    });
  function mark({ home, t, i }, position) {
    const active = l === home && i === slot;
    const id = l === home ? 'slot:' + i : 'service:' + home.id + ':' + i;
    const model = g.models[t.model];
    const title =
      'Train ' +
      (i + 1) +
      ' ' +
      model.code +
      ' · ' +
      (t.reverse ? r.b : r.a) +
      ' to ' +
      (t.reverse ? r.a : r.b);
    return btn(
      id,
      `<i style="--at:${position}%" class="${t.restricted ? 'hold' : model.freight ? 'cargo' : ''}">${t.reverse ? '‹' : ''}${home === l ? i + 1 : icon('route')}${t.reverse ? '' : '›'}</i>`,
      'jp-unit' + (active ? ' is-selected' : ''),
      false,
      title,
    ).replace('<button ', '<button style="--at:' + position + '%" ');
  }
  const k = sections(g, l);
  let total = 0;
  const rows = lanes
    .map((lane, i) => {
      // Keep touch targets distinct when two services are close together.
      lane.sort((a, b) => a.position - b.position);
      total += lane.length;
      let right = -18;
      const pins = lane
        .map((v, j) => {
          const p = Math.max(right + 18, Math.min(v.position * 100, 100 - (lane.length - 1 - j) * 18));
          right = p;
          return mark(v, p);
        })
        .join('');
      // One signal at each end. A train going the other way locks the
      // opposing entrance even once it has cleared its first section.
      const stopped = (reverse) =>
        (lanes.length > 1 && +reverse !== i) ||
        lane.length >= k ||
        lane.some((v) => v.t.reverse !== reverse || along(v.t) < 1 / k);
      return `<div class="jp-lane">
      <i class="jp-indicator ${stopped(false) ? 'stopped' : ''}"></i>
      <span style="--sections:${k}">${pins}</span>
      <i class="jp-indicator ${stopped(true) ? 'stopped' : ''}"></i></div>`;
    })
    .join('');
  return `<section class="jp-signal-panel">
    <div class="jp-between"><b>${r.a}</b><small>${total} running</small><b>${r.b}</b></div>
    ${rows}
    ${
      parked.length
        ? '<div class="jp-yard">' +
          parked
            .map(({ home, t, i }) => {
              const next = nextWindow(t, first);
              return btn(
                home === l ? 'slot:' + i : 'service:' + home.id + ':' + i,
                icon('clock') +
                  ' ' +
                  (home === l ? '#' + (i + 1) : g.models[t.model].code) +
                  ' · ' +
                  (next > first ? clockText(next) : 'Held'),
                l === home && i === slot ? 'active' : '',
              );
            })
            .join('') +
          '</div>'
        : ''
    }
    <div class="jp-between jp-signature"><small>${icon('tracks')} ${tracks(l)} ${lanes.length > 1 ? 'tracks' : 'track'} · ${k} ${k > 1 ? 'blocks' : 'block'} each</small><small>${l.fleet.length} / ${limit(l)} trains</small></div>
  </section>`;
}
export function signalControl(g, l) {
  const next = upgrade(g, l);
  if (!next) return '';
  return btn(
    'signal',
    `${icon('tracks')} <span><b>${kinds[next.level]}</b><small>Room for ${next.slots} trains</small></span><strong>${g.creative ? 'Free' : money(next.cash) + ' · ' + rail(next.rail)}</strong>${icon('plus')}`,
    'jp-signal-buy jp-choice',
    !next.ok,
  );
}
export function dispatchControls(g, l, t, index) {
  const slots = Array.from({ length: 6 }, (_, p) => {
    const start = g.s.clock + ((p + 6 - (g.s.clock % 6)) % 6);
    return { p, start };
  }).sort((a, b) => a.start - b.start);
  return `${
    t.pattern === 2
      ? `<div class="jp-phase jp-actions">${slots
          .map(({ p, start }) =>
            btn('phase:' + index + ':' + p, clockText(start), p === t.phase ? 'jp-picked' : ''),
          )
          .join('')}</div>`
      : ''
  }
    ${
      g.routes[l.id].goods
        ? `<div class="jp-caption">Who goes first?</div>
      <div class="jp-actions jp-priority">${directions.map((v, i) => btn('priority:' + i, v, l.priority === i ? 'jp-picked' : '')).join('')}</div>`
        : ''
    }
    ${l.fleet.length > 1 ? signalControl(g, l) : ''}`;
}

const choices = [
  ['current', 'Current'],
  ['auto', 'Auto'],
  ['space', 'Stagger'],
  ['express', 'Express'],
];
const duration = (mins) =>
  mins < 60 ? mins + ' min' : Math.floor(mins / 60) + 'h' + (mins % 60 ? ' ' + (mins % 60) + 'm' : '');
const signed = (x) => (x > 0 ? '+' : '') + money(x);
export function board(g, l, panel) {
  const r = g.routes[l.id],
    { plan, group, results } = panel;
  const base = results.current,
    p = results[plan];
  const rows = p.bins[group].flat().sort((a, b) => a.at - b.at);
  const tallest = Math.max(1, ...p.bins.flat().map((v) => v.length));
  const start = p.clock + group * 20;
  function col(pair, i) {
    const bars = pair.map(
      (list, k) => `<span class="jp-frequency" data-direction="${k}">
        <i style="height:${(100 * list.length) / tallest}%"></i><b>${list.length || '–'}</b>
      </span>`,
    );
    const time = clockText(p.clock + i * 20);
    return btn(
      'window:' + i,
      bars[0] + '<b>' + time + '</b>' + bars[1],
      i === group ? 'jp-current' : '',
      false,
      time + ' · ' + pair[0].length + ' from ' + r.a + ' · ' + pair[1].length + ' from ' + r.b,
    );
  }
  return `<div class="jp-between"><span class="jp-pill">Next 24 hours</span><small>Day ${g.day} · ${clockText(p.clock)}</small></div>
    <h2>${r.a} – ${r.b}</h2>
    <div class="jp-actions jp-choices">${choices
      .filter(([key]) => (l.fleet.length ? l.fleet.length > 1 || key !== 'space' : key === 'current'))
      .map(([key, text]) => btn('preview:' + key, text, plan === key ? 'jp-picked' : ''))
      .join('')}</div>
    <div class="jp-stats jp-outlook">
      ${metric(n(p.rows.length), 'Departures')}${metric(duration(p.delay), 'Total held')}${metric(money(p.net), 'Profit')}
    </div>
    <div class="jp-between jp-results">
      <b>${icon('people')} ${n(p.riders)} riders</b><b>${icon('goods')} ${n(p.tonnes)} t</b>
      ${plan === 'current' ? '<small>As scheduled</small>' : '<strong class="' + (p.net >= base.net ? 'jp-up' : 'jp-down') + '">' + signed(p.net - base.net) + ' vs now</strong>'}
    </div>
    ${plan === 'current' ? '' : btn('spacing:' + plan, icon('clock') + ' ' + { auto: 'Run as soon as ready', space: 'Stagger on 72-min slots', express: 'Run express' }[plan] + ' · ' + l.fleet.length + ' train' + (l.fleet.length > 1 ? 's' : ''), 'jp-primary jp-apply')}
    <div class="jp-slots">
      <div class="jp-between"><b>${r.a} → ${r.b}</b><small>Longest gap ${duration(p.gap[0])}</small></div>
      <div class="jp-columns">${p.bins.map(col).join('')}</div>
      <div class="jp-between"><b>${r.b} → ${r.a}</b><small>Longest gap ${duration(p.gap[1])}</small></div>
    </div>
    <div class="jp-between jp-caption"><b>${clockText(start)} – ${clockText(start + 20)}</b><small>${rows.length} departures</small></div>
    ${
      rows
        .map((v) => {
          const m = g.models[v.model];
          const name = v.id === l.id ? '#' + (v.slot + 1) : 'Via ' + g.routes[v.id].a;
          return btn(
            'edit:' + v.id + ':' + v.slot,
            `<strong class="jp-time-chip ${v.reverse ? 'inbound' : ''}">${clockText(v.at)}</strong>
        <span><b>${v.reverse ? r.b : r.a} → ${v.reverse ? r.a : r.b}</b><small>${name} · ${m.code}</small></span>
        <span class="jp-right"><b>${v.load} / ${v.capacity}${v.freight ? ' t' : ''}</b>${bar(v.load, v.capacity, v.load === v.capacity ? '#ff8a68' : '#22b697')}</span>
        ${icon('right')}`,
            'jp-choice jp-departure',
          );
        })
        .join('') || '<div class="jp-empty jp-box">No trains in this window</div>'
    }`;
}
