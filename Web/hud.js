import { file } from './files.js';
const paths = {
  rail: 'M6 3h12q2 0 2 3v10q0 3-3 3H7q-3 0-3-3V6q0-3 2-3ZM4 12h16M8 16h.1M16 16h.1M8 19l-3 3m11-3 3 3M9 6h6',
  route:
    'M6 9a3 3 0 1 0 0-6 3 3 0 0 0 0 6ZM18 21a3 3 0 1 0 0-6 3 3 0 0 0 0 6ZM9 6h9a3 3 0 0 1 0 6H6a3 3 0 0 0 0 6h9',
  building: 'M3 21h18M5 21V4h10v17m0-12h5v12M9 8h2M9 12h2M9 16h2',
  people: 'M10 12a4 4 0 1 0 0-8 4 4 0 0 0 0 8ZM2 21c0-9 16-9 16 0M16 5q5 3 0 6m2 4q4 1 4 6',
  goods: 'm12 2 9 5v10l-9 5-9-5V7l9-5Zm-9 5 9 5 9-5m-9 5v10M8 5l8 5',
  ticket: 'M3 5h18v5a2 2 0 0 0 0 4v5H3v-5a2 2 0 0 0 0-4Zm12 1v2m0 3v2m0 3v2',
  sound: 'M3 9h4l6-5v16l-6-5H3zM16 9q3 3 0 6m3-9q6 6 0 12',
  mute: 'M3 9h4l6-5v16l-6-5H3zM17 10l5 5m-5 0 5-5',
  settings:
    'M3 7h4m4 0h10m-18 10h10m4 0h4M7 7a2 2 0 1 0 4 0 2 2 0 0 0-4 0Zm6 10a2 2 0 1 0 4 0 2 2 0 0 0-4 0Z',
  up: 'M5 12l7-7 7 7m-7-7v15',
  down: 'M5 12l7 7 7-7m-7 7V4',
  right: 'm9 5 7 7-7 7',
  left: 'm15 5-7 7 7 7',
  close: 'm6 6 12 12M6 18 18 6',
  plus: 'M4 12h16M12 4v16',
  minus: 'M4 12h16',
  pause: 'M8 5v14m8-14v14',
  grid: 'M3 3h7v7H3zM14 3h7v7h-7zM3 14h7v7H3zM14 14h7v7h-7z',
  camera: 'M2 7h5l2-3h6l2 3h5v13H2zM8 13a4 4 0 1 0 8 0 4 4 0 1 0-8 0',
  star: 'M12 2l3 6 7 1-5 5 1 7-6-3-6 3 1-7-5-5 7-1z',
  focus: 'M3 9V3h6M15 3h6v6M21 15v6h-6M9 21H3v-6M15 12a3 3 0 1 0-6 0 3 3 0 0 0 6 0Z',
  tracks: 'M8 3 5 21M16 3l3 18M5 6h14M4 12h16M3 18h18',
  map: 'M3 5l6-2 6 2 6-2v16l-6 2-6-2-6 2zM9 3v16M15 5v16',
  info: 'M3 12a9 9 0 1 0 18 0 9 9 0 1 0-18 0ZM12 11v5m0-9v.5',
};
export function icon(name) {
  return (
    '<svg width="19" height="19" viewBox="0 0 24 24" fill="none" stroke="currentColor" ' +
    'stroke-width="1.9" stroke-linejoin="round" stroke-linecap="round" aria-hidden="true"><path d="' +
    paths[name] +
    '"/></svg>'
  );
}
const $ = (id) => document.getElementById(id);
const money = (amount) => (amount < 0 ? '−' : '') + '¥' + Math.abs(amount).toLocaleString('en-US');
const btn = (action, label, n = 0, cls = '', title = '') =>
  `<button class="${cls}" data-action="${action}" data-value="${n}" ${title ? 'title="' + title + '" aria-label="' + title + '"' : ''}>${label}</button>`;
const glyph = (action, name, title, n = 0) => btn(action, icon(name), n, 'square', title);
const sel = (active) => (active ? 'selected' : '');
const write = (id, value) => {
  const element = $(id);
  if (element && element.textContent !== String(value)) element.textContent = value;
};

