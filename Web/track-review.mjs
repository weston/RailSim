// Capture matching progress and weather from two independently staged
// builds. Only the driver sheets crop the cab surround. The original
// 1280 × 720 renders are kept under BuildLocal for closer inspection.
import assert from 'node:assert/strict';
import { readFile, writeFile } from 'node:fs/promises';
import { chromium } from 'playwright-core';
import { launch } from './launch.mjs';
import { routes } from './routes.js';
import { comparisonSheet, matchedRides, FRAMES, OUT, sides } from './track-capture.mjs';
import { galleries } from './route-frames.mjs';
import { daytime } from './track-views.mjs';

assert.deepEqual(
  daytime.map((row) => row[0]),
  routes.map((r) => r.id),
);
const all = galleries.flatMap(([region, title, lines]) => {
  const rows = lines.map(([id]) => daytime[id]);
  return [
    { name: region + '-Driver', title: title + ' · Driver', rows, view: 1, sky: 0 },
    { name: region + '-Outside', title: title + ' · Outside', rows, view: 3, sky: 0 },
  ];
});
// Driver goes out, Outside takes the return. Each percentage is
// measured from its boarding platform, including on the way back.
const roads = [
  [7, 36.7, 63.5, 'Green onions on a little flatbed'],
  [14, 50.8, 49.7, 'The canola fields of Sorachi'],
  [15, 52.3, 47.6, 'Milk collection below Mount Rishiri'],
  [30, 53.4, 47.8, 'The steps up to the Kuze crossing'],
  [31, 54.7, 45.4, 'Crates of oranges in the Izumi hills'],
  [45, 37, 61.8, 'The bus by the Hokuei turbines'],
];
const nights = [
  [1, 41, 55, 'The wheel beyond the Tama crossing'],
  [3, 65, 32, 'The suspended train beyond the freight yard'],
  [4, 58, 38, 'Lights in the Katsunuma cellar'],
  [9, 53, 44, 'Lanterns along the Kitakami'],
  [13, 59.5, 40, 'The Muroran furnaces through the tunnel mouth'],
  [20, 61, 30, 'The glass dome and drums at Kanazawa'],
  [28, 30, 67, 'The cask yard on the Yamazaki bend'],
  [29, 74, 23, 'The deer and lanterns of Nara'],
  [32, 37, 58, 'Kobe’s red tower and white sails'],
  [33, 19, 80, 'The cables by Maiko'],
  [35, 13, 85, 'The gate in the shallows at Miyajima'],
  [38, 63, 33, 'Two wheelhouses on the bay ferry'],
  [39, 8, 84, 'Tethered balloons on the Saga plain'],
  [41, 39, 62, 'The lights of Iwakuro under Seto Ohashi'],
  [43, 44, 54, 'Illuminated vines above the Yoshino'],
];
// These are still short tickets. The E5 covers more ground, including
// a separate dock on the Yokohama approach. Board there for row three.
const extended = [
  [1, 52.86, 53.1, 'An E233 on the Tama crossing'],
  [1, 66.4, 72, 'A turn of the wheel above the quay'],
  [1, 25.74, 29.24, 'Leaving Yokohama past the white sails', true],
  [3, 73.8, 77.55, 'A suspended monorail crosses the line'],
  [4, 66, 68.9, 'Rows of vines below the wooded cut'],
  [12, 30.08, 31.8, 'Into the Seikan tunnel'],
  [24, 61.8, 64.47, 'The reversing station at Obasute'],
  [31, 30.42, 32.7, 'The airport branch alongside the depot'],
  [41, 42, 54.8, 'Iwakuro and the Nabeshima lighthouse'],
  [50, 39.32, 40.4, 'The river winds through the snow'],
];
// The outside edges of the E5 windscreen can hide a landmark that
// sits in plain view on the E233. Use the sightline test positions.
const pillars = [
  [11, 17.52, null, 'Apple crates on the way out of Aomori', true],
  [33, 29.83, null, 'The first tower above the shore at Maiko'],
  [44, 61.26, null, 'Ikura falls above the green footbridge', true],
];
// Both builds need the 12-car Chuo Rapid. On the return, measure from
// the other platform to photograph the same four places in reverse.
const chuoOnly = process.env.CHUO === '1';
const kofu = [
  [4, 25, 20, 'Where the houses give way to the cutting'],
  [4, 38, 40, 'The Tokyo end of the tunnel'],
  [4, 58, 60, 'The tunnel above the vines'],
  [4, 79, 80, 'Between the vineyards and Kofu'],
];
function roundTrip(train, metres, title, points, name = train) {
  const fromEnd = (p) => Number((100 - p).toFixed(2));
  // All positions in the table are measured from the first station.
  const out = points.map(([id, cab, outside, label]) => [id, cab, outside, label, false]);
  const back = [...points].reverse().map(([id, cab, outside, label, returning]) => {
    const [driver, exterior, backLabel = label] = returning || [cab, outside];
    return [id, fromEnd(driver), fromEnd(exterior), backLabel, true];
  });
  return [1, 3].map((view) => {
    const camera = view === 1 ? 'Driver' : 'Outside';
    return {
      name: name + '-' + camera,
      title: title + ' · ' + camera,
      rows: [...out, ...back],
      train,
      metres,
      view,
      sky: 0,
    };
  });
}

