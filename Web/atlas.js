import { destinations } from './routes.js';
import { coast } from './coast.js';
import { file } from './files.js';

const priority = [
  'Tokyo',
  ...destinations,
  'Osaka',
  'Nagoya',
  'Sendai',
  'Hiroshima',
  'Hakata',
  'Niigata',
  'Aomori',
  'Kyoto',
  'Yokohama',
  'Kochi',
  'Asahikawa',
  'Nagano',
  'Kanazawa',
  'Tottori',
  'Kushiro',
  'Wakkanai',
  'Nagasaki',
  'Akita',
  'Morioka',
];
const distance = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1]);
const between = (a, b, t) => [a[0] + t * (b[0] - a[0]), a[1] + t * (b[1] - a[1])];
function nearest(p, a, b) {
  const t = ((p[0] - a[0]) * (b[0] - a[0]) + (p[1] - a[1]) * (b[1] - a[1])) / (distance(a, b) ** 2 || 1);
  return distance(p, between(a, b, Math.min(1, Math.max(0, t))));
}
function along(path, t) {
  const lengths = path.slice(1).map((p, i) => distance(path[i], p));
  let d = t * lengths.reduce((a, b) => a + b, 0);
  for (let i = 0; i < lengths.length; i++) {
    if (d <= lengths[i]) return between(path[i], path[i + 1], d / lengths[i]);
    d -= lengths[i];
  }
  return path.at(-1);
}
function landPath() {
  const path = new Path2D();
  for (const ring of coast) {
    ring.forEach(([lon, lat], i) => (i ? path.lineTo(lon, -lat) : path.moveTo(lon, -lat)));
    path.closePath();
  }
  return path;
}

