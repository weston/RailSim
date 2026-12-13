import { file } from './files.js';
import start from './core.mjs';
import { createScene } from './scene.js';
import { createJapan } from './japan.js';
import { createHud } from './hud.js';

const $ = (id) => document.getElementById(id);
const canvas = $('world');
const storageKey = 'DreamRail.Midori.company-v2';
const dragKey = 'DreamRail.invertVerticalDrag';
const progress = (text) => {
  $('progress').textContent = text;
};
const notice = (text) => {
  $('notice').hidden = false;
  $('notice').textContent = text;
};

function storage(core) {
  let previous,
    writable = true;
  try {
    previous = localStorage.getItem(storageKey);
    if (previous !== null && !core.restore(previous)) {
      writable = false;
      notice('This company save could not be read. Autosave is off to protect the original.');
    }
  } catch {
    writable = false;
    notice('Local storage is unavailable. This session will not be saved.');
  }
  return () => {
    if (!writable) return;
    try {
      if (localStorage.getItem(storageKey) !== previous) {
        writable = false;
        notice('Another tab saved this company. Reload to use its progress.');
        return;
      }
      const data = core.save();
      localStorage.setItem(storageKey, data);
      previous = data;
    } catch {
      writable = false;
      notice('Unable to save. Check browser storage.');
    }
  };
}

// Queue short blocks of the same synthesized audio as the native player.
// A user gesture must enable the audio context before any sounds are played.
function audio(core) {
  let context,
    cursor = 0,
    muted = false,
    horn = false,
    playing = false;
  function unlock() {
    if (muted || document.hidden || !window.AudioContext) return;
    if (!context) {
      context = new AudioContext();
      setInterval(() => {
        if (context.state !== 'running' || !playing || muted || document.hidden) return;
        const now = context.currentTime;
        cursor = Math.max(cursor, now);
        while (cursor < now + 0.085) {
          const pcm = core.samples(context.sampleRate, horn);
          const buffer = context.createBuffer(1, pcm.length, context.sampleRate);
          buffer.copyToChannel(pcm, 0);
          const source = context.createBufferSource();
          source.buffer = buffer;
          source.connect(context.destination);
          source.start(cursor);
          cursor += buffer.duration;
        }
      }, 25);
    }
    if (context.state === 'suspended') context.resume().catch(() => {});
  }
  return {
    unlock,
    get muted() {
      return muted;
    },
    toggle() {
      muted = !muted;
      if (muted) context?.suspend();
      else unlock();
    },
    update(ride, whistle) {
      playing = ride;
      horn = whistle;
    },
  };
}

