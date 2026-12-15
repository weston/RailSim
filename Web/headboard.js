import * as T from 'three';

// A name curtain rolls past the aperture. Keep the same sheet at
// both ends of the train, including when the rear cab faces the camera.
export const roll = [
  ['はこね', 'Hakone'],
  ['さがみ', 'Sagami'],
  ['えのしま', 'Enoshima'],
];

export const chuoRoll = [
  ['中央特快', 'Chūō Special Rapid', '#29456a'],
  ['青梅特快', 'Ōme Special Rapid', '#186040'],
  ['通勤特快', 'Commuter Special', '#562075'],
  ['通勤快速', 'Commuter Rapid', '#156344'],
  ['ホリデー快速', 'Holiday Rapid', '#17502d'],
];

// The front class blind on a 201 is a second sign, below the black
// windscreen panel. Leave the destination above it on the chosen route.
function classBlind(ctx, row, title, color) {
  ctx.save();
  ctx.translate(0, 200 * row);
  if (row === 4) {
    ctx.fillStyle = color;
    ctx.fillRect(0, 0, 768, 200);
    ctx.fillStyle = '#3f9ec5';
    ctx.beginPath();
    ctx.moveTo(64, 200);
    ctx.lineTo(424, 98);
    ctx.lineTo(474, 66);
    ctx.lineTo(651, 0);
    ctx.lineTo(742, 0);
    ctx.lineTo(541, 101);
    ctx.lineTo(302, 200);
    ctx.fill();
    ctx.font = '850 72px system-ui';
    ctx.fillStyle = '#fffff2';
    ctx.fillText('ホリデー快速', 384, 76, 705);
    ctx.font = '800 42px system-ui';
    ctx.fillText('HOLIDAY RAPID', 384, 158, 500);
  } else {
    ctx.transform(1, 0, -0.228, 1, 23, 0);
    for (let i = 0; i < 4; i++) {
      const large = !(i % 2);
      ctx.fillStyle = large ? color : row === 2 ? '#71347a' : '#b93b2c';
      ctx.font = (large ? '900 178' : '900 113') + 'px system-ui,sans-serif';
      ctx.fillText(title[i], [123, 263, 467, 614][i], large ? 99 : 133, large ? 189 : 145);
    }
  }
  ctx.restore();
}

export function serviceCurtain(coaches, disposables, chuo = false) {
  const sheetRoll = chuo ? chuoRoll : roll;
  const sheet = document.createElement('canvas');
  sheet.width = 768;
  sheet.height = 200 * sheetRoll.length;
  const ctx = sheet.getContext('2d');
  ctx.textAlign = 'center';
  ctx.textBaseline = 'middle';
  const shade = ctx.createLinearGradient(0, 0, sheet.width, 0);
  shade.addColorStop(0, '#d0c9a2');
  shade.addColorStop(0.1, '#fffcd9');
  shade.addColorStop(0.53, '#fffef4');
  shade.addColorStop(0.9, '#fffed7');
  shade.addColorStop(1, '#c0bda1');
  ctx.fillStyle = shade;
  ctx.fillRect(0, 0, sheet.width, sheet.height);
  for (const [i, [kana, name, color]] of sheetRoll.entries()) {
    if (chuo) {
      classBlind(ctx, i, kana, color);
      continue;
    }
    ctx.fillStyle = '#23444c';
    ctx.font = '700 126px "Hiragino Maru Gothic ProN", system-ui, sans-serif';
    ctx.fillText([...kana].join(' '), 384, i * 200 + 72, 691);
    ctx.fillStyle = '#b94d2d';
    ctx.font = '700 50px system-ui';
    ctx.fillText([...name.toUpperCase()].join(' '), 384, i * 200 + 165, 552);
    ctx.fillStyle = '#b7b597';
    ctx.fillRect(0, i * 200, sheet.width, 2);
  }
  const map = new T.CanvasTexture(sheet);
  map.colorSpace = T.SRGBColorSpace;
  map.wrapT = T.RepeatWrapping;
  map.repeat.y = 1 / sheetRoll.length;
  map.anisotropy = 4;
  const ink = new T.MeshBasicMaterial({ map, toneMapped: false });
  disposables.push(map, ink);
  for (const [i, coach] of [coaches[0], coaches.at(-1)].entries()) {
    const geometry = new T.BufferGeometry();
    const position = [],
      uv = [];
    const s = i ? -1 : 1;
    for (let j = 0; j <= 12; j++) {
      const y = (j - 6) * (chuo ? 0.072 : 0.077);
      for (const k of [-1, 1]) {
        const x = chuo ? 0.274 : -0.104 - 0.069 * k - 0.129 * y * y;
        position.push(
          s * x - (i ? coach.length : 0),
          s * y * coach.width,
          chuo ? 1.604 + k * 0.155 : 1.555 + k * 0.117,
        );
        uv.push(j / 12, 0.5 + 0.495 * k);
      }
    }
    const faces = [];
    for (let a = 0; a < 24; a += 2) faces.push(a, a + 2, a + 3, a, a + 3, a + 1);
    geometry.setIndex(faces);
    geometry.setAttribute('position', new T.Float32BufferAttribute(position, 3));
    geometry.setAttribute('uv', new T.Float32BufferAttribute(uv, 2));
    const board = new T.Mesh(geometry, ink);
    board.name = 'Service curtain';
    coach.body.add(board);
  }
  const advance = (n = 0) => {
    map.offset.y = 1 - (n + 1) / sheetRoll.length;
  };
  advance();
  return advance;
}
