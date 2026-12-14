import { icon } from './hud.js';
import { clockText } from './strategy.js';
import { stationName, personal, starsFor } from './stopping.js';
import { approach, travel } from './scenic.js';
import { btn, img, money, n } from './playbook.js';

export const mark = `<svg class="mark" viewBox="0 0 36 36" aria-hidden="true"><path d="M18 1 35 18 18 35 1 18Z" fill="#ffcf56" stroke="#51380a" stroke-width="1.5"/><circle cx="18" cy="18" r="8.5" fill="none" stroke="#322917" stroke-width="4.5"/></svg>`;
const stars = (value) =>
  `<span class="stop-stars" data-stars="${value}" aria-label="${value} stars">${[1, 2, 3].map((i) => `<span class="${i <= value ? 'earned' : ''}">${icon('star')}</span>`).join('')}</span>`;
const distance = (cm) =>
  !cm
    ? 'On the mark'
    : (Math.abs(cm) >= 100 ? (Math.abs(cm) / 100).toFixed(2) + ' m' : Math.abs(cm) + ' cm') +
      (cm < 0 ? ' short' : ' past');
export function leaderboard(game) {
  const results = game.s.stops ?? [];
  const total = results.reduce((sum, r) => sum + starsFor(r.cm), 0);
  return `<div class="jp-caption jp-between">Station stops <span>${total} / ${game.hubs.size * 3} stars</span></div>
    ${btn('challenge:0:0', mark + ' Stop challenge ' + icon('right'), 'jp-flat stop-link')}
    ${results.map((r) => `<div class="station-best"><span><b>${r.station}</b><small>${game.models[r.model].code} · ${distance(r.cm)}</small></span>${stars(starsFor(r.cm))}</div>`).join('')}`;
}
export function stopBriefing(root, game, enter) {
  const dialog = document.createElement('dialog');
  dialog.id = 'station-briefing';
  dialog.setAttribute('aria-label', 'Station stop challenge');
  root.append(dialog);
  let plan;
  function show(home, slot) {
    plan = approach(game, home, slot);
    if (!plan) return false;
    const to = stationName(game.routes, plan);
    const model = game.models[plan.model];
    const best = personal(game, to);
    const time = [
      plan.minutes >= 60 ? Math.floor(plan.minutes / 60) + ' h' : '',
      plan.minutes % 60 ? (plan.minutes % 60) + ' min' : '',
    ]
      .filter(Boolean)
      .join(' ');
    const change = [
      plan.cash ? (plan.cash > 0 ? '+' : '') + money(plan.cash) : '',
      plan.rail ? '+' + plan.rail + ' rail' : '',
    ]
      .filter(Boolean)
      .join(' · ');
    dialog.innerHTML = `<div class="jp-between">
      <h2>Stop at ${to}</h2>
      <button data-stop="cancel" class="jp-glyph" aria-label="Close">${icon('close')}</button></div>
      <div class="station-poster">${img(model)}
        <span><small>${n(plan.load)}${model.freight ? ' t' : ' riders'}</small><b>${model.title}</b></span>
      </div>
      <div class="station-rule">
        ${mark}<div><strong>Stop at the diamond</strong><small>Slide to green for 30 km/h. Slide again when the target moves.</small></div>
      </div>
      <div class="station-stars">
        ${['3 m', '1 m', '25 cm'].map((text, i) => `<span>${stars(i + 1)}<b>${text}</b></span>`).join('')}
      </div>
      <div class="station-reward">${best ? 'Best here · ' + distance(best.cm) + ' · ' + starsFor(best.cm) + '/3 stars' : 'Earn ¥2m per new star and 1 rail for all three'}</div>
      <div class="station-pay jp-between">
        <span>Take the cab<small>Day ${plan.day} · ${clockText(plan.clock)}</small></span>
        <span>${time ? 'In ' + time : 'Now'}<small>${change || 'No change in cash'}</small></span>
      </div>
      <div class="jp-actions">
        <button data-stop="cancel">Back</button>
        <button class="jp-primary" data-stop="take">${icon('cab')} ${time ? 'Advance & drive' : 'Drive now'}</button>
      </div>`;
    dialog.showModal();
    return true;
  }
  dialog.addEventListener('click', (e) => {
    const action = e.target.closest('[data-stop]')?.dataset.stop;
    if (action === 'cancel' || e.target === dialog) dialog.close();
    if (action !== 'take') return;
    const t = travel(game, plan);
    dialog.close();
    if (t) enter(t, plan);
  });
  return {
    show,
    get open() {
      return dialog.open;
    },
  };
}