const chuo = roundTrip('Chuo', 2240, 'Over the pass and back', kofu);
// The original sheets show the short workshop 285. Keep the E233
// and the same marked position in both builds. The daylight cab sees
// the train coming, then Outside looks past its lit windows at night.
const hakubi = [
  [44, 76.95, 79.85, 'On the curve into Yonago'],
  [44, 77.95, 80.96, 'Cream cab and a red stripe'],
  [44, 18.95, 21.85, 'Back towards the river crossing', true],
  [44, 20.33, 22.96, 'The blue truss beside the river', true],
];
const nightScenes = [
  'Two rows of lit windows',
  'Red lights on the last coach',
  'Leaving the lights of Yonago',
  'The last cab on the curve',
];
const sleeper = [
  { name: 'Sunrise-Driver', title: 'Meeting the Sunrise · Driver', rows: hakubi, view: 1, sky: 0, metres: 2240 },
  {
    name: 'Sunrise-Outside',
    title: 'Windows in the dark · Outside',
    rows: hakubi.map(([id, cab, outside, , reverse], i) => [id, cab, outside, nightScenes[i], reverse]),
    view: 3,
    sky: 2,
    metres: 2240,
  },
];
// Follow the longer set on the same Hakubi curve in both directions.
// The late frames look for the second cab well after the short train
// would have passed. Both sides keep the same E233, sky and orbit.
const crossing = [
  [44, 76.95, 79.5, 'The last bend into Yonago', 'The first sleeping car'],
  [44, 78.69, 81.54, 'Rounding the curve', 'Upper and lower windows'],
  [44, 81.43, 83.17, 'Through the left window', 'On towards Tokyo'],
  [44, 19.3, 21.5, 'Leaving Yonago', 'Beyond the station lights', true],
  [44, 20.69, 22.96, 'Beside the blue truss', 'Passing the shops', true],
  [44, 23.43, 24.68, 'The last few coaches', 'On towards Izumo', true],
];
const sleeperSet = [1, 3].map((view) => ({
  name: view === 1 ? 'Hakubi-Driver' : 'Hakubi-Outside',
  title: view === 1 ? 'The Sunrise at Yonago · Driver' : 'Seven cars at night · Outside',
  rows: crossing.map(([id, cab, outside, day, night, back]) => [id, cab, outside, view === 1 ? day : night, back]),
  view,
  sky: view === 1 ? 0 : 2,
  metres: 2240,
}));

