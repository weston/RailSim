// Change focal length, never camera position. Looking closer cannot move
// the eye through a carriage, the platform or the walls of a tunnel.
export const exterior = (view) => view === 3 || view === 4 || view === 6;
const bound = (n) => Math.max(0.6, Math.min(3.6, n));
const distance = (a, b) => Math.hypot(a.x - b.x, a.y - b.y);

export function cameraInput(canvas, current, film, look, invalidate) {
  const fingers = new Map();
  const targets = new Map();
  let lastTap,
    appleScale,
    lastView,
    showing = 1;
  const value = () => targets.get(current()) ?? 1;
  function zoom(factor, instant = false) {
    const id = current();
    if (!exterior(id) || !Number.isFinite(factor) || factor <= 0) return;
    if (film.active) {
      film.zoom = bound(film.zoom * factor);
      return;
    }
    const next = bound(value() * factor);
    targets.set(id, next);
    if (instant) showing = next;
    invalidate?.();
  }

  canvas.addEventListener(
    'wheel',
    (event) => {
      if (!exterior(current())) return;
      event.preventDefault();
      const unit = event.deltaMode === 1 ? 18 : event.deltaMode === 2 ? canvas.clientHeight : 1;
      const delta = event.deltaY * unit * (event.ctrlKey ? 0.01 : 0.002);
      zoom(Math.exp(Math.max(-2, Math.min(2, -delta))));
    },
    { passive: false },
  );

  // Safari on a Mac sends gesture events for a trackpad pinch. Where the
  // same gesture supplies touch pointers, use just the two measured points.
  for (const type of ['gesturestart', 'gesturechange', 'gestureend']) {
    canvas.addEventListener(
      type,
      (event) => {
        if (!exterior(current())) return;
        event.preventDefault();
        if (type === 'gesturechange' && appleScale && fingers.size < 2) zoom(event.scale / appleScale, true);
        appleScale = type === 'gestureend' ? null : event.scale;
      },
      { passive: false },
    );
  }

  canvas.addEventListener('pointermove', (event) => {
    const point = fingers.get(event.pointerId);
    if (!point) return;
    const x = event.clientX,
      y = event.clientY;
    if (fingers.size === 2) {
      const [a, b] = fingers.values();
      const before = distance(a, b);
      point.x = x;
      point.y = y;
      const after = distance(a, b);
      if (before > 12 && after > 12) zoom(after / before, true);
    } else {
      if (fingers.size === 1 && !point.pinched) {
        point.travel += Math.hypot(x - point.x, y - point.y);
        look(x - point.x, y - point.y);
      }
      point.x = x;
      point.y = y;
    }
  });
  function clear() {
    fingers.clear();
    appleScale = lastTap = null;
  }
  return {
    start(event) {
      canvas.setPointerCapture(event.pointerId);
      fingers.set(event.pointerId, { x: event.clientX, y: event.clientY, travel: 0 });
      if (fingers.size > 1) {
        lastTap = null;
        // A lifting finger can generate a last move. Wait for both to
        // release before accepting another drag or a photo tap.
        for (const p of fingers.values()) p.pinched = true;
      }
    },
    release(event) {
      const p = fingers.get(event.pointerId);
      fingers.delete(event.pointerId);
      if (!p || p.pinched || event.type !== 'pointerup' || p.travel >= 6) return false;
      if (!film.active && exterior(current())) {
        if (
          lastTap &&
          lastTap.view === current() &&
          event.timeStamp - lastTap.time < 320 &&
          distance(lastTap, p) < 28
        ) {
          zoom(1 / value());
          lastTap = null;
        } else lastTap = { ...p, view: current(), time: event.timeStamp };
      }
      return true;
    },
    clear,
    reset() {
      clear();
      targets.clear();
      lastView = null;
      showing = 1;
    },
    get target() {
      return value();
    },
    adjust(code) {
      if (!exterior(current())) return false;
      if (code === 'Equal' || code === 'NumpadAdd') zoom(1.2);
      else if (code === 'Minus' || code === 'NumpadSubtract') zoom(1 / 1.2);
      else if (code === 'Digit0' || code === 'Numpad0') zoom(1 / value());
      else return false;
      return true;
    },
    scale(view, dt) {
      if (film.active) return film.zoom;
      const target = targets.get(view) ?? 1;
      if (view !== lastView || Math.abs(target - showing) < 0.0001) showing = target;
      else showing += (target - showing) * (1 - Math.exp(-dt * 19));
      lastView = view;
      return showing;
    },
  };
}
