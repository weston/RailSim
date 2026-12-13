import { Network, DAY, rates, fares, supplyCost, supplyTonnes } from './network.js';
import { profile } from './survey.js';
import {
  overhead,
  measures,
  industrialLevel,
  projects,
  contracts,
  clockText,
  patterns as timings,
  modes,
} from './strategy.js';
import { waiting } from './traffic.js';
import { itinerary } from './patterns.js';
import { createAtlas } from './atlas.js';
import { file } from './files.js';
import { icon } from './hud.js';

const kansai = [28, 29, 30];
const key = 'DreamRail.Japan.v1';
const n = (x) => Math.round(x).toLocaleString('en-US');
const money = (x) =>
  (x < 0 ? '−' : '') +
  '¥' +
  (Math.abs(x) >= 1000
    ? (Math.abs(x) / 1000).toLocaleString('en-US', { maximumFractionDigits: 1 }) + 'm'
    : n(Math.abs(x)) + 'k');
const btn = (id, label, cls = '', disabled = false) =>
  `<button data-j="${id}" ${id === 'speed:0' ? 'aria-label="Pause"' : id === 'close' ? 'aria-label="Close"' : ''} class="${cls}" ${disabled ? 'disabled' : ''}>${label}</button>`;
const pair = (label, value) => `<div class="jp-pair"><span>${label}</span><b>${value}</b></div>`;
const bar = (x, max = 1) =>
  `<div class="jp-bar"><i style="width:${Math.min(100, (100 * x) / max)}%"></i></div>`;
const img = (m) => `<img src="${file('Art/Fleet/' + m.code + '.jpg')}" alt="${m.title}">`;
const title = (r) => r.a + ' – ' + r.b;
const capacity = (m) => n(m.capacity) + (m.freight ? ' t' : ' riders');
const pathText = (legs) => [legs[0].from, ...legs.map((v) => v.to)].join(' → ');
const rail = (x) => `<span class="jp-rails">${icon('tracks')}${x}</span>`;
const $ = (id) => document.getElementById(id);

