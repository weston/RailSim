import assert from 'node:assert/strict';

// Read the platform's yellow strip from the shipped mesh rather than
// assuming that the labels in the survey produced a usable platform.
export function throughPlatform(run, surfaces, label) {
  const site = run.through;
  const length = run.km * 1000;
  const active = [34, 38, 39, 48].includes(run.edge);
  assert.equal(!!site, active, label + ' intermediate platform');
  if (!site) return;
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
      const v = deck.vertices;
      for (let i = 0; i < 20; i++) {
        if (!onDeck(chunk * 160 + i * 8 + 4)) continue;
        bays++;
        for (const j of [1 + 6 * i, 7 + 6 * i]) {
          level ??= road[j + 2];
          assert.ok(Math.abs(road[j + 2] - level) < 0.0001, label + ' sloping platform');
          for (const distance of [2.43, 2.84]) {
            function coordinate(k) {
              const side = road[j + k + 3];
              return run.reverse
                ? road[j + k] - side * distance
                : 2 * verge[j + k] - road[j + k] + side * (12 + distance);
            }
            const x = coordinate(0),
              y = coordinate(1);
            let present = false;
            for (let k = 0; k < v.length; k += 8) {
              if (Math.hypot(v[k] - x, v[k + 1] - y, v[k + 2] - level - 1.27) < 0.0002) present = true;
            }
            assert.ok(present, label + ' missing platform edge in cell ' + chunk + ' bay ' + i);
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