// The real vehicle supplies pressure, remaining distance and stopping
// prediction. Only the brake lever is an input to the model.
export function stoppingDesk(ui, core, leave, report, dock, cue) {
  const desk = document.createElement('section');
  desk.id = 'braking';
  desk.hidden = true;
  ui.append(desk);
  let line,
    lever,
    field,
    target,
    remaining,
    kph,
    caption,
    advice,
    handle,
    flag,
    percent,
    board,
    entry,
    done = false,
    held = false,
    last;
  const command = (name, n = 0) => core.command(name, n);
  const clamp = (x) => Math.min(1, Math.max(0, x));
  // Near the green band the cab compresses the requested movement for
  // precision. Keep incremental inputs in finger space to avoid trapping
  // a stick or arrow key inside that band.
  let requested = 0;
  function pressure(v) {
    if (done) return;
    requested = clamp(v);
    command('pressure', Math.round(requested * 10000));
    command('beginStop');
  }
  const move = (delta) => pressure(requested + delta);
  function seek(event) {
    const box = field.getBoundingClientRect();
    pressure((event.clientX - box.left) / box.width);
  }
  function start(run) {
    line = run;
    desk.hidden = false;
    ui.dataset.stopping = '';
    desk.innerHTML = `<div class="stop-header">
      <button data-brake="leave" aria-label="Company map">${icon('left')}</button>
      <div>${mark}<span><small>STATION STOP</small><b>${run.destination}</b></span></div>
      <button data-brake="dock">${icon('pilot')} Auto</button>
    </div>
    <div class="brake-readings">
      <div><b class="kph"></b><small>km/h</small></div><div><b class="remain"></b><small>to target</small></div>
    </div>
    <div class="brake-panel">
      <div class="stop-steps"><span>1 · Enter at 30 km/h</span><span>2 · Stop on target</span></div>
      <div class="stop-goal"><span>${mark}<b></b></span><output></output></div>
      <div class="brake-lever" tabindex="0" role="slider" aria-label="Brake pressure" aria-valuemin="0" aria-valuemax="100">
        <div class="brake-field">
          <i class="brake-range"></i><i class="lever-handle"><i></i></i>
        </div>
      </div>
      <div class="brake-footer"><span>Release</span><b></b><span>Full brake</span></div>
    </div>
    <div class="stop-report" hidden></div>`;
    const child = (selector) => desk.querySelector(selector);
    lever = child('.brake-lever');
    entry = child('.stop-steps span');
    field = child('.brake-field');
    target = child('.brake-range');
    handle = child('.lever-handle');
    caption = child('.stop-goal b');
    remaining = child('.remain');
    kph = child('.kph');
    advice = child('output');
    percent = child('.brake-footer b');
    board = child('.stop-report');
    lever.onpointerdown = (e) => {
      if (done || held !== false) return;
      e.preventDefault();
      lever.focus({ preventScroll: true });
      held = e.pointerId;
      lever.setPointerCapture(held);
      seek(e);
    };
    lever.onpointermove = (e) => {
      if (e.pointerId === held) seek(e);
    };
    lever.onlostpointercapture = () => {
      held = false;
    };
    reset();
  }
  function reset() {
    done = false;
    held = false;
    requested = 0;
    desk.dataset.step = 'entry';
    desk.dataset.phase = 'ready';
    delete desk.dataset.done;
    board.hidden = true;
    command('retryStop');
    last = null;
    update(core.status());
  }
  function end() {
    line = null;
    held = false;
    delete ui.dataset.stopping;
    desk.hidden = true;
    desk.replaceChildren();
  }
  function accept() {
    if (!line) return;
    const current = core.status();
    command('dock');
    end();
    dock(current);
  }
  desk.addEventListener('click', (event) => {
    const action = event.target.closest('[data-brake]')?.dataset.brake;
    if (action === 'leave') leave();
    if (action === 'retry') reset();
    if (action === 'dock') accept();
  });
  function finish(q) {
    const result = report(q);
    done = true;
    desk.dataset.done = '';
    const { stars: value, cash, rail, improved, cm } = result;
    if (value) cue([554, 659, 831, 1109].slice(0, value + 1));
    const verdict = q.rescued
      ? 'Auto finished the stop'
      : value === 3
        ? 'Right on target'
        : value
          ? 'On the platform'
          : 'A little early';
    const reward = improved
      ? [cash ? '+' + money(cash) : 'Personal best', rail ? '+1 rail' : ''].filter(Boolean).join(' · ')
      : '';
    board.innerHTML = `<div class="stop-result">
      ${stars(value)}
      <h2>${verdict}</h2>
      <b>${q.rescued ? 'Brake earlier next time' : distance(cm)}</b>
      <small>${reward ? 'Keep this run for ' + reward : value ? line.destination + ' · ' + line.manifest : 'Try a little less brake'}</small>
      <div><button data-brake="retry">${icon('undo')} Retry</button>
      <button class="primary" data-brake="dock">Keep run ${icon('right')}</button></div></div>`;
    board.hidden = false;
    if (lever.matches(':focus-visible')) board.querySelector('.primary').focus({ preventScroll: true });
  }
  function update(s) {
    const q = s.stop;
    if (!line || !q) return;
    if (last?.entryKph < 0 && q.entryKph >= 0 && !q.rescued) cue([988, 740]);
    last = q;
    const error = q.error;
    const entering = q.entryKph < 0;
    desk.dataset.step = entering ? 'entry' : 'stop';
    entry.textContent = entering ? '1 · Enter at 30 km/h' : 'Entry · ' + Math.round(q.entryKph) + ' km/h';
    const on = Math.abs(error) <= (entering ? 4 : 3);
    flag = q.rescued ? 'auto' : !q.running ? 'ready' : on ? 'good' : error > 0 ? 'more' : 'less';
    desk.dataset.phase = flag;
    kph.textContent = s.speed < 10 ? s.speed.toFixed(1) : Math.round(s.speed);
    remaining.textContent = Math.max(0, q.remaining).toFixed(q.remaining < 10 ? 1 : 0) + ' m';
    caption.textContent = {
      auto: 'Auto braking',
      ready: 'Slide to green',
      good: 'Hold it here',
      more: 'More brake →',
      less: '← Less brake',
    }[flag];
    advice.textContent = !q.running
      ? 'Ready'
      : q.rescued
        ? 'Too late'
        : entering
          ? on
            ? 'On target'
            : error > 0
              ? 'Too fast'
              : 'Too slow'
          : Math.abs(error) < 0.25
            ? 'On target'
            : Math.abs(error) > 999
              ? 'Coasting'
              : distance(Math.round(error * 100));
    target.style.left = 100 * q.guide + '%';
    handle.style.left = 100 * q.pressure + '%';
    field.style.setProperty('--pressure', 100 * q.pressure + '%');
    percent.textContent = Math.round(q.pressure * 100) + '%';
    lever.setAttribute('aria-valuenow', String(Math.round(q.pressure * 100)));
    if (q.finished && !done) finish(q);
  }
  function key(code) {
    if (code === 'Escape') leave();
    else if (code === 'KeyR') reset();
    else if (code === 'KeyA' || (code === 'Enter' && done)) accept();
    else if (!done && last) {
      if (code === 'Space' || code === 'Enter') command('beginStop');
      if (['ArrowLeft', 'ArrowRight', 'ArrowDown', 'ArrowUp'].includes(code))
        move(['ArrowLeft', 'ArrowDown'].includes(code) ? -0.015 : 0.015);
    }
  }
  return { start, end, update, key, move };
}