// Patch text and changing attributes without replacing focused controls,
// resetting the scrolling order sheet or reloading the train portraits.
const template = document.createElement('template');
function update(node, html) {
  if (node.lastHTML === html) return;
  template.innerHTML = html;
  node.lastHTML = html;
  function sync(a, b) {
    const old = [...a.childNodes];
    b.childNodes.forEach((child, i) => {
      const prev = old[i];
      if (!prev) a.append(child.cloneNode(true));
      else if (prev.nodeName !== child.nodeName) prev.replaceWith(child.cloneNode(true));
      else if (child.nodeType === 3) {
        if (prev.data !== child.data) prev.data = child.data;
      } else if (child.nodeType === 1) {
        for (const { name } of [...prev.attributes])
          if (!child.hasAttribute(name)) prev.removeAttribute(name);
        for (const { name, value } of child.attributes)
          if (prev.getAttribute(name) !== value) prev.setAttribute(name, value);
        sync(prev, child);
      }
    });
    for (const excess of old.slice(b.childNodes.length)) excess.remove();
  }
  sync(node, template.content);
}
export function createJapan(catalog, enter, notice) {
  const models = catalog.models,
    game = new Network(models);
  let previous,
    writable = true;
  try {
    previous = localStorage.getItem(key);
    if (previous !== null && !game.restore(previous)) {
      writable = false;
      notice('Could not read this Japan save. Autosave is off to protect it.');
    }
  } catch {
    writable = false;
    notice('Japan will run without saving. Browser storage is unavailable.');
  }
  function save() {
    if (!writable) return;
    try {
      if (localStorage.getItem(key) !== previous) {
        writable = false;
        notice('Japan was saved in another tab. Reload to continue that company.');
        return;
      }
      previous = game.save();
      localStorage.setItem(key, previous);
    } catch {
      writable = false;
      notice('Could not save the Japan campaign. Check browser storage.');
    }
  }
  const routes = game.routes;
  const root = $('japan');
  root.innerHTML = `<div id="jp-head">
    ${document.querySelector('.brand').outerHTML}
    <div class="jp-switch">${btn('map', icon('map') + ' Japan', 'on')}${btn('midori', 'Midori')}${btn('test', 'Test track')}</div>
    <div id="jp-bank"></div>
    <div id="jp-clock"></div>
    </div>
    <div id="jp-atlas">
      <canvas id="jp-canvas" aria-label="Japan rail map. Choose a city or railway, or select a line in Network."></canvas>
      <div id="jp-mission"></div>
      <div id="jp-legend"></div>
      <div id="jp-hover" hidden></div>
      <div id="jp-tools">
        ${btn('in', icon('plus'))}${btn('out', icon('minus'))}${btn('fit', icon('focus'))}
      </div>
      <div id="jp-alert" role="status" hidden></div>
    </div>
    <section id="jp-panel">
      <div id="jp-tabs"></div>
      <div id="jp-scroll"></div>
    </section>
    <dialog id="jp-chooser"></dialog>`;
  ['Zoom in', 'Zoom out', 'Show Japan'].forEach((s, i) =>
    $('jp-tools').children[i].setAttribute('aria-label', s),
  );
  let tab = 'Network',
    route = null,
    city = null,
    plan = null,
    filter = -1,
    traffic = false,
    expanded = false;
  let loopGuide = false;
  let fraction = 0,
    refresh = 0,
    saveTime = 0,
    toastTime,
    winSeen = game.s.won;
  const atlas = createAtlas($('jp-canvas'), game, pick);
  const dialog = $('jp-chooser');
  function toast(text) {
    clearTimeout(toastTime);
    const el = $('jp-alert');
    el.textContent = text;
    el.hidden = false;
    toastTime = setTimeout(() => {
      el.hidden = true;
    }, 4200);
  }
  let draft = null,
    journey = null;
  function sketch() {
    if (!draft) {
      atlas.sketch(null);
      return;
    }
    const { a, b, way } = draft;
    const points = [game.cities[a], ...way];
    if (b) points.push(Array.isArray(b) ? b : game.cities[b]);
    route = b ? game.propose(draft) : null;
    atlas.sketch(points, route?.path);
    if (route) {
      atlas.focus(route);
      if (!plan || game.compatible(route, models[plan.model])) start(0);
    } else plan = null;
  }
  function drawPoint(p, land) {
    if (typeof p === 'string') {
      if (p === draft.a) return;
      draft.b = p;
    } else if (draft.station) {
      if (!land) {
        toast('Pick land inside Japan for the station');
        return;
      }
      draft.b = p;
      draft.station = false;
    } else {
      if (draft.way.length === 12) {
        toast('Up to 12 bends per line');
        return;
      }
      draft.way.push(p);
    }
    sketch();
    render();
  }
  function stationButtons(names, action, current) {
    return (
      '<div class="jp-stops">' +
      names.map((name) => btn(action + ':' + name, name, current === name ? 'jp-picked' : '')).join('') +
      '</div>'
    );
  }
  function builder() {
    if (game.s.custom.length >= 32)
      return `${btn('map', icon('left') + ' Network', 'jp-link')}<h2>32 custom railways</h2><p>All custom paths are in use. You can still add trains, upgrade stations and open existing corridors.</p>`;
    const from = [...game.hubs.keys()];
    const to = Object.keys(game.cities).filter((v) => v !== draft.a);
    return `${btn('map', icon('left') + ' Network', 'jp-link')}<h2>Build a railway</h2>
      <div class="jp-caption">Start at your station</div>
      ${stationButtons(from, 'origin', draft.a)}
      <div class="jp-caption">Draw your route</div>
      <p>Tap the map to add bends. Tap a city to finish, or place a new station on land. Drag to move the map.</p>
      <div class="jp-actions">${btn('station', draft.station ? 'Tap land now' : 'New station', draft.station ? 'jp-picked' : '')}${btn('undo', icon('left') + ' Undo', '', !draft.way.length && !draft.b)}${btn('reset', 'Clear')}</div>
      <div class="jp-caption">Destination · ${draft.way.length} bends</div>
      ${draft.b ? btn('dest', (route?.b || 'Choose again') + ' · Change', 'jp-flat') : stationButtons(to, 'dest', null)}
      <div class="jp-actions jp-gap">${btn('gauge:0', 'Regional', draft.fast ? '' : 'jp-picked')}${btn('gauge:1', 'High speed', draft.fast ? 'jp-picked' : '')}</div>
      ${
        route
          ? `<div class="jp-box">${pair(title(route), route.km + ' km')}${pair('Bridge sections', route.bridges + ' km')}${pair('Tunnel sections', route.tunnels + ' km')}${pair('Track & stations', money(route.price) + ' · ' + route.rail + ' rail')}</div>
        <small>Terrain estimates · Mapzen, NOAA &amp; USGS</small>
        ${demand(route)}${demand(route, route.b)}${booking()}`
          : draft.b
            ? '<p>The same track may already exist, or the bends are too tight or long. Try another destination or track type.</p>'
            : ''
      }`;
  }
  function focusJourney() {
    const path = (journey.freight ? game.shipments : game.trips).get(journey.from)?.get(journey.to);
    atlas.focus(path ? { path: path.legs.flatMap((leg) => routes[leg.id].path) } : null);
  }
  function connections() {
    const { from, to, freight } = journey;
    const options = (freight ? game.shipments : game.trips).get(from);
    const path = options?.get(to);
    let queue = game.s.towns[from][freight ? 'depot' : 'wait'][to] || 0;
    for (const line of game.lines) {
      const r = routes[line.id],
        reverse = r.b === from;
      if (reverse ? r.a === to : r.a === from && r.b === to)
        queue += Math.floor(line.queue[+reverse][freight ? 1 : 0]);
    }
    return `${btn('map', icon('left') + ' Network', 'jp-link')}<h2>Find a journey</h2>
      <div class="jp-actions">${btn('traffic:0', 'Passengers', freight ? '' : 'jp-picked')}${btn('traffic:1', 'Freight', freight ? 'jp-picked' : '')}</div>
      <p>${freight ? 'Link freight services to move goods between towns. Each 1,200 t delivered grows local industry, up to three expansions.' : 'Choose stops on the map or below. Riders weigh travel time, fares, connections and crowding.'}</p>
      <div class="jp-caption">From · ${from}</div>
      ${stationButtons([...game.hubs.keys()], 'from', from)}
      <div class="jp-caption">To · ${to || 'Choose a stop'}</div>
      ${stationButtons(
        [...game.hubs.keys()].filter((name) => name !== from),
        'to',
        to,
      )}
      ${
        path
          ? `<div class="jp-box">${pair('Stops en route', path.legs.length - 1)}
        ${path.legs.map((leg) => btn('line:' + leg.id, `<span>${leg.from} → ${leg.to}<small>${routes[leg.id].name} · ${Math.round(leg.duration * 12)} min</small></span>${icon('right')}`, 'jp-item')).join('')}
        ${pair(freight ? 'Tonnes ready' : 'Waiting for this journey', n(queue))}</div>`
          : to
            ? `<p>No ${freight ? 'freight' : 'passenger'} service in that direction. Add a train or change a loop.</p>`
            : ''
      }
      <div class="jp-caption">Busy connections</div>
      ${[...game.hubs.keys()]
        .sort((a, b) => waiting(game.s.towns[b], freight) - waiting(game.s.towns[a], freight))
        .slice(0, 6)
        .map((name) =>
          btn(
            'city:' + name,
            `<span>${name}<small>${n(waiting(game.s.towns[name], freight))}${freight ? ' t' : ''} waiting for connections</small></span>${icon('right')}`,
            'jp-item',
          ),
        )
        .join('')}`;
  }
  function business() {
    const s = game.s;
    const c = s.contract && contracts[s.contract.id];
    return `<div class="jp-caption">Operations · ${clockText(s.clock)}</div>
      <div class="jp-actions">${modes.map((label, i) => btn('mode:' + i, label, s.mode === i ? 'jp-picked' : '')).join('')}</div>
      <p>${['A grant covers a negative balance at midnight.', 'Higher running costs and upkeep. Deficits become loans.', 'Build and invest freely. Switch back to resume spending.'][s.mode]}</p>
      <div class="jp-box">${pair('Transfers made', n(s.transfers))}${pair('Freight transferred', n(s.transshipments) + ' t')}${pair('Trains held · minutes', n(s.delays * 12))}${pair('Riders turned away', n(s.lost))}${pair('Debt', money(s.debt))}
      ${s.debt ? btn('repay', 'Repay ' + money(s.debt), 'jp-flat', s.cash < s.debt) : btn('loan', 'Borrow ¥120m · 2% per day', 'jp-flat', game.creative)}</div>
      <div class="jp-caption">Contracts · ${s.fulfilled} delivered</div>
      ${
        c
          ? `<div class="jp-box">${pair(c.name, Math.ceil((s.contract.due - s.clock) / DAY) + ' days left')}${bar(s[c.field] - s.contract.base, c.amount)}${pair(n(s[c.field] - s.contract.base) + ' / ' + n(c.amount), money(c.bonus) + ' + ' + c.rail + ' rail')}</div>`
          : contracts
              .map((v, i) =>
                btn(
                  'sign:' + i,
                  `<span>${v.name}<small>${n(v.amount)} ${v.field} in ${v.days} days</small><small>Earn ${money(v.bonus)} + ${v.rail} rail</small></span><strong>${money(v.fee)} fee</strong>`,
                  'jp-item',
                  !game.creative && s.cash < v.fee,
                ),
              )
              .join('')
      }
      <div class="jp-caption">Company upgrades</div>
      ${projects.map((p, i) => btn('project:' + i, `<span>${p.name}<small>${p.benefit}</small><strong>${game.has(p.id) ? 'Installed' : !game.creative && game.count < p.lines ? 'Requires ' + p.lines + ' lines' : money(p.price) + ' · ' + p.rail + ' rail'}</strong></span>`, 'jp-item', game.has(p.id) || (!game.creative && (s.cash < p.price || s.rail < p.rail || game.count < p.lines)))).join('')}`;
  }

  function pick(target, land = false) {
    if (draft) {
      drawPoint(target, land);
      return;
    }
    if (journey && typeof target === 'string') {
      if (game.hubs.has(target)) {
        journey.to = target;
        focusJourney();
        render();
      } else toast('Connect this station first');
      return;
    }
    journey = null;
    tab = 'Network';
    plan = null;
    if (typeof target === 'string') loopGuide = false;
    if (city && typeof target === 'string' && target !== city) {
      const match = routes.find((r) => (r.a === city && r.b === target) || (r.a === target && r.b === city));
      if (match) target = match;
    }
    city = typeof target === 'string' ? target : null;
    route = city ? null : target;
    if (route) {
      atlas.focus(route);
      if (!kansai.includes(route.id)) loopGuide = false;
    } else atlas.station(city);
    $('jp-scroll').scrollTop = 0;
    render();
  }
  function list(name = 'Network') {
    journey = draft = null;
    atlas.sketch(null);
    tab = name;
    route = city = plan = null;
    loopGuide = false;
    $('jp-scroll').scrollTop = 0;
  }
  function recommended(r, slot) {
    const old = game.byId.get(r.id)?.fleet;
    const cargo =
      r.goods && (r.market === 'Port' || old?.length) && !old?.some((t) => models[t.model].freight);
    const code = r.fast
      ? 'N700S'
      : cargo
        ? 'EF210'
        : r.market === 'Scenic'
          ? 'C57'
          : r.market === 'Airport'
            ? 'E259'
            : 'E233';
    const index = models.findIndex((m) => m.code === code);
    if (old?.[slot]?.model !== index) return index;
    return models.findIndex((m, i) => i !== index && !game.compatible(r, m));
  }
  function start(slot) {
    plan = { slot, model: recommended(route, slot) };
  }
  function demand(r, from = r.a) {
    const l = game.byId.get(r.id),
      dir = +(from === r.b);
    const [people, goods] = game.demand(r, l?.fare, !!dir);
    const q = l?.queue[dir];
    return `<div class="jp-traffic">
      <div><b>${from} → ${dir ? r.a : r.b}</b>
      <span>${icon('people')}${n(people)}${goods ? icon('goods') + n(goods) + ' t' : ''}</span></div>
      ${bar(people + goods * 3, 10500)}
      ${q ? `<small>${n(Math.floor(q[0]))} waiting${goods ? ' · ' + n(Math.floor(q[1])) + ' t ready' : ''}</small>` : ''}
    </div>`;
  }
  function preview(r, from) {
    const l = game.byId.get(r.id);
    return btn(
      'line:' + r.id,
      `<span class="jp-between"><b>${title(r)}</b>${icon('right')}</span>
      <small>${r.name} · ${r.km} km</small>
      ${demand(r, from)}${demand(r, from === r.a ? r.b : r.a)}
      <span class="jp-between jp-price">${l ? 'In service' : !game.connected(r) ? 'Not connected' : money(r.price) + ' track ' + rail(r.rail)}<strong>${l ? 'Manage' : 'Plan line'}</strong></span>`,
      'jp-card',
    );
  }
  function hero(l) {
    const t = l.fleet[0],
      m = models[t.model],
      r = routes[l.id];
    return btn(
      'line:' + l.id,
      `${img(m)}<span class="jp-tag">● RUNNING</span>
      <span class="jp-hero-text"><small>${r.name}</small><b>${title(r)}</b>
      <span>${m.title} · ${l.fleet.length === 2 ? '2 services' : capacity(m)}</span></span>${icon('right')}`,
      'jp-hero',
    );
  }
  function guide() {
    const circuit = kansai.map((id) => routes[id]);
    const running = circuit.some((r) => game.byId.get(r.id)?.fleet.some((t) => t.loop));
    const complete = circuit.every((r) => game.byId.has(r.id));
    return `${btn('map', icon('left') + ' Network', 'jp-link')}<h2>Kansai loop</h2>
      <p>Osaka → Nara → Kyoto → Osaka</p>
      <p>Open all three lines. Each train starts as a shuttle. Then send one train around the triangle for 30% extra per ticket.</p>
      <div class="jp-box">${pair('Open lines', circuit.filter((r) => game.byId.has(r.id)).length + ' / 3')}
      ${bar(circuit.filter((r) => game.byId.has(r.id)).length, 3)}
      ${running ? 'Loop in service' : complete ? 'Select a train below, then pick a loop direction under Service pattern.' : 'The C57 fits every platform. Leave at least one short passenger train for the loop.'}</div>
      ${circuit.map((r) => preview(r, r.a)).join('')}`;
  }
  function overview() {
    if (loopGuide) return guide();
    if (city) {
      const links = routes.filter((r) => r.a === city || r.b === city);
      const town = game.s.towns[city];
      return `${btn('back', icon('left') + ' All lines', 'jp-link')}<h2>${city}</h2>
        <p>${game.hubs.get(city) || 0} lines · +${n(town.growth)} residents · ${n(town.flow)} recent arrivals</p>
        ${
          game.hubs.has(city)
            ? `<div class="jp-box">${pair('Platform tracks', town.platforms)}${pair('Transfers made', n(town.changes))}${pair('Waiting for connections', n(waiting(town)))}${pair('Delay minutes', n(town.delay * 12))}
          ${pair('Goods in transit', n(waiting(town, true)) + ' t')}${pair('Goods delivered', n(town.delivered) + ' t')}
          ${pair('Industry · level ' + industrialLevel(town), '+' + industrialLevel(town) * 12 + '% freight')}
          ${industrialLevel(town) < 3 ? '<small>' + n(1200 - (town.delivered % 1200)) + ' t to next expansion</small>' : ''}
        ${town.platforms < 4 ? btn('upgrade', 'Add platform · ' + money(town.platforms * 32000) + ' + 2 rail', 'jp-flat', !game.creative && (game.s.cash < town.platforms * 32000 || game.s.rail < 2)) : ''}</div>
        <div class="jp-actions">${btn('build:' + city, 'Build here', 'jp-primary')}${btn('find:' + city, 'Find a journey')}</div>`
            : ''
        }
        <div class="jp-caption">Choose a destination · demand per day</div>
        ${links.map((r) => preview(r, city)).join('')}`;
    }
    const available = routes.filter((r) => !game.byId.has(r.id) && game.connected(r));
    const owned = game.lines;
    return `<div class="jp-between"><h2>Your railway</h2><span class="jp-pill">${game.count} / ${routes.length} lines</span></div>
      ${hero(owned.at(-1))}
      <div class="jp-actions jp-gap">${btn('build', icon('plus') + ' Build railway', 'jp-primary')}${btn('find', 'Find journey')}</div>
      ${owned.length > 1 ? btn('fleet', 'Manage all ' + game.count + ' lines ' + icon('right'), 'jp-flat') : ''}
      <div class="jp-between jp-caption">${available.length ? 'Build your next line' : 'Every line is open'} ${btn('all', expanded ? 'Nearby' : 'All lines', 'jp-link')}</div>
      <p class="jp-intro">Pick two neighboring stations or a route below. Compare daily riders and freight, then choose a train.</p>
      ${btn('guide', icon('route') + ' Plan a loop around Osaka ' + icon('right'), 'jp-guide')}
      ${[...available, ...(expanded ? routes.filter((r) => !game.connected(r)) : [])].map((r) => preview(r, r.a)).join('')}`;
  }
  function specs(m) {
    return `<div class="jp-specs">
      <span><b>${m.speed} km/h</b>Top speed</span><span><b>${m.accel.toFixed(2)} m/s²</b>Acceleration</span><span><b>${m.length.toFixed(1)} m</b>${m.cars} cars</span>
    </div>`;
  }
  function booking() {
    const r = route,
      l = game.byId.get(r.id),
      { model, slot } = plan,
      m = models[model];
    const q = game.quote(r, model, slot),
      estimate = game.forecast(r, model, slot);
    const action = !l ? 'Build & run' : q.trade ? 'Trade in' : 'Add track & train';
    const short = [];
    if (!game.creative && q.cash > game.s.cash) short.push(money(q.cash - game.s.cash));
    if (!game.creative && q.rail > game.s.rail) short.push(q.rail - game.s.rail + ' rail');
    return `<div class="jp-caption">${q.trade ? 'Replace train' : l ? 'Second service' : 'Choose your train'}</div>
      ${btn('choose', img(m) + `<span><b>${m.title}</b><small>${capacity(m)} · ${money(m.price)}</small><strong>Change train</strong></span>` + icon('right'), 'jp-model')}
      ${specs(m)}
      <div class="jp-box">
        ${pair('Expected daily profit', money(estimate.profit))}
        ${pair(estimate.speed + ' km/h on this line', n(estimate.load) + (m.freight ? ' t' : ' riders') + '/day')}
        ${pair('Running cost per trip', money(estimate.cost))}
        ${q.track ? pair(l ? 'Extra track' : 'Track & stations', money(q.track)) : ''}
        ${q.extension ? pair('Longer platforms', money(q.extension)) : ''}
        ${q.trade ? pair('Trade-in credit', '−' + money(q.trade)) : ''}
        ${pair('Total', money(q.cash) + ' · ' + q.rail + ' rail')}
      </div>
      ${btn('order', action + ' · ' + (game.creative ? 'Free' : money(q.cash)), 'jp-primary', !q.ok)}
      ${q.reason ? '<p>' + q.reason + '</p>' : short.length ? '<p>Need ' + short.join(' and ') + ' more. Run trains or speed up time to earn it.</p>' : ''}
      ${q.rail > game.s.rail ? buy() : ''}
      <p>${q.trade ? 'The new train takes over at the next stop. ' : ''}Trains shuttle both ways automatically. Connect a triangle of stations to run a loop.</p>
      ${l ? btn('cancel', 'Cancel', 'jp-flat') : ''}`;
  }
  function patterns(l, t, i) {
    const options = game.options(l, t);
    const planned = game.options(l, t, true)[0];
    const example = planned ? itinerary(planned, false, routes) : null;
    const choice = (ids, j, rev) => {
      const legs = itinerary(ids, rev, routes);
      const active = t.loop && pathText(legs) === pathText(t.loop);
      return btn(
        'loop:' + i + ':' + j + ':' + Number(rev),
        pathText(legs),
        'jp-direction' + (active ? ' jp-picked' : ''),
        active,
      );
    };
    return `<div class="jp-caption">Service pattern</div>
      ${btn('shuttle:' + i, 'Back & forth · ' + title(routes[l.id]), 'jp-direction' + (!t.loop ? ' jp-picked' : ''), !t.loop)}
      ${options.map((ids, j) => choice(ids, j, false) + choice(ids, j, true)).join('')}
      <p>${
        options.length
          ? 'Loops earn 30% more per fare. A change restarts the trip and returns the current load to the queue.'
          : example
            ? 'Loop idea · ' +
              pathText(example) +
              '. Open all the lines with platforms long enough for this train.'
            : 'This branch takes shuttles. Try Osaka, Kyoto and Nara for a loop.'
      }</p>`;
  }
  function operating(l, t, i) {
    const m = models[t.model],
      r = routes[t.edge],
      dest = t.reverse ? r.a : r.b;
    return `<div class="jp-box jp-service">
      <div class="jp-model">${img(m)}<span><b>${m.title}</b><small>${t.loop ? 'Loop' : 'Shuttle'} · ${t.load} / ${capacity(m)}</small>
      <strong>${t.reverse ? r.b : r.a} → ${dest}</strong></span></div>
      ${bar(t.ticks, t.duration)}${specs(m)}
      ${Object.entries(t.through)
        .map(([to, units]) => pair('Bound for ' + to, n(units) + (m.freight ? ' t' : ' riders')))
        .join('')}
      ${pair('Net on arrival', money(t.pay - t.cost))}
      <div class="jp-actions">${btn('drive:' + i, 'Drive', 'jp-primary', t.waiting)}${btn('ride:' + i, m.freight ? 'Crew seat' : 'Ride', '', t.waiting)}${btn('board:' + i, 'Platform', '', t.waiting)}</div>
      <small>${t.waiting ? 'Waiting for departure · Run the clock to dispatch' : r.km + ' km · Board at origin or join the current trip'}</small>
      <div class="jp-caption">Departure schedule</div>
      <div class="jp-actions jp-timing">${timings.map((name, k) => btn('timing:' + i + ':' + k, name, t.pattern === k ? 'jp-picked' : '')).join('')}</div>
      <p>${['Next available path', '15% faster trips · 32% higher costs', 'Depart on 72-minute slots · 16% lower costs', 'Depart between 06:00–09:12 and 15:36–19:48'][t.pattern]}</p>
      ${pair('Servicing in', n(3000 - t.wear) + ' km')}
      ${t.next !== null ? '<p>' + models[t.next].title + ' takes over at the next stop.</p>' : patterns(l, t, i) + (t.loop ? '' : btn('plan:' + i, 'Replace train', 'jp-flat'))}
    </div>`;
  }
  function details() {
    const r = route,
      l = game.byId.get(r.id);
    if (!l && !plan) start(0);
    return `${btn('back', icon('left') + (loopGuide ? ' Kansai loop' : ' Network'), 'jp-link')}
      <h2>${title(r)}</h2><p>${r.name} · ${r.km} km · ${game.limit(r)} km/h</p>
      <div class="jp-between jp-caption">Daily demand <span>${r.market}</span></div>
      ${demand(r)}${demand(r, r.b)}

      ${
        !game.connected(r)
          ? '<p>Reach ' + r.a + ' or ' + r.b + ' first. Choose one to see its connections.</p>'
          : plan
            ? booking()
            : `
        ${
          l.fleet.some((t) => !models[t.model].freight)
            ? `<div class="jp-caption">Ticket prices</div>
        <div class="jp-actions">${fares.map((f, i) => btn('fare:' + i, f, i === l.fare ? 'jp-picked' : '')).join('')}</div>`
            : ''
        }
        ${l.fleet.map((t, i) => operating(l, t, i)).join('')}
        ${l.fleet.length === 1 ? btn('plan:1', icon('plus') + ' Add a second track & train', 'jp-primary') : ''}
        ${!l.extended && r.platform < 105 ? btn('extend', 'Extend platforms · ¥25m + 1 rail', 'jp-flat', !game.creative && (game.s.cash < 25000 || game.s.rail < 1)) : ''}
        ${pair('Minutes held on this line', n(l.delayed * 12))}
        ${pair('Total delivered', n(l.riders) + ' riders · ' + n(l.tonnes) + ' t')}
        ${pair('Lifetime operating profit', money(l.profit))}`
      }
      <div class="jp-caption">Explore stations</div>
      <div class="jp-actions">${[r.a, r.b].map((v) => btn('city:' + v, v)).join('')}</div>`;
  }
  function buy() {
    return btn(
      'supply',
      'Buy 3 rail · ' + money(supplyCost),
      'jp-flat',
      !game.creative && game.s.cash < supplyCost,
    );
  }
  function company() {
    const s = game.s;
    const fleet = game.lines.flatMap((l) => l.fleet);
    const moving = fleet.filter((t) => !t.waiting);
    const seats = moving.filter((t) => !models[t.model].freight);
    const capacity = seats.reduce((sum, t) => sum + models[t.model].capacity, 0);
    const people = seats.reduce((sum, t) => sum + t.load, 0);

    return `<h2>Company</h2>
      <div class="jp-caption">Day ${game.day} · ${game.season[1]}</div>
      <p>${game.season[0]} demand is up 40% for ${7 - ((game.day - 1) % 7)} more days.</p>
      <div class="jp-box">
        ${pair('Cash', money(s.cash))}
        ${pair('Tickets & freight', money(s.today.income))}
        ${pair('Operating costs', money(s.today.expenses))}
        ${pair('Profit today', money(s.today.income - s.today.expenses))}
        ${pair('Yesterday', money(s.yesterday.income - s.yesterday.expenses))}
        ${pair('Total invested', money(s.capital))}
        ${pair('Upkeep & interest tonight', money(overhead(game)))}
        ${pair('Running trains', moving.length + ' / ' + fleet.length)}
        ${pair('Seats filled', capacity ? n(people) + ' · ' + Math.round((100 * people) / capacity) + '%' : '—')}
        ${pair('Delivered today', n(s.today.riders) + ' riders · ' + n(s.today.tonnes) + ' t')}
      </div>
      <div class="jp-caption">${s.rail} rail supplies</div>
      <p>Earn 1 rail per day and 1 per ${n(supplyTonnes)} tonnes hauled. ${n(supplyTonnes - (s.tonnes % supplyTonnes))} t to the next supply.</p>
      ${buy()}
      ${business()}<div class="jp-caption" id="jp-fleet">Fleet · ${game.lines.reduce((a, l) => a + l.fleet.length, 0)} trains</div>
      ${game.lines.map((l) => btn('line:' + l.id, `<span><b>${title(routes[l.id])}</b><small>${l.fleet.map((t) => models[t.model].code + (t.loop ? ' ↻' : ' ↔')).join(' · ')} · ${money(l.profit)} net</small></span>${icon('right')}`, 'jp-item')).join('')}`;
  }
  function goals() {
    return `<h2>${game.s.won ? 'Japan united!' : 'Unite Japan'}</h2>
      <p>${game.s.won ? 'Day ' + game.s.won + ' · Keep building to open every line.' : 'Reach all three stars and meet both transport goals. Take as long as you like.'}</p>
      <div class="jp-box">${game.targets.map(([name, value, max]) => pair(name, value >= max ? '✓' : max === 1 ? 'Not linked' : n(value) + ' / ' + n(max)) + bar(value, max)).join('')}</div>
      <div class="jp-caption">Company records</div>
      ${Object.entries(measures)
        .map(([key, [title, unit]]) => {
          const record = game.s.records[key];
          if (!record) return pair(title, '—');
          const improvement = record.previous
            ? ' · +' + Number((record.value - record.previous).toFixed(1)) + ' ' + unit
            : '';
          return `<div class="jp-task">${pair(title, record.value + ' ' + unit)}
          <small>${models[record.model].code} · Day ${record.day}${improvement}</small></div>`;
        })
        .join('')}
      <div class="jp-caption">Milestone rewards</div>
      <p>Rewards go straight to your company.</p>
      ${game.rewards.map((g) => `<div class="jp-task">${pair(g.title, g.done ? '✓' : n(g.value) + ' / ' + n(g.max))}<small>${g.done ? 'Earned' : 'Reward'} · ${money(g.cash)} + ${g.rail} rail</small></div>`).join('')}`;
  }
  function choose() {
    const families = [...new Set(models.filter((m) => !game.compatible(route, m)).map((m) => m.family))];
    const items = models
      .flatMap((m, i) => {
        if (game.compatible(route, m) || (filter !== -1 && filter !== m.family)) return [];
        const q = game.quote(route, i, plan.slot),
          f = game.forecast(route, i, plan.slot);
        return [{ m, i, q, f }];
      })
      .sort((a, b) => b.f.profit - a.f.profit);
    dialog.innerHTML = `<div class="jp-between"><h2>${title(route)}</h2>${btn('close', icon('close'))}</div>
      <p>${route.fast ? 'Shinkansen' : 'Conventional track'} · ${route.limit} km/h · ${game.byId.get(route.id)?.extended ? 105 : route.platform} m platforms. Sorted by estimated profit.</p>
      <div class="jp-filters">${[-1, ...families].map((i) => btn('filter:' + i, i === -1 ? 'All fits' : catalog.families[i], filter === i ? 'jp-picked' : '')).join('')}</div>
      <div class="jp-grid">${items
        .map(({ m, i, q, f }) =>
          btn(
            'model:' + i,
            `
        ${img(m)}<div class="jp-between"><b>${m.title}</b><strong>${money(m.price)}</strong></div>
        <small>${capacity(m)} · ${money(f.cost)}/trip${q.extension ? ' · +platform' : ''}</small>
        ${specs(m)}
        <div class="jp-between"><strong>${money(f.profit)}/day</strong> ${n(f.fill * 100)}% full</div>`,
            'jp-option' + (plan.model === i ? ' jp-current' : ''),
            !!q.reason,
          ),
        )
        .join('')}</div>`;
    if (!dialog.open) dialog.showModal();
    dialog.querySelector('.jp-grid').scrollTop = 0;
  }
  function render() {
    const s = game.s,
      done = game.targets.filter(([, v, max]) => v >= max).length;
    update(
      $('jp-bank'),
      btn(
        'bank',
        `<span><small>Cash</small>${game.creative ? '∞' : money(s.cash)}</span><span><small>Rail</small>${rail(game.creative ? '∞' : s.rail)}</span>`,
      ),
    );
    update(
      $('jp-clock'),
      `<b>Day ${game.day}<small class="jp-time">${clockText(s.clock)}</small>${bar(s.clock % DAY, DAY)}</b>` +
        rates
          .map((rate) =>
            btn(
              'speed:' + rate,
              rate ? rate + '×' : '<span aria-label="Pause">' + icon('pause') + '</span>',
              s.rate === rate ? 'on' : '',
            ),
          )
          .join(''),
    );
    update(
      $('jp-mission'),
      btn(
        'goals',
        icon('star') +
          `<span><small>CAMPAIGN · ${done}/5</small><b>${s.won ? 'Japan united!' : 'Unite Japan'}</b>${bar(done, 5)}</span>` +
          icon('right'),
      ),
    );
    update(
      $('jp-legend'),
      btn('layer', traffic ? 'Show lines' : 'Show demand') +
        (traffic
          ? '<span class="heat"><i></i>Light <i></i>Busy <i></i>High</span>'
          : '<span><i></i>Running <i></i>Buildable <i></i>Goal</span>'),
    );
    update(
      $('jp-tabs'),
      ['Network', 'Company', 'Goals']
        .map((v, i) => btn('tab:' + i, icon(['route', 'building', 'star'][i]) + v, tab === v ? 'here' : ''))
        .join(''),
    );
    update(
      $('jp-scroll'),
      draft
        ? builder()
        : journey
          ? connections()
          : tab === 'Goals'
            ? goals()
            : tab === 'Company'
              ? company()
              : route
                ? details()
                : overview(),
    );
  }
  function events() {
    if (game.s.won && !winSeen) {
      winSeen = game.s.won;
      list('Goals');
      game.s.rate = 0;
    }
    if (game.events.length) toast(game.events.splice(0).join(' · '));
  }
  root.addEventListener('click', (e) => {
    if (e.target === dialog) {
      dialog.close();
      return;
    }
    const target = e.target.closest('[data-j]');
    if (!target) return;
    const [cmd, arg, index, direction] = target.dataset.j.split(':'),
      i = Number(arg);
    const l = route && game.byId.get(route.id),
      t = l?.fleet[i];
    switch (cmd) {
      case 'build':
        list();
        draft = { a: arg || 'Tokyo', b: null, way: [], fast: false, station: false };
        atlas.focus(null);
        sketch();
        break;
      case 'origin':
        draft.a = arg;
        sketch();
        break;
      case 'dest':
        draft.b = arg || null;
        draft.station = false;
        sketch();
        break;
      case 'reset':
        draft.b = null;
        draft.way = [];
        draft.station = false;
        sketch();
        break;
      case 'undo':
        if (draft.b) draft.b = null;
        else draft.way.pop();
        sketch();
        break;
      case 'station':
        draft.station = !draft.station;
        draft.b = null;
        sketch();
        break;
      case 'gauge':
        draft.fast = !!i;
        sketch();
        break;
      case 'find':
        list();
        journey = { from: arg || 'Tokyo', to: null };
        atlas.focus(null);
        break;
      case 'from':
        journey.from = arg;
        journey.to = null;
        break;
      case 'traffic':
        journey.freight = !!i;
        focusJourney();
        break;
      case 'to':
        journey.to = arg;
        focusJourney();
        break;
      case 'timing':
        game.setPattern(t, Number(index));
        break;
      case 'upgrade':
        game.platform(city);
        break;
      case 'project':
        game.project(i);
        break;
      case 'mode':
        game.s.mode = i;
        break;
      case 'sign':
        game.sign(i);
        break;
      case 'loan':
        game.loan();
        break;
      case 'repay':
        game.repay();
        break;
      case 'midori':
      case 'test':
        save();
        enter(cmd);
        return;
      case 'back':
        if (loopGuide) {
          route = plan = null;
          atlas.focus(routes[28]);
          $('jp-scroll').scrollTop = 0;
          break;
        }
        list();
        atlas.focus(null);
        break;
      case 'map':
        list();
        atlas.focus(null);
        break;
      case 'guide':
        list();
        loopGuide = true;
        atlas.focus(routes[28]);
        break;
      case 'speed':
        game.s.rate = i;
        break;
      case 'in':
        atlas.zoom(1.6);
        break;
      case 'out':
        atlas.zoom(1 / 1.6);
        break;
      case 'fit':
        atlas.focus(null);
        break;
      case 'layer':
        traffic = !traffic;
        atlas.traffic(traffic);
        break;
      case 'tab':
        list(['Network', 'Company', 'Goals'][i]);
        if (!i) atlas.focus(null);
        break;
      case 'bank':
      case 'fleet':
        list('Company');
        break;
      case 'goals':
        list('Goals');
        break;
      case 'all':
        expanded = !expanded;
        break;
      case 'line':
        pick(routes[i]);
        break;
      case 'city':
        pick(arg);
        break;
      case 'choose':
        filter = -1;
        choose();
        return;
      case 'filter':
        filter = i;
        choose();
        return;
      case 'model':
        plan.model = i;
        dialog.close();
        break;
      case 'close':
        dialog.close();
        return;
      case 'order':
        if (draft ? game.construct(draft, plan.model) : game.order(route.id, plan.model, plan.slot)) {
          if (draft) {
            draft = null;
            atlas.sketch(null);
            route = routes[route.id];
            atlas.focus(route);
          }
          toast(l?.fleet[plan.slot]?.next != null ? 'Exchange booked' : title(route) + ' is running');
          plan = null;
          atlas.invalidate();
          $('jp-scroll').scrollTop = 0;
        }
        break;
      case 'cancel':
        plan = null;
        break;
      case 'plan':
        start(i);
        $('jp-scroll').scrollTop = 0;
        break;
      case 'fare':
        game.setFare(route.id, i);
        atlas.invalidate();
        break;
      case 'supply':
        if (game.buyRail()) toast('3 rail delivered');
        break;
      case 'extend':
        if (game.extend(l)) toast('Long platforms are ready');
        break;
      case 'loop':
      case 'shuttle':
        if (game.schedule(l, t, cmd === 'loop' ? game.options(l, t)[Number(index)] : null, direction === '1'))
          toast(t.loop ? 'Loop is running' : 'Shuttle is running');
        break;
      case 'drive':
      case 'board':
      case 'ride':
        return visit(t, cmd);
    }
    events();
    save();
    render();
    if (cmd === 'fleet') $('jp-fleet')?.scrollIntoView({ block: 'start' });
  });
  function visit(t, mode) {
    if (!t || t.waiting) return;
    const r = routes[t.edge],
      m = models[t.model],
      origin = t.reverse ? r.b : r.a,
      destination = t.reverse ? r.a : r.b;
    const size = (name) => {
      const base = ['Osaka', 'Tokyo', 'Nagoya', 'Sapporo', 'Yokohama'].includes(name) ? 3 : 0;
      return Math.min(
        6,
        base + Math.floor(game.s.towns[name].growth / 1900) + game.s.towns[name].platforms - 1,
      );
    };
    save();
    enter(mode, {
      t,
      edge: t.edge,
      reverse: t.reverse,
      origin,
      destination,
      limit: game.limit(r),
      km: r.km,
      seed: r.id + 1,
      tracks: game.byId.get(r.id).fleet.length,
      profile: profile(r, t.reverse),
      start: size(origin),
      end: size(destination),
      platform: mode === 'board',
      industry: [origin, destination].map((name) => industrialLevel(game.s.towns[name])),
      crowd: m.freight ? 0 : t.load,
      sky: 0,
      resumeSpeed: t.speed,
      progress: mode === 'board' ? 0 : (t.precise ?? t.ticks / t.duration),
      manifest: t.load + (m.freight ? ' t' : ' riders'),
      done: false,
    });
  }
  function tick(dt, shift, state) {
    if (dialog.open) return;
    if (shift) {
      const t = shift.t;
      if (!shift.done) {
        t.precise = Math.min(0.99999, state.position / (shift.km * 1000));
        t.ticks = Math.floor(t.precise * t.duration);
        t.speed = state.speed;
        game.record('speed', Math.round(state.speed), t);
      }
      // Scale other services to the same clock as the physical trip.
      fraction +=
        (dt * state.timeScale * t.duration * Math.min(shift.limit, models[t.model].speed)) /
        (3600 * shift.km);
    } else fraction += ((dt * DAY) / 45) * game.s.rate;
    while (fraction >= 1) {
      game.step(shift?.t);
      fraction--;
    }
    if (shift?.tracks === 2) {
      // Draw only a real second service occupying this corridor. Its
      // progress uses the same tick interpolation as the moving map marker.
      shift.passing = null;
      for (const line of game.lines)
        for (const train of line.fleet) {
          if (train === shift.t || train.edge !== shift.edge || train.waiting) continue;
          const reverse = train.reverse !== shift.reverse;
          const progress = train.precise ?? (train.ticks + fraction) / train.duration;
          const metres = (reverse ? 1 - progress : progress) * shift.km * 1000;
          if (Math.abs(metres - state.position) < 940)
            shift.passing = [
              train.model,
              metres,
              reverse,
              Math.min(models[train.model].speed, shift.limit) / 3.6,
            ];
        }
    }
    if (!shift) {
      events();
      const active = route && game.byId.get(route.id)?.fleet.find((t) => t.loop);
      const via =
        journey && (journey.freight ? game.shipments : game.trips).get(journey.from)?.get(journey.to);
      atlas.draw(
        draft ? null : route,
        fraction,
        city,
        via ? via.legs.map((v) => v.id) : loopGuide ? kansai : active?.loop.map((leg) => leg.id) || [],
      );
      if ((refresh -= dt) <= 0) {
        render();
        refresh = 0.35;
      }
    }
    if ((saveTime += dt) >= 3) {
      save();
      saveTime = 0;
    }
  }
  function deliver(shift) {
    if (shift.done) return;
    game.arrive(shift.t);
    shift.done = true;
    save();
  }
  function show() {
    root.hidden = false;
    events();
    render();
    atlas.invalidate();
  }
  return {
    tick,
    visit,
    save,
    show,
    deliver,
    shortcut(code) {
      if (dialog.open) return;
      if (code === 'Escape') {
        list();
        atlas.focus(null);
      } else if (code === 'Space') game.s.rate = game.s.rate ? 0 : 1;
      else if (/^Digit[123]$/.test(code)) game.s.rate = rates[+code.at(-1)];
      else return;
      save();
      render();
    },
  };
}
