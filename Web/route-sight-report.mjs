// Pair the two APPROACH=1 runs per train to make a driver's guide.
// Only join successive visible samples on the same side of an obstruction.
// See Docs/TrackScenery.md for the input directory names.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import start from '../BuildLocal/Web/core.mjs';
import { distanceOf, firstTrain } from './rides.js';
import { inView, moments } from './route-sights.mjs';
import { viewpoint } from './route-viewpoints.mjs';
import { routes } from './routes.js';

const {
  INPUT = 'BuildLocal/sights',
  REPORT = 'BuildLocal/TrackSightlines.csv',
  TRAINS = firstTrain + ',E5',
} = process.env;
const trains = TRAINS.split(',');
assert.equal(new Set(trains).size, trains.length, 'Duplicate train in guide');
const core = await start({ wasmBinary: await readFile('BuildLocal/Web/core.wasm') });
const { models } = core.catalogue();
const subjects = {
  N700S: 'N700S on the opposite track',
  E233: 'E233 crossing the Tama River',
  E5: 'E5 beside the Omiya works',
  KiHa40: 'KiHa 40 beside the pond',
  EF210: 'Freight train along the Yodo',
  700: '700 series over Lake Hamana',
  800: '800 series near Hakata',
  gantry: 'Cranes over the freight yard',
  barge: 'Orange funnel on the canal boat',
  ohikage: 'Old railway at the Ohikage tunnel',
  vineyard: 'Grapevines below Katsunuma',
  apron: 'Waiting aircraft and loading carts at Narita',
  dairy: 'Cattle on the Nasu plateau',
  carpStreamers: 'Carp streamers over the river',
  redArch: 'Red arch between the maples',
  sannai: 'Six-post tower by the apple orchards',
  fishMarket: 'Fishing market at the harbour',
  pineRock: 'Pines on the rocks at Onuma',
  farmPond: 'Farm pond on the Sarobetsu plain',
  horses: 'Horses grazing on the eastern plain',
  shed: 'Snow shed above Yuzawa',
  tulipTower: 'Three tulips above the park at Tonami',
  shirahige: 'Shirahige Shrine on the lakeshore',
  hasagake: 'Drying racks on the Obasute terraces',
  lakeCruise: 'Twin-hulled sightseeing boat on Lake Hamana',
  granite: 'White rocks in the Yamato River gorge',
  mikanRail: 'Orange crates on a hillside monorail',
  blueSpan: 'Blue bridge between orange groves',
  containerCrane: 'Container crane on the quay',
  whiteHeron: 'White keep at Himeji',
  coal: 'Coal bunkers by the steelworks',
  waterwheels: 'Three waterwheels in the paddies',
  kagoPalms: 'Palm trees on the way to Kagoshima',
  seto: 'Fan of cables at the entrance to Seto Ohashi',
  iwakuro: 'Iwakuro village below Seto Ohashi',
  tadotsu: 'Sidings beside the Tadotsu workshops',
  conveyor: 'Quarry conveyor on the Hakubi Line',
  pearStand: 'Pear crates and ladders near Tottori',
  windTurbines: 'Wind turbines along the coast',
  toji: 'Five-storey pagoda at Toji',
  cosmo: 'Ferris wheel on the waterfront',
  d51: 'Steam engine on display at Omiya',
  hanging: 'Suspended monorail above the sidings',
  wineCellar: 'Brick cellar above the vineyards',
  vermilion: 'Red bridge at Nebukawa',
  sakuraArch: 'Two pink shrimp over the street in Yui',
  jet: 'Aircraft on final approach',
  brickStation: 'Brick arches at Fukaya',
  dairySilos: 'Two red domes by the dairy',
  festival: 'Lanterns beside the Kitakami',
  E6: 'Komachi waiting at Shidonai',
  appleBarn: 'Orchard ladders and crates',
  seikan: 'Mouth of the Seikan Tunnel',
  furnaces: 'Furnaces at Muroran',
  hakucho: 'White towers and cables of Hakucho Bridge',
  topiary: 'Flower bears at Kitasaito',
  otonrui: 'Wind turbines at Otonrui',
  twinLodges: 'Twin towers of Tomamu',
  ropeway: 'Ropeway between the portals',
  brickArches: 'Brick arches at Usui',
  kurobe: 'Red stays over the Kurobe',
  tsuzumi: 'Wooden drum gate at Kanazawa',
  'raptor fukuisaurus longNeck': 'Dinosaurs at Fukui',
  waterGate: 'Gate in the shallows of Lake Biwa',
  crowCastle: 'Black keep of Matsumoto Castle',
  uzumi: 'Red footbridge across the moat at Matsumoto',
  switchback: 'Local train reversing at Obasute',
  postTown: 'Timber shopfronts at Narai',
  bentenjima: 'Gate at Bentenjima',
  sekigahara: 'Snow-clearing jets at Sekigahara',
  casks: 'Barrels at the Yamazaki bend',
  deer: 'Deer of Nara',
  inari: 'Vermilion gates at Inari',
  airportSpur: 'Airport train on the Hineno branch',
  portTower: 'Red lattice of Kobe Port Tower',
  akashi: 'Towers of Akashi Kaikyo Bridge',
  dryDock: 'Red gantries at the Onomichi shipyard',
  greatGate: 'Great gate off Miyajima',
  seaCrane: 'Red dock crane before the Kanmon tunnel',
  blastFurnace: 'White stoves at Yahata',
  liftBridge: 'Chikugo lift bridge',
  kagoFerry: 'Two wheelhouses on the bay ferry',
  balloons: 'Balloons on the Saga plain',
  romon: 'Red gate at Takeo Onsen',
  springs: 'Steam above the baths at Beppu',
  nabeshima: 'White lighthouse on Nabeshima',
  mill: 'Paper mill on the coast',
  vineWalk: 'Vine bridge over the Yoshino',
  cave: 'Waterfall at the Ikura footbridge',
  sandLift: 'Chairlift above the Tottori dunes',
  koiShelters: 'Pink shelters at Koi-Yamagata',
  hoist: 'Orange transfer gantry at Hamamatsu',
  falls: 'Waterfall between the portals at Shin-Kobe',
  beamTrain: 'Monorail on the Kokura approach',
  flock: 'Cranes above the reeds at Kushiro',
  feedingGround: 'Cranes feeding beside Kayanuma Station',
  kayanuma: 'Log station at Kayanuma',
};

