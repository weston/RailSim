import { throughSite, levelThrough } from './route-platforms.js';
import { journeys } from './route-scenery.js';
import { crossingSite } from './route-crossings.js';
export { barriers, passingPosition, passingRate } from './route-crossings.js';

// Values match Land in Corridor.h. Sides refer to travel from A to B.
// Street and Farm keep the game's existing districts, paddies and tea.
const street = 1,
  farm = 2,
  grass = 3,
  yard = 4,
  cut = 5,
  hill = 6,
  terrace = 7,
  canal = 8,
  coast = 9,
  gorge = 10,
  elevated = 11,
  shore = 12,
  ravine = 13,
  paddies = 14;
const lands = {
  tadotsu: [yard, grass],
  iyoSea: [hill, coast],
  paper: [grass, yard],
  katsuyama: [canal, grass],
  oboke: [hill, ravine],
  yoshino: [ravine],
  hakubi: [ravine],
  limestone: [hill, ravine],
  quarry: [yard, hill],
  hinogawa: [grass],
  chiyo: [grass],
  sanin: [coast, hill],
  hokuei: [grass],
  pears: [grass],
  dunes: [grass],
  chizuPiers: [elevated],
  loveStation: [grass],
  cedarTown: [grass],
  fujiMills: [yard, grass],
  hamamatsu: [yard],
  nagoya: [yard, grass],
  benten: [grass],
  meieki: [yard],
  fukuyama: [yard, grass],
  channel: [yard, coast],
  miyajima: [coast, hill],
  kanmon: [hill],
  chikugo: [grass],
  asakura: [grass],
  yahata: [yard],
  stadium: [coast, grass],
  kumamoto: [canal, grass],
  connection: [yard],
  bay: [grass, coast],
  fiesta: [grass],
  onsenGate: [grass],
  omura: [hill, coast],
  springs: [coast, grass],
  nunobiki: [ravine, grass],
  refinery: [coast, yard],
  kokura: [yard],
  sekigahara: [hill, grass],
  yamazaki: [canal, grass],
  yodo: [grass],
  osakaLoop: [yard],
  leftGorge: [ravine, hill],
  deerPark: [grass],
  inari: [grass],
  matcha: [grass],
  branch: [yard, grass],
  citrus: [grass],
  blueSpan: [grass],
  portApproach: [coast, grass],
  kobeQuay: [coast, hill],
  suma: [coast, hill],
  heron: [canal, grass],
  alpine: [hill, grass],
  maruyama: [grass],
  oldPass: [hill, gorge],
  oyashirazu: [hill, coast],
  larches: [grass],
  kurobe: [grass],
  tulips: [grass],
  stationCourt: [yard],
  dinosaurPark: [grass],
  lakeside: [coast, hill],
  glassFarms: [grass],
  suwa: [coast, grass],
  moat: [grass, canal],
  terraces: [hill, paddies],
  overlook: [grass, paddies],
  postTown: [grass],
  narai: [canal, grass],
  narrows: [hill, ravine],
  hamana: [grass],
  carPort: [coast, yard],
  onuma: [coast],
  steelPort: [coast, yard],
  grain: [grass],
  canola: [grass],
  mirrorPond: [yard, canal],
  kitasaito: [yard, grass],
  tsurugaYard: [yard],
  snowFence: [hill, grass],
  bales: [grass],
  plain: [grass],
  northCoast: [coast, grass],
  resort: [hill, terrace],
  horses: [grass],
  city: [street],
  town: [street],
  hamlet: [street],
  homes: [yard],
  village: [grass],
  marsh: [grass],
  riverside: [yard],
  dock: [canal, yard],
  promenade: [grass, yard],
  canal: [yard, canal],
  wharf: [yard, canal],
  freight: [yard],
  monorail: [yard],
  vineyard: [hill, terrace],
  cut: [cut],
  forest: [hill],
  gorge: [hill, gorge],
  headland: [hill, coast],
  port: [coast, yard],
  fields: [farm],
  tea: [farm],
  river: [grass],
  tama: [grass],
  fishPort: [coast, yard],
  tunnel: [hill],
  seto: [grass],
  shore: [shore],
  highTown: [elevated],
  temple: [grass],
  kyoto: [grass],
  levee: [grass],
  redTruss: [grass],
  depot: [yard],
  works: [yard],
  cliffs: [coast, hill],
  vermilion: [grass],
  fishing: [coast, grass],
  yui: [coast, grass],
  pools: [grass, coast],
  runway: [grass],
  terminal: [yard],
  leeks: [grass],
  bricktown: [yard],
  dairy: [grass],
  peaches: [grass],
  sakura: [canal, grass],
  autumn: [hill, gorge],
  cedars: [grass],
  apples: [grass],
  windCoast: [grass, coast],
  seikan: [hill],
};
const structure = {
  yoshino: 1,
  hakubi: 1,
  hinogawa: 1,
  chiyo: 1,
  benten: 1,
  kanmon: 2,
  chikugo: 1,
  yodo: 1,
  blueSpan: 1,
  kurobe: 1,
  hamana: 1,
  river: 1,
  tama: 1,
  redTruss: 1,
  vermilion: 1,
  tunnel: 2,
  seikan: 2,
  seto: 4,
};

