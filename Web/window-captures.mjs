// Project all six faces of the live route into a single cylindrical equal-area
// panorama. Review the renders in BuildLocal/windows before running --write.
import { createHash } from 'node:crypto';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { withGame } from './route-browser.mjs';

const dir = 'BuildLocal/windows';
const shots = [
  { file: 'pagoda', id: 30, progress: 0.818, sky: 0, side: true },
  { file: 'pagoda-moon', id: 30, progress: 0.818, sky: 2, side: true },
  { file: 'pagoda-rain', id: 30, progress: 0.818, sky: 3, side: true },
  { file: 'biwa', id: 27, progress: 0.602, sky: 0, side: true },
  { file: 'biwa-moon', id: 27, progress: 0.602, sky: 2, side: true },
  { file: 'kuma', id: 38, progress: 0.264, sky: 0, side: true },
  { file: 'kuma-moon', id: 38, progress: 0.264, sky: 2, side: true },
  { file: 'kitakami', id: 9, progress: 0.488, sky: 0, side: true },
  { file: 'kitakami-moon', id: 9, progress: 0.488, sky: 2, side: true },
  { file: 'kushiro', id: 50, progress: 0.712, sky: 0, side: true },
  { file: 'kushiro-moon', id: 50, progress: 0.712, sky: 2, side: true },
  { file: 'harbor', id: 32, progress: 0.384, sky: 1, side: true },
  { file: 'harbor-moon', id: 32, progress: 0.384, sky: 2, side: true },
  { file: 'beppu', id: 40, progress: 0.712, sky: 1, side: false },
  { file: 'beppu-moon', id: 40, progress: 0.72, sky: 2, side: false },
  { file: 'dawn', id: 0, progress: 0.409, sky: 1, side: true },
  { file: 'twilight', id: 1, progress: 0.652, sky: 2, side: true },
  { file: 'torii', id: 22, progress: 0.464, sky: 1, side: false },
  { file: 'moonrise', id: 1, progress: 0.644, sky: 2, side: false },
  { file: 'miyajima', id: 35, progress: 0.202, sky: 1, side: false },
  { file: 'miyajima-moon', id: 35, progress: 0.206, sky: 2, side: false },
  { file: 'sengan', id: 10, progress: 0.521, sky: 1, side: false },
  { file: 'sengan-moon', id: 10, progress: 0.521, sky: 2, side: false },
  { file: 'sagami', id: 5, progress: 0.291, sky: 0, side: true },
  { file: 'sagami-moon', id: 5, progress: 0.291, sky: 2, side: true },
  { file: 'suwa', id: 23, progress: 0.526, sky: 0, side: true },
  { file: 'suwa-moon', id: 23, progress: 0.526, sky: 2, side: true },
  { file: 'minoura', id: 42, progress: 0.29, sky: 0, side: true },
  { file: 'coaster', id: 42, progress: 0.35, sky: 2, side: true },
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
    const path = 'Spots/' + file + '.webp',
      image = await readFile(dir + '/' + file + '.webp');
    if (
      image.length < 9000 ||
      image.toString('ascii', 0, 4) !== 'RIFF' ||
      image.readUInt32LE(4) + 8 !== image.length ||
      image.toString('ascii', 8, 12) !== 'WEBP'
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
      const encoded = await page.evaluate(async ({ id, progress, sky, side }) => {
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
        const h = side ? 3 : 2.429;
        const eye = world(12, 0, h);
        const canvas = document.querySelector('canvas');
        const source = document.createElement('canvas');
        const c = source.getContext('2d', { willReadFrequently: true });
        // Local x points across the track toward the viewer's right,
        // y up and z along the track. Use a slight overscan for seams.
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
          [
            [0, 0, -1],
            [-1, 0, 0],
            [0, 1, 0],
          ],
        ];
        // On layer 1 the player train would appear in its own windows.
        const render = benchmarkRenderer.render;
        benchmarkRenderer.render = function (scene, camera) {
          const mask = camera.layers.mask;
          camera.layers.disable(1);
          try {
            return render.call(this, scene, camera);
          } finally {
            camera.layers.mask = mask;
          }
        };
        const fov = 91;
        const scale = 1 / Math.tan((fov * Math.PI) / 360);
        try {
          for (const [forward, , up] of faces) {
            const aim = world(12 + forward[2] * 18, -forward[0] * 18, h + forward[1] * 18);
            const vector = world(up[2], -up[0], up[1]).map((p, i) => p - frame[12 + i]);
            for (let i = 0; i < 4; i++) scene.render([...eye, ...aim, fov, ...vector], 0, 0, 0, true);
            if (canvas.width !== canvas.height) throw Error('Use a square viewport');
            source.width = source.height = canvas.width;
            c.drawImage(canvas, 0, 0);
            forward.pixels = c.getImageData(0, 0, canvas.width, canvas.height).data;
          }
        } finally {
          benchmarkRenderer.render = render;
        }
        // Uniform vertical spacing on the sphere. Keep the same pixel
        // density on both axes at the horizon where scenery matters most.
        const width = side ? 2048 : 2560,
          height = Math.ceil(width / Math.PI / 16) * 16,
          res = canvas.width;
        source.width = width;
        source.height = height;
        const output = c.createImageData(width, height);
        for (let j = 0; j < height; j++) {
          const y = 1 - (2 * (j + 0.5)) / height,
            d = Math.sqrt(1 - y * y);
          for (let i = 0; i < width; i++) {
            const yaw = ((i + 0.5) / width - 0.5) * 2 * Math.PI;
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
        return source.toDataURL('image/webp', 0.795).split(',')[1];
      }, shot);
      check();
      const bytes = Buffer.from(encoded, 'base64');
      await writeFile(dir + '/' + shot.file + '.webp', bytes);
      console.log(shot.file, bytes.length);
    }
  }, true);
}
