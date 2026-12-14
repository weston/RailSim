import { endpoints, titleOf } from './rides.js';
import { stationNames } from './wayfinding.js';

// Only the first trip needs to download the engine. Reuse the ticket
// photo without a second image request on browsers with caching disabled.
export function boarding(book) {
  const loading = document.getElementById('loading');
  const meter = loading.querySelector('progress');
  const card = document.createElement('div');
  card.className = 'rr-boarding';
  card.innerHTML = `<div class="rr-window"><strong></strong></div>
    <div class="rr-loading-rail" aria-hidden="true"><i></i><b></b></div>
    <div class="rr-loading-stops"></div>`;
  card.querySelector('b').append(document.querySelector('#ui .brand svg').cloneNode(true));
  const title = titleOf(book.model);
  card.querySelector('strong').textContent = title;
  for (const name of endpoints(book.line)) {
    const stop = document.createElement('span');
    const local = document.createElement('small');
    local.textContent = stationNames[name] ?? '';
    stop.append(name, local);
    card.lastElementChild.append(stop);
  }
  const image = document.querySelector('#rr-main .rr-portrait img');
  const poster = document.createElement('canvas');
  function paint() {
    if (!image.naturalWidth || !card.isConnected) return;
    poster.width = image.naturalWidth;
    poster.height = image.naturalHeight;
    poster.getContext('2d')?.drawImage(image, 0, 0);
  }
  loading.classList.add('boarding');
  loading.querySelector('#progress').before(card);
  if (image?.alt === title) {
    card.firstElementChild.prepend(poster);
    if (image.complete) paint();
    else image.addEventListener('load', paint, { once: true });
  }

  // Each phase registers its jobs synchronously before any resolve.
  // Move only on completion, including when the assets are already cached.
  function progress(fraction) {
    if (!card.isConnected) return;
    meter.value = fraction;
    card.style.setProperty('--loaded', fraction * 100 + '%');
  }
  function phase(start, end) {
    let total = 0,
      done = 0;
    return async (job) => {
      total++;
      const value = await job;
      progress(start + (end - start) * (++done / total));
      return value;
    };
  }
  progress(0);
  return {
    engine: phase(0, 0.16),
    artwork: phase(0.16, 0.95),
    close() {
      image?.removeEventListener('load', paint);
      card.remove();
      poster.width = 0;
      meter.removeAttribute('value');
      loading.classList.remove('boarding');
    },
  };
}
