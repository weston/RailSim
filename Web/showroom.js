import { stationBell } from './nozomi-phone.js';
import { tiltDegrees } from './body-tilt.js';
import { bays, shunter } from './roundhouse.js';
import { porter } from './ohani.js';
import { rainSound } from './umekoji.js';
import { pourSound } from './imperial.js';
import { liftChime } from './cart-lift.js';
import { chinaSound } from './swallow.js';
import { stampSound } from './hitoyoshi.js';
import { musicBox } from './piano.js';
import { cameraInput } from './lens.js';
import { chuoRoll, paleoBadges, roll as hakoneRoll } from './headboard.js';
import { displayTrack } from './showroom-stage.js';
import { releaseAir, lockCoupler } from './morioka.js';
import { openChime, closeChime } from './commuter.js';

// This module is only fetched on a deliberate tap. Keep all listeners
// scoped to the dialog, and render on demand when the mechanisms stop.
export function showroom(dialog, core, models, model, route, icon, titleOf, inverted, effect) {
  const title = titleOf(model);
  const action = (key, name, glyph, text = '') =>
    `<button data-model="${key}" aria-label="${name}">${icon(glyph)}${text}</button>`;
  const frame = document.createElement('section');
  frame.className = 'rr-studio';
  frame.innerHTML = `
    <canvas tabindex="0" aria-label="${title}. Drag to turn. Pinch or scroll to zoom."></canvas>
    <div class="rr-caption"><h2>${title}</h2><span></span></div>
    <div class="rr-zoom-model">
      ${action('light', 'Night lights', 'moon')}
      ${action('in', 'Zoom in', 'plus')}
      ${action('out', 'Zoom out', 'minus')}
    </div>
    <div class="rr-stand">
      <div class="rr-find-car">
        <input type="range" aria-label="Move along the train" min="0" max="1000" step="1" value="0">
        <span aria-hidden="true"></span>
      </div>
      <div class="rr-shots">
        ${action('front', 'Front', 'cab', 'Front')}
        ${action('side', 'Side', 'rail', 'Side')}
        ${action('rear', 'Back', 'return', 'Back')}
        ${action('roof', 'Roof', 'roof', 'Roof')}
        ${action('cab', 'Cab', 'pilot', 'Cab')}
        ${action('door', 'Door', 'doors', 'Door')}
        ${action('wheels', 'Wheels', 'play', 'Wheels')}
      </div>
    </div>`;
  dialog.append(frame);
  const canvas = frame.querySelector('canvas'),
    cursor = frame.querySelector('input');
  const command = (id) => frame.querySelector('[data-model="' + id + '"]');
  let stage, request, observer, piano;
  function close() {
    cancelAnimationFrame(request);
    observer?.disconnect();
    piano?.stop();
    stage?.discard();
    frame.remove();
  }
  try {
    stage = displayTrack(canvas, core, models.indexOf(model), model, route, invalidate);
    const { length, body, nose, steam, tour, engine } = stage;
    const { arms } = stage;
    const { boxes } = stage;
    let yard, table, packing;
    if (boxes.length)
      frame.insertAdjacentHTML(
        'beforeend',
        `<div class="rr-tours rr-yard">${action('yard', 'Crane', 'crane', 'Crane')}${action('hoist', 'Unload', 'up', 'Unload')}${action('nextbox', 'Next box', 'right', 'Next')}</div>`,
      );
    const seats = tour?.motion;
    if (stage.keyboard) piano = musicBox(stage.keyboard, effect, () => pianoButton(aisle?.stop));
    const badges = model.code === 'Paleo';
    const curtain = model.code === 'LSE' || tour?.cloth || badges;
    const roll = badges ? paleoBadges : tour?.cloth ? chuoRoll : hakoneRoll;
    let notice = 0,
      selectedSign = 0;
    const fukushima = ['200', '400L'].includes(model.code);
    const doubleMax = model.code === 'E4' || model.code === 'Max16';
    const joining = fukushima || doubleMax || ['E5', 'H5', 'E6'].includes(model.code);
    let join;
    const hands = [];
    if (engine) {
      frame.insertAdjacentHTML(
        'beforeend',
        `<div class="rr-tours rr-engine">${action('pistons', engine.diesel ? 'V12' : 'Pistons', 'piston', engine.diesel ? 'V12 engine' : 'Pistons')}${action('revolve', 'Pause', 'pause', 'Pause')}</div>`,
      );
    }
    let revolving = false,
      cycleStart = 0,
      degrees = 0;
    if (tour?.junior) {
      canvas.insertAdjacentHTML(
        'afterend',
        '<div class="rr-grips">' +
          action('power', 'Speed up', 'plus') +
          action('brake', 'Slow down', 'minus') +
          '</div>',
      );
      hands.push(command('power'), command('brake'));
      for (const hand of hands) hand.hidden = true;
    }
    if (tour) {
      const cafe = tour.tilting
        ? (tour.pendulum
            ? action('partition', 'Front row', 'coach', 'Front row')
            : action('azusa', 'Green Car', 'coach', 'Green Car')) + action('tilt', 'Tilt', 'double', 'Tilt')
        : tour.bothDecks
          ? action('stairs', 'Green Car', 'double', 'Green Car') +
            (tour.cart ? action('cart', 'Snack lift', 'dining', 'Lift') : '')
          : tour.windowSeats
            ? action('sit', 'Car 4', 'coach', 'Car 4')
            : tour.lamps
              ? action('lamps', 'Lamps', 'sun', 'Lamps')
              : tour.tip
                ? action('tip', 'Seats', 'coach', 'Seats') +
                  (tour.screen ? action('screen', 'Rain', 'rain', 'Rain') : '')
                : tour.tea
                  ? action('tea', 'Tea', 'tea', 'Tea')
                  : tour.souvenirs
                    ? action('stamp', 'Stamp', 'ticket', 'Stamp')
                    : tour.planetarium
                      ? action('stars', 'Stars', 'star', 'Stars')
                      : tour.grill
                        ? action('grill', 'Stove', 'dining', 'Stove')
                        : tour.fans
                          ? action('fans', 'Fans', 'fan', 'Fans')
                          : tour.balcony
                            ? action('balcony', 'Deck', 'doors', 'Deck') +
                              (tour.service
                                ? action('lunch', 'Lunch', 'dining', 'Lunch')
                                : tour.miniature
                                  ? action('miniature', 'Model train', 'rail', 'Model')
                                  : '')
                            : piano
                              ? action('piano', 'Piano', 'piano', 'Piano') +
                                (tour.beds ? action('beds', 'Beds', 'bed', 'Beds') : '')
                              : tour.ocean
                                ? action('ocean', 'Premium', 'coach', 'Premium')
                                : tour.skylight
                                  ? action('sky', 'Sky window', 'sun', 'Sky window')
                                  : curtain
                                    ? action('mark', 'Sign', 'rail', 'Sign')
                                    : tour.cafe
                                      ? action('cafe', 'Café', 'dining', 'Café')
                                      : '';
      const jump =
        tour.green >= 0
          ? action('level', 'Green Car', 'double', 'Green Car') +
            (seats ? action(seats.id, seats.title, seats.icon, seats.title) : '')
          : tour.meter
            ? action('meter', 'Test dial', 'pilot')
            : seats
              ? action(seats.id, seats.title, seats.icon, seats.title)
              : (tour.rooms
                  ? action('room', tour.next ?? 'Next room', 'right', tour.next ?? 'Next room')
                  : '') + (tour.doorTest ? action('bell', 'Open doors', 'doors', 'Open doors') : '');
      frame.insertAdjacentHTML(
        'beforeend',
        `<div class="rr-tours">${action('tour', tour.title, tour.icon, tour.title)}${tour.special ? action('special', 'Super Seat', 'coach', 'Super Seat') : ''}${tour.panorama ? action('panorama', 'Front row', 'coach', 'Front row') : ''}${jump}${
          tour.rollers ? action('blinds', 'Lower blinds', 'shade', '<span>Blinds</span>') : ''
        }${tour.snow ? action('snow', 'Snowplow', 'snow', 'Snow') : tour.compartments ? action('box', 'Private room', 'dining', 'Room') : tour.counter ? action('box', 'Ice cream', 'dining', 'Ice cream') : ''}${tour.phone ? action('phone', 'Phone', 'phone', 'Phone') : ''}${cafe}${tour.cloth ? action('cloth', 'Old seats', 'coach', 'Old seats') : ''}${joining ? action('join', 'Join trains', 'couple', 'Join') : ''}</div>`,
      );
      if (engine) {
        const controls = frame.querySelector('.rr-engine');
        if (tour.baggage)
          controls.insertAdjacentHTML(
            'afterbegin',
            action('pack', 'Luggage', 'bags', 'Luggage') +
              action('carry', 'Load', 'up', 'Load') +
              action('nextcase', 'Next case', 'right', 'Next'),
          );
        if (tour.turntable)
          controls.insertAdjacentHTML(
            'afterbegin',
            action('turntable', 'Turntable', 'return', 'Turntable') +
              action('park', 'Park', 'rail', 'Park') +
              action('bay', 'Next bay', 'right', 'Next bay'),
          );
        command('tour').parentElement.append(...controls.children);
        controls.remove();
      }
    }
    if (joining)
      frame.insertAdjacentHTML(
        'beforeend',
        `<div class="rr-tours rr-join">${action('couple', 'Pause', 'pause', 'Pause')}${action('both', 'Both trains', 'rail', 'Both trains')}</div>`,
      );
    let aisle;
    let arm,
      partner,
      swapped = false,
      lift = 0;
    if (arms.length) {
      frame.insertAdjacentHTML(
        'beforeend',
        `<div class="rr-tours rr-lift">${action('lift', 'Raise arm', 'up')}${action('partner', 'Other arm', 'return')}</div>`,
      );
    }
    const freight = model.freight;
    let selection,
      dark = false,
      fanOn = false,
      fanRate = 0,
      fanAngle = 0,
      spinning = false,
      doorway = false,
      open = false,
      moved = false,
      motion = 0,
      lowered = false,
      roller = 0,
      door = 0,
      speed = Math.round(model.speed * 0.5),
      metres = 0.629,
      last;
    const view = {};
    const reduce = matchMedia('(prefers-reduced-motion: reduce)');
    function invalidate() {
      if (!request && dialog.open) request = requestAnimationFrame(paint);
    }
    function turn(dx, dy) {
      if (selection === 'cab' || selection === 'tour' || selection === 'meter') {
        const scale = 1.72 / Math.min(canvas.clientWidth, canvas.clientHeight) / lens.target;
        const angle = view.azimuth + dx * scale;
        view.azimuth = selection === 'tour' ? angle : Math.max(-1.15, Math.min(1.15, angle));
        const ceiling =
          selection === 'tour' && (aisle?.stop?.sky || aisle?.stop?.planet || tour.ocean || tour.fans)
            ? 1.556
            : 0.49;
        view.elevation = Math.max(
          -1.18,
          Math.min(ceiling, view.elevation + dy * scale * (inverted ? -1 : 1)),
        );
        invalidate();
        return;
      }
      const scale = 4.35 / Math.max(320, Math.min(canvas.clientWidth, canvas.clientHeight));
      view.azimuth += dx * scale;
      view.elevation = Math.max(-0.09, Math.min(1.434, view.elevation + dy * scale * (inverted ? -1 : 1)));
      invalidate();
    }
    const lens = cameraInput(canvas, () => 3, {}, turn, invalidate);
    function paint(now) {
      request = 0;
      if (!dialog.open) return;
      const dt = Math.max(0.001, Math.min(0.055, (now - (last ?? now - 17)) / 1000));
      last = now;
      if (yard && yard.time !== yard.target) {
        const speed = reduce.matches ? 1 : dt / 3.92;
        const before = yard.time;
        yard.time += Math.max(-speed, Math.min(speed, yard.target - before));
        if ((before < 0.158 && yard.time >= 0.158) || (before > 0.858 && yard.time <= 0.858))
          effect?.(lockCoupler);
        if (yard.time === yard.target) {
          effect?.(releaseAir);
          boxLabel();
        }
      }
      if (join && !join.paused) {
        const delta = reduce.matches ? join.duration : dt;
        join.time = Math.max(0, Math.min(join.duration, join.time + join.direction * delta));
        if (join.time === 0 || join.time === join.duration) {
          if (join.time === join.duration) effect?.(lockCoupler);
          join.direction = join.time === 0 ? 1 : -1;
          join.paused = true;
          joinButton();
        }
        joinSlider();
      }
      if (fanOn && reduce.matches) {
        fanOn = false;
        fanRate = 0;
        fanButton(aisle.stop);
      }
      const serving = selection === 'tour' && aisle.box && aisle.open;
      if (serving) {
        aisle.time = reduce.matches ? 1 : Math.min(1, (aisle.time ?? 0) + dt * 0.673);
        const t = aisle.time;
        aisle.progress = t * t * (3 - 2 * t);
      }
      const calling = selection === 'tour' && aisle.phone;
      if (calling) {
        aisle.age = reduce.matches ? 1 : Math.min(1, aisle.age + dt);
        aisle.lift = reduce.matches ? 1 : Math.min(1, (aisle.lift ?? 0) + dt * 1.751);
      }
      const speedTarget = fanOn ? 6.6 : 0;
      fanRate += Math.max(-dt * 6.2, Math.min(dt * 10.5, speedTarget - fanRate));
      fanAngle = (fanAngle + fanRate * dt) % (2 * Math.PI);
      const snow = selection === 'snow';
      const clearing = snow && speed > 0 && !reduce.matches;
      // Roll the test bench in slow motion, leaving the camera still.
      if (clearing) metres += (dt * speed) / 36;
      if (spinning) metres += dt * (steam ? 1.63 : 2.31);
      if (selection === 'tour' && aisle?.stop?.miniature && moved && !reduce.matches) metres += dt * 3.482;
      if (revolving) {
        degrees += dt * 54;
        if (degrees >= 360) {
          degrees -= 360;
          if (!engine.diesel) cycleStart += Math.PI * 2 * engine.radius;
        }
        pistonSlider();
      }
      const target = Number(open);
      const step = reduce.matches ? 1 : dt * 1.07;
      door += Math.max(-step, Math.min(step, target - door));
      const movingCart = selection === 'tour' && aisle?.stop?.lift && motion !== moved;
      const shift = reduce.matches
        ? selection === 'tilt'
          ? 2
          : 1
        : selection === 'tilt'
          ? dt * 1.227
          : tour?.pendulum
            ? dt / (aisle?.stop?.table ? 0.824 : 0.439)
            : movingCart
              ? dt / [1, 2.483, 1.602, 2.087][moved]
              : aisle?.stop?.tea
                ? dt / 1.976
                : aisle?.stop?.lunch
                  ? dt / 1.21
                  : tour?.balcony
                    ? dt / 2.78
                    : tour?.cloth || tour?.lamps
                      ? dt / 0.479
                      : tour?.ocean ||
                          tour?.beds ||
                          tour?.tip ||
                          tour?.grill ||
                          tour?.planetarium ||
                          tour?.souvenirs
                        ? dt / 1.23
                        : tour?.rooms && tour.cafe
                          ? dt / 0.78
                          : !seats
                            ? 1
                            : dt / seats.duration;
      motion += Math.max(-shift, Math.min(shift, Number(moved) - motion));
      if (selection === 'tilt') tiltSlider();
      if (movingCart && motion === moved) {
        if (!reduce.matches) effect?.(liftChime);
        cartButton(aisle.stop);
        roomCaption(aisle.stop);
      }
      const drop = reduce.matches ? 1 : dt / 0.97;
      roller += Math.max(-drop, Math.min(drop, Number(lowered) - roller));
      const change = reduce.matches ? 1 : dt / 1.28;
      lift += Math.max(-change, Math.min(change, Number(swapped) - lift));
      if (notice !== selectedSign) {
        const step = reduce.matches ? roll.length : dt * (badges ? 1.779 : 1.16);
        notice += Math.max(-step, Math.min(step, selectedSign - notice));
        if (selection === 'mark') markSlider();
      }
      const zoom = lens.scale(3, dt);
      if (packing?.busy) {
        if (packing.step(dt, reduce.matches) && !reduce.matches) effect?.(lockCoupler);
        if (!packing.busy) caseSlider();
      }
      if (table?.active && table.step(dt, reduce.matches)) {
        tableSlider();
        if (!reduce.matches) effect?.(lockCoupler);
      }
      const inside = selection === 'cab';
      stage.draw({
        ...view,
        zoom,
        distance: metres - (table?.distance ?? 0),
        table,
        packing,
        crank: (degrees * Math.PI) / 180,
        fanAngle,
        motion,
        lean: selection === 'tilt' ? motion : 0,
        roller,
        lift,
        join,
        headboard: selection === 'mark',
        signPosition: notice,
        door,
        dark,
        snow,
        front: selection === 'front',
        wheels: selection === 'wheels',
        pistons: selection === 'pistons',
        yard,
        arm: !!arm,
        inside,
        touring: selection === 'tour' || selection === 'meter',
        room: selection === 'tour' && tour.rooms && !doorway ? (aisle.chair ?? aisle.stop) : null,
        lounge:
          selection === 'tour' && (tour.panorama || tour.choices || aisle.phone || aisle.box) ? aisle : null,
        doorway,
        recess: selection === 'tour' && aisle.recess ? aisle.curve : 0,
        aisleTurn: selection === 'tour' ? (aisle.curve ?? 0) : 0,
        meter: selection === 'meter',
        speed: snow || inside || selection === 'meter' || (selection === 'tour' && tour.meter) ? speed : 0,
      });
      if (hands.length && selection === 'meter') {
        const w = canvas.clientWidth;
        const bottom = frame.querySelector('.rr-stand').offsetTop;
        hands.forEach((b, i) => {
          const p = stage.gripAt(i);
          b.hidden = !p || p.x < 24 || p.x > w - 24 || p.y < 24 || p.y > bottom - 24;
          if (b.hidden) return;
          b.style.transform = `translate3d(${p.x - 23}px,${p.y - 23}px,0)`;
          b.disabled = i ? speed <= 0 : speed >= model.speed;
        });
      }
      if (
        (join && !join.paused) ||
        table?.active ||
        packing?.busy ||
        (yard && yard.time !== yard.target) ||
        revolving ||
        spinning ||
        clearing ||
        (selection === 'tour' && aisle?.stop?.miniature && moved && !reduce.matches) ||
        (serving && aisle.time < 1) ||
        (calling && (aisle.age < 0.29 || aisle.lift < 1)) ||
        fanRate > 0 ||
        door !== target ||
        motion !== Number(moved) ||
        roller !== Number(lowered) ||
        notice !== selectedSign ||
        lift !== Number(swapped) ||
        zoom !== lens.target
      )
        invalidate();
    }
    function markSlider() {
      const [text, name] = roll[Math.round(notice) % roll.length];
      cursor.value = Math.round(notice) % roll.length;
      cursor.setAttribute('aria-valuetext', name);
      // The 201's long English service name fits the caption. Mirror
      // the short text on the blind next to its slider.
      cursor.nextElementSibling.textContent = tour.cloth ? (text.length > 4 ? 'Holiday' : text) : name;
      if (tour.cloth)
        frame.querySelector('.rr-caption span').textContent =
          name + ' · Car ' + (view.x < -length / 2 ? model.rideCars : 1);
      cursor.parentElement.style.setProperty(
        '--speed',
        (100 * cursor.valueAsNumber) / (roll.length - 1) + '%',
      );
    }
    function position(selection, downstairs) {
      if (selection === 'pack') return [tour.baggage, 1.857, -1.517, 0.14, 6.46, 4.276];
      if (selection === 'turntable') return [0, 1.467, -Math.PI / 2, 0.387, 41, 36];
      if (selection === 'yard')
        return [boxes[yard.i].center, 4.693, -1.425, 0.274, 24.86, boxes[yard.i].length < 5 ? 13.98 : 19.44];
      if (selection === 'snow') return [-1.601, 1.741, -0.486, 0.137, 11.741, 10.37];
      if (selection === 'tilt') return [-0.38, 2.08, 0, 0.051, 9.662, 5.288];
      if (selection === 'mark') {
        if (badges) return [-0.543, 2.351, -0.128, 0.091, 3.48, 2.223];
        const rear = view.x < -length / 2;
        return [rear ? 0.16 - length : -0.16, 1.579, rear ? Math.PI : 0, 0.169, 5.252, 3.491];
      }
      if (selection === 'pistons' && engine.diesel) return [engine.x, 1.998, -1.464, 0.167, 6.212, 3.602];
      if (selection === 'pistons')
        return [engine.x - 0.681, engine.radius + 0.094, -Math.PI / 2, 0.02, 6.55, 3.295];
      if (selection === 'join') return [view.x, 1.205, -Math.PI / 2, 0.143, 7, 10];
      if (selection === 'meter' && tour.junior) {
        const seat = tour.junior;
        return [seat.x, seat.z, 0, -0.336, 0, 9];
      }
      if (selection === 'meter') return [aisle.meter, 2.755, 0, -0.015, 0, 9];
      if (selection === 'tour') {
        aisle = tour.path(stage.carAt(view.x), downstairs);
        return [aisle.start, aisle.eye, aisle.yaw, aisle.tilt, 0, 12];
      }
      if (selection === 'cab') {
        const { x, z, yaw, pitch } = stage.cabAt(view.x);
        return [x, z, yaw, pitch, 0, 9];
      }
      if (selection === 'side') {
        const center = stage.carCenter(stage.carAt(view.x));
        return [center, 1.94, -Math.PI / 2, 0.086, body * 1.52, body + 5.4];
      }
      if (selection === 'roof') {
        const { center, reverse } = stage.roofAt(view.x);
        if (arms.some((item) => item.car === stage.carAt(center)))
          return [center, 4.11, reverse ? -2.24 : -0.902, 0.601, 9.85, 8.731];
        return [center, 3.68, reverse ? -2.24 : -0.902, 0.605, 12.65, 14.74];
      }
      if (selection === 'door') {
        const { center, reverse, folding } = stage.nearestDoor(view.x);
        if (folding) return [center, 2.077, reverse ? Math.PI - 1.246 : 1.246, 0.038, 5.067, 4.857];
        return [center, 2.075, reverse ? Math.PI - 1.124 : 1.124, 0.032, 8.39, 7.54];
      }
      if (selection === 'wheels' && tour?.turned && stage.carAt(view.x) === 1)
        return [-26.115, 1.337, -1.465, 0.054, 9.5, 10.4];
      if (selection === 'wheels')
        return [model.wheelFocus, steam ? 1.337 : 0.864, -1.465, 0.054, 9.5, steam ? 10.4 : 7.69];
      const back = selection === 'rear';
      const loco = steam || model.code === 'Stars' || (freight && model.code !== 'M250');
      if (!back && tour?.turned) return [-10.81, 2.082, -0.491, 0.097, 24.031, 24.815];
      const reach = back ? stage.rearNose : nose;
      // The VSE's raised driving position does not imply a long prow.
      const long = reach > 5.03 && model.code !== 'VSE' && !(back && loco);
      const aim = long ? (steam ? 5.54 : reach * 0.456) : 3.156;
      return [
        back ? aim - length : -aim,
        steam ? 2.135 : 1.926,
        back ? Math.PI + 0.707 : model.code === 'E001' ? 0.794 : -0.707,
        0.112,
        long ? Math.max(16.4, reach * 1.155) : 12.651,
        long ? Math.max(16.012, reach * 1.066) : 13.385,
      ];
    }
    function preset(id, downstairs = false) {
      const repeat = selection === id;
      if (tour?.tilting) {
        const active = id === 'tilt';
        if (id !== 'tour') tiltSeatButton();
        moved = active ? -1 : 0;
        motion = 0;
        command('tilt').hidden = id === 'tour';
        if (!active) {
          command('tilt').innerHTML = icon('double') + 'Tilt';
          command('tilt').setAttribute('aria-label', 'Tilt');
        }
      }
      const loading = id === 'yard';
      if (boxes.length) {
        command('hoist').hidden = command('nextbox').hidden = !loading;
        command('yard').setAttribute('aria-pressed', loading);
        if (loading) {
          const nearest = boxes.reduce(
            (best, b, i) => (Math.abs(b.center - view.x) < Math.abs(boxes[best].center - view.x) ? i : best),
            0,
          );
          yard = { i: nearest, time: 0, target: 0, off: new Set() };
          door = 0;
        } else yard = undefined;
      }
      doorway = false;
      if (join) {
        join = undefined;
        frame.querySelector('.rr-caption h2').textContent = title;
      }
      if (curtain) {
        command('mark').hidden = ((tour.cloth || badges) && id === 'tour') || (badges && id === 'pistons');
        if (tour.cloth) clothButton(id === 'tour');
        const b = command('mark'),
          label = badges ? (id === 'mark' ? 'Next badge' : 'Badge') : id === 'mark' ? 'Next sign' : 'Sign';
        b.innerHTML = icon(id === 'mark' ? 'right' : 'rail') + label;
        b.setAttribute('aria-label', label);
      }
      if (
        (tour?.rooms && tour.cafe) ||
        tour?.privacy ||
        tour?.balcony ||
        tour?.beds ||
        tour?.tea ||
        tour?.cart ||
        tour?.souvenirs ||
        tour?.planetarium ||
        tour?.grill ||
        tour?.tip ||
        tour?.lamps ||
        tour?.cloth
      ) {
        moved = false;
        motion = 0;
      }
      if (tour?.panorama && seats) {
        moved = id === 'tour' && downstairs === seats.id;
        if (!moved) motion = 0;
      }
      selection = id;
      packing = id === 'pack' ? porter() : undefined;
      if (tour?.baggage) {
        const b = command('pack');
        b.hidden = id === 'tour' || id === 'pistons';
        b.innerHTML = icon(packing ? 'return' : 'bags') + (packing ? 'Back' : 'Luggage');
        b.setAttribute('aria-label', packing ? 'Back to train' : 'Luggage');
        command('carry').hidden = command('nextcase').hidden = !packing;
        command('tour').hidden = !!packing;
      }
      table = id === 'turntable' ? shunter() : undefined;
      if (tour?.turntable) {
        const b = command('turntable');
        b.hidden = id === 'tour' || id === 'pistons';
        b.innerHTML = icon('return') + (table ? 'Back' : 'Turntable');
        b.setAttribute('aria-label', table ? 'Back to train' : 'Turntable');
        command('park').hidden = command('bay').hidden = !table;
        command('tour').hidden = !!table;
      }
      const section = id === 'pistons';
      if (engine) {
        command('pistons').hidden = id === 'tour' || !!table || !!packing;
        command('pistons').setAttribute('aria-pressed', section);
        command('revolve').hidden = !section;
        playCycle(section && !reduce.matches);
      }
      spinning = id === 'wheels' && (!repeat || !spinning);
      open = id === 'door' && (!repeat || !open);
      if (
        packing ||
        table ||
        id === 'snow' ||
        id === 'tilt' ||
        id === 'wheels' ||
        id === 'cab' ||
        id === 'tour' ||
        id === 'meter' ||
        section
      )
        door = 0;
      if (!repeat || !['wheels', 'door'].includes(id)) {
        [view.x, view.z, view.azimuth, view.elevation, view.radius, view.span] = position(id, downstairs);
        lens.reset();
      }
      command('wheels').innerHTML = icon(spinning ? 'pause' : 'play') + 'Wheels';
      command('wheels').setAttribute('aria-label', spinning ? 'Stop wheels' : 'Wheels');
      for (const b of frame.querySelectorAll('.rr-shots button')) {
        const key = b.dataset.model;
        b.setAttribute('aria-pressed', key === 'wheels' ? spinning : key === 'door' ? open : key === id);
      }
      const meter = id === 'meter';
      if (!meter) for (const b of hands) b.hidden = true;
      const clearing = id === 'snow';
      const inside = id === 'cab' || meter || clearing;
      const touring = id === 'tour';
      if (tour?.snow) {
        const b = command('snow');
        b.hidden = touring || (inside && !clearing);
        b.setAttribute('aria-pressed', clearing);
        b.setAttribute('aria-label', clearing ? 'End snow test' : 'Snowplow');
        b.innerHTML = icon(clearing ? 'sun' : 'snow') + (clearing ? 'Clear' : 'Snow');
      }
      if (joining) command('join').hidden = touring || inside;
      frame.classList.toggle('joining', id === 'join');
      frame.classList.toggle('in-tour', touring || meter);
      frame.classList.toggle('has-bags', touring && aisle.mode === 'bags');
      frame.classList.toggle('has-drinks', touring && (aisle.mode === 'drinks' || aisle.mode === 'tickets'));
      if (arms.length) {
        arm = id === 'roof' && arms.find((item) => item.car === stage.carAt(view.x));
        frame.classList.toggle('has-arm', !!arm);
        if (arm) {
          partner = arms.find((other) => other !== arm);
          const target = 'Car ' + (partner.car + 1);
          command('partner').innerHTML = icon('return') + target;
          command('partner').setAttribute('aria-label', 'See ' + target);
          updateLift();
        }
      }
      cursor.parentElement.style.setProperty(
        '--cars',
        touring ? (aisle.count ?? tour.count) : model.rideCars,
      );
      if (tour) {
        const b = command('tour');
        if (tour.rollers) command('blinds').hidden = !touring || !!aisle?.phone || !!aisle?.box;
        if (tour.compartments || tour.counter) boxButton(touring);
        if (tour.phone) {
          const call = command('phone');
          const label = touring ? 'Next stop' : 'Phone';
          call.hidden = touring && !aisle.phone;
          call.innerHTML = icon(touring ? 'right' : 'phone') + label;
          call.setAttribute('aria-label', label);
        }
        if (tour.rooms) {
          command('room').hidden = !touring;
          if (tour.cafe) dessertButton(null);
          if (tour.skylight) skyButton(null);
          if (piano) pianoButton(null);
          if (tour.beds) bedButton(null);
          if (tour.bothDecks) stairsButton(null, section);
          if (tour.cart) cartButton(null, section);
          if (tour.tea) teaButton(null, section);
          if (tour.souvenirs) stampButton(null, section);
          if (tour.planetarium) starButton(null, section);
          if (tour.grill) stoveButton(null, section);
          if (tour.tip) tipButton(null);
          if (tour.screen) screenButton(null, section);
          if (tour.windowSeats) singleButton(null);
          if (tour.lamps) lampsButton(touring);
          if (tour.fans) fanButton(null);
          if (tour.balcony) deckButton(null);
          if (tour.service) mealButton(null, section);
          if (tour.miniature) modelButton(null, section);
          if (tour.ocean) oceanButton(null);
        }
        if (tour.panorama) {
          const label = touring && aisle.mode === 'front' ? 'Seats' : 'Front row';
          const target = command('panorama');
          target.innerHTML = icon('coach') + label;
          target.setAttribute('aria-label', label);
        }
        if (tour.special) {
          const target = command('special');
          const label = touring && aisle.car >= tour.special ? 'Regular' : 'Super Seat';
          target.innerHTML = icon('coach') + label;
          target.setAttribute('aria-label', label);
        }
        if (tour.doorTest) {
          command('bell').hidden = !touring;
          doorButton();
        }
        b.innerHTML = touring || meter ? icon('orbit') + 'Outside' : icon(tour.icon) + tour.title;
        b.setAttribute('aria-label', touring || meter ? 'Outside' : tour.title);
        if (seats) {
          const jump = command(seats.id);
          jump.hidden =
            (touring && (aisle.phone || aisle.box)) ||
            (!touring && !seats.shortcut) ||
            (seats.deckOnly && !aisle?.hasMotion);
          if (tour.cafe) {
            const stop = command('cafe');
            const food = touring && (aisle.car === 2 || aisle.car === 7);
            const title = food && aisle.car === 7 ? 'Tables' : 'Café';
            stop.hidden = touring && !food;
            jump.hidden = !touring || food;
            stop.innerHTML = icon('dining') + title;
            stop.setAttribute('aria-label', title);
          }
          if (seats.shortcut && (!touring || !aisle.hasMotion)) {
            jump.removeAttribute('aria-pressed');
            jump.innerHTML = icon(tour.choices ? seats.icon : 'coach') + seats.shortcut;
            jump.setAttribute('aria-label', seats.shortcut);
          } else updateMotion();
        }
        if (tour.meter) {
          const jump = command('meter');
          const title = tour.junior ? (meter ? 'Seats' : 'Kids’ cab') : meter ? 'Counter' : 'Test dial';
          jump.hidden = !tour.junior && !touring && !meter;
          jump.innerHTML = icon(meter ? (tour.junior ? 'coach' : 'dining') : 'pilot') + title;
          jump.setAttribute('aria-label', title);
        }
        if (tour.green >= 0) {
          const onDeck = touring && aisle.title;
          const title = onDeck ? (downstairs ? 'Upstairs' : 'Downstairs') : 'Green Car';
          const jump = command('level');
          jump.innerHTML = icon(onDeck ? (downstairs ? 'climb' : 'descend') : 'double') + title;
          jump.setAttribute('aria-label', title);
        }
      }
      frame.classList.toggle(
        'in-cab',
        !!packing ||
          !!table ||
          inside ||
          id === 'tilt' ||
          id === 'join' ||
          section ||
          id === 'mark' ||
          loading,
      );
      if (id === 'tilt') {
        cursor.setAttribute('aria-label', 'Tilt left or right');
        cursor.max = 1000;
        tiltSlider();
        invalidate();
        return;
      }
      if (packing) {
        cursor.setAttribute('aria-label', 'Choose a suitcase');
        cursor.max = packing.lift.length - 1;
        caseSlider();
        invalidate();
        return;
      }
      if (table) {
        cursor.setAttribute('aria-label', 'Choose a roundhouse bay');
        cursor.max = bays - 1;
        tableSlider();
        invalidate();
        return;
      }
      if (loading) {
        cursor.setAttribute('aria-label', 'Choose a container');
        cursor.max = boxes.length - 1;
        boxLabel();
        invalidate();
        return;
      }
      if (id === 'mark') {
        frame.querySelector('.rr-caption span').textContent = badges
          ? 'C58 363 · Headboard'
          : 'Service sign · Car ' + (view.x < -length / 2 ? model.rideCars : 1);
        cursor.max = roll.length - 1;
        cursor.setAttribute('aria-label', badges ? 'Change the badge' : 'Change the service sign');
        markSlider();
        invalidate();
        return;
      }
      if (section) {
        frame.querySelector('.rr-caption span').textContent =
          (engine.diesel ? 'V12 · ' : 'Pistons · ') + engine.stroke + ' mm stroke';
        cursor.max = 360;
        cursor.setAttribute('aria-label', engine.diesel ? 'Turn the crankshaft' : 'Turn the driving wheels');
        // The near crank is a quarter of a turn ahead of the far one.
        if (!engine.diesel) {
          degrees = ((metres * 180) / (Math.PI * engine.radius) + 450) % 360;
          cycleStart = metres - (engine.radius * degrees * Math.PI) / 180;
        }
        pistonSlider();
        invalidate();
        return;
      }
      if (id === 'join') {
        const duration = stage.joining();
        join = { duration, time: 0, direction: 1, paused: false, both: false };
        if (!reduce.matches) effect?.(releaseAir);
        const green = model.code === 'H5' ? 'H5' : 'E5';
        frame.querySelector('.rr-caption h2').textContent = doubleMax
          ? 'E4 + E4'
          : fukushima
            ? '200 + 400'
            : green + ' + E6';
        frame.querySelector('.rr-caption span').textContent = doubleMax
          ? 'Takasaki · Cars 8 + 9'
          : (fukushima ? 'Fukushima' : 'Morioka') + ' · Cars 10 + 11';
        cursor.max = 1000;
        cursor.setAttribute('aria-label', 'Joining trains');
        joinButton();
        joinSlider();
        invalidate();
        return;
      }
      cursor.setAttribute(
        'aria-label',
        touring
          ? (aisle.label ?? tour.label)
          : clearing
            ? 'Snowplow speed'
            : inside
              ? 'Test speedometer'
              : 'Move along the train',
      );
      cursor.max = inside ? model.speed : 1000;
      cursor.value = inside
        ? speed
        : id === 'rear'
          ? 1000
          : id === 'front'
            ? 0
            : (-1000 * (view.x + 2)) / (length - 4);
      if (touring) {
        cursor.value = aisle.initial ?? 0;
        frame.querySelector('.rr-caption span').textContent =
          (aisle.title ?? tour.title) + ' · Car ' + (aisle.car + (tour.firstNumber ?? 1));
        updateTour();
      } else if (inside) {
        const seat = clearing ? 'Snowplow' : view.x <= body - length ? 'Rear cab' : 'Cab';
        frame.querySelector('.rr-caption span').textContent = meter
          ? tour.junior
            ? 'Kids’ cab · Car ' + model.rideCars
            : tour.title + ' · Car ' + (aisle.car + 1)
          : seat + ' · ' + model.speed + ' km/h';
        updateSpeed();
      } else updateCar();
      invalidate();
    }
    function tiltSeatButton(stop) {
      if (tour.pendulum) {
        const b = command('partition');
        const label = stop?.table
          ? moved
            ? 'Fold table'
            : 'Open table'
          : stop?.gallery
            ? 'Next pair'
            : stop?.partition
              ? moved
                ? 'Clear glass'
                : 'Frost glass'
              : 'Front row';
        b.setAttribute('aria-label', label);
        b.innerHTML =
          icon(stop?.table ? 'dining' : stop?.gallery ? 'right' : stop?.partition ? 'shade' : 'coach') +
          label;
        return;
      }
      const b = command('azusa');
      const label = stop?.car === 5 ? 'Ordinary' : 'Green Car';
      b.setAttribute('aria-label', label);
      b.innerHTML = icon('coach') + label;
    }
    function tiltSlider() {
      const deg = tiltDegrees(tour.pendulum) * motion;
      const label =
        Math.abs(deg) < 0.005 ? 'Level' : Math.abs(deg).toFixed(2) + '° ' + (deg > 0 ? 'right' : 'left');
      cursor.value = Math.round(500 * (1 + motion));
      cursor.parentElement.style.setProperty('--speed', 50 * (motion + 1) + '%');
      cursor.setAttribute('aria-valuetext', label);
      frame.querySelector('.rr-caption span').textContent =
        (tour.pendulum ? 'Pendulum · ' : 'Air springs · ') + label;
      const b = command('tilt');
      const next = moved < 0 ? 'Tilt right' : 'Tilt left';
      if (b.getAttribute('aria-label') !== next) {
        b.innerHTML = icon(moved < 0 ? 'right' : 'left') + next;
        b.setAttribute('aria-label', next);
      }
    }
    function caseSlider() {
      const index = packing.selected,
        count = packing.lift.length;
      const title = 'Bag ' + (index + 1);
      cursor.value = index;
      cursor.setAttribute('aria-valuetext', title);
      cursor.parentElement.style.setProperty('--speed', (100 * index) / (count - 1) + '%');
      frame.querySelector('.rr-caption span').textContent = title + ' · ' + packing.aboard + ' on board';
      const key = command('carry'),
        label = packing.unload ? 'Unload' : 'Load';
      key.innerHTML = icon(packing.unload ? 'down' : 'up') + label;
      key.setAttribute('aria-label', label);
    }
    function transfer(index) {
      packing.transfer(index);
      caseSlider();
      invalidate();
    }
    function tableSlider() {
      const title = 'Bay ' + (table.road + 1);
      cursor.value = table.road;
      cursor.setAttribute('aria-valuetext', title);
      cursor.parentElement.style.setProperty('--speed', (100 * table.road) / (bays - 1) + '%');
      frame.querySelector('.rr-caption span').textContent =
        title + ' · ' + (table.active ? 'Moving' : table.parked ? 'Parked' : 'Ready');
      const label = table.parked ? 'Out' : 'Park';
      const key = command('park');
      key.innerHTML = icon(table.parked ? 'cab' : 'rail') + label;
      key.setAttribute('aria-label', table.parked ? 'Drive out' : 'Park');
    }
    function selectBay(i) {
      table.select(i);
      tableSlider();
      invalidate();
    }
    function joinButton() {
      const b = command('couple');
      const label = join.paused ? (join.direction > 0 ? 'Join' : 'Separate') : 'Pause';
      b.setAttribute('aria-label', label);
      b.innerHTML = icon(join.paused ? 'play' : 'pause') + label;
      const show = command('both');
      const caption = join.both ? 'Close up' : 'Both trains';
      show.setAttribute('aria-label', caption);
      show.innerHTML = icon(join.both ? 'focus' : 'rail') + caption;
    }
    function joinSlider() {
      const n = Math.round((1000 * join.time) / join.duration);
      cursor.value = n;
      const label =
        join.time === join.duration ? 'Joined' : join.time === 0 ? 'Apart' : Math.floor(n / 10) + '%';
      cursor.setAttribute('aria-valuetext', label);
      cursor.nextElementSibling.textContent = label;
      cursor.parentElement.style.setProperty('--speed', n / 10 + '%');
    }
    function boxLabel() {
      const label = 'Box ' + (yard.i + 1);
      cursor.value = yard.i;
      cursor.setAttribute('aria-valuetext', label + ' of ' + boxes.length);
      cursor.nextElementSibling.textContent = label;
      cursor.parentElement.style.setProperty('--speed', (100 * yard.i) / (boxes.length - 1) + '%');
      const aboard = boxes.length - yard.off.size;
      const where =
        yard.target !== yard.time ? (yard.target ? 'Unloading' : 'Loading') : aboard + ' on board';
      frame.querySelector('.rr-caption span').textContent = 'Car ' + (boxes[yard.i].car + 1) + ' · ' + where;
      const name = yard.target ? 'Load' : 'Unload';
      command('hoist').innerHTML = icon(yard.target ? 'down' : 'up') + name;
      command('hoist').setAttribute('aria-label', name);
    }
    function selectBox(i) {
      if (i === yard.i) return;
      // Finish a transfer when jumping to a different wagon. No box
      // should be left hanging in the air without the crane.
      yard.i = i;
      yard.time = yard.target = Number(yard.off.has(i));
      view.x = boxes[i].center;
      boxLabel();
      invalidate();
    }
    function playCycle(active) {
      revolving = active;
      const button = command('revolve');
      const text = active ? 'Pause' : 'Play';
      button.setAttribute('aria-label', text);
      button.innerHTML = icon(active ? 'pause' : 'play') + text;
    }
    function pistonSlider() {
      // The slider wraps at 360°. Keep the pilot wheels and sleepers
      // advancing continuously even though the dial starts over.
      if (!engine.diesel) metres = cycleStart + (engine.radius * degrees * Math.PI) / 180;
      const angle = Math.round(degrees);
      cursor.value = angle;
      cursor.setAttribute('aria-valuetext', angle + ' degrees');
      cursor.nextElementSibling.textContent = angle + '°';
      cursor.parentElement.style.setProperty('--speed', angle / 3.6 + '%');
    }
    function updateSpeed() {
      speed = cursor.valueAsNumber;
      const value = speed + ' km/h';
      cursor.setAttribute('aria-valuetext', value);
      cursor.nextElementSibling.textContent = value;
      cursor.parentElement.style.setProperty('--speed', (100 * speed) / model.speed + '%');
    }
    function updateCar() {
      const n = stage.carAt(view.x) + 1;
      const location = tour?.turned
        ? n <= 2
          ? n === 1
            ? 'D51 200'
            : 'C57 1'
          : 'Car ' + (n - 2) + ' of 5'
        : tour?.miniature
          ? n <= model.rideCars - 5
            ? 'Engine'
            : 'Car ' + (model.rideCars - n + 1) + ' of 5'
          : tour?.firstNumber === 0
            ? n === 1
              ? 'Engine'
              : 'Car ' + (n - 1) + ' of ' + (model.rideCars - 1)
            : tour?.firstNumber
              ? 'Car ' + (tour.firstNumber + n - 1) + ' · ' + n + ' of ' + model.rideCars
              : 'Car ' + n + ' of ' + model.rideCars;
      cursor.setAttribute('aria-valuetext', location);
      cursor.parentElement.style.setProperty('--car', n - 1);
      frame.querySelector('.rr-caption span').textContent = location + ' · ' + model.speed + ' km/h';
    }
    function doorButton() {
      const label = doorway && open ? 'Close doors' : 'Open doors';
      const button = command('bell');
      button.setAttribute('aria-label', label);
      button.setAttribute('aria-pressed', doorway && open);
      button.innerHTML = icon('doors') + label;
    }
    function dessertButton(stop) {
      const next = command('room'),
        serve = command('cafe');
      const label = stop?.meal ? (moved ? 'Clear' : 'Dessert') : 'Café';
      const text = stop?.meal && stop === tour.rooms.find((r) => r.meal) ? 'Downstairs' : 'Next room';
      next.innerHTML = icon(text === 'Downstairs' ? 'descend' : 'right') + text;
      next.setAttribute('aria-label', text);
      serve.innerHTML = icon('dining') + label;
      serve.setAttribute('aria-label', label);
      if (stop?.meal) serve.setAttribute('aria-pressed', moved);
      else serve.removeAttribute('aria-pressed');
    }
    function modelButton(stop, cutaway = false) {
      const b = command('miniature');
      const playing = moved && !reduce.matches;
      const label = stop?.miniature
        ? reduce.matches
          ? 'Turn wheels'
          : playing
            ? 'Pause'
            : 'Run'
        : 'Model train';
      b.hidden = !!(cutaway || stop?.deck);
      b.innerHTML =
        icon(stop?.miniature ? (playing ? 'pause' : 'play') : 'rail') + (stop?.miniature ? label : 'Model');
      b.setAttribute('aria-label', label);
      if (stop?.miniature) b.setAttribute('aria-pressed', playing);
      else b.removeAttribute('aria-pressed');
      const deck = command('balcony');
      // Leave space for the crank controls while testing the pistons.
      deck.hidden = !!(cutaway || stop?.miniature);
    }
    function mealButton(stop, cutaway = false) {
      const target = command('lunch');
      const label = stop?.lunch ? (moved ? 'Next dish' : 'Serve') : 'Lunch';
      target.innerHTML = icon(stop?.lunch && moved ? 'right' : 'dining') + label;
      target.setAttribute('aria-label', label);
      target.hidden = !!(stop?.deck || cutaway);
      command('balcony').hidden = !!(stop?.lunch || cutaway);
    }
    function deckButton(stop) {
      const target = command('balcony');
      const label = stop?.deck ? (moved ? 'Go back' : 'Step out') : 'Deck';
      target.innerHTML = icon(stop?.deck ? (moved ? 'left' : 'right') : 'doors') + label;
      target.setAttribute('aria-label', label);
      if (stop?.deck) target.setAttribute('aria-pressed', moved);
      else target.removeAttribute('aria-pressed');
    }
    function oceanButton(stop) {
      const target = command('ocean'),
        label = stop?.swivel ? (moved ? 'Turn back' : 'Turn seats') : 'Premium';
      target.innerHTML = icon(stop?.swivel ? 'return' : 'coach') + label;
      target.setAttribute('aria-label', label);
      if (stop?.swivel) target.setAttribute('aria-pressed', moved);
      else target.removeAttribute('aria-pressed');
    }
    function clothButton(visible) {
      const target = command('cloth');
      target.hidden = !visible;
      const label = moved ? 'Blue seats' : 'Old seats';
      target.innerHTML = icon('coach') + label;
      target.setAttribute('aria-label', label);
      target.setAttribute('aria-pressed', moved);
    }
    function fanButton(stop) {
      if (!stop?.fan) {
        fanOn = false;
        fanRate = 0;
      }
      const target = command('fans');
      const label = stop?.fan ? (fanOn ? 'Stop' : 'Spin') : 'Fans';
      target.innerHTML = icon(fanOn ? 'pause' : 'fan') + label;
      target.setAttribute('aria-label', label);
      if (stop?.fan && !reduce.matches) target.setAttribute('aria-pressed', fanOn);
      else target.removeAttribute('aria-pressed');
    }
    function singleButton(stop) {
      const here = stop?.single;
      const seated = here && !!aisle.chair;
      const b = command('sit'),
        label = here ? (seated ? 'Stand up' : 'Sit down') : 'Car 4';
      b.innerHTML = icon(seated ? 'up' : 'coach') + label;
      b.setAttribute('aria-label', label);
      if (here) b.setAttribute('aria-pressed', seated);
      else b.removeAttribute('aria-pressed');
      const next = command('room');
      const text = seated ? 'Across' : 'Next room';
      next.innerHTML = icon(seated ? 'return' : 'right') + text;
      next.setAttribute('aria-label', text);
    }
    function sitAt(index) {
      const chair = tour.windowSeats[index]?.room;
      const room = chair ?? aisle.stop;
      aisle.place = index;
      aisle.chair = chair;
      singleButton(aisle.stop);
      roomCaption(room);
      Object.assign(view, { x: room.x, z: room.eye, azimuth: room.yaw, elevation: room.tilt });
      lens.reset();
      invalidate();
    }
    function lampsButton(inside) {
      const b = command('lamps');
      const label = inside ? (moved ? 'Ceiling' : 'Side lamps') : 'Lamps';
      b.innerHTML = icon('sun') + label;
      b.setAttribute('aria-label', label);
      if (inside) b.setAttribute('aria-pressed', moved);
      else b.removeAttribute('aria-pressed');
    }
    function stairsButton(stop, cutaway = false) {
      const target = command('stairs');
      const label = stop ? (stop.level === 1 ? 'Downstairs' : 'Upstairs') : 'Green Car';
      target.hidden = !!cutaway || !!stop?.lift;
      target.innerHTML = icon(stop?.level === 1 ? 'descend' : 'double') + label;
      target.setAttribute('aria-label', label);
    }
    function cartButton(stop, cutaway = false) {
      const b = command('cart');
      b.hidden = !!cutaway;
      const next = stop?.lift ? moved % 3 : null;
      const title = stop?.lift ? ['Send up', 'Send down', 'Roll out'][next] : 'Lift';
      b.disabled = !!stop?.lift && motion !== moved;
      b.innerHTML = icon(stop?.lift ? ['up', 'down', 'return'][next] : 'dining') + title;
      b.setAttribute('aria-label', stop?.lift ? title : 'Snack lift');
    }
    function teaButton(stop, cutaway = false) {
      const b = command('tea');
      b.hidden = !!cutaway;
      const label = stop?.tea ? ['Pour', 'Pour again', 'Next set'][Number(moved)] : 'Tea';
      b.innerHTML = icon(stop?.tea && moved === 2 ? 'right' : 'tea') + label;
      b.setAttribute('aria-label', label);
    }
    function pour(cup) {
      if (!reduce.matches && motion < Number(moved)) return;
      if (moved === 2) {
        moved = 0;
        motion = 0;
        tour.serviceSet = (tour.serviceSet + 1) % tour.tea.length;
      } else {
        if (!moved) tour.firstCup = cup === 1 ? 1 : 0;
        else if (cup === tour.firstCup) return;
        moved = Number(moved) + 1;
        if (!reduce.matches) effect?.(pourSound);
      }
      teaButton(aisle.stop);
      roomCaption(aisle.stop);
      invalidate();
    }
    function stampButton(stop, cutaway = false) {
      const b = command('stamp');
      b.hidden = !!cutaway;
      const label = stop?.stamp ? (moved ? 'Next card' : 'Press') : 'Stamp';
      b.innerHTML = icon(stop?.stamp && moved ? 'right' : 'ticket') + label;
      b.setAttribute('aria-label', label);
    }
    function starButton(stop, cutaway = false) {
      const b = command('stars');
      b.hidden = cutaway;
      const done = moved === 4;
      const label = stop?.planet ? (done ? 'Lights on' : moved ? 'Next sky' : 'Start show') : 'Stars';
      b.innerHTML = icon(done ? 'sun' : 'star') + label;
      b.setAttribute('aria-label', label);
    }
    function stoveButton(stop, cutaway = false) {
      const b = command('grill');
      b.hidden = !!cutaway;
      const label = stop?.grill ? ['Grill squid', 'Flip', 'Take'][Number(moved)] : 'Stove';
      b.innerHTML = icon(stop?.grill && moved === 1 ? 'return' : 'dining') + label;
      b.setAttribute('aria-label', label);
    }
    function screenButton(stop, section = false) {
      const b = command('screen');
      const label = stop?.screen && moved ? 'Sun' : 'Rain';
      b.innerHTML = icon(stop?.screen && moved ? 'sun' : 'rain') + label;
      b.setAttribute('aria-label', label);
      b.hidden = !!(section || stop?.tip);
      command('tip').hidden = !!section;
    }
    function tipButton(stop) {
      const b = command('tip');
      const label = stop?.tip ? (moved ? 'Seats out' : 'Fold away') : 'Seats';
      b.innerHTML = icon(stop?.tip ? (moved ? 'up' : 'down') : 'coach') + label;
      b.setAttribute('aria-label', label);
      if (stop?.tip) b.setAttribute('aria-pressed', moved);
      else b.removeAttribute('aria-pressed');
    }
    function bedButton(stop) {
      const target = command('beds');
      // Keep three big controls on narrow screens. The two shortcuts
      // are both available outside and follow the room being visited.
      command('piano').hidden = !!stop && !stop.keys && stop.car !== 1;
      target.hidden = !!stop && stop.car === 1;
      const label = stop?.beds ? (moved ? 'Fold up' : 'Fold down') : 'Beds';
      target.innerHTML = icon('bed') + label;
      target.setAttribute('aria-label', label);
      if (stop?.beds) target.setAttribute('aria-pressed', moved);
      else target.removeAttribute('aria-pressed');
    }
    function pianoButton(stop) {
      const playing = piano.playing && stop?.keys;
      if (!stop?.keys) piano.stop();
      const target = command('piano'),
        label = playing ? 'Stop' : stop?.keys ? 'Play tune' : 'Piano';
      target.innerHTML = icon(playing ? 'pause' : stop?.keys ? 'play' : 'piano') + label;
      target.setAttribute('aria-label', label);
      if (stop?.keys) target.setAttribute('aria-pressed', !!playing);
      else target.removeAttribute('aria-pressed');
    }
    function skyButton(stop) {
      const target = command('sky'),
        label = stop?.sky ? 'Next season' : 'Sky window';
      target.innerHTML = icon('sun') + label;
      target.setAttribute('aria-label', label);
    }
    function roomCaption(stop) {
      const caption =
        (stop.lift
          ? motion !== moved
            ? ['', 'Going up', 'Going down', 'Returning'][moved]
            : ['Snack lift', 'Upper deck', 'Lower deck'][moved % 3]
          : stop.lunch && moved
            ? tour.service[tour.dish]
            : stop.tea
              ? tour.tea[tour.serviceSet]
              : stop.stamp
                ? tour.souvenirs[tour.design]
                : stop.planet
                  ? tour.planetarium[Number(moved)]
                  : stop.sky
                    ? tour.seasons[tour.season]
                    : stop.title) +
        ' · Car ' +
        (stop.number ?? stop.car + (tour.firstNumber ?? 1));
      frame.querySelector('.rr-caption span').textContent = caption;
      cursor.setAttribute('aria-valuetext', caption);
    }
    function boxButton(touring) {
      const key = command('box');
      key.hidden = touring && !aisle.box;
      const next = touring && aisle.open;
      const label = tour.counter
        ? touring
          ? next
            ? 'Next flavor'
            : 'Open cup'
          : 'Ice cream'
        : touring
          ? next
            ? 'Next room'
            : 'Open box'
          : 'Private room';
      key.setAttribute('aria-label', label);
      key.innerHTML = icon(next ? 'right' : 'dining') + (touring || tour.counter ? label : 'Room');
      if (touring && aisle.box) {
        const name = next ? aisle.meal : aisle.station;
        const caption = tour.counter ? name + ' · Car 7' : name + ' · Room ' + (aisle.index + 1);
        cursor.setAttribute('aria-valuetext', caption);
        frame.querySelector('.rr-caption span').textContent = caption;
      }
    }
    function showRoom(index) {
      aisle.select(index);
      aisle.time = 0;
      Object.assign(view, { x: aisle.x, z: aisle.eye, azimuth: aisle.yaw, elevation: aisle.tilt });
      cursor.parentElement.style.setProperty('--car', index);
      boxButton(true);
      lens.reset();
      invalidate();
    }
    function dial(index) {
      if (index === undefined) return;
      aisle.key = index;
      aisle.age = 0;
      cursor.value = Math.round((1000 * (index + 0.5)) / aisle.count);
      cursor.parentElement.style.setProperty('--car', index);
      const label = aisle.labels[index] + ' · ' + aisle.names[index];
      cursor.setAttribute('aria-valuetext', label);
      frame.querySelector('.rr-caption span').textContent = label + ' · Car 15';
      effect?.(stationBell(index));
      invalidate();
    }
    function updateTour() {
      if (aisle.box) {
        const index = Math.round((cursor.valueAsNumber * (aisle.count - 1)) / 1000);
        if (aisle.index !== index) showRoom(index);
        return;
      }
      if (aisle.phone) {
        const next = Math.min(aisle.count - 1, Math.floor((cursor.valueAsNumber * aisle.count) / 1000));
        if (aisle.key !== next) dial(next);
        return;
      }
      if (tour.rooms) {
        const index = Math.round(((tour.count - 1) * cursor.valueAsNumber) / 1000);
        const stop = tour.rooms[index];
        if (aisle.stop === stop && !doorway) return;
        if (doorway) {
          doorway = open = false;
          door = 0;
          doorButton();
        }
        aisle.stop = stop;
        if (tour.tilting) {
          moved = motion = 0;
          tiltSeatButton(stop);
        }
        if (tour.windowSeats) {
          aisle.chair = null;
          singleButton(stop);
        }
        if (tour.cafe) {
          moved = false;
          motion = 0;
          dessertButton(stop);
        }
        if (tour.balcony) {
          moved = false;
          motion = 0;
          deckButton(stop);
          if (tour.service) mealButton(stop);
          if (tour.miniature) modelButton(stop);
        }
        if (piano) pianoButton(stop);
        if (tour.fans) fanButton(stop);
        if (tour.screen) {
          moved = false;
          motion = 0;
          screenButton(stop);
        }
        if (tour.tip) tipButton(stop);
        if (tour.bothDecks) stairsButton(stop);
        if (tour.cart) {
          moved = motion = 0;
          cartButton(stop);
        }
        if (tour.tea) {
          moved = 0;
          motion = 0;
          teaButton(stop);
        }
        if (tour.souvenirs) {
          moved = false;
          motion = 0;
          stampButton(stop);
        }
        if (tour.planetarium) {
          moved = false;
          motion = 0;
          starButton(stop);
        }
        if (tour.grill) {
          moved = false;
          motion = 0;
          stoveButton(stop);
        }
        if (tour.beds) {
          moved = false;
          motion = 0;
          bedButton(stop);
        }
        if (tour.skylight) skyButton(stop);
        if (tour.ocean) oceanButton(stop);
        roomCaption(stop);
        cursor.parentElement.style.setProperty('--car', index);
        Object.assign(view, { x: stop.x, z: stop.eye, azimuth: stop.yaw, elevation: stop.tilt });
        lens.reset();
        return;
      }
      if (doorway) {
        doorway = open = false;
        door = 0;
        view.azimuth = aisle.yaw;
        view.elevation = aisle.tilt;
        view.z = aisle.eye;
        lens.reset();
        doorButton();
      }
      const t = cursor.valueAsNumber / 1000;
      view.x = aisle.start + t * aisle.distance;
      // Turn gently toward the buffet gauge or the small desk. Keep any
      // additional angle the player chose by dragging the picture.
      if (aisle.turn) {
        const a = Math.max(0, 1 - (aisle.recess ? 8 : 4) * (1 - t));
        const curve = a * a * (3 - 2 * a);
        view.azimuth += (curve - (aisle.curve ?? 0)) * aisle.turn;
        if (aisle.lookDown) view.elevation -= (curve - (aisle.curve ?? 0)) * aisle.lookDown;
        aisle.curve = curve;
      }
      const count = aisle.count ?? tour.count;
      const row = aisle.lateral ? Math.round((count - 1) * t) : Math.min(count - 1, Math.floor(count * t));
      if (tour.choices && aisle.hasMotion && aisle.item !== row) {
        aisle.item = row;
        if (tour.vending || tour.printer) tour.choices.fill(false);
        moved = tour.choices[row];
        motion = Number(moved);
        updateMotion();
      }
      if (aisle.lateral) {
        // Slide continuously between the four real seat anchors.
        const index = t * (count - 1),
          i = Math.floor(index);
        const a = aisle.lateral[i],
          b = aisle.lateral[Math.min(i + 1, count - 1)];
        aisle.side = a + (b - a) * (index - i);
      }
      cursor.parentElement.style.setProperty('--car', row);
      cursor.setAttribute(
        'aria-valuetext',
        seats?.labels?.[aisle.item] ?? (aisle.unit ?? tour.unit) + ' ' + (row + 1) + ' of ' + count,
      );
    }
    cursor.oninput = () => {
      if (selection === 'tilt') {
        motion = moved = cursor.valueAsNumber / 500 - 1;
        tiltSlider();
        return invalidate();
      }
      if (yard) return selectBox(cursor.valueAsNumber);
      if (table) return selectBay(cursor.valueAsNumber);
      if (packing) {
        packing.choose(cursor.valueAsNumber);
        caseSlider();
        return invalidate();
      }
      if (selection === 'mark') {
        selectedSign = notice = cursor.valueAsNumber;
        markSlider();
        invalidate();
        return;
      }
      if (selection === 'pistons') {
        if (revolving) playCycle(false);
        degrees = cursor.valueAsNumber;
        pistonSlider();
        invalidate();
        return;
      }
      if (join) {
        join.paused = true;
        join.time = join.duration * (cursor.valueAsNumber / 1000);
        join.direction = join.time === join.duration ? -1 : 1;
        joinButton();
        joinSlider();
        invalidate();
        return;
      }
      if (selection === 'tour') {
        updateTour();
        invalidate();
        return;
      }
      if (selection === 'cab' || selection === 'meter' || selection === 'snow') {
        updateSpeed();
        invalidate();
        return;
      }
      if (selection !== 'side' && selection !== 'roof') {
        const value = cursor.value;
        preset('side');
        cursor.value = value;
        view.span = 14.75;
        view.radius = 17.5;
      }
      view.x = -2 - ((length - 4) * cursor.valueAsNumber) / 1000;
      updateCar();
      invalidate();
    };
    function updateLift() {
      const up = arm.raised !== swapped;
      const name = up ? 'Lower arm' : 'Raise arm';
      const b = command('lift');
      b.innerHTML = icon(up ? 'down' : 'up') + name;
      b.setAttribute('aria-label', name);
    }
    function updateMotion() {
      const button = command(seats.id);
      button.setAttribute('aria-pressed', moved);
      const title = moved
        ? seats.back
        : seats.labels
          ? tour.printer
            ? 'Print ' + seats.labels[aisle.item ?? 0]
            : 'Get ' + seats.labels[aisle.item ?? 0].toLowerCase()
          : seats.title;
      button.innerHTML = icon(seats.icon) + title;
      button.setAttribute('aria-label', title);
    }
    function actionFor(id) {
      if (id === 'pack' && packing) preset('front');
      else if (id === 'carry' && packing) transfer();
      else if (id === 'nextcase' && packing) {
        packing.choose((packing.selected + 1) % packing.lift.length);
        caseSlider();
      } else if (id === 'turntable' && table) preset('front');
      else if (id === 'bay' && table) selectBay((table.road + 1) % bays);
      else if (id === 'park' && table) {
        table.park();
        tableSlider();
      } else if (id === 'yard' && yard) preset('side');
      else if (id === 'hoist' && yard) {
        yard.target = 1 - yard.target;
        if (yard.target) yard.off.add(yard.i);
        else yard.off.delete(yard.i);
        boxLabel();
      } else if (id === 'nextbox' && yard) selectBox((yard.i + 1) % boxes.length);
      else if (id === 'revolve' && selection === 'pistons') playCycle(!revolving);
      else if (id === 'pistons' && selection === 'pistons') preset('front');
      else if (id === 'couple' && join) {
        join.paused = !join.paused;
        if (!join.paused && (join.time === join.duration || (join.time === 0 && !reduce.matches)))
          effect?.(releaseAir);
        joinButton();
      } else if (id === 'both' && join) {
        join.both = !join.both;
        view.azimuth = join.both ? -1.701 : -Math.PI / 2;
        view.elevation = join.both ? 0.127 : 0.143;
        lens.reset();
        joinButton();
      } else if (id === 'power' || id === 'brake') {
        cursor.value = speed + (id === 'power' ? 25 : -25);
        updateSpeed();
      } else if (id === 'box' && (tour.compartments || tour.counter)) {
        if (selection !== 'tour' || !aisle.box) preset('tour', 'box');
        else if (aisle.open) {
          const next = (aisle.index + 1) % aisle.count;
          cursor.value = (1000 * next) / (aisle.count - 1);
          showRoom(next);
        } else {
          aisle.open = true;
          boxButton(true);
          if (!reduce.matches) effect?.(chinaSound);
          invalidate();
        }
      } else if (id === 'phone' && tour.phone) {
        if (selection === 'tour' && aisle.phone) dial((aisle.key + 1) % aisle.count);
        else preset('tour', 'phone');
      } else if (id === 'tilt') {
        if (selection === 'tilt') moved = moved < 0 ? 1 : -1;
        else preset('tilt');
      } else if (id === 'partition' && tour?.pendulum) {
        if (selection === 'tour' && aisle.stop?.gallery) tour.album = (tour.album ?? 0) + 1;
        else if (selection === 'tour' && (aisle.stop?.partition || aisle.stop?.table)) {
          moved = !moved;
          tiltSeatButton(aisle.stop);
        } else {
          view.x = stage.carCenter(0);
          preset('tour', true);
        }
      } else if (id === 'azusa') {
        view.x = stage.carCenter(selection === 'tour' && aisle.stop?.car === 5 ? 0 : 5);
        preset('tour');
      } else if (id === 'snow' && tour?.snow) {
        preset(selection === 'snow' ? 'front' : 'snow');
      } else if (id === 'light') {
        dark = !dark;
        frame.classList.toggle('is-dark', dark);
        command('light').setAttribute('aria-pressed', dark);
        command('light').innerHTML = icon(dark ? 'sun' : 'moon');
      } else if (id === 'lift' && arm) {
        swapped = !swapped;
        updateLift();
      } else if (id === 'partner' && arm) {
        view.x = stage.carCenter(partner.car);
        preset('roof');
      } else if (id === 'sit') {
        if (selection === 'tour' && aisle.stop?.single) sitAt(aisle.chair ? undefined : aisle.stop.place);
        else {
          view.x = stage.carCenter(3);
          preset('tour', true);
        }
      } else if (id === 'room' && selection === 'tour') {
        if (aisle.chair) return sitAt(aisle.place ^ 1);
        const index = (tour.rooms.indexOf(aisle.stop) + 1) % tour.count;
        cursor.value = Math.round((1000 * index) / (tour.count - 1));
        updateTour();
      } else if (id === 'bell' && selection === 'tour') {
        // Face the nearest entrance on the platform side. The reversed
        // cab's leaves and vestibule have already been turned together.
        const { center } = stage.nearestDoor(view.x);
        view.x = center;
        view.z = 2.346;
        view.azimuth = Math.PI / 2;
        view.elevation = -0.021;
        lens.reset();
        doorway = true;
        open = !open;
        if (door === 0 || door === 1) effect?.(open ? openChime : closeChime);
        doorButton();
      } else if (id === 'blinds') {
        lowered = !lowered;
        const b = command('blinds');
        b.setAttribute('aria-pressed', lowered);
        b.setAttribute('aria-label', lowered ? 'Raise blinds' : 'Lower blinds');
      } else if (curtain && id === 'mark' && selection === 'mark') {
        // Normalise at the seam so the roll always travels forwards.
        selectedSign %= roll.length;
        notice = selectedSign;
        selectedSign++;
        invalidate();
      } else if (id === 'miniature') {
        if (selection === 'tour' && aisle.stop?.miniature) {
          if (reduce.matches) metres += Math.PI * engine.radius * 0.5;
          else moved = !moved;
          modelButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.miniature).car);
          preset('tour');
        }
      } else if (id === 'balcony') {
        if (selection === 'tour' && aisle.stop?.deck) {
          moved = !moved;
          deckButton(aisle.stop);
          roomCaption(moved ? { ...aisle.stop, title: 'Open deck' } : aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.deck).car);
          preset('tour', true);
        }
      } else if (id === 'cloth' && selection === 'tour') {
        moved = !moved;
        clothButton(true);
        invalidate();
      } else if (id === 'fans') {
        if (selection === 'tour' && aisle.stop.fan) {
          if (reduce.matches) fanAngle += Math.PI / 3;
          else fanOn = !fanOn;
          fanButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.fan).car);
          preset('tour', true);
        }
      } else if (id === 'lamps') {
        if (selection === 'tour') {
          moved = !moved;
          lampsButton(true);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.bulb).car);
          preset('tour', true);
        }
      } else if (id === 'tip') {
        if (selection === 'tour' && aisle.stop?.tip) {
          moved = !moved;
          tipButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.tip).car);
          preset('tour', true);
        }
      } else if (id === 'screen') {
        if (selection !== 'tour' || !aisle.stop?.screen) {
          const i = tour.rooms.findIndex((r) => r.screen);
          view.x = stage.carCenter(tour.rooms[i].car);
          preset('tour');
          cursor.valueAsNumber = Math.round((1000 * i) / (tour.rooms.length - 1));
          updateTour();
        }
        moved = !moved;
        if (moved && !reduce.matches) effect?.(rainSound);
        screenButton(aisle.stop);
        roomCaption(moved ? { ...aisle.stop, title: 'Rain curtains' } : aisle.stop);
        invalidate();
      } else if (id === 'lunch') {
        if (selection === 'tour' && aisle.stop.lunch) {
          if (moved) {
            tour.dish = (tour.dish + 1) % tour.service.length;
            motion = 0;
          } else if (!reduce.matches) effect?.(chinaSound);
          moved = !moved;
          mealButton(aisle.stop);
          roomCaption(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.lunch).car);
          preset('tour');
        }
      } else if (id === 'stairs') {
        if (selection === 'tour') {
          const stop = aisle.stop;
          const index = tour.rooms.findIndex(
            (r) => r.car === stop.car && r.level === (stop.level === 1 ? 0 : 1) && r.byGlass === stop.byGlass,
          );
          cursor.value = Math.round((1000 * index) / (tour.rooms.length - 1));
          updateTour();
        } else {
          view.x = stage.carCenter(tour.topCar);
          preset('tour', true);
        }
      } else if (id === 'cart') {
        if (selection === 'tour' && aisle.stop?.lift) {
          if (motion !== moved) return;
          if (moved === 3) moved = motion = 0;
          ++moved;
          cartButton(aisle.stop);
          roomCaption(aisle.stop);
        } else {
          const current = stage.carAt(view.x);
          const index = tour.rooms.findIndex(
            (r) => r.lift && (tour.rooms.at(-1).car < 8 || current >= 8 === r.car >= 8),
          );
          if (selection !== 'tour') preset('tour');
          cursor.value = Math.round((1000 * index) / (tour.rooms.length - 1));
          updateTour();
        }
      } else if (id === 'tea') {
        if (selection === 'tour' && aisle.stop.tea) pour();
        else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.tea).car);
          preset('tour', true);
        }
      } else if (id === 'stamp') {
        if (selection === 'tour' && aisle.stop.stamp) {
          if (moved) {
            tour.design = (tour.design + 1) % tour.souvenirs.length;
            motion = 0;
          } else if (!reduce.matches) effect?.(stampSound);
          moved = !moved;
          stampButton(aisle.stop);
          roomCaption(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.stamp).car);
          preset('tour', true);
        }
      } else if (id === 'stars') {
        if (selection === 'tour' && aisle.stop.planet) {
          moved = (Number(moved) + 1) % tour.planetarium.length;
          if (!moved) motion = 0;
          starButton(aisle.stop);
          roomCaption(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.planet).car);
          preset('tour', true);
        }
      } else if (id === 'grill') {
        if (selection === 'tour' && aisle.stop.grill) {
          moved = (Number(moved) + 1) % 3;
          if (!moved) motion = 0;
          stoveButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.grill).car);
          preset('tour', true);
        }
      } else if (id === 'beds') {
        if (selection === 'tour' && aisle.stop.beds) {
          moved = !moved;
          bedButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.beds).car);
          preset('tour');
        }
      } else if (id === 'piano') {
        if (selection === 'tour' && aisle.stop.keys) piano.toggle();
        else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.keys).car);
          preset('tour', true);
        }
      } else if (id === 'ocean') {
        if (selection === 'tour' && aisle.stop.swivel) {
          moved = !moved;
          oceanButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(0);
          preset('tour');
        }
      } else if (id === 'sky') {
        if (selection === 'tour' && aisle.stop.sky) {
          tour.season = (tour.season + 1) % tour.seasons.length;
          roomCaption(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(stage.carAt(view.x) === 5 ? 5 : 0);
          preset('tour', true);
        }
      } else if (id === 'cafe' && tour.rooms) {
        if (selection === 'tour' && aisle.stop.meal) {
          moved = !moved;
          dessertButton(aisle.stop);
          invalidate();
        } else {
          view.x = stage.carCenter(tour.rooms.find((r) => r.meal).car);
          preset('tour');
        }
      } else if (id === 'cafe') {
        view.x = stage.carCenter(selection === 'tour' && aisle.car === 7 ? 2 : 7);
        preset('tour', 'cafe');
      } else if (id === 'panorama') {
        preset('tour', selection === 'tour' && aisle.mode === 'front' ? false : 'front');
      } else if (tour?.panorama && id === seats?.id && (selection !== 'tour' || aisle.mode !== id)) {
        preset('tour', id);
      } else if (id === seats?.id) {
        if (seats.shortcut && (selection !== 'tour' || !aisle.hasMotion)) {
          const mode = tour.choices || tour.privacy ? seats.id : false;
          if (seats.everyRow || !tour.path(stage.carAt(view.x), mode).hasMotion)
            view.x = stage.carCenter(seats.target);
          preset('tour', mode);
        } else {
          moved = !moved;
          if (tour.choices) tour.choices[aisle.item] = moved;
          if (moved && seats.cue) effect?.(seats.cue);
          updateMotion();
        }
      } else if (id === 'meter' && selection === 'meter') {
        preset('tour');
        cursor.value = 1000;
        updateTour();
      } else if (id === 'special') {
        view.x = stage.carCenter(selection === 'tour' && aisle.car >= tour.special ? 0 : tour.special);
        preset('tour');
      } else if (id === 'level') {
        const car = stage.carAt(view.x);
        const inGreenCar = car === tour.green || car === tour.green + 1;
        const changeLevel = inGreenCar && selection === 'tour';
        const row = changeLevel ? cursor.value : '0';
        if (!inGreenCar) view.x = stage.carCenter(tour.green);
        preset('tour', changeLevel && aisle.title === 'Upstairs');
        cursor.value = row;
        updateTour();
      } else if (id === 'in' || id === 'out') lens.adjust(id === 'in' ? 'Equal' : 'Minus');
      else preset(id === 'tour' && (selection === 'tour' || selection === 'meter') ? 'side' : id);
      invalidate();
    }
    frame.onclick = (e) => {
      const b = e.target.closest('[data-model]');
      if (b) actionFor(b.dataset.model);
    };
    canvas.addEventListener('pointerdown', lens.start);
    function release(event) {
      if (!lens.release(event)) return;
      if (packing) {
        const index = stage.caseAt(event.clientX, event.clientY);
        if (Number.isInteger(index)) transfer(index);
        else if (index === 'door') transfer();
        return;
      }
      if (table) {
        const bay = stage.bayAt(event.clientX, event.clientY);
        if (Number.isInteger(bay)) {
          if (bay === table.road) actionFor('park');
          else selectBay(bay);
        }
        return;
      }
      if (yard) {
        const tap = stage.boxAt(event.clientX, event.clientY);
        if (tap === yard.i) actionFor('hoist');
        else if (tap >= 0) selectBox(tap);
        return;
      }
      if (
        curtain &&
        ['front', 'rear', 'mark'].includes(selection) &&
        stage.signAt(event.clientX, event.clientY)
      )
        return actionFor('mark');
      if (selection === 'tour' && aisle.box) {
        const item = stage.itemAt(event.clientX, event.clientY);
        if (aisle.counter && Number.isInteger(item)) {
          if (item !== aisle.index) {
            cursor.value = (1000 * item) / (aisle.count - 1);
            showRoom(item);
          }
          actionFor('box');
        } else if (item === 'box') actionFor('box');
        return;
      }
      if (selection === 'tour' && aisle.phone) return dial(stage.itemAt(event.clientX, event.clientY));
      if (
        selection !== 'tour' ||
        (aisle.item === undefined &&
          !tour.desk &&
          !aisle.stop?.single &&
          !tour.lamps &&
          !tour.cloth &&
          !tour.privacy &&
          !aisle.stop?.table &&
          !aisle.stop?.gallery &&
          !aisle.stop?.partition &&
          !aisle.stop?.sky &&
          !aisle.stop?.swivel &&
          !aisle.stop?.deck &&
          !aisle.stop?.miniature &&
          !aisle.stop?.lunch &&
          !aisle.stop?.tea &&
          !aisle.stop?.lift &&
          !aisle.stop?.stamp &&
          !aisle.stop?.planet &&
          !aisle.stop?.grill &&
          !aisle.stop?.beds &&
          !aisle.stop?.screen &&
          !aisle.stop?.tip &&
          !aisle.stop?.fan &&
          !aisle.stop?.keys)
      )
        return;
      const index = stage.itemAt(event.clientX, event.clientY);
      if (index === undefined) return;
      if (aisle.stop?.single) return sitAt(index);
      if (aisle.stop?.partition || index === 'sonic') return actionFor('partition');
      if (tour.lamps && index === 'lamps') return actionFor('lamps');
      if (tour.cloth && index === 'cloth') return actionFor('cloth');
      if (aisle.stop?.miniature && index === 'miniature') return actionFor('miniature');
      if (aisle.stop?.deck) return actionFor('balcony');
      if (aisle.stop?.lunch && index === 'lunch') return actionFor('lunch');
      if (aisle.stop?.tea) return pour(index);
      if (aisle.stop?.lift && index === 'cart') return actionFor('cart');
      if (aisle.stop?.stamp && index === 'stamp') return actionFor('stamp');
      if (aisle.stop?.planet && index === 'stars') return actionFor('stars');
      if (aisle.stop?.grill && index === 'grill') return actionFor('grill');
      if (aisle.stop?.beds && index === 'beds') return actionFor('beds');
      if (aisle.stop?.screen && index === 'screen') return actionFor('screen');
      if (aisle.stop?.tip && index === 'tip') return actionFor('tip');
      if (aisle.stop?.fan && index === 'fans') return actionFor('fans');
      if (aisle.stop?.keys) return piano.tap(index);
      if (aisle.stop?.sky) return actionFor('sky');
      if (aisle.stop?.swivel) return actionFor('ocean');
      if (tour.privacy) {
        if (aisle.hasMotion) actionFor(seats.id);
        return;
      }
      if (tour.desk) {
        if (index < 0) return actionFor('room');
        cursor.value = (index * 1000) / (tour.count - 1);
        updateTour();
        invalidate();
        return;
      }
      cursor.value = (index * 1000) / (aisle.count - 1);
      updateTour();
      actionFor(seats.id);
    }
    for (const event of ['pointerup', 'pointercancel', 'lostpointercapture'])
      canvas.addEventListener(event, release);
    dialog.addEventListener('keydown', (e) => {
      if (e.target === cursor || e.altKey || e.ctrlKey || e.metaKey) return;
      if (selection === 'tour' && aisle.phone && e.key.length === 1 && aisle.labels.includes(e.key)) {
        if (!e.repeat) dial(aisle.labels.indexOf(e.key));
        e.preventDefault();
        e.stopPropagation();
        return;
      }
      if (selection === 'tour' && aisle.stop?.keys) {
        const note = 'AWSEDFTGYHUJK'.indexOf(e.code.startsWith('Key') ? e.code.slice(3) : '?');
        if (note >= 0) {
          if (!e.repeat) piano.tap(39 + note);
          e.preventDefault();
          e.stopPropagation();
          return;
        }
      }
      if (e.code === 'ArrowLeft' || e.code === 'ArrowRight') turn(e.code === 'ArrowLeft' ? -18 : 18, 0);
      else if (e.code === 'ArrowUp' || e.code === 'ArrowDown') turn(0, e.code === 'ArrowUp' ? -18 : 18);
      else if (!lens.adjust(e.code)) return;
      e.preventDefault();
      e.stopPropagation();
    });
    canvas.addEventListener('webglcontextlost', () => {
      if (!dialog.open || !frame.isConnected) return;
      dialog.close();
    });
    observer = new ResizeObserver(invalidate);
    observer.observe(canvas);
    preset('front');
    cancelAnimationFrame(request);
    paint(performance.now());
    dialog.querySelector('.rr-display-load').remove();
    dialog.dataset.ready = 'true';
    return close;
  } catch (e) {
    close();
    throw e;
  }
}
