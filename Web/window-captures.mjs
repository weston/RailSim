// Render the scenery around a coach from a single point on the live
// route. A panorama includes the sixth face behind the eye. Review it
// in BuildLocal, then use --write to update the shop's window maps.
import { createHash } from 'node:crypto';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';

const dir = 'BuildLocal/windows';
const shots = [
  { file: 'beppu', id: 40, progress: 0.712, sky: 1, side: 0, panorama: true },
  { file: 'beppu-moon', id: 40, progress: 0.72, sky: 2, side: 0, panorama: true },
  { file: 'dawn', id: 0, progress: 0.409, sky: 1, side: -1 },
  { file: 'twilight', id: 1, progress: 0.652, sky: 2, side: 1 },
  { file: 'torii', id: 22, progress: 0.464, sky: 1, side: 0 },
  { file: 'moonrise', id: 1, progress: 0.644, sky: 2, side: 0 },
  { file: 'miyajima', id: 35, progress: 0.202, sky: 1, side: 0 },
  { file: 'miyajima-moon', id: 35, progress: 0.206, sky: 2, side: 0 },
  { file: 'sengan', id: 10, progress: 0.521, sky: 1, side: 0 },
  { file: 'sengan-moon', id: 10, progress: 0.521, sky: 2, side: 0 },
  { file: 'sagami', id: 5, progress: 0.291, sky: 0, side: 1 },
  { file: 'sagami-moon', id: 5, progress: 0.291, sky: 2, side: 1 },
  { file: 'minoura', id: 42, progress: 0.29, sky: 0, side: -1 },
  { file: 'coaster', id: 42, progress: 0.35, sky: 2, side: -1 },
].filter(({ file }) => !process.env.ONLY || process.env.ONLY.split(',').includes(file));
if (process.argv.includes('--write')) {
  const manifest = 'Art/SHA256SUMS';
  const sums = new Map(
    (await readFile(manifest, 'utf8'))
      .trim()
      .split('\n')
      .map((line) => line.split('  ').reverse()),
  );
  for (const { file } of shots) {
    const path = 'Spots/' + file + '.jpg',
      image = await readFile(dir + '/' + file + '.jpg');
    if (
      image.length < 9000 ||
      image.readUInt16BE() !== 0xffd8 ||
      image.readUInt16BE(image.length - 2) !== 0xffd9
    )
      throw Error('Invalid image ' + file);
    sums.set(path, createHash('sha256').update(image).digest('hex'));
    await writeFile('Art/' + path, image);
  }
  await writeFile(manifest, Array.from(sums, ([path, digest]) => digest + '  ' + path + '\n').join(''));
} else {
  await mkdir(dir, { recursive: true });
  await withGame(async (page, check) => {
    await page.setViewportSize({ width: 1280, height: 1280 });
    for (const shot of shots) {
      const jpeg = await page.evaluate(async ({ id, progress, sky, side, panorama }) => {
        await loadRide({ id, progress, sky, train: 'E233', reverse: false, full: false });
        const { core, scene, run } = benchmark;
        core.command('view', 3);
        core.step(0, 0, 0, false, false, 0, 0);
        const state = core.status();
        state.shift = run;
        scene.sync(state);
        const frame = core.pose(0).slice(3, 19);
        const world = (x, y, z) =>
          [0, 1, 2].map((i) => frame[12 + i] + x * frame[i] + y * frame[4 + i] + z * frame[8 + i]);
        const eye = side ? world(12, 2.6 * side, 3) : world(12, 0, 2.429);
        const canvas = document.querySelector('canvas');
        const source = document.createElement('canvas');
        const c = source.getContext('2d', { willReadFrequently: true });
        // Local x runs along the railway toward the viewer's right,
        // y up and z through the window. Use a slight overscan for seams.
        const faces = [
          [
            [0, 0, 1],
            [1, 0, 0],
            [0, 1, 0],
          ],
          [
            [1, 0, 0],
            [0, 0, -1],
            [0, 1, 0],
          ],
          [
            [-1, 0, 0],
            [0, 0, 1],
            [0, 1, 0],
          ],
          [
            [0, 1, 0],
            [1, 0, 0],
            [0, 0, -1],
          ],
          [
            [0, -1, 0],
            [1, 0, 0],
            [0, 0, 1],
          ],
        ];
        const render = benchmarkRenderer.render;
        if (panorama) {
          // On layer 1 the player train would appear in its own windows.
          faces.push([
            [0, 0, -1],
            [-1, 0, 0],
            [0, 1, 0],
          ]);
          benchmarkRenderer.render = function (scene, camera) {
            const mask = camera.layers.mask;
            camera.layers.disable(1);
            try {
              return render.call(this, scene, camera);
            } finally {
              camera.layers.mask = mask;
            }
          };
        }
        const fov = 91;
        const scale = 1 / Math.tan((fov * Math.PI) / 360);
        for (const [forward, , up] of faces) {
          const aim = side
            ? world(12 + forward[0] * 18 * side, (2.6 + forward[2] * 18) * side, 3 + forward[1] * 18)
            : world(12 + forward[2] * 18, -forward[0] * 18, 2.429 + forward[1] * 18);
          const vector = side
            ? [up[0] * side, up[2] * side, up[1]]
            : world(up[2], -up[0], up[1]).map((p, i) => p - frame[12 + i]);
          for (let i = 0; i < 4; i++) scene.render([...eye, ...aim, fov, ...vector], 0, 0, 0, true);
          if (canvas.width !== canvas.height) throw Error('Use a square viewport');
          source.width = source.height = canvas.width;
          c.drawImage(canvas, 0, 0);
          forward.pixels = c.getImageData(0, 0, canvas.width, canvas.height).data;
        }
        benchmarkRenderer.render = render;
        const n = side ? 1024 : 1280,
          width = panorama ? 2 * n : n,
          res = canvas.width;
        source.width = width;
        source.height = n;
        const output = c.createImageData(width, n);
        for (let j = 0; j < n; j++) {
          const pitch = (0.5 - (j + 0.5) / n) * Math.PI;
          const y = Math.sin(pitch),
            d = Math.cos(pitch);
          for (let i = 0; i < width; i++) {
            const yaw = ((i + 0.5 - width / 2) * Math.PI) / n;
            const x = d * Math.sin(yaw),
              z = d * Math.cos(yaw);
            const depth = Math.max(Math.abs(x), Math.abs(y), Math.abs(z));
            const [camera, right, up] =
              faces[
                depth === z ? 0 : depth === -z ? 5 : depth === x ? 1 : depth === -x ? 2 : depth === y ? 3 : 4
              ];
            const dot = (v) => (scale * (x * v[0] + y * v[1] + z * v[2])) / depth;
            const u = (1 + dot(right)) * res * 0.5 - 0.5,
              v = (1 - dot(up)) * res * 0.5 - 0.5;
            const a = Math.floor(u),
              b = Math.floor(v),
              t = u - a,
              f = v - b;
            const k = 4 * (b * res + a),
              p = camera.pixels;
            for (let channel = 0; channel < 3; channel++) {
              const r = k + channel;
              output.data[4 * (j * width + i) + channel] =
                ((1 - t) * p[r] + t * p[r + 4]) * (1 - f) +
                ((1 - t) * p[r + 4 * res] + t * p[r + 4 * res + 4]) * f;
            }
            output.data[4 * (j * width + i) + 3] = 255;
          }
        }
        c.putImageData(output, 0, 0);
        return source.toDataURL('image/jpeg', 0.813).split(',')[1];
      }, shot);
      check();
      const bytes = Buffer.from(jpeg, 'base64');
      await writeFile(dir + '/' + shot.file + '.jpg', bytes);
      console.log(shot.file, bytes.length);
    }
  }, true);
}
