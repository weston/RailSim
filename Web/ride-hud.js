import { icon } from './hud.js';
import { stationNames } from './wayfinding.js';
import { savings, yen } from './journeys.js';

const $ = (id) => document.getElementById(id);
const button = (name, key, text, value = 0, cls = '', aria = text) =>
  `<button data-action="${name}" data-value="${value}" class="${cls}" aria-label="${aria}">${icon(key)}${text ? '<span>' + text + '</span>' : ''}</button>`;
const weather = ['Day', 'Sunset', 'Night', 'Rain', 'Fog'];
const movePad = `<div id="move-pad" aria-label="Move">${icon('up')}${icon('right')}${icon('down')}${icon('left')}
<div class="thumb">${icon('walk')}</div></div>`;
const hold = (key, ico, label) =>
  `<button data-hold="${key}" aria-label="${label}">${icon(ico)}<span>${label}</span></button>`;
const touch = matchMedia('(any-pointer: coarse)').matches;

function views(s) {
  const view = (key, label, i) => button('view', key, label, i, s.view === i ? 'rr-on' : '');
  return (
    view('cab', 'Driver', 1) +
    view('seat', s.design.freight ? 'Crew' : 'Passenger', 2) +
    view('camera', 'Outside', 3) +
    view('walk', 'Walk', 0) +
    view('focus', 'Trackside', 4) +
    view('drone', 'Fly', 6)
  );
}
function options(s, muted, compact, inverted) {
  const sky = s.shift.sky,
    snow = s.shift.wetland && sky === 3;
  return (
    button('sound', muted ? 'mute' : 'sound', muted ? 'Sound off' : 'Sound on') +
    button('sky', snow ? 'snow' : ['sun', 'sun', 'moon', 'rain', 'fog'][sky], snow ? 'Snow' : weather[sky]) +
    button('photo', 'camera', 'Photo') +
    button('quality', 'settings', compact ? 'Light graphics' : 'High detail') +
    button(
      'dragDirection',
      inverted ? 'down' : 'up',
      inverted ? 'Drag reversed' : 'Drag normal',
      +!inverted,
    ) +
    (s.onboard && s.position === 0 && !s.auto ? button('leave', 'walk', 'Step out') : '') +
    (s.shift.trip.full && s.auto
      ? button('warp', 'clock', s.timeScale + '× speed', { 1: 8, 8: 32, 32: 96, 96: 1 }[s.timeScale])
      : '')
  );
}

function receipt(shift) {
  const p = shift.prize;
  return `<section id="rr-prize" aria-label="Arrival" role="status">
      <div class="rr-arrival">
      <div class="rr-stamp"><b>${stationNames[shift.destination]}</b>${icon('rail')}</div>
      <div><small>Arrived at</small><h2>${shift.destination}</h2><strong>+${yen(p.paid)}</strong></div>
      </div>
      ${p.first ? savings(p.cash) : '<div class="rr-pay"><b>Your money</b><b>' + yen(p.cash) + '</b></div>'}
      ${button('continue', 'return', 'Drive back to ' + shift.origin, 0, 'rr-primary')}
      <div class="rr-options">${button('japan', 'map', 'Map') + (p.shops && p.canBuy ? button('garage', 'rail', 'Buy a train') : button('explore', 'walk', 'Step out'))}</div>
    </section>`;
}

export function createRideHud() {
  const mount = $('transport');
  $('ui').dataset.riding = '';
  $('panel').hidden = true;
  let sheet = '',
    previous = '',
    route = null;
  function refresh(s, muted, compact, inverted) {
    const shift = s.shift;
    if (!shift) return;
    if (shift !== route) {
      route = shift;
      previous = '';
      sheet = '';
    }
    if (shift.done && !shift.exploring) sheet = '';
    const key = [
      sheet,
      muted,
      compact,
      inverted,
      s.view,
      s.onboard,
      s.auto,
      shift.done,
      shift.sky,
      shift.exploring,
      s.position === 0,
      s.timeScale,
      s.hint === 'Boarding',
    ].join();
    if (key !== previous) {
      previous = key;
      const walking = s.view === 0 || s.view === 6;
      const controlling = s.onboard && !shift.done;
      const showPrize = shift.done && !shift.exploring;
      mount.innerHTML = showPrize
        ? receipt(shift)
        : `<div id="rr-top">
         ${button('japan', 'map', 'Map')}
         <div class="rr-journey"><b>${shift.origin}</b>${icon('right')}<b>${shift.destination}</b><i id="rr-track"></i></div>
         ${button('more', 'pause', '', 0, '', 'Pause and settings')}
       </div>
       <div id="rr-bottom" class="${walking ? 'roam' : ''}">
         <div class="rr-dial"><b id="kph"></b><span>km/h</span></div>
         ${s.onboard ? button('views', 'camera', 'View') : ''}
         ${s.onboard && s.view === 2 && !s.design.freight ? button('places', 'seat', 'Seats') : ''}
         ${
           controlling
             ? hold('horn', 'horn', s.design.steam ? 'Whistle' : 'Horn') +
               button('journeyPower', 'pause', 'Stop', 0, 'rr-stop') +
               button('journeyPower', 'play', 'Go', 1, 'rr-go')
             : shift.done
               ? button('continue', 'return', 'Return', 0, 'rr-go')
               : button('action', 'walk', s.hint === 'Boarding' ? 'Boarding' : 'Board', 0, 'rr-go')
         }
       </div>
       ${walking && touch ? movePad : ''}
       ${s.view === 6 && touch ? '<div class="rr-altitude">' + hold('rise', 'up', 'Up') + hold('lower', 'down', 'Down') + '</div>' : ''}
       ${
         sheet
           ? `<div class="rr-shade"><div class="rr-paused">
         <div class="rr-heading"><h2>${sheet === 'views' ? 'Choose a view' : 'Paused'}</h2>
         ${button('dismiss', 'close', '', 0, 'rr-square', 'Close')}</div>
         <div class="rr-controls">${sheet === 'views' ? views(s) : options(s, muted, compact, inverted)}</div>
         ${button('dismiss', 'play', 'Back to ride', 0, 'rr-primary')}
         </div></div>`
           : ''
       }`;
    }
    if ($('kph')) {
      const v = Math.round(s.speed);
      if ($('kph').textContent !== String(v)) $('kph').textContent = v;
      $('rr-track').style.width = Math.max(0, Math.min(100, s.position / shift.km / 10)) + '%';
      const remaining = shift.km * 1000 - s.position;
      const arriving = remaining < Math.max(7, (s.speed * s.speed) / 22);
      mount.dataset.motion = shift.done
        ? 'arrived'
        : s.auto && !arriving
          ? 'moving'
          : v > 0
            ? 'braking'
            : 'ready';
    }
  }
  return {
    refresh,
    gallery: $('gallery'),
    insets: () => [0, 0],
    get settingsOpen() {
      return !!sheet;
    },
    get paused() {
      return !!sheet;
    },
    options() {
      sheet = sheet ? '' : 'more';
    },
    toggle() {
      sheet = sheet ? '' : 'views';
    },
    menu(name) {
      if (['views', 'more'].includes(name)) {
        sheet = name;
        return true;
      }
      if (name === 'dismiss') {
        sheet = '';
        return true;
      }
      if (!['sound', 'quality', 'sky', 'dragDirection', 'warp'].includes(name)) sheet = '';
      return false;
    },
  };
}