async function play() {
  const core = await start({ locateFile: file });
  const saveLocal = storage(core);
  let inverted = false;
  try {
    inverted = localStorage.getItem(dragKey) === 'true';
  } catch {
    // Keep the control usable in browsers that block storage.
  }
  const catalog = core.catalogue();
  const hud = createHud(catalog),
    sound = audio(core);
  let scene,
    shift,
    opening = false,
    onMap = true;
  const japan = createJapan(catalog, enter, notice);
  function save() {
    if (onMap || shift) japan.save();
    else saveLocal();
  }
  async function enter(mode, run) {
    if (opening) return;
    opening = true;
    try {
      if (!scene) {
        $('loading').hidden = false;
        progress('Preparing the 3D railway');
        scene = await createScene(canvas, core, catalog, progress);
      }
      if (run) {
        if (!core.beginRun(run.t.model, run.limit, run.t.load, mode === 'drive')) return;
        shift = run;
        if (!core.useRoute(run)) throw Error('Could not prepare this survey. Return to the map.');
      } else core.command(mode === 'test' ? 'test' : 'manage', 0);
      clear();
      onMap = false;
      $('japan').hidden = true;
      $('ui').hidden = canvas.hidden = false;
      refresh();
    } catch (e) {
      console.error(e);
      notice(e.message);
      if (shift) {
        scene?.release();
        core.endRun();
      }
      shift = null;
      onMap = true;
      $('ui').hidden = canvas.hidden = true;
      japan.show();
    } finally {
      opening = false;
      $('loading').hidden = true;
      last = performance.now();
    }
  }
  function toMap() {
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
    drag,
    dx = 0,
    dy = 0,
    wasEditing = false,
    dirty = true;
  let last = performance.now(),
    uiTime = 0,
    saveTime = last;
  function refresh() {
    state = core.status();
    state.shift = shift;
    scene.sync(state);
    hud.refresh(state, sound.muted, scene.compact, inverted);
    dirty = true;
  }
  function act(name, value = 0) {
    if (onMap) return;
    if (name === 'japan' || (shift && ['manage', 'home', 'test'].includes(name))) return toMap();
    if (shift && name === 'gallery') return;
    if (shift && name === 'sky') {
      shift.sky = (shift.sky + 1) % 5;
      refresh();
      return;
    }
    if (shift && name === 'continue') {
      const mode = shift.t.waiting ? 'map' : 'ride';
      const next = shift.t;
      toMap();
      if (mode === 'ride') japan.visit(next, mode);
      return;
    }
    if (shift && name === 'view' && value === 1 && state.auto) core.command('auto', 0);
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
  document.addEventListener('pointerdown', (event) => {
    if (onMap && !event.target.closest('[data-j^=drive],[data-j^=ride]')) return;
    sound.unlock();
    const hold = event.target.closest('[data-hold]');
    if (hold) {
      event.preventDefault();
      hold.setPointerCapture(event.pointerId);
      pressed.set(event.pointerId, hold.dataset.hold);
    } else if (event.target === canvas && !state.office) {
      drag = { id: event.pointerId, x: event.clientX, y: event.clientY };
      canvas.setPointerCapture(drag.id);
    }
  });
  canvas.addEventListener('pointermove', (event) => {
    if (drag?.id !== event.pointerId) return;
    dx -= (event.clientX - drag.x) * 0.004;
    dy += (drag.y - event.clientY) * (inverted ? -0.004 : 0.004);
    drag.x = event.clientX;
    drag.y = event.clientY;
    dirty = true;
  });
  function release(event) {
    pressed.delete(event.pointerId);
    if (drag?.id === event.pointerId) drag = null;
  }
  for (const type of ['pointerup', 'pointercancel']) window.addEventListener(type, release);
  const clear = () => {
    keys.clear();
    pressed.clear();
    drag = null;
    sound.update(false, false);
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
      save();
    }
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
        KeyA: s.view === 0 ? null : 'auto',
      }[code];
      if (op) act(op);
      if (/^Digit[1-5]$/.test(code)) act('view', Number(code.at(-1)) % 5);
      if (code === 'KeyC' && s.onboard) act('view', 1);
    }
  }
  window.addEventListener('keydown', (event) => {
    if (event.metaKey || event.ctrlKey || event.altKey || opening) return;
    if (onMap) {
      if (event.code === 'Space' && event.target.closest('button')) return;
      if (!event.repeat) japan.shortcut(event.code);
      return;
    }
    sound.unlock();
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
    const down = pad.buttons.map((b) => b.pressed),
      hit = (i) => down[i] && !lastPad[i];
    const axis = (i) => (Math.abs(pad.axes[i]) > 0.14 ? pad.axes[i] : 0);
    if (hit(0)) sound.unlock();
    if (hud.gallery.open) {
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
      if (hit(0)) act('action');
      if (hit(1)) act(state.active >= 0 || !state.onboard ? 'manage' : 'home');
      if (hit(2)) shortcut('KeyO');
      if (hit(3)) shortcut('KeyC');
      if (hit(5)) act('view', state.view === 3 ? 4 : 3);
      if (hit(12)) act('auto');
      if (hit(14)) act('view', 2);
      dx -= axis(2) * dt * 1.9;
      dy -= axis(3) * dt * 1.9;
    }
    lastPad = down;
    return { forward: -axis(1), side: axis(0), power: down[7], brake: down[6], horn: down[4] };
  }

  function frame(now) {
    const dt = Math.min(0.25, Math.max(0, (now - last) / 1000));
    last = now;
    if (!document.hidden && !opening) {
      if (onMap) japan.tick(dt);
      if (onMap) {
        requestAnimationFrame(frame);
        return;
      }
      const pad = gamepad(dt),
        held = new Set(pressed.values());
      const manual = !state.office && !state.editing;
      const power = manual && (keys.has('ArrowUp') || held.has('power') || !!pad.power);
      const brake =
        manual && (keys.has('ArrowDown') || keys.has('Space') || held.has('brake') || !!pad.brake);
      sound.update(manual, keys.has('KeyH') || held.has('horn') || !!pad.horn);
      const camera = core.step(
        dt,
        +keys.has('KeyW') - keys.has('KeyS') + (pad.forward || 0),
        +keys.has('KeyD') - keys.has('KeyA') + (pad.side || 0),
        power,
        brake,
        dx,
        dy,
      );
      dx = dy = 0;
      // Copy this borrowed view before sync can allocate new Wasm memory.
      const cam = camera.slice();
      state = core.status();
      if (shift) {
        japan.tick(dt, shift, state);
        if (state.position >= shift.km * 1000 - 2 && state.speed < 0.05) japan.deliver(shift);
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
        const [left, bottom] = hud.insets(state);
        scene.render(cam, dt, left, bottom, state.office && !state.rate);
        dirty = false;
      }
    }
    requestAnimationFrame(frame);
  }
  canvas.hidden = true;
  japan.show();
  frame(performance.now());
  $('loading').hidden = true;
}

play().catch((error) => {
  console.error(error);
  progress(error.message || 'Could not start DreamRail. Reload the page to try again.');
  $('loading').querySelector('progress').hidden = true;
});