// A concrete snow gallery is 60 m long. When a portal rounds to a
// neighbouring 160 m cell, keep the gallery on the open side of it.
// A free-standing shelter (e.g. on the Soya line) stays in its field.
function galleryPosition(sections, at) {
  let nearest = Infinity,
    place = at;
  for (let i = 1; i < sections.length; i++) {
    const before = structure[sections[i - 1]] === 2;
    const after = structure[sections[i]] === 2;
    if (before === after) continue;
    const edge = i * 160,
      distance = Math.abs(edge - at);
    if (distance < nearest) {
      nearest = distance;
      place = edge + (before ? 34 : -34);
    }
  }
  return place;
}

// Ease from a flat tangent long enough for the platform at either end.
// Cap peak curvature (1.5 times the mean for smoothstep) on very short
// tickets. Scale all headings together to preserve their relative shape.
function alignment({ bends, deck }, length, fast, platform, sections, mapped, through) {
  // The open-air extension, access steps and one spline sample all
  // need a tangent. Reserve both ends so returning uses the same line.
  const end = Math.max(132, platform + 8);
  const middle = length / 2;
  // A saved short ticket can be resumed with a much longer train.
  // Keep the authored percentages whenever there is room. Otherwise
  // squeeze the bends about the centre, preserving order and sign.
  const outer = (Math.max(50 - bends[0][0], bends.at(-1)[0] - 50) * length) / 100;
  const room = middle - end;
  const fit = platform <= 110 ? 1 : Math.min(1, (room - Math.min(96, room / 4)) / outer);
  const knots = [
    [end, 0, 0],
    ...bends.map(([percent, degrees, grade]) => [
      middle + fit * ((percent * length) / 100 - middle),
      (degrees * Math.PI) / 180,
      grade / 1000,
    ]),
    [length - end, 0, 0],
  ];
  // The suspended truss and the neighbouring Tama steelwork are built
  // on a single tangent. Even a short saved ticket with a 16-car train
  // needs that tangent from the very first pier to the very last one.
  if (deck) {
    const approach = (i, direction, edge) => {
      const start = knots[i],
        bend = knots[i + direction],
        level = knots[i + 2 * direction];
      const limit = edge - direction * 6;
      if ((level[0] - limit) * direction <= 0) return;
      level[0] = limit;
      bend[0] = (start[0] + limit) / 2;
    };
    approach(0, 1, sections.indexOf(deck) * 160);
    approach(knots.length - 1, -1, (sections.lastIndexOf(deck) + 1) * 160);
  }
  // Sample the mapped railway at each authored bend before limiting
  // curvature. Let the trace tighten or open the sweep by up to a third.
  // Keep the intended side of a reveal, and all straight tangents.
  if (mapped)
    for (const knot of knots) {
      const u = knot[0] / 40;
      const i = Math.floor(u);
      const local = mapped[i] + (mapped[i + 1] - mapped[i]) * (u - i);
      const limit = Math.abs(knot[1]) / 3;
      knot[1] += Math.min(limit, Math.max(-limit, local * 0.24));
    }
  levelThrough(knots, through);
  const radius = fast ? 960 : 460;
  let scale = 1,
    rise = 1;
  for (let i = 1; i < knots.length; i++) {
    const turn = Math.abs(knots[i][1] - knots[i - 1][1]);
    const run = knots[i][0] - knots[i - 1][0];
    if (turn) scale = Math.min(scale, run / (1.5 * radius * turn));
    // Cap vertical curvature too when a longer platform leaves a
    // particularly short run from the platform to a fixed deck.
    const grade = Math.abs(knots[i][2] - knots[i - 1][2]);
    if (grade) rise = Math.min(rise, run / (1.5 * 3000 * grade));
  }
  for (const k of knots) {
    k[1] *= scale;
    k[2] *= rise;
  }
  return knots;
}

// The track builder and train positions use distance from the boarding
// station. Every artist-authored metre of scenery is measured from A,
// including the local offsets *within* an asymmetrical building or yard.
export function plotIndex(shift, id) {
  return shift.reverse ? shift.scenery.sections.length - 1 - id : id;
}

