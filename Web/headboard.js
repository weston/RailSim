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

// Chichibu changes the round headboard for seasonal excursions. These
// are original painted designs for the flanged carrier on C58 363.
export const paleoBadges = [
  ['花', 'Blossom', '#913056', '#f2999d', '#ffdac8'],
  ['川', 'River', '#115980', '#58bfbd', '#ecfaf2'],
  ['紅', 'Maple', '#7f2f21', '#db521c', '#ffbd45'],
  ['雪', 'Snow', '#183568', '#4474a7', '#f3f7ff'],
];

function enamel(index) {
  const sheet = document.createElement('canvas');
  sheet.width = sheet.height = 512;
  const g = sheet.getContext('2d');
  const [, name, base, mid, bright] = paleoBadges[index];
  const gold = '#ffe3a6';
  g.translate(256, 256);
  const circle = (x, y, r, paint) => {
    g.beginPath();
    g.arc(x, y, r, 0, Math.PI * 2);
    g.fillStyle = paint;
    g.fill();
  };
  circle(0, 0, 256, base);
  circle(0, 0, 244, gold);
  circle(0, 0, 239, base);
  circle(0, 0, 213, gold);
  circle(0, 0, 210, mid);
  g.save();
  g.beginPath();
  g.arc(0, 0, 210, 0, Math.PI * 2);
  g.clip();
  circle(81, -93, 52, bright);
  const ridge = (x, y, w, color) => {
    g.beginPath();
    g.moveTo(x - w, y + 133);
    g.lineTo(x - w * 0.43, y + 51);
    g.lineTo(x - w * 0.32, y + 58);
    g.lineTo(x, y);
    g.lineTo(x + w * 0.3, y + 65);
    g.lineTo(x + w * 0.44, y + 55);
    g.lineTo(x + w, y + 133);
    g.lineTo(x + w, 245);
    g.lineTo(x - w, 245);
    g.closePath();
    g.fillStyle = color;
    g.fill();
  };
  ridge(16, -102, 228, base);
  ridge(-142, -58, 257, base);
  ridge(187, -43, 261, base);
  if (index === 1) {
    g.beginPath();
    g.moveTo(-15, 15);
    g.bezierCurveTo(201, 48, -125, 54, 137, 134);
    g.lineTo(-123, 134);
    g.bezierCurveTo(-176, 61, 129, 42, -15, 15);
    g.fillStyle = bright;
    g.fill();
  }
  const motif = (x, y, size, theta) => {
    g.save();
    g.translate(x, y);
    g.scale(size, size);
    g.rotate(theta);
    if (index === 0) {
      for (let i = 0; i < 5; i++) {
        g.rotate(Math.PI * 0.4);
        g.beginPath();
        g.moveTo(0, 0);
        g.bezierCurveTo(-28, -21, -21, -50, -6, -52);
        g.lineTo(0, -46);
        g.lineTo(6, -52);
        g.bezierCurveTo(21, -50, 28, -21, 0, 0);
        g.fillStyle = bright;
        g.fill();
      }
      circle(0, 0, 9, gold);
    } else if (index === 2) {
      g.fillStyle = bright;
      for (let k = -3; k <= 3; k++) {
        g.save();
        g.rotate(k * 0.577);
        const h = 69 - 10 * Math.abs(k);
        g.beginPath();
        g.moveTo(0, 6);
        g.lineTo(-11, -0.47 * h);
        g.lineTo(0, -h);
        g.lineTo(11, -0.47 * h);
        g.lineTo(0, 6);
        g.fill();
        g.restore();
      }
      g.fillRect(-2, 2, 4, 37);
    } else {
      g.lineWidth = 6;
      g.strokeStyle = bright;
      g.lineCap = 'round';
      const snow = index === 3;
      for (let k = 0; k < (snow ? 6 : 1); k++) {
        g.rotate(snow ? Math.PI / 3 : 0);
        g.beginPath();
        g.moveTo(-17, -37);
        g.lineTo(0, -23);
        g.lineTo(17, -37);
        if (snow) {
          g.moveTo(0, -52);
          g.lineTo(0, 0);
        }
        g.stroke();
      }
    }
    g.restore();
  };
  motif(-89, -113, 1.184, -0.43);
  motif(-150, -46, 0.657, 0.317);
  motif(143, -47, 0.676, 0.46);
  g.fillStyle = base;
  g.fillRect(-229, 75, 458, 160);
  g.fillStyle = gold;
  g.fillRect(-218, 71, 436, 5);
  g.restore();
  g.textAlign = 'center';
  g.textBaseline = 'middle';
  g.font = '800 48px system-ui';
  g.fillStyle = bright;
  g.fillText(name.toUpperCase(), 0, 116, 307);
  g.font = '700 26px system-ui';
  g.fillStyle = gold;
  g.fillText('C58   363', 0, 165);
  g.font = '700 22px system-ui';
  const title = 'P A L E O    E X P R E S S';
  for (let j = 0; j < title.length; j++) {
    g.save();
    g.rotate((j - (title.length - 1) * 0.5) * 0.071);
    g.fillText(title[j], 0, -226);
    g.restore();
  }
  return sheet;
}

export function excursionPlate(coaches, disposables, inspect) {
  const colors = (inspect ? paleoBadges : paleoBadges.slice(0, 1)).map((_, i) => {
    const map = new T.CanvasTexture(enamel(i));
    map.colorSpace = T.SRGBColorSpace;
    map.anisotropy = 4;
    disposables.push(map);
    return map;
  });
  const face = new T.CircleGeometry(0.354, 64);
  const ink = new T.MeshStandardMaterial({ map: colors[0], roughness: 0.333, metalness: 0.124 });
  face.rotateX(Math.PI / 2);
  face.rotateZ(Math.PI / 2);
  const emblem = new T.Mesh(face, ink);
  disposables.push(face, ink);
  emblem.name = 'Seasonal headboard';
  coaches[0].body.add(emblem);
  const set = (n = 0) => {
    const i = Math.round(n);
    ink.map = colors[i % colors.length];
    // Lift the disc out of the bezelled holder and seat the next one.
    // Keep the carrier, mounting lugs and screws fixed to the boiler.
    const f = n - i,
      r = Math.sin(Math.PI * f);
    emblem.position.set(-0.529 + 0.221 * r * r, 0, 2.339);
    emblem.rotation.x = 0.744 * r;
    emblem.scale.setScalar(1 - 0.111 * r * r);
  };
  set();
  return set;
}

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
