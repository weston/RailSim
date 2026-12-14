import { alignments } from './alignments.js';
import { mapTerrain } from './ride-terrain.js';

const clamp = (v, a, b) => Math.max(a, Math.min(b, v));

// North stays up on both legs. The marker follows distance along the
// polyline, so closely spaced samples in a curve don't slow it down.
function projection(edge, reverse, w, h, expanded) {
  const track = alignments[edge];
  const xs = track.map((p) => p[0]),
    ys = track.map((p) => p[1]);
  const x0 = Math.min(...xs),
    y0 = Math.min(...ys);
  const dx = Math.max(...xs) - x0,
    dy = Math.max(...ys) - y0;
  const padX = expanded ? 33 : 16,
    padY = expanded ? Math.min(52, h * 0.24) : 15;
  const scale = Math.min((w - padX * 2) / (0.82 * dx), (h - padY * 2) / dy);
  const xy = ([x, y]) => [w / 2 + (x - x0 - dx / 2) * 0.82 * scale, h / 2 - (y - y0 - dy / 2) * scale];
  const path = track.map(xy);
  if (reverse) path.reverse();
  const cumulative = [0];
  const trace = new Path2D();
  trace.moveTo(...path[0]);
  for (let i = 1; i < path.length; i++) {
    const [x, y] = path[i],
      [a, b] = path[i - 1];
    cumulative.push(cumulative[i - 1] + Math.hypot(x - a, y - b));
    trace.lineTo(x, y);
  }
  function at(f) {
    const d = clamp(f, 0, 1) * cumulative.at(-1);
    let lo = 0,
      hi = path.length - 1;
    while (lo + 1 < hi) {
      const mid = (lo + hi) >> 1;
      if (cumulative[mid] < d) lo = mid;
      else hi = mid;
    }
    const t = (d - cumulative[lo]) / (cumulative[hi] - cumulative[lo] || 1);
    return path[lo].map((v, j) => v + (path[hi][j] - v) * t);
  }
  return { scale, xy, trace, at, path };
}

// Labels always stay clear of the moving dot, including on the shallow
// strip left between the two Fly pads in phone landscape.
function place(w, h, path) {
  const taken = [];
  return (x, y, width, height, corner = false) => {
    const v = y < h / 2 ? -1 : 1,
      u = x < w / 2 ? -1 : 1;
    const choices = corner
      ? [
          [-1, 1],
          [1, 1],
          [-1, -1],
          [1, -1],
        ]
      : [
          [0, v],
          [u, 0],
          [-u, 0],
          [0, -v],
          [u, v],
          [-u, v],
          [u, -v],
          [-u, -v],
        ];
    let selected,
      best = Infinity;
    for (const [sx, sy] of choices) {
      const a = clamp(corner ? sx * w : x + sx * (18 + width / 2) - width / 2, 5, w - width - 5);
      const b = clamp(corner ? sy * h : y + sy * (18 + height / 2) - height / 2, 5, h - height - 5);
      const right = a + width,
        bottom = b + height;
      let score = 0;
      if (taken.some(([l, t, r, d]) => a < r + 3 && right > l - 3 && b < d + 3 && bottom > t - 3))
        score = 100000;
      for (const [px, py] of path) {
        const distance = (px - clamp(px, a, right)) ** 2 + (py - clamp(py, b, bottom)) ** 2;
        if (distance < 17 * 17) score += 17 * 17 - distance;
      }
      if (score < best) {
        selected = [a, b, right, bottom];
        best = score;
      }
      if (!score) break;
    }
    taken.push(selected);
    return selected;
  };
}

