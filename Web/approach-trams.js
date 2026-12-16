import { pale, frame, steel, slate, dark, glass } from './approach-kit.js';
import { lit } from './wayside-light.js';

const leaf = 0x9acf39,
  violet = 0x956ad1,
  ink = 0x1d2a38;

// A row of boxes stacked sill to roof. At 200 m a centimetre of depth
// is not enough to hide the end of a dark window inside a white body.
function saloon(g, x, length, hiroshima) {
  const band = (base, top, width, paint) => g.box(x, 0, (base + top) / 2, length, width, top - base, paint);
  band(0.33, 0.52, 2.16, ink);
  if (hiroshima) band(0.52, 0.69, 2.34, leaf);
  band(hiroshima ? 0.69 : 0.52, 1.27, 2.3, pale);
  band(1.27, 2.67, 2.32, dark);
  band(2.67, 3.13, 2.3, pale);
}

function streetcar(g, hiroshima) {
  // The Hiroshima car has a short suspended middle section. Toyama's
  // two low-floor bodies share one joint and have a coloured door bay.
  // Leave 12 cm each end for the headlamps.
  const end = hiroshima ? 9.18 : 9.08;
  const inside = hiroshima ? 2.56 : 0.29;
  const outside = end - 0.75;
  const joint = (x) => g.box(x, 0, 1.69, 0.58, 2.14, 2.52, slate);
  if (hiroshima) {
    saloon(g, 0, 3.96, true);
    for (const side of [-1, 1]) joint(side * 2.27);
  } else joint(0);
  const lamps = lit(0xfff9da, 1.2, 0xffdf9b);
  for (const s of [-1, 1]) {
    const middle = s * (inside + outside) / 2;
    saloon(g, middle, outside - inside, hiroshima);
    g.box(middle, 0, 3.28, 4.68, 1.82, 0.3, steel);

    // The sloping glass meets the sill and runs back into the body.
    // Keep the lamps proud of the nose in both directions.
    const nose = s * (end - 0.375);
    g.box(nose, 0, 0.58, 0.75, 2.36, 0.5, hiroshima ? ink : pale);
    g.box(nose, 0, 0.96, 0.75, 2.28, 0.26, hiroshima ? leaf : slate);
    g.beam(s * (end - 0.54), 0, 0.99, s * (end - 0.86), 0, 2.75, 2.22, glass, 0.8);
    g.box(s * (outside + 0.15), 0, 2.92, 0.3, 2.14, 0.36, hiroshima ? ink : violet);
    for (const side of [-1, 1]) {
      g.box(s * (end + 0.06), side * 0.78, 0.73, 0.12, 0.41, 0.19, lamps);
      const y = side * 1.16;
      // The two end doors on the LEX are separate from the pair
      // on the middle section. The Portram doors are by its joint.
      const door = s * (hiroshima ? outside - 0.86 : inside + 1.06);
      g.box(door, y, 1.58, 1.33, 0.1, 2.32, hiroshima ? dark : violet);
      for (const t of [-1, 1]) g.box(door + t * 0.33, side * 1.227, 1.78, 0.49, 0.04, 1.31, glass);
      for (const k of hiroshima ? [0.24, 0.46, 0.68] : [0.32, 0.55, 0.78])
        g.box(s * (inside + k * (outside - inside)), y, 1.97, 0.14, 0.08, 1.4, pale);
      g.box(s * (outside - 1.71), side * 0.89, 0.42, 1.54, 0.41, 0.47, dark);
      if (hiroshima) g.box(s * 0.65, y, 1.58, 1.19, 0.1, 2.32, dark);
    }
  }
  g.beam(6, 0, 3.42, 4.18, 0, 4.13, 0.14, steel);
  g.beam(4.18, 0, 4.13, 6.85, 0, 4.85, 0.14, steel);
  g.box(6.85, 0, 4.85, 0.19, 1.66, 0.12, dark);
}

// A double-ended low-floor tram serving the square. The pause and the
// acceleration are continuous at either platform. It moves on its own
// short track and uses no passenger or timetable slots.
export function tram(f, city) {
  f.box(0, 0, -0.02, 111, 5.8, 0.32, 0x888581);
  for (const s of [-1, 1]) {
    f.box(0, 0.73 * s, 0.14, 110, 0.13, 0.12, steel);
    f.box(0, 2.29 * s, 0.19, 103, 1.12, 0.31, frame);
    f.box(0, 1.86 * s, 0.36, 103, 0.13, 0.03, 0xf0b945);
  }
  f.box(0, 0, 4.92, 110, 0.054, 0.067, slate);
  for (let j = -2; j <= 2; j++) {
    f.drum(25 * j, 2.27, 2.73, 0.091, 5.27, steel);
    f.box(25 * j, 1.03, 5.13, 0.15, 2.71, 0.24, steel);
  }
  f.plot.moving(
    f,
    (g) => streetcar(g, city === 'Hiroshima'),
    (node, t, a) => {
      const d = 38 * Math.sin(1.57 * Math.sin(t * 0.103));
      node.position.x = a.x + a.c * d;
      node.position.y = a.y + a.s * d;
    },
  );
}
