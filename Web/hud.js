import { file } from './files.js';
import { trialTime } from './trials.js';
const paths = {
  phone: 'M4 3h4l2 5-3 2a15 15 0 0 0 7 7l2-3 5 2v4c0 1-1 2-3 1C10 20 4 14 3 6 2 4 3 3 4 3Z',
  fan: 'M10 12a2 2 0 1 0 4 0 2 2 0 0 0-4 0Zm0-1C4 7 6 2 12 2c5 0 6 4 3 5L12 10m2 2c6-4 10 1 7 6-3 5-6 3-6 0l-2-4m-2 0c0 6-6 8-9 3-2-5 1-7 4-5l4 1',
  bed: 'M2 5v15m20 0V12a3 3 0 0 0-3-3h-8v6H2m0 2h20M5 9h3v3H5zM11 15h11',
  piano: 'M2 4h20v16H2ZM6 4v8h2V4M7 12v8m3-16v8h2V4m-1 8v8m4-16v16m3-16v8h2V4m-1 8v8',
  orbit: 'M7 13V6l5-3 5 3v7l-5 3-5-3Zm0-7 5 3 5-3m-5 3v7M4 11c-5 5 1 9 11 8m5-8c4 3 1 6-1 7m-6-2 3 3-3 3',
  works: 'M2 21V10l6-4v5l6-4v5l7-4v13ZM17 10l.5-7h3l.45 5M6 16h1m4 0h1m4 0h1',
  flame:
    'M12 22c5 0 8-3.6 8-8 0-3.6-1.3-6.7-5.5-10-.4 2-1.3 3.8-2.8 4.9C11.9 6 10 3.5 8 2c.4 5.4-4 7.8-4 12a8 8 0 0 0 8 8Zm0 0c-4 0-4-4-2.5-6l2.7-3 2.5 3.3c1.1 2.1.5 5.7-2.7 5.7Z',
  undo: 'M9 5 3 11l6 6M3 11h11a6 6 0 0 1 6 6v2',
  redo: 'm15 5 6 6-6 6m6-6H10a6 6 0 0 0-6 6v2',
  retry: 'M3 10a9 9 0 1 1 1 7M3 4v6h6',
  return: 'M3 8h18l-4-4m4 12H3l4 4',
  person: 'M12 12a4 4 0 1 0 0-8 4 4 0 0 0 0 8ZM4 21c0-9 16-9 16 0',
  drone: 'M8 5h8v4H8zM2 4h4M18 4h4M4 4v5l5 3h6l5-3V4M7 17l2-5m8 5-2-5M10 15h4v4h-4z',
  sun: 'M8 12a4 4 0 1 0 8 0 4 4 0 1 0-8 0ZM12 2v2m0 16v2M2 12h2m16 0h2M5 5l1.5 1.5M17.5 17.5 19 19M5 19l1.5-1.5M17.5 6.5 19 5',
  moon: 'M21 14A9 9 0 0 1 10 3a9 9 0 1 0 11 11Z',
  shade: 'M3 3h18v3H3zM5 6v7h14V6M12 13v6m-3-2 3 3 3-3M3 21h4m10 0h4',
  sunset: 'M2 17h20M6 17a6 6 0 1 1 12 0M12 3v4M3 8l2.5 2.5M21 8l-2.5 2.5M6 21h12',
  rain: 'M6 14a4 4 0 1 1 0-8 6 6 0 0 1 11 1 3.5 3.5 0 0 1 1 7M9 13l-2 5m6-3-2 6m6-4-1 3',
  fog: 'M4 6h12M7 10h14M3 14h15M6 18h14',
  snow: 'M12 2v20M3.4 7l17.2 10M3.4 17 20.6 7M9 4l3 3 3-3M9 20l3-3 3 3M4 10l3.5-.9L6.7 5M17.3 19l-.8-4.1 3.5-.9M4 14l3.5.9L6.7 19M17.3 5l-.8 4.1 3.5.9',
  pilot: 'M3 15a9 9 0 1 1 18 0l-2 4H5l-2-4Zm9 0 5-6M7 12v1m5-5v1',
  roof: 'M12 2v8m-4-4 4 4 4-4M2 20v-3a3 3 0 0 1 3-3h14a3 3 0 0 1 3 3v3M6 18h3m6 0h3',
  double: 'M2 17V7a3 3 0 0 1 3-3h14a3 3 0 0 1 3 3v10H2ZM6 8h3m6 0h3M6 13h3m6 0h3M6 20h1m10 0h1',
  climb: 'M3 21h6v-5h6v-5h6V6M4 11l8-8M5 3h7v7',
  descend: 'M3 21h6v-5h6v-5h6V6M12 3l-8 8M4 4v7h7',
  tea: 'M3 9h14v4a7 7 0 0 1-7 7 7 7 0 0 1-7-7V9m14 0h2a3 3 0 1 1 0 6h-2M2 22h17M7 6C9 4 5 4 7 2m5 4c2-2-2-2 0-4',
  dining: 'M3 3v5a3 3 0 0 0 6 0V3M6 3v18M20 21V3c-4 2-5 7-5 11h5',
  drink: 'M5 6h14l-2 16H7L5 6zm-1 0h16M13 6V3l5-2M8 13a3 3 0 1 0 6 0 3 3 0 1 0-6 0z',
  bags: 'M9 6V2h6v4M6 6h12a2 2 0 0 1 2 2v10a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V8a2 2 0 0 1 2-2M8 20v2m8-2v2M9 10v6m6-6v6',
  coach: 'M5 14V5a2 2 0 0 1 2-2h10a2 2 0 0 1 2 2v9M3 11h2v3h14v-3h2v7H3zM6 18v3m12-3v3',
  home: 'M3 11l9-8 9 8M5 10v11h14V10m-9 11v-7h4v7',
  horn: 'M3 9h9l7-5v16l-7-5H3zM7 15l1 5h3l-1-5m12-5v4',
  doors: 'M4 21V4h16v17M12 4v17M9 12v2m6-2v2',

  clock: 'M2 12a10 10 0 1 0 20 0 10 10 0 1 0-20 0ZM12 6v6l4 2',
  cab: 'M3 15 4 5q0-2 2-2h12q2 0 2 2l1 10v4H3ZM4 13h16M12 3v10M7 16h1m8 0h1M7 19l-2 3m12-3 2 3',
  seat: 'M4 6a3 3 0 0 1 6 0v6h7a3 3 0 1 1 0 6H8a4 4 0 0 1-4-4ZM8 18v3m9-3v3',
  walk: 'M12 4a2 2 0 1 0 4 0 2 2 0 1 0-4 0ZM5 14l2-4 5-2 4 4h4m-8-4-2 6 5 3 1 5M10 14 8 19l-4 2',
  pen: 'm4 15 12-12a2 2 0 0 1 3 0l2 2a2 2 0 0 1 0 3L9 20l-6 1 1-6Zm10-10 5 5',
  search: 'M17 10a7 7 0 1 0-14 0 7 7 0 1 0 14 0Zm-2 5 6 6',
  chart: 'M3 20h18M6 16V9m6 7V4m6 12v-4',
  archive: 'M4 3h12l5 5v12q0 1-1 1H4q-1 0-1-1V4q0-1 1-1ZM8 3v6h7V3M7 21v-7h10v7',
  check: 'm4 12 5 5L20 6',
  lock: 'M5 10h14v11H5ZM8 10V7a4 4 0 0 1 8 0v3m-4 4v3',
  download: 'M12 3v12m-5-5 5 5 5-5M4 16v5h16v-5',
  upload: 'M12 15V3m-5 5 5-5 5 5M4 16v5h16v-5',
  share: 'M12 14V2m-5 5 5-5 5 5M7 10H4v11h16V10h-3',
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
  play: 'M6 4l14 8-14 8z',
  grid: 'M3 3h7v7H3zM14 3h7v7h-7zM3 14h7v7H3zM14 14h7v7h-7z',
  camera: 'M2 7h5l2-3h6l2 3h5v13H2zM8 13a4 4 0 1 0 8 0 4 4 0 1 0-8 0',
  star: 'M12 2l3 6 7 1-5 5 1 7-6-3-6 3 1-7-5-5 7-1z',
  focus: 'M3 9V3h6M15 3h6v6M21 15v6h-6M9 21H3v-6M15 12a3 3 0 1 0-6 0 3 3 0 0 0 6 0Z',
  tracks: 'M8 3 5 21M16 3l3 18M5 6h14M4 12h16M3 18h18',
  couple: 'M2 5h3q4 0 5 10H2m20-10h-3q-4 0-5 10h8M3 19h18M2 10h5m10 0h5m-7 4h-6',
  piston: 'M5 3h14v8H5zM5 6h14M9 11v5a3 3 0 1 0 6 0v-5m-3 5v.2',
  crane: 'M2 21V5h20v16M1 21h3m16 0h3M8 5V3h8v2M10 5v7m4-7v7M6 12h12v6H6zM9 14v2m3-2v2m3-2v2',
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
  const touch = navigator.maxTouchPoints > 0 || matchMedia('(any-pointer: coarse)').matches;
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
      d = s.design,
      aboard = s.onboard,
      shift = s.shift;
    const view = (key, label, id) =>
      btn('view', icon(key) + '<span>' + label + '</span>', id, sel(s.view === id), label);
    const hold = (key, graphic, label, cls = '') =>
      `<button class="hold ${cls}" data-hold="${key}" aria-label="${label}">${icon(graphic)}<span>${label}</span></button>`;
    const control = !service || !s.auto || s.view === 1;
    const seat = d.freight ? 'Crew' : s.deck === 1 ? 'Lower' : s.deck === 2 ? 'Front' : 'Seat';
    const platform = shift && aboard && (shift.done || s.position === 0);
    const weather = shift
      ? btn(
          'sky',
          icon(['sun', 'sun', 'moon', shift.wetland ? 'snow' : 'rain', 'fog'][shift.sky]) +
            ['Day', 'Sunset', 'Night', shift.wetland ? 'Snow' : 'Rain', 'Fog'][shift.sky],
        )
      : '';
    const time =
      shift && s.auto
        ? btn('warp', icon('clock') + ' ' + s.timeScale + '×', { 1: 8, 8: 32, 32: 96, 96: 1 }[s.timeScale])
        : '';
    const stick =
      touch && (s.view === 0 || s.view === 6)
        ? `<div id="move-pad" aria-label="Move">
      ${icon('up')}${icon('right')}${icon('down')}${icon('left')}<div class="thumb">${icon('walk')}</div></div>`
        : '';
    const door =
      !service && !s.position && !s.auto
        ? btn(
            'doors',
            icon('doors') + (s.openDoor ? 'Close' : 'Open'),
            0,
            '',
            s.openDoor ? 'Close doors' : 'Open doors',
          )
        : '';
    const auxiliary = `${weather}${time}${door}
      ${aboard && s.view === 2 && !d.freight ? btn('places', icon('seat') + ' Seats') : ''}
      ${!service && !shift ? btn('home', icon('home') + ' Reset') : ''}
      ${service && s.trains.length > 1 ? btn('next', icon('rail') + ' Next') : ''}
      ${platform ? btn('leave', icon('walk') + ' Step out') : ''}
      ${shift?.done ? btn(shift.factory ? 'scores' : 'continue', shift.factory ? icon('chart') + ' Results' : (shift.t.waiting ? 'Wait for ' : 'To ') + shift.onward + ' ' + icon('right'), 0, 'primary') : ''}`.trim();
    const views = aboard
      ? view('cab', 'Drive', 1) +
        view('seat', seat, 2) +
        view('walk', 'Walk', 0) +
        view('camera', 'Chase', 3) +
        view('focus', touch ? 'Track' : 'Trackside', 4) +
        view('drone', 'Fly', 6)
      : s.view === 0
        ? view('camera', 'Outside', 3)
        : view('walk', 'Platform', 0);
    const drive = aboard && !shift?.done;
    const brakes = drive && control;
    return `<div id="speed" class="glass">
      <div class="speed-readout"><strong id="kph"></strong><span>km/h</span></div>
      <div class="speed-caption"><b>${title(d)}</b><small id="travel"></small><small id="block-warning" hidden></small></div>
      <div class="track"><div id="where"></div></div></div>
      ${auxiliary ? '<div class="trip-tools glass">' + auxiliary + '</div>' : ''}
      ${stick}
      <div class="driving glass ${!aboard ? 'platform-controls' : ''} ${stick ? 'on-foot' : ''}">
        <span id="hint"></span>
        <div class="cab-views">${views}</div>
        <div class="cab-controls">
          ${
            !aboard
              ? (shift ? '' : btn('gallery', icon('grid') + ' Trains')) +
                btn(
                  'action',
                  icon('walk') + (s.view === 0 ? ' Board' : ' Platform'),
                  0,
                  shift?.factory ? '' : 'primary',
                ) +
                (shift?.factory && !shift.done && s.view === 0
                  ? btn('runTest', icon('play') + ' Run test', 0, 'primary')
                  : '')
              : s.view === 6
                ? hold('rise', 'up', 'Rise') +
                  hold('lower', 'down', 'Lower') +
                  btn('recenter', icon('focus') + ' Center', 6, '', 'Center camera')
                : drive
                  ? hold('horn', 'horn', d.steam ? 'Whistle' : 'Horn') +
                    btn(
                      'auto',
                      icon('pilot') + (service && s.auto ? 'Take over' : s.auto ? 'Auto on' : 'Auto'),
                      0,
                      sel(s.auto),
                    ) +
                    (brakes
                      ? hold('brake', 'down', 'Brake', 'brake') + hold('power', 'up', 'Power', 'primary')
                      : '')
                  : ''
          }
        </div>
      </div>`;
  }

  function refresh(s, muted, compact, inverted) {
    const key = [
      !!s.shift,
      !!s.shift?.factory,
      !!s.shift?.order,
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
        : btn('japan', icon('map') + (s.shift?.order ? ' Order' : ' Japan')) +
          (s.shift
            ? ''
            : btn('manage', icon('building') + ' Midori', 0, sel(s.office || s.active >= 0)) +
              btn('test', icon('rail') + ' Test track', 0, sel(!s.office && s.active < 0)));
      $('settings').innerHTML =
        (!s.office && !s.editing ? glyph('photo', 'camera', 'Photo mode') : '') +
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
          <b>Controls</b><small>${touch ? 'Move with your left thumb. Drag the view with your right thumb.' : 'Drag to look around. Walk with WASD. Press E to board, A for Auto, and H for the horn. Use ↑ for power and ↓ to brake.'}</small>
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
      const warning = $('block-warning');
      const remaining = s.shift?.clearTo - s.position;
      warning.hidden = !(remaining < Math.max(1800, s.speed ** 2 / 18 + 700));
      if (!warning.hidden) {
        warning.textContent =
          remaining < 6
            ? 'Waiting for ' + s.shift.leader
            : s.shift.leader + ' ahead · ' + Math.round(remaining) + ' m clear';
      }
      write(
        'travel',
        (s.shift
          ? s.trial?.elapsed
            ? trialTime(s.trial.elapsed)
            : s.shift.destination + ' · ' + s.shift.manifest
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
      if (touch && s.view === 0) {
        hint = s.onboard ? 'Car ' + (s.walkCar + 1) + ' of ' + s.design.cars : '';
      }
      if (s.view === 6) hint = touch ? '' : 'WASD to fly · ↑ ↓ to change height';
      if (s.shift?.factory) {
        if (s.shift.done) hint = 'Test complete';
        else if (s.hint === 'Boarding') hint = 'Boarding';
        else if (!s.onboard) hint = 'Board to drive or run an automatic test';
      }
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
