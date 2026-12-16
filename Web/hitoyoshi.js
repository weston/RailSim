import * as T from 'three';
import { roomList, roomTour } from './rooms.js';

const cards = [
  ['Kuma River', '#16716c', '#4e9491', '#dd392c'],
  ['Cherry blossom', '#993941', '#da7e7f', '#285191'],
  ['Mountain pass', '#343253', '#596898', '#bd352a'],
];
export function hitoyoshiTour(cars) {
  const { rooms, stop } = roomList(cars),
    pi = Math.PI;
  stop(1, 'Maple lounge', 3.543, 2.32, 0, 0, -0.127);
  stop(1, 'Brass arches', 7.693, 2.736, 0.016, pi - 0.031, 0.236);
  stop(1, 'Window table', 10.07, 2.272, 0.073, pi * 0.5, -0.195);
  stop(2, 'Library', 7.81, 2.766, -0.671, 0.174, -0.039);
  stop(2, 'Green checks', 4.606, 2.208, -0.055, -1.571, -0.196);
  stop(2, 'Buffet', 15.43, 2.454, -0.358, pi + 0.527, -0.07);
  stop(2, 'Stamp desk', 17.294, 2.822, -0.341, pi * 0.5, -0.881, { stamp: true });
  stop(3, 'Rosewood seats', 5.451, 2.403, 0, pi + 0.013, -0.095);
  stop(3, 'Rear lounge', 15.752, 2.424, 0, pi, -0.163);
  stop(3, 'Little red chair', 19.165, 1.837, 0.191, pi, 0.016);
  return roomTour('SL Hitoyoshi', rooms, {
    startCar: 1,
    firstNumber: 0,
    pass: 'kuma',
    stopAt: 'stamp',
    souvenirs: cards.map((c) => c[0]),
    design: 0,
  });
}

