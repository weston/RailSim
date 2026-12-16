import * as T from 'three';
import { stationNames } from './wayfinding.js';
import { ginzaPosters } from './ginza.js';
import { excursionPlate, serviceCurtain } from './headboard.js';

// Services here are labels for the player's trip. The destination always
// comes from the ticket, including the return trip and opposing service.
const services = {
  RailStar: ['ひかり', 'RAIL STAR', '#f0a312'],
  N700S: ['のぞみ', 'NOZOMI', '#eed547'],
  323: ['普 通', 'LOCAL', '#ac262e'],
  Chuo: ['快 速', 'RAPID', '#cb4b14'],
  Kamome: ['かもめ', 'KAMOME', '#b21d2d'],
  E5: ['はやぶさ', 'HAYABUSA', '#00ad95'],
  H5: ['はやぶさ', 'HAYABUSA', '#7854b2'],
  E926: ['検測', 'EAST i', '#bc1637'],
  E956: ['試験', 'ALFA-X', '#087e76'],
  E6: ['こまち', 'KOMACHI', '#e34454'],
  E7: ['かがやき', 'KAGAYAKI', '#5090dd'],
  0: ['ひかり', 'HIKARI', '#da3042'],
  100: ['ひかり', 'HIKARI', '#da3042'],
  200: ['やまびこ', 'YAMABIKO', '#208256'],
  300: ['のぞみ', 'NOZOMI', '#efcf38'],
  500: ['こだま', 'KODAMA', '#2876e6'],
  '500W': ['のぞみ', 'NOZOMI', '#eed547'],
  700: ['のぞみ', 'NOZOMI', '#efd545'],
  800: ['つばめ', 'TSUBAME', '#b93f54'],
  923: ['検測', 'INSPECTION', '#ffdc32'],
  E4: ['Ｍａｘ', 'MAX', '#db467f'],
  Max16: ['Ｍａｘ', 'MAX', '#bb7927'],
  E1: ['Ｍａｘ', 'MAX', '#008e82'],
  E8: ['つばさ', 'TSUBASA', '#975fee'],
  E3: ['つばさ', 'TSUBASA', '#9742c6'],
  '400L': ['つばさ', 'TSUBASA', '#119167'],
  E2: ['やまびこ', 'YAMABIKO', '#385faa'],
};
const local = ['普 通', 'LOCAL', '#318954'];
const n1 = [
  '21-1',
  '26-1',
  '25-9',
  '26-209',
  '35-9',
  '26-210',
  '15-5',
  '16-1',
  '35-2',
  '26-10',
  '25-2',
  '22-1',
];
const e01 = [
  'クハE232-3001',
  'モハE232-3401',
  'モハE233-3401',
  'サロE232-3001',
  'サロE233-3001',
  'モハE232-3001',
  'モハE233-3001',
  'モハE232-3201',
  'モハE233-3201',
  'クハE233-3001',
];
const set47 = [
  'クハE234-47',
  'モハE234-141',
  'モハE235-141',
  'サハE235-47',
  'モハE234-140',
  'モハE235-140',
  'サハE234-47',
  'モハE234-139',
  'モハE235-139',
  'サハE235-4651',
  'クハE235-47',
];
const v9 = [
  '121-3009',
  '126-3041',
  '125-3025',
  '126-3042',
  '125-3809',
  '126-3043',
  '179-3009',
  '168-3009',
  '179-3109',
  '178-3009',
  '125-3709',
  '126-3044',
  '125-3026',
  '126-3045',
  '125-3027',
  '122-3009',
];
const u001 = ['821-1', '826-1', '827-1', '827-101', '826-101', '822-101'];
const kodama = [
  '521-7009',
  '526-7025',
  '527-7017',
  '528-7009',
  '525-7018',
  '526-7209',
  '527-7709',
  '522-7009',
];
const miniSets = {
  '400L': ['411-3', '426-203', '425-3', '426-3', '429-3', '425-203', '422-3'],
  E3: ['E311-2003', 'E326-2003', 'E329-2003', 'E326-2103', 'E328-2003', 'E325-2003', 'E322-2003'],
  E6: ['E611-8', 'E628-8', 'E625-8', 'E625-108', 'E627-8', 'E629-8', 'E621-8'],
  E8: ['E811-7', 'E828-7', 'E825-7', 'E825-107', 'E827-7', 'E829-7', 'E821-7'],
};
const f1 = [
  'E723-1',
  'E726-101',
  'E725-1',
  'E726-201',
  'E725-101',
  'E726-301',
  'E725-401',
  'E726-401',
  'E725-201',
  'E726-501',
  'E715-1',
  'E714-1',
];
const j70 = [
  'E223-1020',
  'E226-1120',
  'E225-1020',
  'E226-1220',
  'E225-1420',
  'E226-1320',
  'E225-1120',
  'E226-1420',
  'E215-1020',
  'E224-1120',
];
const express = {
  GSE: ['ロマンスカー', 'GSE', '#b3321f'],
  VSE: ['ロマンスカー', 'VSE', '#bc5126'],
  K80000: ['ひのとり', 'HINOTORI', '#8f1620'],
  K50000: ['しまかぜ', 'SHIMAKAZE', '#0066ac'],
  '001': ['ラビュー', 'LAVIEW', '#4e535c'],
  E001: ['四季島', 'SHIKI-SHIMA', '#725530'],
  87: ['瑞風', 'MIZUKAZE', '#124438'],
  AE: ['スカイライナー', 'SKYLINER', '#13387a'],
  N100: ['スペーシアＸ', 'SPACIA X', '#855f40'],
  E259: ['成田エクスプレス', 'NARITA EXPRESS', '#bc1527'],
  E353: ['あずさ', 'AZUSA', '#8261c8'],
  885: ['ソニック', 'SONIC', '#27498b'],
  E261: ['サフィール', 'SAPHIR', '#075783'],
  Rapit: ['ラピート', 'RAPI:T', '#302e78'],
  285: ['サンライズ', 'SUNRISE', '#963447'],
};

