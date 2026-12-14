import { coast } from './coast.js';
import { routes } from './routes.js';
import { hubs as cities, alignments } from './alignments.js';
import { stationNames } from './wayfinding.js';
import { file } from './files.js';
import { distanceOf } from './rides.js';

// Station targets and traced alignments belong to the map. The simulation
// keeps its own distance and profile for both ride lengths.
const land = new Path2D();
for (const ring of coast) {
  ring.forEach(([x, y], i) => (i ? land.lineTo(x, -y) : land.moveTo(x, -y)));
  land.closePath();
}
const dist = ([x, y], [a, b]) => Math.hypot(a - x, b - y);
const clamp = (v, a, b) => Math.min(b, Math.max(a, v));
const at = ([x, y], [u, v], t) => [x + (u - x) * t, y + (v - y) * t];
function nearest(p, a, b) {
  const t = ((p[0] - a[0]) * (b[0] - a[0]) + (p[1] - a[1]) * (b[1] - a[1])) / (dist(a, b) ** 2 || 1);
  return dist(p, at(a, b, clamp(t, 0, 1)));
}
function along(points, k) {
  const spans = points.slice(1).map((v, i) => dist(v, points[i]));
  let d = k * spans.reduce((n, v) => n + v, 0);
  for (let i = 0; i < spans.length; i++) {
    if (d <= spans[i]) return at(points[i], points[i + 1], d / (spans[i] || 1));
    d -= spans[i];
  }
  return points.at(-1);
}

