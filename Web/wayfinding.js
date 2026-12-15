// Original platform artwork. These labels describe the same city hubs as
// the network. A custom junction retains its player's name.
export const stationNames = {
  Tokyo: '東京',
  Yokohama: '横浜',
  Chiba: '千葉',
  Narita: '成田',
  Omiya: '大宮',
  Takasaki: '高崎',
  Sendai: '仙台',
  Morioka: '盛岡',
  Akita: '秋田',
  Aomori: '青森',
  Hakodate: '函館',
  Sapporo: '札幌',
  Asahikawa: '旭川',
  Wakkanai: '稚内',
  Kushiro: '釧路',
  Shibecha: '標茶',
  Niigata: '新潟',
  Nagano: '長野',
  Toyama: '富山',
  Kanazawa: '金沢',
  Tsuruga: '敦賀',
  Kofu: '甲府',
  Matsumoto: '松本',
  Shizuoka: '静岡',
  Nagoya: '名古屋',
  Kyoto: '京都',
  Osaka: '大阪',
  Kobe: '神戸',
  Okayama: '岡山',
  Hiroshima: '広島',
  Kokura: '小倉',
  Hakata: '博多',
  Kumamoto: '熊本',
  Kagoshima: '鹿児島',
  Nagasaki: '長崎',
  Beppu: '別府',
  Takamatsu: '高松',
  Matsuyama: '松山',
  Kochi: '高知',
  Tottori: '鳥取',
  Yonago: '米子',
  Wakayama: '和歌山',
  Nara: '奈良',
  Aobane: '青羽',
  Hinode: '日ノ出',
};
export function stationSign(canvas, city, next, band = '#125b51') {
  canvas.width = 1024;
  canvas.height = 288;
  const c = canvas.getContext('2d');
  c.fillStyle = '#f4f6ee';
  c.fillRect(0, 0, 1024, 288);
  c.fillStyle = '#18303a';
  c.textAlign = 'center';
  if (stationNames[city]) {
    c.font = '700 104px system-ui,sans-serif';
    c.fillText(stationNames[city], 512, 106, 932);
  }
  c.font = stationNames[city] ? '600 52px system-ui' : '700 78px system-ui';
  c.fillText(city, 512, stationNames[city] ? 168 : 112, 924);
  c.fillStyle = band;
  c.fillRect(0, 186, 1024, 102);
  c.fillStyle = '#fffffd';
  c.font = '650 46px system-ui';
  c.fillText(next + '  ' + (stationNames[next] || '') + '     →', 512, 251, 954);
  return canvas;
}