function atlas(code, destination, cars, origin, rowLabels) {
  const mini = cars === 7 && miniSets[code];
  const yamabiko = code === 'E2' && cars === j70.length;
  const hayabusa = (code === 'E5' || code === 'H5') && cars === 10;
  const kagayaki = code === 'E7' && cars === f1.length;
  const grand = code === '100' && cars === v9.length;
  const loop = code === 'E235' && cars === set47.length;
  const shonan = code === 'E233' && cars === e01.length;
  const paper = !grand && ['0', '100', '200', '300', '103', '201', '205', 'KiHa40'].includes(code);
  const c = document.createElement('canvas');
  c.width = 1024;
  const posters = code === 'G1000' && cars === 6;
  c.height = posters ? 652 : code === 'Kamome' ? 960 : rowLabels ? 640 : 512;
  const g = c.getContext('2d');
  const [label, english, accent] = grand
    ? ['グランドひかり', 'GRAND HIKARI', '#bd302c']
    : (express[code] ?? services[code] ?? local);
  const brass = ['E001', '87', '285', 'K80000', 'N100'].includes(code);
  const metal = g.createLinearGradient(0, 0, 0, 164);
  for (const [n, color] of [
    [0, '#65717a'],
    [0.05, '#dce4e8'],
    [0.25, '#788890'],
    [0.91, '#415357'],
    [1, '#d3dce1'],
  ])
    metal.addColorStop(n, color);
  g.fillStyle = brass ? '#e7c981' : metal;
  g.fillRect(0, 0, 1024, 164);
  g.fillStyle = '#141719';
  g.fillRect(7, 6, 1010, 152);
  g.fillStyle = paper ? '#f5eed9' : '#0c1319';
  g.fillRect(10, 10, 1004, 144);
  g.fillStyle = accent;
  g.fillRect(16, 15, 382, 134);
  g.fillStyle = ['923', 'N700S', '700', '300', 'RailStar'].includes(code) ? '#10151f' : '#fff';
  g.textAlign = 'center';
  g.textBaseline = 'middle';
  function line(str, x, y, size, w) {
    g.font = 'bold ' + size + (brass ? 'px serif' : 'px system-ui');
    g.fillText(str, x, y, w);
  }
  line(label, 206, 56, 72, 356);
  line(english, 206, 124, 40, 342);
  g.fillStyle = paper ? '#142436' : '#ffedbe';
  line(stationNames[destination] ?? destination, 708, 53, 79, 558);
  line(destination.toUpperCase(), 708, 123, 47, 566);
  if (!paper && !brass) {
    g.fillStyle = '#1b0c095f';
    for (let i = 10; i < 1015; i += 7) g.fillRect(i, 10, 1, 144);
    for (let i = 10; i < 155; i += 7) g.fillRect(10, i, 1004, 1);
  }
  // Enamel car numbers share one texture with the destination. A small
  // gutter stops neighbouring tiles bleeding together in the mip chain.
  const tile = (i) => [(i % 8) * 128 + 4, 176 + 128 * Math.floor(i / 8), 120, 120];
  for (let i = 0; i < cars; i++) {
    const [x, y] = tile(i);
    g.fillStyle = brass ? '#e9c582' : '#cad1d2';
    g.fillRect(x, y, 120, 120);
    g.fillStyle = paper ? '#f9f4e3' : express[code] ? accent : services[code] ? '#163960' : '#253038';
    if (
      (mini && !i) ||
      (code === 'E353' && i === 5) ||
      (code === '885' && i === 0) ||
      ((yamabiko || hayabusa || code === '200') && i === 8) ||
      (kagayaki && i === 10) ||
      (['500W', 'N700S', '700', '300'].includes(code) && i >= 7 && i <= 9) ||
      (grand && [6, 8, 9].includes(i)) ||
      ((shonan || code === 'Chuo') && [3, 4].includes(i))
    )
      g.fillStyle = '#08663d';
    if (grand && i === 7) g.fillStyle = '#8c2738';
    if (hayabusa && i === 9) g.fillStyle = '#66323d';
    if (loop) g.fillStyle = '#294238';
    if (code === 'Kamome') g.fillStyle = '#922333';
    g.fillRect(x + 4, y + 4, 112, 112);
    g.fillStyle = paper ? '#101c2b' : brass ? '#fff0be' : '#ffffff';
    line(i + (mini ? 11 : code === 'E353' && cars === 9 ? 4 : 1), x + 60, y + 64, 103, 98);
  }
  // The remaining area after the tenth number has room for a class sign.
  if (yamabiko || kagayaki || shonan || mini || hayabusa) {
    g.fillStyle = '#08663d';
    g.fillRect(274, 318, 362, 96);
    g.fillStyle = '#fff';
    line('グリーン車', 455, 348, 49, 339);
    line('GREEN CAR', 455, 392, 32, 334);
  }
  if (hayabusa) {
    g.fillStyle = '#492b39';
    g.fillRect(658, 314, 360, 103);
    g.fillStyle = '#ffe3b7';
    line('グランクラス', 838, 344, 44, 326);
    line('GRANCLASS', 838, 394, 36, 329);
  }
  // The earlier suburban cars use one two-line LED display per door.
  if (shonan) {
    g.fillStyle = '#141617';
    g.fillRect(658, 314, 360, 103);
    g.fillStyle = '#8dea62';
    line('行先', 707, 343, 34, 87);
    g.fillStyle = '#ffac49';
    line(stationNames[destination] ?? destination, 880, 344, 49, 244);
    line(destination.toUpperCase(), 838, 394, 36, 341);
    g.fillStyle = '#14161766';
    for (let i = 318; i < 415; i += 5) g.fillRect(661, i, 354, 1);
    for (let i = 661; i < 1014; i += 5) g.fillRect(i, 319, 1, 96);
  }
  // Two adjacent LCDs above the boarding doors, packed beyond the
  // twelfth number. The two ends of the ticket swap on the way home.
  const monitors = (loop || code === 'Chuo' || code === '323' || (code === 'OM400' && cars === 6)) && origin;
  const expressScreen = code === '001' && cars === 8 && origin;
  if (monitors || expressScreen) {
    for (const [i, stop] of [origin, destination].entries()) {
      const x = 537 + i * 238;
      g.fillStyle = '#eaf5f6';
      g.fillRect(x, 308, 214, 116);
      g.fillStyle = i ? (expressScreen ? '#007099' : '#256645') : '#20323d';
      g.fillRect(x, 308, 214, 31);
      g.fillStyle = '#fff';
      line(i ? '行先  TO' : '出発  FROM', x + 107, 325, 22, 172);
      g.fillStyle = '#11242e';
      line(stationNames[stop] ?? stop, x + 107, 366, 44, 194);
      line(stop.toUpperCase(), x + 107, 405, 24, 192);
      g.fillStyle = expressScreen ? '#ecaf0c' : '#70be42';
      g.fillRect(x, 338, 214, 5);
    }
  }
  // Small painted equipment identity below the window line.
  const rosters = {
    87: [
      'キイテ 87-2',
      'キサイネ 86-101',
      'キサイネ 86-301',
      'キサイネ 86-401',
      'キラ 86-1',
      'キシ 86-1',
      'キサイネ 86-501',
      'キサイネ 86-201',
      'キサイネ 86-1',
      'キイテ 87-1',
    ],
    E001: Array.from({ length: 10 }, (_, i) => 'E001-' + (i + 1)),
    E261: [
      'クロ E260-1',
      'モロ E260-101',
      'モロ E261-101',
      'サシ E261-1',
      'モロ E261-1',
      'モロ E260-1',
      'モロ E261-201',
      'クロ E261-1',
    ],
    N100: ['N101-6', 'N101-5', 'N101-4', 'N101-3', 'N101-2', 'N101-1'],
    K80000: ['80651', '80551', '80451', '80851', '80751', '80351', '80251', '80151'],
    E259: ['258-8', '258-8', '259-8', '258-508', '259-508', '259-8'],
    885: ['クロハ884-11', 'モハ885-204', 'サハ885-304', 'サハ885-11', 'モハ885-11', 'クモハ885-11'],
    E353: [
      'クハE353-3',
      'モハE353-503',
      'モハE352-503',
      'モハE353-2003',
      'サハE353-3',
      'サロE353-3',
      'モハE353-3',
      'モハE352-3',
      'クハE352-3',
    ],
    AE: ['AE1-1', 'AE1-2', 'AE1-3', 'AE1-4', 'AE1-5', 'AE1-6', 'AE1-7', 'AE1-8'],
    '001': Array.from({ length: 8 }, (_, i) => '001-A' + (i + 1)),
    K50000: ['50601', '50501', '50401', '50301', '50201', '50101'],
    VSE: ['50901', '50801', '50701', '50601', '50501', '50401', '50301', '50201', '50101', '50001'],
    GSE: ['70351', '70301', '70201', '70151', '70101', '70001', '70051'],
    Rapit: ['50706', '50206', '50606', '50106', '50006', '50506'],
    285: [
      'クハネ285-2',
      'サハネ285-201',
      'モハネ285-1',
      'サロハネ285-1',
      'モハネ285-201',
      'サハネ285-1',
      'クハネ285-1',
    ],
    Kamome: ['721-8001', '727-8001', '725-8001', '725-8101', '727-8101', '722-8101'],
    RailStar: [
      '723-7001',
      '725-7601',
      '726-7501',
      '727-7001',
      '727-7101',
      '726-7001',
      '725-7701',
      '724-7501',
    ],
    200: [
      '221-1510',
      '226-1061',
      '225-1413',
      '226-1062',
      '225-1025',
      '226-1063',
      '225-505',
      '226-1065',
      '215-1013',
      '222-1510',
    ],
    300: [
      '323-20',
      '325-39',
      '329-20',
      '326-20',
      '325-520',
      '328-39',
      '326-420',
      '315-20',
      '319-20',
      '316-20',
      '325-720',
      '328-40',
      '326-520',
      '325-40',
      '329-520',
      '322-20',
    ],
    700: [
      '723-36',
      '727-36',
      '726-536',
      '725-36',
      '725-336',
      '726-36',
      '727-436',
      '718-36',
      '719-36',
      '717-36',
      '726-736',
      '725-636',
      '725-536',
      '726-236',
      '727-536',
      '724-36',
    ],
    N700S: [
      '743-1',
      '747-1',
      '746-501',
      '745-1',
      '745-301',
      '746-1',
      '747-401',
      '735-1',
      '736-1',
      '737-1',
      '746-701',
      '745-601',
      '745-501',
      '746-201',
      '747-501',
      '744-1',
    ],
    0: n1,
    100: v9,
    500: kodama,
    '500W': [
      '521-9',
      '526-25',
      '527-17',
      '528-9',
      '525-17',
      '526-26',
      '527-409',
      '518-9',
      '515-9',
      '516-9',
      '527-709',
      '528-709',
      '525-18',
      '526-27',
      '527-18',
      '522-9',
    ],
    800: u001,
    E1: [
      'E153-101',
      'E155-101',
      'E156-101',
      'E158-101',
      'E159-1',
      'E155-1',
      'E156-1',
      'E158-201',
      'E148-1',
      'E145-1',
      'E146-1',
      'E154-1',
    ],
    E4: ['E453-122', 'E455-122', 'E456-122', 'E458-22', 'E459-222', 'E455-22', 'E446-22', 'E444-22'],
    Max16: [
      'E453-112',
      'E455-112',
      'E456-112',
      'E458-12',
      'E459-212',
      'E455-12',
      'E446-12',
      'E444-12',
      'E453-122',
      'E455-122',
      'E456-122',
      'E458-22',
      'E459-222',
      'E455-22',
      'E446-22',
      'E444-22',
    ],
    E2: j70,
    H5: [
      'H523-1',
      'H526-101',
      'H525-1',
      'H526-201',
      'H525-401',
      'H526-301',
      'H525-101',
      'H526-401',
      'H515-1',
      'H514-1',
    ],
    E5: [
      'E523-38',
      'E526-138',
      'E525-38',
      'E526-238',
      'E525-438',
      'E526-338',
      'E525-138',
      'E526-438',
      'E515-38',
      'E514-38',
    ],
    E7: f1,
    323: [
      'クモハ322-1',
      'モハ323-2',
      'モハ322-4',
      'モハ322-3',
      'モハ323-501',
      'モハ322-2',
      'モハ322-1',
      'クモハ323-1',
    ],
    103: [
      'クハ103-760',
      'モハ102-913',
      'モハ103-913',
      'サハ103-217',
      'モハ102-912',
      'モハ103-912',
      'サハ103-194',
      'モハ102-911',
      'モハ103-911',
      'クハ103-747',
    ],
    KiHa40: ['キハ40 2001', 'キハ40 2002'],
    OM400: ['409-02', '402-02', '403-02', '408-02', '401-02', '406-02'],
    G1000: ['1108', '1208', '1308', '1408', '1508', '1008'],
    G1140: ['1140', '1240', '1340', '1440', '1540', '1040'],
    205: [
      'クハ204-25',
      'モハ204-75',
      'モハ205-75',
      'サハ205-50',
      'モハ204-74',
      'モハ205-74',
      'サハ205-49',
      'モハ204-73',
      'モハ205-73',
      'サハ204-25',
      'クハ205-25',
    ],
    201: [
      'クハ201-13',
      'モハ201-19',
      'モハ200-19',
      'サハ201-1',
      'モハ201-20',
      'モハ200-20',
      'サハ201-2',
      'モハ201-21',
      'モハ200-21',
      'クハ200-13',
    ],
    E235: set47,
    E233: e01,
    Chuo: [
      'クハE233-1',
      'モハE233-1',
      'モハE232-1',
      'サロE233-49',
      'サロE232-49',
      'サハE233-501',
      'モハE233-201',
      'モハE232-201',
      'サハE233-1',
      'モハE233-401',
      'モハE232-401',
      'クハE232-1',
    ],
    ...miniSets,
  };
  const ids = rosters[code];
  for (let i = 0; i < cars; i++) {
    const x = (i % 8) * 128,
      y = 432 + 40 * Math.floor(i / 8);
    g.fillStyle = '#222e36';
    g.fillRect(x + 1, y + 1, 126, 38);
    g.fillStyle = '#e0e3db';
    const t4 = code === '923' && cars === 7;
    const fallback = t4 ? 'T4' : code + '-' + String(i + 1).padStart(2, '0');
    line(ids?.length === cars ? ids[i] : fallback, x + 64, y + 21, 26, 116);
  }
  // In the stationary viewer we can print a small row number above
  // every window. The moving train never has to upload these vertices.
  const rowTile = (r) => [4 + (r % 10) * 102, 516 + 64 * Math.floor(r / 10), 96, 56];
  if (rowLabels)
    for (let r = 0; r < 20; r++) {
      const [x, y, w, h] = rowTile(r);
      g.fillStyle = '#d9d4c5';
      g.fillRect(x, y, w, h);
      g.fillStyle = '#222e43';
      line(String(r + 1), x + 0.5 * w, y + 0.53 * h, 49, w - 9);
    }
  if (code === 'Kamome') {
    // Paint the lettering and wing motif in the unused end of the LED
    // atlas. Both sides, including the markings, still need just one draw.
    g.fillStyle = '#21191c';
    g.font = 'bold 105px serif';
    g.fillText('か も め', 244, 707, 447);
    line('K  A  M  O  M  E', 244, 793, 54, 420);
    g.fillStyle = '#721522';
    line('N I S H I   K Y U S H U   S H I N K A N S E N     K A M O M E', 512, 902, 57, 998);
    g.strokeStyle = '#961f2f';
    g.lineWidth = 4;
    for (const x of [657, 766, 875]) {
      g.beginPath();
      g.arc(x, 718, 61, 0, Math.PI * 2);
      g.stroke();
    }
    g.beginPath();
    g.moveTo(529, 695);
    g.bezierCurveTo(651, 690, 723, 692, 766, 729);
    g.bezierCurveTo(809, 692, 881, 690, 1003, 695);
    g.bezierCurveTo(861, 701, 815, 704, 766, 745);
    g.bezierCurveTo(717, 704, 671, 701, 529, 695);
    g.fill();
    line('K  A  M  O  M  E', 766, 816, 45, 252);
  }
  if (posters) ginzaPosters(g);
  const map = new T.CanvasTexture(c);
  map.colorSpace = T.SRGBColorSpace;
  map.anisotropy = 4;
  return { map, tile, monitors, shonan, rowTile, expressScreen };
}

