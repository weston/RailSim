import { icon } from './hud.js';
import { btn, money, n } from './playbook.js';
import { file } from './files.js';
import { clockText } from './strategy.js';
import { places, placeById } from './landmarks.js';
import { approaches, forecast, trainsAt, travel } from './scenic.js';
import { DAY } from './network.js';

const capture = (g, id) => g.s.album?.find((v) => v.id === id);
const print = (p, card) => `<img alt="" src="${card?.thumb ?? file('Art/Spots/' + p.id + '.jpg')}">`;

export function album(g) {
  return `<div class="jp-between jp-caption">Postcards <span>${g.s.album?.length ?? 0} / ${places.length}</span></div>
   <div class="jp-album">${places
     .map((p) => {
       const card = capture(g, p.id);
       return btn(
         'scenic:' + p.id,
         print(p, card) +
           `<span><b>${p.name}</b><small>${
             card ? g.models[card.model].code + ' · Day ' + (Math.floor(card.clock / DAY) + 1) : '+1 rail'
           }</small></span>`,
         card ? 'jp-stamped' : '',
       );
     })
     .join('')}</div>`;
}

function duration(minutes) {
  const hours = Math.floor(minutes / 60);
  return [hours ? hours + ' h' : '', minutes % 60 ? (minutes % 60) + ' min' : ''].filter(Boolean).join(' ');
}

// A trip preview is modal. The active company is stopped for its lifetime,
// including touch selection, so every time and fare still holds on commit.
export function photoTrips(root, g, depart, build) {
  const modal = document.createElement('dialog');
  modal.id = 'jp-vista';
  modal.setAttribute('aria-label', 'Photo trip');
  root.append(modal);
  let current,
    train,
    options,
    plan,
    way = 0,
    next;
  const render = () => {
    const spot = placeById(current);
    const card = capture(g, current);
    const picked = options[train];
    plan = picked ? forecast(g, picked.home, picked.slot, current) : null;
    const stock = plan && g.models[plan.model];
    const route = g.routes[spot.edge];
    const destination = plan?.reverse ? route.a : route.b;
    const paths = picked ? [] : approaches(g, current);
    next = paths[way] ?? paths[0];
    const stage = next
      ? `<div class="jp-connection">
      ${
        paths.length > 1
          ? `<div class="jp-between jp-fare-label">Next line <span>Train + track</span></div>
      <div class="jp-actions">${paths
        .map(
          (path, i) => `<button type="button" data-way="${i}" aria-pressed="${next === path}">
            <span>${path.name}</span><small>${g.creative ? 'Free' : money(path.price.cash) + ' · ' + path.price.rail + ' rail'}</small>
          </button>`,
        )
        .join('')}</div>`
          : ''
      }
      <ol>${next.path.map((name, k) => `<li class="${k < 2 ? 'next-stops' : ''}">${name}</li>`).join('')}</ol>
      <button type="button" data-trip="line" class="jp-primary">${icon('tracks')} ${g.byId.has(next.first.id) ? 'Start service' : next.first.a + ' – ' + next.first.b} ${icon('right')}</button>
      </div>`
      : '';
    const later = plan?.minutes;
    const changes =
      plan && (plan.cash || plan.rail)
        ? [
            plan.cash ? (plan.cash > 0 ? '+' : '') + money(plan.cash) : '',
            plan.rail ? (plan.rail > 0 ? '+' : '') + plan.rail + ' rail' : '',
          ]
            .filter(Boolean)
            .join(' · ')
        : '';
    const choose =
      options.length > 1
        ? `<select aria-label="Choose a train for this photo">${options
            .map(
              (v, i) => `<option value="${i}" ${i === train ? 'selected' : ''}>
     ${g.models[v.t.model].code} · ${g.routes[v.home].a} – ${g.routes[v.home].b} #${v.slot + 1}</option>`,
            )
            .join('')}</select>`
        : '';
    modal.innerHTML = `
   <div class="jp-between"><h2>Photo trip</h2><button type="button" data-trip="close" class="jp-glyph" aria-label="Close">${icon('close')}</button></div>
   <figure>${print(spot, card)}
    <figcaption><small>${card ? 'Your postcard · ' + g.models[card.model].code : 'First photo · +1 rail'}</small>
      <b>${spot.name}</b></figcaption>
    <span>${icon(spot.id === 'winter' ? 'snow' : spot.sky === 2 ? 'moon' : 'sun')}${spot.region}</span>
   </figure>
   <div class="jp-trip-picks">${places
     .map(
       (p) => `<button type="button" data-place="${p.id}" aria-pressed="${current === p.id}">
     ${p.short}${capture(g, p.id) ? ' ✓' : ''}</button>`,
     )
     .join('')}</div>
   ${choose}
   ${
     plan
       ? `<div class="jp-between jp-trip-service">
      <span><b>${stock.code} → ${destination}</b><small>${n(plan.load)} ${stock.freight ? 't' : 'riders'}</small></span>
      <span><b>Day ${plan.day} · ${clockText(plan.clock)}</b><small>${changes || 'No change in cash'}</small></span>
    </div>
    <button type="button" data-trip="travel" class="jp-primary">${icon('camera')} ${later ? 'Advance ' + duration(later) + ' & view' : 'View now'}</button>`
       : stage ||
         `<button type="button" data-trip="line" class="jp-primary">${icon('tracks')} ${picked ? 'Check timetable' : g.byId.has(spot.edge) ? 'Start service' : 'Build ' + route.a + ' – ' + route.b}</button>`
   }
   <p role="status"></p>`;
  };
  function show(id, home, slot) {
    if (!placeById(id)) return;
    current = id;
    way = 0;
    options = trainsAt(g, id);
    train = Math.max(
      0,
      options.findIndex((option) => option.home === home && option.slot === slot),
    );
    render();
    if (!modal.open) modal.showModal();
  }
  modal.addEventListener('change', (e) => {
    if (!e.target.matches('select')) return;
    train = +e.target.value;
    render();
    modal.querySelector('select').focus({ preventScroll: true });
  });
  modal.addEventListener('click', (e) => {
    const target = e.target.closest('button');
    if (!target) return;
    if (target.dataset.place) {
      const option = options[train];
      show(target.dataset.place, option?.home, option?.slot);
      modal.querySelector('[aria-pressed="true"]').focus({ preventScroll: true });
      return;
    }
    if (target.dataset.way !== undefined) {
      way = Number(target.dataset.way);
      render();
      modal.querySelector('[data-way][aria-pressed="true"]').focus({ preventScroll: true });
      return;
    }
    switch (target.dataset.trip) {
      case 'close':
        modal.close();
        return;
      case 'line':
        modal.close();
        build(next?.first.id ?? placeById(current).edge, next?.model);
        return;
      case 'travel': {
        const t = travel(g, plan);
        if (!t) {
          modal.querySelector('[role="status"]').textContent =
            'The timetable changed. Reopen this photo trip.';
          return;
        }
        modal.close();
        depart(t, placeById(current), plan.home, plan.slot);
      }
    }
  });
  modal.addEventListener('close', () => {
    plan = options = null;
  });
  return {
    show,
    get active() {
      return modal.open;
    },
  };
}