// The static relief, tracks and label placement are cached separately from
// the train markers. No map API, network requests or account needed.
export function createAtlas(canvas, game, pick) {
  const { cities, routes } = game;
  let drawing = null;
  const c = canvas.getContext('2d'),
    back = document.createElement('canvas'),
    g = back.getContext('2d');
  const land = landPath(),
    relief = new Image();
  let w = 0,
    h = 0,
    mid = 0,
    dpr = 1,
    z = 1,
    center = [137.62, 38.32],
    scale = 1,
    dirty = true,
    selection = null;
  let lines = [],
    labels = [],
    hover = null,
    traffic = false,
    origin = null,
    lastDay = 0,
    highlight = [];
  const tip = document.getElementById('jp-hover');
  relief.onload = () => {
    dirty = true;
  };
  relief.src = file('Art/Japan.jpg');
  const xy = ([x, y]) => [w / 2 + (x - center[0]) * scale * 0.91, mid + (center[1] - y) * scale];
  function change(zoom, x = w / 2, y = mid) {
    const next = Math.min(22, Math.max(1, zoom));
    center[0] += ((x - w / 2) / (0.91 * scale)) * (1 - z / next);
    center[1] -= ((y - mid) / scale) * (1 - z / next);
    z = next;
    if (z === 1) center = [137.62, 38.32];
    constrain();
  }
  function constrain() {
    center[0] = Math.max(129, Math.min(146, center[0]));
    center[1] = Math.max(24, Math.min(45, center[1]));
    dirty = true;
  }
  function focus(r) {
    if (!r) return change(1);
    const longitudes = r.path.map((p) => p[0]),
      latitudes = r.path.map((p) => p[1]);
    const a = [Math.min(...longitudes), Math.min(...latitudes)];
    const b = [Math.max(...longitudes), Math.max(...latitudes)];
    center = between(a, b, 0.5);
    const unit = Math.min(w / 16.7, (h - 62) / 15.4);
    const fit = Math.min((w - 96) / (0.91 * (b[0] - a[0]) + 0.2), (h - 122) / (b[1] - a[1] + 0.2));
    z = unit > 0 ? Math.max(1, Math.min(18, fit / unit)) : 1;
    dirty = true;
  }
  function stroke(color, width, dash = []) {
    g.strokeStyle = color;
    g.lineWidth = width;
    g.setLineDash(dash);
    g.stroke();
    g.setLineDash([]);
  }
  function circle(p, r, color, edge, width = 1) {
    g.beginPath();
    g.arc(...p, r, 0, Math.PI * 2);
    g.fillStyle = color;
    g.fill();
    if (edge) stroke(edge, width);
  }
  function terrain() {
    const bg = g.createRadialGradient(w * 0.6, h * 0.45, 10, w * 0.5, h * 0.5, Math.max(w, h) * 0.72);
    bg.addColorStop(0, '#235665');
    bg.addColorStop(1, '#082435');
    g.fillStyle = bg;
    g.fillRect(0, 0, w, h);
    g.beginPath();
    const interval = z > 6 ? 0.5 : 2;
    for (let a = 118; a < 158; a += interval) {
      const x = xy([a, 0])[0];
      g.moveTo(x, 0);
      g.lineTo(x, h);
    }
    for (let a = 21; a < 55; a += interval) {
      const y = xy([0, a])[1];
      g.moveTo(0, y);
      g.lineTo(w, y);
    }
    stroke('#8dcdd115', 1);
    g.textAlign = 'center';
    g.font = '500 12px system-ui';
    g.fillStyle = '#abd3df8c';
    for (const [p, label] of [
      [[134.8, 39.6], 'S E A   O F   J A P A N'],
      [[141.1, 33.15], 'P A C I F I C   O C E A N'],
    ]) {
      if (w > 550) g.fillText(label, ...xy(p));
    }
    g.save();
    g.translate(...xy([0, 0]));
    g.scale(scale * 0.91, scale);
    for (const [width, color] of [
      [20, '#51c1c515'],
      [9, '#59dfe422'],
      [2, '#b0dacf'],
    ]) {
      g.lineWidth = width / scale;
      g.strokeStyle = color;
      g.stroke(land);
    }
    g.clip(land, 'evenodd');
    g.fillStyle = '#8ec4a5';
    g.fillRect(118, -55, 44, 32);
    if (relief.naturalWidth) {
      g.globalCompositeOperation = 'multiply';
      g.filter = 'contrast(' + (z > 4 ? 1.1 : 1.55) + ')';
      g.drawImage(relief, 128, -46, 20, 16);
    }
    g.restore();
  }
  function adjacent(r) {
    return highlight.length ? highlight.includes(r.id) : origin && (r.a === origin || r.b === origin);
  }
  function track(r) {
    const path = r.path.map(xy);
    const owned = game.byId.has(r.id),
      next = game.connected(r);
    lines.push({ path, r });
    const active = r === selection || hover === r || adjacent(r);
    g.beginPath();
    path.forEach((p, i) => (i ? g.lineTo(...p) : g.moveTo(...p)));
    if (traffic && !active) {
      const fare = game.byId.get(r.id)?.fare;
      const demand = game.demand(r, fare),
        back = game.demand(r, fare, true);
      const level = (demand[0] + back[0] + (demand[1] + back[1]) * 3) / 2;
      stroke('#143443', 7);
      stroke(level >= 5500 ? '#ff8056' : level >= 2400 ? '#ffcc66' : '#71dee7', level >= 5500 ? 5 : 3);
    } else if (active || owned || next) {
      stroke('#092638', active ? 9 : owned ? 7 : 5);
      stroke(
        active ? '#ffc350' : owned ? '#23f6c6' : '#ffffff',
        active ? 5 : owned ? 4 : 2.6,
        owned ? [] : [5, 4],
      );
    } else {
      stroke('#173942b0', 3);
      stroke('#e4fff0ab', 1.35, [3, 4]);
    }
  }
  function station(name) {
    const p = xy(cities[name]),
      owned = game.hubs.has(name),
      star = destinations.includes(name);
    const active =
      name === origin ||
      highlight.some((id) => [routes[id].a, routes[id].b].includes(name)) ||
      (selection && (name === selection.a || name === selection.b));
    if (star || active || owned) {
      const color = active ? '#ffbe4a' : owned ? '#52f2c4' : '#ffca69';
      circle(p, 14, color + '40');
      circle(p, star ? 8 : 6, color, '#082536', 2.5);
      if (star) {
        g.fillStyle = '#082536';
        g.font = 'bold 13px system-ui';
        g.textAlign = 'center';
        g.fillText('★', p[0], p[1] + 4.5);
      } else circle(p, 2.5, '#0b3340');
    } else circle(p, z > 2 ? 4 : 3, '#edf8ec', '#183946', 1.6);
  }
  function label(name) {
    if (!cities[name]) return;
    const [x, y] = xy(cities[name]);
    if (x < 0 || x > w || y < 0 || y > h) return;
    const star = destinations.includes(name),
      owned = game.hubs.has(name);
    const active =
      name === origin ||
      highlight.some((id) => [routes[id].a, routes[id].b].includes(name)) ||
      (selection && (name === selection.a || name === selection.b));
    const major = star || owned || active || priority.slice(0, 10).includes(name);
    if (!major && z === 1 && !priority.includes(name)) return;
    const size = (major ? 14 : 12) + (z > 2 ? 1 : 0) - (w < 550 ? 2 : 0);
    g.font = (major ? 'bold ' : '600 ') + size + 'px system-ui';
    const width = g.measureText(name).width + 6;
    const left = [
      'Matsuyama',
      'Osaka',
      'Hiroshima',
      'Hakata',
      'Kyoto',
      'Niigata',
      'Akita',
      'Nagano',
      'Kanazawa',
      'Nagasaki',
      'Aomori',
      'Sapporo',
    ].includes(name);
    const dx = left ? -1 : 1,
      dy = name === 'Tokyo' ? -1 : 1;
    const spots = [
      [dx, 0],
      [dx, dy * 0.65],
      [dx, -dy * 0.65],
      [0, dy * 1.2],
      [0, -dy * 1.2],
      [-dx, 0],
      [-dx, dy * 0.65],
      [-dx, -dy * 0.65],
    ];
    for (const [u, v] of spots) {
      const a = x + u * (width / 2 + 9),
        b = y + v * 17;
      if (a - width / 2 < 3 || a + width / 2 > w - 3 || b < 10 || b > h - 10) continue;
      if (labels.some((l) => Math.abs(a - l.a) < (width + l.width) / 2 + 3 && Math.abs(b - l.b) < 18))
        continue;
      labels.push({ a, b, width, name });
      g.textAlign = 'center';
      g.lineWidth = 3.8;
      g.strokeStyle = '#0b2535ee';
      g.strokeText(name, a, b + size * 0.35);
      g.fillStyle = active ? '#ffe09a' : owned ? '#70ffda' : star ? '#ffda89' : '#f6fcfc';
      g.fillText(name, a, b + size * 0.35);
      break;
    }
  }
  function redraw() {
    dirty = false;
    const inset = h < 300 ? 58 : h < 400 ? 42 : 62;
    mid = (h - inset) / 2 + 6;
    scale = Math.min(w / 16.7, (h - inset) / 15.4) * z;
    g.setTransform(dpr, 0, 0, dpr, 0, 0);
    g.lineJoin = g.lineCap = 'round';
    terrain();
    lines = [];
    labels = [];
    const weight = (r) =>
      r === selection
        ? 5
        : r === hover
          ? 4
          : adjacent(r)
            ? 3
            : game.byId.has(r.id)
              ? 2
              : game.connected(r)
                ? 1
                : 0;
    [...routes].sort((a, b) => weight(a) - weight(b)).forEach(track);
    if (drawing) {
      const path = drawing.path.map(xy);
      g.beginPath();
      path.forEach(([x, y], i) => (i ? g.lineTo(x, y) : g.moveTo(x, y)));
      stroke('#092638', 9);
      stroke('#ffce68', 4, [7, 5]);
      for (const p of drawing.points) circle(xy(p), 6, '#ffce68', '#092638', 2);
    }
    const all = Object.keys(cities);
    all.forEach(station);
    const neighbors = origin
      ? [origin, ...routes.filter(adjacent).map((r) => (r.a === origin ? r.b : r.a))]
      : [];
    [
      ...new Set([...neighbors, ...(selection ? [selection.a, selection.b] : []), ...priority, ...all]),
    ].forEach(label);
  }
  function draw(r, fraction, city, highlighted) {
    if (highlight.join() !== highlighted.join()) {
      highlight = highlighted;
      dirty = true;
    }
    if (origin !== city || (traffic && lastDay !== game.day)) {
      origin = city;
      lastDay = game.day;
      dirty = true;
    }
    if (w !== canvas.clientWidth || h !== canvas.clientHeight || dpr !== Math.min(devicePixelRatio, 2)) {
      w = canvas.clientWidth;
      h = canvas.clientHeight;
      dpr = Math.min(devicePixelRatio, 2);
      canvas.width = back.width = Math.round(w * dpr);
      canvas.height = back.height = Math.round(h * dpr);
      dirty = true;
    }
    if (!w || !h) return;
    if (selection !== r) {
      selection = r;
      dirty = true;
    }
    if (dirty) redraw();
    c.setTransform(1, 0, 0, 1, 0, 0);
    c.drawImage(back, 0, 0);
    c.scale(dpr, dpr);
    for (const l of game.lines) {
      for (const t of l.fleet) {
        const path = lines.find((v) => v.r.id === t.edge).path;
        const pos = t.waiting ? 0 : (t.precise ?? (t.ticks + fraction) / t.duration);
        const p = along(path, t.reverse ? 1 - pos : pos);
        const q = along(path, t.reverse ? 1 - pos - 0.01 : pos + 0.01);
        c.save();
        c.translate(...p);
        c.rotate(Math.atan2(q[1] - p[1], q[0] - p[0]));
        c.fillStyle = game.models[t.model].freight ? '#ffbd60' : 'white';
        c.strokeStyle = '#073c4d';
        c.lineWidth = 1.8;
        c.beginPath();
        c.roundRect(-7, -4, 14, 8, [2, 4, 4, 2]);
        c.fill();
        c.stroke();
        c.fillStyle = '#123340';
        c.fillRect(1, -2, 3, 4);
        c.fillRect(-4, -2, 2, 4);
        c.restore();
      }
    }
  }
  function hit(p) {
    const city = labels.find((l) => Math.abs(p[0] - l.a) < l.width / 2 && Math.abs(p[1] - l.b) < 10);
    if (city) return city.name;
    let best = 13,
      match;
    for (const { path, r } of lines) {
      for (let i = 1; i < path.length; i++) {
        const d = nearest(p, path[i - 1], path[i]);
        if (d <= best) {
          match = r;
          best = d;
        }
      }
    }
    for (const [name, geo] of Object.entries(cities)) {
      if (distance(p, xy(geo)) < 7) return name;
    }
    return match;
  }
  function point(e) {
    const b = canvas.getBoundingClientRect();
    return [e.clientX - b.left, e.clientY - b.top];
  }
  let drag;
  function tooltip(target, p) {
    tip.hidden = true;
    if (!target || w < 540) return;
    const amount = (v) => v.toLocaleString('en-US');
    if (typeof target === 'string') {
      const town = game.s.towns[target];
      tip.textContent =
        target +
        ' · ' +
        (game.hubs.get(target) || 0) +
        ' lines\n+' +
        amount(town.growth) +
        ' residents · Choose station';
    } else {
      const fare = game.byId.get(target.id)?.fare;
      const row = (rev) => {
        const [riders, goods] = game.demand(target, fare, rev);
        return (
          (rev ? target.b + ' → ' + target.a : target.a + ' → ' + target.b) +
          '   ' +
          amount(riders) +
          ' riders' +
          (goods ? '  ·  ' + amount(goods) + ' t' : '')
        );
      };
      tip.textContent = target.name + ' · Daily demand\n' + row(false) + '\n' + row(true);
    }
    tip.hidden = false;
    tip.style.left = Math.max(6, Math.min(w - tip.offsetWidth - 6, p[0] + 16)) + 'px';
    tip.style.top = (p[1] + tip.offsetHeight + 18 > h ? p[1] - tip.offsetHeight - 12 : p[1] + 16) + 'px';
  }
  canvas.onpointerdown = (e) => {
    tip.hidden = true;
    canvas.setPointerCapture(e.pointerId);
    drag = { id: e.pointerId, p: point(e), start: point(e) };
  };
  canvas.onpointermove = (e) => {
    const p = point(e);
    if (!drag) {
      const target = hit(p);
      if (e.pointerType === 'mouse') tooltip(drawing && typeof target !== 'string' ? null : target, p);
      canvas.style.cursor = drawing ? 'crosshair' : target ? 'pointer' : 'grab';
      if (target !== hover) {
        hover = target;
        dirty = true;
      }
    } else if (drag.id === e.pointerId) {
      center[0] -= (p[0] - drag.p[0]) / (0.91 * scale);
      center[1] += (p[1] - drag.p[1]) / scale;
      drag.p = p;
      constrain();
    }
  };
  canvas.onpointerup = (e) => {
    if (drag?.id !== e.pointerId) return;
    const p = point(e);
    if (distance(p, drag.start) < 6) {
      const target = hit(p);
      if (drawing) {
        const coord = [center[0] + (p[0] - w / 2) / (scale * 0.91), center[1] - (p[1] - mid) / scale];
        if (typeof target === 'string') pick(target);
        else {
          g.save();
          g.resetTransform();
          const onLand = g.isPointInPath(land, coord[0], -coord[1], 'evenodd');
          g.restore();
          pick(
            coord.map((v) => Math.round(v * 10000) / 10000),
            onLand,
          );
        }
      } else if (target) pick(target);
    }
    drag = null;
    hover = null;
    dirty = true;
  };
  canvas.onpointercancel = () => {
    drag = null;
  };
  canvas.onpointerleave = () => {
    tip.hidden = true;
    hover = null;
    dirty = true;
  };
  canvas.addEventListener(
    'wheel',
    (e) => {
      e.preventDefault();
      tip.hidden = true;
      change(z * Math.exp(-e.deltaY * 0.002), ...point(e));
    },
    { passive: false },
  );
  return {
    draw,
    sketch(points, path = points) {
      drawing = points ? { path, points } : null;
      dirty = true;
    },
    focus,
    station: (name) => {
      center = [...cities[name]];
      z = 7;
      dirty = true;
    },
    traffic: (value) => {
      traffic = value;
      dirty = true;
    },
    zoom: (factor) => change(z * factor),
    invalidate: () => {
      dirty = true;
    },
  };
}
