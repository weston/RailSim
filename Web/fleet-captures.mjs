// Regenerate the shop photos from the same paused rides, lighting and
// vehicle meshes as the playable game. No HUD, imported pictures or edits.
// Run after Scripts/web.sh build. Review in BuildLocal before passing --write.
import { createHash } from 'node:crypto';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { join } from 'node:path';
import { withGame } from './route-browser.mjs';

const { OUT = 'BuildLocal/fleet', ONLY } = process.env;
const select = ONLY?.split(',');
const commit = process.argv.includes('--write');

// Relative to the leading coupler, in metres. Distance, side, height,
// distance back to the aim point, target height and horizontal field of view.
const angles = {
  dart: [6.52, 9.18, 2.41, 4.68, 1.84, 53],
  fast: [7.89, 8.12, 2.83, 5.12, 1.82, 49],
  trial: [8.48, 10.62, 2.54, 6.23, 1.74, 51],
  low: [6.71, 8.76, 1.66, 4.09, 1.96, 55],
  round: [6.88, 7.15, 2.22, 3.52, 1.91, 53],
  face: [6.57, 5.08, 2.26, 2.86, 1.97, 57],
  city: [5.82, 6.24, 1.85, 2.88, 1.973, 57],
  high: [6.93, 6.84, 2.97, 3.12, 1.943, 54],
  cabin: [6.56, 6.75, 2.07, 3.52, 2.07, 56],
  steam: [6.59, 9.12, 1.679, 5.28, 2.177, 55],
  pair: [9.48, 11.92, 2.638, 7.4, 2.137, 49],
  stack: [7.15, 9.31, 2.65, 5.711, 2.211, 52],
  heavy: [5.481, 8.9, 2.091, 4.61, 1.995, 53],
  start: [6.982, 5.299, 1.751, 3.416, 1.913, 56],
  joined: [-194.3, 18.6, 2.627, 201.2, 1.879, 61],
};

// One frame per model. Route, percent along the line, camera and sky.
// A leading minus in the camera name shoots from the other side. A
// negative route number runs the service in the opposite direction.
const shots = [
  ['E5', 10, 61, 'fast'],
  ['E6', 10, 64, '-dart'],
  ['E7', 4, 57, 'dart'],
  ['N700S', 0, 45, 'dart'],
  ['923', 1, 39, '-fast'],
  ['0', 1, 42, '-round'],
  ['500', 34, 56, 'low'],
  ['E4', 2, 48, 'pair', 1],
  ['Max16', 1, 44, '-joined', 1],
  ['E235', -2, 37, 'face'],
  ['E233', 1, 45, '-city'],
  ['Chuo',4,22,'-city'],
  ['323',32,31,'-cabin'],
  ['LSE', 9, 62, '-high'],
  ['E259', 31, 43, '-face'],
  ['E353', 23, 54, '-face'],
  ['885', 40, 73, '-high'],
  ['KiHa40', -10, 28, 'face'],
  ['285', 44, 48, '-cabin', 1],
  ['100', 48, 58, 'round'],
  ['200', 17, 64, 'round', 5],
  ['700', 5, 43, 'trial'],
  ['RailStar', 30, 39, '-fast'],
  ['800', 38, 48, 'round'],
  ['E8', 8, 48, '-low'],
  ['E3', 10, 27, 'round'],
  ['400L', 10, 29, 'face'],
  ['E2', 18, 56, 'fast'],
  ['D51', 30, 37, '-heavy', 1],
  ['C62', 27, 63, 'pair'],
  ['C11', 50, 41, '-steam', 1],
  ['C57', -18, 46, 'steam'],
  ['Yama', 45, 25, 'pair'],
  ['Paleo', -30, 65, 'steam'],
  ['C58', 30, 31, 'heavy'],
  ['Ginga', 48, 33, 'steam', 1],
  ['8620', -30, 65, 'steam'],
  ['Hito', 38, 24, 'steam', 1],
  ['9600', 30, 37, '-heavy', 1],
  ['103', 2, 23, 'face'],
  ['201', -3, 79, 'face'],
  ['205', 1, 31, 'high'],
  ['G1000', 1, 31, 'high'],
  ['G1140', -11, 49, 'city'],
  ['OM400', 32, 37, 'city'],
  ['Rapit', 1, 41, '-high'],
  ['GSE', 1, 43, 'cabin'],
  ['VSE', 5, 49, '-high'],
  ['K80000', 32, 33, '-high'],
  ['K50000', 5, 51, '-high'],
  ['N100', 1, 58, '-cabin'],
  ['001', 22, 47, '-high'],
  ['AE', 4, 67, 'cabin'],
  ['E261', 5, 46, 'high'],
  ['Stars', 40, 72, '-cabin', 1],
  ['E001', 10, 59, 'cabin'],
  ['87', 35, 23, '-trial'],
  ['EF210', 33, 45, 'high'],
  ['EH500', 0, 45, '-dart'],
  ['Annaka', 16, 46, 'fast'],
  ['DD51', -27, 67, '-fast', 1],
  ['M250', 34, 45, '-heavy', 1],
  ['300', 0, 57, 'round'],
  ['E1', 25, 42, 'fast'],
  ['E956', 1, 39, 'trial'],
  ['E926', 6, 38, 'round'],
  ['500W', 0, 51, '-trial'],
  ['H5', 11, 39, 'fast', 5],
  ['Kamome', 39, 56, 'dart'],
  ['Gunma', 43, 28, 'steam', 5],
  ['shonan-yokohama', 1, 37, 'start', 1],
  ['shonan-tokyo', -1, 43, 'start', 1],
  ...Array.from({ length: 6 }, (_, sky) => ['sky-' + sky, 1, 37, 'start', sky]),
];
const planned = new Map();
for (const [file, route, percent, perspective, sky = 0] of shots) {
  const shonan = file.startsWith('shonan-');
  const weather = file.startsWith('sky-');
  const train = shonan || weather ? 'E233' : file;
  const camera = angles[perspective.replace(/^-/, '')]?.slice();
  if (!camera || planned.has(file)) throw Error('Invalid frame ' + file);
  if (perspective.startsWith('-')) camera[1] *= -1;
  planned.set(file, {
    file,
    run: { id: Math.abs(route), train, sky, progress: percent / 100, reverse: route < 0 },
    camera,
    shonan,
    weather,
  });
}
const selected = (select || [...planned.keys()]).map((id) => {
  if (!planned.has(id)) throw Error('Unknown model ' + id);
  return planned.get(id);
});

