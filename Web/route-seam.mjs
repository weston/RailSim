// Dense changes in a very small patch can hide in the frame average.
// These are short rides at the desktop test resolution. Keep the
// exact same points for the stream check and the comparison sheet.
export const panelViews = [
  { train: 'E233', id: 6, reverse: true, cut: 480, view: 3, name: 'Narita · 480 m · Outside' },
  { train: 'E233', id: 13, reverse: false, cut: 2240, view: 1, name: 'Towards Sapporo · 2,240 m · Driver' },
  { train: 'E233', id: 44, reverse: true, cut: 480, view: 1, name: 'From Yonago · 480 m · Driver' },
  { train: 'E233', id: 44, reverse: true, cut: 480, view: 3, name: 'From Yonago · 480 m · Outside' },
  { train: '285', id: 1, reverse: false, cut: 1280, view: 3, name: '285 · Tama · 1,280 m · Outside' },
  { train: '885', id: 34, reverse: true, cut: 2080, view: 3, name: '885 · Fukuyama · 2,080 m · Outside' },
  { train: '885', id: 17, reverse: false, cut: 1120, view: 1, name: '885 · Yuzawa · 1,120 m · Driver' },
  { train: '885', id: 50, reverse: false, cut: 320, view: 1, name: '885 · Kushiro · 320 m · Driver' },
];

// Through the side of a steam cab the end of the platform is still
// visible at the last change of origin. The cut follows the ticket.
export const platformViews = [
  { device: 'phone', train: 'Yama', id: 33, reverse: false, view: 1, name: 'Yamaguchi · Okayama · phone' },
  { device: 'phone', train: 'D51', id: 3, reverse: false, view: 1, name: 'D51 · Chiba · phone' },
  { device: 'ipad', train: 'Yama', id: 28, reverse: false, view: 1, name: 'Yamaguchi · Osaka · tablet' },
  { device: 'ipad', train: 'Yama', id: 17, reverse: true, view: 1, name: 'Yamaguchi · Takasaki · tablet' },
];

// Across one rebase the camera travels less than half a millimetre.
// Count high-contrast pixel changes, allowing for edge antialiasing.
export async function sameView({ id, length, reverse, cut, view, train, capture = false }) {
  const photos = [];
  const { core, scene, release } = window.benchmark;
  let width;
  // Check the actual cars as well as pixels. A row of cars on a side
  // road can blink out together without covering much of the screen.
  const before = [],
    after = [];
  async function frame(s, cars) {
    await window.loadRide({ id, reverse, progress: s / length, sky: 0, train, full: false });
    core.command('view', view);
    const camera = core.step(0, 0, 0, false, false, 0, 0).slice();
    const state = core.status();
    if (Math.sign(state.position - cut) !== Math.sign(s - cut))
      throw Error('Missing rebase at ' + s + ' (' + state.position + ')');
    state.shift = window.benchmark.run;
    scene.sync(state);
    // The exterior reflection probe renders one face per frame.
    // Compare two settled views, including through the train windows.
    const frames = view === 3 && !scene.compact ? 7 : 1;
    for (let i = 0; i < frames; i++) scene.render(camera, 0, 0, 0, true);
    const gl = window.benchmarkRenderer.getContext();
    const w = gl.drawingBufferWidth,
      h = gl.drawingBufferHeight;
    width = w;
    const pixels = new Uint8Array(w * h * 4);
    gl.readPixels(0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, pixels);
    if (capture) photos.push(gl.canvas.toDataURL());
    const root = window.routeChunks.values().next().value.parent;
    const base = Math.floor(state.position / 160) * 160;
    const [x, y, z, tx, ty, tz] = camera;
    for (const mesh of root.children) {
      if (!mesh.visible || !mesh.geometry?.attributes.bulb) continue;
      if (mesh.count === mesh.instanceMatrix.count) throw Error('Road traffic batch full');
      const matrix = mesh.instanceMatrix.array;
      for (let i = 0; i < mesh.count; i++) {
        const j = 16 * i + 12;
        const dx = matrix[j] - x,
          dy = matrix[j + 1] - y,
          dz = matrix[j + 2] - z;
        const ahead = dx * (tx - x) + dy * (ty - y) + dz * (tz - z) >= 0;
        const close = dx * dx + dy * dy + dz * dz < (scene.compact ? 500 : 650) ** 2;
        cars.push({ x: base + matrix[j], y: matrix[j + 1], z: matrix[j + 2], check: ahead && close });
      }
    }
    release();
    return pixels;
  }
  const a = await frame(cut - 0.0002, before),
    b = await frame(cut + 0.0002, after);
  let traffic = 0;
  for (const [cars, other] of [
    [before, after],
    [after, before],
  ]) {
    for (const p of cars) {
      if (!p.check) continue;
      if (!other.some((q) => (p.x - q.x) ** 2 + (p.y - q.y) ** 2 + (p.z - q.z) ** 2 < 0.002 ** 2))
        throw Error('Road car shifted ' + JSON.stringify({ id, reverse, cut, view, p }));
      traffic++;
    }
  }
  // A whole sign can flash without changing even 0.1% of the frame.
  // Slide a 12 px square over the difference mask to catch dense patches.
  // Keep just the last twelve rows and each column's running count.
  const size = 12;
  const rows = new Uint8Array(width * size);
  const columns = new Uint8Array(width);
  let total = 0,
    changes = 0,
    patch = 0,
    spot = 0;
  for (let i = 0, r = 0; i < a.length; r = (r + width) % rows.length) {
    let area = 0;
    for (let x = 0; x < width; x++, i += 4) {
      total += a[i + 1];
      const changed = Number(
        Math.max(Math.abs(a[i] - b[i]), Math.abs(a[i + 1] - b[i + 1]), Math.abs(a[i + 2] - b[i + 2])) > 32,
      );
      changes += changed;
      columns[x] += changed - rows[r + x];
      rows[r + x] = changed;
      area += columns[x] - (x >= size ? columns[x - size] : 0);
      if (area > patch) {
        patch = area;
        spot = i / 4;
      }
    }
  }
  if (total === 0) throw Error('Blank framebuffer');
  return {
    diff: (4 * changes) / a.length,
    ...(capture ? { photos } : {}),
    traffic,
    patch,
    x: Math.max(0, (spot % width) - size + 1),
    y: Math.floor((a.length / 4 - 1 - spot) / width),
  };
}
