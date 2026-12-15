import { Color, MathUtils } from 'three';
import { roomList, roomTour } from './rooms.js';

export function ginzaTour(cars, retro) {
  const { rooms, stop } = roomList(cars);
  stop(0, 'Aisle', 3.22, 2.56, 0.083, Math.PI - 0.054, -0.104);
  stop(0, retro ? 'Side lamps' : 'Priority seats', 14.729, 2.688, 0.594, 1.075, -0.166, { bulb: true });
  stop(1, retro ? 'Woodwork' : 'Brick seats', 4.243, 2.584, 0.327, 2.316, -0.297);
  stop(2, 'Hanging straps', 11.897, 2.352, 0.452, 0.541, 0.112);
  stop(3, retro ? 'Open bay' : 'Bench', 2.139, 2.441, 0.338, 1.082, -0.19);
  stop(4, 'End window', 12.421, 2.379, -0.036, 3.615, -0.041);
  stop(5, 'Cab window', 12.247, 2.637, 0.286, Math.PI - 0.115, -0.123);
  return roomTour(
    retro ? 'Ginza Retro' : 'Ginza 08',
    rooms,
    retro ? { lamps: true, stopAt: 'bulb' } : { doorTest: true },
  );
}

// On special runs, sets 39 and 40 can dim the overhead strips and light
// the little wall lamps. Keep the effect local to the inspection model.
export function ginzaLights(train, ceiling, downlight) {
  const panels = new Set(),
    fixtures = new Set(),
    sconces = [];
  train.traverse((o) => {
    if (o.material?.name === 'StripLamp') panels.add(o.material);
    if (o.material?.name === 'DeckLamp') {
      fixtures.add(o.material);
      sconces.push(o);
    }
  });
  const warm = new Color(0xff9c44),
    neutral = downlight.color.clone();
  return {
    hit(ray) {
      return ray.intersectObjects(sconces, false).some((p) => p.distance < 3.6);
    },
    set(room, motion, scene) {
      const dim = room ? MathUtils.smoothstep(motion, 0, 0.61) : 0;
      const light = room ? MathUtils.smoothstep(motion, 0.36, 1) : 0;
      for (const m of panels) {
        m.emissiveIntensity = 3.1 * (1 - dim);
        m.color.setHex(0xfff9ee).multiplyScalar(1 - 0.895 * dim);
      }
      for (const m of fixtures) {
        m.emissive.copy(warm);
        m.emissiveIntensity = light * 5.12;
      }
      downlight.color.copy(neutral).lerp(warm, light);
      if (!room) return;
      ceiling.intensity *= 1 - 0.5 * dim;
      scene.environmentIntensity *= 1 - 0.728 * dim;
      if (room.bulb) {
        downlight.position.x = MathUtils.lerp(room.lamp.x, room.x + 0.905, light);
        downlight.position.y = MathUtils.lerp(room.lamp.eye, 2.56, light);
        downlight.position.z = MathUtils.lerp(room.lamp.side, -0.856, light);
      }
      downlight.intensity = downlight.intensity * (1 - dim) + light * (room.bulb ? 0.405 : 0.614);
    },
  };
}

export function brickSeats(name) {
  // Broken courses of warm brick and ochre in the orange upholstery.
  const orange = name === 'GoldWeave';
  return `
    vec2 tile=vec2(vTuft.x,(vTuft.z+abs(vTuft.y)*.77))*vec2(11.7,19.25);
    float edge=length(fwidth(tile));
    tile.x+=floor(tile.y)*.5;
    vec2 t=abs(fract(tile)-.5);
    float yarn=fract(43.21*fract(.423*floor(tile.x)+.284*floor(tile.y)));
    float face=(1.-smoothstep(.443,.488,max(t.x,t.y)))*(1.-smoothstep(.29,1.06,edge));
    diffuseColor.rgb*=.825+.157*smoothstep(1.42,2.19,vTuft.z);
    diffuseColor.rgb=mix(diffuseColor.rgb,mix(${orange ? 'vec3(.452,.073,.017),vec3(.983,.352,.043)' : 'vec3(.33,.011,.034),vec3(.649,.031,.088)'},yarn),.77*face);
  `;
}

