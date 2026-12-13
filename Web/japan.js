import { Network, DAY, rates, fares, supplyCost, supplyTonnes } from './network.js';
import { routes } from './routes.js';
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
  function pick(target) {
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
        <div class="jp-caption">Choose a destination · demand per day</div>
        ${links.map((r) => preview(r, city)).join('')}`;
    }
    const available = routes.filter((r) => !game.byId.has(r.id) && game.connected(r));
    const owned = game.lines;
    return `<div class="jp-between"><h2>Your railway</h2><span class="jp-pill">${game.count} / ${routes.length} lines</span></div>
      ${hero(owned.at(-1))}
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
    if (q.cash > game.s.cash) short.push(money(q.cash - game.s.cash));
    if (q.rail > game.s.rail) short.push(q.rail - game.s.rail + ' rail');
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
      ${btn('order', action + ' · ' + money(q.cash), 'jp-primary', !q.ok)}
      ${q.reason ? '<p>' + q.reason + '</p>' : short.length ? '<p>Need ' + short.join(' and ') + ' more. Run trains or speed up time to earn it.</p>' : ''}
      ${q.rail > game.s.rail ? buy() : ''}
      <p>${q.trade ? 'The new train takes over at the next stop. ' : ''}Trains shuttle both ways automatically. Connect a triangle of stations to run a loop.</p>
      ${l ? btn('cancel', 'Cancel', 'jp-flat') : ''}`;
  }
  function patterns(l, t, i) {
    const options = game.options(l, t);
    const planned = game.options(l, t, true)[0];
    const example = planned ? itinerary(planned) : null;
    const choice = (ids, j, rev) => {
      const legs = itinerary(ids, rev);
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
      ${pair('Net on arrival', money(t.pay - t.cost))}
      <div class="jp-actions">${btn('drive:' + i, 'Drive', 'jp-primary')}${btn('ride:' + i, m.freight ? 'Crew seat' : 'Ride')}</div>
      <small>Drive this delivery on the shared 1.28 km 3D track.</small>
      ${t.next !== null ? '<p>' + models[t.next].title + ' takes over at the next stop.</p>' : patterns(l, t, i) + (t.loop ? '' : btn('plan:' + i, 'Replace train', 'jp-flat'))}
    </div>`;
  }
  function details() {
    const r = route,
      l = game.byId.get(r.id);
    if (!l && !plan) start(0);
    return `${btn('back', icon('left') + (loopGuide ? ' Kansai loop' : ' Network'), 'jp-link')}
      <h2>${title(r)}</h2><p>${r.name} · ${r.km} km · ${r.limit} km/h</p>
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
        ${!l.extended && r.platform < 105 ? btn('extend', 'Extend platforms · ¥25m + 1 rail', 'jp-flat', game.s.cash < 25000 || game.s.rail < 1) : ''}
        ${pair('Total delivered', n(l.riders) + ' riders · ' + n(l.tonnes) + ' t')}
        ${pair('Lifetime operating profit', money(l.profit))}`
      }
      <div class="jp-caption">Explore stations</div>
      <div class="jp-actions">${[r.a, r.b].map((v) => btn('city:' + v, v)).join('')}</div>`;
  }
  function buy() {
    return btn('supply', 'Buy 3 rail · ' + money(supplyCost), 'jp-flat', game.s.cash < supplyCost);
  }
  function company() {
    const s = game.s;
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
      </div>
      <div class="jp-caption">${s.rail} rail supplies</div>
      <p>Earn 1 rail per day and 1 per ${n(supplyTonnes)} tonnes hauled. ${n(supplyTonnes - (s.tonnes % supplyTonnes))} t to the next supply.</p>
      ${buy()}
      <div class="jp-caption">Fleet · ${game.lines.reduce((a, l) => a + l.fleet.length, 0)} trains</div>
      ${game.lines.map((l) => btn('line:' + l.id, `<span><b>${title(routes[l.id])}</b><small>${l.fleet.map((t) => models[t.model].code + (t.loop ? ' ↻' : ' ↔')).join(' · ')} · ${money(l.profit)} net</small></span>${icon('right')}`, 'jp-item')).join('')}`;
  }
  function goals() {
    return `<h2>${game.s.won ? 'Japan united!' : 'Unite Japan'}</h2>
      <p>${game.s.won ? 'Day ' + game.s.won + ' · Keep building to open every line.' : 'Reach all three stars and meet both transport goals. Take as long as you like.'}</p>
      <div class="jp-box">${game.targets.map(([name, value, max]) => pair(name, value >= max ? '✓' : max === 1 ? 'Not linked' : n(value) + ' / ' + n(max)) + bar(value, max)).join('')}</div>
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
        `<span><small>Cash</small>${money(s.cash)}</span><span><small>Rail</small>${rail(s.rail)}</span>`,
      ),
    );
    update(
      $('jp-clock'),
      `<b>Day ${game.day}${bar(s.clock % DAY, DAY)}</b>` +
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
      tab === 'Goals' ? goals() : tab === 'Company' ? company() : route ? details() : overview(),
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
        if (game.order(route.id, plan.model, plan.slot)) {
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
      case 'ride': {
        const r = routes[t.edge],
          m = models[t.model];
        save();
        enter(cmd, {
          t,
          limit: r.limit,
          destination: t.reverse ? r.a : r.b,
          manifest: t.load + (m.freight ? ' t' : ' riders'),
          done: false,
        });
        return;
      }
    }
    events();
    save();
    render();
  });
  function tick(dt, shift) {
    if (dialog.open) return;
    fraction += ((dt * DAY) / 45) * (shift ? 1 : game.s.rate);
    while (fraction >= 1) {
      game.step(shift?.t);
      fraction--;
    }
    if (!shift) {
      events();
      const active = route && game.byId.get(route.id)?.fleet.find((t) => t.loop);
      atlas.draw(route, fraction, city, loopGuide ? kansai : active?.loop.map((leg) => leg.id) || []);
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
