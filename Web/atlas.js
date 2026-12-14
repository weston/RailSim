import { positions } from './dispatch.js';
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

import { levels, usage } from './capacity.js';

// Two layers keep all the geography, stations and measured line colours
// cached while vehicles, the construction trace and drag handles move.
export function createAtlas(canvas, game, pick) {
  const { cities, routes } = game;
  const c = canvas.getContext('2d'),
    back = document.createElement('canvas'),
    g = back.getContext('2d');
  const land = landPath(),
    relief = new Image(),
    tip = document.getElementById('jp-hover');
  const mini = document.getElementById('jp-mini');
  let w = 0,
    h = 0,
    dpr = 1,
    scale = 1,
    z = 1,
    mid = 0,
    center = [137.6, 38.1],
    dirty = true,
    pending = null;
  let lines = [],
    labels = [],
    spots = [],
    trains = [],
    hover = null,
    origin = null,
    highlight = [],
    selection = null;
  let layer = 'lines',
    stops = null,
    drawing = null,
    mode = 'map',
    lastBin = -1,
    animation = null,
    masked = [];
  let drag = null,
    link = null;
  const fingers = new Map();
  const callouts = new WeakMap();
  const night = '#092636',
    mint = '#5bf5c4',
    gold = '#ffd366';
  const xy = ([x, y]) => [w / 2 + (x - center[0]) * scale * 0.91, mid + (center[1] - y) * scale];
  const geo = ([x, y]) => [center[0] + (x - w / 2) / (scale * 0.91), center[1] - (y - mid) / scale];
  const unit = () => Math.max(1, Math.min((w - 36) / 16.1, (h - 86) / 15.75));
  const first = () => game.routes[game.s.lines.at(-1).id];
  relief.onload = () => {
    dirty = true;
  };
  relief.src = file('Art/Japan.jpg');
  function constrain() {
    center[0] = Math.min(146, Math.max(128.5, center[0]));
    center[1] = Math.min(45.5, Math.max(29.7, center[1]));
    scale = unit() * z;
    dirty = true;
  }
  function change(zoom, x = w / 2, y = mid, pan = [0, 0]) {
    const anchor = geo([x - pan[0], y - pan[1]]);
    z = Math.max(1, Math.min(44, zoom));
    scale = unit() * z;
    center = [anchor[0] - (x - w / 2) / (scale * 0.91), anchor[1] + (y - mid) / scale];
    if (z === 1) center = [137.6, 38.1];
    constrain();
  }
  function focus(r) {
    if (!w || !h) {
      pending = () => focus(r);
      return;
    }
    if (!r) return change(1);
    const lon = r.path.map((p) => p[0]),
      lat = r.path.map((p) => p[1]);
    const a = [Math.min(...lon), Math.min(...lat)],
      b = [Math.max(...lon), Math.max(...lat)];
    center = between(a, b, 0.5);
    const fit = Math.min(
      (w - Math.min(208, w * 0.32)) / (0.91 * (b[0] - a[0]) + 0.12),
      (h - Math.min(220, h * 0.51)) / (b[1] - a[1] + 0.24),
    );
    z = Math.max(1, Math.min(36, fit / unit()));
    constrain();
  }
  function station(name) {
    if (!w || !h) {
      pending = () => station(name);
      return;
    }
    center = [...cities[name]];
    z = Math.min(40, Math.max(6, (Math.min(w, h) * 0.85) / unit()));
    constrain();
  }
  function home() {
    const path = game.lines.length === 1 ? first().path : game.lines.flatMap((l) => routes[l.id].path);
    focus({ path });
  }
  function miniMap() {
    if (!mini) return;
    const m = mini.getContext('2d');
    m.setTransform(1, 0, 0, 1, 0, 0);
    m.clearRect(0, 0, mini.width, mini.height);
    const size = mini.height / 16.2;
    m.translate(mini.width / 2, mini.height / 2);
    m.scale(size * 0.91, size);
    m.translate(-137.6, 38.1);
    m.fillStyle = '#acd0bb';
    m.fill(land, 'evenodd');
    const a = geo([0, 0]),
      b = geo([w, h]);
    m.strokeStyle = mint;
    m.lineWidth = 3.2 / size;
    m.fillStyle = '#27daaa47';
    m.fillRect(a[0], -a[1], b[0] - a[0], a[1] - b[1]);
    m.strokeRect(a[0], -a[1], b[0] - a[0], a[1] - b[1]);
  }
  function stroke(color, width, dash = []) {
    g.strokeStyle = color;
    g.lineWidth = width;
    g.setLineDash(dash);
    g.stroke();
    g.setLineDash([]);
  }
  function circle(p, r, color, edge, width = 1, ctx = g) {
    ctx.beginPath();
    ctx.arc(...p, r, 0, Math.PI * 2);
    ctx.fillStyle = color;
    ctx.fill();
    if (edge) {
      ctx.strokeStyle = edge;
      ctx.lineWidth = width;
      ctx.stroke();
    }
  }
  function path(points, ctx = g) {
    ctx.beginPath();
    points.forEach(([x, y], i) => (i ? ctx.lineTo(x, y) : ctx.moveTo(x, y)));
  }
  function terrain() {
    const bg = g.createLinearGradient(0, 0, w * 0.4, h);
    bg.addColorStop(0, '#1a5264');
    bg.addColorStop(1, '#0a2e47');
    g.fillStyle = bg;
    g.fillRect(0, 0, w, h);
    const grid = scale * (z < 2 ? 2 : z < 8 ? 1 : z < 17 ? 0.5 : 0.25),
      at = xy([138, 36]);
    g.beginPath();
    for (let x = at[0] % (grid * 0.91); x < w; x += grid * 0.91) {
      g.moveTo(x, 0);
      g.lineTo(x, h);
    }
    for (let y = at[1] % grid; y < h; y += grid) {
      g.moveTo(0, y);
      g.lineTo(w, y);
    }
    stroke('#a2e3f216', 1);
    g.save();
    g.translate(...xy([0, 0]));
    g.scale(scale * 0.91, scale);
    for (const [width, color] of [
      [34, '#1387a625'],
      [16, '#24a7b82a'],
      [6, '#64d8d532'],
      [2, '#b5e0ca'],
    ]) {
      g.lineWidth = width / scale;
      g.strokeStyle = color;
      g.stroke(land);
    }
    g.clip(land, 'evenodd');
    g.fillStyle = '#9aba98';
    g.fillRect(118, -55, 44, 32);
    if (relief.naturalWidth) {
      g.globalCompositeOperation = 'multiply';
      g.filter = 'contrast(1.22)';
      g.drawImage(relief, 128, -46, 20, 16);
      g.filter = 'none';
      g.globalCompositeOperation = 'source-over';
    }
    g.restore();
    // Settlements densify in discrete bands. Land clipping keeps the same
    // recognisable street grid out of the sea as the player zooms.
    if (z > 1.7) {
      g.save();
      const transform = new DOMMatrix([scale * 0.91, 0, 0, scale, ...xy([0, 0])]);
      const mask = new Path2D();
      mask.addPath(land, transform);
      g.clip(mask, 'evenodd');
      for (const [name, coord] of Object.entries(cities)) {
        const p = xy(coord);
        if (p[0] < -200 || p[0] > w + 200 || p[1] < -200 || p[1] > h + 200) continue;
        const rank = ['Tokyo', 'Osaka', 'Yokohama', 'Kyoto', 'Nagoya', 'Hakata', 'Sapporo'].includes(name)
          ? 4
          : 1;
        const size = rank + Math.min(6, Math.floor(game.s.towns[name].growth / 2500));
        const step = scale * 0.0065;
        if (step * size < 1.8) continue;
        g.save();
        g.translate(...p);
        g.rotate((coord[0] * 7.3) % 2);
        g.fillStyle = '#fff4d558';
        let seed = Math.round(coord[0] * 754635);
        const rand = () => (seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0) / 4294967296;
        const extent = 3 + size * 2;
        for (let k = -extent; k <= extent; k++)
          for (let j = -extent; j <= extent; j++) {
            if (Math.hypot(k, j) > extent * (0.48 + rand() * 0.55)) continue;
            g.fillRect(k * step, j * step, step * (0.42 + rand() * 0.48), step * 0.76);
          }
        g.restore();
      }
      g.restore();
    }
    g.font = 'italic 600 ' + (w > 660 ? 13 : 10) + 'px system-ui';
    g.textAlign = 'center';
    g.fillStyle = '#c2e6ea85';
    for (const [geoName, coord] of z > 2
      ? [
          ['S U R U G A   B A Y', [138.48, 34.64]],
          ['P A C I F I C    O C E A N', [137.47, 33.95]],
          ['S E A   O F   J A P A N', [135.92, 36.53]],
          ['T O K Y O    B A Y', [139.82, 35.44]],
        ]
      : [
          ['S E A   O F   J A P A N', [134.3, 39.5]],
          ['P A C I F I C    O C E A N', [141.15, 33.15]],
        ]) {
      if (z > 2 && z < 9 && geoName.includes('B A Y')) continue;
      g.fillText(geoName, ...xy(coord));
    }
  }
  function active(r) {
    return (
      r === selection ||
      r === hover ||
      highlight.includes(r.id) ||
      (origin && (r.a === origin || r.b === origin))
    );
  }
  function track(r) {
    const points = r.path.map(xy),
      l = game.byId.get(r.id);
    if (stops && !highlight.includes(r.id)) {
      const offer = stops.offers.some((o) => o.id === r.id);
      if (offer || l) {
        path(points);
        if (offer) {
          lines.push({ r, path: points });
          stroke(night, 9);
          stroke(mint, 5, [8, 5]);
        } else stroke('#d6f3fa59', 3);
      }
      return;
    }
    const connected = game.connected(r),
      emph = active(r);
    const visible =
      emph ||
      l ||
      layer === 'demand' ||
      mode === 'build' ||
      z < 2 ||
      (connected && !drawing && layer === 'lines');
    if (!visible) return;
    lines.push({ r, path: points });
    path(points);
    if (layer === 'load' && l) {
      const data = usage(game, l);
      stroke(night, emph ? 13 : 10);
      stroke(levels[data.level].color, emph ? 9 : 6);
    } else if (layer === 'demand' && !emph) {
      const a = game.demand(r, l?.fare),
        b = game.demand(r, l?.fare, true);
      const level = (a[0] + b[0] + 3 * (a[1] + b[1])) / 2;
      stroke('#142f40a8', 7);
      stroke(level >= 5500 ? '#ff7956' : level >= 2400 ? '#ffcc66' : '#88e2f7', level >= 5500 ? 5 : 3);
    } else if (l || emph) {
      const wide = z > 2 ? 8 : 5;
      stroke('#0b3346', wide + 4);
      stroke(emph ? gold : mint, wide, l ? [] : [9, 6]);
      if (l && z > 2) stroke('#08334560', 2, [2, 5]);
    } else if (connected) {
      stroke('#163544ad', 4.5);
      stroke('#efffffdc', 2.4, [4, 5]);
    } else {
      stroke('#1535445e', 2.5);
      stroke('#f5ffff80', 1.2, [3, 4]);
    }
  }
  function stationStyle(name) {
    if (stops)
      return {
        owned: false,
        star: false,
        active: stops.names.includes(name),
        future: stops.offers.some((o) => o.to === name),
      };
    const owned = game.hubs.has(name),
      star = destinations.includes(name),
      active =
        name === origin ||
        highlight.some((id) => [routes[id].a, routes[id].b].includes(name)) ||
        (selection && (name === selection.a || name === selection.b));
    const future =
      mode === 'build' && !owned && routes.some((r) => (r.a === name || r.b === name) && game.connected(r));
    return { owned, star, active, future };
  }
  function spot(name) {
    const p = xy(cities[name]),
      { owned, star, active, future } = stationStyle(name);
    if (p[0] < -15 || p[0] > w + 15 || p[1] < -15 || p[1] > h + 15) return;
    if (stops && !active && !future) return;
    spots.push({ name, p });
    if (stops) {
      const ink = future ? mint : gold;
      circle(p, 20, ink + '42');
      circle(p, 13, ink, night, 2.5);
      g.textAlign = 'center';
      g.fillStyle = night;
      g.font = '800 ' + (future ? 20 : 14) + 'px system-ui';
      g.fillText(future ? '+' : String(stops.names.indexOf(name) + 1), p[0], p[1] + (future ? 7 : 5));
      return;
    }
    if (active || owned || star || future) {
      const color = active ? gold : owned ? mint : star ? gold : '#ffffff',
        size = z > 2 ? 9 : 6;
      if (owned || active) circle(p, size + 9, color + '40');
      circle(p, size, color, night, 2.5);
      if ((star && !game.linked.has(name)) || future) {
        g.fillStyle = night;
        g.textAlign = 'center';
        g.font = 'bold ' + (size + 5) + 'px system-ui';
        g.fillText(star && !owned ? '★' : '+', p[0], p[1] + size * 0.57);
      } else circle(p, size * 0.4, night);
    } else circle(p, z > 2 ? 4.8 : 3.4, '#f6fff8', night, 1.7);
  }
  function label(name) {
    const { owned, star, active, future } = stationStyle(name);
    if (stops && !active && !future) return;
    const [x, y] = xy(cities[name]);
    if (x < 0 || x > w || y < 0 || y > h) return;
    const featured = active || star || owned || (stops && future);
    if (!featured && !future && z < 1.8 && !priority.includes(name)) return;
    const big = featured && (stops || z >= 2.2) && h > 182;
    const size = (big ? 16 : featured ? 14 : z > 2 ? 13 : 12) - (w < 530 ? 1 : 0);
    g.font = (featured ? '750 ' : '650 ') + size + 'px system-ui';
    const industrial = big && game.s.works?.[name] && !stops;
    const width = g.measureText(name).width + (big ? 24 : 6) + (industrial ? 21 : 0),
      height = big ? 32 : size + 6;
    const side = x > w * 0.68 ? -1 : 1;
    const gap = height / 2 + (stops ? 20 : big ? 16 : 7);
    const offsets = big
      ? [
          [0, -1],
          [0, 1],
          [side, 0],
          [-side, 0],
          [side, -1],
          [-side, -1],
          [side, 1],
          [-side, 1],
        ]
      : [
          [side, 0],
          [-side, 0],
          [0, 1],
          [0, -1],
          [side, 1],
          [-side, 1],
          [side, -1],
          [-side, -1],
        ];
    for (const [u, v] of offsets) {
      const a = x + u * (width / 2 + (big ? 13 : 8)),
        b = y + v * gap;
      if (a - width / 2 < 4 || a + width / 2 > w - 4 || b < height / 2 + 3 || b > h - height / 2 - 3)
        continue;
      if (
        [...masked, ...labels].some(
          (l) =>
            Math.abs(a - l.a) < (l.width + width) / 2 + 3 && Math.abs(b - l.b) < (l.height + height) / 2 + 2,
        )
      )
        continue;
      if (
        spots.some(
          (s) =>
            s.name !== name && Math.abs(a - s.p[0]) < width / 2 + 7 && Math.abs(b - s.p[1]) < height / 2 + 6,
        ) &&
        !featured
      )
        continue;
      labels.push({ a, b, width, height, name });
      const ink = active || star ? gold : owned || stops ? mint : '#fff';
      g.textAlign = 'center';
      if (big) {
        g.beginPath();
        g.roundRect(a - width / 2, b - height / 2, width, height, 10);
        g.fillStyle = night;
        g.fill();
        stroke(ink, 1.6);
      } else {
        g.lineWidth = 4;
        g.strokeStyle = '#092638e6';
        g.strokeText(name, a, b + size * 0.34);
      }
      g.fillStyle = ink;
      if (industrial) {
        g.save();
        g.translate(a - width / 2 + 10, b - 8);
        g.fillStyle = '#ffc35b';
        g.fill(
          new Path2D('M0 15V6L5 3V7L10 4V7L12 5V1H15V15ZM3 10V12H5V10ZM7 10V12H9V10ZM11 10V12H13V10Z'),
          'evenodd',
        );
        g.restore();
      }
      g.fillText(name, a + (industrial ? 10 : 0), b + size * 0.34);
      return;
    }
  }
  function redraw() {
    dirty = false;
    g.setTransform(dpr, 0, 0, dpr, 0, 0);
    g.lineCap = g.lineJoin = 'round';
    terrain();
    lines = [];
    labels = [];
    spots = [];
    const bounds = canvas.getBoundingClientRect();
    masked = [...canvas.parentNode.querySelectorAll('[data-mask]')]
      .filter((el) => el.offsetWidth)
      .map((el) => {
        const b = el.getBoundingClientRect();
        return {
          a: b.left + b.width / 2 - bounds.left,
          b: b.top + b.height / 2 - bounds.top,
          width: b.width,
          height: b.height,
        };
      });
    const weight = (r) =>
      r === selection ? 6 : active(r) ? 5 : game.byId.has(r.id) ? 3 : game.connected(r) ? 2 : 1;
    [...routes].sort((a, b) => weight(a) - weight(b)).forEach(track);
    if (drawing) {
      path(drawing.path.map(xy));
      stroke(night, 9);
      stroke(gold, 5, [8, 4]);
      for (const p of drawing.points) circle(xy(p), 6, gold, night, 2);
    }
    const all = Object.keys(cities);
    all.forEach(spot);
    const keyNames = [
      ...(stops?.offers.map((o) => o.to) ?? []),
      origin,
      selection?.a,
      selection?.b,
      ...highlight.flatMap((id) => [routes[id].a, routes[id].b]),
      ...game.hubs.keys(),
    ];
    const adjacent = origin
      ? routes.filter((r) => r.a === origin || r.b === origin).map((r) => (r.a === origin ? r.b : r.a))
      : [];
    for (const name of new Set([...keyNames, ...adjacent, ...priority, ...all]))
      if (cities[name]) label(name);
    miniMap();
  }

  function vehicle(l, train, slot, ratio, selected) {
    const points = lines.find((v) => v.r.id === train.edge)?.path;
    if (!points) return;
    const p = along(points, train.reverse ? 1 - ratio : ratio);
    if (p[0] < -40 || p[0] > w + 40 || p[1] < -40 || p[1] > h + 40) return;
    const model = game.models[train.model];
    const numbered = l.fleet.length > 1;
    const big =
      mode === 'map' &&
      layer === 'lines' &&
      (!numbered || selected || (w > 680 && h > 420 && l.fleet.length < 4)) &&
      (!numbered || h > 165) &&
      (game.count <= 3 || l.id === selection?.id || z > 12) &&
      !drawing;
    const color = train.restricted
      ? '#ff9874'
      : train.waiting
        ? gold
        : model.freight
          ? '#ffc35b'
          : selected && numbered
            ? mint
            : '#f6fffa';
    const r = big ? 16 : 6;
    let loc = p;
    if (big) {
      const step = slot % 2 ? -1 : 1;
      const offsets = [
        [0, 39],
        [28, 33],
        [-28, 33],
        [0, -39],
        [29, -34],
        [-29, -34],
        [44, 0],
        [-44, 0],
        [0, 57],
        [0, -57],
      ];
      const candidates = offsets.map(([dx, dy]) => [p[0] + dx, p[1] + step * dy]);
      function score([x, y]) {
        const covers = ({ a, b, width, height }) =>
          Math.abs(x - a) < width / 2 + 18 && Math.abs(y - b) < height / 2 + 18;
        return (
          (x < 20 || x > w - 20 || y < 20 || y > h - 20 ? 25 : 0) +
          (masked.some(covers) ? 14 : 0) +
          (trains.some((t) => distance(t.p, [x, y]) < 39) ? 9 : 0) +
          (labels.some((l) => covers(l) && game.hubs.has(l.name)) ? 6 : 0) +
          (spots.some((s) => distance(s.p, [x, y]) < 23) ? 2 : 0) +
          (labels.some(covers) ? 1 : 0)
        );
      }
      // A marker should follow its train. Moving past a label used to
      // teleport the tap target to the other side of the track.
      const now = performance.now(),
        previous = callouts.get(train);
      let best = Infinity;
      for (const v of candidates) {
        const rank =
          score(v) + (previous ? distance([v[0] - p[0], v[1] - p[1]], previous.offset) * 0.023 : 0);
        if (rank < best) {
          best = rank;
          loc = v;
        }
        if (!rank) break;
      }
      let offset = [loc[0] - p[0], loc[1] - p[1]];
      if (previous) {
        const length = distance(offset, previous.offset);
        const amount = length > 0 ? Math.min(1, (0.16 * (now - previous.time)) / length) : 1;
        offset = between(previous.offset, offset, amount);
        loc = [p[0] + offset[0], p[1] + offset[1]];
      }
      callouts.set(train, { time: now, offset });
      path([p, loc], c);
      c.lineWidth = 2.8;
      c.strokeStyle = night;
      c.stroke();
      circle(p, 4, color, night, 2, c);
      c.save();
      c.translate(...loc);
      c.shadowColor = '#031b2d55';
      c.shadowBlur = 9;
      c.shadowOffsetY = 3;
      c.beginPath();
      c.roundRect(-r, -r, r * 2, r * 2, 10);
      c.fillStyle = color;
      c.fill();
      c.shadowColor = 'transparent';
      c.lineWidth = 2;
      c.strokeStyle = night;
      c.stroke();
      c.fillStyle = night;
      c.beginPath();
      if (numbered) {
        c.font = '800 18px system-ui';
        c.textAlign = 'center';
        c.fillText(slot + 1, 0, 6);
      } else if (model.freight) {
        c.roundRect(-10, -8, 20, 16, 2);
        c.fill();
        c.fillStyle = color;
        for (let i = -6; i <= 6; i += 4) c.fillRect(i - 1, -5, 2, 10);
      } else {
        c.roundRect(-8, -10, 16, 17, 4);
        c.fill();
        c.fillStyle = color;
        c.beginPath();
        c.roundRect(-5.5, -6.7, 11, 6.2, 1.4);
        c.fill();
        for (const i of [-4, 4]) circle([i, 3.5], 1.45, color, null, 1, c);
        c.fillStyle = night;
        for (const i of [-4, 4]) c.fillRect(i - 1.45, 6, 2.9, 4);
      }
      c.restore();
    } else {
      const q = along(points, train.reverse ? 1 - ratio - 0.006 : ratio + 0.006);
      c.save();
      c.translate(...p);
      c.rotate(Math.atan2(q[1] - p[1], q[0] - p[0]));
      if (numbered) c.translate(0, -4);
      c.beginPath();
      c.roundRect(-7, -4, 14, 8, [1, 4, 4, 1]);
      c.fillStyle = color;
      c.fill();
      c.lineWidth = 2;
      c.strokeStyle = night;
      c.stroke();
      c.fillStyle = night;
      c.fillRect(1, -2, 3, 4);
      c.restore();
    }
    if (!drawing && mode === 'map') trains.push({ p: loc, r: big ? 23 : 10, home: l.id, slot });
  }
  function draw(r, fraction, city, highlighted, view = 'map', selectedSlot = -1, edit = null) {
    if (
      stops !== edit ||
      highlight.join() !== highlighted.join() ||
      mode !== view ||
      origin !== city ||
      selection !== r
    ) {
      stops = edit;
      highlight = highlighted;
      mode = view;
      origin = city;
      selection = r;
      dirty = true;
    }
    const bin = Math.floor(game.s.clock / (layer === 'load' ? 4 : 120));
    if (lastBin !== bin) {
      lastBin = bin;
      dirty = true;
    }
    const ratio = Math.min(
      2,
      devicePixelRatio,
      Math.sqrt(3200000 / Math.max(1, canvas.clientWidth * canvas.clientHeight)),
    );
    if (w !== canvas.clientWidth || h !== canvas.clientHeight || dpr !== ratio) {
      w = canvas.clientWidth;
      h = canvas.clientHeight;
      dpr = ratio;
      if (!w || !h) return;
      canvas.width = back.width = Math.round(w * dpr);
      canvas.height = back.height = Math.round(h * dpr);
      mid = h / 2 - 5;
      constrain();
      if (pending) {
        const f = pending;
        pending = null;
        f();
      } else if (stops)
        focus({ path: [...stops.q.ids, ...stops.offers.map((o) => o.id)].flatMap((id) => routes[id].path) });
      else if (selection) focus(selection);
    }
    if (!w || !h) return;
    if (dirty) redraw();
    c.setTransform(1, 0, 0, 1, 0, 0);
    c.drawImage(back, 0, 0);
    c.scale(dpr, dpr);
    if (animation) {
      const pct = Math.min(1, (performance.now() - animation.start) / 1300);
      const points = animation.r.path.map(xy);
      const trace = Array.from({ length: Math.ceil(pct * 75) + 1 }, (_, i) =>
        along(points, Math.min(pct, i / 75)),
      );
      path(trace, c);
      c.lineCap = c.lineJoin = 'round';
      c.lineWidth = 7;
      c.strokeStyle = gold;
      c.stroke();
      circle(trace.at(-1), 9, gold, night, 2, c);
      if (pct === 1) animation = null;
    }
    if (link?.p) {
      const a = xy(cities[link.name]);
      path([a, link.p], c);
      c.setLineDash([8, 4]);
      c.strokeStyle = gold;
      c.lineWidth = 5;
      c.stroke();
      c.setLineDash([]);
      circle(link.p, 12, gold, night, 2, c);
    }
    trains = [];
    if (stops) return;
    const sample = positions(game, fraction);
    const active = r && game.byId.get(r.id)?.fleet[selectedSlot];
    for (const l of game.lines)
      l.fleet.forEach((t, i) => {
        if (t !== active) vehicle(l, t, i, sample.get(t), false);
      });
    if (active) vehicle(game.byId.get(r.id), active, selectedSlot, sample.get(active), true);
    return sample;
  }
  function hit(p, touch = false, onlyCity = false) {
    if (!onlyCity) {
      let nearest = null,
        d = Infinity;
      for (const train of trains) {
        const delta = distance(p, train.p);
        if (delta <= d && delta < train.r) {
          nearest = train;
          d = delta;
        }
      }
      if (nearest) return nearest;
    }
    const city = labels.find(
      (l) =>
        Math.abs(p[0] - l.a) < l.width / 2 + (touch ? 4 : 0) &&
        Math.abs(p[1] - l.b) < l.height / 2 + (touch ? 5 : 0),
    );
    if (city) return city.name;
    let best = touch ? 21 : 11,
      match;
    for (const spot of spots) {
      const d = distance(p, spot.p);
      if (d < best) {
        best = d;
        match = spot.name;
      }
    }
    if (match || onlyCity) return match;
    best = touch ? 17 : 10;
    for (const { path, r } of lines) {
      for (let i = 1; i < path.length; i++) {
        const d = nearest(p, path[i - 1], path[i]);
        if (d <= best) {
          match = r;
          best = d;
        }
      }
    }
    return match;
  }
  function point(e) {
    const b = canvas.getBoundingClientRect();
    return [e.clientX - b.left, e.clientY - b.top];
  }
  function tooltip(target, p) {
    tip.hidden = true;
    if (!target || w < 540 || drawing) return;
    if (typeof target === 'string') {
      const links = game.hubs.get(target) || 0;
      tip.textContent = target + ' · ' + (links ? links + ' lines' : 'New stop');
    } else if (target.home !== undefined) {
      const t = game.byId.get(target.home).fleet[target.slot];
      tip.textContent = game.models[t.model].title + ' · ' + (t.waiting ? 'Waiting' : 'Board');
    } else {
      const l = game.byId.get(target.id);
      const a = game.demand(target, l?.fare),
        b = game.demand(target, l?.fare, true);
      tip.textContent =
        target.a +
        ' – ' +
        target.b +
        '\n' +
        (l ? usage(game, l).label + ' · ' : '') +
        (a[0] + b[0]).toLocaleString('en-US') +
        ' riders' +
        (a[1] + b[1] ? ' · ' + (a[1] + b[1]).toLocaleString('en-US') + ' t' : '') +
        ' / day';
    }
    tip.hidden = false;
    tip.style.left = Math.max(6, Math.min(w - tip.offsetWidth - 6, p[0] + 16)) + 'px';
    tip.style.top = (p[1] + tip.offsetHeight + 18 > h ? p[1] - tip.offsetHeight - 12 : p[1] + 16) + 'px';
  }
  function pinch() {
    const [a, b] = fingers.values();
    return { center: between(a, b, 0.5), span: distance(a, b) };
  }
  canvas.onpointerdown = (e) => {
    if (e.button > 0) return;
    tip.hidden = true;
    canvas.setPointerCapture(e.pointerId);
    const p = point(e);
    fingers.set(e.pointerId, p);
    link = null;
    drag = null;
    if (fingers.size === 1) {
      const name = hit(p, e.pointerType === 'touch');
      if (!stops && !drawing && mode !== 'journey' && game.hubs.has(name)) link = { name };
      drag = { start: p, moved: false, train: name?.home != null ? name : null };
    }
  };
  canvas.onpointermove = (e) => {
    const p = point(e);
    if (!fingers.has(e.pointerId)) {
      if (e.pointerType !== 'mouse') return;
      const target = hit(p);
      tooltip(target, p);
      canvas.style.cursor = drawing ? 'crosshair' : target ? 'pointer' : 'grab';
      if (target !== hover) {
        hover = target;
        dirty = true;
      }
      return;
    }
    const prev = fingers.get(e.pointerId);
    const old = fingers.size === 2 ? pinch() : null;
    fingers.set(e.pointerId, p);
    if (old) {
      const next = pinch();
      if (old.span > 2)
        change(
          (z * next.span) / old.span,
          ...next.center,
          next.center.map((v, i) => v - old.center[i]),
        );
      return;
    }
    if (!drag) return;
    if (!drag.moved && distance(drag.start, p) < 7) return;
    const last = drag.moved ? prev : drag.start;
    drag.moved = true;
    if (link) {
      const name = hit(p, true, true);
      link.p = name ? xy(cities[name]) : p;
    } else {
      center[0] -= (p[0] - last[0]) / (0.91 * scale);
      center[1] += (p[1] - last[1]) / scale;
      constrain();
    }
  };
  function cancel(e) {
    fingers.delete(e.pointerId);
    link = null;
    drag = null;
    hover = null;
    // A remaining finger after a pinch may pan, but cannot place a station.
    if (fingers.size === 1) drag = { start: [...fingers.values()][0], moved: true };
    dirty = true;
  }
  canvas.onpointerup = (e) => {
    if (!fingers.has(e.pointerId)) return;
    const p = point(e),
      touch = e.pointerType !== 'mouse';
    if (link?.p) {
      const end = hit(p, true, true);
      if (end && end !== link.name) pick({ start: link.name, end });
    } else if (drag && !drag.moved && distance(p, drag.start) < 9) {
      const target = drag.train ?? hit(p, touch);
      if (drawing && typeof target !== 'string') {
        const coord = geo(p);
        g.save();
        g.resetTransform();
        const ok = g.isPointInPath(land, coord[0], -coord[1], 'evenodd');
        g.restore();
        pick(
          coord.map((v) => Math.round(v * 10000) / 10000),
          ok,
        );
      } else if (target) pick(target);
    }
    cancel(e);
  };
  canvas.onpointercancel = cancel;
  canvas.onlostpointercapture = (e) => {
    if (fingers.has(e.pointerId)) cancel(e);
  };
  canvas.onpointerleave = () => {
    tip.hidden = true;
    hover = null;
    dirty = true;
  };
  canvas.onwheel = (e) => {
    e.preventDefault();
    change(z * Math.exp(-e.deltaY * 0.002), ...point(e));
  };
  pending = home;
  return {
    draw,
    focus,
    home,
    station,
    sketch(points, path = points) {
      drawing = points ? { points, path } : null;
      dirty = true;
    },
    setLayer(value) {
      layer = value;
      dirty = true;
    },
    zoom: (factor) => change(z * factor),
    built(r) {
      animation = { r, start: performance.now() };
      dirty = true;
    },
    invalidate() {
      dirty = true;
    },
    get national() {
      return z <= 1.01;
    },
  };
}
