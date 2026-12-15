import * as T from 'three';

// The service hatch in the 4th car is 798 mm from its airport end.
// A drink here never touches the campaign wallet or inventory.
const labels = ['Orange', 'Melon', 'Soda'];
export function skylinerTour(cars) {
  const { vending } = cars[3];
  return {
    title: 'Inside',
    icon: 'coach',
    unit: 'Row',
    label: 'Move along the Skyliner',
    vending,
    choices: [false, false, false],
    motion: {
      id: 'drinks',
      icon: 'drink',
      title: 'Get drink',
      back: 'Take can',
      duration: 1.13,
      shortcut: 'Drinks',
      everyRow: true,
      target: 3,
      labels,
      cue: vendSound,
    },
    path(car, mode) {
      if (mode === 'drinks')
        return {
          car: 3,
          mode,
          count: 3,
          hasMotion: true,
          start: vending,
          distance: 0,
          title: 'Drinks',
          unit: 'Drink',
          label: 'Choose a drink',
          side: -0.641,
          eye: 2.378,
          yaw: -Math.PI / 2,
          tilt: -0.188,
        };
      const { rows, pitch, offset, span, start } = cars[car];
      const first = car === 7 ? span - start - pitch * (rows - 1) : start;
      return {
        car,
        count: rows,
        start: -offset - first + 0.427,
        distance: -pitch * (rows - 1),
        yaw: Math.PI - 0.086,
        tilt: -0.141,
        eye: 2.429,
      };
    },
  };
}

// Synthesised chime, mechanism and the can rolling into the flap.
// Share the game's music and effects preference and audio context.
function vendSound(ctx) {
  const rate = ctx.sampleRate,
    buffer = ctx.createBuffer(1, Math.ceil(rate * 0.971), rate);
  const out = buffer.getChannelData(0);
  let seed = 160,
    click = 0;
  function pulse(t, hz, d) {
    if (t < 0) return 0;
    return Math.min(1, t * 370) * Math.sin(6.283185 * hz * t) * Math.exp(-d * t);
  }
  for (let i = 0; i < out.length; i++) {
    seed = (1664525 * seed + 1013904223) >>> 0;
    click += (seed / 2147483648 - 1 - click) * 0.34;
    const t = i / rate;
    let sound = 0.09 * (pulse(t, 988, 14) + pulse(t - 0.103, 1319, 12));
    for (const [time, weight] of [
      [0.088, 0.32],
      [0.397, 0.48],
      [0.669, 1],
      [0.75, 0.409],
      [0.805, 0.181],
    ]) {
      const q = t - time;
      if (q < 0) continue;
      sound +=
        weight * (0.062 * pulse(q, 416, 46) + 0.051 * pulse(q, 178, 35) + 0.309 * click * Math.exp(-73 * q));
    }
    out[i] = sound;
  }
  return buffer;
}

const palette = [
  ['#ffab22', '#ec4112', '#4b931e', 'みかん'],
  ['#a5d627', '#007661', '#3f9d46', 'メロン'],
  ['#71f6ff', '#185ecc', '#23a8df', 'ソーダ'],
];
function wrapper(i) {
  const [top, bottom, green, title] = palette[i];
  const canvas = document.createElement('canvas');
  canvas.width = 512;
  canvas.height = 320;
  const c = canvas.getContext('2d');
  const swatch = c.createLinearGradient(0, 20, 0, 300);
  swatch.addColorStop(0, top);
  swatch.addColorStop(0.839, bottom);
  c.fillStyle = swatch;
  c.fillRect(0, 0, 512, 320);
  for (const [y, h] of [
    [0, 21],
    [301, 19],
    [26, 3],
    [293, 4],
  ]) {
    c.fillStyle = '#ecedef';
    c.fillRect(0, y, 512, h);
  }
  function disk(x, y, r, color) {
    c.fillStyle = color;
    c.beginPath();
    c.arc(x, y, r, 0, Math.PI * 2);
    c.fill();
  }
  if (i === 2) {
    for (let j = 1; j < 48; j++) {
      const x = (j * 73) % 512,
        y = 41 + ((126 * j) % 244);
      disk(x, y, 4 + (j % 5) * 2, '#ffffff77');
      disk(x - 1.4, y + 1.4, 2 + (j % 5) * 2, '#3996ddb5');
    }
    disk(253, 185, 57, 'white');
    disk(250, 188, 48, green);
    disk(234, 169, 9, 'white');
  } else if (i === 1) {
    c.beginPath();
    c.arc(256, 155, 69, 0, Math.PI);
    c.fillStyle = '#15702c';
    c.fill();
    c.beginPath();
    c.arc(256, 155, 61, 0, Math.PI);
    c.fillStyle = '#fff8bb';
    c.fill();
    for (let j = 0; j < 5; j++) disk(221 + j * 17, 166 + 16 * Math.sin(j * 0.792), 4, green);
    c.lineWidth = 8;
    c.strokeStyle = 'white';
    c.beginPath();
    c.arc(256, 155, 69, 0, Math.PI);
    c.stroke();
  } else {
    disk(256, 183, 59, '#fff7d1');
    for (let j = 0; j < 9; j++) {
      c.beginPath();
      c.moveTo(256, 183);
      c.arc(256, 183, 49, ((j + 0.065) * Math.PI * 2) / 9, ((j + 0.935) * Math.PI * 2) / 9);
      c.fillStyle = '#ff8613';
      c.fill();
    }
    c.fillStyle = green;
    c.beginPath();
    c.ellipse(282, 121, 27, 10, -0.418, 0, Math.PI * 2);
    c.fill();
  }
  c.textAlign = 'center';
  c.fillStyle = 'white';
  c.shadowColor = bottom;
  c.shadowBlur = 7;
  c.font = 'bold 47px sans-serif';
  c.fillText(title, 256, 93, 178);
  c.font = 'italic 800 27px sans-serif';
  c.fillText(labels[i].toUpperCase(), 256, 277, 162);
  for (let j = 0; j < 14; j++) {
    c.fillStyle = '#f6f9ed';
    c.fillRect(69, 73 + 8 * j, 88 - (j % 4) * 5, 4);
    c.fillRect(415 + 4 * j, 165, (j % 2) + 1, 69);
  }
  const map = new T.CanvasTexture(canvas);
  map.colorSpace = T.SRGBColorSpace;
  return map;
}
function can() {
  const line = [
    [0, 0.003],
    [0.031, 0.003],
    [0.033, 0],
    [0.037, 0],
    [0.037, 0.005],
    [0.045, 0.016],
    [0.045, 0.165],
    [0.039, 0.174],
    [0.039, 0.18],
    [0.037, 0.18],
    [0.035, 0.177],
    [0, 0.177],
  ];
  const g = new T.LatheGeometry(
    line.map(([x, y]) => new T.Vector2(x, y - 0.09)),
    24,
  );
  const { position, uv } = g.attributes;
  for (let i = 0; i < uv.count; i++) uv.setY(i, 0.5 + position.getY(i) / 0.18);
  return g;
}
const centre = 0.611,
  base = 1.593;
