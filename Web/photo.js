import { icon } from './hud.js';

// A camera tool within a trip. Captures the renderer output before the
// browser discards the WebGL buffer, keeping the controls off the image.
export function photoMode(ui, canvas, notify, onFreeze, postcard) {
  const strip = document.createElement('div');
  strip.className = 'film glass';
  strip.hidden = true;
  strip.innerHTML = `
    <button aria-label="Close photo mode" data-shot="exit">${icon('close')}</button>
    <button aria-label="Play" data-shot="time">${icon('play')}</button>
    <input type="range" aria-label="Zoom" min="1" max="3.6" step=".05" value="1">
    <button aria-label="Save photo" data-shot="capture">${icon('camera')}</button>
    <output aria-live="polite"></output>`;
  const result = strip.querySelector('output');
  let clear;
  let active = false,
    frozen = false,
    queued = false;
  const slider = strip.querySelector('input');
  const time = strip.querySelector('[data-shot="time"]');
  function update() {
    if (frozen) onFreeze();
    time.innerHTML = icon(frozen ? 'play' : 'pause');
    time.setAttribute('aria-label', frozen ? 'Play' : 'Pause');
  }
  function toggle(open, lens = null) {
    active = open;
    frozen = open;
    if (open) ui.append(strip);
    else strip.remove();
    strip.hidden = !open;
    ui.toggleAttribute('data-photo', open);
    slider.min = lens == null ? 1 : 0.6;
    slider.value = lens ?? 1;
    result.textContent = '';
    update();
    if (open) time.focus({ preventScroll: true });
  }
  strip.addEventListener('click', (event) => {
    const action = event.target.closest('button')?.dataset.shot;
    if (action === 'time') {
      frozen = !frozen;
      update();
    }
    if (action === 'exit') toggle(false);
    if (action === 'capture') queued = true;
  });
  function finish(code) {
    if (!queued) return;
    queued = false;
    // A small print travels with the company in backups. Preserve the full
    // frame and avoid writing the high-resolution download to localStorage.
    const print = document.createElement('canvas');
    const ratio = Math.min(1, 396 / Math.max(canvas.width, canvas.height));
    print.width = Math.round(canvas.width * ratio);
    print.height = Math.round(canvas.height * ratio);
    print.getContext('2d').drawImage(canvas, 0, 0, print.width, print.height);
    let thumb = print.toDataURL('image/jpeg', 0.78);
    if (thumb.length > 49152) thumb = print.toDataURL('image/jpeg', 0.46);
    const message = postcard(thumb);
    if (message) {
      result.textContent = message;
      clearTimeout(clear);
      clear = setTimeout(() => (result.textContent = ''), 2900);
    }
    canvas.toBlob(
      (image) => {
        if (!image) {
          notify('Could not save this view. Try again at lower quality.');
          return;
        }
        const file = URL.createObjectURL(image);
        const link = document.createElement('a');
        link.href = file;
        link.download = 'DreamRail-' + code + '-' + Date.now() + '.jpg';
        document.body.append(link);
        link.click();
        link.remove();
        setTimeout(() => URL.revokeObjectURL(file), 60000);
      },
      'image/jpeg',
      0.974,
    );
  }
  return {
    toggle,
    finish,
    touch() {
      if (active) strip.hidden = !strip.hidden;
    },
    key(code) {
      if (code === 'Escape' || code === 'KeyP') toggle(false);
      else if (code === 'Space') {
        frozen = !frozen;
        update();
      } else if (code === 'Enter') queued = true;
      else if (code === 'KeyH') strip.hidden = !strip.hidden;
    },
    get active() {
      return active;
    },
    get frozen() {
      return frozen;
    },
    get zoom() {
      return active ? Number(slider.value) : 1;
    },
    set zoom(value) {
      if (active) slider.value = value;
    },
  };
}