// Pixel regions are shared with buildPlatform() in Platform.cpp.
export function fixtures(canvas, from = 'Aobane', to = 'Hinode', service = 'Midori', code = '01') {
  canvas.width = 1536;
  canvas.height = 1024;
  const c = canvas.getContext('2d');
  const ink = '#182333',
    white = '#f5f7ec',
    mint = '#95efcf',
    lime = '#067c71',
    amber = '#ffc664';
  function rect(x, y, w, h, color) {
    c.fillStyle = color;
    c.fillRect(x, y, w, h);
  }
  function draw(str, x, y, size, color = white, w = 480, center = false) {
    c.textAlign = center ? 'center' : 'left';
    c.font = '650 ' + size + 'px system-ui,sans-serif';
    c.fillStyle = color;
    c.fillText(str, x, y, w);
  }
  function circle(x, y, r, color) {
    c.fillStyle = color;
    c.beginPath();
    c.arc(x, y, r, 0, Math.PI * 2);
    c.fill();
  }
  rect(0, 0, 1536, 1024, ink);
  // Reversing direction also reverses the departure board at the other end.
  for (const [i, name] of [to, from].entries()) {
    const y = i * 200;
    rect(0, y, 1024, 62, '#28394b');
    rect(0, y, 86, 62, lime);
    draw('1', 43, y + 50, 50, white, 80, true);
    draw('発車   Departures', 104, y + 45, 36, white, 390);
    draw(service, 520, y + 44, 32, '#cee2f3', 480);
    draw(code, 28, y + 146, 60, amber, 206);
    draw(stationNames[name] || '行先', 259, y + 150, 74, mint, 345);
    draw(name, 625, y + 146, 62, white, 372);
    for (let dy = 63; dy < 200; dy += 4) rect(0, y + dy, 1024, 1, '#00000048');
    for (let dx = 1; dx < 1024; dx += 4) rect(dx, y + 63, 1, 134, '#00000038');
  }
  rect(0, 400, 256, 256, lime);
  draw('1', 128, 587, 188, white, 211, true);
  draw('のりば', 128, 633, 32, white, 183, true);
  rect(256, 400, 512, 256, '#f6bf35');
  draw('出口', 407, 530, 104, ink, 251, true);
  draw('Exit', 405, 613, 72, ink, 231, true);
  draw('↑', 627, 575, 161, ink, 197, true);
  rect(768, 400, 256, 256, '#d74b37');
  draw('SOS', 898, 516, 78, white, 220, true);
  draw('非常停止', 898, 587, 46, white, 216, true);
  // Seasonal rail posters. Original layered illustrations, no branding.
  for (let i = 0; i < 2; i++) {
    const x = i * 512;
    const g = c.createLinearGradient(x, 656, x + 220, 1024);
    g.addColorStop(0, i ? '#314d66' : '#5bbfc3');
    g.addColorStop(1, i ? '#ecaf95' : '#bee8c6');
    rect(x, 656, 512, 368, g);
    circle(x + 376, 784, 52, i ? '#ffe8cf' : '#edf491');
    for (let k = 0; k < 5; k++) {
      c.fillStyle = ['#dfd8cb', '#83a6b1', '#628d97', '#376879', '#134555'][k];
      c.beginPath();
      c.moveTo(x, 1024);
      for (let j = 0; j <= 64; j++) {
        c.lineTo(
          x + 8 * j,
          877 + k * 34 - 126 * Math.exp(-(((j - 41 + 9 * k) / 13) ** 2)) + 14 * Math.cos(j * 0.29 + k),
        );
      }
      c.lineTo(x + 512, 1024);
      c.fill();
    }
    draw(i ? '海と旅' : '山と旅', x + 24, 755, 70, white, 267);
    draw(i ? 'Pacific Coast' : 'Alpine Route', x + 25, 799, 31, white, 227);
  }
  // Drinks cabinet with lit product rows, price strips, reader and bin.
  rect(1024, 0, 512, 896, '#d4e0dc');
  rect(1037, 12, 486, 450, '#1e3444');
  const shades = ['#0d5e8a', '#e17847', '#5daac3', '#258967', '#e6d686', '#bb4554', '#424751'];
  for (let j = 0; j < 3; j++) {
    const top = 25 + j * 145;
    rect(1045, top, 470, 137, '#f4ffff');
    for (let k = 0; k < 9; k++) {
      const x = 1050 + k * 52;
      const color = shades[(k + 4 * j + Math.floor(k / 2)) % shades.length];
      const can = (j + k) % 4 === 0;
      const y = top + (can ? 42 : 19);
      rect(x + 11, y - 10, 20, 18, color);
      rect(x + 4, y, 36, top + 97 - y, color);
      rect(x + 8, y, 5, top + 97 - y, '#ffffff52');
      rect(x + 5, y + 12, 34, 18, '#f0eee8');
      rect(x + 10, y + 14, 20, 6, color);
      rect(x + 3, top + 102, 38, 9, ink);
      rect(x + 6, top + 120, 33, 11, j === 2 ? '#fa7446' : '#2f9ceb');
    }
  }
  rect(1040, 474, 192, 404, '#234d76');
  draw('水', 1135, 669, 146, white, 146, true);
  draw('WATER', 1135, 739, 35, white, 158, true);
  rect(1282, 482, 223, 131, ink);
  rect(1296, 500, 100, 41, '#247d68');
  draw('¥ 120', 1306, 532, 25, mint, 76);
  circle(1454, 547, 34, amber);
  circle(1454, 547, 27, '#3b4349');
  rect(1280, 687, 224, 135, '#233849');
  rect(1292, 698, 200, 96, '#0b1923');
  rect(1024, 896, 512, 128, '#0c6469');
  draw('▲      乗車口    Board here', 1280, 980, 44, white, 462, true);
  return canvas;
}

// Count distinct runs of underground track, using the modelled length.
// No real tunnel name is implied by this game's compressed approach.
export function portalLocation({ profile, reverse }, segment) {
  const inside = (i) => profile[i]?.[2] === 2;
  if (!inside(segment)) return null;
  let from = segment,
    to = segment;
  while (inside(from - 1)) from--;
  while (inside(to + 1)) to++;
  let number = 1;
  if (reverse) {
    for (let i = to + 1; i < profile.length; i++) if (inside(i) && !inside(i - 1)) number++;
  } else {
    for (let i = 0; i < from; i++) if (inside(i) && !inside(i - 1)) number++;
  }
  return { number, length: (to - from + 1) * 160 };
}

export function portalSign(canvas, run, id) {
  const { number, length } = portalLocation(run, id);
  canvas.width = 768;
  canvas.height = 166;
  const ctx = canvas.getContext('2d');
  ctx.fillStyle = '#122529';
  ctx.fillRect(0, 0, 768, 166);
  ctx.strokeStyle = '#8ea6a3';
  ctx.lineWidth = 3;
  ctx.strokeRect(4, 4, 760, 158);
  ctx.fillStyle = '#fff8e6';
  ctx.textAlign = 'center';
  ctx.font = '650 76px system-ui,sans-serif';
  ctx.fillText('第 ' + number + ' トンネル', 384, 87, 704);
  ctx.font = '640 41px system-ui,sans-serif';
  ctx.fillText(
    'TUNNEL  ' + String(number).padStart(2, '0') + '    •    ' + length.toLocaleString('en-US') + ' m',
    384,
    139,
  );
  return canvas;
}
