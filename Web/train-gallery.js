import { file } from './files.js';

// Start with distinct silhouettes, then keep related families together.
// Colours describe the paint seen in Art/Fleet, including prominent stripes.
// The catalogue supplies the primary name and all performance figures.
const spotlight = ['E5', 'D51', '885', 'E4', 'M250', 'Ginga', '500', '9600', 'E001', 'Hito'];
const paints = [
  ['all', 'All colours'],
  ['red', 'Red or orange'],
  ['yellow', 'Yellow or gold'],
  ['green', 'Green'],
  ['blue', 'Blue'],
  ['pink', 'Pink or purple'],
  ['white', 'White or silver'],
  ['black', 'Black'],
];
const aliases = {
  E5: 'green white pink はやぶさ',
  E6: 'red white こまち',
  E7: 'blue white かがやき',
  N700S: 'white blue のぞみ',
  923: 'yellow Dr Yellow ドクターイエロー',
  0: 'white blue ひかり',
  500: 'blue silver white こだま',
  E4: 'blue white pink double decker マックス',
  E235: 'green silver 山手線',
  E233: 'green orange silver 湘南',
  E259: 'red black white Narita Express NEX 成田エクスプレス',
  KiHa40: 'orange diesel キハ40',
  285: 'red white gold Sunrise Express sleeper サンライズ',
  100: 'white blue Hikari ひかり',
  200: 'green white Yamabiko やまびこ',
  700: 'white blue Nozomi のぞみ',
  800: 'white red つばめ',
  E8: 'purple white つばさ',
  E3: 'white purple つばさ',
  E2: 'blue pink white やまびこ',
  D51: 'black デゴイチ',
  C62: 'black つばめ',
  C11: 'black Marsh 湿原',
  C57: 'black 貴婦人',
  C58: 'black',
  8620: 'black',
  9600: 'black 京都 turntable',
  103: 'green',
  201: 'orange',
  205: 'silver green',
  G1000: 'yellow Tokyo Metro subway 東京メトロ 銀座線',
  OM400: 'silver green Osaka Metro subway 大阪メトロ',
  Rapit: 'blue Nankai 南海 ラピート',
  GSE: 'red orange Odakyu Romancecar 小田急 ロマンスカー',
  VSE: 'white orange Odakyu Romancecar 小田急 ロマンスカー',
  K80000: 'red Kintetsu 近鉄 ひのとり',
  K50000: 'blue white Kintetsu 近鉄 しまかぜ',
  N100: 'white Tobu 東武 スペーシアX',
  '001': 'silver Seibu 西武 ラビュー',
  AE: 'blue white Keisei 京成 スカイライナー',
  E261: 'blue white Saphir Odoriko サフィール踊り子',
  Stars: 'brown red Kyushu sleeper ななつ星 九州',
  E001: 'gold sleeper Train Suite 四季島',
  87: 'green sleeper Twilight Express 瑞風',
  EF210: 'blue silver 桃太郎',
  EH500: 'red 金太郎',
  DD51: 'red orange',
  M250: 'blue white Super Rail Cargo スーパーレールカーゴ',
  300: 'white blue のぞみ',
  E1: 'white blue pink double decker マックス',
  E956: 'silver green Alpha X アルファエックス',
  '500W': 'blue white silver のぞみ',
  H5: 'green white purple はやぶさ',
  Kamome: 'white red かもめ',
  Chuo: 'orange silver 中央線 快速',
  Gunma: 'black blue ぐんま デゴイチ',
  323: 'silver orange 大阪環状線',
  LSE: 'orange white Odakyu Romancecar 小田急 ロマンスカー',
  E926: 'white red イーストアイ',
  G1140: 'yellow 1000 Tokyo Metro subway 東京メトロ 銀座線',
  Annaka: 'red 金太郎 安中',
  Yama: 'black やまぐち デゴイチ',
  Ginga: 'black blue 銀河',
  Hito: 'black 人吉',
  RailStar: 'silver blue yellow ひかりレールスター',
  '400L': 'silver green つばさ',
  Paleo: 'black パレオエクスプレス',
  Max16: 'blue white yellow pink double decker マックス とき たにがわ',
  E353: 'purple white あずさ',
  885: 'white blue ソニック',
};
const families = [
  'bullet train 新幹線',
  'SL locomotive 蒸気機関車',
  'commuter 通勤',
  'limited express 特急',
  'luxury 寝台',
  'cargo 貨物',
];
const clean = (s) =>
  s
    .normalize('NFKD')
    .toLowerCase()
    .replace(/[\u0300-\u036f]/g, '')
    .normalize('NFC')
    .replace(/[ァ-ヶ]/g, (c) => String.fromCharCode(c.charCodeAt(0) - 96))
    .replace(/[^\p{L}\p{N}]/gu, '');