// Install exactly the reviewed images, even if a subsequent game run
// would have put different traffic on the track.
async function install() {
  const manifest = 'Art/SHA256SUMS';
  const hashes = new Map(
    (await readFile(manifest, 'utf8'))
      .trim()
      .split('\n')
      .map((line) => {
        const [sha, file] = line.split('  ');
        return [file, sha];
      }),
  );
  const files = await Promise.all(
    selected.map(async ({ file, shonan, weather }) => {
      const bytes = await readFile(join(OUT, file + '.jpg'));
      if (
        bytes.length < 9000 ||
        bytes.readUInt16BE() !== 0xffd8 ||
        bytes.readUInt16BE(bytes.length - 2) !== 0xffd9
      )
        throw Error('Check the captured JPEG for ' + file);
      return [(shonan || weather ? 'Spots/' : 'Fleet/') + file + '.jpg', bytes];
    }),
  );
  for (const [file, bytes] of files) {
    await writeFile(join('Art', file), bytes);
    hashes.set(file, createHash('sha256').update(bytes).digest('hex'));
  }
  await writeFile(manifest, [...hashes].map(([file, sha]) => sha + '  ' + file + '\n').join(''));
}

if (commit) await install();
else
  await withGame(async (page, check) => {
    const codes = await page.evaluate(() => benchmark.core.catalogue().models.map((m) => m.code));
    if (planned.size !== codes.length + 8 || !codes.every((code) => planned.has(code)))
      throw Error('Capture plan must cover the entire fleet');
    await page.setViewportSize({ width: 1920, height: 1080 });
    await mkdir(OUT, { recursive: true });
    for (const entry of selected) {
      const id = entry.file;
      const data = await page.evaluate(async ({ run, file, camera, shonan, weather }) => {
        await loadRide(run);
        const { core, scene, run: trip } = benchmark;
        if (shonan && file !== 'shonan-' + trip.destination.toLowerCase()) throw Error('Wrong destination');
        core.command('view', 3);
        core.step(0, 0, 0, false, false, 0, 0);
        const state = core.status();
        state.shift = trip;
        scene.sync(state);
        const frame = core.pose(0).slice(3, 19);
        const world = (x, y, z) =>
          [0, 1, 2].map((i) => frame[12 + i] + x * frame[i] + y * frame[4 + i] + z * frame[8 + i]);
        const [x, y, z, aim, target, lens] = camera;
        const pose = [...world(x, y, z), ...world(-aim, 0, target), lens, 0, 0, 1];
        // Fill all six faces of the local reflection probe at this pose.
        for (let i = 0; i < 7; i++) scene.render(pose, 0, 0, 0, true);
        const canvas = document.querySelector('#world');
        const output = document.createElement('canvas');
        output.width = shonan ? 1280 : weather ? 416 : 768;
        output.height = (output.width * 9) / 16;
        const ctx = output.getContext('2d', { alpha: false });
        ctx.imageSmoothingQuality = 'high';
        ctx.drawImage(canvas, 0, 0, output.width, output.height);
        return output.toDataURL('image/jpeg', shonan ? 0.9 : 0.84).split(',')[1];
      }, entry);
      check();
      const bytes = Buffer.from(data, 'base64');
      if (bytes.length < 9000) throw Error('Empty frame ' + id);
      await writeFile(join(OUT, id + '.jpg'), bytes);
      console.log(id, bytes.length);
    }
  }, true);
