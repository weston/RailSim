import { Tokyo, Yokohama, Chiba, Kofu } from './approach-kanto.js';
import { Kushiro, Shibecha } from './approach-north.js';
import { Okayama, Takamatsu } from './approach-inland.js';

// Choose the side looking OUT of each station. A passenger returning by
// a different line still sees the same frontage on the same city block.
export const stations = {
  Tokyo: [-1, Tokyo],
  Yokohama: [1, Yokohama],
  Chiba: [1, Chiba],
  Kofu: [1, Kofu],
  Okayama: [-1, Okayama],
  Takamatsu: [1, Takamatsu],
  Kushiro: [-1, Kushiro],
  Shibecha: [1, Shibecha],
};

export function terminal(p, shift) {
  const first = p.block === 0;
  if (!first && p.block + 1 !== shift.scenery.sections.length) return;
  const city = first !== shift.reverse ? shift.origin : shift.destination;
  if (!stations[city]) return;
  const [outward, draw] = stations[city];
  const side = first ? outward : -outward;
  draw(p.at(80, side * 36, -0.94, side < 0 ? Math.PI : 0));
}
