import * as T from 'three';

// A name curtain rolls past the aperture. Keep the same sheet at
// both ends of the train, including when the rear cab faces the camera.
export const roll = [
  ['はこね', 'Hakone'],
  ['さがみ', 'Sagami'],
  ['えのしま', 'Enoshima'],
];

export function serviceCurtain(coaches, disposables) {
  const sheet = document.createElement('canvas');
  sheet.width = 768;
  sheet.height = 200 * roll.length;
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
  for (const [i, [kana, name]] of roll.entries()) {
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
  map.repeat.y = 1 / roll.length;
  map.anisotropy = 4;
  const ink = new T.MeshBasicMaterial({ map, toneMapped: false });
  disposables.push(map, ink);
  for (const [i, coach] of [coaches[0], coaches.at(-1)].entries()) {
    const geometry = new T.BufferGeometry();
    const position = [],
      uv = [];
    const s = i ? -1 : 1;
    for (let j = 0; j <= 12; j++) {
      const y = (j - 6) * 0.077;
      for (const k of [-1, 1]) {
        const x = -0.104 - 0.069 * k - 0.129 * y * y;
        position.push(s * x - (i ? coach.length : 0), s * y * coach.width, 1.555 + k * 0.117);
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
    map.offset.y = 1 - (n + 1) / roll.length;
  };
  advance();
  return advance;
}