function station(g, [x, y], name, arriving, h, expanded, position) {
  const ink = '#082d42',
    fill = arriving ? '#ffcf60' : 'white';
  const dot = (r, c) => {
    g.beginPath();
    g.arc(x, y, r, 0, 2 * Math.PI);
    g.fillStyle = c;
    g.fill();
  };
  dot(expanded ? 10 : 6, ink);
  dot(expanded ? 7 : 4, fill);
  if (!expanded) return;
  dot(3, ink);
  const font = h < 210 ? 13 : 16;
  g.font = `bold ${font}px system-ui`;
  g.textBaseline = 'middle';
  g.textAlign = 'center';
  const width = Math.ceil(g.measureText(name).width) + 18;
  const height = font + 11;
  const [left, top] = position(x, y, width, height);
  g.beginPath();
  g.roundRect(left, top, width, height, 8);
  g.fillStyle = arriving ? fill : ink;
  g.fill();
  g.fillStyle = arriving ? ink : fill;
  g.fillText(name, left + width / 2, top + height / 2);
}

export function rideInset() {
  const button = document.createElement('button');
  button.id = 'rr-inset';
  button.innerHTML = `<canvas aria-hidden="true"></canvas><i aria-hidden="true">
   <svg viewBox="0 0 20 20"><path d="M4 3 18 10 4 17 6 10Z" fill="currentColor"/></svg>
   </i><svg class="rr-resize" viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="2.2"
    stroke-linejoin="round" stroke-linecap="round" aria-hidden="true"><path/></svg>`;
  const canvas = button.querySelector('canvas'),
    marker = button.querySelector('i');
  const g = canvas.getContext('2d', { alpha: false });
  const terrain = mapTerrain(paint);
  let route,
    chart,
    expanded = false,
    progress = 0;

  function paint() {
    if (!route || !button.isConnected) return;
    const w = button.clientWidth,
      h = button.clientHeight;
    if (!w || !h) return;
    const dpr = Math.min(2, devicePixelRatio);
    canvas.width = Math.round(w * dpr);
    canvas.height = Math.round(h * dpr);
    g.setTransform(dpr, 0, 0, dpr, 0, 0);
    chart = projection(route.edge, route.reverse, w, h, expanded);
    g.fillStyle = '#216980';
    g.fillRect(0, 0, w, h);
    terrain(g, chart.xy, chart.scale, w, h);
    g.lineJoin = g.lineCap = 'round';
    for (const [width, color] of [
      [expanded ? 10 : 6, '#063445'],
      [expanded ? 5 : 3, '#38efc0'],
    ]) {
      g.lineWidth = width;
      g.strokeStyle = color;
      g.stroke(chart.trace);
    }
    const position = place(w, h, chart.path);
    station(g, chart.path[0], route.origin, false, h, expanded, position);
    station(g, chart.path.at(-1), route.destination, true, h, expanded, position);
    const grip = button.querySelector('.rr-resize');
    const [left, top] = position(0, h, grip.clientWidth, grip.clientHeight, true);
    grip.style.left = left + 'px';
    grip.style.top = top + 'px';
    move();
  }
  function move() {
    if (!chart) return;
    const [x, y] = chart.at(progress),
      a = chart.at(progress - 0.035),
      b = chart.at(progress + 0.035);
    const angle = Math.atan2(b[1] - a[1], b[0] - a[0]);
    marker.style.transform = `translate(${x}px,${y}px) translate(-50%,-50%) rotate(${angle}rad)`;
  }
  function resize(big) {
    expanded = big;
    button.setAttribute('aria-expanded', String(big));
    button.setAttribute(
      'aria-label',
      `${big ? 'Shrink' : 'Expand'} live map, ${route.origin} to ${route.destination}`,
    );
    button
      .querySelector('.rr-resize path')
      .setAttribute('d', big ? 'M3 8h5V3m4 14v-5h5' : 'M3 8V3h5m4 14h5v-5');
    paint();
  }
  button.onclick = () => resize(!expanded);
  new ResizeObserver(paint).observe(button);
  return {
    attach(parent, shift) {
      parent.append(button);
      if (route !== shift) {
        route = shift;
        resize(false);
      }
    },
    update(fraction) {
      if (fraction === progress) return;
      progress = fraction;
      move();
    },
    shrink() {
      if (!expanded || !button.isConnected) return false;
      resize(false);
      return true;
    },
  };
}
