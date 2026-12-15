// Test and photography data. Each row in moments describes the original
// E233 approach. A tall pillar, hood or boiler can block that same view
// in a different cab, particularly through the portrait windscreen.
import { routes } from './routes.js';
import { distanceOf } from './rides.js';
import { shortProfile } from './route-profile.js';
import { moments } from './route-sights.mjs';

// A train that covers more ground on a short ticket sees each
// landmark from a different percentage. Keep the physical viewing
// distance to the next matching site. Sections retain their progress.
// Some long approaches frame a better view closer to the landmark.
function checkpoint(id, keys, reverse, original, length) {
  const starter = Math.round(distanceOf(id) * 1000);
  if (length <= starter) return original;
  const { scenery, profile } = shortProfile(routes[id], length / 1000, reverse);
  if (keys === scenery.meet?.code && scenery.meet.waiting) return (100 * (scenery.meet.at - 126)) / length;
  if (keys === 'seikan') {
    // The conduits begin at a whole-cell boundary inside the entrance.
    return (100 * (160 * profile.findIndex((cell) => cell[2] === 2) - 26)) / length;
  }
  const ahead = scenery.sights
    .filter(({ kind }) => keys.split(' ').includes(kind))
    .map(({ at }) => (reverse ? length - at : at))
    .filter((at) => at > (original * length) / 100);
  if (!ahead.length) return original;
  const site = Math.min(...ahead);
  const standard = (site / length - original / 100) * starter;
  const distances = {
    cosmo: [238, 246],
    appleBarn: [109, 109],
    topiary: [112, 173],
    switchback: [181, 53],
    airportSpur: [132, 192],
    cave: [179, 202],
    // Catch the lower drop across the platform before the N700S
    // windscreen pillar crosses it on the return through Shin-Kobe.
    falls: [314, 240],
    flock: [50, 50],
  };
  const distance = distances[keys]?.[Number(reverse)] ?? standard;
  return (100 * (site - distance)) / length;
}

// A number shifts the original viewing position by that many metres.
// An array chooses a subject and a distance in front of it. The optional
// third value gives a percentage from A inside a district or selects a
// particular occurrence of a repeated landmark. A passing service has
// its own meeting point measured from the boarding end of the ticket.
const steam = {
  outbound: {
    2: ['E5', 25],
    4: ['ohikage', 158],
    6: ['apron', 210],
    7: ['brickStation', 317],
    8: ['dairy', 172, 42],
    9: ['carpStreamers', 153, 66],
    11: ['sannai', 162],
    14: ['KiHa40', 22],
    15: ['farmPond', 81],
    16: ['horses', 175, 70],
    20: ['tulipTower', 214],
    28: ['casks', 247],
    29: ['granite', 248],
    31: ['mikanRail', 160],
    34: ['containerCrane', 180],
    36: ['coal', 262],
    37: ['waterwheels', 180],
    38: ['kagoPalms', 174],
    40: ['springs', 140, 71],
    42: ['tadotsu', 240, 19],
    43: ['carpStreamers', 178],
    44: ['conveyor', 175],
    48: ['N700S', 24],
  },
  returning: {
    0: ['N700S', 22],
    1: ['E233', 16],
    3: ['gantry', 185],
    6: ['jet', 311],
    10: ['redArch', 182],
    11: ['fishMarket', 164],
    13: ['pineRock', 202, 28],
    22: ['shirahige', 142],
    24: ['hasagake', 53],
    26: ['lakeCruise', 326],
    31: ['airportSpur', 138],
    32: ['containerCrane', 190],
    33: ['whiteHeron', 181],
    41: ['iwakuro', 276],
    45: ['windTurbines', 295],
    50: 9,
  },
};

const hinotori = {
  outbound: {
    0: ['N700S', 28],
    24: -60,
    33: ['whiteHeron', 221],
    35: 80,
    41: ['iwakuro', 251],
  },
  returning: {
    4: ['vineyard', 110, 67.5],
    11: ['fishMarket', 202],
    14: ['KiHa40', 27],
    28: ['EF210', 39],
    29: -80,
    38: -180,
    47: ['700', 26],
    48: ['N700S', 35],
  },
};

// On these engines the moving citrus crates pass the side window
// just after leaving the windscreen. Portrait keeps the forward view.
const sideWindow = {
  ...steam.outbound,
  31: (device) => (device === 'desktop' ? ['mikanRail', 38] : steam.outbound[31]),
};
const c11Cab = {
  outbound: sideWindow,
  returning: { ...steam.returning, 45: ['windTurbines', 309], 48: 50, 50: 25 },
};
const c57Cab = { outbound: sideWindow, returning: { ...steam.returning, 48: 50 } };
const gunma = {
  outbound: { ...steam.outbound, 31: ['mikanRail', 164], 47: -50 },
  returning: { ...steam.returning, 6: ['jet', 309], 35: ['seaCrane', 159] },
};

const cabs = {
  D51: steam,
  C62: steam,
  C11: c11Cab,
  C57: c57Cab,
  C58: c11Cab,
  8620: c57Cab,
  9600: c11Cab,
  Gunma: gunma,
  E261: { outbound: { 5: ['sakuraArch', 100] }, returning: { 5: ['sakuraArch', 130] } },
  K80000: hinotori,
  '001': {
    outbound: { 33: ['whiteHeron', 216], 41: ['iwakuro', 241] },
    returning: { 14: 50, 48: ['N700S', 38] },
  },
  AE: { outbound: { 33: ['whiteHeron', 215] }, returning: { 28: ['EF210', 35], 42: 50 } },
  E926: { returning: { 14: 60, 24: -10 } },
};

export function viewpoint(train, id, reverse, length, device = 'desktop') {
  const [, out, first, last, back = out] = moments[id];
  const entry = cabs[train]?.[reverse ? 'returning' : 'outbound']?.[id];
  const rule = typeof entry === 'function' ? entry(device) : entry;
  const metres = Math.max(length, Math.round(distanceOf(id) * 1000));
  if (Array.isArray(rule)) {
    const [keys, distance, percent] = rule;
    const { scenery } = shortProfile(routes[id], metres / 1000, reverse);
    const site = percent ? (metres * percent) / 100 : scenery.sights.find((s) => s.kind === keys)?.at;
    const ahead = scenery.meet?.code === keys ? scenery.meet.at : reverse ? metres - site : site;
    if (!Number.isFinite(ahead)) throw Error('Missing ' + keys + ' on route ' + id);
    return { keys, percent: +((100 * (ahead - distance)) / metres).toFixed(2) };
  }
  const keys = reverse ? back : out;
  const point = checkpoint(id, keys, reverse, reverse ? last : first, length);
  return { keys, percent: +(point + (100 * (rule ?? 0)) / metres).toFixed(2) };
}