export function rideMap(canvas, book, select) {
  const g = canvas.getContext('2d', { alpha: false }),
    parent = canvas.parentElement,
    relief = new Image(),
    kanto = new Image();
  let w = 0,
    h = 0,
    scale = 1,
    center = [139.7, 35.57],
    focus = null,
    overview = false,
    chooser = null;
  let stops = [],
    paths = [],
    hitBoxes = [],
    controls = null,
    sheetEdge = 0,
    opening = null,
    drag = null,
    ready = false;
  const pins = new Map(),
    pointer = (e) => {
      const a = canvas.getBoundingClientRect();
      return [e.clientX - a.left, e.clientY - a.top];
    };
  const xy = ([x, y]) => [w * 0.5 + (x - center[0]) * scale * 0.82, h * 0.5 + (center[1] - y) * scale];
  const geo = ([x, y]) => [center[0] + (x - w * 0.5) / (scale * 0.82), center[1] - (y - h * 0.5) / scale];
  function fit() {
    if (!focus) return;
    const points = chooser?.origin
      ? book.departures(chooser.origin).flatMap((l) => alignments[l.id])
      : overview
        ? book.s.lines.flatMap((l) => alignments[l.id])
        : alignments[focus.id];
    const xs = points.map((p) => p[0]),
      ys = points.map((p) => p[1]);
    const a = [Math.min(...xs), Math.min(...ys)],
      b = [Math.max(...xs), Math.max(...ys)];
    center = at(a, b, 0.5);
    const reserve = controls && controls.bottom - controls.y > sheetEdge * 0.45 ? w - controls.x : 0;
    const width = w - reserve;
    scale = Math.min(
      (width - Math.min(width * 0.46, 242)) / (0.82 * (b[0] - a[0]) + 0.024),
      (sheetEdge - Math.min(sheetEdge * 0.5, 195)) / (b[1] - a[1] + 0.03),
    );
    center[0] += reserve / (2 * scale * 0.82);
    center[1] -= (h - sheetEdge) / (2 * scale);
  }
  function line(p, color, width, dots = []) {
    g.beginPath();
    p.forEach(([x, y], i) => (i ? g.lineTo(x, y) : g.moveTo(x, y)));
    g.lineCap = g.lineJoin = 'round';
    g.setLineDash(dots);
    g.lineWidth = width;
    g.strokeStyle = color;
    g.stroke();
    g.setLineDash([]);
  }
  function circle(p, r, color) {
    g.beginPath();
    g.arc(...p, r, 0, 2 * Math.PI);
    g.fillStyle = color;
    g.fill();
  }
  function streets() {
    if (scale < 105) return;
    for (const [name, pos] of Object.entries(cities)) {
      const [x, y] = xy(pos);
      const hub = ['Tokyo', 'Yokohama', 'Osaka', 'Chiba', 'Nagoya', 'Omiya'].includes(name);
      const r = scale * (hub ? 0.25 : 0.081);
      if (x < -r || y < -r || x > w + r || y > h + r) continue;
      const shade = g.createRadialGradient(x, y, 0, x, y, r);
      shade.addColorStop(0, '#f5eac1c4');
      shade.addColorStop(0.64, '#dae3c795');
      shade.addColorStop(1, '#f2eed900');
      g.fillStyle = shade;
      g.fillRect(x - r, y - r, 2 * r, 2 * r);
      if (scale < 208) continue;
      g.save();
      g.translate(x, y);
      g.rotate(-0.2 + (name.charCodeAt(1) % 7) * 0.094);
      if (r > 40) {
        g.beginPath();
        g.arc(0, 0, r * 0.85, 0, Math.PI * 2);
        g.clip();
        for (let d = -r; d <= r; d += scale * 0.0064) {
          const i = Math.round(d / (scale * 0.0064));
          line(
            [
              [-r, d],
              [r, d],
            ],
            i % 6 ? '#fff7d832' : '#fffdeb70',
            i % 6 ? 0.8 : 1.9,
          );
          line(
            [
              [d, -r],
              [d, r],
            ],
            i % 5 ? '#fff7d838' : '#fffdeb72',
            i % 5 ? 0.8 : 1.9,
          );
        }
      }
      g.restore();
      if (scale < 338) continue;
      for (const k of [0, 1, 2, 3, 4, 5]) {
        const angle = k * 1.047 + pos[1];
        const u = Math.cos(angle) * r,
          v = Math.sin(angle) * r;
        const pts = [
          [x, y],
          [x + u * 0.2 + v * 0.07, y + v * 0.2 - u * 0.07],
          [x + u * 0.6, y + v * 0.6],
          [x + u, y + v],
        ];
        line(pts, '#76918540', 4);
        line(pts, '#faf4d5ad', 2.5);
      }
    }
  }
  function geography() {
    const blue = g.createLinearGradient(0, h, w, 0);
    blue.addColorStop(0, '#104462');
    blue.addColorStop(1, '#3094a6');
    g.fillStyle = blue;
    g.fillRect(0, 0, w, h);
    const step =
      scale * (scale > 540 ? 0.05 : scale > 200 ? 0.125 : scale > 75 ? 0.25 : scale > 35 ? 0.5 : 2);
    const origin = xy([139, 36]);
    for (let i = origin[0] % (step * 0.82); i < w; i += step * 0.82)
      line(
        [
          [i, 0],
          [i, h],
        ],
        '#ecfafe12',
        1,
      );
    for (let j = origin[1] % step; j < h; j += step)
      line(
        [
          [0, j],
          [w, j],
        ],
        '#ecfafe12',
        1,
      );
    g.save();
    g.translate(...xy([0, 0]));
    g.scale(0.82 * scale, scale);
    for (const [width, fill] of [
      [36, '#52c7cc25'],
      [20, '#62dadd32'],
      [9, '#9eefe77a'],
      [3, '#f4fbe4'],
    ]) {
      g.lineWidth = width / scale;
      g.strokeStyle = fill;
      g.stroke(land);
    }
    g.fillStyle = '#9abc96';
    g.fill(land, 'evenodd');
    g.clip(land, 'evenodd');
    if (relief.naturalWidth) {
      g.globalCompositeOperation = 'multiply';
      g.drawImage(relief, 128, -46, 20, 16);
      g.globalCompositeOperation = 'source-over';
    }
    g.scale(1 / (0.82 * scale), 1 / scale);
    const [x, y] = xy([0, 0]);
    g.translate(-x, -y);
    streets();
    g.restore();
    if (kanto.naturalWidth && scale > 160) {
      const [u, v] = xy([139, 36.1]);
      const width = 1.5 * scale * 0.82,
        height = 0.9 * scale;
      if (u < w && v < h && u + width > 0 && v + height > 0) {
        g.save();
        g.globalAlpha = clamp((scale - 160) / 215, 0, 1);
        g.imageSmoothingEnabled = true;
        g.imageSmoothingQuality = 'high';
        g.drawImage(kanto, u, v, width, height);
        g.restore();
      }
    }
    g.fillStyle = '#e2f8ff9c';
    g.textAlign = 'center';
    g.font = 'italic 650 11px system-ui';
    for (const [text, x, y, minimum] of [
      ['T O K Y O   B A Y', 139.85, 35.47, 520],
      ['S E A   O F   J A P A N', 135.8, 37.8, 0],
      ['P A C I F I C   O C E A N', 140, 33.45, 0],
    ]) {
      const [a, b] = xy([x, y]);
      if (scale > minimum && a > 68 && a < w - 68 && b > 40 && b < h - 38) g.fillText(text, a, b);
    }
  }
  function label(name, p, kind, id) {
    const [x, y] = p;
    if (x < -12 || y < -12 || x > w + 12 || y > sheetEdge + 12) return;
    const active = !!kind,
      dim = !active;
    if (
      dim &&
      stops.some(
        (s) =>
          dist(s.p, p) < 21 ||
          (s.rect &&
            p[0] >= s.rect.x - 9 &&
            p[0] <= s.rect.x + s.rect.w + 9 &&
            p[1] >= s.rect.y - 9 &&
            p[1] <= s.rect.y + s.rect.h + 9),
      )
    )
      return;
    const large = active && sheetEdge > 320 && w > 350;
    const size = large ? 19 : active ? 15 : 12;
    g.font = '740 ' + size + 'px system-ui';
    const width = g.measureText(name).width + (active ? 28 : 16),
      height = large ? 61 : active ? 34 : 24;
    const gap = active ? 24 : 12;
    const attempts = [
      [x, y - height / 2 - gap],
      [x, y + height / 2 + gap],
      [x + width / 2 + gap, y],
      [x - width / 2 - gap, y],
    ];
    for (const side of [-1, 1])
      for (const end of [-1, 1]) {
        attempts.push([x + side * (width / 2 - 12), y + end * (height / 2 + gap)]);
        attempts.push([x + side * (width / 2 + gap), y + end * (height / 2 + gap / 2)]);
      }
    if (y >= h * 0.5) attempts.unshift(attempts.splice(1, 1)[0]);
    let rect,
      best = Infinity;
    for (const [a, b] of attempts) {
      const left = clamp(a - width / 2, 6, w - width - 6),
        top = clamp(b - height / 2, 5, sheetEdge - height - 5);
      if (
        top < 5 ||
        top + height > sheetEdge - 5 ||
        (controls &&
          left + width > controls.x - 5 &&
          top + height > controls.y - 5 &&
          top < controls.bottom + 5) ||
        stops.some(
          (s) =>
            s.rect &&
            s.rect.x < left + width + 5 &&
            s.rect.x + s.rect.w > left - 5 &&
            s.rect.y < top + height + 5 &&
            s.rect.y + s.rect.h > top - 5,
        )
      )
        continue;
      const covers = ([u, v], margin) =>
        u > left - margin && u < left + width + margin && v > top - margin && v < top + height + margin;
      if (hitBoxes.some((p) => covers(p, 16))) continue;
      // The closest free side often faces straight back along the track.
      // Prefer the opposite side so even short phone routes remain legible.
      let score = 0;
      for (const point of paths[0].p) if (covers(point, 6)) score++;
      if (score >= best || (dim && score > 0)) continue;
      rect = { x: left, y: top, w: width, h: height };
      best = score;
      if (!score) break;
    }
    if (rect) {
      const { x: left, y: top, w: width, h: height } = rect;
      const bg = kind === 1 ? '#0a3546' : kind === 2 ? '#ffdd79' : '#154259e6';
      g.save();
      g.shadowColor = '#102b3240';
      g.shadowBlur = 8;
      g.shadowOffsetY = 3;
      g.fillStyle = bg;
      g.beginPath();
      g.roundRect(left, top, width, height, active ? 13 : 7);
      g.fill();
      g.restore();
      g.fillStyle = kind === 2 ? '#2a311e' : '#ffffff';
      g.textBaseline = 'middle';
      g.textAlign = 'center';
      g.fillText(name, left + width / 2, top + height / 2 - (large ? 9 : 0));
      if (large) {
        g.font = '600 13px system-ui';
        g.fillStyle = kind === 2 ? '#714211' : '#92e5ce';
        g.fillText(stationNames[name], left + width / 2, top + height / 2 + 13);
      }
    }
    circle(p, active ? 12 : 7, '#0a3546');
    circle(p, active ? 9 : 5, kind === 2 ? '#ffce53' : '#ffffff');
    if (!dim) circle(p, 4, kind === 2 ? '#9e5e15' : '#01866f');
    stops.push({ p, name, id, rect });
  }
  function paint() {
    if (!ready || !w || !h || !focus) return;
    geography();
    const first = book.s.lines.find((l) => l.id === focus.id);
    const build = !first,
      reverse = first?.reverse ?? (!book.stations.has(focus.a) && book.stations.has(focus.b));
    paths = [];
    stops = [];
    if (chooser) {
      const from = chooser.origin;
      const options = from ? book.departures(from) : book.s.lines;
      const names = new Set();
      for (const { id } of options) {
        const p = alignments[id].map(xy);
        paths.push({ p, id });
        const { a, b } = routes[id];
        names.add(a);
        names.add(b);
        line(p, '#08314055', 14);
        line(p, '#073746', 10);
        line(p, '#43f2bf', 6);
      }
      hitBoxes = [...names].map((name) => xy(cities[name]));
      if (from) label(from, xy(cities[from]), 1, null);
      for (const name of names) if (name !== from) label(name, xy(cities[name]), 2, null);
      return;
    }
    const ordered = new Map();
    for (const l of book.s.lines) {
      const r = routes[l.id];
      if (r === focus) continue;
      const p = alignments[r.id].map(xy);
      line(p, '#073752a6', 7);
      line(p, '#fff', 4);
      paths.push({ p, id: l.id });
      for (const name of [r.a, r.b])
        if (!ordered.has(name) || [focus.a, focus.b].includes(name === r.a ? r.b : r.a))
          ordered.set(name, l.id);
    }
    const path = alignments[focus.id].map(xy);
    if (reverse) path.reverse();
    const start = reverse ? focus.b : focus.a,
      end = reverse ? focus.a : focus.b;
    line(path, '#0831404a', 17);
    line(path, '#073746', 12);
    line(path, build ? '#ffc657' : '#43f2bf', 8, build ? [9, 10] : []);
    if (!build) line(path, '#047b726e', 4, [1, 11]);
    paths.unshift({ p: path, id: focus.id });
    const progress = first?.trip
      ? Math.min(0.82, Math.max(0.18, first.trip.position / (1000 * distanceOf(focus.id, first.trip.full))))
      : 0.48;
    const mid = along(path, progress),
      front = along(path, progress + 0.015);
    hitBoxes = [path[0], path.at(-1)];
    if (dist(path[0], path.at(-1)) > 78) {
      hitBoxes.push(mid);
      circle(mid, 16, '#073746');
      g.save();
      g.translate(...mid);
      g.rotate(Math.atan2(front[1] - mid[1], front[0] - mid[0]));
      line(
        [
          [-3, -6],
          [4, 0],
          [-3, 6],
        ],
        '#fff',
        3.3,
      );
      g.restore();
    }
    label(start, path[0], 1, focus.id);
    label(end, path.at(-1), 2, focus.id);
    for (const [name, id] of ordered) if (![start, end].includes(name)) label(name, xy(cities[name]), 0, id);
  }
  function measure() {
    const box = parent.getBoundingClientRect(),
      panel = document.getElementById('rr-panel').getBoundingClientRect(),
      tools = document.getElementById('rr-zoom').getBoundingClientRect();
    sheetEdge = panel.top > box.top && panel.left < box.right ? Math.min(h, panel.top - box.top) : h;
    controls = tools.width
      ? { x: tools.left - box.left, y: tools.top - box.top, bottom: tools.bottom - box.top }
      : null;
  }
  function resize(keep = false) {
    const width = canvas.clientWidth,
      height = canvas.clientHeight;
    if (!width || !height) return;
    if (ready && width === w && height === h) return;
    // Changing the ticket can resize the canvas on phones. Keep the
    // geography under the finger anchored to the top left in CSS pixels.
    if (ready && keep) {
      center[0] += (width - w) / (2 * scale * 0.82);
      center[1] -= (height - h) / (2 * scale);
    } else keep = false;
    const dpr = Math.min(2, devicePixelRatio, Math.sqrt(4e6 / (width * height)));
    w = width;
    h = height;
    measure();
    canvas.width = Math.floor(w * dpr);
    canvas.height = Math.floor(h * dpr);
    g.setTransform(dpr, 0, 0, dpr, 0, 0);
    ready = true;
    if (!keep) fit();
    paint();
  }
  function show(id, all = false, keep = false, pick = null) {
    opening?.remove();
    focus = routes[id];
    overview = all;
    chooser = pick;
    if (canvas.clientWidth !== w || canvas.clientHeight !== h) return resize(keep);
    measure();
    if (!keep) fit();
    paint();
  }
  function openTrack() {
    if (!paths.length) return;
    const points = paths[0].p,
      [x, y] = points.at(-1);
    const mark = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
    mark.setAttribute('width', w);
    mark.setAttribute('height', h);
    mark.classList.add('rr-opening');
    mark.setAttribute('aria-hidden', 'true');
    mark.innerHTML = `<defs><mask id="rr-cutout" maskUnits="userSpaceOnUse" x="0" y="0" width="${w}" height="${h}">
       <rect fill="white" width="100%" height="100%"/>
       ${hitBoxes.map(([a, b], i) => `<circle cx="${a}" cy="${b}" r="${i === 2 ? 16 : 12}" fill="black"/>`).join('')}
     </mask></defs>
     <polyline points="${points.join(' ')}" mask="url(#rr-cutout)" fill="none" stroke="#ffc24f" stroke-width="8" stroke-linecap="round" stroke-linejoin="round" pathLength="100" stroke-dasharray="100 100"/>
     <circle cx="${x}" cy="${y}" r="13" stroke="#ffb727" fill="none" stroke-width="4" opacity="0"/>`;
    parent.append(mark);
    opening = mark;
    const sweep = mark
      .querySelector('polyline')
      .animate(
        { strokeDashoffset: ['0', '-100'] },
        { duration: 1040, easing: 'ease-in-out', fill: 'forwards' },
      );
    const station = mark.lastElementChild;
    station.style.transformOrigin = `${x}px ${y}px`;
    station.animate(
      { transform: ['scale(1)', 'scale(2.9)'], opacity: [1, 0] },
      { duration: 620, delay: 900, easing: 'ease-out' },
    ).onfinish = () => {
      sweep.cancel();
      mark.remove();
      if (opening === mark) opening = null;
    };
  }
  function hit(p) {
    if (!book.shops) return;
    for (const s of stops) {
      const b = s.rect;
      if (dist(s.p, p) < 23 || (b && p[0] >= b.x && p[0] <= b.x + b.w && p[1] >= b.y && p[1] <= b.y + b.h))
        return { id: s.id, station: s.name };
    }
    let best = 17,
      id;
    for (const l of paths) {
      for (let i = 1; i < l.p.length; i++) {
        const d = nearest(p, l.p[i - 1], l.p[i]);
        if (d < best) {
          best = d;
          id = l.id;
        }
      }
    }
    if (id != null) return { id };
  }
  function zoom(mult, p = [w / 2, h / 2]) {
    opening?.remove();
    const a = geo(p);
    scale = clamp(scale * mult, Math.max(7, Math.min(w, h) / 18), 3800);
    center = [a[0] - (p[0] - w / 2) / (0.82 * scale), a[1] + (p[1] - h / 2) / scale];
    paint();
  }
  canvas.addEventListener('pointerdown', (e) => {
    if (!book.shops) return;
    opening?.remove();
    canvas.setPointerCapture(e.pointerId);
    const p = pointer(e);
    pins.set(e.pointerId, p);
    drag = pins.size === 1 ? { p, target: hit(p) } : null;
  });
  canvas.addEventListener('pointermove', (e) => {
    if (!pins.has(e.pointerId)) return;
    const p = pointer(e),
      a = pins.get(e.pointerId);
    pins.set(e.pointerId, p);
    if (pins.size === 2) {
      const b = [...pins].find(([id]) => id !== e.pointerId)[1];
      if (dist(a, b) > 5) zoom(dist(p, b) / dist(a, b), at(p, b, 0.5));
    } else {
      if (drag && dist(drag.p, p) < 6) return;
      drag = null;
      center = [
        clamp(center[0] - (p[0] - a[0]) / (0.82 * scale), 128, 146),
        clamp(center[1] + (p[1] - a[1]) / scale, 30, 46),
      ];
      paint();
    }
  });
  canvas.addEventListener('pointerup', (e) => {
    const p = pointer(e);
    if (drag && dist(drag.p, p) < 7 && drag.target != null) select(drag.target.id, drag.target.station);
    drag = null;
    pins.delete(e.pointerId);
  });
  for (const name of ['pointercancel', 'lostpointercapture'])
    canvas.addEventListener(name, (e) => {
      drag = null;
      pins.delete(e.pointerId);
    });
  canvas.addEventListener(
    'wheel',
    (e) => {
      if (!book.shops) return;
      e.preventDefault();
      zoom(Math.exp(-e.deltaY * 0.002), pointer(e));
    },
    { passive: false },
  );
  relief.onload = paint;
  relief.src = file('Art/Japan.jpg');
  kanto.onload = paint;
  kanto.src = file('Art/Kanto.png');
  new ResizeObserver(() => resize()).observe(parent);
  return { show, zoom, resize, openTrack };
}
