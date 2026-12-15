import assert from 'node:assert/strict';

// On an old short ticket a replacement train can need all three
// platform cells. Check the yellow strip against the end of the level
// track every two metres, including on the other side of a chunk seam.
// The front hall occupies the last 110 m. The open extension behind it
// must also leave an unobstructed path between the strip and the fence.
export function terminalPlatform(meshes, surfaces, road, fromEnd, reach, label) {
  const first = Math.max(0, 160 + fromEnd - reach);
  const x = road[121] - 160,
    y = road[122],
    z = road[123];
  assert.ok(Math.abs(road[124]) < 0.0001, label + ' skew platform');
  const strip = new Uint8Array((160 - first) / 2 + 1);
  const tactile = meshes.find(({ id }) => surfaces[id].name === 'Tactile');
  assert.ok(tactile, label + ' missing terminal strip');
  const points = tactile.vertices;
  for (let i = 0; i < points.length; i += 8) {
    if (Math.abs(points[i + 2] - z - 1.296) > 0.0003) continue;
    const along = points[i] - x - first;
    const bay = Math.round(along / 2);
    if (bay < 0 || bay >= strip.length || Math.abs(along - bay * 2) > 0.0003) continue;
    const distance = points[i + 1] - y;
    if (Math.abs(distance - 2.282) < 0.0003) strip[bay] |= 1;
    if (Math.abs(distance - 2.638) < 0.0003) strip[bay] |= 2;
  }
  assert.ok(
    strip.every((edges) => edges === 3),
    label + ' terminal edge',
  );

  // Test triangle bounds in the straight station frame. On a two-track
  // line a long extension fits between the rails even inside a wide
  // portal or over a bridge on a resumed ticket.
  const start = x + first + (first ? 1 : 0);
  const end = x + Math.min(160, 160 + fromEnd - 110);
  if (end <= start) return;
  for (const { vertices: v, indices, id } of meshes) {
    for (let i = 0; i < indices.length; i += 3) {
      const a = 8 * indices[i],
        b = 8 * indices[i + 1],
        c = 8 * indices[i + 2];
      if (
        Math.max(v[a + 2], v[b + 2], v[c + 2]) <= z + 1.33 ||
        Math.min(v[a + 2], v[b + 2], v[c + 2]) >= z + 3.48
      )
        continue;
      if (Math.max(v[a], v[b], v[c]) < start || Math.min(v[a], v[b], v[c]) > end) continue;
      if (
        Math.max(v[a + 1], v[b + 1], v[c + 1]) < y + 2.75 ||
        Math.min(v[a + 1], v[b + 1], v[c + 1]) > y + 5.2
      )
        continue;
      assert.fail(label + ' blocked terminal extension, ' + surfaces[id].name);
    }
  }
}

// Read the platform's yellow strip from the shipped mesh rather than
// assuming that the labels in the survey produced a usable platform.
export function throughPlatform(run, surfaces, label) {
  const site = run.through;
  const length = run.km * 1000;
  const active = [34, 38, 39, 48].includes(run.edge);
  assert.equal(!!site, active, label + ' intermediate platform');
  if (!site) return;
  const relay = run.edge === 38;
  assert.equal(site.roof === 2, relay);
  const crown = surfaces.findIndex(({ name }) => name === 'RailCrown');
  const tactile = surfaces.findIndex(({ name }) => name === 'Tactile');
  const chainage = (s) => (run.reverse ? length - s : s);
  const onDeck = (s) => chainage(s) > site.begin && chainage(s) < site.end;
  let level,
    bays = 0;
  return {
    covers(chunk) {
      return (
        chainage(chunk * 160 + (run.reverse ? 160 : 0)) < site.end &&
        chainage(chunk * 160 + (run.reverse ? 0 : 160)) > site.begin
      );
    },
    inspect(meshes, chunk, road, verge) {
      if (!this.covers(chunk)) return;
      const deck = meshes.find(({ id }) => id === tactile);
      assert.ok(deck, label + ' missing platform in cell ' + chunk);
      const rails = relay && meshes.find(({ id }) => id === crown).vertices;
      for (let i = 0; i < 20; i++) {
        if (!onDeck(chunk * 160 + i * 8 + 4)) continue;
        bays++;
        for (const j of [1 + 6 * i, 7 + 6 * i]) {
          level ??= road[j + 2];
          assert.ok(Math.abs(road[j + 2] - level) < 0.0001, label + ' sloping platform');
          function edge(v, distance, height) {
            function coordinate(k) {
              const side = road[j + k + 3];
              return run.reverse
                ? road[j + k] - side * distance
                : 2 * verge[j + k] - road[j + k] + side * (12 + distance);
            }
            const x = coordinate(0),
              y = coordinate(1);
            for (let k = 0; k < v.length; k += 8)
              if (Math.hypot(v[k] - x, v[k + 1] - y, v[k + 2] - level - height) < 0.0002) return;
            assert.fail(label + ' missing edge at ' + distance + ' m in cell ' + chunk + ' bay ' + i);
          }
          for (const d of [2.43, 2.84]) edge(deck.vertices, d, 1.27);
          if (relay) {
            for (const d of [9.07, 9.48]) edge(deck.vertices, d, 1.27);
            // Both sides of each 46 mm running surface on the 1067 mm line.
            for (const d of [-0.5335, 0.5335])
              for (const dd of [-0.023, 0.023]) edge(rails, 11.91 + d + dd, 0);
          }
        }
      }
    },
    finish() {
      assert.equal(bays * 8, site.end - site.begin, label + ' platform length');
      assert.ok(bays >= 4 && bays <= 36);
    },
  };
}
