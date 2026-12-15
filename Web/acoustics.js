import { darkness } from './underground.js';
import { raining } from './weather.js';
import { machineMix } from './tooling-sound.js';

const clamp = (v, lo = 0, hi = 1) => Math.min(hi, Math.max(lo, v));
const falloff = (m) => 1 / Math.sqrt(1 + (m / 16) ** 2);
const doppler = (radial) => 343 / (343 - clamp(radial, -76, 76));

// Share the weather rules between the mixer and the sound loader. The
// winter branch has its own ambience and uses snow for the rain preset.
export function ambience(shift) {
  const day = shift?.sky ?? 0;
  return {
    rain: raining(shift),
    cicadas: (day === 0 || day === 1) && !shift?.wetland,
    evening: (day === 2 || day === 1) && !shift?.wetland,
  };
}

// Work in the same local, Z-up reference frame as the physical vehicle. As the
// origin shifts on a long trip the camera and coach move together. Use the
// actual listener's position for tunnel transitions, even in the last coach.
export function perspective(s, cam, p, models) {
  const [x, y, z, tx, ty] = cam;
  const dx = x - p[15],
    dy = y - p[16],
    dz = z - p[17] - 1.77;
  const along = dx * p[3] + dy * p[4] + dz * p[5];
  const width = Math.max(0.01, Math.hypot(tx - x, ty - y));
  const rightX = (ty - y) / width,
    rightY = (x - tx) / width;
  function source(offset, lane = 0) {
    const a = p[3] * offset + p[7] * lane - dx;
    const b = p[4] * offset + p[8] * lane - dy;
    const d = Math.hypot(a, b, dz);
    return { level: falloff(d), pan: clamp((a * rightX + b * rightY) / (3 + d), -0.92, 0.92) };
  }

  const model = models[s.design.series];
  const lead = s.shift?.delivery ? model.rideBody : (model.length + 0.55) / model.cars - 0.55;
  const length = ((model.length + 0.55) * s.design.cars) / model.cars - 0.55;
  const inside = s.onboard && s.view <= 2;
  const kph = s.speed;
  const motion = Math.sqrt(clamp(kph / 225));
  const nose = source(-5);
  const rolling = source(clamp(along, -length + 3, -3));
  const outdoor = inside ? 0.055 + 0.56 * s.door : 1;
  const passing = s.view === 4;
  const hall = s.shift?.factory
    ? clamp((54 - s.position - along) / 17) * clamp((137 + s.position + along) / 10)
    : 0;
  const air = Math.max(hall * 0.81, darkness(s.shift?.profile, s.position + along));
  const weather = ambience(s.shift);
  const pitch = passing ? doppler((kph / 3.6) * Math.tanh((along + 4) / 13)) : 1;
  const nature = outdoor * (1 - air) * (1 - 0.95 * motion);
  const local = inside ? 1 : rolling.level;
  const open = Math.max(outdoor, 0.12);
  const weight = model.freight || s.design.steam ? 1.25 : model.family === 0 ? 0.58 : 1;
  const doorway = source(-s.design.nose / 100 - 1.6, 1.55);
  const tools = s.shift?.filming
    ? machineMix(s.shift, source(-lead * 0.685, -1.74), source(-lead * 0.39, -1.42), source(38), hall)
    : null;

  // Dispatch supplies the trains actually in sight, including their direction
  // and track assignment. Crossfade to the loudest passing consist.
  let traffic = { level: 0, pan: 0, pitch: 1 };
  for (const [series, metres, back, speed, other] of s.shift?.passing ?? []) {
    if (speed < 1) continue;
    const a = metres - s.position;
    const end = a + (back ? 1 : -1) * models[series].length;
    const nearest = clamp(along, Math.min(a, end), Math.max(a, end));
    const v = source(nearest, other ? 12 : 0);
    const level = v.level * Math.sqrt(clamp(speed / 52));
    const rel = (back ? -speed : speed) - (passing ? 0 : kph / 3.6);
    if (level > traffic.level)
      traffic = { level, pan: v.pan, pitch: doppler(rel * Math.tanh((along - a) / 16)) };
  }
  return {
    air,
    tools,
    cutoff: inside ? 2150 + 8600 * s.door : 15000,
    motor: [
      s.shift?.filming ? 0 : (inside ? (s.design.steam ? 0.82 : 0.58) : 0.87) * local,
      inside ? 0 : nose.pan,
    ],
    door: [doorway.level * (inside ? 0.7 : 0.85), doorway.pan],
    hikari: [inside ? (0.09 + 0.59 * motion) * (s.design.steam ? 0.56 : 1) : 0, 0, 0.83 + 0.26 * motion],
    metal: [
      local * weight * motion * (inside ? 0.29 : 0.64),
      inside ? 0 : rolling.pan,
      (0.56 + 1.08 * motion) * pitch,
    ],
    pass: [
      motion * motion * open * (0.53 * rolling.level + 0.25 * nose.level),
      nose.pan,
      pitch * (0.71 + 0.41 * motion),
    ],
    traffic: [traffic.level * (inside ? 0.31 : 0.96), traffic.pan, traffic.pitch],
    rain: [weather.rain ? (1 - air) * (inside ? 0.64 : 1.05) : 0],
    cicadas: [weather.cicadas ? 0.102 * nature : 0],
    evening: [weather.evening ? 0.19 * nature : 0],
  };
}