// One draw call for both sides of all cars. Bake each small plate into
// its own coach frame. Only update positions when that frame changes.
export function carriageSigns(parent, coaches, code, destination, disposables, origin, inspect = false) {
  if (code === 'Paleo' && coaches.length === 5) return excursionPlate(coaches, disposables, inspect);
  if (code === 'LSE' && coaches[0]?.folding) return serviceCurtain(coaches, disposables);
  if (!coaches[0]?.entries && !coaches[0]?.singleDoors) return;
  const yate25 = coaches.length === 11 && code === '205';
  const kokuden = yate25 || (coaches.length === 10 && ['103', '201'].includes(code));
  const kamome = code === 'Kamome' && coaches.length === 6;
  const sleeper = code === '285' && coaches.length === 7;
  const labels =
    inspect &&
    (kamome ||
      (code === '200' && coaches.length === 10) ||
      (code === 'RailStar' && coaches.length === 8) ||
      (['N700S', '700', '300'].includes(code) && coaches.length === 16));
  const { map, tile, monitors, shonan, rowTile, expressScreen } = atlas(
    code,
    destination,
    coaches.length,
    origin,
    labels,
  );
  const led = new T.MeshBasicMaterial({ map, toneMapped: false, alphaTest: kamome ? 0.24 : 0 });
  const points = [],
    uv = [],
    faces = [],
    ranges = [];
  for (const [i, coach] of coaches.entries()) {
    const start = points.length;
    const rear = i === coaches.length - 1 || (i === 7 && code === 'Max16' && coaches.length === 16);
    const sign = rear !== !!coach.aftOnly ? -1 : 1;
    const gates = coach.entries ?? coach.singleDoors;
    const first = gates[0];
    function mark(x, z, w, h, [u, v, s, t], screen, inside = 1.16) {
      for (const side of [-1, 1]) {
        const n = points.length / 3;
        for (const [a, b] of [
          [0, 0],
          [1, 0],
          [1, 1],
          [0, 1],
        ]) {
          // Face the interior pairs inward. Keep FROM on the viewer's
          // left, including on the opposite side and in the rear car.
          const offset = screen !== undefined ? screen * 0.263 + (a - 0.5) * w : (0.5 - a) * w;
          points.push(
            x + side * offset,
            side * coach.width * (screen !== undefined ? inside : sleeper ? 1.659 : 1.678),
            z + (b - 0.5) * h,
          );
          uv.push((u + 1 + a * (s - 2)) / 1024, 1 - (v + 1 + (1 - b) * (t - 2)) / map.image.height);
        }
        faces.push(n, n + 1, n + 2, n, n + 2, n + 3);
      }
    }
    const city = !!coach.entries;
    const deck = coach.upperWindows;
    const board = [0, 0, 1024, 164];
    if (kokuden) {
      // The body of an intermediate coach can be shared six cars
      // away. Mount its real number above both of its open gangways.
      const [u, v, w, h] = tile(i);
      for (const dir of [-1, 1]) {
        if (dir > 0 ? !i : rear) continue;
        const x = dir > 0 ? -0.127 : 0.127 - coach.length,
          n = points.length / 3;
        for (const [a, b] of [
          [0, 0],
          [1, 0],
          [1, 1],
          [0, 1],
        ]) {
          points.push(x, (a - 0.5) * dir * 0.173, 3.401 + (b - 0.5) * 0.174);
          uv.push((u + 1 + a * (w - 2)) / 1024, 1 - (v + 1 + (1 - b) * (h - 2)) / map.image.height);
        }
        faces.push(n, n + 1, n + 2, n, n + 2, n + 3);
      }
    }
    if (code === 'G1000' && coaches.length === 6) {
      const front = i === 0 ? 2.24 : 0,
        back = coach.length - (rear ? 2.24 : 0);
      for (let j = 0; j < 3; j++) {
        const x = -front - ((j + 0.5) * (back - front)) / 3;
        for (const dir of [-1, 1]) {
          const n = points.length / 3;
          for (const [a, b] of [
            [0, 0],
            [1, 0],
            [1, 1],
            [0, 1],
          ]) {
            points.push(x + 0.022 * dir, (a - 0.5) * dir * 1.051 * coach.width, 3.221 + 0.329 * (b - 0.5));
            uv.push((3 + 340 * ((i + j) % 3) + 334 * a) / 1024, 1 - (517 + (1 - b) * 130) / map.image.height);
          }
          faces.push(n, n + 1, n + 2, n, n + 2, n + 3);
        }
      }
    }
    if (expressScreen && coach.rows) {
      // The pair of 23-inch LCDs above each partition run in the
      // same draw call as the exterior destination and car number.
      const bay = coach.start - 0.5 * coach.pitch;
      for (const end of [-1, 1]) {
        const wall =
          end < 0
            ? !i || rear
              ? 3.732
              : bay - 0.045
            : bay + (coach.rows + (!i ? 1 : 0)) * coach.pitch + 0.044;
        const x = rear ? wall - end * 0.095 - coach.length : -wall + end * 0.095;
        const dir = rear ? -end : end;
        for (let j = 0; j < 2; j++) {
          const n = points.length / 3;
          for (const [a, b] of [
            [0, 0],
            [1, 0],
            [1, 1],
            [0, 1],
          ]) {
            points.push(
              x,
              dir * ((2 * j - 1) * 0.317 + (a - 0.5) * 0.561) * coach.width,
              3.235 + (b - 0.5) * 0.282,
            );
            uv.push((538 + j * 238 + a * 212) / 1024, 1 - (309 + (1 - b) * 114) / map.image.height);
          }
          faces.push(n, n + 1, n + 2, n, n + 2, n + 3);
        }
      }
    }
    // On U38, H1, Y1, C37 and J1 mount the current destination at either end
    // of the saloon. The sign and the number share the exterior atlas.
    if (
      coach.rows &&
      (kamome ||
        code === 'N700S' ||
        code === '700' ||
        code === '200' ||
        code === '300' ||
        code === 'RailStar' ||
        (['E5', 'H5'].includes(code) && coaches.length === 10 && !rear))
    ) {
      const { rows, pitch, start: front, style } = coach;
      for (const d of [-1, 1]) {
        const edge = rear ? front + rows * pitch - coach.length : -front;
        const x = edge - (d === 1 ? pitch * rows : 0) + d * 0.006 + (kamome && i === 2 && d < 0 ? 1.086 : 0);
        for (const [offset, w, [u, v, s, t]] of [
          [0.093, 0.948, board],
          [-0.486, 0.147, tile(i)],
        ]) {
          const n = points.length / 3;
          for (const [a, b] of [
            [0, 0],
            [1, 0],
            [1, 1],
            [0, 1],
          ]) {
            points.push(
              x,
              (((kamome ? i >= 3 : style) ? 0.25 : 0) + d * (offset + (a - 0.5) * w)) * coach.width,
              3.157 + (b - 0.5) * 0.158,
            );
            uv.push((u + 1 + a * (s - 2)) / 1024, 1 - (v + 1 + (1 - b) * (t - 2)) / map.image.height);
          }
          faces.push(n, n + 1, n + 2, n, n + 2, n + 3);
        }
      }
    }
    if (labels) {
      for (let j = 0; j < coach.rows; j++) {
        const center = coach.start + coach.pitch * (j + 0.922);
        mark(
          rear ? center - coach.length : -center,
          3.041,
          0.121,
          0.075,
          rowTile(rear ? coach.rows - 1 - j : j),
          0,
          1.525,
        );
      }
    }
    if (kamome) {
      const center = rear
        ? coach.start + 0.5 * coach.pitch * coach.rows - coach.length
        : -coach.start - 0.5 * coach.pitch * coach.rows;
      const room = Math.min(...gates.map((x) => Math.abs(x - center))) - 2.04;
      mark(center, 1.497, Math.min(9.6, room * 2), 0.165, [0, 853, 1024, 98]);
      mark(center, 2.017, 1.476, 0.462, [514, 646, 504, 200]);
      // Filler panels between a gangway and a recessed entrance.
      if (i === 0 || i === 2 || i === 4) mark(1.022 - coach.length, 2.661, 1.332, 0.598, [7, 648, 475, 194]);
      if (i === 2 || i === 3) mark(-1.517, 2.61, 1.92, 0.776, [514, 646, 504, 200]);
    }
    if (code === '87' && coaches.length === 10) {
      if (i && !rear) {
        const direction = coach.aftOnly ? 1 : -1;
        mark(first + 1.034 * direction, 3.018, 0.667, 0.144, board);
        mark(first + 1.734 * direction, 2.997, 0.273, 0.273, tile(i));
      } else mark(i ? -1.313 : 1.313 - coach.length, 2.968, 0.278, 0.278, tile(i));
    } else if (code === 'E001' && coaches.length === 10) {
      // The observation and split-level cars have no passenger entrance.
      mark(i === 0 ? -20.717 : -0.335, 2.881, 0.163, 0.163, tile(i));
      if (i === 0 || rear) mark(i ? -0.892 : -20.223, 2.146, 0.647, 0.121, board);
    } else if (sleeper) {
      // Flat vestibule, clear of the upper berth and of the open leaf.
      mark(i === 0 ? 0.732 - coach.length : -0.732, 2.743, 0.898, 0.179, board);
      mark(first + (i === 0 ? -1 : 1) * (i === 1 ? 0.677 : 0.576), 2.688, 0.181, 0.181, tile(i));
    } else if (code === 'E261' && coaches.length === 8) {
      const sign = rear || i === 3 || i === 4 ? -1 : 1;
      mark(first + sign * 1.384, 3.064, 0.889, 0.161, board);
      mark(first + sign * 0.712, 2.941, 0.167, 0.167, tile(i));
    } else if (code === 'N100' && coaches.length === 6) {
      const dx = i === 1 || rear ? 1 : -1;
      mark(first + dx * 1.119, 2.972, 0.844, 0.212, board);
      mark(first + dx * 0.847, 2.723, 0.178, 0.178, tile(i));
    } else if (code === '001' && coaches.length === 8) {
      mark(first + (i ? -1.303 : 1.273), 3.137, 0.801, 0.163, board);
      mark(first + (i ? 0.638 : 0.694), 2.643, 0.167, 0.167, tile(i));
    } else if (code === 'AE' && coaches.length === 8) {
      // All passenger doors face toward the airport, including on car 8.
      const edge = rear
        ? coach.start + coach.pitch * (coach.rows - 0.5) - coach.length
        : -coach.start + coach.pitch * 0.5;
      mark(edge - 0.46, 2.894, 0.862, 0.144, board);
      mark(edge + 0.154, 2.591, 0.171, 0.171, tile(i));
    } else if (code === '885' && coaches.length === 6) {
      mark(first - 0.837, 2.821, 0.401, 0.186, [0, 0, 1024, 164]);
      mark(first + 1.038, 2.486, 0.183, 0.183, tile(i));
    } else if (code === 'E353' && coaches.length === 9) {
      const left = i === 0 ? -1 : 1;
      mark(first + left * 2.616, 2.908, 1.044, 0.152, board);
      for (const gate of gates) {
        mark(gate + (gate === first ? left : 1) * 0.717, 2.883, 0.184, 0.184, tile(i));
      }
    } else if (code === 'E259' && coaches.length === 6) {
      mark(i === 0 ? -6.58 : i === 5 ? 7.15 - coach.length : -3.484, 3.041, 0.948, 0.178, board);
      for (const x of gates) mark(x + (x < -10 ? 0.608 : -0.608), 2.71, 0.174, 0.174, tile(i));
    } else if (code === 'K80000' && coaches.length === 8) {
      const side = i === 0 ? 1 : -1;
      mark(first + side * 1.173, 3.211, 0.816, 0.146, board);
      mark(first - side * 0.592, 2.891, 0.171, 0.171, tile(i));
    } else if (code === 'K50000' && coaches.length === 6) {
      const gap = [1.113, 1.254, -1.14, 1.003, -1.256, -1.113][i];
      mark(first + gap, 3.243, 0.729, 0.127, board);
      mark(first + gap + Math.sign(gap) * 0.514, 3.243, 0.155, 0.155, tile(i));
    } else if (code === 'VSE' && coaches.length === 10) {
      const gap = i === 2 || i === 7 ? 2.878 : 2.47;
      mark(first - sign * gap, 2.852, 0.861, 0.149, board);
      mark(first - sign * (gap - 0.592), 2.852, 0.179, 0.179, tile(i));
    } else if (code === 'GSE' && coaches.length === 7) {
      mark(first - sign * (i === 0 || rear ? 3.702 : i === 3 ? 2.235 : 2.932), 3.228, 0.861, 0.161, board);
      mark(first - sign * 0.691, 3.293, 0.214, 0.214, tile(i));
    } else if (code === 'Rapit' && coaches.length === 6) {
      mark(first - sign * 1.354, 3.282, 0.998, 0.159, board);
      mark(first + sign * 0.669, 2.487, 0.182, 0.182, tile(i));
    } else if (code === 'KiHa40' && coaches.length === 2) {
      // Enamel route boards and car numbers sit on the fixed outer
      // sheets, clear of the sliding door and the lavatory window.
      for (const [j, gate] of gates.entries()) {
        const d = j ? 1 : -1;
        mark(gate + d * 0.854, 2.789, 0.186, 0.186, tile(i));
        mark(gate + d * 2.956, 1.734, 1.116, 0.211, board);
      }
    } else if (code === 'OM400' && coaches.length === 6) {
      mark((gates[1] + gates[2]) * 0.5, 3.161, 0.934, 0.158, board);
      for (const x of gates) mark(x - sign * 0.862, 2.934, 0.178, 0.18, tile(i));
    } else if (['G1000', 'G1140'].includes(code) && coaches.length === 6) {
      mark((gates[0] + gates[1]) * 0.5, 3.24, 1.013, 0.163, board);
      for (const x of gates) mark(x - sign * 0.828, 3.02, 0.159, 0.159, tile(i));
    } else if (yate25) {
      const mid = (gates[1] + gates[2]) * 0.5;
      mark(mid, 3.091, 0.843, 0.126, board);
      for (const x of gates) mark(x + sign * (i === 0 ? -0.837 : 0.837), 2.976, 0.164, 0.164, tile(i));
    } else if (kokuden) {
      mark(
        code === '201'
          ? (rear ? 1.053 - coach.length : -1.053) - sign * (i === 0 || rear ? 4.099 : 0)
          : -coach.length * 0.5,
        3.211,
        1.111,
        0.191,
        board,
      );
      for (const x of gates) mark(x, 3.319, 0.141, 0.141, tile(i));
    } else if (code === '323') {
      mark((gates[0] + gates[1]) * 0.5, 3.238, 1.237, 0.21, board);
      for (const x of gates) mark(x - sign * 0.84, 3.263, 0.204, 0.204, tile(i));
    } else if (code === 'Chuo' && deck) {
      for (const [j, x] of gates.entries()) {
        const edge = j ? -1 : 1;
        mark(x + edge * 1.52, 3.274, 1.04, 0.173, board);
        mark(x + edge * 0.807, 3.269, 0.181, 0.181, tile(i));
      }
    } else if (city) {
      mark(first - sign * 1.49, 3.316, 1.204, 0.213, board);
      for (const x of gates) mark(x + sign * 0.861, 2.933, 0.183, 0.183, tile(i));
    } else if (shonan) {
      // Keep the number and route over the short end saloons. The
      // larger section in the centre carries the orange and green belt.
      for (const [j, x] of gates.entries()) {
        const end = j ? -1 : 1;
        mark(x + end * 1.52, 3.274, 1.04, 0.173, board);
        mark(x + end * 0.791, 3.269, 0.181, 0.181, tile(i));
        mark(x + end * 2.73, 3.263, 0.613, 0.168, [274, 318, 362, 96]);
      }
    } else {
      // Keep both boards clear when the plug doors slide toward the
      // saloon. On double-deckers the wall over the steps is clear.
      for (const [j, x] of gates.entries()) {
        const inward = j === 0 ? -sign : sign;
        const z = deck ? 3.624 : express[code] ? 3.358 : 3.316;
        if (code === 'E926' && coaches.length === 6) {
          const shift = !i || rear ? -1 : 1;
          mark(x + shift * 2.731, 3.263, 0.882, 0.159, board);
          mark(x + shift * 2.117, 3.263, 0.17, 0.17, tile(i));
        } else if (code === 'E956' && rear) {
          // The 22 m trial nose leaves a single window behind the door.
          mark(x - inward * 1.124, 3.342, 0.834, 0.158, board);
          mark(x + inward * 2.184, z, 0.183, 0.183, tile(i));
        } else if (
          deck &&
          ((code === 'E1' && coaches.length === 12) ||
            (code === 'E4' && coaches.length === 8) ||
            (code === 'Max16' && coaches.length === 16))
        ) {
          // The car number is on the body beside the landing. Leave the
          // double intake above the cab doors of M1 clear of the board.
          const vent = code === 'E1' && (!i || rear) && !j;
          mark(x + inward * (vent ? 1.329 : 0.05), z, 1.073, 0.196, board);
        } else if (deck) {
          mark(x + inward * 0.113, z, 1.137, 0.213, board);
          mark(x - inward * 0.592, z, 0.183, 0.183, tile(i));
        } else {
          mark(x + inward * 2.874, z, 1.204, express[code] ? 0.186 : 0.213, board);
          mark(x + inward * 2.109, z, 0.183, 0.183, tile(i));
          if (['E2', 'E7'].includes(code) && coach.aftOnly)
            mark(x + inward * 2.874, 2.762, 0.776, 0.206, [274, 318, 362, 96]);
          if (['E5', 'H5'].includes(code) && coach.aftOnly)
            mark(x + inward * 2.874, 2.219, 0.602, 0.166, rear ? [658, 314, 360, 103] : [274, 318, 362, 96]);
          if (!i && coaches.length === 7 && miniSets[code]) {
            // On G7 the hatch next to the passenger entrance has glass.
            // Use the painted panel under the first passenger window.
            const badge = [274, 318, 362, 96];
            if (code === 'E8') mark(x + inward * 2.524, 1.954, 0.364, 0.126, badge);
            else mark(x - inward * 0.869, 2.487, 0.364, 0.126, badge);
          }
        }
      }
    }
    const width = code === '923' && coaches.length === 7 ? 64 : 126;
    const xPlate =
      kokuden || code === 'KiHa40'
        ? -coach.length * 0.5
        : code === '87' && coaches.length === 10
          ? i === 0
            ? -18.311
            : i === 9
              ? -2.239
              : -0.5 * coach.length
          : code === 'E001' && coaches.length === 10
            ? i === 0
              ? -20.676
              : -0.335
            : (code === 'N100' && coaches.length === 6) || (code === 'E261' && coaches.length === 8)
              ? -0.5 * coach.length
              : code === '001' && coaches.length === 8
                ? i
                  ? -1.048
                  : 1.106 - coach.length
                : code === 'AE' && coaches.length === 8
                  ? first - 1.204
                  : code === 'E259' && coaches.length === 6
                    ? -coach.length * 0.5
                    : code === 'K80000' && coaches.length === 8
                      ? i === 0
                        ? 1.07 - coach.length
                        : -1.07
                      : code === 'K50000' && coaches.length === 6
                        ? [-20.383, -1.029, -3.679, -19.084, -18.958, -0.946][i]
                        : sleeper
                          ? i === 0
                            ? 1.007 - coach.length
                            : -1.007
                          : (shonan || code === 'Chuo') && deck
                            ? first + 1.449
                            : deck
                              ? first
                              : first - sign * (city ? 1.143 : 2.31);
    // S51 has engraved formation numbers in the car's own wall.
    if (code !== 'E926' || coaches.length !== 6)
      mark(xPlate, yate25 ? 1.439 : sleeper ? 1.442 : deck ? 1.149 : 1.338, width * 0.00358, 0.121, [
        (i % 8) * 128 + 64 - width / 2,
        432 + 40 * Math.floor(i / 8) + 1,
        width,
        38,
      ]);
    if (shonan && city) for (const x of gates) mark(x, 3.239, 0.691, 0.198, [658, 314, 360, 103], 0);
    const lcd = code === 'OM400' ? 3.352 : 3.236;
    if (monitors && !deck)
      for (const x of gates) {
        mark(x, lcd, 0.482, 0.255, [537, 308, 214, 116], -1);
        mark(x, lcd, 0.482, 0.255, [775, 308, 214, 116], 1);
      }
    ranges.push({ body: coach.body, start, end: points.length, last: new T.Matrix4().makeScale(0, 0, 0) });
  }
  const geom = new T.BufferGeometry();
  const position = new T.BufferAttribute(new Float32Array(points.length), 3).setUsage(T.DynamicDrawUsage);
  geom.setAttribute('position', position);
  geom.setAttribute('uv', new T.Float32BufferAttribute(uv, 2));
  geom.setIndex(faces);
  const boards = new T.Mesh(geom, led);
  boards.frustumCulled = false;
  parent.add(boards);
  disposables.push(map, led);
  const temp = new T.Vector3();
  return () => {
    let changed = false;
    for (const { body, start, end, last } of ranges) {
      if (last.equals(body.matrix)) continue;
      last.copy(body.matrix);
      for (let j = start; j < end; j += 3)
        temp.fromArray(points, j).applyMatrix4(last).toArray(position.array, j);
      changed = true;
    }
    if (changed) position.needsUpdate = true;
  };
}