// Both trains have a raised cab. Use short rides on either side of
// Yokohama. Each camera visits its own four positions in reverse order
// on the way back, with the distance checked inside the game.
const raised = [
  ...roundTrip('GSE', 1600, 'Across the Tama and back', [
    [1, 24, 24, 'The curve between the houses'],
    [1, 37, 46.7, 'The Tokyo end of the crossing'],
    [1, 52.2, 53.7, 'Two tracks over the Tama'],
    [1, 75, 75, 'Along the Yokohama waterfront'],
  ]),
  ...roundTrip('VSE', 2240, 'Between the bay and the hill', [
    [5, 36.5, 36.5, 'The coast by the striped beacon'],
    [5, 47, 50.5, 'Vermilion trusses at Nebukawa'],
    [5, 61, 58.4, 'Under the hill beside the bridge'],
    [5, 77, 77, 'The fishing inlet on the Shizuoka side'],
  ]),
];
// The single track splits under the snow sheds. Approach the E6 from
// either end of the loop. The last two pictures look towards a subject
// from opposite sides, so each direction needs its own lookout point.
const akita = roundTrip('LSE', 2240, 'Under the snow sheds at Shidonai', [
  [10, 23, 25, 'Maples on the climb out of Morioka'],
  [10, 48, 51, 'Between tunnel and snow shed'],
  [10, 56, 64.75, 'A Komachi waits in the loop', [66.5, 56.7]],
  [10, 76, 81, 'Cedar grove and stone gate', [80, 75]],
]);
// Run these approaches with the same eleven cars and both cameras.
// The Outside view looks back along the line from ahead of the cab.
const approaches = [
  ...roundTrip('LSE', 2080, 'Across the approach lights at Narita', [
    [6, 59.75, 72, 'The striped approach lights', [70, 64]],
    [6, 64, 87, 'Beside the runway', [88.25, 74]],
    [6, 78, 96, 'An aircraft at the stand', [94, 80]],
  ], 'Narita'),
  ...roundTrip('LSE', 2240, 'Between the tunnels at Shin-Kobe', [
    [48, 26.7, 31, 'The Osaka side', [40, 33.6]],
    [48, 34, 40, 'Passing below Nunobiki', [45.4, 37]],
    [48, 38.3, 45.45, 'The western end of the station', [52.15, 48]],
  ], 'Nunobiki'),
];
const standard = [
  { name: 'E5-Windscreen', title: 'Past the window pillars', rows: pillars, view: 1, sky: 0, train: 'E5' },
  { name: 'E5-Driver', title: 'Longer tickets · Driver', rows: extended, view: 1, sky: 0, train: 'E5' },
  { name: 'E5-Outside', title: 'Longer tickets · Outside', rows: extended, view: 3, sky: 0, train: 'E5' },
  { name: 'Night-Driver', title: 'After dark', rows: nights, view: 1, sky: 2 },
  { name: 'Night-Outside', title: 'The return at night', rows: nights, view: 3, sky: 2, reverse: true },
  ...all,
  { name: 'Crossings-Driver', title: 'Six crossings from the cab', rows: roads, view: 1, sky: 0 },
  { name: 'Crossings-Outside', title: 'The return trip', rows: roads, view: 3, sky: 0, reverse: true },
];
// Keep both the front and side windows beside the boiler in the crop.
// A return from Kofu frames the cellar where the outward ride saw
// the portal. Describe each direction from its own side of the cab.
const steam = [
  ...roundTrip('D51', 2240, 'Through the pass to Kofu', [
    [4, 32, 35, 'The cutting on the climb', [59, 32, 'Back through the mountain']],
    [4, 78, 76, 'Brickwork above the vines', [71, 70, 'Below the cellar']],
    [4, 81.5, 87, 'The old railway beside the trellis', [84, 79, 'The other side of the vineyard']],
  ], 'Ohikage'),
  ...roundTrip('D51', 2240, 'Two gates at Lake Biwa', [
    [22, 34, 32, 'Out of the hill towards the lake', [26, 26, 'Into the hillside']],
    [22, 43, 57, 'A gate in the shallows', [53.5, 49.5, 'Shrine steps beside the line']],
    [22, 53.5, 68, 'Sails beyond the fishing stakes', [58, 42, 'Facing the shore gate']],
  ], 'Shirahige'),
  ...roundTrip('D51', 1600, 'The terraces below Obasute', [
    [24, 33, 38, 'Light at the end of the bore', [33, 38, 'Back into the pass']],
    [24, 57.5, 66, 'The blue and white local', [57.5, 61.5, 'Rice drying over timber racks']],
    [24, 61.5, 69, 'The hillside platform', [69, 69, 'A view across the terraces']],
  ], 'Obasute'),
  ...roundTrip('D51', 2240, 'From the canal to the Chikugo', [
    [37, 15.5, 21.25, 'The city gives way to fields', [21, 15, 'Paddies on the edge of town']],
    [37, 21, 27.4, 'Three wheels lift water', [42, 34, 'Beside the lifting span']],
    [37, 38, 54, 'The river crossing', [54, 38, 'Steel towers across the fields']],
  ], 'Asakura'),
];