function index(m, catalog) {
  const notes = aliases[m.code] || '';
  const colours = new Set(notes.split(' '));
  if (colours.has('orange')) colours.add('red');
  if (colours.has('gold')) colours.add('yellow');
  if (colours.has('purple')) colours.add('pink');
  if (colours.has('silver')) colours.add('white');
  const keys = [m.title, m.code, m.code + '系', catalog.families[m.family], families[m.family], notes].map(
    clean,
  );
  return { colours, keys };
}

// Loaded only when opening #trains. A picture opens the model without
// changing the ticket or interacting with the shop and its filters.
export function trainGallery(pending, catalog, { icon, titleOf }) {
  const modal = pending.parentElement;
  const rank = (m) => (spotlight.includes(m.code) ? spotlight.indexOf(m.code) : spotlight.length + m.family);
  const trains = catalog.models.slice().sort((a, b) => rank(a) - rank(b));
  const info = trains.map((m) => index(m, catalog));
  const check = icon('check');
  pending.outerHTML = `
   <div class="rr-gallery-controls">
    <div class="rr-find rr-shelf-head">
      <label>${icon('search')}<input type="search" placeholder="Search" aria-label="Find a train" autocomplete="off" spellcheck="false" enterkeyhint="search"></label>
      <div class="rr-family"><select aria-label="Train group"><option value="">All trains</option>${catalog.families.map((name, i) => `<option value="${i}">${name}</option>`).join('')}</select>${icon('right')}</div>
    </div>
    <div class="rr-swatches" role="group" aria-label="Train colour">
      ${paints.map(([key, name]) => `<button data-paint="${key}" aria-pressed="${key === 'all'}" aria-label="${name}" title="${name}"><i>${check}</i></button>`).join('')}
    </div>
   </div>
   <div class="rr-shelf">${trains
     .map(
       (m) => `
      <a href="#train=${m.code}" class="rr-model" aria-label="View ${titleOf(m)} in 3D">
        <img draggable="false" decoding="async" loading="lazy" alt="" src="${file('Art/Fleet/' + m.code + '.jpg')}">
        <strong>${titleOf(m)}</strong>
        <small>${m.rideCars} ${m.rideCars === 1 ? 'car' : 'cars'}<span class="rr-rating">${m.speed} km/h</span></small>
      </a>`,
     )
     .join('')}</div>
   <div class="rr-no-trains" hidden>
     <b>No trains found</b>
     <button class="rr-primary">Show all trains</button>
   </div>`;
  const search = modal.querySelector('input');
  const group = modal.querySelector('select');
  const shelf = modal.querySelector('.rr-shelf');
  const empty = modal.querySelector('.rr-no-trains');
  const swatches = modal.querySelectorAll('[data-paint]');
  let paint = 'all';
  function filter() {
    const terms = search.value.trim().split(/\s+/u).map(clean).filter(Boolean);
    const matches = trains.map(
      (m, i) =>
        (!group.value || m.family === Number(group.value)) &&
        terms.every((q) => info[i].keys.some((k) => k.includes(q))),
    );
    const available = (colour) =>
      colour === 'all' || matches.some((yes, i) => yes && info[i].colours.has(colour));
    if (!available(paint)) paint = 'all';
    for (const b of swatches) {
      b.disabled = !available(b.dataset.paint);
      b.setAttribute('aria-pressed', b.dataset.paint === paint);
    }
    let total = 0;
    matches.forEach((ok, i) => {
      const match = ok && (paint === 'all' || info[i].colours.has(paint));
      shelf.children[i].hidden = !match;
      if (match) ++total;
    });
    empty.hidden = total !== 0;
    shelf.hidden = !total;
    shelf.scrollTop = 0;
  }
  for (const b of swatches)
    b.onclick = () => {
      paint = paint === b.dataset.paint ? 'all' : b.dataset.paint;
      filter();
    };
  search.oninput = group.onchange = filter;
  search.onkeydown = (e) => {
    if (e.key === 'Enter' && !e.isComposing) search.blur();
  };
  empty.querySelector('button').onclick = () => {
    search.value = group.value = '';
    paint = 'all';
    filter();
  };
}
