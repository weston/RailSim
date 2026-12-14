import { coast } from './coast.js';
import { file } from './files.js';

// Clip each closed polygon as a polygon, including any island large enough
// to contain the whole screen. Dropping off-screen vertices would draw a
// straight shoreline across bays and leave gaps in the land mask.
function clip(ring, axis, boundary, side) {
  const out = [];
  let a = ring.at(-1);
  for (const b of ring) {
    const inside = (b[axis] - boundary) * side >= 0;
    if (inside !== (a[axis] - boundary) * side >= 0) {
      const t = (boundary - a[axis]) / (b[axis] - a[axis]);
      out.push([a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t]);
    }
    if (inside) out.push(b);
    a = b;
  }
  return out;
}
function coastPath(west, south, east, north) {
  const land = new Path2D();
  for (let ring of coast) {
    ring = clip(ring, 0, west, 1);
    ring = clip(ring, 0, east, -1);
    ring = clip(ring, 1, south, 1);
    ring = clip(ring, 1, north, -1);
    if (ring.length < 3) continue;
    ring.forEach(([x, y], i) => (i ? land.lineTo(x, -y) : land.moveTo(x, -y)));
    land.closePath();
  }
  return land;
}
// Reuse the same full-resolution vectors while panning. The cut edges lie
// outside the widest coastal stroke, even just before the next refresh.
function shoreline() {
  let land, bounds;
  return ([x, y], scale, w, h) => {
    const u = 0.82 * scale;
    const x0 = -x / u,
      y0 = (y - h) / scale,
      x1 = (w - x) / u,
      y1 = y / scale;
    if (
      !land ||
      scale > 2 * bounds.scale ||
      x0 < bounds.west + 36 / u ||
      x1 > bounds.east - 36 / u ||
      y0 < bounds.south + 36 / scale ||
      y1 > bounds.north - 36 / scale
    ) {
      const dx = (w * 0.4 + 56) / u,
        dy = (h * 0.4 + 56) / scale;
      bounds = { west: x0 - dx, south: y0 - dy, east: x1 + dx, north: y1 + dy, scale };
      land = coastPath(bounds.west, bounds.south, bounds.east, bounds.north);
    }
    return land;
  };
}

const relief = new Image(),
  kanto = new Image();
export function mapTerrain(repaint) {
  const visibleLand = shoreline();
  for (const [texture, url] of [
    [relief, 'Art/Japan.jpg'],
    [kanto, 'Art/Kanto.png'],
  ]) {
    if (!texture.naturalWidth) texture.addEventListener('load', repaint, { once: true });
    if (!texture.src) texture.src = file(url);
  }
  return function paint(g, xy, scale, w, h, streets) {
    const offset = xy([0, 0]);
    const land = visibleLand(offset, scale, w, h);
    g.save();
    g.translate(...offset);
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
    const [x, y] = offset;
    g.translate(-x, -y);
    streets?.();
    g.restore();
    if (kanto.naturalWidth && scale > 160) {
      const [u, v] = xy([139, 36.1]);
      const width = 1.5 * scale * 0.82,
        height = 0.9 * scale;
      if (u < w && v < h && u + width > 0 && v + height > 0) {
        g.save();
        g.globalAlpha = Math.min(1, (scale - 160) / 215);
        g.imageSmoothingEnabled = true;
        g.imageSmoothingQuality = 'high';
        g.drawImage(kanto, u, v, width, height);
        g.restore();
      }
    }
  };
}
