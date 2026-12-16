import {
  Rides,
  fare,
  firstPrice,
  firstTrain,
  passiveLimit,
  rideKm,
  endpoints,
  trainPrice,
  trackPrice,
  titleOf,
} from './rides.js';
import { rideMap } from './ride-map.js';
import { testTrip } from './production.js';
import { routes } from './routes.js';
import { icon } from './hud.js';
import { file } from './files.js';
import { rideSlot, saveMenu } from './saves.js';
import { stationNames } from './wayfinding.js';

const $ = (id) => document.getElementById(id);
const button = (name, label, cls = '', aria = '', disabled = false) =>
  `<button data-ride="${name}" class="${cls}" ${aria ? 'aria-label="' + aria + '"' : ''} ${disabled ? 'disabled' : ''}>${label}</button>`;
export const yen = (n) => '¥' + n.toLocaleString('en-US');
const coin = '<i class="rr-coin" aria-hidden="true">¥</i>';
const photo = (m, to, thumbnail = false) => {
  const local = m.code === firstTrain;
  const source = local
    ? 'Art/Spots/shonan-' + (to === 'Tokyo' ? 'tokyo' : 'yokohama') + '.jpg'
    : 'Art/Fleet/' + m.code + '.jpg';
  return `<img draggable="false" ${thumbnail ? 'loading="lazy" decoding="async"' : ''} class="${local ? 'rr-shonan' : ''}" alt="${titleOf(m)}" src="${file(source)}">`;
};
const arrow = icon('right'),
  check = icon('check');
