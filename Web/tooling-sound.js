// Four short, seamless sources. Only the first visit to the works
// synthesizes them, so the national map pays no startup or network cost.
export function machineLoops(ctx) {
  const rate = 24000;
  const buffers = Array.from({ length: 4 }, () => ctx.createBuffer(1, rate, rate));
  const [arc, motor, spray, clutch] = buffers.map((b) => b.getChannelData(0));
  let seed = 39362,
    rush = 0,
    low = 0,
    rumble = 0,
    pulse = 0,
    last = 0;
  for (let i = 0; i < rate; i++) {
    seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
    const noise = seed / 2147483648 - 1;
    const w = (2 * Math.PI * i) / rate;
    const wave = (hz) => Math.sin(hz * w);
    low += 0.06 * (noise - low);
    rush += 0.5 * (noise - rush);
    rumble += 0.014 * (noise - rumble);
    const fade = Math.min(1, i / 90, (rate - 1 - i) / 90);
    pulse = noise > 0.981 ? 1 : pulse * 0.941;
    arc[i] =
      (0.24 + pulse) * (0.38 * rush + 0.45 * (noise - last)) * fade + 0.038 * wave(112) + 0.06 * wave(236);
    motor[i] =
      0.27 * wave(74) +
      0.1 * wave(148) +
      0.05 * wave(741) +
      0.084 * wave(393) +
      0.018 * wave(1180) +
      0.48 * low * fade;
    spray[i] = (0.85 * rush - 0.45 * low) * fade;
    clutch[i] =
      (0.39 * low + 1.6 * rumble + 0.086 * noise) * fade +
      0.22 * wave(58) +
      0.1 * wave(234) +
      0.08 * wave(862);
    last = noise;
  }
  return buffers;
}

const clamp = (x) => Math.max(0, Math.min(1, x));
const motion = (t, start, end) => Math.sin(Math.PI * clamp((t - start) / (end - start)));
const strike = (t, at) => (t < at ? 0 : Math.exp(-(t - at) * 9));
export function machineMix(shift, tool, crane, door, level) {
  const t = shift.seconds;
  if (!shift.filming || shift.paused) return null;
  const arm = motion(t, 1.68, 3.31) + motion(t, 6.55, 7.44);
  const hoist = motion(t, 7.44, 11.45) + motion(t, 12.45, 15.76);
  const unlock = motion(t, 11.56, 12.37);
  const opening = motion(t, 14.68, 17.87);
  const paint = motion(t, 11.8, 15.14);
  const stops = strike(t, 11.43) + 0.57 * strike(t, 11.98) + 0.4 * strike(t, 15.74);
  const speed = 0.75 + 0.37 * hoist + 0.63 * arm + 0.49 * unlock;
  return [
    [0.67 * tool.level * shift.install.arc, tool.pan, 1.08 + 0.19 * Math.sin(53 * t)],
    [
      level * 0.067 +
        tool.level * 0.194 * arm +
        crane.level * (0.238 * hoist + 0.145 * unlock) +
        0.092 * door.level * opening,
      arm > 0 ? tool.pan : opening > 0.3 ? door.pan : crane.pan,
      speed,
    ],
    [
      level * (0.21 * paint + 0.116 * unlock) + 0.05 * opening,
      -0.56 + 0.91 * shift.install.coating,
      1.21 - 0.37 * paint,
    ],
    [
      level * stops * 0.69 + door.level * (0.16 * opening + 0.29 * strike(t, 17.82)),
      opening > 0 ? door.pan : crane.pan,
      0.67 + 0.18 * opening,
    ],
  ];
}