// Follow the same four short tickets beside the boiler and from the E233.
// The percentages in each return tuple are still measured from end A.
const fields = [
  ...roundTrip('D51', 2880, 'Over the hills to Aomori', [
    [11, 34, 34, 'Timber in the pass', [44, 40, 'The harbour market']],
    [11, 73, 74, 'Out of the second tunnel', [78, 74, 'Between the apple trees']],
    [11, 77, 81, 'The six posts of Sannai', [82, 79, 'Crates at the packing shed']],
  ], 'Sannai'),
  ...roundTrip('D51', 1600, 'Across the Tonami Plain', [
    [20, 29, 37, 'Above the river', [34, 30, 'The river on the way back']],
    [20, 35, 46, 'The first rows of flowers', [49, 41, 'Between bands of tulips']],
    [20, 42, 52, 'By the park footbridge', [85, 70, 'The gates at Kanazawa']],
  ], 'Tonami'),
  ...roundTrip('D51', 2880, 'Across Lake Hamana', [
    [26, 37, 41, 'Where the farmland ends', [38, 36, 'The rafts by the shore']],
    [26, 43, 54, 'The gate at Bentenjima', [49, 43, 'Hibiscus crosses the bay']],
    [26, 51, 56, 'Beyond the road bridge', [58, 51, 'The first fishing stakes']],
  ], 'Hibiscus'),
  ...roundTrip('D51', 1600, 'From Hineno into the orchards', [
    [31, 31, 39, 'Local trains at the depot', [38.5, 31, 'The airport line at Hineno']],
    [31, 61, 69, 'Between the blue girders', [63, 63, 'The truss below the hill']],
    [31, 77.5, 87, 'Crates above the trees', [76, 72, 'Past the terraces']],
  ], 'Monorack'),
  ...roundTrip('E233', 2880, 'Both sides of the orchard', [
    [11, 72, 77, 'Beyond the portal', [74, 72, 'The return to the portal']],
    [11, 74, 82, 'Posts and thatched roofs', [80, 75, 'Across the Jomon clearing']],
    [11, 79, 83, 'The harvest pickup', [82, 78, 'Two rows of harvest boxes']],
  ], 'Orchard'),
  ...roundTrip('E233', 1600, 'From Toyama to the drum gate', [
    [20, 28, 46, 'At the edge of the park', [34, 28, 'Across the river to Toyama']],
    [20, 39, 57, 'The turn through the fields', [54, 41, 'The steps above the tulips']],
    [20, 65, 90, 'Arriving at the drum gate', [94, 70, 'By the glass canopy']],
  ], 'Tulips'),
  ...roundTrip('E233', 2880, 'Two sides of the lake', [
    [26, 16, 21, 'The long rows of tea', [50, 43, 'Two decks on the lake']],
    [26, 43, 54, 'The boat and the gate', [53, 46, 'The red gate at Bentenjima']],
    [26, 71, 84, 'Alongside the car carrier', [82, 64, 'Leaving the car terminal']],
  ], 'Inlet'),
  ...roundTrip('E233', 1600, 'Through the Izumi hills', [
    [31, 24, 36, 'The branch to the airport', [39, 35, 'Beside the local trains']],
    [31, 63, 73, 'Across the river', [73, 63, 'Down to the blue bridge']],
    [31, 77.5, 87, 'Along the orange groves', [86, 72, 'Crates above the embankment']],
  ], 'Citrus'),
];

