import { audio } from './soundscape.js';
import { boarding } from './boarding.js';
import { file } from './files.js';
import catalog from './catalogue.js';
import { createJourneys } from './journeys.js';
import { createRideHud } from './ride-hud.js';
import { nextRideView, rideViews } from './rides.js';
import { createHud } from './hud.js';
import { photoMode } from './photo.js';
import { cameraInput, exterior } from './lens.js';
import { conditions } from './weather.js';
import { cabinPicker } from './cabin.js';
import { manufacturing } from './production.js';
import { midoriSlot } from './saves.js';
import { importPreferences } from './legacy.js';

const $ = (id) => document.getElementById(id);
const canvas = $('world');
const dragKey = 'kaitrain2.invertVerticalDrag';
const progress = (text) => {
  $('progress').textContent = text;
};
const notice = (text) => {
  $('notice').hidden = false;
  $('notice').textContent = text;
};

let engineReady;
function loadEngine() {
  // A first look in the shop can warm the same simulation used later by
  // a departure. A failed or interrupted initial download is retryable.
  return (engineReady ??= import('./core.mjs')
    .then(({ default: start }) => start({ locateFile: file }))
    .catch((error) => {
      engineReady = null;
      throw error;
    }));
}
async function play() {
  importPreferences();
  const rides = new URL(location.href).searchParams.get('mode') !== 'tycoon';
  // The map, collection and game saves use the catalogue exported by the
  // same build. Defer WebAssembly, elevation data and WebGL until a ride.
  let core, company, challenges, rideTrip;
  if (!rides)
    [core, company, challenges] = await Promise.all([
      loadEngine(),
      import('./japan.js'),
      import('./station-game.js'),
    ]);
  const midori = rides ? null : midoriSlot(core, notice);
  const lobby = $(rides ? 'rides' : 'japan');
  let inverted = false;
  try {
    inverted = localStorage.getItem(dragKey) === 'true';
  } catch {
    // Keep the control usable in browsers that block storage.
  }
  // The ordinary 10 Hz speedometer can lag by one tick. Capture its final
  // reading on the same event as the pause, even during accelerated travel.
  const film = photoMode(
    $('ui'),
    canvas,
    notice,
    () => hud.refresh(state, sound.muted, scene.compact, inverted),
    (thumb) => japan.postcard(shift, thumb),
  );
  const hud = rides ? createRideHud() : createHud(catalog),
    sound = audio((rate, horn) => core.samples(rate, horn), catalog.models);
  let scene,
    shift,
    opening = false,
    onMap = true;
  const japan = rides
    ? createJourneys(catalog, enter, notice, sound, loadEngine, () => inverted)
    : company.createJapan(catalog, enter, notice, midori);
  const brakes = challenges?.stoppingDesk(
    $('ui'),
    core,
    toMap,
    (q) => japan.mark(shift, q),
    (current) => {
      japan.accept(shift, current);
      clear();
      refresh();
    },
    sound.cue,
  );
  const tour = manufacturing(
    $('ui'),
    catalog.models,
    () => {
      if (shift?.delivery) return toMap();
      clear();
      if (!state.openDoor) core.command('doors', 0);
      refresh();
    },
    toMap,
  );
  function save() {
    if (rides || onMap || shift) japan.save();
    else midori.write();
  }
  let walletTimer,
    waitingForScene = false;
  async function enter(mode, run) {
    if (opening) return;
    if (run || mode === 'test') sound.unlock();
    opening = true;
    lobby.inert = true;
    let ticket,
      loadingCode = false;
    try {
      const first = !scene;
      let createScene, palette;
      if (!scene) {
        $('loading').hidden = false;
        if (mode === 'ticket') ticket = boarding(run);
        progress('Preparing the railway');
        loadingCode = true;
        const jobs = [core ?? loadEngine(), import('./scene.js'), rides ? import('./ride-trip.js') : null];
        const [engine, graphics, service] = await Promise.all(ticket ? jobs.map(ticket.engine) : jobs);
        loadingCode = false;
        core = engine;
        rideTrip = service?.rideTrip;
        createScene = graphics.createScene;
        palette = core.surfaces(0);
      }
      if (mode === 'ticket') {
        run = rideTrip(run);
        mode = run.running ? 'ride' : 'drive';
        japan.save();
      }
      sound.prepare(run);
      if (run) {
        if (!core.beginRun(run.t.model, run.limit, run.t.load, mode === 'drive'))
          throw Error('Could not start the train.');
        shift = run;
        if (!core.useRoute(run)) throw Error('Could not prepare this survey. Return to the map.');
        if (rides && !run.running && run.progress > 0) core.command('journeyPower', 0);
        if (run.view != null && !run.platform) core.command('view', run.view);
        if (run.lookout && !core.lookout(...run.lookout)) throw Error('This view is unavailable.');
      } else core.command(mode === 'test' ? 'test' : 'manage', 0);
      if (first)
        scene = await createScene(canvas, core, catalog, progress, { run, palette, watch: ticket?.artwork });
      else {
        const pending = scene.prepare(run);
        if (pending) {
          $('loading').hidden = false;
          progress('Preparing the scenery');
          await pending;
        }
      }
      if (run?.edge === 41 && !run.short) {
        $('loading').hidden = false;
        progress('Preparing the Seto Inland Sea');
        await scene.inlet();
      }
      clear();
      camera.reset();
      onMap = false;
      lobby.hidden = true;
      $('ui').hidden = canvas.hidden = false;
      refresh();
      if (run?.place && run.view === 2 && !run.platform && core.sit(...run.place)) refresh();
      if (first) {
        progress('Finishing the lighting');
        await scene.preload();
      }
      if (run?.lookout && !run.yard) film.toggle(true);
      if (run?.filming) tour.start(run);
      if (run?.approach) {
        // The first real draw also builds shadow maps, environment probes
        // and driver instruments. Finish it before taking the first input.
        $('loading').hidden = false;
        scene.render(core.step(0, 0, 0, false, false, 0, 0).slice(), 0, 0, 0, true);
        await new Promise(requestAnimationFrame);
        brakes.start(run);
      }
    } catch (e) {
      film.toggle(false);
      tour.close();
      brakes?.end();
      console.error(e);
      sound.park();
      if (!rides) notice(e.message);
      if (shift) {
        scene?.release();
        core.endRun();
      }
      japan.leave();
      shift = null;
      onMap = true;
      $('ui').hidden = canvas.hidden = true;
      japan.show();
      if (rides) japan.loadFailed(loadingCode, mode === 'test', e);
    } finally {
      ticket?.close();
      lobby.inert = false;
      opening = false;
      $('loading').hidden = true;
      last = performance.now();
      if (walletTimer || waitingForScene) {
        waitingForScene = false;
        clearTimeout(walletTimer);
        walletTimer = undefined;
        requestAnimationFrame(frame);
      }
    }
  }
  function toMap() {
    tour.close();
    brakes?.end();
    sound.park();
    film.toggle(false);
    if (shift) japan.leave();
    save();
    if (shift) {
      scene?.release();
      core.endRun();
    }
    shift = null;
    clear();
    onMap = true;
    $('ui').hidden = canvas.hidden = true;
    japan.show();
  }
  const keys = new Set(),
    pressed = new Map();
  let state,
    score,
    places,
    dx = 0,
    dy = 0,
    wasEditing = false,
    dirty = true;
  let last = performance.now(),
    uiTime = 0,
    saveTime = last;
  const camera = cameraInput(
    canvas,
    () =>
      onMap || hud.paused || shift?.filming || shift?.approach || (rides && shift?.done) ? null : state?.view,
    film,
    (x, y) => {
      dx -= x * 0.004;
      dy -= y * (inverted ? -0.004 : 0.004);
      dirty = true;
    },
  );
  function refresh() {
    state = core.status();
    state.shift = shift;
    scene.sync(state);
    if (
      state.view === 2 &&
      state.onboard &&
      state.seatCar < 0 &&
      catalog.models[state.design.series].code === 'N700S'
    ) {
      const window = scene.seats()[0]?.filter((p) => p.y > 1)[1];
      if (window && core.sit(0, window.index)) {
        state = core.status();
        state.shift = shift;
      }
    }
    hud.refresh(state, sound.muted, scene.compact, inverted);
    dirty = true;
  }
  function chooseSeat(car, seat) {
    if (core.sit(car, seat)) {
      refresh();
      if (shift && !shift.factory) japan.tick(0, shift, state);
      save();
    }
  }
  function act(name, value = 0) {
    if (shift?.filming || shift?.approach) return;
    if (rides && shift) {
      if (name === 'views') {
        name = 'view';
        value = nextRideView(state.view);
      }
      if (name === 'view' && (shift.done || !rideViews.includes(value))) return;
      if (['action', 'leave', 'places'].includes(name)) return;
      if (hud.menu(name)) {
        clear();
        refresh();
        return;
      }
      if (name === 'auto') {
        name = 'journeyPower';
        value = +!state.auto;
      }
      if (name === 'journeyPower' && shift.done) return;
    }
    if (shift?.factory) {
      if (name === 'scores' && shift.done) {
        clear();
        score = japan.scores(shift.t.model, shift.order, false, toMap);
        return;
      }
      if (name === 'runTest' && !state.onboard && !shift.done) {
        if (state.hint !== 'Boarding') core.command('action', 0);
        shift.startTest = true;
        return;
      }
      if (['auto', 'action', 'warp', 'view', 'leave'].includes(name)) {
        shift.startTest = shift.speedUp = false;
      }
    }
    if (name === 'photo' && !state.office && !state.editing) {
      clear();
      if (rides) refresh();
      film.toggle(true, exterior(state.view) ? camera.target : null);
      return;
    }
    if (name === 'recenter') name = 'view';
    if (onMap) return;
    if (name === 'places' && state.view === 2) {
      clear();
      places = cabinPicker(state, scene.seats(), chooseSeat);
      return;
    }
    if (name === 'japan' || (shift && ['manage', 'home', 'test'].includes(name))) return toMap();
    if (shift && name === 'gallery') return;
    if (shift && name === 'sky') {
      if (rides) {
        if (!Number.isInteger(value) || !conditions[value]) return;
        shift.sky = value;
        japan.tick(0, shift, state);
        save();
      } else shift.sky = (shift.sky + 1) % 5;
      refresh();
      return;
    }
    if (shift && name === 'continue') {
      if (shift.factory) return toMap();
      return japan.continueRide(shift, () => {
        scene.release();
        core.endRun();
        shift = null;
      });
    }
    if (shift && !rides && name === 'view' && value === 1 && state.auto) core.command('auto', 0);
    if (name === 'gallery') {
      if (state.active >= 0 || (!state.office && state.onboard)) return;
      wasEditing = state.editing;
      if (!wasEditing && !core.command('factory', 0)) return;
      refresh();
      hud.showGallery(state);
      return;
    }
    if (name === 'group') return hud.showGallery(state, value);
    if (name === 'back' || name === 'select') {
      hud.gallery.close();
      if (name === 'back' && wasEditing) return;
      if (name === 'back') name = 'cancel';
    }
    if (name === 'previous' || name === 'nextModel') {
      value =
        (state.design.series + (name === 'previous' ? -1 : 1) + catalog.models.length) %
        catalog.models.length;
      name = 'select';
    }
    if (name === 'sound') sound.toggle();
    else if (name === 'options') hud.options();
    else if (name === 'quality') scene.quality();
    else if (name === 'dragDirection') {
      inverted = value === 1;
      try {
        localStorage.setItem(dragKey, String(inverted));
      } catch {
        notice('Drag direction changed for this session only.');
      }
    } else if (name === 'collapse') hud.toggle();
    else {
      if (!core.command(name, value)) return;
      if (['finish', 'purchase', 'fare', 'manage', 'test'].includes(name)) save();
    }
    refresh();
    if (rides && shift && ['journeyPower', 'view'].includes(name)) {
      japan.tick(0, shift, state);
      save();
    }
  }

  hud.gallery.addEventListener('cancel', (event) => {
    event.preventDefault();
    act('back');
  });
  document.addEventListener('click', (event) => {
    const button = event.target.closest('[data-action]');
    if (button) act(button.dataset.action, Number(button.dataset.value));
    else if (event.target === hud.gallery) act('back');
  });
  // Capture the two thumbs separately so looking never steals a walk or a
  // held brake. The transport root survives HUD changes at departure.
  let stick = null;
  const transport = $('transport');
  const resetStick = () => {
    stick = null;
    transport.style.removeProperty('--move-x');
    transport.style.removeProperty('--move-y');
  };
  function steer(e) {
    if (stick?.id !== e.pointerId) return;
    const x = e.clientX - stick.x,
      y = e.clientY - stick.y;
    const scale = Math.min(1 / stick.radius, 1 / Math.max(1, Math.hypot(x, y)));
    stick.side = x * scale;
    stick.forward = -y * scale;
    transport.style.setProperty('--move-x', stick.side * stick.radius + 'px');
    transport.style.setProperty('--move-y', -stick.forward * stick.radius + 'px');
  }
  transport.addEventListener('pointermove', steer);
  document.addEventListener('pointerdown', (event) => {
    if (
      onMap &&
      !event.target.closest(
        '[data-ride=drive],[data-j^=drive],[data-j^=ride],[data-j^=board],[data-j=resume],[data-trip=travel],[data-stop=take],[data-j=prototype],[data-j^="make:"]',
      )
    )
      return;
    sound.unlock();
    const pad = event.target.closest('#move-pad');
    if (pad && !stick) {
      event.preventDefault();
      const { left, top, width, height } = pad.getBoundingClientRect();
      stick = { id: event.pointerId, x: left + width / 2, y: top + height / 2, radius: width * 0.31 };
      transport.setPointerCapture(stick.id);
      steer(event);
      return;
    }
    const hold = event.target.closest('[data-hold]');
    if (hold) {
      event.preventDefault();
      transport.setPointerCapture(event.pointerId);
      hold.classList.add('pressed');
      pressed.set(event.pointerId, hold.dataset.hold);
    } else if (event.target === canvas && !state.office) {
      camera.start(event);
    }
  });
  function release(event) {
    if (stick?.id === event.pointerId) resetStick();
    const name = pressed.get(event.pointerId);
    pressed.delete(event.pointerId);
    if (name && ![...pressed.values()].includes(name))
      transport.querySelector('[data-hold="' + name + '"]')?.classList.remove('pressed');
    if (camera.release(event)) {
      if (film.active) film.touch();
      else if (!onMap && state?.view === 0) {
        const choice = scene.pick(event.clientX, event.clientY);
        if (choice === 'board') act('action');
        else if (choice) chooseSeat(choice.car, choice.index);
      }
    }
  }
  for (const type of ['pointerup', 'pointercancel', 'lostpointercapture'])
    window.addEventListener(type, release);
  const clear = () => {
    keys.clear();
    pressed.clear();
    resetStick();
    transport.querySelectorAll('.pressed').forEach((el) => el.classList.remove('pressed'));
    camera.clear();
    dx = dy = 0;
    sound.stop();
  };
  window.addEventListener('blur', clear);
  window.addEventListener('resize', () => {
    dirty = true;
  });
  window.addEventListener('pagehide', save);
  document.addEventListener('visibilitychange', () => {
    last = performance.now();
    if (document.hidden) {
      clear();
      sound.park();
      save();
    } else if (!onMap) sound.unlock();
    dirty = true;
  });
  canvas.addEventListener('webglcontextlost', (event) => {
    event.preventDefault();
    save();
    notice('The graphics connection was lost. Reload to resume your railway.');
  });

  function shortcut(code) {
    const s = state;
    if (hud.gallery.open) {
      if (code === 'PageUp' || code === 'PageDown') hud.changeGroup(s, code === 'PageDown' ? 1 : -1);
      if (code.startsWith('Arrow')) {
        const cards = [...hud.gallery.querySelectorAll('.card')];
        const columns = getComputedStyle(hud.gallery.querySelector('.cards')).gridTemplateColumns.split(
          ' ',
        ).length;
        const move = { ArrowLeft: -1, ArrowRight: 1, ArrowUp: -columns, ArrowDown: columns }[code];
        cards[
          (Math.max(0, cards.indexOf(document.activeElement)) + move + cards.length) % cards.length
        ].focus();
      }
      return;
    }
    if (code === 'Escape' && hud.settingsOpen) return act('options');
    if (camera.adjust(code)) return;
    if (rides) {
      if (hud.paused) return;
      if (code === 'Escape' && hud.shrinkMap()) return;
      if (code === 'Enter' && shift.done) return act('continue');
      if (code === 'KeyV') return act('views');
      if (code === 'Space' || (code === 'ArrowDown' && s.view !== 6)) return act('journeyPower', 0);
      if (code === 'Enter' || (code === 'ArrowUp' && s.view !== 6)) return act('journeyPower', 1);
    }
    if (code === 'KeyM' || (code === 'KeyC' && !s.onboard)) return act('gallery');
    if (s.editing) {
      const op = { ArrowLeft: 'previous', ArrowRight: 'nextModel', Enter: 'finish', Escape: 'cancel' }[code];
      if (op) act(op);
    } else if (s.office) {
      const op = { KeyB: 'test', KeyD: 'drive', KeyR: 'ride', Enter: 'purchase' }[code];
      if (op) act(op, s.focus);
      if (code === 'KeyQ' || code === 'KeyE') act('inspect', code === 'KeyQ' ? 0 : 1);
      if (code === 'Space') act('rate', s.rate ? 0 : 1);
      if (/^Digit[123]$/.test(code)) act('rate', Number(code.at(-1)));
      if (code === 'Minus' || code === 'Equal') act('fare', code === 'Minus' ? -50 : 50);
    } else {
      const op = {
        KeyB: 'manage',
        Escape: 'manage',
        KeyE: 'action',
        KeyR: s.active >= 0 ? 'manage' : 'home',
        KeyO: s.active >= 0 ? 'next' : 'doors',
        KeyA: s.view === 0 || s.view === 6 ? null : 'auto',
      }[code];
      if (op) act(op);
      if (/^Digit[1-5]$/.test(code)) act('view', Number(code.at(-1)) % 5);
      if (code === 'Digit6' && s.onboard) act('view', 6);
      if (code === 'KeyC' && s.onboard) act('view', 1);
    }
  }
  window.addEventListener('keydown', (event) => {
    if (places?.open || score?.open) return;
    if (event.metaKey || event.ctrlKey || event.altKey || opening) return;
    if (onMap) {
      if (event.target.closest('select')) return;
      if (event.code === 'Space' && event.target.closest('button')) return;
      if (!event.repeat) japan.shortcut(event.code);
      return;
    }
    sound.unlock();
    if (shift?.approach) {
      if (event.target.closest('button') && ['Space', 'Enter'].includes(event.code)) return;
      event.preventDefault();
      brakes.key(event.code);
      return;
    }
    if (shift?.filming) {
      if (event.target.closest('input,button') && event.code !== 'Escape') return;
      if (!event.repeat) tour.key(event.code);
      event.preventDefault();
      return;
    }
    if (film.active) {
      if (event.code === 'Enter' && event.target.closest('button')) return;
      if (event.code === 'Space') event.preventDefault();
      if (!event.repeat) film.key(event.code);
      return;
    }
    if (event.code === 'KeyP' && !state.office && !state.editing && !event.repeat) return act('photo');
    if (event.code === 'Enter' && event.target.closest('button')) return;
    if (event.code.startsWith('Arrow') || event.code === 'Space') event.preventDefault();
    if (event.repeat) return;
    keys.add(event.code);
    shortcut(event.code);
  });
  window.addEventListener('keyup', (event) => keys.delete(event.code));

  let lastPad = [];
  function gamepad(dt) {
    const pad = navigator.getGamepads?.()?.[0];
    if (!pad || pad.mapping !== 'standard') return {};
    const previous = lastPad;
    const down = pad.buttons.map((b) => b.pressed),
      hit = (i) => down[i] && !previous[i];
    lastPad = down;
    const axis = (i) => (Math.abs(pad.axes[i]) > 0.14 ? pad.axes[i] : 0);
    if (hit(0)) sound.unlock();
    if (shift?.approach) {
      if (hit(0)) brakes.key('Enter');
      else if (hit(1)) brakes.key('Escape');
      else if (hit(3)) brakes.key('KeyR');
      else if (hit(14) || hit(15)) brakes.key(hit(14) ? 'ArrowLeft' : 'ArrowRight');
      else if (Math.abs(axis(0)) > 0.2) brakes.move(dt * 0.36 * axis(0));
      return {};
    }
    if (shift?.filming) {
      if (hit(0)) tour.finish();
      else if (hit(1)) tour.key('Escape');
      else if (hit(9)) tour.key('Space');
      return {};
    } else if (hud.gallery.open) {
      if (hit(0)) document.activeElement?.click();
      else if (hit(1)) act('back');
      else if (hit(4) || hit(5)) hud.changeGroup(state, hit(4) ? -1 : 1);
      else if (hit(14) || hit(15)) shortcut(hit(14) ? 'ArrowLeft' : 'ArrowRight');
    } else if (state.editing) {
      if (hit(0)) act('finish');
      if (hit(1)) act('cancel');
      if (hit(3)) act('gallery');
      if (hit(4) || hit(5)) act(hit(4) ? 'previous' : 'nextModel');
    } else if (state.office) {
      if (hit(0)) act('purchase');
      if (hit(1)) act('test');
      if (hit(2)) act('ride', state.focus);
      if (hit(3)) act('gallery');
      if (hit(5)) act('drive', state.focus);
      if (hit(12)) act('rate', (state.rate + 1) % 4);
      if (hit(13) && state.trains.length) act('follow', (state.focus + 1) % state.trains.length);
      if (hit(14) || hit(15)) act('fare', hit(14) ? -50 : 50);
    } else {
      if (hit(0)) rides ? act(shift.done ? 'continue' : 'journeyPower', 1) : act('action');
      if (hit(1)) act(state.active >= 0 || !state.onboard ? 'manage' : 'home');
      if (hit(2)) shortcut('KeyO');
      if (hit(3)) shortcut('KeyC');
      if (hit(5)) {
        if (rides) act('views');
        else act('view', state.view === 3 ? 4 : state.view === 4 && state.onboard ? 6 : 3);
      }
      if (hit(12)) act('auto');
      if (hit(14) && !rides) act('view', 2);
      if (rides && state.view !== 6) {
        if (hit(7)) act('journeyPower', 1);
        if (hit(6)) act('journeyPower', 0);
      }
      dx -= axis(2) * dt * 1.9;
      dy -= axis(3) * dt * 1.9;
    }
    return { forward: -axis(1), side: axis(0), power: down[7], brake: down[6], horn: down[4] };
  }

  function frame(now) {
    // Completion callbacks move the loading indicator. Resume in enter's
    // finally block if the regular clock fired during the download.
    if (opening) {
      waitingForScene = true;
      return;
    }
    const frozen = film.frozen || !!places?.open || !!score?.open || !!hud.paused;
    const dt = frozen ? 0 : Math.min(0.25, Math.max(0, (now - last) / 1000));
    last = now;
    if (!document.hidden) {
      if (onMap) {
        japan.tick(dt);
        // The children's map draws directly on input. Only the wallet
        // needs a clock while idle. Keep Tycoon dispatch running normally.
        if (rides) {
          walletTimer = setTimeout(() => {
            walletTimer = undefined;
            frame(performance.now());
          }, 1000);
        } else requestAnimationFrame(frame);
        return;
      }
      const pad = film.active || places?.open || score?.open ? {} : gamepad(dt),
        held = new Set(pressed.values());
      // Keep polling the controller. A paused cab needs a new image only
      // after a resize or an option change, both of which set dirty.
      if (onMap || (hud.paused && !dirty)) {
        requestAnimationFrame(frame);
        return;
      }
      const manual = !state.office && !state.editing;
      const momentary = manual && (!rides || state.view === 6);
      const power = momentary && (keys.has('ArrowUp') || held.has('power') || !!pad.power);
      const brake =
        momentary && (keys.has('ArrowDown') || keys.has('Space') || held.has('brake') || !!pad.brake);
      const silent = frozen || !manual || (shift?.filming && shift.paused) || !!state.stop?.finished;
      if (silent) sound.stop();
      if (stick && state.view !== 0 && state.view !== 6) resetStick();
      if (shift) core.authority(shift.clearTo ?? -1);
      const shot = shift?.filming
        ? tour.capture(dt, canvas.clientWidth / Math.max(1, canvas.clientHeight))
        : null;
      // The final frame of a shop delivery returns directly to the map.
      // The borrowed factory scene and its train have already been released.
      if (onMap) {
        requestAnimationFrame(frame);
        return;
      }
      const framePose = core.step(
        shot ? 0 : dt,
        +keys.has('KeyW') - keys.has('KeyS') + (pad.forward || 0) + (stick?.forward || 0),
        +keys.has('KeyD') - keys.has('KeyA') + (pad.side || 0) + (stick?.side || 0),
        power || held.has('rise'),
        brake || held.has('lower'),
        dx,
        dy,
      );
      dx = dy = 0;
      // Copy this borrowed view before sync can allocate new Wasm memory.
      const cam = shot ?? framePose.slice();
      state = core.status();
      if (shift?.approach) brakes.update(state);
      else if (shift?.factory) {
        if (shift.startTest && state.hint !== 'Boarding') {
          shift.startTest = false;
          if (state.onboard && !power && !brake) {
            core.command('view', 1);
            core.command('auto', 0);
            core.command('warp', 8);
            shift.speedUp = true;
          }
        }
        if (shift.speedUp && state.position > 90) {
          shift.speedUp = false;
          if (state.auto) core.command('warp', 32);
        }
        if (!shift.done && state.trial.finished) {
          shift.done = true;
          japan.finishTest(shift, state.trial);
          act('scores');
        }
      } else if (shift && !frozen) {
        japan.tick(dt, shift, state);
        if (!shift.done && state.position >= shift.km * 1000 - 2 && state.speed < 0.05) {
          japan.deliver(shift);
          if (rides && shift.done) {
            clear();
            if (!state.openDoor) core.command('doors', 0);
            uiTime = 0;
          }
        }
      }
      state.shift = shift;
      scene.sync(state);
      if (now >= uiTime) {
        hud.refresh(state, sound.muted, scene.compact, inverted);
        uiTime = now + 100;
      }
      if (now >= saveTime + 5000) {
        save();
        saveTime = now;
      }
      const running = state.trains.length && state.rate;
      if (dirty || manual || running || state.design.steam) {
        const [left, bottom] = shot || shift?.approach ? [0, 0] : hud.insets(state);
        const zoom = shot || shift?.approach ? 1 : camera.scale(state.view, dt);
        cam[6] = (Math.atan(Math.tan((cam[6] * Math.PI) / 360) / zoom) * 360) / Math.PI;
        const pose = scene.render(cam, dt, left, bottom, frozen || (state.office && !state.rate));
        if (!silent && !score?.open)
          sound.update(state, cam, pose, keys.has('KeyH') || held.has('horn') || !!pad.horn);
        film.finish(catalog.models[state.design.series].code);
        dirty = false;
      }
    }
    requestAnimationFrame(frame);
  }
  canvas.hidden = true;
  japan.show();
  frame(performance.now());
  $('loading').hidden = true;
  if (rides) {
    window.addEventListener('hashchange', () => {
      if (onMap && !opening) japan.previewLink();
    });
    if (!japan.previewLink()) japan.resumeRetry();
  }
}

play().catch((error) => {
  console.error(error);
  progress(error.message || 'Could not start kaitrain2. Reload the page to try again.');
  $('loading').querySelector('progress').hidden = true;
});
