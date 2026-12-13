// Render an original branching mesh into a pair of inexpensive foliage
// cards from the CC0 Tree Small 02 leaf material. Only the branch textures
// need to ship. No season- or device-specific asset requests are required.
import { chromium } from 'playwright-core';
import { readFile, writeFile } from 'node:fs/promises';
const browser = await chromium.launch({ channel: 'chrome' });
try {
  const page = await browser.newPage();
  const images = await Promise.all(
    ['diff', 'alpha'].map(
      async (suffix) =>
        'data:image/jpeg;base64,' +
        (await readFile('Art/tree_small_02_leaves_' + suffix + '_1k.jpg')).toString('base64'),
    ),
  );
  const atlas = await page.evaluate(async (urls) => {
    const [color, mask] = await Promise.all(
      urls.map(async (src) => {
        const image = new Image();
        image.src = src;
        await image.decode();
        return image;
      }),
    );
    const make = (w, h) => {
      const element = document.createElement('canvas');
      element.width = w;
      element.height = h;
      return element.getContext('2d', { willReadFrequently: true });
    };
    const leaf = make(186, 135);
    leaf.drawImage(color, 15, 41, 186, 135, 0, 0, 186, 135);
    const al = make(186, 135);
    al.drawImage(mask, 15, 41, 186, 135, 0, 0, 186, 135);
    const rgba = leaf.getImageData(0, 0, 186, 135),
      alpha = al.getImageData(0, 0, 186, 135);
    for (let i = 0; i < rgba.data.length; i += 4) rgba.data[i + 3] = alpha.data[i];
    leaf.putImageData(rgba, 0, 0);
    const target = make(1024, 1024);
    let seed = 782469;
    const random = () => ((seed = Math.imul(1664525, seed) + 1013904223) >>> 0) / 4294967296;
    function twig(x, y, direction, size, depth) {
      const x1 = x + size * Math.sin(direction),
        y1 = y - size * Math.cos(direction);
      target.beginPath();
      target.moveTo(x, y);
      target.lineTo(x1, y1);
      target.strokeStyle = depth > 1 ? '#493827' : '#62703b';
      target.lineWidth = Math.max(1, depth * depth * 0.661);
      target.stroke();
      if (depth > 0) {
        const count = depth === 3 ? 6 : 4;
        for (let i = 0; i < count; i++) {
          const along = 0.22 + (0.78 * (i + 1)) / count;
          const turn = i === count - 1 ? random() * 0.4 - 0.2 : (i % 2 ? 1 : -1) * (0.45 + random() * 0.77);
          twig(
            x + along * (x1 - x),
            y + along * (y1 - y),
            direction + turn,
            size * (0.47 + random() * 0.21),
            depth - 1,
          );
        }
      } else {
        for (let j = 0; j < 5; j++) {
          const t = j * 0.205,
            angle = direction + (j % 2 ? -1 : 1) * (0.62 + random() * 0.38);
          const w = 57 + random() * 63,
            h = w * (0.34 + random() * 0.39);
          target.save();
          target.translate(x + t * (x1 - x), y + t * (y1 - y));
          target.rotate(angle + 1.47 + random() * 0.65);
          target.filter = 'brightness(' + (1 + 0.76 * random()) + ') saturate(.87)';
          target.drawImage(leaf.canvas, -w, -h * 0.45, w, h);
          target.restore();
        }
      }
    }
    target.lineCap = 'round';
    target.translate(112, -79);
    target.scale(0.78, 1.034);
    for (let i = -1; i <= 1; i++) twig(512, 970, i * 0.55 + random() * 0.086, 330, 3);
    function output(isMask) {
      const ctx = make(1024, 1024);
      ctx.drawImage(target.canvas, 0, 0);
      if (isMask) {
        ctx.globalCompositeOperation = 'source-in';
        ctx.fillStyle = '#fff';
        ctx.fillRect(0, 0, 1024, 1024);
      }
      ctx.globalCompositeOperation = 'destination-over';
      ctx.fillStyle = isMask ? '#000' : '#3a511f';
      ctx.fillRect(0, 0, 1024, 1024);
      return ctx.canvas.toDataURL('image/jpeg', 0.91).split(',')[1];
    }
    return [output(false), output(true)];
  }, images);
  for (const [i, type] of ['diff', 'alpha'].entries())
    await writeFile('Art/leaves_' + type + '_1k.jpg', Buffer.from(atlas[i], 'base64'));
} finally {
  await browser.close();
}