const close = button('close', icon('close'), 'rr-square', 'Close');
const earn = () => button('earn', icon('cab') + 'Drive to earn ' + yen(fare), 'rr-primary');
const count = (k, item) => k + ' ' + item + (k === 1 ? '' : 's');
const lineLabel = (a, b) => `<span class="rr-pair"><b>${a}</b>${arrow}<b>${b}</b></span>`;
export function savings(cash, price = firstPrice) {
  const segments = Array.from({ length: Math.ceil(price / fare) }, (_, i) => {
    const pct = Math.min(100, Math.max(0, ((cash - i * fare) / fare) * 100));
    return `<span class="rr-meter"><i style="width:${pct}%"></i></span>`;
  });
  return `<div class="rr-saving"><div><span>${cash >= price ? 'Ready to buy' : 'Next train'}</span><b>${yen(Math.min(cash, price))} / ${yen(price)}</b></div><div class="rr-steps">${segments.join('')}</div></div>`;
}
export function createJourneys(catalog, enter, notice, sound, loadEngine, inverted) {
  const book = new Rides(catalog.models),
    root = $('rides');
  root.innerHTML = `<div id="rr-head">
    <div id="rr-mark"><div class="brand">${document.querySelector('#ui .brand').innerHTML}</div>
    <div id="rr-alert" role="status" hidden></div></div>
    <nav id="rr-tools" aria-label="Railway tools" hidden>
      ${button('tracks', icon('tracks') + 'Build', 'rr-build')}
      ${button('trains', icon('rail') + 'Train shop')}
    </nav>
    <div id="rr-total"></div>
    <button id="rr-cash" data-ride="money" aria-label="Your money">${coin}<b></b><i></i></button>
    <button id="jp-saves" data-ride="settings" class="rr-square" aria-label="Settings">${icon('settings')}</button>
    </div>
    <section id="rr-atlas" aria-label="Railway map"><canvas id="rr-map" aria-label="Map of your tracks in Japan"></canvas>
      <div id="rr-zoom">${button('focus', icon('focus'), 'rr-square', 'Fit map') + button('zoom', icon('plus'), 'rr-square', 'Zoom in') + button('unzoom', icon('minus'), 'rr-square', 'Zoom out')}</div>
    </section>
    <section id="rr-panel" aria-label="Your railway"><div id="rr-main"></div><div id="rr-actions"></div></section>
    <dialog id="rr-modal" aria-label="Train station"></dialog>`;
  const slot = rideSlot(book, notice),
    slots = [];
  slots[2] = slot;
  let tab = 'ride',
    origin = null,
    preview = null,
    highlighted = null,
    delivery = false,
    all = false,
    filter = 0,
    messageTimer,
    sinceSave = 0;
  const modal = $('rr-modal'),
    panel = $('rr-main'),
    actions = $('rr-actions');
  const archive = saveMenu(
    root,
    slots,
    (restored) => {
      if (!restored) return new Rides(catalog.models).save();
      tab = 'ride';
      all = false;
      preview = null;
      show();
    },
    2,
  );
  const map = rideMap($('rr-map'), book, (id, station) => {
    if (!book.shops || tab === 'build') return;
    if (tab === 'lines') return highlight(id, true);
    if (tab === 'destination') {
      const stop = station ?? book.departures(origin).find((d) => d.id === id)?.to;
      if (stop && stop !== origin) chooseDestination(stop, true);
      return;
    }
    if (station) return chooseOrigin(station, true);
    if (tab === 'start') return;
    if (book.chooseLine(id)) screen('ride', true);
  });
  const save = () => slot.write();
  const balance = () => (book.unlimited ? '∞' : yen(book.s.cash));
  const motion = () => !matchMedia('(prefers-reduced-motion: reduce)').matches;
  function toast(text, ico) {
    const alert = $('rr-alert');
    alert.innerHTML = ico;
    alert.append(text);
    alert.hidden = false;
    clearTimeout(messageTimer);
    messageTimer = setTimeout(() => (alert.hidden = true), 2800);
  }
  function updateWallet() {
    const s = book.s,
      wallet = $('rr-cash');
    wallet.querySelector('b').textContent = balance();
    wallet.querySelector('i:last-child').style.width =
      (book.unlimited ? 0 : (s.passive / passiveLimit) * 100) + '%';
    wallet.setAttribute(
      'aria-label',
      book.unlimited
        ? 'Unlimited money'
        : 'Your money, ' + yen(s.cash) + '. Station income ' + yen(s.passive) + ' of ' + yen(passiveLimit),
    );
    $('rr-total').innerHTML = book.shops
      ? icon('rail') +
        count(s.trains.length, 'train') +
        icon('building') +
        count(book.stations.size, 'station')
      : '';
  }
  function collect() {
    const amount = book.collect();
    if (!amount) return;
    save();
    if (!root.hidden) {
      updateWallet();
      if (motion())
        $('rr-cash').animate([{ background: '#bc8c33' }, { background: '#ffffff10' }], { duration: 780 });
      if (amount > 1) toast('+' + yen(amount), coin);
      const progress = panel.querySelector('.rr-saving');
      if (progress) progress.outerHTML = savings(book.s.cash);
      if (tab === 'build') footer();
      if (modal.open && modal.dataset.view === 'money') money();
      else if (modal.open && modal.dataset.view === 'train') trainDetail(modal.dataset.code);
      else if (modal.open && modal.dataset.view === 'trains')
        modal.querySelector('.rr-shelf-head span').innerHTML = coin + balance();
    }
  }
  function windowOf(view, title, html) {
    modal.dataset.view = view;
    modal.innerHTML = `<div class="rr-heading"><h2>${title}</h2>${close}</div>${html}`;
    modal.setAttribute('aria-label', title);
    if (!modal.open) modal.showModal();
  }
  function money() {
    const { cash, passive } = book.s;
    windowOf(
      'money',
      book.unlimited ? 'Earned money' : 'Your money',
      `<div class="rr-center"><strong>${coin} ${yen(cash)}</strong>
      <div class="rr-pay"><b>${icon('ticket')} Finish a ride</b><b>+${yen(fare)}</b></div>
      <div class="rr-pay"><b>${icon('clock')} Station income</b><b>+¥1 / min</b></div>
      <span class="rr-meter"><i style="width:${passive}%"></i></span>
      <small>${yen(passive)} / ${yen(passiveLimit)} collected</small>
      <p>${book.unlimited ? 'Unlimited money is on. You keep your earnings.' : passive === passiveLimit ? 'Full! Finish a ride to earn more.' : 'Your station pays up to ¥100 between rides, even while you’re away.'}</p>
      ${earn()}</div>`,
    );
  }
  function settings() {
    windowOf(
      'settings',
      'Settings',
      `<div class="rr-list">
      ${button('sound', icon(sound.muted ? 'mute' : 'sound') + ' Sound <b>' + (sound.muted ? 'Off' : 'On') + '</b>')}
      <button data-ride="unlimited" role="switch" aria-checked="${book.unlimited}" aria-label="Unlimited money">${coin} Unlimited money <b>${book.unlimited ? 'On' : 'Off'}</b></button>
      ${button('saves', icon('archive') + ' Saved games ' + arrow)}
      ${button('advanced', icon('settings') + ' Advanced ' + arrow)}
    </div>`,
    );
  }
  function advanced() {
    windowOf(
      'advanced',
      'Advanced',
      `<div class="rr-list">
      ${button('length', icon('route') + ' Ride length <b>' + (book.s.full ? 'Full' : 'Short') + '</b>')}
      <p>${book.s.full ? 'Use the full route for your next ride.' : 'Short rides bring stations closer together.'} Rides in progress keep their length.</p>
      ${button('tycoon', icon('building') + ' Railway Tycoon ' + arrow)}
      <p>Open the company game. It has its own saved railway.</p>
      ${button('attribution', icon('route') + ' Map credits ' + arrow)}
      ${button('settings', icon('left') + ' Back')}</div>`,
    );
  }
  const sections = ['All trains', 'Mine', ...catalog.families];
  const seeModel = (m, large = false) =>
    button(
      'look:' + m.code,
      (large ? photo(m) : '') + `<span>${icon('orbit')} ${large ? 'View in 3D' : '3D'}</span>`,
      large ? 'rr-show-photo' : 'rr-peek',
      'View ' + titleOf(m) + ' in 3D',
    );
  // A bookmark opens the viewer even during the first round trip.
  // Only the gallery or a catalogue code can be addressed. No purchase, routing or
  // playback commands are accepted through the URL.
  const modelHash = (code) => '#train=' + code;
  function bookmark(hash) {
    try {
      const next = new URL(location.href);
      next.hash = hash;
      history.replaceState(history.state, '', next);
    } catch {
      // Reading local files and some installed apps can restrict history.
    }
  }
  const galleryOpen = () => modal.open && modal.dataset.view === 'gallery';
  async function openGallery() {
    windowOf('gallery', '3D train gallery', '<progress aria-label="Opening train gallery"></progress>');
    const pending = modal.querySelector('progress');
    modal.addEventListener(
      'close',
      () => {
        if (location.hash === '#trains') bookmark('');
        // Release the thumbnails and the gallery controls once back on the map.
        if (!modal.open && modal.dataset.view === 'gallery') modal.replaceChildren();
      },
      { once: true },
    );
    try {
      const { trainGallery } = await import('./train-gallery.js');
      if (galleryOpen() && pending.isConnected) trainGallery(pending, catalog, { icon, titleOf });
    } catch (error) {
      if (!galleryOpen() || !pending.isConnected) return;
      console.warn('Train gallery unavailable', error);
      pending.outerHTML = '<p>Couldn’t load the train photos. Try again when you’re online.</p>';
    }
  }
  function previewLink() {
    if (root.hidden || root.inert || (modal.open && !galleryOpen()) || archive.active) return false;
    const current = $('rr-exhibit');
    if (current) {
      if (current.dataset.bookmark !== location.hash) current.close();
      return true;
    }
    if (location.hash === '#trains') {
      if (!galleryOpen()) openGallery();
      return true;
    }
    const code = /^#train=([A-Za-z0-9]+)$/.exec(location.hash)?.[1];
    if (!code || !book.byCode.has(code)) {
      if (galleryOpen()) modal.close();
      return false;
    }
    inspect(code);
    return true;
  }
  async function inspect(code) {
    const model = book.byCode.get(code);
    if (!model || $('rr-exhibit')) return;
    // A second dialog leaves focus, scroll position and the buy action on
    // the original train. No money or ownership changes on this path.
    const viewer = document.createElement('dialog');
    viewer.id = 'rr-exhibit';
    const hash = modelHash(code);
    if (!location.hash && /^https?:$/.test(location.protocol)) bookmark(hash);
    viewer.dataset.bookmark = location.hash;
    viewer.setAttribute('aria-label', titleOf(model) + ' in 3D');
    viewer.innerHTML = `<div class="rr-display-load" role="status">${photo(model)}
      <strong>${titleOf(model)}</strong><progress aria-label="Opening 3D view"></progress></div>
      <button data-model="close" aria-label="Close 3D view" autofocus>${icon('close')}</button>`;
    root.append(viewer);
    let release;
    viewer.onclick = (e) => {
      if (e.target === viewer || e.target.closest('[data-model="close"]')) viewer.close();
    };
    viewer.onclose = () => {
      release?.();
      viewer.remove();
      if (location.hash === hash) {
        // A card creates one real history step. Back and the viewer's
        // close button both return to the same filtered, scrolled shelf.
        if (galleryOpen()) history.back();
        else bookmark('');
      } else if (location.hash !== viewer.dataset.bookmark) previewLink();
    };
    viewer.showModal();
    try {
      const [{ showroom }, core] = await Promise.all([import('./showroom.js'), loadEngine()]);
      if (viewer.open)
        release = showroom(
          viewer,
          core,
          catalog.models,
          model,
          { stops: endpoints(book.line), km: rideKm(book.line.id, { full: true }) },
          icon,
          titleOf,
          inverted(),
          sound.effect,
        );
    } catch (error) {
      if (!viewer.open) return;
      console.warn('3D train preview unavailable', error);
      viewer.querySelector('.rr-display-load').innerHTML =
        photo(model) + '<strong>3D view unavailable. Try again later.</strong>';
    }
  }
  let galleryScroll = 0;
  function trainStore(picking = false) {
    const models = catalog.models;
    const order = ['N700S', 'C11', 'EF210', 'E235', '923', 'E5', 'Rapit', 'E6', 'D51'];
    const owned = book.s.trains;
    const rank = (m) =>
      owned.includes(m.code)
        ? owned.indexOf(m.code) - models.length
        : order.includes(m.code)
          ? order.indexOf(m.code)
          : order.length + models.indexOf(m);
    const list = models
      .filter((m) => filter === 0 || (filter === 1 ? owned.includes(m.code) : m.family === filter - 2))
      .sort((a, b) => rank(a) - rank(b));
    windowOf(
      'trains',
      picking ? 'Choose your train' : 'Train shop',
      `<div class="rr-shelf-head">${
        picking
          ? lineLabel(...endpoints(book.line))
          : `<span>${coin} ${balance()}</span>
      <select aria-label="Train group">${sections.map((v, i) => `<option value="${i}" ${i === filter ? 'selected' : ''}>${v}</option>`).join('')}</select>`
      }</div>
      <div class="rr-shelf">${list
        .map((m) => {
          const mine = owned.includes(m.code),
            selected = m.code === book.model.code,
            rating = `<span class="rr-rating">${m.speed} km/h</span>`;
          const action = picking
            ? rating + (selected ? check : arrow)
            : mine
              ? check + (selected ? ' Selected' : ' Use train')
              : coin + yen(trainPrice(m)) + rating;
          const card = button(
            'train:' + m.code,
            photo(m, picking ? endpoints(book.line)[1] : null, true) +
              (m.rideCars > m.cars ? `<span class="rr-cars">${m.rideCars} cars</span>` : '') +
              `<strong>${titleOf(m)}</strong><small>${action}</small>`,
            'rr-model' + (selected ? ' chosen' : mine ? ' owned' : ''),
            (picking || mine ? 'Choose ' : 'View ') +
              titleOf(m) +
              ', ' +
              m.speed +
              ' km/h' +
              (m.rideCars > m.cars ? ', ' + m.rideCars + ' cars' : '') +
              (mine ? (selected ? ', selected' : '') : ', ' + yen(trainPrice(m))),
          );
          return picking ? card : `<div class="rr-shop-card">${card}${seeModel(m)}</div>`;
        })
        .join(
          '',
        )}</div>${picking && owned.length === 1 ? button('browse', icon('rail') + 'Train shop', 'rr-more') : ''}`,
    );
    const shelf = modal.querySelector('.rr-shelf');
    shelf.scrollTop = galleryScroll;
    if (picking) {
      modal.dataset.view = 'pickTrain';
      return;
    }
    modal.querySelector('select').onchange = (e) => {
      filter = Number(e.target.value);
      galleryScroll = 0;
      trainStore();
    };
  }
  function trainDetail(code) {
    const m = book.byCode.get(code),
      cost = trainPrice(m);
    const enough = book.canPay(cost);
    windowOf(
      'train',
      titleOf(m),
      `<div class="rr-detail">${seeModel(m, true)}
      <div class="rr-pay"><b>${catalog.families[m.family]}</b><b>${m.rideCars} cars</b><b>${m.speed} km/h</b></div>
      <div class="rr-pay"><b>${coin} ${yen(cost)}</b><b>${book.unlimited ? 'Unlimited money' : enough ? 'After buying ' + yen(book.s.cash - cost) : yen(cost - book.s.cash) + ' to go'}</b></div>
      <span class="rr-meter"><i style="width:${book.unlimited ? 100 : Math.min(100, (100 * book.s.cash) / cost)}%"></i></span>
      ${enough ? button('buy:' + code, icon('rail') + (book.unlimited ? ' Add train' : ' Buy train · ' + yen(cost)), 'rr-primary') : earn()}
      ${button('shelf', icon('left') + ' All trains', 'rr-muted')}</div>`,
    );
    modal.dataset.code = code;
  }
  function row(id, build = false) {
    const r = routes[id],
      l = book.s.lines.find((l) => l.id === id);
    const [a, b] = l
      ? endpoints(l)
      : book.stations.has(r.b) && !book.stations.has(r.a)
        ? [r.b, r.a]
        : [r.a, r.b];
    const chosen = build ? id === preview : id === highlighted;
    return button(
      (build ? 'preview:' : 'route:') + id,
      `<span>${lineLabel(a, b)}<small>${r.km} km · ${l?.trip ? 'Continue ride' : r.name}</small></span>
      ${build ? '<strong>' + yen(trackPrice(r)) + '</strong>' : '<i class="rr-radio">' + check + '</i>'}`,
      'rr-row' + (chosen ? ' current' : ''),
    );
  }
  function pageTitle(title) {
    return `<div class="rr-heading"><h2>${title}</h2>${button('home', icon('close'), 'rr-square', 'Back to ride')}</div>`;
  }
  function chooseOrigin(name, keep = false) {
    if (!book.stations.has(name)) return;
    origin = name;
    screen('destination', keep);
  }
  function chooseDestination(name, keep = false) {
    if (!book.chooseJourney(origin, name)) return;
    screen('ride', keep);
    driveMap('mine');
  }
  // Browsing the list must never change the active ticket or a saved trip.
  function highlight(id, fromMap = false) {
    if (!book.s.lines.some((l) => l.id === id)) return;
    highlighted = id;
    for (const el of panel.querySelectorAll('.rr-row')) {
      const active = el.dataset.ride === 'route:' + id;
      el.classList.toggle('current', active);
      el.setAttribute('aria-pressed', String(active));
      if (active && fromMap) el.scrollIntoView({ block: 'nearest' });
    }
    if (!fromMap) all = false;
    map.show(id, all, fromMap);
  }
  function cycle(direction) {
    const { lines, route } = book.s;
    if (lines.length < 2) return;
    const next = (lines.findIndex((l) => l.id === route) + direction + lines.length) % lines.length;
    const focus = document.activeElement?.closest('.rr-routes button')?.dataset.ride;
    book.chooseLine(lines[next].id);
    screen('ride');
    if (focus) panel.querySelector(`[data-ride="${focus}"]`)?.focus({ preventScroll: true });
  }
  function routeChooser() {
    const { lines, route } = book.s;
    if (lines.length < 2) return '';
    const current = lines.findIndex((l) => l.id === route) + 1;
    return `<nav class="rr-routes" aria-label="Your routes">
      ${button('prevRoute', icon('left'), 'rr-square', 'Previous route')}
      ${button('lines', icon('route') + 'My routes <span>' + current + ' / ' + lines.length + '</span>')}
      ${button('nextRoute', arrow, 'rr-square', 'Next route')}
    </nav>`;
  }
  function stations() {
    const first = tab === 'start';
    const choices = first ? [...book.stations].map((name) => ({ to: name })) : book.departures(origin);
    return (
      pageTitle(first ? 'Start' : 'From ' + origin) +
      '<div class="rr-scroll">' +
      choices
        .map(({ id, to, trip }) => {
          const detail = first
            ? count(book.departures(to).length, 'destination')
            : trip
              ? 'Continue ride'
              : routes[id].km + ' km';
          return button(
            (first ? 'from:' : 'to:') + to,
            `<i class="rr-dot"></i><span><b>${to}</b> <small>${stationNames[to]}</small></span><small>${detail}</small>${arrow}`,
            'rr-row rr-place',
          );
        })
        .join('') +
      '</div>'
    );
  }
  function home() {
    const l = book.line,
      [from, to] = endpoints(l),
      t = book.model;
    const img = photo(t, to) + `<b>${titleOf(t)}</b>`;
    const start = !book.unlimited && book.s.lines.length === 1 && book.s.trains.length === 1;
    const city = (action, label, name) =>
      button(
        action,
        `<span><small>${label}</small><b>${name}</b></span>${icon('down')}`,
        'rr-city',
        label + ' ' + name,
      );
    if (book.shops)
      return `${routeChooser()}<div class="rr-ticket rr-book">
      <div class="rr-stations" aria-live="polite" aria-atomic="true">${city('start', 'Start', from)}${city('destination', 'Destination', to)}</div>
      ${button('mine', img + '<span class="rr-change">' + icon('return') + 'Change train</span>', 'rr-portrait', 'Change train, ' + titleOf(t))}
      ${l.trip ? `<span class="rr-meter"><i style="width:${l.trip.position / rideKm(l.id, l.trip) / 10}%"></i></span>` : ''}
      ${start ? savings(book.s.cash) : ''}
    </div>`;
    return `<div class="rr-ticket">
      <div class="rr-heading"><span>${icon('ticket')} ${l.trip ? 'Continue ride' : l.rides === 0 ? 'First ride' : 'Next ride'}</span><strong>+${yen(fare)}</strong></div>
      <div class="rr-portrait">${img}</div>
      <div class="rr-stations">
        <div><small>${stationNames[from]}</small><b>${from}</b></div>
        <i>${arrow}</i>
        <div><small>${stationNames[to]}</small><b>${to}</b></div>
      </div>
      ${l.trip ? `<span class="rr-meter"><i style="width:${l.trip.position / rideKm(l.id, l.trip) / 10}%"></i></span>` : ''}
      ${start ? savings(book.s.cash) : ''}
    </div>`;
  }
  function footer() {
    const s = book.s;
    if (tab === 'build') {
      const r = routes[preview],
        price = trackPrice(r),
        afford = book.canPay(price);
      const label =
        book.stations.has(r.a) && book.stations.has(r.b) ? 'Build track' : 'Build track & station';
      actions.innerHTML =
        `<div class="rr-pay"><b>${r.a} – ${r.b}</b><b>${afford ? yen(price) : yen(price - s.cash) + ' to go'}</b></div>` +
        (afford ? button('build:' + preview, icon('tracks') + label, 'rr-primary rr-build') : earn());
      return;
    }
    if (tab === 'lines') {
      actions.innerHTML = button('selectRoute', check + 'Select route', 'rr-primary');
      return;
    }
    if (tab === 'start' || tab === 'destination') {
      actions.innerHTML =
        tab === 'destination' ? button('start', icon('left') + 'Change start', 'rr-muted') : '';
      return;
    }
    const [, to] = endpoints(book.line);
    const label = (book.line.trip ? 'Continue to ' : 'Drive to ') + to;
    actions.innerHTML = button(
      'drive',
      icon('cab') + label + (book.shops ? `<span class="rr-fare">+${yen(fare)}</span>` : arrow),
      'rr-primary',
      label,
    );
  }
  const mapFocus = () => (tab === 'build' ? preview : tab === 'lines' ? highlighted : book.s.route);
  function render(keepMap = false) {
    root.dataset.page = tab;
    $('rr-zoom').hidden = !book.shops;
    const tools = $('rr-tools');
    tools.hidden = !book.shops;
    tools.firstElementChild.hidden = !book.offers.length;
    tools.firstElementChild.setAttribute('aria-pressed', String(tab === 'build'));
    if (tab === 'ride') panel.innerHTML = home();
    if (tab === 'start' || tab === 'destination') panel.innerHTML = stations();
    if (tab === 'build')
      panel.innerHTML =
        pageTitle('New track') +
        '<div class="rr-scroll">' +
        book.offers.map((r) => row(r.id, true)).join('') +
        '</div>';
    if (tab === 'lines') {
      panel.innerHTML =
        pageTitle('My routes') +
        '<div class="rr-scroll">' +
        book.s.lines.map((l) => row(l.id)).join('') +
        '</div>';
      for (const el of panel.querySelectorAll('.rr-row'))
        el.setAttribute('aria-pressed', String(el.classList.contains('current')));
      panel.querySelector('.current')?.scrollIntoView({ block: 'nearest' });
    }
    updateWallet();
    footer();
    const picking = tab === 'start' || tab === 'destination';
    map.show(
      mapFocus(),
      all || picking,
      keepMap,
      picking ? { origin: tab === 'destination' ? origin : null } : null,
    );
  }
  function screen(next, keepMap = false) {
    tab = next;
    if (!keepMap) all = tab === 'lines';
    save();
    render(keepMap);
    panel.scrollTop = 0;
  }
  // A failed ES module (including a failed elevation download during
  // import) can stay failed for the lifetime of this document. Artwork
  // requests can just be retried in place.
  let reloadCode = false;
  const retryKey = 'kaitrain2.retry:' + location.pathname;
  const ticketId = () => [book.line.id, book.line.reverse, book.model.code].join('/');
  function loadFailed(code, purchase, error) {
    reloadCode ||= code;
    // A purchase is already complete. The normal ticket lets the player
    // drive the new train, even if the factory film had to be skipped.
    if (purchase) return;
    const graphics = error?.message?.includes('WebGL 2');
    windowOf(
      'retry',
      'Couldn’t load the train',
      `<div class="rr-center">
        ${graphics ? '<p>This device needs WebGL 2 to drive.</p>' : ''}
        ${button('retry', icon('retry') + 'Try again', 'rr-primary')}
        ${button('close', icon('map') + 'Back to map')}
      </div>`,
    );
    modal.querySelector('[data-ride=retry]').focus();
  }
  function resumeRetry() {
    try {
      const data = sessionStorage.getItem(retryKey);
      if (!data) return;
      sessionStorage.removeItem(retryKey);
      const { id, time } = JSON.parse(data);
      const age = Date.now() - time;
      if (id === ticketId() && age >= 0 && age < 60000) start();
    } catch {
      // Private browsing may disable session storage. Keep the map.
    }
  }
  async function start() {
    if (!reloadCode || location.protocol === 'file:') return enter('ticket', book);
    // Keep the playable map in memory if the connection is still down.
    // Never reload over unsaved progress or an edit from another tab.
    windowOf(
      'connecting',
      'Connecting…',
      `<div class="rr-center">${button('close', icon('map') + 'Back to map')}</div>`,
    );
    const pending = modal.querySelector('.rr-center');
    try {
      const check = await fetch('./index.html', { cache: 'no-cache' });
      if (!check.ok) throw Error('Unavailable');
      await check.text();
      if (!modal.open || !pending.isConnected) return;
      if (!save()) return modal.close();
      sessionStorage.setItem(retryKey, JSON.stringify({ id: ticketId(), time: Date.now() }));
      location.reload();
    } catch {
      if (modal.open && pending.isConnected) loadFailed(true);
    }
  }
  function driveMap(key, arg) {
    if (key === 'retry') {
      modal.close();
      return start();
    }
    if (key === 'settings') return settings();
    if (key === 'unlimited') {
      book.unlimited = !book.unlimited;
      if (!book.shops) tab = 'ride';
      save();
      render(true);
      settings();
      modal.querySelector('[data-ride="unlimited"]').focus({ preventScroll: true });
      return;
    }
    if (key === 'advanced') return advanced();
    if (key === 'attribution')
      return windowOf(
        'attribution',
        'Map credits',
        `<div class="rr-list">
        <p>Railways and stations use Japan’s Ministry of Land, Infrastructure, Transport and Tourism (MLIT) <a href="https://nlftp.mlit.go.jp/ksj/gml/datalist/KsjTmplt-N02-2024.html" target="_blank" rel="noreferrer">2024 railway data</a>. kaitrain2 simplifies the lines and groups nearby stations.</p>
        <p>Tokyo Bay uses a coloured, cropped version of MLIT’s <a href="https://nlftp.mlit.go.jp/ksj/gml/datalist/KsjTmplt-L03-b-c-2021.html" target="_blank" rel="noreferrer">2021 land use grid</a>. Both data sets are licensed under <a href="https://creativecommons.org/licenses/by/4.0/" target="_blank" rel="noreferrer">CC BY 4.0</a>.</p>
        <p>National relief and coastline from Natural Earth.</p>
        ${button('advanced', icon('left') + ' Back')}</div>`,
      );
    if (key === 'sound') {
      sound.toggle();
      return settings();
    }
    if (key === 'length') {
      book.s.full = !book.s.full;
      save();
      return advanced();
    }
    if (key === 'tycoon') {
      save();
      const url = new URL(location.href);
      url.searchParams.set('mode', 'tycoon');
      location.assign(url);
      return;
    }
    if (key === 'saves') {
      modal.close();
      return archive.open();
    }
    if (key === 'money') return money();
    if (key === 'close') return modal.close();
    if (key === 'earn') {
      if (modal.open) modal.close();
      return start();
    }
    if (key === 'drive') return start();
    if (!book.shops) return;
    if (key === 'look') return inspect(arg);
    if (key === 'start') return screen('start');
    if (key === 'from') return chooseOrigin(arg);
    if (key === 'destination') return chooseOrigin(endpoints(book.line)[0]);
    if (key === 'to') return chooseDestination(arg);
    if (key === 'prevRoute' || key === 'nextRoute') return cycle(key === 'prevRoute' ? -1 : 1);
    if (key === 'lines') {
      highlighted = book.s.route;
      return screen('lines');
    }
    if (key === 'home') screen('ride');
    if (key === 'route' && tab === 'lines') return highlight(Number(arg));
    if (key === 'selectRoute' && tab === 'lines' && book.chooseLine(highlighted)) screen('ride');
    if (key === 'tracks' && book.offers.length) {
      if (tab === 'build') return screen('ride');
      if (!book.offers.some((r) => r.id === preview)) preview = book.offers[0].id;
      screen('build');
      panel.querySelector('.current')?.scrollIntoView({ block: 'nearest' });
    }
    if (key === 'preview') {
      preview = Number(arg);
      for (const el of panel.querySelectorAll('.rr-row'))
        el.classList.toggle('current', el.dataset.ride === 'preview:' + arg);
      map.show(preview);
      footer();
    }
    if (key === 'build' && book.build(Number(arg))) {
      screen('ride');
      sound.cue([440, 554, 659, 880]);
      toast('Track open', icon('check'));
      if (motion()) map.openTrack();
    }
    if (key === 'focus') {
      if (tab === 'start' || tab === 'destination') return render();
      all = !all;
      map.show(mapFocus(), all);
    }
    if (key === 'zoom' || key === 'unzoom') map.zoom(key === 'zoom' ? 1.4 : 1 / 1.4);
    if (key === 'trains' || key === 'browse' || key === 'mine' || key === 'shelf') {
      if (key !== 'shelf') {
        filter = key === 'mine' ? 1 : 0;
        galleryScroll = 0;
      }
      trainStore(key === 'mine');
    }
    if (key === 'train') {
      galleryScroll = modal.querySelector('.rr-shelf').scrollTop;
      if (book.chooseTrain(arg)) {
        modal.close();
        screen('ride', true);
      } else trainDetail(arg);
    }
    if (key === 'buy' && book.buyTrain(arg)) {
      modal.close();
      // The purchase is final before the first frame. Assembly is a
      // temporary view and must never replace either direction's trip.
      save();
      delivery = true;
      if (!motion() || reloadCode) return show();
      const run = testTrip(book.model, catalog.models.indexOf(book.model));
      run.delivery = true;
      enter('test', run);
    }
  }
  root.addEventListener('click', (e) => {
    if (e.target === modal) return modal.close();
    const item = e.target.closest('[data-ride]');
    if (!item) return;
    const [key, arg] = item.dataset.ride.split(':');
    if (['drive', 'earn', 'buy', 'build'].includes(key)) sound.unlock();
    driveMap(key, arg);
  });
  function show() {
    root.hidden = false;
    const amount = book.collect();
    screen('ride', delivery);
    map.resize();
    if (delivery) {
      delivery = false;
      sound.unlock();
      sound.cue([523, 659, 784, 1046]);
      toast('New train!', icon('check'));
      if (motion()) panel.querySelector('.rr-portrait').classList.add('rr-new');
    } else if (amount) toast('+' + yen(amount), coin);
  }
  function tick(dt, shift, state) {
    collect();
    if (!shift) return;
    if (!shift.done && shift.trip) {
      shift.trip.sky = book.s.sky = shift.sky;
      book.update(shift.trip, state);
    }
    if ((sinceSave += dt) > 2) {
      save();
      sinceSave = 0;
    }
  }
  function deliver(shift) {
    if (shift.done) return;
    const paid = book.finish(shift.trip);
    if (!paid) return;
    shift.done = true;
    shift.prize = {
      paid,
      cash: book.s.cash,
      first: !book.unlimited && book.s.trains.length === 1 && book.s.lines.length === 1,
    };
    save();
    sound.cue([493.88, 659.25, 783.99, 987.77]);
  }
  return {
    show,
    previewLink,
    loadFailed,
    resumeRetry,
    tick,
    save,
    deliver,
    leave() {
      save();
    },
    continueRide(shift, release) {
      if (!shift.done) return;
      release();
      start();
    },
    shortcut(code) {
      if (archive.active || modal.open || $('rr-exhibit')) return;
      if (tab === 'ride' && (code === 'ArrowLeft' || code === 'ArrowRight'))
        return cycle(code === 'ArrowLeft' ? -1 : 1);
      if (code === 'Escape' && tab !== 'ride') screen('ride');
      if (code === 'Enter' && tab === 'ride' && !document.activeElement?.matches('button')) start();
    },
    postcard() {
      return null;
    },
  };
}
