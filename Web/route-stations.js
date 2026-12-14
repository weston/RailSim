import { Tokyo, Yokohama, Chiba, Kofu, Omiya, Takasaki, Narita } from './approach-kanto.js';
import {
  Kushiro,
  Shibecha,
  Sendai,
  Morioka,
  Akita,
  Aomori,
  Hakodate,
  Sapporo,
  Asahikawa,
  Wakkanai,
} from './approach-north.js';
import { Okayama, Takamatsu, Kochi, Matsuyama, Yonago, Tottori } from './approach-inland.js';
import { Niigata, Nagano, Toyama, Kanazawa, Tsuruga, Matsumoto, Shizuoka, Nagoya } from './approach-chubu.js';
import { Kyoto, Osaka, Kobe, Nara, Wakayama } from './approach-kansai.js';
import { Hiroshima, Kokura, Hakata, Kumamoto, Kagoshima, Nagasaki, Beppu } from './approach-west.js';

// Choose the side looking OUT of each station. A passenger returning by
// a different line still sees the same frontage on the same city block.
export const stations = {
  Akita: [1, Akita],
  Aomori: [1, Aomori],
  Asahikawa: [1, Asahikawa],
  Beppu: [1, Beppu],
  Chiba: [1, Chiba],
  Hakata: [1, Hakata],
  Hakodate: [1, Hakodate],
  Hiroshima: [1, Hiroshima],
  Kagoshima: [1, Kagoshima],
  Kanazawa: [1, Kanazawa],
  Kobe: [1, Kobe],
  Kochi: [1, Kochi],
  Kofu: [1, Kofu],
  Kokura: [-1, Kokura],
  Kumamoto: [1, Kumamoto],
  Kushiro: [-1, Kushiro],
  Kyoto: [-1, Kyoto],
  Matsumoto: [1, Matsumoto],
  Matsuyama: [1, Matsuyama],
  Morioka: [1, Morioka],
  Nagano: [1, Nagano],
  Nagasaki: [1, Nagasaki],
  Nagoya: [1, Nagoya],
  Nara: [1, Nara],
  Narita: [1, Narita],
  Niigata: [1, Niigata],
  Okayama: [-1, Okayama],
  Omiya: [1, Omiya],
  Osaka: [-1, Osaka],
  Sapporo: [-1, Sapporo],
  Sendai: [1, Sendai],
  Shibecha: [1, Shibecha],
  Shizuoka: [1, Shizuoka],
  Takamatsu: [1, Takamatsu],
  Takasaki: [1, Takasaki],
  Tokyo: [-1, Tokyo],
  Tottori: [1, Tottori],
  Toyama: [1, Toyama],
  Tsuruga: [1, Tsuruga],
  Wakayama: [1, Wakayama],
  Wakkanai: [1, Wakkanai],
  Yokohama: [1, Yokohama],
  Yonago: [1, Yonago],
};

export function terminal(p, shift) {
  const first = p.block === 0;
  if (!first && p.block + 1 !== shift.scenery.sections.length) return;
  const city = first !== shift.reverse ? shift.origin : shift.destination;
  if (!stations[city]) return;
  const [outward, draw] = stations[city];
  const side = first ? outward : -outward;
  // Bias towards the outer end of the level street. Leave two small
  // shops at the platform end and the sight line to the roof open.
  draw(p.at(first ? 100 : 60, side * 36, -0.94, side < 0 ? Math.PI : 0));
  return side;
}
