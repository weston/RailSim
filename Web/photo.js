import { icon } from './hud.js';

// A camera tool within a trip. Captures the renderer output before the
// browser discards the WebGL buffer, keeping the controls off the image.
export function photoMode(ui, canvas, notify, onFreeze) {
  const strip = document.createElement('div');
  strip.className = 'film glass';
  strip.hidden = true;
  strip.innerHTML = `
    <button aria-label="Close photo mode" data-shot="exit">${icon('close')}</button>
    <button aria-label="Play" data-shot="time">${icon('play')}</button>
    <input type="range" aria-label="Zoom" min="1" max="3.6" step=".05" value="1">
    <button aria-label="Save photo" data-shot="capture">${icon('camera')}</button>`;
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
  function toggle(open) {
    active = open;
    frozen = open;
    if (open) ui.append(strip);
    else strip.remove();
    strip.hidden = !open;
    ui.toggleAttribute('data-photo', open);
    slider.value = 1;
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
  };
}