export function drinksMachine(scene, trash, tour) {
  const x = tour.vending;
  const display = new T.Group();
  display.visible = false;
  scene.add(display);
  const g = can();
  const cans = [],
    keys = [];
  for (let k = 0; k < 3; k++) {
    const map = wrapper(k);
    const finish = new T.MeshStandardMaterial({
      map,
      metalness: 0.243,
      roughness: 0.308,
      emissiveMap: map,
      emissive: 0x666666,
    });
    trash.add(finish);
    trash.add(map);
    const sample = new T.InstancedMesh(g, finish, k === 1 ? 9 : 6);
    sample.name = 'Drink samples ' + labels[k];
    const frame = new T.Matrix4();
    let n = 0;
    for (let j = 0; j < 7; j++) {
      if ((j < 2 ? 0 : j < 5 ? 1 : 2) !== k) continue;
      for (let row = 0; row < 3; row++)
        sample.setMatrixAt(n++, frame.makeTranslation(x + (3 - j) * 0.143, 2.187 + 0.278 * row, 0.627));
    }
    display.add(sample);
    const item = new T.Mesh(g, finish);
    item.name = 'Dispensed ' + labels[k];
    item.visible = false;
    display.add(item);
    cans.push(item);
    const key = new T.MeshStandardMaterial({
      color: palette[k][0],
      emissive: palette[k][1],
      emissiveIntensity: 0.186,
      roughness: 0.411,
    });
    const button = new T.Mesh(new T.CapsuleGeometry(0.041, 0.152, 4, 12), key);
    button.name = 'Drink key ' + labels[k];
    button.rotation.z = Math.PI / 2;
    button.position.set(x + 0.327 * (1 - k), 1.94, 0.692);
    display.add(button);
    keys.push(button);
    trash.add(key);
  }
  // No extra animation loop. Follow the same reversible control and
  // reduced-motion preference used by the seats, doors and luggage.
  function move(index, t) {
    display.visible = index >= 0;
    for (let i = 0; i < 3; i++) {
      const key = keys[i],
        item = cans[i];
      const selected = i === index;
      item.visible = selected && t > 0;
      key.material.emissiveIntensity = selected ? 1.079 : 0.174;
      if (!selected) continue;
      const vend = tour.choices[i];
      key.position.z = 0.692 + (vend && t < 0.24 ? 0.029 * Math.sin((t * Math.PI) / 0.24) : 0);
      if (!item.visible) continue;
      if (vend) {
        const drop = T.MathUtils.clamp((t - 0.304) / 0.292, 0, 1);
        const bounce = Math.max(t - 0.596, 0);
        const ring = Math.exp(-12 * bounce) * Math.abs(Math.sin(37 * bounce));
        item.position.set(
          x + 0.18 * (1 - i) * (1 - drop),
          base + 0.248 * (1 - drop * drop) + 0.049 * ring,
          centre - 0.143 * T.MathUtils.smoothstep(t, 0.436, 0.685),
        );
        item.visible = t > 0.316;
        item.rotation.set(0.019 * ring, 0, Math.PI * 0.5 + 0.065 * ring);
      } else {
        const lift = T.MathUtils.smoothstep(1 - t, 0.029, 0.548);
        item.position.set(
          x + 0.065 * lift,
          base + 0.741 * lift - 1.891 * T.MathUtils.smoothstep(1 - t, 0.67, 1),
          centre - 0.143 - 0.849 * T.MathUtils.smoothstep(1 - t, 0, 0.728),
        );
        item.rotation.set(0.095 * lift, 0.137 * lift, Math.PI * 0.5 * (1 - lift));
      }
    }
  }
  function pick(camera, point) {
    const ray = new T.Raycaster();
    ray.setFromCamera(point, camera);
    // Extend each touch target over the shelf under the can.
    const p = ray.ray.intersectPlane(new T.Plane(new T.Vector3(0, 0, 1), -0.616), new T.Vector3());
    if (!p || Math.abs(p.x - x) > 0.542) return;
    if (p.y > 1.844 && p.y < 2.972) {
      const w = p.y < 2.049 ? 0.161 : 0.213;
      return p.x > x + w ? 0 : p.x < x - w ? 2 : 1;
    }
    if (p.y > 1.15 && p.y < 1.838 && tour.choices.includes(true)) return tour.choices.indexOf(true);
  }
  return { move, pick };
}