// A print on warm paper. Keep the ink on its own plane so it appears
// at the instant of contact and stays when the stamp lifts away.
function stationery(ink) {
  const canvas = document.createElement('canvas');
  canvas.width = ink ? 512 : 1280;
  canvas.height = ink ? 512 : 760;
  const tex = new T.CanvasTexture(canvas);
  tex.colorSpace = T.SRGBColorSpace;
  return tex;
}
function illustrate(card, ink, index) {
  const [title, dark, mid, red] = cards[index];
  const sheet = card.image,
    g = sheet.getContext('2d');
  let rng = 58654;
  const rand = () => {
    rng = (Math.imul(1103515245, rng) + 12345) >>> 0;
    return rng / 4294967296;
  };
  function circle(p, x, y, r, color) {
    p.fillStyle = color;
    p.beginPath();
    p.arc(x, y, r, 0, Math.PI * 2);
    p.fill();
  }
  const label = (ctx, x, y, text, font, color) => {
    ctx.font = font;
    ctx.fillStyle = color;
    ctx.textAlign = 'center';
    ctx.fillText(text, x, y);
  };
  g.fillStyle = '#ffefc5';
  g.fillRect(0, 0, 1280, 760);
  g.strokeStyle = dark;
  g.lineWidth = 6;
  g.strokeRect(31, 31, 1218, 698);
  g.lineWidth = 2;
  g.strokeRect(43, 43, 1194, 674);
  g.lineWidth = 3;
  for (const y of [169, 645]) {
    g.beginPath();
    g.moveTo(64, y);
    g.lineTo(1216, y);
    g.stroke();
  }
  label(g, 640, 134, 'S L   H I T O Y O S H I', 'bold 82px Georgia,serif', dark);
  label(g, 266, 696, 'KYUSHU    /    58654', 'bold 34px Georgia,serif', dark);
  label(g, 924, 696, title.toUpperCase(), 'bold 34px Georgia,serif', dark);
  g.save();
  g.beginPath();
  g.rect(65, 193, 713, 429);
  g.clip();
  circle(g, 577, 316, 73, index === 2 ? '#d6a661' : '#ea6743');
  for (let j = 0; j < 4; j++) {
    g.fillStyle = j % 2 ? mid : dark;
    g.globalAlpha = 0.28 + j * 0.147;
    g.beginPath();
    g.moveTo(63, 625);
    for (let i = 0; i <= 44; i++)
      g.lineTo(
        63 + 17 * i,
        376 + j * 43 - Math.sin(i * 0.159 + j * 2) * (index === 2 ? 86 : 49) + rand() * 32,
      );
    g.lineTo(820, 625);
    g.fill();
  }
  g.globalAlpha = 1;
  if (index === 1) {
    for (let i = 0; i < 124; i++)
      circle(g, 69 + rand() * 204, 242 + rand() * 216, 9 + rand() * 22, i % 2 ? '#ffaf9d' : mid);
  }
  if (index === 2) {
    for (let x = 73; x < 480; x += 25) {
      const y = 280 + rand() * 105;
      g.fillStyle = dark;
      g.beginPath();
      g.moveTo(x, y);
      g.lineTo(x + 23, y + 104);
      g.lineTo(x - 26, y + 117);
      g.fill();
    }
  }
  g.fillStyle = mid;
  g.fillRect(65, 498, 713, 140);
  for (let i = 0; i < 64; i++) {
    g.fillStyle = i % 3 ? '#d7ce95' : '#ffe4c2';
    g.fillRect(rand() * 800, 512 + rand() * 126, rand() * 113, rand() * 5 + 1);
  }
  g.fillStyle = dark;
  g.fillRect(54, 439, 752, 31);
  for (let i = 0; i < 3; i++) {
    let x = 180 + i * 240;
    g.fillRect(x - 22, 468, 44, 111);
    g.beginPath();
    g.moveTo(x - 82, 458);
    g.lineTo(x, 533);
    g.lineTo(x + 82, 458);
    g.fill();
  }
  for (let i = 0; i < 3; i++) {
    const x = 32 + i * 151;
    g.fillRect(x, 368, 144, 62);
    for (let j = 0; j < 5; j++) {
      g.fillStyle = '#fff2cb';
      g.fillRect(x + 8 + j * 27, 379, 18, 24);
      g.fillStyle = dark;
    }
    for (let j = 0; j < 2; j++) circle(g, x + 21 + j * 101, 430, 12, dark);
  }
  // Silhouette with the three coupled wheels and the small pilot.
  g.fillRect(484, 376, 62, 46);
  g.fillRect(552, 341, 62, 81);
  g.fillRect(609, 365, 95, 54);
  g.fillRect(545, 337, 76, 11);
  g.fillRect(678, 337, 21, 45);
  g.fillRect(675, 329, 28, 12);
  circle(g, 642, 368, 19, dark);
  g.fillRect(474, 411, 250, 12);
  g.fillStyle = '#fff2cb';
  g.fillRect(562, 351, 38, 27);
  for (let i = 0; i < 3; i++) circle(g, 581 + i * 36, 423, 17, dark);
  for (let i = 0; i < 4; i++) circle(g, [494, 514, 534, 693][i], 432, 9, dark);
  for (let i = 0; i < 24; i++) {
    g.globalAlpha = 0.75 - i * 0.028;
    circle(g, 688 - i * 14, 319 - 87 * (1 - Math.exp(-i * 0.19)) + rand() * 23, 17 + i * 1.31, dark);
  }
  g.restore();
  g.lineWidth = 4;
  g.setLineDash([8, 11]);
  g.beginPath();
  g.arc(1002, 408, 175, 0, Math.PI * 2);
  g.stroke();
  g.setLineDash([]);
  label(g, 1002, 431, '86', 'italic 91px Georgia,serif', '#c5ab7f');
  g.globalAlpha = 0.145;
  for (let i = 0; i < 27800; i++) {
    g.fillStyle = rand() < 0.62 ? '#96593e' : '#fff';
    g.fillRect(rand() * 1280, rand() * 760, 1 + rand() * 2, 1.7);
  }
  g.globalAlpha = 1;
  card.needsUpdate = true;
  const a = ink.image.getContext('2d');
  a.clearRect(0, 0, 512, 512);
  a.strokeStyle = red;
  for (let r of [233, 213, 154]) {
    a.lineWidth = r === 233 ? 13 : 5;
    a.beginPath();
    a.arc(256, 256, r, 0, Math.PI * 2);
    a.stroke();
  }
  const word = 'SL HITOYOSHI';
  for (let j = 0; j < word.length; j++) {
    a.save();
    a.translate(256, 256);
    a.rotate((j - (word.length - 1) * 0.5) * 0.198);
    label(a, 0, -169, word[j], 'bold 41px Georgia,serif', red);
    a.restore();
  }
  for (let k of [-1, 1]) {
    circle(a, 256 + k * 184, 272, 14, red);
    a.lineWidth = 23;
    a.beginPath();
    a.moveTo(256 + k * 118, 315);
    a.bezierCurveTo(256 + k * 55, 304, 256 + k * 68, 157, 256, 157);
    a.stroke();
    a.beginPath();
    a.moveTo(256 + k * 73, 321);
    a.quadraticCurveTo(256 + k * 27, 350, 256, 305);
    a.stroke();
  }
  label(a, 256, 449, '58654', 'bold 46px Georgia,serif', red);
  for (let i = 0; i < 7400; i++) a.clearRect(rand() * 512, rand() * 512, 1 + rand() * 2, 1 + rand());
  ink.needsUpdate = true;
}

