import { icon } from './hud.js';
const scope = typeof location === 'undefined' ? '' : new URL('./', location.href).href;
const supported =
  !!scope &&
  typeof navigator !== 'undefined' &&
  location.protocol !== 'file:' &&
  'serviceWorker' in navigator &&
  isSecureContext;
let pending = false,
  button,
  registration = null;
const size = 'Download for offline play';
function refresh() {
  if (!button?.isConnected) return;
  const next = registration?.waiting;
  const busy = pending || registration?.installing;
  button.disabled = !!busy;
  const label = next
    ? 'Install update'
    : busy
      ? 'Downloading…'
      : registration?.active
        ? 'Offline ready · Check for updates'
        : size;
  button.innerHTML = icon(next || busy || !registration?.active ? 'download' : 'check') + label;
}
function follow(r) {
  if (!r || r.scope !== scope) return;
  registration = r;
  const listen = () => {
    refresh();
    const worker = r.installing;
    worker?.addEventListener('statechange', () => {
      refresh();
      if (worker.state === 'redundant' && !r.active && button?.isConnected) {
        button.textContent = 'Download failed · Retry';
        button.disabled = false;
      }
    });
  };
  r.onupdatefound = listen;
  listen();
}
export function offlineButton(container) {
  if (!supported) return;
  button = document.createElement('button');
  button.dataset.j = 'offline';
  button.className = 'jp-flat';
  container.append(button);
  refresh();
  navigator.serviceWorker
    .getRegistration(scope)
    .then(follow)
    .catch(() => {});
}
export async function setupOffline() {
  if (!supported || pending) return;
  if (registration?.waiting) {
    navigator.serviceWorker.addEventListener('controllerchange', () => location.reload(), { once: true });
    registration.waiting.postMessage('activate');
    return;
  }
  pending = true;
  refresh();
  try {
    if (!registration)
      follow(await navigator.serviceWorker.register('./worker.js', { scope, updateViaCache: 'none' }));
    else if (!registration.active && !registration.installing)
      follow(await navigator.serviceWorker.register('./worker.js', { scope, updateViaCache: 'none' }));
    else await registration.update();
  } finally {
    pending = false;
    refresh();
  }
}