// From Yokohama the Saphir heads for the Sagami coast. On the C11
// the orchard rack comes alongside the open window on the left.
const bays = [
  ...roundTrip('E261', 2240, 'Between the cliffs and Sagami Bay', [
    [5, 32, 41, 'The shore below the hills', [36, 31, 'Around the headland']],
    [5, 46, 51, 'The red span at Nebukawa', [62, 53, 'Where the tunnel meets the bridge']],
    [5, 73.04, 81.4, 'Two pink shrimp over the street at Yui', [81, 75, 'Past the fish market on the way back']],
  ], 'Saphir'),
  ...roundTrip('C11', 1600, 'The little engine in the orange trees', [
    [31, 40, 35, 'The approach to the pass', [40.62, 33, 'The airport line rises']],
    [31, 61, 61, 'Over the river towards the groves', [57, 63, 'Between the bridge and the crossing']],
    [31, 77.63, 77.63, 'Alongside the orchard carrier', [73, 73, 'Back through the orange groves']],
  ], 'Mikan'),
];

// The left side window matters on all three return approaches.
const ridges = [
  ...roundTrip('E233', 2240, 'Two railways at Usui Pass', [
    [18, 8.4, 17.5, 'On the incline at Maruyama', [21.4, 9, 'The trolley below the brick halls']],
    [18, 11, 19, 'Past the old substation', [24, 11, 'The machinery hall beneath the arches']],
    [18, 17, 30, 'The arches before the tunnel', [32, 20, 'Under the old railway']],
  ], 'Maruyama'),
  ...roundTrip('E233', 2880, 'The sea road at Oyashirazu', [
    [19, 39.49, 45, 'A blue coach at the tunnel mouth', [44, 39, 'The blue coach on the way back']],
    [19, 42, 49, 'The highway curves out over the sea', [47.9, 43, 'An orange coach beside the train']],
    [19, 65, 76, 'Red stays across the Kurobe', [82, 72, 'Across the Kurobe from Toyama']],
  ], 'Oyashirazu'),
  ...roundTrip('E233', 2880, 'The post town above the Narai River', [
    [25, 16, 22, 'The street beneath the eaves', [22, 16, 'A gate at the end of the street']],
    [25, 20, 28, 'The timber arch and the post town', [29.9, 20, 'Through the tunnel to Kiso no Ohashi']],
    [25, 44, 60, 'The river below the bend', [52, 52, 'Granite and the Kiso rapids']],
  ], 'Narai'),
];