function makeDesk(x, scene, trash) {
  const desk = new T.Group();
  desk.name = 'Hitoyoshi stamp desk';
  desk.position.set(x, 2.118, -0.92);
  scene.add(desk);
  const paper = stationery(false),
    ink = stationery(true);
  trash.add(paper);
  trash.add(ink);
  const color = (rgb, metal = 0, rough = 0.57) =>
    new T.MeshStandardMaterial({ color: rgb, metalness: metal, roughness: rough });
  function piece(parent, geometry, material, x, y, z) {
    const part = new T.Mesh(geometry, material);
    trash.add(part.geometry);
    trash.add(part.material);
    part.position.set(x, y, z);
    part.castShadow = part.receiveShadow = true;
    parent.add(part);
    return part;
  }
  function cylinder(parent, r, b, h, material, x, y, z) {
    return piece(parent, new T.CylinderGeometry(r, b, h, 32), material, x, y, z);
  }
  const brass = color(0xe6b05d, 0.66, 0.26);
  piece(desk, new T.BoxGeometry(0.686, 0.008, 0.435), color(0x553a32), 0, 0.005, 0);
  piece(desk, new T.BoxGeometry(0.679, 0.003, 0.427), color(0x233e38), 0, 0.011, 0);
  const ticket = new T.Group();
  desk.add(ticket);
  piece(ticket, new T.BoxGeometry(0.424, 0.002, 0.2518), color(0xdfc693), 0, -0.001, 0);
  piece(
    ticket,
    new T.PlaneGeometry(0.424, 0.2518),
    new T.MeshBasicMaterial({ map: paper }),
    0,
    0.0001,
    0,
  ).rotation.x = -Math.PI / 2;
  const mark = piece(
    ticket,
    new T.PlaneGeometry(0.126, 0.126),
    new T.MeshBasicMaterial({ map: ink, transparent: true, depthWrite: false }),
    0.12,
    0.0007,
    0.009,
  );
  mark.rotation.set(-Math.PI / 2, -0.128, 0, 'YXZ');
  mark.castShadow = false;
  mark.name = 'Hitoyoshi seal';
  const tool = new T.Group();
  tool.name = 'Wooden stamp';
  desk.add(tool);
  cylinder(tool, 0.062, 0.062, 0.011, color(0x441617), 0, 0.006, 0);
  cylinder(tool, 0.067, 0.067, 0.019, brass, 0, 0.019, 0);
  cylinder(tool, 0.058, 0.067, 0.033, color(0x732f19), 0, 0.044, 0);
  cylinder(tool, 0.051, 0.059, 0.004, brass, 0, 0.061, 0);
  cylinder(tool, 0.018, 0.035, 0.049, color(0x321407), 0, 0.085, 0);
  cylinder(tool, 0.022, 0.022, 0.013, brass, 0, 0.104, 0);
  const handle = piece(tool, new T.SphereGeometry(0.041, 32, 18), color(0x72200e, 0.057, 0.234), 0, 0.143, 0);
  handle.scale.y = 1.12;
  cylinder(tool, 0.023, 0.022, 0.004, brass, 0, 0.182, 0);
  cylinder(tool, 0.021, 0.02, 0.003, color(0x421e15), 0, 0.185, 0);
  cylinder(desk, 0.083, 0.083, 0.021, brass, 0.215, 0.024, 0);
  cylinder(desk, 0.08, 0.079, 0.005, color(0x211919), 0.215, 0.036, 0);
  const pad = cylinder(desk, 0.073, 0.073, 0.006, color(0xa22a19), 0.215, 0.041, 0);
  return { desk, paper, ink, pad, tool, ticket, mark };
}
export function stampDesk(cars, scene, trash) {
  const x = -cars[2].offset - 17.294,
    s = T.MathUtils.smoothstep;
  let props,
    design = -1,
    last = -1;
  const hitBox = new T.Box3(new T.Vector3(x - 0.368, 2.101, -1.143), new T.Vector3(x + 0.363, 2.481, -0.694));
  return {
    press(active, t, card) {
      if (!active && !props) return false;
      props ??= makeDesk(x, scene, trash);
      const { desk, tool, paper, ink, pad, ticket, mark } = props;
      const changed = desk.visible !== !!active || last !== t || design !== card;
      desk.visible = !!active;
      if (!active) return changed;
      if (design !== card) {
        illustrate(paper, ink, card);
        pad.material.color.set(cards[card][3]);
        design = card;
      }
      last = t;
      const over = s(t, 0.08, 0.355) - s(t, 0.579, 0.847);
      const lift = s(t, 0, 0.173) - s(t, 0.358, 0.469) + s(t, 0.492, 0.588) - s(t, 0.794, 0.916);
      const show = s(t, 0.725, 1);
      tool.position.set(0.215 - 0.171 * over, 0.044 - 0.028 * over + 0.161 * lift, 0.009 * over);
      tool.rotation.z = -0.114 * Math.sin(over * Math.PI);
      ticket.position.set(-0.076 + 0.067 * show, 0.016 + 0.148 * show, 0.137 * show);
      ticket.rotation.set(0.002 + show * 0.626, -0.076 * show, -0.034 * show);
      ticket.scale.setScalar(1 - 0.052 * show);
      mark.visible = t >= 0.467;
      return changed;
    },
    hit(ray) {
      return props?.desk.visible && ray.intersectsBox(hitBox);
    },
  };
}

const sounds = new WeakMap();
export function stampSound(ctx) {
  if (sounds.has(ctx)) return sounds.get(ctx);
  const rate = ctx.sampleRate;
  const result = ctx.createBuffer(1, Math.round(rate * 1.244), rate);
  const data = result.getChannelData(0);
  for (const [start, frequency, amp] of [
    [0.567, 113, 0.352],
    [0.57, 247, 0.21],
    [1.104, 363, 0.124],
  ]) {
    let seed = 179;
    for (let i = 0; i < rate * 0.128; i++) {
      const t = i / rate;
      seed = (Math.imul(1664525, seed) + 1013904223) >>> 0;
      const tap =
        Math.sin(t * Math.PI * 2 * frequency) + 0.713 * (seed / 4294967296 - 0.5) * Math.exp(-98 * t);
      data[i + Math.round(start * rate)] += tap * amp * Math.min(t * 2700, 1) * Math.exp(-45 * t);
    }
  }
  sounds.set(ctx, result);
  return result;
}