// Continue the local streetscape past a terminal, including the view
// beyond the stopping mark and the first view out of a reversing train.
export function districtAt(shift, id) {
  const sections = shift.scenery?.sections;
  if (sections) return sections[Math.max(0, Math.min(sections.length - 1, plotIndex(shift, id)))];
}

// Leave room for every regular formation that can receive this length
// of ticket. Changing to a shorter train midway must not move the line.
// An unusually long train resuming an older ticket can need more room.
export function stationReach(km, model, fleet, starter) {
  let reach = model.ridePlatform ?? 110;
  for (const m of fleet) {
    // The starter keeps the line's original distance on every departure,
    // even when its formation would normally get a longer ticket.
    if (m.code === starter || m.shortMetres <= km * 1000) reach = Math.max(reach, m.ridePlatform ?? 110);
  }
  return reach;
}

// Match the support types in Corridor.h. End overhead wiring on a
// support at a cell boundary, in the same place in either direction.
// This models the railway only. Every train can still run every line.
export const contact = { truss: 1, bracket: 2, express: 3, open: 4 };
function overhead(route, plan, name, percent) {
  if (plan.unwired) {
    const [from, to] = plan.unwired;
    if (percent >= from && percent < to) return contact.open;
  }
  if (plan.single) return contact.bracket;
  if (plan.localPair) return contact.truss;
  if (route.fast && percent >= (plan.expressFrom ?? 0)) return contact.express;
  return ['city', 'highTown', 'homes', 'works', 'wharf', 'freight', 'monorail', 'yahata'].includes(name)
    ? contact.truss
    : contact.bracket;
}

// Match Bed in Corridor.h. These are visual references for the condensed
// lines. The same trains and the same running gauge work on every ticket.
export const beds = { stone: 0, direct: 1, flat: 2, frame: 3, timber: 4, dual: 5 };
export const panel = (bed) => bed === beds.flat || bed === beds.frame || bed === beds.dual;
function formation(id, section, wire) {
  // The Tokaido Shinkansen still has a bed of loose stone. The Akita
  // branch follows the older, conventional railway over the pass.
  if (wire === contact.express && ![0, 27, 47].includes(id)) {
    // Compress the shared freight and Shinkansen section into this ticket.
    if (id === 12) return beds.dual;
    if ([8, 9, 11, 17].includes(id)) return beds.flat;
    if ([18, 19, 20, 21].includes(id) && ['alpine', 'larches', 'cut'].includes(section)) return beds.flat;
    return beds.frame;
  }
  if ([15, 50].includes(id) && !['city', 'town', 'tunnel'].includes(section)) return beds.timber;
  if (
    ['highTown', 'chizuPiers', 'monorail', 'kokura', 'osakaLoop', 'seto'].includes(section) ||
    (id === 6 && ['runway', 'terminal'].includes(section)) ||
    ([1, 2, 3, 28, 29, 32].includes(id) && ['city', 'tama', 'redTruss', 'yodo'].includes(section))
  )
    return beds.direct;
  return beds.stone;
}

// Keep both tracks parallel over rigid decks. A long formation on an old,
// short ticket can leave only a few metres beyond the platform. Reduce
// the lateral change quadratically to bound the curvature of the approach.
function trackPair(route, plan, length, sections, level) {
  if (plan.single) return { openSpacing: 0, approachLength: 0 };
  // Kyoto line express services on the two outside tracks. The two
  // local tracks occupy the middle of the station reservation in between.
  if (plan.localPair) return { openSpacing: 12, approachLength: 0, localPair: true };
  const target = plan.deck === 'seto' ? 5 : route.fast ? 4.6 : 4.4;
  const run = route.fast ? 320 : 240;
  let room = length / 2 - level;
  if (plan.deck) {
    const start = sections.indexOf(plan.deck) * 160;
    const end = (sections.lastIndexOf(plan.deck) + 1) * 160;
    room = Math.min(room, Math.min(start, length - end) - level - 8);
  }
  const approachLength = Math.max(0, Math.min(run, room));
  const openSpacing = 12 - (12 - target) * (approachLength / run) ** 2;
  return { openSpacing, approachLength };
}