// The five short rides on the 59-train builds. Show the whole window
// and the instruments so a pillar or a steam boiler stays in view.
const fiveLines = [
  [1, 'E233', 1280, [51.6, 53.7, 'Two trains over the Tama'], [16, 46, 'The wheel beside the water']],
  [3, '103', 1600, [64, 84.5, 'The suspended monorail'], [44, 53, 'The canal beside the cranes']],
  [4, 'E001', 2240, [61, 80, 'The cellar above the vines'], [37, 29, 'The old and new tunnel mouths']],
  [41, '285', 2400, [41, 57, 'Iwakuro and Nabeshima'], [45, 64, 'From the lighthouse to the village']],
  [50, 'C11', 2560, [38, 62, 'Cranes on the Senmo Line'], [27.1, 30, 'Following the river through the marsh']],
];
// Each of the next six cabs has a different ticket length. Keep the
// control on the same formation, even for the two coupled Max units.
// Driver always faces straight ahead. In Outside the optional fourth
// entry is the usual orbit drag (yaw, pitch), identical on both builds.
const sixLines = [
  [4, 'E353', 3520,
    [61.45, 71.34, 'The cellar beyond the cutting', [0.28, 0.018]],
    [43.3, 38.41, 'Leaving the vines for the pass', [0.08, 0.018]]],
  [8, '400L', 5280,
    [30, 38.34, 'Red silo caps on the Nasu plateau', [0.22, 0.026]],
    [61.34, 67.62, 'The dairy curve']],
  [17, 'Max16', 5120,
    [43.28, 49.05, 'Two cabins above the line', [-0.42, 0.073]],
    [49.85, 55.08, 'The ridge above Yuzawa', [0.64, 0.086]]],
  [31, 'Paleo', 1760,
    [61.86, 84.65, 'From the blue bridge to the grove', [-0.05, 0.033]],
    [62.88, 74.25, 'Passing the airport branch', [0.28, 0.04]]],
  [34, 'RailStar', 7360,
    [53.65, 58.6, 'Red slipway at Onomichi', [0.333, 0.074]],
    [39.1, 44.87, 'Shipyards below the hills', [-0.21, 0.04]]],
  [40, '885', 3040,
    [71, 79.44, 'Rising steam at Beppu', [0.28, 0.018]],
    [20.85, 31.05, 'Back past the bathhouse', [0.166, 0.046]]],
];
function wholeCabs(lines, prefix, title, series) {
  return [false, true].flatMap((reverse) =>
    [1, 3].map((view) => {
      const camera = view === 1 ? 'Driver' : 'Outside';
      return {
        name: prefix + (reverse ? 'Returning-' : 'Outbound-') + camera,
        title: (reverse ? 'Coming back' : title) + ' · ' + camera,
        train: series,
        view,
        sky: 0,
        reverse,
        rows: lines.map(([id, train, metres, out, back]) => {
          const [cab, outside, label, orbit] = reverse ? back : out;
          const look = view === 3 ? orbit : undefined;
          return [id, cab, outside, train + ' · ' + label, reverse, { train, metres, look }];
        }),
      };
    }),
  );
}
const fiveTrains = wholeCabs(fiveLines, '', 'Five short rides', 'Five trains');
const sixTrains = wholeCabs(sixLines, 'Six-', 'From the vines to the springs', 'Six trains');

// On the outward ticket, the flag is on the right and the cranes on
// the left. Watch the same platform change sides on the evening train.
// Read down each sheet to move along the platform in five different cabs.
const kayanuma = [
  ['Marsh', 0, false, [
    ['E233', 63, 64.6, 'Steps at the near end of the platform', 'The first birds beside the train'],
    ['323', 63.5, 65.3, 'The waiting room through the middle pane', 'A yellow flag beside the door'],
    ['KiHa40', 64.45, 65.7, 'The doors in the side window', 'A crane stretches its wings'],
    ['G1140', 64.64, 66.3, 'Passing the flag', 'The steps at the far end'],
    ['C11', 64.82, 67.1, 'Wings beside the boiler', 'Leaving the flock behind'],
  ]],
  ['MarshReturn', 1, true, [
    ['E233', 32.7, 34.6, 'The station comes up on the left', 'The first lamp on the way back'],
    ['G1140', 33.35, 35.3, 'The flock beside the rails', 'Under the gable'],
    ['KiHa40', 33.8, 35.7, 'Looking past the yellow flag', 'The log walls in the evening light'],
    ['OM400', 34.3, 36.3, 'The cranes in the right window', 'Steps down into the snow'],
    ['C11', 34.8, 37.1, 'The cabin slips past the side window', 'Back into the marsh'],
  ]],
].flatMap(([name, sky, reverse, stops]) =>
  [1, 3].map((view) => {
    const camera = view === 1 ? 'Driver' : 'Outside';
    return {
      name: name + '-' + camera,
      title: (reverse ? 'Back past Kayanuma' : 'Cranes at Kayanuma') + ' · ' + camera,
      train: 'Five trains',
      view,
      sky,
      reverse,
      rows: stops.map(([train, cab, outside, insideLabel, outsideLabel]) =>
        [50, cab, outside, train + ' · ' + (view === 1 ? insideLabel : outsideLabel), reverse, { train, metres: 2560 }],
      ),
    };
  }),
);

