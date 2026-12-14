import { icon } from './hud.js';
import { btn, money, n, pair, bar, metric, rail, title } from './playbook.js';
import { file } from './files.js';
import { clockText } from './strategy.js';
import {
  quoteMill,
  setProduct,
  buildMill,
  freightCalls,
  idle,
  station,
  pricePerTonne,
  intake,
  batch,
  cycle,
  energy,
  inputLimit,
  outputLimit,
  inTransit,
} from './steel.js';
import { outlook, yardTrip } from './steel-plan.js';
import { travel } from './scenic.js';

const print = () => `<img src="${file('Art/Spots/works.jpg')}" alt="">`;
const sign = (cash) => (cash > 0 ? '+' : '') + money(cash);
const price = (q) => (q.cash ? money(q.cash) + ' · ' + rail(q.rail) : 'Free');
const tonnes = (amount) => n(amount) + ' t';
const quoteLine = (g, r, model) => g.quote(r, model, g.byId.get(r.id)?.fleet.length ?? 0, true);
const locomotive = (g) => g.models.findIndex((m) => m.code === 'EF210');
const plant = (g, name) => g.s.works?.[name];

function status(g, w) {
  switch (idle(g, w)) {
    case 'cash':
      return 'Needs ' + money(energy) + ' for power';
    case 'storage':
      return 'Waiting for deliveries';
    case 'supply':
      return 'Needs ' + tonnes(intake - w.raw) + ' of freight';
    default:
      return w.plan === 'parts' ? 'Making parts' : 'Making rail';
  }
}
export function industryLink(g, name) {
  const w = plant(g, name),
    list = Object.values(g.s.works ?? {});
  const total = list.reduce((count, item) => count + Number(!idle(g, item)), 0);
  const sub = w
    ? status(g, w)
    : !name && list.length
      ? total + ' of ' + list.length + ' working'
      : 'Make rail or sell parts';
  return btn(
    name ? 'works:' + name : 'works',
    print() +
      `<span><b>${name && w ? name + ' ' : ''}Steelworks</b><small>${sub}</small></span>` +
      icon('right'),
    'jp-steel-link',
  );
}

