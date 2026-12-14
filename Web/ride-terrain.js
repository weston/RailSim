import { coast } from './coast.js';
import { file } from './files.js';

// Shared map layers in longitude / latitude, projected at the same scale
// on the station screen and the live route inset.
const land = new Path2D();
for (const ring of coast) {
  ring.forEach(([x, y], i) => (i ? land.lineTo(x, -y) : land.moveTo(x, -y)));
  land.closePath();
}

const relief = new Image(),
  kanto = new Image();
export function mapTerrain(repaint) {
  for (const [texture, url] of [
    [relief, 'Art/Japan.jpg'],
    [kanto, 'Art/Kanto.png'],
  ]) {
    if (!texture.naturalWidth) texture.addEventListener('load', repaint, { once: true });
    if (!texture.src) texture.src = file(url);
  }
  return function paint(g, xy, scale, w, h, streets) {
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