// Stay with one E233 for the whole Sanyo ride. Each percentage is
// measured from the boarding platform. The Outside camera looks back.
const miyajima = [
  ['Miyajima', 0, false, [
    [12.4, 27.7, 'Ferry at the side, gate ahead', 'The boat beyond the six pillars'],
    [18.8, 40, 'The gate fills the side window', 'Looking back through the portal'],
    [29, 65, 'A rocky cove before the tunnel', 'A freighter off the second bay'],
    [61, 72, 'Alongside the works', 'The white frames at Kanmon'],
    [82, 90, 'Kokura through the tunnel mouth', 'Containers beside the platform approach'],
  ]],
  ['MiyajimaReturn', 1, true, [
    [5, 15.5, 'Out of Kokura towards Kanmon', 'Looking back at the harbour crane'],
    [27, 30, 'Daylight through the ribs', 'The train clears the portal'],
    [42, 42, 'A freighter off the headland', 'The works behind the train'],
    [71.9, 61, 'Spot the ferry between the pillars', 'Under the hill before Miyajima'],
    [76.4, 86.7, 'From the gate to the car ferry', 'The gate and shrine at sunset'],
  ]],
].flatMap(([name, sky, reverse, stops]) =>
  [1, 3].map((view) => ({
    name: name + (view === 1 ? '-Driver' : '-Outside'),
    title: (reverse ? 'Back to Hiroshima' : 'Miyajima to Kanmon') + (view === 1 ? ' · Driver' : ' · Outside'),
    train: 'E233',
    metres: 2880,
    view,
    sky,
    reverse,
    rows: stops.map(([cab, outside, front, back]) => [35, cab, outside, view === 1 ? front : back]),
  })),
);

// Turn to the left in Driver and orbit the car in Outside. Pass the
// same two drag offsets to each build and leave both frames uncropped.
const trams = [1, 3].map((view) => {
  const camera = view === 1 ? 'Driver' : 'Outside';
  const ticket = (pitch) => ({
    train: 'E233',
    metres: 2880,
    look: view === 1 ? [0.67, 0.076] : [-1.402, pitch],
  });
  return {
    name: 'Trams-' + camera,
    title: 'Trams by the station · ' + camera,
    view,
    sky: 0,
    rows: [
      [35, 2.22, 3.89, 'Three sections on the upper deck', false, ticket(0.003)],
      [19, 2.22, 3.89, 'Purple doors at street level', true, ticket(-0.132)],
    ],
  };
});

// Compare the closest heading profiles at the sample where they differ
// most. The first two rows cover all current ticket lengths. The next two
// use just the E233. The last two E233 tickets match exactly in length.
const angles = [1, 3].map((view) => {
  const camera = view === 1 ? 'Driver' : 'Outside';
  return {
    name: 'Turns-' + camera,
    title: 'Reading the curves · ' + camera,
    train: 'E233 and M250',
    view,
    sky: 0,
    rows: [
      [17, 'E233', 2880, false, 80],
      [12, 'M250', 2720, false, 80],
      [41, 'E233', 2240, false, 20],
      [17, 'E233', 2880, true, 20],
      [20, 'E233', 1600, false, 45],
      [28, 'E233', 1600, false, 45],
    ].map(([id, train, metres, reverse, percent]) => [
      id, percent, percent, train + ' · ' + (metres / 1000).toFixed(2) + ' km', reverse, { train, metres },
    ]),
  };
});