function proposals(g, name) {
  const model = locomotive(g);
  // Always quote a new service, never trade in the player's first train.
  const choices = g.routes
    .filter(
      (r) => g.connected(r) && (!name || r.a === name || r.b === name) && !g.compatible(r, g.models[model]),
    )
    .map((r) => ({ r, q: quoteLine(g, r, model) }))
    .filter((v) => !v.q.reason)
    .sort((a, b) => Number(b.q.ok) - Number(a.q.ok) || a.q.cash - b.q.cash);
  return (
    choices
      .slice(0, 3)
      .map(({ r, q }) =>
        btn(
          'freightLine:' + r.id,
          `<i class="jp-picto is-freight">${icon('goods')}</i><span><b>${title(r)}</b>
     <small>${g.byId.has(r.id) ? 'Add EF210' : 'EF210'} · ${tonnes(g.demand(r)[1] + g.demand(r, 1, true)[1])}/day</small></span>
     <span class="jp-right"><b class="${q.ok ? '' : 'is-locked'}">${g.creative ? 'Free' : money(q.cash)}</b>
     <small>${rail(q.rail)} rail</small></span>${icon('right')}`,
          'jp-choice',
        ),
      )
      .join('') ||
    btn('expand' + (name ? ':' + name : ''), icon('plus') + ' Connect another station', 'jp-flat')
  );
}
export function freightOffer(g, id) {
  const r = g.routes[id],
    model = locomotive(g),
    slot = g.byId.get(id)?.fleet.length ?? 0;
  if (!r || quoteLine(g, r, model).reason) return null;
  return { slot, model };
}
function recipe(g, level = 1) {
  return `<div class="jp-mill-flow">
    <span>${icon('goods')}<b>${intake} t</b><small>Freight</small></span>${icon('right')}
    <span class="jp-mill-heat">${icon('flame')}<b>${12 / level} hours</b><small>${g.creative ? 'Free' : money(energy)} power</small></span>${icon('right')}
    <span>${icon('tracks')}<b>1 rail</b><small>or ${batch} t parts</small></span>
  </div>`;
}
function buyer(g, site, market) {
  if (!site.outbound.size) return '<p>Run a freight train out of this station to sell parts.</p>';
  const id = site.outbound.has(market) ? market : null;
  return `<label class="jp-buyer"><span>${icon('goods')} Buyer</span>
    <select aria-label="Parts buyer" data-works="market">
    ${id === null ? '<option disabled selected>Choose a buyer</option>' : ''}
    ${[...site.outbound.values()].map((r) => `<option value="${r.id}" ${r.id === id ? 'selected' : ''}>${station(r, site.name)} · +${money(pricePerTonne(r))}/t${g.routes.filter((v) => site.outbound.has(v.id) && station(v, site.name) === station(r, site.name)).length > 1 ? ' · ' + r.name : ''}</option>`).join('')}</select>
  </label>`;
}
function products(current, available, trial = null) {
  const card = (plan, key, heading, label, forecast) => {
    const active = current === plan;
    return `<button class="jp-output ${active ? 'jp-picked' : ''}" data-works="${plan}" aria-pressed="${active}" ${plan === 'parts' && !available ? 'disabled' : ''}>
    <span>${icon(key)}${active ? icon('check') : ''}</span><b>${heading}</b><small>${label}</small>
    ${
      forecast
        ? `<strong>${plan === 'parts' ? tonnes(forecast.sold) + ' sold' : forecast.rails + ' rail'}</strong>
    <small>${sign(forecast.margin)} net</small>`
        : ''
    }</button>`;
  };
  return `<div class="jp-products">${card('rail', 'tracks', 'Make rail', 'Build new lines', trial?.rail)}
    ${card('parts', 'goods', 'Sell parts', available ? 'Earn on arrival' : 'No buyer', trial?.parts)}</div>`;
}
function gauge(g, w) {
  const lit = !idle(g, w);
  return `<div class="jp-mill-meter ${lit ? 'is-firing' : ''}">
    <div class="jp-between"><b>${icon('flame')}${status(g, w)}</b>
    <span>${Math.floor((w.heat * 100) / cycle)}%</span></div>
    ${bar(w.heat, cycle, lit ? '#ffb868' : '#81a4b3')}
    <div class="jp-mill-stock">
    <div><small>Raw freight</small><b>${tonnes(w.raw)}</b>${bar(w.raw, inputLimit(w), '#a5dce8')}</div>
    <div><small>Parts ready</small><b>${tonnes(w.stock)}</b>${bar(w.stock, outputLimit(w), '#a5dce8')}</div>
    <div><small>On trains</small><b>${tonnes(inTransit(w))}</b>${bar(inTransit(w), outputLimit(w), '#a5dce8')}</div>
    </div></div>`;
}
function liveLines(g, site) {
  const relevant = new Set([...site.inbound.keys(), ...site.outbound.keys()]);
  return [...relevant]
    .map((id) => {
      const r = g.routes[id];
      const way = site.inbound.has(id) ? (site.outbound.has(id) ? '↔' : '←') : '→';
      let carried = 0;
      for (const l of g.lines)
        for (const t of l.fleet) {
          if (t.edge === id && !t.waiting && station(r, site.name) === (t.reverse ? r.a : r.b))
            carried += t.parts ?? 0;
        }
      return btn(
        'line:' + id,
        `<span><b>${site.name} ${way} ${station(r, site.name)}</b><small>${r.name}${carried ? ' · ' + tonnes(carried) + ' parts aboard' : ''}</small></span>${icon('right')}`,
        'jp-item',
      );
    })
    .join('');
}
function shortfall(g, q) {
  if (!q || q.ok) return '';
  const left = [];
  if (q.cash > g.s.cash) left.push(money(q.cash - g.s.cash));
  if (q.rail > g.s.rail) left.push(q.rail - g.s.rail + ' rail');
  return 'Need ' + left.join(' and ') + ' more';
}
function offer(q) {
  return btn(
    'compareMill',
    `<span>${icon('works')}${q.level === 2 ? 'Add furnace' : 'Build steelworks'}</span><span>${price(q)}${icon('right')}</span>`,
    'jp-primary jp-confirm',
  );
}

