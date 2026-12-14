import { trialFields, trialValue, trialTime, fastest, kindsTested } from './trials.js';
import { icon } from './hud.js';
import { img } from './playbook.js';

function trace(run, other) {
  const max = Math.max(run.peak, other?.peak ?? 0, 60);
  const start = 63,
    step = 12.2;
  const points = (r) =>
    r.trace
      .map((s, i) => [start + step * i, 115 - (100 * s) / max].map((v) => v.toFixed(1)).join(','))
      .join(' ');
  return `<svg class="test-graph" viewBox="0 0 520 144" role="img" aria-label="Speed along the test track">
    <g stroke="#a6d3ea29" stroke-width="1">
      <path d="M63 15H503M63 65H503M63 115H503M63 15V115M210 15V115M356 15V115M503 15V115"/>
    </g>
    <g font-size="15" fill="#aec9d3" text-anchor="end">
      <text x="53" y="21">${Math.round(max)}</text><text x="53" y="69">km/h</text><text x="53" y="118">0</text>
      <text x="504" y="137">18 km</text><text x="69" y="137">0</text><text x="214" y="137">6</text><text x="362" y="137">12</text>
    </g>
    <polyline points="${points(run)}" stroke="#61efd0" stroke-width="4" stroke-linejoin="round" fill="#25d6be26"/>
    ${other ? `<polyline points="${points(other)}" stroke="#ffcf77" stroke-width="3" stroke-dasharray="7 4" fill="none"/>` : ''}
  </svg>`;
}

export function scorecard(game, id, order, review = false) {
  const records = game.s.trials;
  const record = records[id],
    model = game.models[id];
  if (!record) return null;
  const run = review ? record.best : record.last;
  const title = review
    ? 'Best time'
    : run.elapsed > record.best.elapsed
      ? 'Test complete'
      : record.count === 1
        ? 'First test'
        : 'Personal best';
  const panel = document.createElement('dialog');
  panel.id = 'test-score';
  panel.setAttribute('aria-labelledby', 'trial-name');
  const list = Object.keys(records)
    .map(Number)
    .filter((j) => j !== id || (!review && record.best.elapsed < run.elapsed))
    .sort((a, b) => records[a].best.elapsed - records[b].best.elapsed);
  const done = kindsTested(game);
  const diff = record.previous && run.elapsed === record.best.elapsed ? record.previous - run.elapsed : 0;
  const label = (j) => (j === id ? 'My best' : game.models[j].code);
  const sub = order ? 'Review order' : 'Try another';
  panel.innerHTML = `
      <div class="test-head">
        <span><small>${title}   ·   18 km</small><h2 id="trial-name">${model.title}</h2></span>
        <button aria-label="Close" data-result="close">${icon('close')}</button>
      </div>
      <div class="test-cover">${img(model)}
        <div><b>${trialTime(run.elapsed)}</b><small>${diff ? diff.toFixed(1) + ' s faster' : 'Trainworks → Mikawa'}</small></div>
      </div>
      <div class="test-compare"><b>${model.code}</b>${
        list.length
          ? `<label>Compare <select aria-label="Compare train">
        ${list.map((j) => `<option value="${j}">${label(j)}</option>`).join('')}
      </select></label>`
          : '<small>Speed by distance</small>'
      }</div>
      <div class="test-data"></div>
      <div class="test-note">${done < 3 ? `${done} / 3 families   ·   Test ${3 - done} more for ¥22m + 3 rail` : icon('check') + ' ' + done + ' train families tested'}</div>
      <div class="test-buttons">
        <button data-result="close">${review ? 'Back' : 'Explore'}</button>
        <button class="primary" data-result="next">${review ? 'Test again' : sub} ${icon('right')}</button>
      </div>`;
  const compare = panel.querySelector('select');
  function update() {
    const other = records[compare?.value]?.best;
    panel.querySelector('.test-data').innerHTML =
      trace(run, other) +
      trialFields
        .map(
          ([key, name]) =>
            `<div><span>${name}</span><strong>${trialValue(key, run[key])}</strong>${other ? `<b>${trialValue(key, other[key])}</b>` : ''}</div>`,
        )
        .join('');
  }
  if (compare) {
    compare.value = String(run.elapsed > record.best.elapsed ? id : fastest(records, id));
    compare.addEventListener('change', update);
  }
  update();
  panel.addEventListener('click', (e) => {
    const op = e.target.closest('[data-result]')?.dataset.result;
    if (op || e.target === panel) panel.close(op ?? 'close');
  });
  document.body.append(panel);
  panel.addEventListener('close', () => panel.remove(), { once: true });
  panel.showModal();
  return panel;
}