let sheets = chuoOnly ? chuo : standard;
if (process.env.FLEET === '1') sheets = [...chuo, ...sleeper];
if (process.env.HAKUBI === '1') sheets = sleeperSet;
if (process.env.OBSERVATION === '1') sheets = raised;
if (process.env.OBSERVATION === 'LSE') sheets = [...akita, ...approaches];
if (process.env.STEAM === '1') sheets = steam;
if (process.env.FIELDS === '1') sheets = fields;
if (process.env.BAYS === '1') sheets = bays;
if (process.env.RIDGES === '1') sheets = ridges;
if (process.env.FIVE_TRAINS === '1') sheets = fiveTrains;
if (process.env.SIX_TRAINS === '1') sheets = sixTrains;
if (process.env.KAYANUMA === '1') sheets = kayanuma;
if (process.env.MIYAJIMA === '1') sheets = miyajima;
if (process.env.TRAMS === '1') sheets = trams;
if (process.env.TURNS === '1') sheets = angles;
const file = (sheet, side, index) => FRAMES + '/' + sheet.name + '-' + index + '-' + side + '.jpg';
await matchedRides(
  sheets.flatMap((sheet) =>
    sheet.rows.map(([id, cab, outside, , reverse = sheet.reverse, ticket = sheet], i) => ({
      id,
      view: sheet.view,
      sky: sheet.sky,
      reverse: !!reverse,
      train: ticket.train,
      metres: ticket.metres,
      look: ticket.look,
      percent: sheet.view === 1 ? cab : outside,
      file: (side) => file(sheet, side, i),
    })),
  ),
);

// A shorter sheet for the PR opening. Use the same stored frames as the
// six regional sheets, with no second exposure or change to the crop.
if (sheets === standard) {
  for (const view of [1, 3]) {
    const rows = [1, 3, 4, 41, 50].map((id) => daytime[id]);
    const name = view === 1 ? 'Driver' : 'Outside';
    sheets.push({ name, title: 'Five rides · ' + name, view, sky: 0, rows, sampler: true });
  }
}

const browser = await launch(chromium);
try {
  const page = await browser.newPage();
  for (const sheet of sheets) {
    const cards = [];
    for (const [i, [id, cab, outside, caption, reverse = sheet.reverse]] of sheet.rows.entries()) {
      const { a, b } = routes[id];
      const source = sheet.sampler
        ? all.find((s) => s.view === sheet.view && s.rows.includes(daytime[id]))
        : sheet;
      const index = sheet.sampler ? source.rows.indexOf(daytime[id]) : i;
      const files = await Promise.all(sides.map((s) => readFile(file(source, s, index), 'base64')));
      cards.push({
        line: reverse ? b + ' → ' + a : a + ' → ' + b,
        caption,
        files,
        percent: sheet.view === 1 ? cab : outside,
      });
    }
    const base64 = await page.evaluate(comparisonSheet, {
      cards,
      train: sheet.train === 'Chuo' ? 'E233-0 Chuo Rapid' : sheet.train ?? 'E233',
      title: sheet.title,
      wholeFrame: [fiveTrains, sixTrains, kayanuma, miyajima, trams, sleeperSet, angles].includes(sheets),
      wideCab: (sheets === fields || sheets === ridges) && sheet.train === 'E233',
      view: sheet.view,
      light: ['Day', 'Sunset', 'Night'][sheet.sky ?? 0],
    });
    await writeFile(OUT + '/' + sheet.name + '.webp', Buffer.from(base64, 'base64'));
    console.log(sheet.name, cards.length, 'matched pairs');
  }
} finally {
  await browser.close();
}
