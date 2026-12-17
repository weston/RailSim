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
  if (keys === 'vermilion') {
    // On the longer Tokaido tickets 42% can still be inside the
    // tunnel. Wait for the red lattice to fill the windscreen.
    const { sections } = scenery;
    const entry = reverse ? length - 160 * (sections.lastIndexOf(keys) + 1) : 160 * sections.indexOf(keys);
    return Math.max(original, (100 * (entry + 8)) / length);
  }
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

const cabWindow = (wide, portrait) => (device) => (device === 'phone' ? portrait : wide);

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
    // Take the bend by the white fence where both horses fit in the
    // side window. In portrait the rest of the herd is straight ahead.
    16: ['horses', 215, 70],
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
    // On the way north, look through the front glass in portrait,
    // then catch the nearest pair in the side window on desktop.
    50: cabWindow(['feedingGround', 40, 65], ['feedingGround', 70, 65]),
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
    // On the Senmo return the flock crosses above the boiler, but the
    // log walls and yellow flag fit between the pillar and the wiper.
    50: ['kayanuma', 40],
  },
};

const hinotori = {
  outbound: {
    0: ['N700S', 28],
    24: -60,
    33: ['whiteHeron', 221],
    41: ['iwakuro', 251],
  },
  returning: {
    4: ['vineyard', 110, 67.5],
    11: ['fishMarket', 202],
    14: ['KiHa40', 27],
    28: ['EF210', 39],
    29: -80,
    34: ['containerCrane', 143],
    38: -180,
    40: 80,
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
  returning: { ...steam.returning, 45: ['windTurbines', 309], 48: 50 },
};
const c57Cab = { outbound: sideWindow, returning: { ...steam.returning, 48: 50 } };
const gunma = {
  outbound: { ...steam.outbound, 31: ['mikanRail', 154], 47: ['700', 30] },
  // Catch the beam train before the left pillar covers its nose.
  returning: { ...steam.returning, 6: ['jet', 287], 48: 50, 49: -40 },
};

// The 103 has a deep instrument case below a narrow windscreen. A
// nearby sight can fill the side window after it leaves the front one.
// Only the wider view can use that later point on the approach.
const yamanote103 = {
  outbound: {
    1: ['E233', 16],
    11: cabWindow(110, 30),
    33: cabWindow(['whiteHeron', 144], ['whiteHeron', 188]),
    41: cabWindow(['iwakuro', 136], ['iwakuro', 154]),
    50: cabWindow(['kayanuma', 45], ['kayanuma', 65]),
  },
  returning: {
    2: cabWindow(115, 25),
    4: ['vineyard', 145, 67.5],
    8: -5,
    11: cabWindow(90, 0),
    14: ['KiHa40', 18],
    24: cabWindow(85, 50),
    29: cabWindow(-60, -20),
    31: cabWindow(90, 20),
    38: ['kagoPalms', 152],
    40: cabWindow(0, 126),
    41: 65,
    45: 60,
    47: ['700', 20],
    48: ['N700S', 20],
    50: cabWindow(['feedingGround', 25, 65], ['feedingGround', 85, 65]),
  },
};

// From the 0 and 200 series, the terraces are visible for longer
// than the shunting train against the centre pillar at Obasute.
// In both these cabs the same pillar can merge with a post on
// Seto Ohashi. Wait for the lantern room to clear them on the right.
const classic = {
  outbound: { 15: 150 },
  returning: { 0: 150, 6: cabWindow(80, 40), 24: ['hasagake', 60] },
};

// Wait for a gap between two steel posts before looking for the light.
// The cab overhang changes which gap works in the Seto Ohashi truss.
const lighthouse = { 41: ['nabeshima', 146] };
const closeLight = { 41: ['nabeshima', 136] };

// In the long green cabs the left wiper sits over the light. Look
// right to the village going out and right to the light coming back.
const hayabusa = {
  outbound: { 41: cabWindow(['iwakuro', 100], ['iwakuro', 230]) },
  returning: { 41: cabWindow(['nabeshima', 86], ['nabeshima', 136]) },
};

// At Kayanuma the two dancing cranes face the log station, 65% of
// the way from Kushiro. Measure the birds alone from 65 metres away.
const feedingGround = ['feedingGround', 65, 65];

// The six-car Ginza sets have the same front window. The two smaller
// panes show the Iwakuro houses on the right between the steel posts.
const ginza = {
  outbound: {
    31: cabWindow(70, -20),
    33: ['whiteHeron', 205],
    41: cabWindow(['iwakuro', 139], ['iwakuro', 189]),
    44: cabWindow(70, 15),
    45: cabWindow(30, -20),
    // The tablet frame cuts the feeding area in two. Watch the
    // first flock cross the front glass before the station instead.
    50: (device) => {
      if (device === 'ipad') return ['flock', 56];
      return ['feedingGround', device === 'phone' ? 60 : 20, 65];
    },
  },
  returning: {
    4: 40,
    14: ['KiHa40', 25],
    24: ['hasagake', 49],
    31: cabWindow(90, 20),
    32: 120,
    38: -45,
    40: 80,
    41: 80,
    45: 60,
    48: ['N700S', 32],
    50: cabWindow(feedingGround, ['feedingGround', 80, 65]),
  },
};

// Wait for the local at Obasute or the airport train at Hineno to
// come alongside the cab. Portrait needs the earlier view through
// the centre pane. On the bridge look for the gap between two braces.
const tokaidoCab = {
  outbound: { 31: cabWindow(60, 20), 41: -15 },
  returning: {
    4: cabWindow(70, 40),
    14: cabWindow(110, 0),
    24: cabWindow(80, 40),
    31: cabWindow(70, 30),
    // Through the narrower portrait windscreen the chairs are
    // still below the roofline when the dunes first come into view.
    45: cabWindow(60, -145),
    48: 80,
  },
};
const chuoCab = {
  outbound: { ...tokaidoCab.outbound, 31: cabWindow(50, -30) },
  returning: { ...tokaidoCab.returning, 24: cabWindow(40, -10), 31: cabWindow(80, 30) },
};

// Through the low observation windows, follow the rows of harvested
// rice along the switchback on the way down to Matsumoto.
const odakyu = { returning: { 24: ['hasagake', 65] } };

// For the fleet guide, take the picture a little way into the
// approach so that a distant object such as the ropeway or the vine
// bridge fills more of the glass. Shifts are measured in metres.
// Cab-specific positions below replace the whole adjustment.
const closer = {
  outbound: { appleBarn: 40, ropeway: 40, bentenjima: 60 },
  returning: {
    dairySilos: 40,
    otonrui: 60,
    ropeway: 40,
    waterGate: 60,
    bentenjima: 60,
    vineWalk: 60,
    hoist: 60,
    falls: 40,
    beamTrain: 60,
  },
};

// The bear fills the E4's left pane a little earlier in portrait.
const maxCab = { outbound: closeLight, returning: { 14: cabWindow(71, 42) } };

const cabs = {
  0: {
    outbound: { ...classic.outbound, 14: cabWindow(80, 40), 31: cabWindow(75, -95), 41: 80, 44: cabWindow(70, 35) },
    returning: { ...classic.returning, 41: 60 },
  },
  87: { outbound: closeLight },
  103: yamanote103,
  200: {
    outbound: {
      ...classic.outbound,
      14: cabWindow(80, -55),
      31: cabWindow(['mikanRail', 105], ['mikanRail', 175]),
      41: 40,
    },
    returning: { ...classic.returning, 1: 100, 41: 80 },
  },
  201: {
    outbound: {
      // The sunblind cuts off the pagoda. The opposing train fills
      // the open part of the windscreen on the bridge in both directions.
      0: ['N700S', 16],
      1: ['E233', 23],
      // The blind masks the lifting gear. Look for the boat with the
      // orange funnel through the low opening below the blind.
      3: ['barge', 130],
      6: ['apron', 157],
      15: 90,
      16: ['horses', 190, 70],
      17: ['shed', 106],
      18: cabWindow(['brickArches', 88], ['brickArches', 158]),
      32: ['portTower', 210],
      41: 60,
      45: ['windTurbines', 239],
      48: ['N700S', 15],
      50: feedingGround,
    },
    returning: {
      0: ['N700S', 16],
      1: ['E233', 26],
      3: ['barge', 130],
      6: cabWindow(['apron', 29], ['apron', 70]),
      14: 60,
      17: ['shed', 110],
      23: ['uzumi', 148],
      24: ['hasagake', 52],
      31: cabWindow(100, 40),
      // Frame the red gate inside the mouth of the tunnel.
      39: ['romon', 260],
      41: 80,
      // Just clear of the truss, the first crate fills the side window.
      45: ['pearStand', 40],
      48: ['N700S', 30],
      49: ['800', 27],
      50: feedingGround,
    },
  },
  205: {
    outbound: { 41: -5 },
    returning: {
      14: 40,
      24: ['hasagake', 53],
      31: ['mikanRail', 114],
      48: ['N700S', 26],
      50: feedingGround,
    },
  },
  285: { returning: { 34: 150 } },
  300: { returning: { 33: 100 } },
  323: {
    outbound: {
      6: ['apron', 167],
      14: -75,
      15: 140,
      31: ['mikanRail', 175],
      37: -80,
      44: ['conveyor', 167],
      48: cabWindow(135, 70),
      50: feedingGround,
    },
    returning: {
      // The low blind clips the pagoda. On the bridge the oncoming
      // N700S stays inside the opening between the blind and wiper.
      0: ['N700S', 26],
      1: ['E233', 40],
      4: cabWindow(0, 54),
      6: 35,
      11: cabWindow(100, 40),
      22: -20,
      24: ['hasagake', 82],
      26: -20,
      32: 150,
      41: cabWindow(['iwakuro', 175], ['iwakuro', 283]),
      45: ['windTurbines', 303],
      49: cabWindow(['800', 20], ['800', 40]),
      50: feedingGround,
    },
  },
  500: { outbound: { 41: 40 }, returning: { 41: 40 } },
  '500W': { outbound: { 41: 60 }, returning: { 41: 80 } },
  700: { outbound: lighthouse },
  RailStar: { outbound: lighthouse },
  923: { outbound: lighthouse },
  E7: {
    outbound: { 33: ['whiteHeron', 224], 41: ['iwakuro', 210] },
    returning: {
      14: cabWindow(60, 47),
      24: cabWindow(['hasagake', 48], ['hasagake', 88]),
      29: cabWindow(-5, -25),
      31: cabWindow(['mikanRail', 126], ['mikanRail', 166]),
      48: ['N700S', 38],
    },
  },
  E3: { outbound: lighthouse, returning: { 48: ['falls', 198] } },
  // The two wipers meet the white bridge posts on the left.
  // On the right the red roofs stay visible into the side window.
  '400L': {
    outbound: { 41: cabWindow(['iwakuro', 110], ['iwakuro', 250]) },
    returning: { 48: ['falls', 198] },
  },
  E235: { returning: { 4: cabWindow(0, 54), 45: cabWindow(0, -145) } },
  // The Azusa cab has a wide pillar on the left. Wait for the barrels
  // to enter the front window and catch Himeji before its roof is cut off.
  E353: { outbound: { 33: ['whiteHeron', 262] }, returning: { 28: 220 } },
  885: { outbound: { 33: ['whiteHeron', 257] }, returning: { 28: 234, 42: 134 } },
  // On the airport express the bridge uprights hide the light. From
  // the other window the houses clear the steelwork in both layouts.
  E259: {
    outbound: { 41: cabWindow(['iwakuro', 145], ['iwakuro', 198]) },
    returning: { 4: 62 },
  },
  E1: { outbound: { 41: cabWindow(['iwakuro', 154], ['iwakuro', 233]) } },
  E4: maxCab,
  Max16: maxCab,
  E5: hayabusa,
  H5: hayabusa,
  E6: { outbound: { 41: ['nabeshima', 168] } },
  // The narrow E2 windscreen crops the rim of the wheel at Yokohama.
  // Look through the centre of the glass for the E233 on the Tama.
  E2: { outbound: { ...closeLight, 1: ['E233', 32] }, returning: { 33: cabWindow(-31, 30), 50: feedingGround } },
  E8: { outbound: closeLight, returning: { 33: 80, 48: ['falls', 216] } },
  LSE: {
    outbound: { 48: 108 },
    returning: { ...odakyu.returning, 11: cabWindow(100, 60), 41: ['nabeshima', 104] },
  },
  DD51: {
    // The exhaust stack can hide the lift chairs near the dunes.
    // The wind turbines stand clear of it above the rows of pears.
    outbound: { ...lighthouse, 44: ['conveyor', 155] },
    returning: {
      22: 0,
      24: ['hasagake', 50],
      41: ['iwakuro', 219],
      45: ['windTurbines', 300],
    },
  },
  G1000: ginza,
  OM400: {
    outbound: {
      0: 105,
      1: ['E233', 24],
      6: ['apron', 170],
      31: -15,
      33: ['whiteHeron', 217],
      41: cabWindow(['iwakuro', 119], ['iwakuro', 189]),
      50: feedingGround,
    },
    returning: {
      1: 80,
      2: 30,
      4: ['vineyard', 141, 67.5],
      8: ['dairy', 166, 45],
      14: 85,
      15: 95,
      23: 100,
      24: ['hasagake', 60],
      28: cabWindow(145, 65),
      31: 30,
      45: cabWindow(['pearStand', 60], ['pearStand', 50]),
      47: 125,
      48: ['N700S', 30],
      50: feedingGround,
    },
  },
  M250: {
    outbound: { 31: 12 },
    returning: { 28: ['EF210', 42] },
  },
  Rapit: {
    outbound: { 33: ['whiteHeron', 228], 41: cabWindow(['iwakuro', 133], ['iwakuro', 245]) },
    returning: { 4: ['vineyard', 141, 67.5], 14: ['KiHa40', 45], 45: cabWindow(0, -118) },
  },
  G1140: ginza,
  Stars: {
    returning: { 1: 40, 24: cabWindow(80, 40), 31: cabWindow(80, 40), 45: ['pearStand', 34] },
  },
  E233: tokaidoCab,
  Chuo: chuoCab,
  GSE: odakyu,
  VSE: odakyu,
  KiHa40: {
    returning: {
      41: 55,
      45: cabWindow(['windTurbines', 303], ['windTurbines', 316]),
      50: ['kayanuma', 65],
    },
  },
  D51: {
    outbound: { ...steam.outbound, 31: cabWindow(['mikanRail', 37], ['mikanRail', 165]) },
    // The wiper clears the tail of the jet a little later on desktop.
    returning: { ...steam.returning, 6: cabWindow(['jet', 301], ['jet', 311]), 48: 50 },
  },
  C62: {
    outbound: {
      ...steam.outbound,
      16: cabWindow(['horses', 75, 70], steam.outbound[16]),
      25: cabWindow(0, -60),
      28: ['casks', 347],
      31: ['mikanRail', 136],
    },
    // The jet crosses the side window after it leaves the front glass.
    returning: { ...steam.returning, 6: cabWindow(['jet', 240], ['jet', 296]), 14: 60, 48: 55 },
  },
  C11: c11Cab,
  // Beside the C57 boiler the port and Iwakuro fit the side glass
  // on a wide screen. In portrait, look ahead to the same buildings.
  C57: {
    outbound: {
      ...sideWindow,
      36: cabWindow(['coal', 92], ['coal', 240]),
      41: ['seto', 0, 18.57],
    },
    returning: {
      ...c57Cab.returning,
      4: cabWindow(186, 61),
      6: ['jet', 300],
      14: ['KiHa40', 15],
      26: cabWindow(['lakeCruise', 58], ['lakeCruise', 310]),
      41: cabWindow(['iwakuro', 66], ['iwakuro', 250]),
    },
  },
  // Keep both red uprights in sight as the bend curves away from the boiler.
  C58: { ...c11Cab, returning: { ...c11Cab.returning, 35: -105 } },
  // The harvest trailers disappear behind the Paleo's window shade.
  // The blue truss between the orange groves fills the forward pane.
  Paleo: { ...c11Cab, outbound: { ...sideWindow, 31: ['blueSpan', 20, 63] } },
  Ginga: { ...c11Cab, outbound: { ...sideWindow, 31: ['mikanRail', 153] } },
  8620: c57Cab,
  Hito: c57Cab,
  9600: c11Cab,
  Gunma: gunma,
  Yama: gunma,
  Annaka: { returning: { 24: cabWindow(80, 50), 31: cabWindow(70, 30) } },
  E261: { outbound: { 5: ['sakuraArch', 100] }, returning: { 5: ['sakuraArch', 130] } },
  K80000: hinotori,
  N100: { returning: { 4: ['vineyard', 113, 67.5], 45: 60 } },
  '001': {
    outbound: { 33: ['whiteHeron', 216], 41: cabWindow(['iwakuro', 86], ['iwakuro', 205]) },
    returning: { 14: 50, 45: 60, 48: ['N700S', 38] },
  },
  AE: { outbound: { 33: ['whiteHeron', 215], 41: 60 }, returning: { 28: ['EF210', 35], 41: 40, 42: 50 } },
  E926: { outbound: lighthouse, returning: { 14: 60, 24: -10 } },
};

export function viewpoint(train, id, reverse, length, device = 'desktop') {
  const [, out, first, last, back = out] = moments[id];
  const direction = reverse ? 'returning' : 'outbound';
  const entry = cabs[train]?.[direction]?.[id];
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
  const shift = rule ?? closer[direction][keys] ?? 0;
  return { keys, percent: +(point + (100 * shift) / metres).toFixed(2) };
}
