// Use the original 2560 × 1440 desktop captures from the timing markers.
// The return Driver faces the same stretch that Outside saw on the way out.
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import assert from 'node:assert/strict';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { comparisonSheet, OUT } from './track-capture.mjs';
import { galleries } from './route-frames.mjs';
import { daytime, marker } from './track-views.mjs';

const { BEFORE, AFTER, REGIONS } = process.env;
assert.ok(BEFORE && AFTER && BEFORE !== AFTER, 'Set BEFORE and AFTER to separate desktop capture folders');

// Read from each return station. The two views often show different
// sides of the same place, especially where the platform hides a train.
const returnViews = [
  [0, 'Kyoto Tower on the left, Toji pagoda on the right', 'Kyoto Tower above the cab'],
  [1, 'The other train in the side window', 'The Ferris wheel behind the trains'],
  [2, 'The steam engine under its red canopy', 'Passing the green and pink E5'],
  [3, 'A blue monorail hangs over the curve', 'Containers on both sides of the tracks'],
  [4, 'Vines on the left, trees on the right', 'The red brick cellar beside the vines'],
  [5, 'Into the red truss at Nebukawa', 'The red span between wooded banks'],
  [6, 'One jet in the air and one at the terminal', 'Striped approach lights beside the runway'],
  [7, 'Rows of leeks beside the brick station', 'The clock over the doors at Fukaya'],
  [8, 'Cows on both sides of the line', 'Two red silo roofs above the cab'],
  [9, 'Cherry trees along the riverbank', 'Red parasols at the festival stalls'],
  [10, 'The nose of a Komachi beneath the maples', 'A pink nose between the autumn trees'],
  [11, 'A tunnel beyond the apple trees', 'Harvest crates in front of the packing shed'],
  [12, 'Three rails in the light at the end of Seikan', 'Blue pipes along the tunnel walls'],
  [13, 'The white towers of Hakucho Bridge', 'The steelworks framed by the tunnel'],
  [14, 'Flower beds beside the Asahikawa platform', 'A family of bears in the flowers'],
  [15, 'Wind turbines to the left of the curve', 'White bales below the turning blades'],
  [16, 'The twin towers above a red roof', 'Rows of lodges below the Tomamu towers'],
  [17, 'A red cabin and a blue one beyond the snow shed', 'The blue cabin over a white roof'],
  [18, 'Through a brick arch on Usui Pass', 'The orange viaduct spanning the cutting'],
  [19, 'White cables fanning out over the Kurobe', 'Red pylons on the river crossing'],
  [20, 'The drum gate beside the glass dome', 'The curved roof above the train'],
  [21, 'A long neck above the rails at Fukui', 'Dinosaurs on both sides of the train'],
  [22, 'The red gate in Lake Biwa', 'The lakeside gate and the wooded slope'],
  [23, 'The black castle at the end of the platform', 'The keep against the snowy mountains'],
  [24, 'A local train above the rice terraces', 'The switchback station beside the paddies'],
  [25, 'A lantern in the left window and a gate ahead', 'A curved footbridge opposite the timber houses'],
  [26, 'The Bentenjima gate and the white arch', 'A lake boat opposite the red gate'],
  [27, 'Doctor Yellow between the sprays', 'Rows of sprinklers below the hills'],
  [28, 'Four tracks on the curve by the brick wall', 'Stacks of barrels beside the distillery'],
  [29, 'A red pagoda between rows of lanterns', 'Deer among the lanterns on the right'],
  [30, 'A long row of gates climbing the slope', 'Vermilion gates opposite stone lanterns'],
  [31, 'Blue stripes at the Hineno platform', 'An airport express beside the tunnel'],
  [32, 'Benches along the way to Kobe Port Tower', 'The red tower behind the container yard'],
  [33, 'The Akashi span above the moored boats', 'Green gable against the suspension bridge'],
  [34, 'A white bullet train by the platform', 'Fukuyama Castle above the cherry trees'],
  [35, 'A ferry through Miyajima’s red gate', 'The gate between the train and the shrine'],
  [36, 'Red wagons behind the little works engine', 'The steelworks and a train of red wagons'],
  [37, 'Greenhouses opposite the lift bridge', 'Twin red towers above the Chikugo'],
  [38, 'The Relay Tsubame across the platform', 'A playground across from the platform'],
  [39, 'Balloons above red and white tents', 'A stop beside the balloon field'],
  [40, 'Steam on the left and sailing boats on the right', 'The bathhouse opposite the sea'],
  [41, 'The lighthouse behind the white truss', 'Islands through the gaps in Seto Ohashi'],
  [42, 'A railcar in the left window at Tadotsu', 'A railcar on the turntable beside the sheds'],
  [43, 'The vine bridge beside the tunnel approach', 'Colourful streamers above the gorge'],
  [44, 'A footbridge against the cliffs of Ikura', 'The waterfall above a green footbridge'],
  [45, 'Pink chairs rising across the dunes', 'The lift station between the dunes'],
  [46, 'The pink heart on the platform shelter', 'A heart beside the tunnel at Koi-Yamagata'],
  [47, 'Two more trains beside the red gate', 'Fuji above the white bullet train'],
  [48, 'Along the river to the Shin-Kobe platform', 'The river beside the station cutting'],
  [49, 'Monorail above the platforms at Kokura', 'The beam crosses the tracks beside the buses'],
  [50, 'Cranes beside the bend in the river', 'The line between the reeds'],
];

function homeward(id) {
  const row = returnViews[id];
  assert.equal(row[0], id);
  return row;
}

// The E233's left window catches the chairlift at Tottori, the bridge
// at Akashi and the pagoda at Nara. Keep that window and stop above
// the destination display. Both builds use the same crop and camera.
const returns = [1, 3, 4, 41, 50].map(homeward);
const groups = [{ name: 'Markers', title: 'Five return rides', back: true, rows: returns }];
if (REGIONS === '1') {
  const ids = [];
  for (const [region, title, lines] of galleries) {
    const rows = lines.map(([id]) => {
      ids.push(id);
      assert.equal(daytime[id][0], id);
      return [id, daytime[id][3], routes[id].name];
    });
    groups.push({ name: 'Markers-' + region, title, back: false, rows });
    groups.push({
      name: 'Home-' + region,
      title: title + ' · Return',
      back: true,
      rows: rows.map(([id]) => homeward(id)),
    });
  }
  assert.deepEqual(ids.sort((a, b) => a - b), routes.map((r) => r.id));
}

await mkdir(OUT, { recursive: true });
const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const { name, title, rows, back } of groups) {
    for (const view of [1, 3]) {
      const camera = view === 1 ? 'Driver' : 'Outside';
      const cards = [];
      for (const [id, front, behind] of rows) {
        const { a, b } = routes[id];
        const filename = '/' + id + (back ? '-back-' : '-out-') + camera + '.jpg';
        cards.push({
          line: back ? b + ' → ' + a : a + ' → ' + b,
          caption: view === 1 ? front : behind,
          percent: Number(marker(id, view, back).toFixed(2)),
          files: await Promise.all([BEFORE, AFTER].map((dir) => readFile(dir + filename, 'base64'))),
        });
      }
      const data = await page.evaluate(comparisonSheet, {
        cards,
        train: 'E233',
        title: title + ' · ' + camera,
        view,
        wideCab: true,
        scale: 2,
        light: 'Day',
      });
      await writeFile(OUT + '/' + name + '-' + camera + '.webp', Buffer.from(data, 'base64'));
      console.log(name, camera, cards.length, 'matched pairs');
    }
  }
} finally {
  await browser.close();
}
