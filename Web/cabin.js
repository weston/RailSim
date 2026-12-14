import { seatRows } from './seating.js';
import { icon } from './hud.js';

// The player can take any seat, including the window of a sold-out train.
// Reserving a view must never cancel a real ticket or change the timetable.
export function cabinPicker(s, cars, choose) {
  const dialog = document.createElement('dialog');
  dialog.id = 'coach-plan';
  dialog.setAttribute('aria-label', 'Choose your seat');
  document.body.append(dialog);
  const occupied = cars.flat().filter((p) => p.occupied).length;
  let selected = s.seatCar >= 0 ? s.seatCar : s.deck ? 1 : s.walkCar;
  if (!cars[selected]?.length) selected = cars.findIndex((c) => c.length);
  if (selected < 0) {
    dialog.remove();
    return;
  }
  let level = s.deck;
  function draw() {
    const car = cars[selected];
    const decks = [...new Set(car.map((p) => p.level))].sort();
    if (!decks.includes(level)) level = decks[0];
    const { rows, double, bench } = seatRows(car, level);
    const split = decks.length > 1;
    const people = car.filter((s) => s.occupied).length;
    const ticket = selected === s.seatCar;
    function place(p) {
      const you = ticket && p.index === s.seatIndex;
      const window = !bench && (!double || Math.abs(p.y) > 1);
      const label = bench
        ? 'Bench'
        : window
          ? 'Window'
          : Math.abs(p.y) > 0.7 && rowWidth === 5 && Math.sign(p.y * Math.cos(p.yaw)) < 0
            ? 'Middle'
            : 'Aisle';
      return `<button type="button" class="choose-place ${p.occupied ? 'taken' : ''} ${you ? 'your-place' : ''}" data-seat="${p.index}" aria-label="${label} ${p.y > 0 ? 'left' : 'right'}, row ${rows.findIndex((r) => r.includes(p)) + 1}" aria-pressed="${you}">
        ${icon(you ? 'check' : p.occupied ? 'person' : 'seat')}</button>`;
    }
    const rowWidth = Math.max(...rows.map((row) => row.length));
    const leftWidth = Math.max(...rows.map((row) => row.filter((s) => s.y > 0).length));
    const gapSeats = (n) => '<i class="seat-space" aria-hidden="true"></i>'.repeat(n);
    dialog.innerHTML = `
      <div class="coach-head"><div><small>${s.shift?.code || 'Train'} · ${s.shift?.destination ?? 'On board'}</small>
      <h2>Pick a seat</h2></div>
      <button data-close aria-label="Close seat map">${icon('close')}</button></div>
      <div class="coach-strip">${cars
        .map(
          (c, i) => `<button data-car="${i}" aria-pressed="${selected === i}" ${!c.length ? 'disabled' : ''}>
        ${icon('rail')} Car ${i + 1}<i style="--crowd:${c.length ? (c.filter((p) => p.occupied).length / c.length) * 100 : 0}%"></i></button>`,
        )
        .join('')}</div>
      ${split ? `<div class="coach-levels">${decks.map((d) => `<button data-level="${d}" aria-pressed="${level === d}">${d === 1 ? 'Upper' : 'Lower'} deck</button>`).join('')}</div>` : ''}
      <div class="coach-ends">
        <span>${bench ? 'Bench' : 'Window'}</span><strong>${icon('up')} Front</strong><span>${bench ? 'Bench' : 'Window'}</span>
      </div>
      <div class="coach-scroll">
       <div class="coach-body ${rowWidth === 5 ? 'five' : double ? 'pairs' : 'singles'}">
        ${rows
          .map((row, i) => {
            const left = row.filter((p) => p.y > 0),
              right = row.filter((p) => p.y < 0);
            const gap = i && Math.abs(rows[i - 1][0].x - row[0].x) > 1.5 && bench;
            return `<div class="seat-row ${gap ? 'crossing' : ''}">${left.map(place).join('')}${gapSeats(leftWidth - left.length)}<span>${i + 1}</span>${gapSeats(rowWidth - leftWidth - right.length)}${right.map(place).join('')}</div>`;
          })
          .join('')}
       </div>
      </div>
      <div class="coach-legend">
       <span>${icon('seat')} Free</span><span>${icon('person')} ${people} seated</span>
       <span>${ticket ? icon('check') + ' You' : occupied ? 'Tap to swap' : ''}</span>
      </div>`;
    dialog
      .querySelector('[data-car][aria-pressed=true]')
      ?.scrollIntoView({ block: 'nearest', inline: 'nearest' });
    dialog.querySelector('.your-place')?.scrollIntoView({ block: 'center' });
  }
  dialog.addEventListener('click', (e) => {
    if (e.target === dialog) return dialog.close();
    const btn = e.target.closest('button');
    if (!btn) return;
    const d = btn.dataset;
    if ('close' in d) dialog.close();
    else if ('car' in d) {
      selected = +d.car;
      draw();
    } else if ('level' in d) {
      level = +d.level;
      draw();
    } else if ('seat' in d) {
      choose(selected, +d.seat);
      dialog.close();
    }
  });
  dialog.addEventListener('close', () => dialog.remove(), { once: true });
  draw();
  dialog.showModal();
  dialog
    .querySelector('[data-car][aria-pressed=true]')
    ?.scrollIntoView({ block: 'nearest', inline: 'nearest' });
  dialog.querySelector('.your-place')?.scrollIntoView({ block: 'center' });
  return dialog;
}
