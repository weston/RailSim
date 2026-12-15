import * as T from 'three';

// The two end interiors are built outwards from their respective cabs.
// The deck's LCD locations come directly from the entrance plans.
export function spaciaTour(cars) {
  const rooms = [];
  function stop(car, title, d, eye, side, yaw, tilt, sky = false) {
    const x = sky ? cars[car].skylight : -cars[car].offset - (car === 5 ? cars[car].span - d : d);
    const lamp = { x: x + 0.736 * Math.cos(yaw), side: side - 0.632 * Math.sin(yaw), eye: eye + 0.478 };
    rooms.push({ car, title, x, eye, side, yaw, tilt, sky, lamp, across: { x, eye, side } });
  }
  function deck(car) {
    stop(car, 'Sky window', 0, 2.253, 0.072, Math.PI / 2, 1.493, true);
  }
  stop(0, 'Lounge', 13.395, 2.346, 0.211, 0.024, -0.162);
  stop(0, 'Café', 15.314, 2.525, 1.175, Math.PI * 0.542, -0.118);
  deck(0);
  stop(1, 'Premium', 4.617, 2.457, 0.235, Math.PI - 0.024, -0.246);
  stop(2, 'Standard', 0.584, 2.405, 0, Math.PI, -0.157);
  stop(3, 'Standard', 15.801, 2.463, -0.045, 0.003, -0.174);
  stop(4, 'Box seats', 1.683, 2.181, 0.219, Math.PI / 2, -0.165);
  stop(5, 'Suite', 8.442, 2.34, -0.416, Math.PI + 0.08, -0.175);
  stop(5, 'Compartment', 9.862, 2.21, -0.45, -Math.PI / 2, -0.185);
  deck(5);
  return {
    title: 'Inside',
    icon: 'coach',
    label: 'Explore Spacia X',
    rooms,
    count: rooms.length,
    skylight: true,
    season: 0,
    seasons: ['Spring', 'Summer', 'Autumn', 'Winter'],
    path(car, sky = false) {
      const i = rooms.findIndex((r) => r.car === car && (!sky || r.sky));
      const room = rooms[i];
      return { ...room, start: room.x, initial: Math.round((1000 * i) / (rooms.length - 1)) };
    },
  };
}