export function shortProfile(route, km, reverse, platform = 110, mapped) {
  const plan = journeys[route.id];
  const length = km * 1000,
    count = Math.ceil(length / 160);
  const sections = Array.from({ length: count }, (_, j) => {
    const fraction = ((j + 0.5) * 160) / length;
    if (!j) return plan.places[0][1];
    if (j === count - 1) return plan.places.at(-1)[1];
    return plan.places.findLast(([start]) => start <= fraction * 100)[1];
  });
  // The last plot on each headland sweeps down to the lower sea level
  // beneath the expressway. The adjacent plots stay at town height.
  for (let i = 1; i < count - 1; i++) {
    if (sections[i] !== 'seto' && (sections[i - 1] === 'seto' || sections[i + 1] === 'seto'))
      sections[i] = 'shore';
  }
  if (plan.deck === 'tama') {
    // On longer tickets there is room for the memorial ship in a
    // separate dock just beyond the wheel. Keep the plaza on dry land.
    const plaza = Math.floor((plan.sights.find(([, key]) => key === 'cosmo')[0] * count) / 100);
    // Split the remaining quay so that the ship clears the wheel
    // before the return approach on a long, shallow bend.
    const basin = Math.ceil((plaza + sections.lastIndexOf('riverside')) / 2);
    for (let i = 0; i < count; i++) {
      if (sections[i] === 'riverside' && i !== plaza) sections[i] = i === basin ? 'dock' : 'promenade';
    }
  }
  const through = throughSite(plan, sections, length, platform);
  const course = alignment(plan, length, route.fast, platform, sections, mapped, through);
  const crossing = crossingSite(plan, sections, length);
  const profile = sections.map((name, i) => {
    let [left, right = left] = lands[name];
    if (reverse) [left, right] = [right, left];
    const wire = overhead(route, plan, name, ((i + 0.5) * 160 * 100) / length);
    const bed = formation(route.id, name, wire);
    const cell = [0, 0, structure[name] ?? 0, 0, 0, name === 'tea', left, right, wire, bed];
    if (crossing && Math.floor(crossing.at / 160) === i) {
      const x = crossing.at - 160 * i;
      cell.push(reverse ? 160 - x : x, crossing.kind === 'kuze');
    }
    return cell;
  });
  if (reverse) profile.reverse();
  // C++ expects the apron just beyond the destination as a final sample.
  profile.push(profile.at(-1).slice());
  const sights = plan.sights.map(([percent, kind, side = 1]) => {
    const at = (percent * length) / 100;
    if (kind === 'gamesanPark') {
      // Keep both ends of the hall in the station grounds.
      const lo = 160 * sections.indexOf('connection') + 64;
      const hi = 160 * (sections.lastIndexOf('connection') + 1) - 64;
      return { at: Math.max(lo, Math.min(hi, at)), kind, side };
    }
    if (kind === 'deer') {
      // The gorge and town meet the lawn at whole cell boundaries.
      // Leave room for the last pair of hooves on very short tickets.
      const start = sections.indexOf('deerPark') * 160 + 25;
      const end = (sections.lastIndexOf('deerPark') + 1) * 160 - 25;
      return { at: Math.max(start, Math.min(end, at)), kind, side };
    }
    if (kind === 'fujiSpan') {
      // The percentage picks the river, not the length of its companion
      // bridge. Stream one truss per cell from abutment to abutment.
      let first = Math.floor(at / 160),
        last = first;
      while (first > 0 && sections[first - 1] === sections[first]) first--;
      while (last + 1 < sections.length && sections[last + 1] === sections[last]) last++;
      return { at, kind, side, span: [first, last] };
    }
    return { at: kind === 'boreHood' ? galleryPosition(sections, at) : at, kind, side };
  });
  // Fit the loop between snow sheds on the 40 m catenary grid.
  // Its centre is measured from Morioka, even when boarding at Akita.
  const loop = plan.loop && 40 * Math.round((plan.loop[0] * length) / 4000);
  const meet = loop
    ? { at: reverse ? length - loop : loop, code: plan.loop[1], waiting: true }
    : plan.meet && {
        at: ((reverse ? 100 - plan.meet[0] : plan.meet[0]) * length) / 100,
        code: plan.meet[1],
      };
  return {
    course,
    through,
    loop,
    ...trackPair(route, plan, length, sections, course[0][0]),
    railPitch: profile.some((cell) => panel(cell[9])) ? 0.625 : 0.64,
    tracks: plan.single ? 1 : 2,
    profile,
    scenicFraction: plan.focus,
    scenicBearing: plan.bearing,
    scenery: { sections, sights, meet, crossing, peak: plan.peak },
    // Kayanuma is on an eight-metre boundary at 65% of every ticket.
    // Native snowbanks and the log shelter share this position from A.
    marshHalt: sights.find((site) => site.kind === 'kayanuma')?.at,
    riverStart: Math.round((length * 0.5 - 96) / 4) * 4,
  };
}