export function createHud(catalog) {
  const { models, families } = catalog;
  const panel = $('panel'),
    bar = $('transport'),
    gallery = $('gallery');
  let layout,
    category,
    minimized = false,
    settingsOpen = false;
  const title = (spec) => models[spec.series].title;
  const details = (spec) =>
    `${spec.cars} cars &nbsp; · &nbsp; ${spec.speed} km/h &nbsp; · &nbsp; ${spec.capacity} ${spec.freight ? 'tonnes' : 'riders'}`;
  const company = (s) => {
    const full = s.trains.length === catalog.max;
    const route = s.towns
      .map((town, i) =>
        btn(
          'inspect',
          `
      <span class="pin">0${i + 1}</span><b>${town.name}</b><span class="demand">
      ${icon('people')}<span id="queue${i}"></span> ${icon('goods')}<span id="goods${i}"></span></span>`,
          i,
          'town ' + sel(s.survey === i),
          'View ' + town.name,
        ),
      )
      .join('');
    const service = s.trains
      .map(
        (t, i) => `
      <div class="service ${sel(s.focus === i && s.survey === -1)}">
        ${btn('follow', `<span class="number">${i + 1}</span><span><b>${title(t.design)}</b><small id="run${i}"></small></span>`, i, 'follow')}
        ${btn('ride', 'Ride', i)}${btn('drive', 'Drive', i, 'dark')}
        <div class="track"><div id="distance${i}"></div></div>
      </div>`,
      )
      .join('');
    const order = !s.open ? 'Buy line' : full ? 'Swap train ' + (s.focus + 1) : 'Start service';
    return `
      <div class="heading"><span>Midori Railway</span>${glyph('collapse', minimized ? 'plus' : 'minus', minimized ? 'Show company' : 'Hide company')}</div>
      <div class="accounts">
      <div class="summary"><div><small>Balance</small><strong id="cash"></strong></div>
      <div><small>Profit today</small><b id="profit"></b></div></div>
      <div class="balance"><span>Income <b id="sales"></b></span><span>Costs <b id="costs"></b></span></div>
      <div class="line"><div class="row"><h3>Midori Line</h3><small>1.28 km</small></div>
        <div class="stops ${s.open ? 'connected' : ''}">${route}</div>
        <div class="row fare"><span>${icon('ticket')} Ticket price</span>
          ${glyph('fare', 'minus', 'Lower fare', -50)}<b id="fare"></b>${glyph('fare', 'plus', 'Raise fare', 50)}
        </div>
      </div>
      ${service ? '<div class="row"><h3>In service</h3><small id="carried"></small></div>' + service : ''}
      <div class="advice">${icon('info')}<span id="advice"></span></div>
      </div>
      <div class="mobile-model">${title(s.design)} · ${s.design.cars} cars</div>
      ${btn('purchase', '<span>' + order + '</span><span id="quote"></span>', 0, 'primary buy')}`;
  };

  function selection(s) {
    const d = s.design;
    if (s.editing)
      return `<div class="preview glass">
      ${glyph('previous', 'left', 'Previous train')}<div class="caption"><small>${families[models[d.series].family]}</small>
      <h2>${title(d)}</h2><span>${details(d)}</span>
      ${s.ordering ? `<span>${money(d.build)} to build · ${money(d.cost)} per trip</span>` : ''}</div>
      ${glyph('nextModel', 'right', 'Next train')}
      ${btn('gallery', icon('grid') + ' Models')}${btn('finish', s.ordering ? 'Use train' : 'Try train', 0, 'primary')}
      ${glyph('cancel', 'close', 'Cancel')}</div>`;
    return `<div class="showcase"><div class="caption"><small>${families[models[d.series].family]} &nbsp; / &nbsp; Selected train</small>
      <h2>${title(d)}</h2><span>${details(d)}</span></div>
      ${btn('gallery', icon('grid') + ' Choose train', 0, 'white')}</div>`;
  }

  function trip(s) {
    const service = s.active >= 0,
      d = s.design;
    const aboard = s.onboard;
    const view = (label, n) => btn('view', label, n, sel(s.view === n));
    const camera = s.view === 3 ? view('Trackside', 4) : view(icon('camera') + ' Outside', 3);
    const hold = (key, label, cls = '') => `<button class="hold ${cls}" data-hold="${key}">${label}</button>`;
    const control = !service || !s.auto || s.view === 1;
    const seat = d.freight
      ? 'Crew seat'
      : s.deck === 1
        ? 'Lower deck'
        : s.deck === 2
          ? 'Front car'
          : 'Window';
    const shift = s.shift;
    const time =
      shift && s.auto
        ? btn('warp', 'Time ' + s.timeScale + '×', { 1: 8, 8: 32, 32: 96, 96: 1 }[s.timeScale])
        : '';
    const weather = shift ? btn('sky', ['Day', 'Sunset', 'Night', 'Rain', 'Fog'][shift.sky]) : '';
    return `<div id="speed" class="glass"><div><strong id="kph"></strong> km/h</div>
      <b>${title(d)}</b><small id="travel"></small><div class="track"><div id="where"></div></div></div>
      <div class="driving glass">
      <span id="hint"></span>
      <div class="buttons">
      ${
        !aboard
          ? btn('action', s.view === 0 ? 'Board' : 'Platform', 0, 'primary') +
            (s.shift ? '' : btn('gallery', icon('grid') + ' Choose train'))
          : view('Drive', 1) + view(seat, 2) + view('Walk', 0)
      }
      ${camera}
      ${aboard ? btn('auto', service && s.auto ? 'Take over' : s.auto ? 'Auto on' : 'Auto', 0, sel(s.auto)) : ''}
      ${service ? (s.trains.length > 1 ? btn('next', 'Ride next') : '') : (s.position === 0 ? btn('doors', s.openDoor ? 'Close doors' : 'Open doors') : '') + (s.shift ? btn('japan', 'Map') : btn('home', 'Return'))}
      ${time}${weather}
      ${shift && aboard && (shift.done || s.position === 0) ? btn('leave', 'Step out') : ''}
      ${shift?.done ? btn('continue', 'Next trip', 0, 'primary') : ''}
      ${aboard ? hold('horn', d.steam ? 'Whistle' : 'Horn') : ''}
      ${aboard && control ? hold('brake', icon('down') + ' Brake', 'brake') + hold('power', icon('up') + ' Power', 'primary') : ''}
      </div></div>`;
  }

  function refresh(s, muted, compact, inverted) {
    const key = [
      !!s.shift,
      s.shift?.done,
      s.shift?.sky,
      s.timeScale,
      s.walkCar,
      s.office,
      s.editing,
      s.active,
      s.view,
      s.deck,
      s.design.series,
      s.onboard,
      s.auto,
      s.position === 0,
      s.openDoor,
      s.open,
      s.focus,
      s.survey,
      muted,
      compact,
      inverted,
      minimized,
      settingsOpen,
      ...s.trains.map((t) => t.design.series),
    ].join('/');
    if (key !== layout) {
      layout = key;
      $('ui').className = s.office ? 'company' : s.editing ? 'picker' : 'trip';
      $('nav').innerHTML = s.editing
        ? '<b>Train preview</b>'
        : btn('japan', icon('map') + ' Japan') +
          (s.shift
            ? ''
            : btn('manage', icon('building') + ' Midori', 0, sel(s.office || s.active >= 0)) +
              btn('test', icon('rail') + ' Test track', 0, sel(!s.office && s.active < 0)));
      $('settings').innerHTML =
        glyph('sound', muted ? 'mute' : 'sound', muted ? 'Enable audio' : 'Mute audio') +
        glyph('options', 'settings', 'Settings') +
        (settingsOpen
          ? `<aside class="settings glass"><b>Graphics</b>${btn('quality', compact ? 'Light' : 'High detail')}
          <small>Use Light for smoother play on slower devices.</small>
          <b id="drag-label">When I drag up</b>
          <div class="drag-options" role="group" aria-labelledby="drag-label">
            <button data-action="dragDirection" data-value="0" aria-pressed="${!inverted}" class="${sel(!inverted)}">Look up</button>
            <button data-action="dragDirection" data-value="1" aria-pressed="${inverted}" class="${sel(inverted)}">Look down</button>
          </div>
          <b>Controls</b><small>Drag to look around. Walk with WASD. Press E to board, A for Auto, and H for the horn. Use ↑ for power and ↓ to brake.</small>
          ${btn('options', 'Done')}</aside>`
          : '');
      panel.hidden = !s.office;
      panel.className = minimized ? 'minimized' : '';
      const offset = panel.querySelector('.accounts')?.scrollTop || 0;
      panel.innerHTML = s.office ? company(s) : '';
      if (s.office) panel.querySelector('.accounts').scrollTop = offset;
      bar.innerHTML = s.office
        ? `<div class="clock glass"><b id="day"></b>
        ${glyph('rate', 'pause', 'Pause')}${[1, 4, 12].map((r, i) => btn('rate', r + '×', i + 1)).join('')}</div>` +
          selection(s)
        : s.editing
          ? selection(s)
          : trip(s);
    }
    if (s.office) {
      const profit = s.income - s.expenses;
      write('day', 'Day ' + s.day);
      for (const b of bar.querySelectorAll('[data-action="rate"]'))
        b.classList.toggle('selected', +b.dataset.value === s.rate);
      write('cash', money(s.cash));
      write('profit', money(profit));
      write('sales', money(s.income));
      write('costs', money(s.expenses));
      write('fare', money(s.fare));
      write('carried', s.riders + ' riders · ' + s.tonnes + ' t today');
      write('quote', s.quote ? money(s.quote) : '—');
      panel.querySelector('.buy').disabled = !s.quote || s.quote > s.cash;
      panel.querySelector('[data-action="fare"][data-value="-50"]').disabled = s.fare <= 250;
      panel.querySelector('[data-action="fare"][data-value="50"]').disabled = s.fare >= 600;
      let advice = s.advice;
      if (s.open && !s.trains.length)
        advice = 'Choose a train and start service. Your driver will make the return trip too.';
      if (!s.quote)
        advice =
          s.trains[s.focus]?.replacement >= 0
            ? 'Swap booked for the next station.'
            : 'Choose a different train to swap.';
      if (s.quote > s.cash)
        advice = 'You need ' + money(s.quote - s.cash) + ' more. Keep the trains running to earn fares.';
      if (s.survey >= 0) {
        const town = s.towns[s.survey];
        advice =
          town.name +
          ' · ' +
          town.traffic +
          ' arrivals. ' +
          (town.level === 3
            ? 'Fully developed.'
            : [200, 650, 1500][town.level] - town.traffic + ' more to grow.');
      }
      write('advice', advice);
      s.towns.forEach((t, i) => {
        write('queue' + i, t.waiting);
        write('goods' + i, t.goods + ' t');
      });
      s.trains.forEach((t, i) => {
        write(
          'run' + i,
          s.towns[t.destination].name +
            ' · ' +
            t.load +
            '/' +
            t.design.capacity +
            (t.design.freight ? ' t' : '') +
            ' · ' +
            money(t.profit),
        );
        $('distance' + i).style.width = (100 * t.position) / catalog.distance + '%';
      });
    } else if (!s.editing) {
      const train = s.trains[s.active];
      write('kph', Math.round(s.speed));
      write(
        'travel',
        (s.shift
          ? s.shift.destination + ' · ' + s.shift.manifest
          : train
            ? 'To ' + s.towns[train.destination].name
            : 'Test track') +
          ' · ' +
          (s.shift
            ? Math.max(0, s.shift.km - s.position / 1000).toFixed(1) + ' km left'
            : Math.round(s.position) + ' m'),
      );
      $('where').style.width = (100 * s.position) / (s.shift ? s.shift.km * 1000 : catalog.distance) + '%';
      let hint = s.hint;
      if (train)
        hint = train.dwell
          ? (train.design.freight ? 'Loading' : 'Boarding') +
            ' · ' +
            (s.auto ? 'Your driver will depart soon' : 'Hold Power to depart')
          : s.auto
            ? 'Your driver is in control'
            : 'Hold Power to drive or choose Auto';
      else if (s.auto) hint = 'Auto is driving. Hold Brake to take over.';
      else if (!s.onboard && s.view === 0 && hint !== 'Boarding')
        hint = 'Board to start · Drag to look around';
      else if (s.onboard && s.view === 0 && s.position === 0) hint = 'Choose Drive or take a window seat';
      if (s.shift)
        hint = s.shift.done
          ? 'Arrived · Step out or take the next trip'
          : s.auto
            ? 'Auto is driving · Brake to take over'
            : s.onboard
              ? s.view === 0
                ? 'Car ' + (s.walkCar + 1) + ' · WASD to walk'
                : 'Hold Power or choose Auto · Assisted stop'
              : 'Board to continue';
      write('hint', hint);
    }
  }

  function showGallery(s, group = models[s.design.series].family) {
    category = (group + families.length) % families.length;
    const cards = models
      .map((m, i) =>
        m.family === category
          ? btn(
              'select',
              `<img alt="" src="${file('Art/Fleet/' + m.code + '.jpg')}"><b>${m.title}</b><small>${m.cars} cars · ${m.speed} km/h</small>`,
              i,
              'card ' + sel(s.design.series === i),
            )
          : '',
      )
      .join('');
    gallery.innerHTML = `<div class="row"><h2>Choose a train</h2><small>${models.length} models</small>
      ${glyph('back', 'close', 'Close gallery')}</div><div class="tabs">
      ${families.map((label, i) => btn('group', label, i, sel(i === category))).join('')}</div>
      <div class="cards">${cards}</div>`;
    if (!gallery.open) gallery.showModal();
    gallery.querySelector('.tabs .selected').scrollIntoView({ block: 'nearest', inline: 'nearest' });
    const card = gallery.querySelector('.card.selected') || gallery.querySelector('.card');
    card.focus({ preventScroll: true });
    card.scrollIntoView({ block: 'nearest' });
  }

  return {
    refresh,
    showGallery,
    gallery,
    changeGroup: (s, delta) => showGallery(s, category + delta),
    toggle: () => {
      minimized = !minimized;
    },
    options: () => {
      settingsOpen = !settingsOpen;
    },
    get settingsOpen() {
      return settingsOpen;
    },
    insets(s) {
      if (s.office && !minimized) {
        if (matchMedia('(max-width: 760px) and (min-height: 531px)').matches) return [0, panel.offsetHeight];
        return [panel.offsetWidth + 22, 0];
      }
      if (s.editing && matchMedia('(max-width: 760px)').matches)
        return [0, bar.firstElementChild.offsetHeight];
      return [0, 0];
    },
  };
}
