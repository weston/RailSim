import { icon } from './hud.js';
import { stationNames } from './wayfinding.js';
import { savings, yen } from './journeys.js';
import { rideInset } from './ride-inset.js';
import { conditions } from './weather.js';
import { file } from './files.js';

const $ = (id) => document.getElementById(id);
const button = (name, key, text, value = 0, cls = '', aria = text) =>
  `<button data-action="${name}" data-value="${value}" class="${cls}" aria-label="${aria}">${icon(key)}${text ? '<span>' + text + '</span>' : ''}</button>`;
function chooser(sky) {
  return `<div class="rr-shade rr-weather" data-action="dismiss">
   <section aria-label="Weather" role="group">
    <div class="rr-heading"><h2>Weather</h2>${button('dismiss', 'close', '', 0, 'rr-square', 'Close weather')}</div>
    <div class="rr-skies">
      ${conditions
        .map(
          (
            { name, icon: key },
            i,
          ) => `<button data-action="sky" data-value="${i}" aria-pressed="${i === sky}">
        <img src="${file('Art/Spots/sky-' + i + '.jpg')}" alt="" draggable="false">
        <span>${icon(key)}${name}</span>
        ${i === sky ? icon('check') : ''}
      </button>`,
        )
        .join('')}
    </div>
   </section>
  </div>`;
}
const movePad = `<div id="move-pad" aria-label="Move camera">${icon('up')}${icon('right')}${icon('down')}${icon('left')}
<div class="thumb">${icon('drone')}</div></div>`;
const hold = (key, ico, label) =>
  `<button data-hold="${key}" aria-label="${label}">${icon(ico)}<span>${label}</span></button>`;
const touch = matchMedia('(any-pointer: coarse)').matches;

const cameras = { 1: 'Driver', 3: 'Outside', 6: 'Fly' };
function options(s, muted, compact, inverted, showMap) {
  return (
    button('sound', muted ? 'mute' : 'sound', muted ? 'Sound off' : 'Sound on') +
    button('mapVisibility', 'map', showMap ? 'Hide map' : 'Show map') +
    button('photo', 'camera', 'Photo') +
    button('quality', 'settings', compact ? 'Light graphics' : 'High detail') +
    button(
      'dragDirection',
      inverted ? 'down' : 'up',
      inverted ? 'Drag reversed' : 'Drag normal',
      +!inverted,
    ) +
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
      <div class="rr-return">
        ${button('japan', 'map', 'Back to map', 0, 'rr-muted')}
        ${button('continue', 'return', 'Drive back', 0, 'rr-primary')}
      </div>
    </section>`;
}

export function createRideHud() {
  const mount = $('transport');
  const inset = rideInset();
  $('ui').dataset.riding = '';
  $('panel').hidden = true;
  let paused = false,
    weather = false,
    showMap = true,
    previous = '',
    route = null;
  try {
    showMap = localStorage.getItem('kaitrain2.hideRideMap') !== 'true';
  } catch {
    /* Session default. */
  }
  function refresh(s, muted, compact, inverted) {
    const shift = s.shift;
    if (!shift) return;
    if (shift !== route) {
      route = shift;
      previous = '';
      paused = false;
      weather = false;
      if (shift.delivery) mount.replaceChildren();
    }
    if (shift.delivery) return;
    if (shift.done) paused = weather = false;
    const key = [
      paused,
      weather,
      showMap,
      muted,
      compact,
      inverted,
      s.view,
      s.auto,
      shift.done,
      shift.sky,
      s.timeScale,
    ].join();
    if (key !== previous) {
      previous = key;
      mount.innerHTML = shift.done
        ? receipt(shift)
        : `<div id="rr-top">
         ${button('japan', 'home', 'Home', 0, '', 'Back to the station map')}
         <div class="rr-journey"><b>${shift.origin}</b>${icon('right')}<b>${shift.destination}</b><i id="rr-track"></i></div>
         ${button('more', 'pause', '', 0, '', 'Pause and settings')}
         ${button('weather', conditions[shift.sky].icon, 'Weather', 0, 'rr-sky', 'Weather, ' + conditions[shift.sky].name)}
       </div>
       <div id="rr-bottom" data-camera="${cameras[s.view]}">
         <div class="rr-dial"><b id="kph"></b><span>km/h</span></div>
         ${button('views', 'camera', 'View', 0, '', 'View, ' + cameras[s.view] + '. Switch camera')}
         ${hold('horn', 'horn', s.design.steam ? 'Whistle' : 'Horn')}
         ${button('journeyPower', 'pause', 'Stop', 0, 'rr-stop')}
         ${button('journeyPower', 'play', 'Go', 1, 'rr-go')}
       </div>
       ${s.view === 6 && touch ? movePad + '<div class="rr-altitude">' + hold('rise', 'up', 'Up') + hold('lower', 'down', 'Down') + '</div>' : ''}
       ${
         paused
           ? `<div class="rr-shade"><div class="rr-paused">
         <div class="rr-heading"><h2>Paused</h2>
         ${button('dismiss', 'close', '', 0, 'rr-square', 'Close')}</div>
         <div class="rr-controls">${options(s, muted, compact, inverted, showMap)}</div>
         ${button('dismiss', 'play', 'Back to ride', 0, 'rr-primary')}
         </div></div>`
           : weather
             ? chooser(shift.sky)
             : ''
       }`;
      if (!shift.done && showMap) inset.attach($('rr-top'), shift);
    }
    if ($('kph')) {
      const v = Math.round(s.speed);
      if ($('kph').textContent !== String(v)) {
        $('kph').textContent = v;
        $('kph').parentNode.toggleAttribute('data-cruising', v >= shift.limit);
      }
      const fraction = Math.max(0, Math.min(1, s.position / (shift.km * 1000)));
      $('rr-track').style.width = 100 * fraction + '%';
      if (showMap) inset.update(fraction);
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
  // The low-mounted speedometer in the steam cab sits directly above
  // the driving buttons. Measure the dock (including iOS safe area) once
  // when the layout changes, never on the per-frame speed update.
  let dock, width, height, space;
  function insets(s) {
    if (s.view !== 1 || !s.design.steam) return [0, 0];
    const controls = $('rr-bottom');
    if (!controls) return [0, 0];
    if (controls !== dock || width !== innerWidth || height !== innerHeight) {
      dock = controls;
      width = innerWidth;
      height = innerHeight;
      space = Math.min(height * 0.27, height - dock.getBoundingClientRect().top + 10);
    }
    return [0, space];
  }
  return {
    refresh,
    shrinkMap: inset.shrink,
    gallery: $('gallery'),
    insets,
    get settingsOpen() {
      return paused || weather;
    },
    get paused() {
      return paused;
    },
    options() {
      if (weather) weather = false;
      else paused = !paused;
    },
    toggle() {
      paused = !paused;
    },
    menu(name) {
      if (name === 'options') {
        this.options();
        return true;
      }
      if (name === 'weather') {
        weather = !weather;
        return true;
      }
      weather = false;
      if (name === 'mapVisibility') {
        showMap = !showMap;
        try {
          localStorage.setItem('kaitrain2.hideRideMap', String(!showMap));
        } catch {
          /* The switch still works until reload. */
        }
        return true;
      }
      if (name === 'more' || name === 'dismiss') {
        paused = name === 'more';
        return true;
      }
      if (!['sound', 'quality', 'sky', 'dragDirection', 'warp'].includes(name)) paused = false;
      return false;
    },
  };
}
