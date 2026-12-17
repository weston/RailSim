import { inlandAreas, inlandSights } from './wayside-inland.js';
import { westAreas, westSights } from './wayside-west.js';
import { kansaiAreas, kansaiSights } from './wayside-kansai.js';
import { chubuAreas, chubuSights } from './wayside-chubu.js';
import { districtAt } from './route-profile.js';
import { hokkaidoAreas, hokkaidoSights, hamlet } from './wayside-hokkaido.js';
import { terminal } from './route-stations.js';
import { waysideKit } from './wayside-kit.js';
import { levelCrossing } from './wayside-crossing.js';
import { houses, footbridge, waterfront } from './wayside-town.js';
import { shidonai } from './wayside-shidonai.js';
import { minato } from './wayside-yokohama.js';
import { hanging } from './wayside-monorail.js';
import { yard, crane, ship, gantry, towpath } from './wayside-port.js';
import { vineyard, greenhouse, winery, rockNet } from './wayside-country.js';
import { ohikage } from './wayside-ohikage.js';
import { kayanuma } from './wayside-kayanuma.js';
import { tancho, flight } from './wayside-cranes.js';
import { seto, tama } from './wayside-bridges.js';
import { islet, iwakuro, yoshima, nabeshima } from './wayside-shiwaku.js';
import { mirrorPond, kitasaito, topiary } from './wayside-kitasaito.js';
import { tsurugaYard } from './wayside-tsuruga.js';
import { northernAreas, northernSights } from './wayside-north.js';

export const stretches = {
  ...inlandAreas,
  ...westAreas,
  ...kansaiAreas,
  ...chubuAreas,
  ...hokkaidoAreas,
  ...northernAreas,
  kitasaito,
  mirrorPond,
  tsurugaYard,
  tama,
  riverside: minato,
  promenade: minato,
  dock: minato,
  homes: (p) => {
    houses(p, -1);
    houses(p, 1);
  },
  village: (p) => {
    houses(p, -1, true);
    houses(p, 1, true);
  },
  canal: (p) => {
    houses(p, 1);
    towpath(p);
  },
  wharf: (p) => {
    yard(p, 1, false);
    towpath(p);
  },
  freight: (p) => {
    yard(p, -1, true);
    yard(p, 1, false);
  },
  monorail: (p) => {
    for (const side of [-1, 1]) houses(p, side, true);
  },
  vineyard: (p, id, sections) => vineyard(p, -1, sections),
  port: (p) => yard(p, -1, true),
  seto,
};
export const sights = {
  ...inlandSights,
  ...westSights,
  ...kansaiSights,
  ...chubuSights,
  ...hokkaidoSights,
  ...northernSights,
  topiary,
  footbridge,
  cosmo: waterfront,
  hanging,
  containerCrane: (p, s, side) => crane(p.at(s, side * 27, -1, side < 0 ? Math.PI : 0)),
  gantry,
  barge: (p, s, side) => ship(p.water(s, side * 22), false),
  rockNet,
  ohikage,
  wineCellar: (p, s, side) => winery(p.at(s, side * 56, -7.25, side < 0 ? Math.PI : 0)),
  glasshouse: (p, s, side) => greenhouse(p.at(s, side * 62, -7.25, side < 0 ? Math.PI : 0)),
  islet,
  iwakuro,
  yoshima,
  nabeshima,
  ferry: (p, s, side) => ship(p.water(s, side * 62, 0.52)),
  coaster: (p, s, side) => ship(p.water(s, side * 72, -0.36), false),
  tancho,
  kayanuma,
  flock: flight,
};

export function wayside(woods, glazing, fleet, conduitPaint) {
  const kit = waysideKit(woods, glazing);
  return {
    material: kit.material,
    steam: kit.steam,
    light: kit.light,
    add(group, shift, id, compact) {
      const route = shift.scenery;
      if (!route) return;
      const name = districtAt(shift, id);
      const outside = id < 0 || id >= route.sections.length;
      if (outside && (name !== 'hamlet' || id < -2 || id >= route.sections.length + 2)) return;
      const p = kit.plot(group, id, shift, compact);
      stretches[name]?.(p, p.block, route.sections);
      for (const { at, kind, side, span } of route.sights) {
        if (span ? p.block < span[0] || p.block > span[1] : Math.floor(at / 160) !== p.block) continue;
        sights[kind](p, at - p.start, side, span);
      }
      if (p.loop) shidonai(p, name);
      if (p.gate !== null) levelCrossing(p, shift, fleet);
      const forecourt = terminal(p, shift);
      if (name === 'hamlet') hamlet(p, shift.wetland, forecourt);
      // The enamel pipes share the tunnel's lighting and fog. Outdoor
      // paint would pick up distant sky and fresh snow underground.
      p.finish(name === 'seikan' || name === 'kanmon' ? conduitPaint : undefined);
    },
  };
}
