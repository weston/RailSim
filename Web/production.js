import { buildTime, installation, steps, dolly } from './works-motion.js';
import { icon } from './hud.js';

export function testTrip(model, index, order = false) {
  const km = 18;
  const path = [
    [137.394, 34.828],
    [137.332, 34.854],
    [137.267, 34.864],
    [137.201, 34.851],
  ];
  // Fictional proving road near Toyokawa. Straight and level through the
  // works, a rolling middle section and a flat approach to the far station.
  const profile = Array.from({ length: Math.ceil((km * 1000) / 160) + 1 }, (_, i) => {
    const rise = i < 15 || i > 96 ? 0 : Math.sin((Math.PI * (i - 15)) / 81) ** 2;
    const structure = i >= 37 && i < 45 ? 1 : i >= 69 && i < 78 ? 2 : 0;
    return [106 * rise, -0.27 + 0.17 * rise, structure, 110 * rise, 206 * rise, false];
  });
  return {
    factory: true,
    order,
    filming: true,
    seconds: 0,
    paused: false,
    install: installation(0),
    t: { model: index, load: 0 },
    edge: -1,
    reverse: false,
    origin: 'Trainworks',
    destination: 'Mikawa',
    service: 'Proving ground',
    code: model.code,
    limit: model.speed,
    km,
    seed: 7821,
    track: 0,
    tracks: 1,
    path,
    profile,
    start: 0,
    end: 2,
    platform: true,
    progress: 0,
    manifest: 'Test run',
    crowd: 0,
    industry: [0, 0],
    works: [0, 0],
    sky: 0,
    done: false,
  };
}

export function manufacturing(ui, models, done, leave) {
  const tour = document.createElement('section');
  tour.id = 'assembly-tour';
  ui.append(tour);
  tour.hidden = true;
  let stock,
    run,
    range,
    caption,
    badge,
    previous = -1;
  function refresh() {
    const i = steps.findLastIndex(([start]) => start <= run.seconds);
    if (i !== previous) {
      caption.textContent = run.delivery && i === steps.length - 1 ? 'Ready to ride' : steps[i][1];
      badge.textContent = '0' + (i + 1) + ' / 05';
      previous = i;
    }
    range.value = run.seconds;
    run.install = installation(run.seconds);
  }
  function pause(on) {
    run.paused = on;
    const key = tour.querySelector('[data-take=toggle]');
    key.innerHTML = icon(on ? 'play' : 'pause');
    key.setAttribute('aria-label', on ? 'Play' : 'Pause');
  }
  function start(shift) {
    run = shift;
    stock = models[shift.t.model];
    previous = -1;
    tour.innerHTML = `<div class="works-name">
      <button data-take="back" aria-label="Return">${icon('left')}</button>
      <span><small>TRAINWORKS</small><b>${stock.title}</b></span>
    </div>
    <div class="works-playback">
      <div><strong></strong><small></small></div>
      <div><button data-take="toggle"></button>
      <input aria-label="Assembly time" type="range" min="0" max="${buildTime}" step=".01" value="0">
      <button data-take="finish">Skip ${icon('right')}</button></div>
    </div>`;
    tour.hidden = false;
    ui.dataset.assembly = '';
    range = tour.querySelector('input');
    caption = tour.querySelector('strong');
    badge = tour.querySelector('.works-playback small');
    range.addEventListener('input', () => {
      run.seconds = +range.value;
      pause(true);
      refresh();
    });
    pause(false);
    refresh();
  }
  function close() {
    delete ui.dataset.assembly;
    tour.hidden = true;
    tour.replaceChildren();
    run = null;
  }
  function finish() {
    if (!run) return;
    run.filming = false;
    run.seconds = buildTime;
    run.install = installation(buildTime);
    close();
    done();
  }
  tour.addEventListener('click', (e) => {
    const op = e.target.closest('[data-take]')?.dataset.take;
    if (!run) return;
    if (op === 'back') return leave();
    if (op === 'finish') return finish();
    if (op === 'toggle') {
      if (run.seconds === buildTime) run.seconds = 0;
      pause(!run.paused);
    }
  });
  return {
    start,
    close,
    finish,
    key(code) {
      if (!run) return;
      if (code === 'Escape') leave();
      else if (code === 'Space') pause(!run.paused);
      else if (code === 'Enter') finish();
    },
    capture(dt, aspect) {
      if (!run) return;
      if (!run.paused) {
        run.seconds = Math.min(buildTime, run.seconds + dt);
        if (run.seconds === buildTime) {
          finish();
          return;
        }
      }
      refresh();
      return dolly(run.seconds, stock, aspect, run.delivery);
    },
  };
}
