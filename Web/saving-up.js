import { funding, advance } from './investment.js';
import { icon } from './hud.js';
import { money, n, metric, pair, title } from './playbook.js';
import { clockText } from './strategy.js';

function timeline(history, target) {
  if (history.length < 2) return '';
  const total = history.at(-1)[0] - history[0][0];
  const height = Math.max(target, ...history.map((v) => v[1]), 1);
  const point = (v) => (95 - (85 * v) / height).toFixed(2);
  const line = history
    .map(([t, v]) => ((348 * (t - history[0][0])) / total).toFixed(2) + ',' + point(v))
    .join(' ');
  return `<svg viewBox="-6 0 360 106" role="img" aria-label="Company cash forecast">
    <defs><linearGradient id="jp-dawn" x2="0%" y2="100%"><stop stop-color="#009d84" stop-opacity=".44"/><stop offset="1" stop-color="#00b28c" stop-opacity=".03"/></linearGradient></defs>
    <polygon points="0,99 ${line} 348,99" fill="url(#jp-dawn)"/>
    <path d="M0 ${point(target)} h348" stroke="#346279" stroke-dasharray="6 5" stroke-width="1.4"/>
    <polyline points="${line}" fill="none" stroke="#007963" stroke-width="3.5" stroke-linejoin="round"/>
    <circle cx="348" cy="${point(history.at(-1)[1])}" r="5.5" fill="#00554e"/>
  </svg>`;
}
export function savingUp(root, g, ready) {
  const modal = document.createElement('dialog');
  modal.id = 'jp-funding';
  modal.setAttribute('aria-label', 'Save up for a train');
  root.append(modal);
  let plan;
  function show(route, order, cost) {
    plan = funding(g, cost);
    if (!plan) return;
    const engine = g.models[order.model];
    modal.innerHTML = `<div class="jp-between"><h2>Save up</h2>
        <button data-fund="close" class="jp-glyph" aria-label="Cancel">${icon('close')}</button></div>
      <p>${engine.code} · ${title(route)}</p>
      <div class="jp-box">
        ${pair('Order price', money(cost.cash) + ' · ' + cost.rail + ' rail')}
        ${timeline(plan.history, cost.cash)}
        <div class="jp-between"><b>${money(g.s.cash)}</b><b>${money(plan.history.at(-1)[1])}</b></div>
        <div class="jp-between"><small>Today</small><small>${plan.day ? 'Day ' + plan.day + ' · ' + clockText(plan.clock) : 'Forecast'}</small></div>
      </div>
      ${
        plan.blocked
          ? `<p role="status">${plan.blocked}</p><button class="jp-flat" data-fund="close">Back to trains</button>`
          : `<div class="jp-specs">${metric(n(plan.riders), 'Passengers')}${metric(n(plan.tonnes) + ' t', 'Freight')}${metric(plan.rail, 'Rail ready')}</div>
         <button class="jp-primary" data-fund="advance">${icon('clock')} Run until day ${plan.day} & pause</button>
         <small role="status">Your trains keep earning. You choose when to buy.</small>`
      }`;
    modal.showModal();
  }
  modal.addEventListener('click', (e) => {
    const action = e.target.closest('[data-fund]')?.dataset.fund;
    if (action === 'close' || e.target === modal) modal.close();
    if (action !== 'advance') return;
    if (!advance(g, plan)) {
      modal.querySelector('[role="status"]').textContent = 'The timetable changed. Open Save up again.';
      return;
    }
    modal.close();
    ready();
  });
  return {
    show,
    get active() {
      return modal.open;
    },
  };
}