// A view up through a canopy. Draw a still only when a child reaches
// an overhead display or changes the season. Both screens share it.
function canopy(canvas, season) {
  let seed = 78535;
  const rnd = () => (seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0) / 4294967296;
  const ctx = canvas.getContext('2d');
  const winter = season === 3,
    blossom = season === 0;
  const blue = ctx.createLinearGradient(0, -50, 270, 485);
  blue.addColorStop(0, ['#0c84d5', '#096dc1', '#0073ca', '#345179'][season]);
  blue.addColorStop(1, ['#d8f5ff', '#adeaed', '#fff3c0', '#c1daef'][season]);
  ctx.fillStyle = blue;
  ctx.fillRect(0, 0, 768, 432);
  const tones = [
    ['#ab4563', '#ee7494', '#f49aaa', '#ffc4ca', '#ffdfde', '#fff6e8'],
    ['#11424b', '#157951', '#3b932d', '#8ccf36', '#b4de45', '#e8f973'],
    ['#8a1b28', '#bd2012', '#ea421b', '#f66d07', '#fc980b', '#ffdd55'],
  ][season];
  function circle(x, y, r, hue) {
    ctx.fillStyle = hue;
    ctx.beginPath();
    ctx.arc(x, y, r, 0, Math.PI * 2);
    ctx.fill();
  }
  for (let i = 0; i < 410; i++) {
    const x = rnd() * 768,
      y = rnd() * 432;
    if (Math.hypot(x - 436, (y - 210) * 1.31) < 102 + rnd() * 125) continue;
    ctx.globalAlpha = 0.028 + 0.162 * rnd();
    circle(x, y, rnd() * 32 + 8, winter || rnd() < 0.165 ? '#ffffff' : tones[Math.floor(rnd() * 6)]);
  }
  ctx.globalAlpha = 1;
  function spray(x, y, a, radius) {
    const scale = 0.55 + rnd();
    for (let i = 0; i < (blossom ? 12 : 9); i++) {
      const phi = rnd() * 6.283,
        d = Math.sqrt(rnd()) * radius;
      const px = x + d * Math.cos(phi),
        py = y + d * Math.sin(phi);
      const hue = tones[Math.min(5, Math.floor(rnd() * 3.46 + i * 0.32))];
      ctx.save();
      ctx.translate(px, py);
      ctx.rotate(a + phi);
      ctx.scale(scale, scale * (0.44 + rnd() * 0.58));
      ctx.fillStyle = hue;
      if (blossom) {
        ctx.beginPath();
        for (let k = 0; k < 5; k++) {
          ctx.rotate(1.256637);
          ctx.moveTo(0, 0);
          ctx.bezierCurveTo(-4, -3, -3, -8, 0, -6.3);
          ctx.bezierCurveTo(3, -8, 4, -3, 0, 0);
        }
        ctx.fill();
        circle(0, 0, 1.472, '#bd4560');
        circle(0.56, 0.4, 0.73, '#ffd66d');
      } else {
        ctx.rotate(-1.61);
        ctx.beginPath();
        for (let k = -3; k <= 3; k++) {
          const size = 13.4 - Math.abs(k) * 2.365;
          ctx.moveTo(0, 0);
          ctx.lineTo(-1.56, -size * 0.48);
          ctx.lineTo(-2.688, -size * 0.51);
          ctx.lineTo(-1.327, -size * 0.62);
          ctx.lineTo(0, -size);
          ctx.lineTo(0.958, -size * 0.637);
          ctx.lineTo(2.139, -size * 0.652);
          ctx.lineTo(1.108, -size * 0.508);
          ctx.lineTo(0, 0);
          ctx.rotate(0.536);
        }
        ctx.fill();
      }
      ctx.restore();
    }
  }
  const twigs = [];
  function limb(x, y, a, l, r, n) {
    const b = a + (rnd() - 0.5) * 0.492;
    const u = x + l * Math.cos(b),
      v = y + l * Math.sin(b);
    ctx.lineCap = 'round';
    ctx.lineWidth = r;
    ctx.strokeStyle = winter ? '#3a465a' : '#402a31';
    ctx.beginPath();
    ctx.moveTo(x, y);
    ctx.quadraticCurveTo(x + l * 0.47 * Math.cos(a), y + l * 0.47 * Math.sin(a), u, v);
    ctx.stroke();
    ctx.strokeStyle = winter ? '#f2faff' : '#986053';
    ctx.lineWidth = winter ? r * 0.75 + 1 : r * 0.131;
    ctx.beginPath();
    ctx.moveTo(x, y - r * 0.316);
    ctx.lineTo(u, v - r * 0.432);
    ctx.stroke();
    if (!n) {
      twigs.push([u, v, b]);
      return;
    }
    limb(u, v, b - 0.122 - rnd() * 0.639, l * (0.568 + 0.257 * rnd()), r * 0.565, n - 1);
    limb(u, v, b + 0.102 + rnd() * 0.549, l * (0.613 + 0.293 * rnd()), r * 0.647, n - 1);
  }
  limb(-43, 403, -0.98, 168, 24, 6);
  limb(-38, 15, 0.324, 173, 17, 5);
  limb(826, -37, 2.245, 211, 31, 6);
  limb(833, 427, 3.232, 126, 15, 5);
  if (!winter) for (const [x, y, a] of twigs) spray(x, y, a, 16 + 24 * rnd());
  else
    for (let i = 0; i < 512; i++)
      circle(rnd() * 768, rnd() * 432, 0.53 + Math.pow(rnd(), 6) * 3.1, i % 3 ? '#ffffffbf' : '#ffffffe6');
  const sun = ctx.createRadialGradient(463, 193, 7, 463, 193, 155);
  sun.addColorStop(0, '#fffef7');
  sun.addColorStop(0.19, '#fff7c7a6');
  sun.addColorStop(1, '#ffe8b200');
  ctx.fillStyle = sun;
  ctx.fillRect(0, 0, 768, 432);
}

export function ceilingArt(scene, trash, cars) {
  let current;
  const canvas = document.createElement('canvas');
  canvas.width = 768;
  canvas.height = 432;
  const map = new T.CanvasTexture(canvas);
  map.colorSpace = T.SRGBColorSpace;
  const glass = new T.MeshBasicMaterial({ map, side: T.DoubleSide, toneMapped: false, fog: false });
  trash.add(map);
  trash.add(glass);
  const ray = new T.Raycaster();
  const screens = cars
    .filter((c) => c.skylight !== undefined)
    .map((c) => {
      const plane = new T.Mesh(new T.PlaneGeometry(0.946, 0.541), glass);
      plane.position.set(c.skylight, 3.184, 0);
      plane.rotation.x = -Math.PI / 2;
      plane.name = 'Sky window';
      plane.visible = false;
      scene.add(plane);
      return plane;
    });
  return {
    frame(room, season) {
      for (const screen of screens) screen.visible = !!room;
      if (!room || season === current) return;
      canopy(canvas, season);
      map.needsUpdate = true;
      current = season;
    },
    pick(camera, point) {
      ray.setFromCamera(point, camera);
      if (ray.intersectObjects(screens, false).length) return 0;
    },
  };
}