export function retroVelvet() {
  return `
    vec2 nap=vec2(vTuft.x, vTuft.z+abs(vTuft.y)*.811)*91.;
    float speck=sin(nap.y*3.13)*sin(nap.x*3.14);
    diffuseColor.rgb*=.791+.172*smoothstep(1.59,2.19,vTuft.z)+.193*speck*(1.-smoothstep(.352,1.27,length(fwidth(nap))));
  `;
}
// Original travel posters for the overhead racks. Keep them on the
// existing number atlas, which is regenerated with the train's ticket.
export function ginzaPosters(g) {
  for (let i = 0; i < 3; i++) {
    g.save();
    g.translate(2 + i * 340, 516);
    g.beginPath();
    g.rect(0, 0, 336, 132);
    g.clip();
    const sky = g.createLinearGradient(0, 0, 0, 132);
    sky.addColorStop(0, ['#9dcad9', '#dd682d', '#142e48'][i]);
    sky.addColorStop(1, ['#fff4d1', '#ffeaa3', '#a57dde'][i]);
    g.fillStyle = sky;
    g.fillRect(0, 0, 336, 132);
    const disc = (x, y, r, color) => {
      g.fillStyle = color;
      g.beginPath();
      g.arc(x, y, r, 0, Math.PI * 2);
      g.fill();
    };
    disc(i === 0 ? 97 : 158, 36, i === 1 ? 27 : 19, i === 0 ? '#db383b' : '#fff5cc');
    if (i === 1) {
      for (let j = 0; j < 3; j++) {
        g.fillStyle = ['#275479', '#256784', '#0c365d'][j];
        g.beginPath();
        g.moveTo(0, 134);
        for (let x = 0; x < 236; x++) {
          const y = j
            ? 91 + j * 12 + 5 * Math.sin(0.06 * x + 3 * j) + 4 * Math.sin(0.127 * x)
            : 30 + Math.max(0, Math.abs(x - 95) - 15) * 0.685 + Math.sin(0.34 * x);
          g.lineTo(x, y);
        }
        g.lineTo(234, 136);
        g.fill();
      }
      g.fillStyle = '#fff5ee';
      g.beginPath();
      g.moveTo(51, 52);
      for (const [x, y] of [
        [81, 29],
        [110, 29],
        [139, 51],
        [104, 43],
        [111, 58],
        [84, 40],
        [73, 50],
        [77, 41],
      ])
        g.lineTo(x, y);
      g.fill();
    } else {
      for (let j = 0; j < 2; j++) {
        for (let k = 0; k < 17; k++) {
          const top = 66 + j * 26 + 22 * Math.sin(k * 3.79 - j);
          const x = k * 15 - 6 * j;
          g.fillStyle = i === 0 ? (j ? '#31445b' : '#726e71') : j ? '#18183c' : '#533471';
          g.fillRect(x, top, 14, 134 - top);
          g.fillStyle = i === 0 ? '#b8bfaa' : '#ffd278';
          for (let h = 0; h < 10; h++)
            if ((h + 3 * k) % 5) g.fillRect(x + 3 + (h % 2) * 6, top + 4 + Math.floor(h / 2) * 9, 3, 5);
        }
      }
      if (i === 0) {
        g.fillStyle = '#b4271c';
        g.fillRect(55, 12, 4, 71);
        for (let j = 0; j < 3; j++) g.fillRect(50 - 3 * j, 43 + 19 * j, 14 + 6 * j, 5);
        for (let j = -1; j <= 1; j += 2) {
          g.beginPath();
          g.moveTo(56 + j, 36);
          g.lineTo(56 + j * 22, 100);
          g.lineTo(56 + j * 13, 100);
          g.fill();
        }
      } else {
        for (let j = 0; j < 3; j++) {
          g.strokeStyle = ['#ff9dc5', '#e65965', '#eefadf'][j];
          g.beginPath();
          g.arc(78, 77, 41 - j * 7, 0, 2 * Math.PI);
          g.stroke();
        }
        for (let j = 0; j < 16; j++)
          disc(78 + 41 * Math.cos((j * Math.PI) / 8), 77 + 41 * Math.sin((j * Math.PI) / 8), 2.5, '#ffcf85');
      }
    }
    g.fillStyle = ['#243545', '#7e251e', '#f5dee2'][i];
    g.fillRect(208, 0, 128, 132);
    g.fillStyle = i === 2 ? '#341e44' : '#fff8dd';
    g.textAlign = 'center';
    g.textBaseline = 'middle';
    g.font = 'bold 37px serif';
    g.fillText(['東京', '富士', '大阪'][i], 272, 45, 97);
    g.font = 'bold 13px sans-serif';
    g.fillText(['T O K Y O', 'M T .   F U J I', 'O S A K A'][i], 272, 81, 103);
    g.fillRect(226, 100, 92, 1);
    g.font = '9px sans-serif';
    g.fillText('kaitrain2   /   0' + (i + 1), 272, 113);
    g.restore();
  }
}
