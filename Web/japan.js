import * as dispatch from './dispatch.js';
import { selector, diagram, dispatchControls, board } from './control.js';
import { predict } from './timetable.js';
import { directService, journeys, visitors } from './through.js';
import {
  editService,
  updateEditor,
  trimService,
  planner,
  commitButton,
  serviceButton,
  visiting,
  reuseOffer,
} from './lineplanner.js';
import { Network, DAY, rates, fares, supplyCost, supplyTonnes } from './network.js';
import { idle, freightCalls, freightStock } from './steel.js';
import { industry, industryLink, freightOffer } from './industry.js';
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
import { icon } from './hud.js';

const kansai = [28, 29, 30];
import { japanSlot, saveMenu } from './saves.js';
import {
  n,
  money,
  btn,
  glyph,
  pair,
  bar,
  img,
  title,
  capacity,
  rail,
  metric,
  cover,
  operations,
  lineRow,
  suggestion,
  winterOffer,
  winterProgress,
  capacityCard,
  trial,
  trialPanel,
} from './playbook.js';
import { usage } from './capacity.js';
import { stamp, pose } from './landmarks.js';
import { album, photoTrips } from './postcards.js';
import { savingUp } from './saving-up.js';
import { testTrip } from './production.js';
import { finishTrial, trialTime, kindsTested } from './trials.js';
import { scorecard } from './scorecard.js';
import { stopBriefing, leaderboard } from './station-game.js';
import { winterLine } from './routes.js';
import { rateStop, acceptStop } from './stopping.js';
const pathText = (legs) => [legs[0].from, ...legs.map((v) => v.to)].join(' → ');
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
export function createJapan(catalog, enter, notice, midori) {
  const models = catalog.models,
    game = new Network(models);
  const japan = japanSlot(game, notice, () => new Network(models));
  const save = () => {
    game.s.phase = fraction;
    return japan.write();
  };
  const routes = game.routes;
  const root = $('japan');
  root.innerHTML = `
    <div id="jp-head">
      <button class="brand" data-j="home" aria-label="DreamRail home">${document.querySelector('.brand').innerHTML}</button>
      <nav id="jp-tabs" aria-label="Railway"></nav>
      <div id="jp-bank"></div>
      <button id="jp-saves" data-j="saves" aria-label="Saves">${icon('archive')}<span>Saves</span></button>
    </div>
    <div id="jp-atlas">
      <canvas id="jp-canvas" aria-label="Rail map. Tap a train to board or connect two stations."></canvas>
      <div id="jp-mission" data-mask></div>
      <div id="jp-legend" data-mask></div>
      <div id="jp-hover" hidden></div>
      <button id="jp-overview" data-j="fit" data-mask aria-label="Toggle all Japan"><canvas width="206" height="183" id="jp-mini"></canvas><span>All Japan</span></button>
      <div id="jp-tools" data-mask>${glyph('in', 'plus', 'Zoom in')}${glyph('out', 'minus', 'Zoom out')}</div>
      <div id="jp-clock" data-mask></div>
      <div id="jp-alert" role="status" hidden></div>
    </div>
    <section id="jp-panel">
      <button id="jp-grip" data-j="sheet" aria-label="Resize map"><i></i></button>
      <div id="jp-scroll"></div>
      <div id="jp-action"></div>
    </section>
    <dialog id="jp-chooser" aria-label="Choose a train"></dialog>`;
  let tab = 'Network',
    route = null,
    city = null,
    plan = null,
    filter = -1,
    expanded = false;
  let layer = 'lines',
    section = 'home',
    slot = 0,
    focus = null,
    trialResult = null,
    backTo = 'home',
    starting = '';
  let loopGuide = false;
  let waitingFor = null,
    departures = null,
    homeLine = null;
  function stopWaiting() {
    if (waitingFor) game.s.rate = 0;
    waitingFor = null;
  }

  let fraction = game.s.phase ?? 0,
    refresh = 0,
    saveTime = 0,
    toastTime,
    winSeen = game.s.won;
  const atlas = createAtlas($('jp-canvas'), game, pick);
  const dialog = $('jp-chooser');
  let results;
  const budget = savingUp(root, game, () => {
    fraction = 0;
    waitingFor = null;
    atlas.invalidate();
    events();
    save();
    render();
  });
  const resume = document.createElement('dialog');
  const briefing = stopBriefing(root, game, (t, plan) => {
    fraction = 0;
    waitingFor = null;
    list();
    homeLine = plan.home;
    slot = plan.slot;
    atlas.focus(routes[t.edge]);
    visit(t, 'drive', { view: 1, approach: true });
  });
  resume.id = 'jp-resume';
  resume.setAttribute('aria-label', 'Continue journey');
  root.append(resume);
  const yards = industry(root, game, {
    select(name) {
      showWorks(name);
      render();
    },
    changed(text) {
      atlas.invalidate();
      events();
      save();
      render();
      toast(text);
    },
    depart(t, trip) {
      fraction = 0;
      showWorks(trip.name);
      homeLine = trip.home;
      slot = trip.slot;
      visit(t, 'drive', { view: 6, sky: 0, yard: true });
    },
  });
  const trips = photoTrips(
    root,
    game,
    (t, spot, home, index) => {
      // The forecast replaced the old fleet. Refresh references on the map
      // before riding, even when this service visits from another home line.
      fraction = 0;
      waitingFor = null;
      list();
      homeLine = home;
      slot = index;
      atlas.focus(routes[spot.edge]);
      visit(t, 'ride', { view: 6, sky: spot.sky, landmark: spot.id });
    },
    (id, model) => {
      list();
      pick(routes[id]);
      if (model != null && !game.byId.get(id)?.fleet.length) {
        plan = { slot: 0, model };
        sheet('open');
        render();
      }
    },
  );
  const archive = saveMenu(root, [japan, midori], (restored, index) => {
    if (!restored) return new Network(models).save();
    if (index === 0) {
      fraction = game.s.phase ?? 0;
      saveTime = 0;
      homeLine = null;
      winSeen = game.s.won;
      list();
      sheet();
      atlas.home();
      show();
    }
    toast((index ? 'Midori' : 'Japan') + ' loaded');
  });
  function leave() {
    const saved = game.s.resume;
    if (saved) {
      const t = game.byId.get(saved.home).fleet[saved.slot];
      if (t.precise !== undefined) t.handover = fraction;
    }
    delete game.s.resume;
    if (resume.open) resume.close();
  }
  function resumeCard() {
    if (!game.s.resume || resume.open) return;
    const { home, slot, platform, auto, approach } = game.s.resume;
    const t = game.byId.get(home).fleet[slot],
      r = routes[t.edge];
    resume.innerHTML = `<h2>Continue your journey?</h2>
      ${img(models[t.model])}
      <h3>${stopsFor(r, t)}</h3><p>${models[t.model].title} · ${approach ? 'Stop challenge' : platform ? 'On the platform' : auto ? 'Auto' : 'Driving'}</p>
      ${bar(t.precise ?? t.ticks / t.duration)}
      <div class="jp-actions jp-gap">${btn('leave', icon('map') + ' Map') + btn('resume', icon('rail') + ' Continue', 'jp-primary')}</div>`;
    resume.showModal();
  }
  resume.oncancel = (e) => {
    e.preventDefault();
    leave();
    save();
  };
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
    edit = null,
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
        ${booking()}`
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
    const direct = directService(game, path, freight);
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
          ? `${
              direct
                ? btn(
                    'service:' + direct.home.id + ':' + direct.slot,
                    img(models[direct.t.model]) +
                      '<span><b>' +
                      models[direct.t.model].code +
                      ' · Direct</b><small>' +
                      from +
                      ' → ' +
                      to +
                      ' · ' +
                      (freight ? 'No unloading' : 'No change') +
                      '</small></span>' +
                      icon('right'),
                    'jp-choice jp-owned',
                  )
                : ''
            }
          <div class="jp-box">${pair('Stops en route', path.legs.length - 1)}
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

  function sheet(size = 'half') {
    root.dataset.sheet = size;
  }
  const grip = $('jp-grip');
  let gripStart = null,
    suppress = false;
  grip.onpointerdown = (e) => {
    gripStart = e.clientY;
    suppress = false;
    grip.setPointerCapture(e.pointerId);
  };
  grip.onpointerup = (e) => {
    if (gripStart === null) return;
    const delta = e.clientY - gripStart;
    if (Math.abs(delta) > 22) {
      const sizes = ['low', 'half', 'open'];
      const i = Math.max(0, sizes.indexOf(root.dataset.sheet || 'half'));
      sheet(sizes[Math.min(2, Math.max(0, i + (delta < 0 ? 1 : -1)))]);
      suppress = true;
    }
    gripStart = null;
  };
  grip.onpointercancel = () => {
    gripStart = null;
  };
  function top() {
    $('jp-scroll').scrollTop = 0;
    if (root.dataset.sheet === 'low') sheet();
  }
  function mapLayer(value) {
    layer = value;
    atlas.setLayer(value);
  }
  function linkStops(a, b) {
    const match = routes
      .filter((r) => (r.a === a && r.b === b) || (r.b === a && r.a === b))
      .sort((a, b) => Number(game.byId.has(b.id)) - Number(game.byId.has(a.id)))[0];
    if (match) return pick(match);
    if (!game.hubs.has(a)) {
      toast('Start at one of your stations');
      return;
    }
    list();
    draft = { a, b, fast: false, station: false, way: [] };
    sketch();
    render();
  }
  function frameStops() {
    if (!edit) return;
    const edges = [...edit.q.ids, ...edit.offers.map((o) => o.id)];
    atlas.focus({ path: edges.flatMap((id) => routes[id].path) });
    top();
  }
  function beginService(l, i, id) {
    stopWaiting();
    if (!l?.fleet[i]) return;
    edit = editService(game, l, l.fleet[i]);
    if (!edit) return;
    trialResult = null;
    plan = null;
    route = routes[l.id];
    slot = i;
    section = 'line';
    loopGuide = false;
    if (id !== undefined) {
      const selected = edit.offers.find((o) => o.id === id);
      if (selected) updateEditor(game, edit, selected.q);
    }
    mapLayer('lines');
    sheet();
    requestAnimationFrame(frameStops);
    top();
  }
  function addStop(option) {
    if (!option) return;
    updateEditor(game, edit, option.q);
    frameStops();
    render();
  }
  function pick(target, land = false) {
    stopWaiting();
    if (section === 'works' && typeof target === 'string' && freightCalls(game).has(target)) {
      showWorks(target);
      render();
      return;
    }
    if (edit) {
      const dest = target.end ?? target;
      const item = edit.offers.find((o) => o.id === target.id || o.to === dest);
      if (item) addStop(item);
      else if (edit.names.includes(dest)) atlas.station(dest);
      return;
    }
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
    if (target.start) return linkStops(target.start, target.end);
    if (city && typeof target === 'string' && target !== city && game.hubs.has(city)) {
      return linkStops(city, target);
    }
    if (!['usage', 'line', 'schedule', 'performance', 'departures'].includes(section)) backTo = section;
    if (tab === 'Company') backTo = 'company';
    journey = plan = focus = trialResult = null;
    tab = 'Network';
    costOpen = false;
    slot = target.slot ?? 0;
    if (typeof target === 'string') loopGuide = false;
    city = typeof target === 'string' ? target : null;
    route = city ? null : target.home != null ? routes[target.home] : target;
    section = layer === 'load' && route && game.byId.has(route.id) && target.home == null ? 'usage' : 'line';
    if (route) {
      atlas.focus(route);
      if (!game.byId.has(route.id)) sheet('open');
      if (!kansai.includes(route.id)) loopGuide = false;
    } else atlas.station(city);
    top();
    render();
  }
  function list(name = 'Network', page = 'home') {
    stopWaiting();
    edit = journey = draft = trialResult = focus = null;
    atlas.sketch(null);
    tab = name;
    section = page;
    route = city = plan = null;
    loopGuide = costOpen = expanded = false;
    slot = 0;
    starting = '';
    if (page !== 'capacity') mapLayer('lines');
    top();
  }
  function goBack() {
    if (edit) {
      edit = null;
      atlas.focus(route);
      top();
      return;
    }
    if (section === 'departures') {
      section = 'schedule';
      departures = null;
      top();
      return;
    }
    if (route && game.byId.has(route.id)) {
      if (plan) {
        plan = null;
        top();
        return;
      }
      if (section === 'usage' && backTo !== 'capacity') {
        trialResult = null;
        section = 'line';
        mapLayer('lines');
        top();
        return;
      }
    }
    if (loopGuide && route) {
      route = plan = null;
      atlas.focus(routes[28]);
      top();
      return;
    }
    const destination = backTo,
      from = starting;
    if (destination === 'company') list('Company');
    else if (destination === 'capacity') showCapacity();
    else if (destination === 'fleet') list('Network', 'fleet');
    else if (destination === 'build' || (route && !game.byId.has(route.id))) expand(from);
    else {
      list();
      atlas.home();
    }
  }
  function expand(from = '') {
    list('Network', 'build');
    sheet();
    starting = from;
    if (starting) atlas.station(starting);
    else atlas.home();
  }
  function showCapacity() {
    list('Network', 'capacity');
    mapLayer('load');
    atlas.home();
  }
  function showWorks(name) {
    list('Network', 'works');
    sheet('open');
    const chosen = yards.locate(name);
    if (chosen) atlas.station(chosen);
    else atlas.home();
  }
  function changeTrain(direction = 1, kind = null) {
    const candidates = models
      .map((m, i) => i)
      .filter(
        (i) =>
          !game.compatible(route, models[i]) && +models[i].freight === (kind ?? +models[plan.model].freight),
      );
    if (!candidates.length) return;
    if (kind !== null) {
      const prefer = models.findIndex(
        (m) =>
          m.code ===
          (kind
            ? 'EF210'
            : route.fast
              ? 'N700S'
              : route.id === winterLine
                ? 'C11'
                : route.id === 41
                  ? '285'
                  : 'E233'),
      );
      plan.model = candidates.includes(prefer) ? prefer : candidates[0];
    } else
      plan.model =
        candidates[(candidates.indexOf(plan.model) + direction + candidates.length) % candidates.length];
  }

  function recommended(r, slot) {
    const old = game.byId.get(r.id)?.fleet;
    const cargo =
      r.goods && (r.market === 'Port' || old?.length) && !old?.some((t) => models[t.model].freight);
    const code =
      r.id === winterLine
        ? 'C11'
        : r.fast
          ? 'N700S'
          : r.id === 41 && !old?.length
            ? '285'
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
      ${q ? `<small>${n(Math.floor(q[0]))} waiting${goods ? ' · ' + n(Math.floor(q[1]) + freightStock(game, from, r.id)) + ' t ready' : ''}</small>` : ''}
    </div>`;
  }
  function preview(r, from) {
    return game.byId.has(r.id)
      ? lineRow(game, game.byId.get(r.id))
      : suggestion(game, r, recommended(r, 0), from);
  }
  function guide() {
    const circuit = kansai.map((id) => routes[id]);
    const running = circuit.some((r) => game.byId.get(r.id)?.fleet.some((t) => t.loop));
    const complete = circuit.every((r) => game.byId.has(r.id));
    return `${back()}<h2>Kansai loop</h2>
      <div class="jp-loop">${['Osaka', 'Nara', 'Kyoto', 'Osaka'].map((stop, i) => `<span class="${game.hubs.has(stop) ? 'is-open' : ''}">${stop}</span>`).join(icon('right'))}</div>
      <div class="jp-box">${pair('Open lines', circuit.filter((r) => game.byId.has(r.id)).length + ' / 3')}
      ${bar(circuit.filter((r) => game.byId.has(r.id)).length, 3)}
      ${running ? 'Loop in service' : complete ? 'Pick a train and choose the loop arrow in Schedule.' : 'Open all three sides to earn a 30% loop bonus.'}</div>
      ${circuit.map((r) => preview(r, r.a)).join('')}`;
  }
  function back(label = 'Map') {
    return btn('back', icon('left') + label, 'jp-link');
  }
  function stationPanel() {
    const links = routes.filter((r) => r.a === city || r.b === city);
    const town = game.s.towns[city];
    const owned = game.hubs.has(city);
    return `${back()}<div class="jp-between"><h2>${city}</h2>
        <span class="jp-pill">${owned ? game.hubs.get(city) + ' connected' : 'New station'}</span></div>
        ${
          owned
            ? `<div class="jp-stats">${metric('+' + n(town.growth), 'Residents')}${metric(n(town.flow), 'Arrivals')}${metric(town.platforms, 'Platforms')}</div>
        <div class="jp-actions">${btn('expand:' + city, icon('plus') + ' New line', 'jp-primary')}${btn('find:' + city, icon('route') + ' Find journey')}</div>`
            : ''
        }
        ${owned && freightCalls(game).has(city) ? industryLink(game, city) : ''}
        <div class="jp-caption">${owned ? 'Demand from ' + city : 'Routes to ' + city}</div>
        ${links
          .sort((a, b) => Number(game.connected(b)) - Number(game.connected(a)))
          .map((r) => preview(r, city))
          .join('')}
        ${
          owned
            ? `<div class="jp-caption">Station activity</div>
        <div class="jp-box">
          ${pair('Transfers', n(town.changes))}${pair('Waiting for connections', n(waiting(town)))}${pair('Delay minutes', n(town.delay * 12))}
          ${pair('Goods in transit', n(waiting(town, true)) + ' t')}${pair('Goods delivered', n(town.delivered) + ' t')}
          ${pair('Industry · level ' + industrialLevel(town), '+' + industrialLevel(town) * 12 + '% freight')}
          ${industrialLevel(town) < 3 ? '<small>' + n(1200 - (town.delivered % 1200)) + ' t to next expansion</small>' : ''}
        </div>${town.platforms < 4 ? btn('upgrade', 'Add platform · ' + money(town.platforms * 32000) + ' + 2 rail', 'jp-flat', !game.creative && (game.s.cash < town.platforms * 32000 || game.s.rail < 2)) : ''}`
            : ''
        }`;
  }
  function offers() {
    const available = routes.filter(
      (r) => !game.byId.has(r.id) && game.connected(r) && (!starting || [r.a, r.b].includes(starting)),
    );
    available.sort((a, b) => a.price - b.price);
    const starters = available.filter((r) => [1, 3, 29].includes(r.id));
    if (!starting && game.count <= 3) return [...starters, ...available.filter((r) => !starters.includes(r))];
    return available;
  }
  function buildPanel() {
    const choices = offers();
    const winter = !starting && choices.find((r) => r.id === winterLine);
    return `<div class="jp-between"><h2>Where to next?</h2>${btn('build:' + starting, icon('pen') + ' Draw', 'jp-flat jp-draw')}</div>
      <div class="jp-caption">Start from</div>
      ${stationButtons(['Any', ...game.hubs.keys()], 'start', starting || 'Any')}
      <div class="jp-caption jp-between">Choose a route <span>Train + track</span></div>
      ${winter ? winterOffer(game, recommended(winter, 0)) : ''}
      ${
        choices.length
          ? choices
              .filter((r) => r !== winter)
              .map((r) => preview(r, starting || (game.hubs.has(r.b) && !game.hubs.has(r.a) ? r.b : r.a)))
              .join('')
          : btn('build:' + starting, 'Draw your own railway', 'jp-primary')
      }
      ${btn('all', expanded ? 'Nearby routes' : 'All routes in Japan', 'jp-flat')}
      ${
        expanded
          ? routes
              .filter((r) => !game.connected(r))
              .map((r) => preview(r, r.a))
              .join('')
          : ''
      }`;
  }
  function fleet() {
    const count = game.lines.reduce((n, l) => n + l.fleet.length, 0);
    return `<div class="jp-between"><h2>My trains</h2><span class="jp-pill">${count} ${count === 1 ? 'train' : 'trains'}</span></div>
      <div class="jp-actions jp-gap">${btn('trainworks', icon('works') + ' Train factory', 'jp-primary')}${btn('test', icon('rail') + ' Test track')}</div>
      ${btn('midori', icon('building') + ' Midori', 'jp-flat')}
      ${btn('find', icon('route') + ' Find a journey', 'jp-flat')}
      <div class="jp-caption">Choose your train</div>
      ${game.lines
        .flatMap((l) =>
          l.fleet.map((t, i) => {
            const m = models[t.model],
              r = routes[t.edge],
              to = stopsFor(r, t);
            return btn(
              'service:' + l.id + ':' + i,
              `${img(m)}<span><b>${m.title}</b><small>${to} · ${t.waiting ? 'Waiting' : n(t.load) + (m.freight ? ' t' : ' riders')}</small></span>${icon('right')}`,
              'jp-choice jp-owned',
            );
          }),
        )
        .join('')}`;
  }
  const stopsFor = (r, t) => (t.reverse ? r.b + ' → ' + r.a : r.a + ' → ' + r.b);
  function turnLine(change) {
    const n = game.lines.length;
    const at = game.lines.indexOf(game.byId.get(homeLine) ?? game.lines.at(-1));
    stopWaiting();
    homeLine = game.lines[(at + change + n) % n].id;
    atlas.focus(routes[homeLine]);
    render();
  }
  let swipe = null,
    skipTap = 0;
  root.addEventListener('pointerdown', (event) => {
    swipe =
      event.pointerType !== 'mouse' &&
      event.isPrimary &&
      game.count > 1 &&
      event.target.closest('.jp-cover.is-compact .jp-photo')
        ? { x: event.clientX, y: event.clientY, id: event.pointerId }
        : null;
  });
  root.addEventListener('pointercancel', () => (swipe = null));
  root.addEventListener('pointerup', (event) => {
    if (!swipe || swipe.id !== event.pointerId) return;
    const dx = event.clientX - swipe.x,
      dy = event.clientY - swipe.y;
    swipe = null;
    if (Math.abs(dx) < 45 || Math.abs(dx) < Math.abs(dy) * 1.45) return;
    skipTap = performance.now() + 240;
    turnLine(dx < 0 ? 1 : -1);
  });
  function overview() {
    if (loopGuide) return guide();
    if (city) return stationPanel();
    if (section === 'build') return buildPanel();
    if (section === 'fleet') return fleet();
    if (section === 'works') return yards.panel();
    if (section === 'capacity') return operations(game);
    const l = game.byId.get(homeLine) ?? game.lines.at(-1),
      choices = offers();
    const first = game.count === 1;
    return `<div class="jp-between jp-section">${
      first
        ? '<h2>Your first train</h2>'
        : '<div class="jp-paging">' +
          glyph('cycle:-1', 'left', 'Previous line') +
          btn('busy', 'Line ' + (game.lines.indexOf(l) + 1) + ' of ' + game.count, 'jp-link') +
          glyph('cycle:1', 'right', 'Next line') +
          '</div>'
    }
       ${btn('fleet', 'My trains ' + icon('right'), 'jp-link')}</div>
       ${cover(game, l, 0, true)}
       ${first ? '' : capacityCard(game, l, null, false)}
       <div class="jp-between jp-caption">${first ? 'Grow your railway' : 'New connections'}
       ${btn('expand', 'See all ' + icon('right'), 'jp-link')}</div>
       <div class="jp-actions jp-expand">${btn('expand', icon('plus') + ' Build a line', 'jp-primary jp-build')}${serviceButton(game, l, 0, true)}</div>
       ${choices
         .slice(0, 3)
         .map((r) => preview(r, game.hubs.has(r.a) ? r.a : r.b))
         .join('')}
       ${btn('guide', icon('route') + ' Make the Kansai loop ' + icon('right'), 'jp-guide')}
       ${btn('find', icon('search') + ' Find a journey', 'jp-flat')}`;
  }
  function specs(m) {
    return `<div class="jp-specs">${metric(m.speed + ' km/h', 'Top speed')}${metric(m.accel.toFixed(2) + ' m/s²', 'Acceleration')}${metric(m.length.toFixed(1) + ' m', m.cars + ' cars')}</div>`;
  }
  function booking() {
    const r = route,
      l = game.byId.get(r.id),
      { model, slot } = plan,
      m = models[model];
    const q = game.quote(r, model, slot, true),
      f = game.forecast(r, model, slot),
      freight = m.freight;
    const a = game.demand(r, l?.fare),
      b = game.demand(r, l?.fare, true);
    const cards = [false, true].map((v, i) => {
      const count = a[i] + b[i];
      const label = v ? 'Freight' : 'Passengers';
      return btn(
        'cargo:' + i,
        icon(v ? 'goods' : 'people') +
          `<span>${label}<small>${count ? n(count) + (v ? ' t/day' : ' / day') : 'No demand'}</small></span>`,
        v === freight ? 'jp-picked' : '',
        !count || (v && r.fast),
      );
    });
    const short = [];
    if (!game.creative && q.cash > game.s.cash) short.push(money(q.cash - game.s.cash));
    if (!game.creative && q.rail > game.s.rail) short.push(q.rail - game.s.rail + ' rail');
    const heading = q.trade ? 'Replace train' : l ? 'Add a train' : 'Open a new line';
    return `${draft ? '' : back(l ? 'Line' : 'Routes')}<div class="jp-between"><h2>${title(r)}</h2><span class="jp-pill">${r.km} km</span></div>
      <small class="jp-sub">${r.name} · ${game.limit(r)} km/h${r.id === winterLine ? ' · Steam & diesel' : ''}</small>
      <div class="jp-actions jp-kind">${cards.join('')}</div>
      <div class="jp-pick-train">
        ${btn('choose', img(m) + `<span class="jp-switch-stock">${icon('grid')} All trains</span>`, 'jp-pick-photo')}
        ${glyph('prev', 'left', 'Previous train', 'jp-prev')}${glyph('next', 'right', 'Next train', 'jp-next')}
        <div class="jp-between"><b>${m.title}</b><strong>${money(m.price)}</strong></div>
        <div class="jp-specs">${metric(capacity(m), 'Capacity')}${metric(f.speed + ' km/h', 'On this line')}${metric(n(100 * f.fill) + '%', 'Est. full')}</div>
      </div>
      ${game.s.trials?.[model] ? `<div class="jp-actions">${btn('prototype', icon('works') + ' Test again', 'jp-flat')}${btn('results:' + model, icon('clock') + ' ' + trialTime(game.s.trials[model].best.elapsed), 'jp-flat')}</div>` : btn('prototype', icon('works') + ' Watch it built & try it ' + icon('right'), 'jp-guide jp-reach')}
      ${!l && !draft ? reuseOffer(game, r, m.freight) : ''}
      ${r.id === winterLine ? winterProgress(game) : ''}
      ${q.signal ? '<div class="jp-box jp-bundle">' + pair('Train', money(m.price)) + pair('Signals · room for ' + q.signal.slots + ' trains', money(q.signal.cash)) + '</div>' : ''}
      ${btn('cost', `<span>${icon('chart')} Estimated profit</span><b>${signProfit(f.profit)}/day</b>${icon('down')}`, 'jp-estimate')}
      ${
        costOpen
          ? `<div class="jp-box">
        ${pair(heading, money(q.cash))}${pair('Running cost per trip', money(f.cost))}
        ${q.track ? pair(l ? 'Extra track' : 'Track & stations', money(q.track)) : ''}
        ${q.extension ? pair('Longer platforms', money(q.extension)) : ''}
        ${q.trade ? pair('Trade-in credit', '−' + money(q.trade)) : ''}
        ${pair('Cash left', game.creative ? '∞' : money(game.s.cash - q.cash))}
        ${specs(m)}
      </div>`
          : ''
      }
      <div class="jp-caption">Travel each way · per day</div>${demand(r)}${demand(r, r.b)}
      ${q.reason ? '<p>' + q.reason + '</p>' : short.length ? '<p>Need ' + short.join(' and ') + ' more.</p>' : ''}
      ${q.rail > game.s.rail ? buy() : ''}
      ${l ? btn('cancel', 'Cancel', 'jp-flat') : ''}`;
  }
  const signProfit = (amount) => (amount > 0 ? '+' : '') + money(amount);
  function purchase() {
    if (!plan || !route) return '';
    const q = game.quote(route, plan.model, plan.slot, true),
      l = game.byId.get(route.id);
    const action = !l ? 'Build & run' : q.trade ? 'Trade in' : q.signal ? 'Upgrade & add' : 'Add train';
    const left = game.creative ? 'Free' : money(q.cash) + ' · ' + rail(q.rail);
    const need =
      game.s.cash < q.cash
        ? 'Earn ' + money(q.cash - game.s.cash) + ' more'
        : game.s.rail < q.rail
          ? 'Need ' + (q.rail - game.s.rail) + ' rail'
          : 'Unavailable';
    if (!q.ok && !q.reason && !game.creative) {
      return btn(
        'saveUp',
        `<span>${icon('clock')} Save up</span><span>${need} ${icon('right')}</span>`,
        'jp-primary jp-confirm jp-save-up',
      );
    }
    return btn(
      'order',
      `<span>${q.ok ? icon('check') : icon('lock')}${q.ok ? action : need}</span><span>${left}</span>`,
      'jp-primary jp-confirm',
      !q.ok,
    );
  }
  let costOpen = false;

  function patterns(l, t, i) {
    if (t.stops) return serviceButton(game, l, i);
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

  function timetable(l, t, i) {
    return `${btn('departures', icon('clock') + ' Preview 24 hours ' + icon('right'), 'jp-primary jp-apply')}
      ${!t.stops ? serviceButton(game, l, i) : ''}
      <div class="jp-caption">Train ${i + 1} · Departures</div>
      <div class="jp-actions jp-timing">${timings.map((name, k) => btn('timing:' + i + ':' + k, name, t.pattern === k ? 'jp-picked' : '')).join('')}</div>
      <p>${['Next available path', '15% faster trips · 32% higher costs', 'Depart on 72-minute slots · 16% lower costs', 'Depart between 06:00–09:12 and 15:36–19:48'][t.pattern]}</p>
      ${dispatchControls(game, l, t, i)}
      ${t.next !== null ? '<p>' + models[t.next].title + ' takes over at the next stop.</p>' : patterns(l, t, i)}
      ${t.loop ? '' : btn('guide', icon('route') + ' Connect the Kansai loop', 'jp-flat')}`;
  }
  function linePerformance(l, t) {
    const m = models[t.model],
      r = routes[l.id];
    return `<div class="jp-between jp-caption">Demand · each day <span>${r.market}</span></div>
      ${demand(r)}${demand(r, r.b)}
      <div class="jp-box">
      ${pair('Net on arrival', money(t.pay - t.cost))}
      ${Object.entries(t.through)
        .map(([to, units]) => pair('Bound for ' + to, n(units) + (m.freight ? ' t' : ' riders')))
        .join('')}
      ${pair('Servicing in', n(3000 - t.wear) + ' km')}
      ${pair('Minutes held on this line', n(l.delayed * 12))}
      ${pair('Delivered', n(l.riders) + ' riders · ' + n(l.tonnes) + ' t')}
      ${pair('Lifetime operating profit', money(l.profit))}
      ${specs(m)}</div>`;
  }
  function details() {
    const r = route,
      l = game.byId.get(r.id);
    const stations = `<div class="jp-caption">Stations</div><div class="jp-actions">${[r.a, r.b].map((v) => btn('city:' + v, icon('building') + v)).join('')}</div>`;
    if (!game.connected(r))
      return `${back('Routes')}<h2>${title(r)}</h2><p>Reach ${r.a} or ${r.b} to build this line.</p>${stations}${demand(r)}${demand(r, r.b)}`;
    if (!l && !plan) start(0);
    if (plan) return booking();
    if (section === 'departures') return back('Schedule') + board(game, l, departures);
    const t = l.fleet[slot],
      m = t && models[t.model];
    const upgrade = `<div class="jp-actions jp-gap">
      ${!t || t.next !== null || journeys(t) ? '' : btn('plan:' + slot, icon('rail') + ' Replace')}
      ${l.fleet.length < 8 ? btn('plan:' + l.fleet.length, icon('plus') + ' Add train', 'jp-primary') : ''}
      </div>`;
    if (section === 'usage') {
      const kind = focus ?? usage(game, l).focus;
      return `${back(backTo === 'capacity' ? 'All lines' : 'Line')}
        ${capacityCard(game, l, kind, true)}
        <div id="jp-trial">${trialPanel(trialResult, kind, game)}</div>
        ${upgrade}
        ${btn('service:' + r.id + ':' + slot, icon('rail') + ' Manage this line', 'jp-flat')}`;
    }
    const guests = visitors(game, l);
    const faresPanel = [...l.fleet, ...guests.map((v) => v.train)].some((v) => !models[v.model].freight)
      ? `<div class="jp-caption">Ticket prices</div><div class="jp-actions">${fares.map((f, i) => btn('fare:' + i, f, i === l.fare ? 'jp-picked' : '')).join('')}</div>`
      : '';
    if (!t)
      return `${back('Map')}<h2>${title(r)}</h2><small class="jp-sub">${r.name} · ${r.km} km</small>
       ${guests.length ? cover(game, l) : '<div class="jp-guide">' + icon('tracks') + ' Idle track</div>'}
       ${guests.length > 1 ? visiting(game, l) : ''}
       ${capacityCard(game, l, null, false)}${upgrade}${faresPanel}
       ${btn('departures', icon('clock') + ' Preview 24 hours', 'jp-flat')}
       ${stations}${demand(r)}${demand(r, r.b)}`;
    return `<div class="jp-between">
      ${back(loopGuide ? 'Kansai loop' : backTo === 'fleet' ? 'My trains' : 'Map')}
      <span class="jp-pill">${r.km} km · ${game.limit(r)} km/h</span></div>
      ${selector(game, l, slot)}
      ${cover(game, l, slot)}
      ${section === 'line' && r.id === winterLine ? winterProgress(game) : ''}
      ${
        section === 'line' && [32, 33, 48].includes(r.id) && !game.byId.has(41)
          ? btn('scenic:seto', icon('camera') + ' Continue to Seto ' + icon('right'), 'jp-guide jp-reach')
          : ''
      }
      <div class="jp-actions jp-switcher">${['Line', 'Schedule', 'Stats'].map((name, i) => btn('page:' + i, name, ['line', 'schedule', 'performance'][i] === section ? 'jp-picked' : '')).join('')}</div>
      ${
        section === 'schedule'
          ? diagram(game, l, slot) + timetable(l, t, slot)
          : section === 'performance'
            ? linePerformance(l, t)
            : `${l.fleet.length > 1 ? diagram(game, l, slot) : ''}${capacityCard(game, l, +m.freight, false)}
      ${serviceButton(game, l, slot)}
      ${upgrade}
      ${t.next !== null ? '<p>' + models[t.next].title + ' takes over at the next stop.</p>' : ''}
      ${faresPanel}
      ${visiting(game, l)}
      ${!l.extended && r.platform < 105 ? btn('extend', 'Extend platforms · ¥25m + 1 rail', 'jp-flat', !game.creative && (game.s.cash < 25000 || game.s.rail < 1)) : ''}`
      }
      ${stations}`;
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

    return `<div class="jp-between"><h2>Company</h2>${btn('saves', icon('archive') + ' Saves', 'jp-link')}</div>
      <div class="jp-stats">${metric(signProfit(s.today.income - s.today.expenses), 'Today') + metric(game.count, 'Lines') + metric(moving.length, 'Running')}</div>
      <div class="jp-actions">${btn('busy', icon('chart') + ' Capacity', 'jp-primary') + btn('fleet', icon('rail') + ' My trains')}</div>
      ${industryLink(game)}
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
      <p>${game.s.won ? 'Day ' + game.s.won + ' · Keep building to open every line.' : 'Link all three stars to Tokyo and meet both transport goals. Take as long as you like.'}</p>
      <div class="jp-box">${game.targets.map(([name, value, max]) => pair(name, value >= max ? '✓' : max === 1 ? 'Not linked' : n(value) + ' / ' + n(max)) + bar(value, max)).join('')}</div>
      ${album(game)}
      ${leaderboard(game)}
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
        const q = game.quote(route, i, plan.slot, true),
          f = game.forecast(route, i, plan.slot);
        return [{ m, i, q, f }];
      })
      .sort((a, b) => b.f.profit - a.f.profit);
    dialog.innerHTML = `<div class="jp-between"><h2>${title(route)}</h2>${glyph('close', 'close', 'Close')}</div>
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

  function showFactory(family = -1) {
    const ranks = Object.keys(game.s.trials ?? {})
      .map(Number)
      .sort((a, b) => game.s.trials[a].best.elapsed - game.s.trials[b].best.elapsed);
    const cards =
      family === -2 ? ranks : [...models.keys()].filter((i) => family < 0 || family === models[i].family);
    const done = kindsTested(game);
    dialog.innerHTML = `<div class="jp-between"><h2>Train factory</h2>${glyph('close', 'close', 'Close')}</div>
    <div class="factory-progress"><span>18 km · Free tests</span><span>${done < 3 ? done + ' / 3 families · +3 rail' : icon('check') + ' ' + done + ' families tested'}</span></div>
    <div class="jp-filters">${[-1, ...(ranks.length ? [-2] : []), ...catalog.families.keys()].map((i) => btn('factoryType:' + i, i === -1 ? 'All trains' : i === -2 ? icon('clock') + ' Records' : catalog.families[i], family === i ? 'jp-picked' : '')).join('')}</div>
    <div class="jp-grid">${cards
      .map((i) => {
        const m = models[i],
          tested = game.s.trials?.[i];
        return `<div class="factory-item">${btn(
          'make:' + i,
          `${img(m)}<div class="jp-between"><b>${m.title}</b>${icon('right')}</div>
        <small>${capacity(m)} · ${m.speed} km/h · ${m.cars} cars</small>`,
          'jp-option',
        )}${tested ? btn('results:' + i, `<b>#${ranks.indexOf(i) + 1}   ${trialTime(tested.best.elapsed)}</b>Compare ${icon('chart')}`, 'jp-flat test-history') : ''}</div>`;
      })
      .join('')}</div>`;
    if (!dialog.open) dialog.showModal();
    dialog.querySelector('.jp-grid').scrollTop = 0;
    dialog.querySelector('.jp-picked')?.scrollIntoView({ block: 'nearest', inline: 'nearest' });
  }
  function testTrain(id, order) {
    if (!models[id]) return;
    if (dialog.open) dialog.close();
    save();
    enter('test', testTrip(models[id], id, order));
  }
  function scores(id, order, review = false, next) {
    results = scorecard(game, id, order, review);
    results?.addEventListener(
      'close',
      (e) => {
        if (e.currentTarget.returnValue === 'next') {
          if (review) testTrain(id, order);
          else {
            next();
            if (!order) showFactory();
          }
        }
      },
      { once: true },
    );
    return results;
  }

  function render() {
    const s = game.s,
      goal = game.rewards.find((v) => !v.done);
    const playing = edit || trialResult || section === 'departures' ? 0 : s.rate;
    root.toggleAttribute('data-stops', !!edit);
    update(
      $('jp-bank'),
      btn(
        'bank',
        `<span><small>Cash</small>${game.creative ? '∞' : money(s.cash)}</span><span><small>Rail</small>${rail(game.creative ? '∞' : s.rail)}</span>`,
      ),
    );
    update(
      $('jp-clock'),
      `<b>Day ${game.day}<small class="jp-time">${clockText(s.clock + fraction)}</small>${bar((s.clock % DAY) + fraction, DAY)}</b>` +
        rates
          .map((rate) =>
            btn(
              'speed:' + rate,
              rate ? rate + '×' : icon('pause'),
              playing === rate ? 'on' : '',
              false,
              rate ? 'Speed ' + rate : 'Pause',
            ),
          )
          .join('') +
        btn(
          'day',
          '+1<span> day</span>',
          'jp-skip-day',
          !!(edit || trialResult || section === 'departures'),
          'Run one full day',
        ),
    );
    update(
      $('jp-mission'),
      btn(
        goal && game.count === 1 ? 'expand' : 'goals',
        icon('star') +
          `<span><b>${goal?.title ?? (s.won ? 'Japan united!' : 'Unite Japan')}</b>
      <small>${goal ? '+' + money(goal.cash) + '   ·   +' + goal.rail + ' rail' : 'View records'}</small>${goal ? bar(goal.value, goal.max) : ''}</span>` +
          icon('right'),
      ),
    );
    update(
      $('jp-legend'),
      btn('layer', icon('people') + '<span>Demand</span>', layer === 'demand' ? 'on' : '', false, 'Demand') +
        btn('busy', icon('chart') + '<span>Capacity</span>', layer === 'load' ? 'on' : '', false, 'Capacity'),
    );
    $('jp-overview').querySelector('span').textContent = atlas.national ? 'My lines' : 'All Japan';
    const active =
      tab === 'Goals'
        ? 4
        : tab === 'Company' || section === 'works'
          ? 3
          : draft || section === 'build' || (route && !game.byId.has(route.id))
            ? 1
            : section === 'fleet'
              ? 2
              : 0;
    update(
      $('jp-tabs'),
      [
        ['map', 'map', 'Map'],
        ['expand', 'tracks', 'Build'],
        ['fleet', 'rail', 'Trains'],
        ['bank', 'building', 'Company'],
        ['goals', 'star', 'Goals'],
      ]
        .map(([cmd, key, label], i) => btn(cmd, icon(key) + label, active === i ? 'here' : ''))
        .join(''),
    );
    update(
      $('jp-scroll'),
      edit
        ? planner(game, edit)
        : draft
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
    update(
      $('jp-action'),
      edit ? commitButton(game, edit) : section === 'works' ? yards.footer() : purchase(),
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
    if (performance.now() < skipTap && target.closest('.jp-cover.is-compact')) return;
    const [cmd, arg, index, direction] = target.dataset.j.split(':'),
      i = Number(arg);
    const l = route && game.byId.get(route.id),
      t = l?.fleet[i];
    switch (cmd) {
      case 'challenge':
        if (!briefing.show(i, Number(index))) toast('No clear approach yet');
        return;
      case 'works':
        showWorks(arg);
        break;
      case 'freightLine': {
        const offer = freightOffer(game, i);
        if (offer) {
          pick(routes[i]);
          plan = offer;
        }
        break;
      }
      case 'compareMill':
      case 'compareProduct':
        yards.compare(cmd === 'compareMill');
        return;
      case 'yard':
        yards.tour();
        return;
      case 'scenic':
        trips.show(arg, Number(index), Number(direction));
        return;
      case 'saveUp':
        if (route && plan) budget.show(route, plan, game.quote(route, plan.model, plan.slot, true));
        return;
      case 'stops':
        beginService(l ?? game.byId.get(homeLine) ?? game.lines.at(-1), i);
        break;
      case 'reuse':
        beginService(game.byId.get(i), Number(index), Number(direction));
        break;
      case 'append':
        addStop(edit?.offers.find((o) => o.id === i));
        break;
      case 'undoStop':
      case 'redoStop':
        if (edit) {
          edit.index = Math.min(
            edit.history.length - 1,
            Math.max(0, edit.index + (cmd === 'undoStop' ? -1 : 1)),
          );
          updateEditor(game, edit);
          frameStops();
        }
        break;
      case 'trim':
        trimService(game, edit, !!i);
        frameStops();
        break;
      case 'runStops': {
        if (!edit) break;
        const { q, t: train, home, names } = edit;
        if (!game.routeTrain(home, train, q.ids, q.reverse)) break;
        edit = null;
        homeLine = home.id;
        atlas.focus({ path: q.ids.flatMap((id) => routes[id].path) });
        atlas.invalidate();
        if (q.works.length) atlas.built(routes[q.works.at(-1).id]);
        toast(
          train.change
            ? 'New stops scheduled'
            : names[0] + ' ↔ ' + names.at(-1) + ' · ' + names.length + ' stops',
        );
        top();
        break;
      }
      case 'cycle':
        turnLine(i);
        break;
      case 'build':
        list();
        sheet();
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
        journey = { from: arg || 'Tokyo', to: null, freight: false };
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
      case 'depart': {
        const train = game.byId.get(i)?.fleet[Number(index)];
        if (!train?.waiting) break;
        trialResult = null;
        waitingFor = train;
        game.s.rate = 4;
        toast('Running to ' + models[train.model].code + ' departure');
        break;
      }
      case 'departures': {
        stopWaiting();
        const current = predict(game, l);
        if (!current) {
          toast("Can't preview this service");
          break;
        }
        departures = { results: { current }, plan: 'current', group: 0 };
        section = 'departures';
        sheet('open');
        top();
        break;
      }
      case 'window':
        departures.group = i;
        break;
      case 'preview':
        if ((departures.results[arg] ??= predict(game, l, arg))) departures.plan = arg;
        else toast('Unable to preview this schedule');
        break;
      case 'edit':
        if (i !== route.id) pick({ home: i, slot: Number(index) });
        slot = Number(index);
        section = 'schedule';
        departures = null;
        render();
        $('jp-scroll').querySelector('.jp-switcher')?.scrollIntoView({ block: 'start' });
        break;
      case 'spacing':
        if (game.setFleetPattern(l, arg)) {
          if (section === 'departures') section = 'schedule';
          departures = null;
          trialResult = null;
          top();
          toast('Updated ' + l.fleet.length + ' train' + (l.fleet.length > 1 ? 's' : ''));
        }
        break;
      case 'signal':
        if (game.signal(l)) {
          toast('Signals ready · Room for ' + dispatch.limit(l) + ' trains');
          trialResult = null;
        }
        break;
      case 'priority':
        if (game.prioritize(l, i) && trialResult) {
          trialResult = null;
          top();
          toast('Dispatch priority saved');
        }
        break;
      case 'phase':
        game.setPhase(t, Number(index));
        break;
      case 'timing':
        if (trialResult) {
          trialResult = null;
          toast('Plan applied');
          top();
        }
        game.setPattern(t, Number(index));
        break;
      case 'upgrade':
        game.platform(city);
        break;
      case 'project':
        if (game.project(i) && trialResult) {
          trialResult = null;
          top();
          toast('Upgrade installed');
        }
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
      case 'trainworks':
        showFactory();
        return;
      case 'factoryType':
        showFactory(i);
        return;
      case 'results':
        scores(i, !!plan && !dialog.open, true);
        return;
      case 'prototype':
      case 'make': {
        const order = cmd === 'prototype';
        testTrain(order ? plan?.model : i, order);
        return;
      }
      case 'midori':
      case 'test':
        save();
        enter(cmd);
        return;

      case 'sheet':
        if (!suppress) sheet(root.dataset.sheet === 'open' ? 'half' : 'open');
        suppress = false;
        break;
      case 'leave':
        leave();
        break;
      case 'resume': {
        const saved = game.s.resume;
        resume.close();
        const t = game.byId.get(saved.home).fleet[saved.slot];
        return visit(t, saved.platform ? 'board' : saved.auto ? 'ride' : 'drive', saved);
      }
      case 'saves':
        archive.open();
        return;
      case 'back':
        goBack();
        break;
      case 'home':
      case 'map':
        list();
        atlas.home();
        sheet();
        break;
      case 'guide':
        list();
        loopGuide = true;
        atlas.focus(routes[28]);
        break;
      case 'speed':
        waitingFor = null;
        trialResult = null;
        if (section === 'departures') goBack();
        game.s.rate = i;
        break;
      case 'day': {
        stopWaiting();
        const before = game.s.cash,
          riders = game.s.riders,
          tonnes = game.s.tonnes;
        for (let k = 0; k < DAY; k++) {
          game.step();
          if (game.s.won && !winSeen) break;
        }
        const change = game.s.cash - before;
        const results = [
          game.s.riders > riders && n(game.s.riders - riders) + ' riders',
          game.s.tonnes > tonnes && n(game.s.tonnes - tonnes) + ' t',
          (change > 0 ? '+' : '') + money(change),
        ];
        if (!game.events.length) toast(results.filter(Boolean).join(' · '));
        events();
        break;
      }
      case 'in':
        atlas.zoom(1.6);
        break;
      case 'out':
        atlas.zoom(1 / 1.6);
        break;
      case 'fit':
        if (atlas.national) atlas.home();
        else atlas.focus(null);
        break;
      case 'layer': {
        const value = layer === 'demand' ? 'lines' : 'demand';
        if (section === 'capacity' || section === 'usage') list();
        mapLayer(value);
        break;
      }
      case 'busy':
        if (layer === 'load') list();
        else showCapacity();
        break;
      case 'fleet':
        list('Network', 'fleet');
        break;
      case 'expand':
        expand(arg);
        break;
      case 'start':
        starting = arg === 'Any' ? '' : arg;
        if (starting) atlas.station(starting);
        else atlas.home();
        break;
      case 'tab':
        list(['Network', 'Company', 'Goals'][i]);
        if (!i) atlas.home();
        break;
      case 'bank':
        list('Company');
        break;
      case 'slot':
        stopWaiting();
        slot = i;
        break;
      case 'page':
        section = ['line', 'schedule', 'performance'][i];
        if (section === 'schedule') {
          sheet('open');
          render();
          $('jp-scroll').querySelector('.jp-switcher')?.scrollIntoView({ block: 'nearest' });
        }
        break;
      case 'usage': {
        const current = section;
        pick(routes[i]);
        section = 'usage';
        if (current === 'capacity') backTo = current;
        mapLayer('load');
        top();
        break;
      }
      case 'measure':
        trialResult = null;
        focus = i;
        break;
      case 'trial':
        focus = focus ?? usage(game, l).focus;
        trialResult = trial(game, l, focus);
        if (!trialResult.length) {
          trialResult = null;
          toast('Unable to forecast this service');
          break;
        }
        render();
        document.getElementById('jp-trial')?.scrollIntoView({ block: 'start' });
        break;
      case 'compare':
        trialResult = null;
        costOpen = false;
        sheet('open');
        plan = { slot: i, model: Number(index) };
        top();
        break;
      case 'addPlatform':
        if (game.platform(arg)) {
          toast(arg + ' platform opened');
          trialResult = null;
          top();
        }
        break;
      case 'service':
        mapLayer('lines');
        pick({ home: i, slot: Number(index) });
        break;
      case 'cargo':
        changeTrain(1, i);
        break;
      case 'prev':
      case 'next':
        changeTrain(cmd === 'prev' ? -1 : 1);
        break;
      case 'cost':
        costOpen = !costOpen;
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
        if (draft ? game.construct(draft, plan.model) : game.order(route.id, plan.model, plan.slot, true)) {
          if (draft) {
            draft = null;
            atlas.sketch(null);
            route = routes[route.id];
            atlas.focus(route);
          }
          toast(
            l?.fleet[plan.slot]?.next != null
              ? 'Exchange booked'
              : l?.fleet[plan.slot]?.waiting
                ? models[plan.model].code + ' added to the timetable'
                : title(route) + ' is running',
          );
          slot = plan.slot;
          homeLine = route.id;
          plan = null;
          trialResult = null;
          sheet();
          section = 'line';
          mapLayer('lines');
          atlas.built(route);
          atlas.invalidate();
          atlas.focus(route);
          $('jp-scroll').scrollTop = 0;
        }
        break;
      case 'cancel':
        plan = null;
        top();
        break;
      case 'plan':
        stopWaiting();
        sheet('open');
        costOpen = false;
        trialResult = null;
        start(i);
        $('jp-scroll').scrollTop = 0;
        break;
      case 'fare':
        if (trialResult) {
          trialResult = null;
          toast('Plan applied');
          top();
        }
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
        trialResult = null;
        return visit(index === undefined ? t : game.byId.get(Number(index))?.fleet[i], cmd);
    }
    events();
    save();
    render();
  });
  function visit(t, mode, resuming = null) {
    if (!t || t.waiting) return;
    if (mode === 'board' && !dispatch.canBoard(game, t)) {
      toast('An arriving train needs the platform. Choose Ride to join this service.');
      return;
    }
    waitingFor = null;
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
    const line = game.lines.find((l) => l.fleet.includes(t));
    if (!line) return;
    if (mode !== 'board' && !resuming) {
      // Board the train where its marker is. The live signal, which uses
      // committed movements only, always has the final say.
      const at = dispatch.positions(game, fraction, t.edge).get(t);
      const ahead = dispatch.ahead(game, t);
      const position = Math.min(0.999999, at, ahead ? ahead.limit / (1000 * r.km) : 1);
      if (position > dispatch.progress(t)) t.precise = position;
    }
    delete t.handover;
    game.s.resume = {
      home: line.id,
      slot: line.fleet.indexOf(t),
      view: resuming?.view ?? (mode === 'drive' ? 1 : mode === 'ride' ? 2 : 0),
      platform: mode === 'board',
      auto: mode === 'ride',
      approach: resuming?.approach,
      sky: resuming?.sky ?? 0,
      landmark: resuming?.landmark,
      yard: resuming?.yard,
      place: resuming?.place,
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
      service: r.name,
      approach: resuming?.approach,
      code: m.code,
      seed: r.id + 1,
      wetland: r.id === winterLine,
      track: t.track,
      tracks: dispatch.tracks(game.byId.get(r.id)),
      clearTo: dispatch.ahead(game, t)?.limit,
      profile: profile(r, t.reverse),
      path: r.path,
      start: size(origin),
      end: size(destination),
      platform: mode === 'board',
      industry: [origin, destination].map((name) => industrialLevel(game.s.towns[name])),
      works: [origin, destination].map((name) => game.s.works?.[name]?.level ?? 0),
      mills: [origin, destination].map((name) => game.s.works?.[name]),
      crowd: m.freight ? 0 : t.load,
      sky: game.s.resume.sky,
      yard: resuming?.yard,
      lookout: resuming?.yard
        ? [10, 9, 14, -0.82, -0.092, 65]
        : pose(resuming?.landmark, t.reverse, innerWidth / innerHeight),
      place: game.s.resume.place,
      view: resuming?.view,
      resumeSpeed: t.speed,
      progress: mode === 'board' ? 0 : (t.precise ?? t.ticks / t.duration),
      manifest: t.load + (m.freight ? ' t' : ' riders'),
      done: false,
    });
  }
  function tick(dt, shift, state) {
    if (
      dialog.open ||
      briefing.open ||
      archive.active ||
      resume.open ||
      trips.active ||
      yards.active ||
      budget.active
    )
      return;
    if (shift) {
      const t = shift.t;
      if (!shift.done) {
        const riding = game.s.resume;
        if (riding) {
          delete riding.landmark;
          if (state.position > 0 || state.view !== 6) delete riding.yard;
          // Automatic braking disengages at the terminal. Carry the player's
          // choice into the next leg before the controller resets itself.
          if (state.position < shift.km * 1000 - 2 || state.speed >= 0.05) riding.auto = state.auto;
          riding.view = state.view;
          riding.platform = !state.onboard;
          riding.sky = shift.sky;
          if (state.seatCar >= 0) {
            if (riding.place?.[0] !== state.seatCar || riding.place?.[1] !== state.seatIndex)
              riding.place = [state.seatCar, state.seatIndex];
          } else delete riding.place;
        }
        t.precise = Math.min(0.99999, state.position / (shift.km * 1000));
        t.ticks = Math.floor(t.precise * t.duration);
        t.speed = state.speed;
        game.record('speed', Math.round(state.speed), t);
      }
      if (shift.done && shift.pass && state.onboard) {
        shift.pass.view = state.view;
        if (state.seatCar >= 0) shift.pass.place = [state.seatCar, state.seatIndex];
      }
      // Scale other services to the same clock as the physical trip.
      if (!shift.done)
        fraction +=
          (dt * state.timeScale * t.duration * Math.min(shift.limit, models[t.model].speed)) /
          (3600 * shift.km);
    } else if (!edit && !trialResult && section !== 'departures') {
      // At 1× a twelve-minute slot takes four real seconds. Seeking a
      // specific departure is an explicit shortcut and stops on that tick.
      fraction += dt * (waitingFor ? 22 : game.s.rate / 4);
    }
    while (fraction >= 1) {
      game.step(shift?.t);
      fraction--;
      if (waitingFor && !waitingFor.waiting) {
        game.s.rate = 0;
        fraction = 0;
        toast(models[waitingFor.model].code + ' is ready · Choose Drive or Ride');
        waitingFor = null;
        refresh = 0;
        save();
      }
    }
    if (shift) {
      // Stop authority uses committed moves. The display can interpolate
      // between them, but the cab never relies on a forecast to proceed.
      shift.millLit = shift.mills.map((w) => w && !idle(game, w));
      const ahead = shift.done ? null : dispatch.ahead(game, shift.t);
      shift.clearTo = ahead?.limit;
      shift.leader = ahead ? models[ahead.train.model].code : null;
      const near = [];
      const sample = dispatch.positions(game, fraction, shift.edge, shift.t);
      for (const line of game.lines)
        for (const train of line.fleet) {
          if (train === shift.t || train.edge !== shift.edge || train.waiting) continue;
          const reverse = train.reverse !== shift.reverse;
          const fractionDone = sample.get(train);
          const metres = (reverse ? 1 - fractionDone : fractionDone) * shift.km * 1000;
          const distance = Math.abs(metres - state.position);
          if (distance > 940) continue;
          const speed = train.restricted ? 0 : Math.min(models[train.model].speed, shift.limit) / 3.6;
          near.push({
            distance,
            load: train.load,
            info: [train.model, metres, reverse, speed, train.track !== shift.track],
          });
        }
      if (near.length > 3) near.sort((a, b) => a.distance - b.distance);
      shift.passing = near.slice(0, 3).map((v) => v.info);
      shift.loads = near.slice(0, 3).map((v) => v.load);
    }
    if (!shift) {
      events();
      const active = route && game.byId.get(route.id)?.fleet[slot];
      const via =
        journey && (journey.freight ? game.shipments : game.trips).get(journey.from)?.get(journey.to);
      const positions = atlas.draw(
        draft ? null : route,
        fraction,
        section === 'works' ? (yards.name ?? null) : city,
        section === 'works'
          ? yards.routes
          : edit
            ? edit.q.ids
            : via
              ? via.legs.map((v) => v.id)
              : loopGuide
                ? kansai
                : (active && journeys(active)?.map((leg) => leg.id)) || [],
        edit ? 'stops' : draft ? 'draw' : journey ? 'journey' : section === 'build' ? 'build' : 'map',
        slot,
        edit,
      );
      if ((refresh -= dt) <= 0) {
        render();
        refresh = 0.35;
      }
      if (positions)
        for (const marker of $('jp-scroll').querySelectorAll('[data-motion]')) {
          const [home, index, reverse] = marker.dataset.motion.split(':').map(Number);
          const train = game.byId.get(home)?.fleet[index];
          if (train && +train.reverse === reverse && positions.has(train))
            marker.style.setProperty('--progress', positions.get(train) * 100 + '%');
        }
    }
    if ((saveTime += dt) >= 3) {
      save();
      saveTime = 0;
    }
  }
  function deliver(shift) {
    if (shift.done) return;
    shift.pass = game.s.resume;
    leave();
    game.arrive(shift.t);
    const next = routes[shift.t.edge];
    shift.onward = shift.t.reverse ? next.a : next.b;
    shift.done = true;
    save();
  }
  // A requested connection waits for the real train's block, timetable
  // and servicing slot. Never invent a second vehicle or reset its load.
  function continueRide(shift, release) {
    const t = shift.t;
    if (!shift.done) return;
    for (let k = 0; t.waiting && k < DAY * 2; k++) game.step();
    if (t.waiting) {
      save();
      notice('Still waiting for a clear track');
      return;
    }
    const last = shift.pass ?? {};
    const view = last.view === 0 ? 2 : last.view;
    const same = models[t.model].code === shift.code;
    release();
    visit(t, last.auto ? 'ride' : 'drive', {
      view,
      sky: shift.sky,
      place: same && view === 2 ? last.place : undefined,
    });
  }
  function show() {
    root.hidden = false;
    events();
    render();
    atlas.invalidate();
    resumeCard();
  }
  return {
    leave,
    scores,
    mark(shift, q) {
      return rateStop(game, shift.t, q);
    },
    accept(shift, state) {
      const result = acceptStop(game, shift.t, state.stop);
      if (result.improved)
        game.events.push(
          result.station +
            ' · ' +
            result.stars +
            ' stars' +
            (result.cash ? ' · +' + money(result.cash) : '') +
            (result.rail ? ' · +1 rail' : ''),
        );
      delete game.s.resume.approach;
      delete shift.approach;
      tick(0, shift, { ...state, auto: true });
      if (state.position >= shift.km * 1000 - 2 && state.speed === 0) deliver(shift);
      else save();
    },
    finishTest(run, trial) {
      if (finishTrial(game, run.t.model, trial)) save();
      else notice('Could not save this test');
    },
    postcard(shift, thumb) {
      if (!shift || shift.factory || shift.done) return;
      const result = stamp(game, shift.t, shift.sky, thumb);
      if (result) {
        save();
        return result.spot.name + (result.first ? ' · +1 rail' : ' · Postcard updated');
      }
    },
    tick,
    visit,
    save,
    show,
    deliver,
    continueRide,
    shortcut(code) {
      if (
        dialog.open ||
        results?.open ||
        briefing.open ||
        archive.active ||
        resume.open ||
        trips.active ||
        yards.active ||
        budget.active
      )
        return;
      waitingFor = null;
      if (code === 'Escape') {
        if (route || city) goBack();
        else {
          list();
          atlas.home();
        }
      } else if (code === 'Space') game.s.rate = game.s.rate ? 0 : 1;
      else if (/^Digit[123]$/.test(code)) game.s.rate = rates[+code.at(-1)];
      else return;
      save();
      render();
    },
  };
}