function span({ approach, percent, visible, inner, drift, total }, metres) {
  const { samples } = approach;
  // An interrupted run must not join sightings on either side of a missing
  // frame. Only the ends of the ticket can shorten the sampling window.
  const offsets = [];
  for (let offset = -80; offset <= 80; offset += 20) {
    const at = percent + (100 * offset) / metres;
    if (at >= 0 && at < 100) offsets.push(offset);
  }
  assert.deepEqual(samples.map((s) => s.offset), offsets, 'Incomplete approach');
  for (const sample of samples) {
    assert.ok(sample.inner >= 0 && sample.inner <= sample.visible && sample.visible + sample.drift <= total);
    assert.equal(sample.seen, inView({ ...sample, total }), 'Inconsistent visibility flag');
  }
  let i = samples.findIndex((s) => s.offset === 0);
  assert.deepEqual(samples[i], { offset: 0, visible, inner, drift, seen: true }, 'Unmatched centre frame');
  let j = i;
  while (samples[i - 1]?.seen) i--;
  while (samples[j + 1]?.seen) j++;
  const length = samples[j].offset - samples[i].offset;
  assert.equal(length, 20 * (j - i));
  assert.equal(length, approach.span);
  assert.ok(length >= 60);
  const at = (k) => (percent + (100 * samples[k].offset) / metres).toFixed(2);
  return [at(i), at(j), length];
}

const rows = [
  [
    'route_id', 'origin', 'destination', 'train', 'length_m', 'landmark',
    'desktop_check_pct', 'phone_check_pct',
    'desktop_from_pct', 'desktop_to_pct', 'desktop_span_m', 'phone_from_pct', 'phone_to_pct', 'phone_span_m',
  ],
];
for (const train of trains) {
  const model = models.find((m) => m.code === train);
  assert.ok(model, 'Unknown train ' + train);
  const longer = train === firstTrain ? 0 : model.shortMetres;
  const runs = await Promise.all(
    ['desktop', 'phone'].map(async (device) => {
      const file = INPUT + '/' + train + '-' + device + '/summary.json';
      const data = JSON.parse(await readFile(file, 'utf8'));
      assert.equal(data.length, routes.length * 2);
      return data;
    }),
  );
  for (const [id] of moments) {
    const metres = Math.max(longer, Math.round(distanceOf(id) * 1000));
    const route = routes[id];
    for (const reverse of [false, true]) {
      const points = ['desktop', 'phone'].map((device) => viewpoint(train, id, reverse, longer, device));
      const key = points[0].keys;
      assert.equal(points[1].keys, key, 'Use the same landmark on both screens');
      assert.ok(subjects[key], key);
      const stops = reverse ? [route.b, route.a] : [route.a, route.b];
      const matches = runs.map((run) => run.find((p) => p.id === id && p.reverse === reverse));
      for (const [i, p] of matches.entries()) {
        assert.equal(p.train, train);
        assert.equal(p.keys, key);
        assert.equal(p.percent, points[i].percent);
      }
      // Detect duplicated and transposed runs even if both viewpoints agree.
      assert.equal(matches[0].total, 1280 * 720, 'Expected the desktop windscreen');
      assert.equal(matches[1].total, 390 * 844, 'Expected the portrait windscreen');
      rows.push([
        id,
        ...stops,
        train,
        metres,
        subjects[key],
        ...points.map((p) => p.percent),
        ...matches.flatMap((p) => span(p, metres)),
      ]);
    }
  }
}
assert.equal(rows.length, 1 + 2 * trains.length * routes.length);
const field = (s) => (/[",\n]/.test(s) ? '"' + s.replaceAll('"', '""') + '"' : s);
await writeFile(REPORT, rows.map((row) => row.map(field).join(',')).join('\n') + '\n');
console.log(rows.length - 1, 'ticket directions with desktop and phone approaches');
