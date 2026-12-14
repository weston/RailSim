import { journeys } from './route-scenery.js';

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
  yoshino: [grass],
  hakubi: [grass],
  limestone: [hill, ravine],
  quarry: [yard, hill],
  hinogawa: [grass],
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
  oldPass: [hill, gorge],
  larches: [grass],
  kurobe: [grass],
  tulips: [grass],
  stationCourt: [yard],
  dinosaurPark: [grass],
  lakeside: [coast, hill],
  lakeDeck: [grass],
  glassFarms: [grass],
  suwa: [coast, grass],
  moat: [grass, canal],
  terraces: [hill, paddies],
  overlook: [hill, grass],
  postTown: [grass],
  narrows: [hill, ravine],
  hamana: [grass],
  carPort: [coast, yard],
  onuma: [coast],
  steelPort: [coast, yard],
  grain: [grass],
  canola: [grass],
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
  levee: [grass],
  redTruss: [grass],
  depot: [yard],
  cliffs: [coast, hill],
  vermilion: [grass],
  fishing: [coast, grass],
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
  benten: 1,
  kanmon: 2,
  chikugo: 1,
  yodo: 1,
  blueSpan: 1,
  kurobe: 1,
  lakeDeck: 1,
  hamana: 1,
  river: 1,
  tama: 1,
  redTruss: 1,
  vermilion: 1,
  tunnel: 2,
  seikan: 2,
  seto: 4,
};

// Ease from a flat tangent long enough for the platform at either end.
// Cap peak curvature (1.5 times the mean for smoothstep) on very short
// tickets. Scale all headings together to preserve their relative shape.
function alignment(bends, length, fast) {
  const knots = [
    [132, 0, 0],
    ...bends.map(([percent, degrees, grade]) => [
      (percent * length) / 100,
      (degrees * Math.PI) / 180,
      grade / 1000,
    ]),
    [length - 132, 0, 0],
  ];
  const radius = fast ? 960 : 460;
  let scale = 1;
  for (let i = 1; i < knots.length; i++) {
    const turn = Math.abs(knots[i][1] - knots[i - 1][1]);
    if (turn) scale = Math.min(scale, (knots[i][0] - knots[i - 1][0]) / (1.5 * radius * turn));
  }
  for (const k of knots) k[1] *= scale;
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

export function shortProfile(route, km, reverse) {
  const plan = journeys[route.id];
  const length = km * 1000,
    count = Math.ceil(length / 160);
  const course = alignment(plan.bends, length, route.fast);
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
  const profile = sections.map((name) => {
    let [left, right = left] = lands[name];
    if (reverse) [left, right] = [right, left];
    return [0, 0, structure[name] ?? 0, 0, 0, name === 'tea', left, right];
  });
  if (reverse) profile.reverse();
  // C++ expects the apron just beyond the destination as a final sample.
  profile.push(profile.at(-1).slice());
  const sights = plan.sights.map(([percent, kind, side = 1]) => ({
    at: (percent * length) / 100,
    kind,
    side,
  }));
  const meet = plan.meet && {
    at: ((reverse ? 100 - plan.meet[0] : plan.meet[0]) * length) / 100,
    code: plan.meet[1],
  };
  return {
    course,
    profile,
    scenicFraction: plan.focus,
    scenicBearing: plan.bearing,
    scenery: { sections, sights, meet, peak: plan.peak },
    riverStart: Math.round((length * 0.5 - 96) / 4) * 4,
  };
}