export function industry(root, g, { select, changed, depart }) {
  const modal = document.createElement('dialog');
  modal.id = 'jp-works';
  modal.setAttribute('aria-label', 'Steelworks preview');
  root.append(modal);
  let name, site, market, product, test, plan, building, baseline;
  function locate(preferred) {
    const calls = freightCalls(g);
    const built = Object.keys(g.s.works ?? {});
    name = calls.has(preferred)
      ? preferred
      : (built[0] ?? [...calls.values()].find((s) => s.inbound.size)?.name);
    site = calls.get(name);
    return name;
  }
  function panel() {
    const calls = freightCalls(g);
    if (!calls.has(name)) locate();
    else site = calls.get(name);
    const head = `<div class="jp-between">${btn('bank', icon('left') + 'Company', 'jp-link')}<span class="jp-pill">${Object.keys(g.s.works ?? {}).length} built</span></div>`;
    if (!site)
      return (
        head +
        `<h2>Steelworks</h2><div class="jp-mill-shot">${print()}</div>
      ${recipe(g)}
      <div class="jp-caption">Start a freight line</div>
      ${proposals(g)}`
      );
    const w = plant(g, name),
      q = quoteMill(g, name);
    const list = [...calls.keys()].sort(
      (a, b) => Number(!!plant(g, b)) - Number(!!plant(g, a)) || a.localeCompare(b),
    );
    const heading = `<div class="jp-between jp-mill-name"><h2>Steelworks</h2>
    <select data-works="station" aria-label="Steelworks station">${list.map((v) => `<option value="${v}" ${v === name ? 'selected' : ''}>${v}${plant(g, v) ? ' ✓' : ''}</option>`).join('')}</select></div>`;
    const section = `<div class="jp-caption">Freight lines</div>${liveLines(g, site)}`;
    if (!w)
      return (
        head +
        heading +
        `<div class="jp-mill-shot">${print()}<b>${icon('works')} ${name}</b></div>${recipe(g)}
      ${q ? `<div class="jp-box">${pair('Build at ' + name, price(q))}${g.creative ? '' : pair(q.ok ? 'Cash left' : 'Budget', q.ok ? money(g.s.cash - q.cash) : shortfall(g, q))}</div>` : ''}
      ${site.inbound.size ? section : '<p>Bring freight to ' + name + ' to open this site.</p>' + proposals(g, name)}`
      );
    const blocked = w.market !== null && !site.outbound.has(w.market);
    const needs = !site.inbound.size || !site.outbound.size;
    const goal = g.steelOrder;
    return (
      head +
      heading +
      `
      <div class="jp-mill-shot built">${print()}<b>${w.level === 2 ? 'Two furnaces' : 'One furnace'}</b>
      ${site.outbound.size ? btn('yard', icon('drone') + ' Visit yard') : ''}</div>
      ${gauge(g, w)}
      <div class="jp-caption jp-between">Next batch ${btn('compareProduct', icon('chart') + ' Compare', 'jp-link')}</div>
      ${products(w.plan, site.outbound.size)}
      ${buyer(g, site, w.market)}
      ${blocked && (w.stock || w.plan === 'parts') ? '<p>The last buyer lost its train. Choose a new buyer to ship stock.</p>' : ''}
      ${needs ? proposals(g, name) : ''}
      ${!g.s.rate ? btn('speed:1', icon('play') + ' Run railway', 'jp-flat') : ''}
      <div class="jp-caption">Since opening</div>
      <div class="jp-stats">${metric(n(w.rails), 'Rail made')}${metric(tonnes(w.sold), 'Parts sold')}${metric(sign(w.earned - w.spent), 'After power')}</div>
      ${q ? offer(q) : ''}
      ${
        goal.done
          ? ''
          : `<div class="jp-box">${pair(goal.title, tonnes(goal.value) + ' / ' + tonnes(goal.max))}
      ${bar(goal.value, goal.max)}${pair('Reward', money(goal.cash) + ' · ' + goal.rail + ' rail')}</div>`
      }
      ${recipe(g, w.level)}
      ${section}`
    );
  }
  function preview() {
    const w = plant(g, name),
      q = building ? quoteMill(g, name) : null;
    const more = building && !!w;
    const values = test[product];
    const old = baseline?.[product];
    const right = q ? price(q) : '';
    const disabled = !values || (q && !q.ok);
    const action = !building ? 'Set production' : more ? 'Add furnace' : 'Build here';
    modal.innerHTML = `<div class="jp-between"><h2>${name} · ${more ? 'Two furnaces' : 'Steelworks'}</h2>
      <button data-works="close" class="jp-glyph" aria-label="Close">${icon('close')}</button></div>
      ${recipe(g, q?.level ?? w?.level)}
      <div class="jp-between jp-caption">Next two days <span>${icon('pause')} Preview</span></div>
      ${products(product, !!test.parts, test)}
      ${buyer(g, site, market)}
      <div class="jp-box">
       ${old ? pair('With one furnace', product === 'rail' ? old.rails + ' rail' : tonnes(old.sold) + ' sold') : ''}
       ${pair('Parts bonus less power', sign(values.margin))}
       ${pair('Parts waiting · on trains', tonnes(values.stock) + ' · ' + tonnes(values.traveling))}
       ${q && !g.creative ? pair('After construction', q.ok ? money(g.s.cash - q.cash) + ' · ' + (g.s.rail - q.rail) + ' rail' : shortfall(g, q)) : ''}
      </div>
      <button class="jp-primary jp-confirm" data-works="commit" ${disabled ? 'disabled' : ''}>
        <span>${icon(disabled ? 'lock' : 'check')}${action}</span><span>${right}</span></button>`;
  }
  function compare(construct) {
    const w = plant(g, name),
      q = quoteMill(g, name);
    if (!site || (construct && !q) || (!construct && !w)) return;
    building = construct;
    market = site.outbound.has(w?.market)
      ? w.market
      : (q?.market ?? site.outbound.keys().next().value ?? null);
    test = outlook(g, name, market, building && !!w);
    baseline = building && w ? outlook(g, name, market) : null;
    if (!test?.rail) return changed('Check the freight service');
    product = w?.plan === 'parts' && test.parts ? 'parts' : 'rail';
    preview();
    modal.showModal();
  }
  function tour() {
    plan = yardTrip(g, name);
    if (!plan) return changed('No freight departure here in the next two days');
    const delta = [plan.cash ? sign(plan.cash) : '', plan.rail ? '+' + plan.rail + ' rail' : '']
      .filter(Boolean)
      .join(' · ');
    const wait = [
      plan.minutes >= 60 ? Math.floor(plan.minutes / 60) + ' h' : '',
      plan.minutes % 60 ? (plan.minutes % 60) + ' min' : '',
    ]
      .filter(Boolean)
      .join(' ');
    modal.innerHTML = `<div class="jp-between"><h2>${name} steelworks</h2>
      <button data-works="close" class="jp-glyph" aria-label="Close">${icon('close')}</button></div>
      <div class="jp-mill-shot">${print()}<b>${icon('flame')} ${plan.lit ? 'In production' : 'Idle'}</b></div>
      <div class="jp-box">${pair(g.models[plan.model].code + ' → ' + plan.destination, 'Day ' + plan.day + ' · ' + clockText(plan.clock))}
      ${plan.minutes ? pair('While time passes', delta || 'Cash unchanged') : ''}</div>
      <button class="jp-primary jp-build" data-works="travel">${icon('drone')} ${wait ? 'Advance ' + wait + ' & visit' : 'Visit now'}</button>`;
    modal.showModal();
  }
  root.addEventListener('change', (e) => {
    const cmd = e.target.dataset.works;
    if (cmd === 'station') return select(e.target.value);
    if (cmd !== 'market') return;
    const id = Number(e.target.value);
    if (!site.outbound.has(id)) return;
    if (modal.open) {
      const result = outlook(g, name, id, building && !!plant(g, name));
      if (!result?.rail) return;
      market = id;
      test = result;
      baseline = building && plant(g, name) ? outlook(g, name, market) : null;
      preview();
      modal.querySelector('select').focus({ preventScroll: true });
    } else if (setProduct(g, name, plant(g, name).plan, id))
      changed('Buyer · ' + station(g.routes[id], name));
  });
  root.addEventListener('click', (e) => {
    const key = e.target.closest('button[data-works]')?.dataset.works;
    if (!key) return;
    if (key === 'close') return modal.close();
    if (key === 'travel') {
      const train = travel(g, plan);
      modal.close();
      if (train) depart(train, plan);
      else changed('Reopen the yard to refresh departures');
      return;
    }
    if (key === 'commit') {
      const w = plant(g, name);
      if (building && !buildMill(g, name, product, market)) return;
      if (w && !setProduct(g, name, product, market)) return;
      modal.close();
      changed(
        building
          ? name + (w ? ' · Second furnace ready' : ' steelworks opened')
          : product === 'rail'
            ? 'Making rail'
            : 'Making parts',
      );
      return;
    }
    if (!['rail', 'parts'].includes(key)) return;
    if (modal.open) {
      product = key;
      preview();
      modal.querySelector('[aria-pressed="true"]').focus({ preventScroll: true });
    } else {
      const w = plant(g, name);
      const outlet =
        key === 'rail' ? null : site.outbound.has(w.market) ? w.market : site.outbound.keys().next().value;
      if (setProduct(g, name, key, outlet))
        changed(key === 'rail' ? 'Next batch · 1 rail' : 'Next batch · ' + tonnes(batch) + ' parts');
    }
  });
  modal.addEventListener('close', () => {
    test = plan = null;
  });
  return {
    locate,
    panel,
    compare,
    tour,
    get active() {
      return modal.open;
    },
    get name() {
      return name;
    },
    get routes() {
      return site ? [...new Set([...site.inbound.keys(), ...site.outbound.keys()])] : [];
    },
    footer() {
      const q = site && !plant(g, name) && quoteMill(g, name);
      return q ? offer(q) : '';
    },
  };
}
