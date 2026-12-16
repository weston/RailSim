// Activate the same unowned train twice, from the grid and the detail
// page. No test shortcuts into the showroom or into the saved ride.
import assert from 'node:assert/strict';

export async function showroomTest(browser, url, engine) {
  const p = await browser.newPage({
    viewport: { width: 390, height: 844 },
    hasTouch: true,
    isMobile: true,
    deviceScaleFactor: 2,
    reducedMotion: 'reduce',
    serviceWorkers: 'block',
  });
  const errors = [];
  const seen = new Set();
  p.setDefaultTimeout(14000);
  p.on('request', (r) => seen.add(new URL(r.url()).pathname.split('/').pop()));
  p.on('pageerror', (e) => errors.push(e.message));
  p.on('console', (s) => {
    if (/THREE.WebGLProgram|INVALID_|OUT_OF_MEMORY/.test(s.text())) errors.push(s.text().slice(0, 140));
  });
  const tap = (id) =>
    p
      .locator('[data-ride="' + id + '"]')
      .first()
      .tap();
  const action = (id) => p.locator('[data-model="' + id + '"]').tap();
  const ready = () => p.locator('#rr-exhibit[data-ready]').waitFor();
  const closed = () => p.locator('#rr-exhibit').waitFor({ state: 'detached' });
  const state = () =>
    p.evaluate(() => {
      const { train, trains, cash, route, lines, trip } = JSON.parse(localStorage['kaitrain2.Rides.v1']);
      return { train, trains, cash, route, lines, trip };
    });
  const sample = () => p.evaluate(() => window.frameCheck);
  const fits = async (width, height) => {
    await p.setViewportSize({ width, height });
    // Projected controls track the next rendered frame after a rotation.
    await p.waitForFunction(() => {
      const canvas = document.querySelector('#rr-exhibit canvas');
      return Math.abs(canvas.width / canvas.height - canvas.clientWidth / canvas.clientHeight) < 0.01;
    });
    const missed = await p.locator('#rr-exhibit button:visible, #rr-exhibit input').evaluateAll((buttons) =>
      buttons
        .filter((b) => {
          const r = b.getBoundingClientRect();
          return (
            r.width < 44 ||
            r.height < 44 ||
            r.bottom > innerHeight + 1 ||
            r.right > innerWidth + 1 ||
            r.top < -1 ||
            r.left < -1 ||
            !b.contains(document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2))
          );
        })
        .map((b) => b.getAttribute('aria-label')),
    );
    assert.deepEqual(missed, [], 'Viewer targets at ' + width + '×' + height);
    const clipped = await p.locator('#rr-exhibit .rr-caption').evaluate((caption) => {
      const title = caption.getBoundingClientRect();
      const panel = caption.parentElement.getBoundingClientRect();
      return [...caption.parentElement.querySelectorAll('.rr-tours button')].some((button) => {
        const box = button.getBoundingClientRect();
        if (!box.width || !box.height) return false;
        return (
          box.left < panel.left ||
          box.right > panel.right ||
          (box.left < title.right && box.top < title.bottom)
        );
      });
    });
    assert.ok(!clipped, 'Activity clipped or covering the train name at ' + width + '×' + height);
    const clear = await p.locator('.rr-stand').evaluate((dock) => {
      const label = dock.querySelector('.rr-find-car span').getBoundingClientRect();
      const roof = dock.querySelector('[data-model=roof]').getBoundingClientRect();
      return !label.width || label.right <= roof.left || label.bottom <= roof.top;
    });
    assert.ok(clear, 'Speed label covered by roof control at ' + width + '×' + height);
  };
  try {
    // A complete tour on a slower device can cross a passive payout.
    // Hold the wall clock steady while animation frames run normally.
    await p.clock.setFixedTime(new Date());
    await p.goto(url);
    await tap('settings');
    await tap('unlimited');
    await tap('close');
    await tap('trains');
    assert.equal(await p.locator('.rr-peek').count(), 70);
    for (const width of [320, 390, 768, 1024]) {
      await p.setViewportSize({ width, height: 700 });
      const good = await p
        .locator('.rr-shop-card')
        .first()
        .evaluate((el) => {
          const card = el.querySelector('.rr-model'),
            peek = el.querySelector('.rr-peek');
          const r = card.getBoundingClientRect(),
            s = peek.getBoundingClientRect();
          return (
            s.width >= 44 &&
            s.height >= 44 &&
            card.contains(document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2)) &&
            peek.contains(document.elementFromPoint(s.x + s.width / 2, s.y + s.height / 2))
          );
        });
      assert.ok(good, 'Both card actions reachable at ' + width);
    }
    await p.setViewportSize({ width: 390, height: 844 });
    for (const module of ['showroom.js', 'showroom-stage.js', 'core.wasm', 'scene.js'])
      assert.ok(!seen.has(module), module);
    const initial = await state();
    await p.evaluate(async () => {
      const { Scene, Vector3, Matrix4 } = await import('three');
      const render = Scene.prototype.onAfterRender;
      Scene.prototype.onAfterRender = function (renderer, scene, camera, ...args) {
        const result = render.call(this, renderer, scene, camera, ...args);
        if (renderer.domElement.closest('#rr-exhibit') && camera.isPerspectiveCamera && scene.isScene) {
          window.frameCheck = {
            n: (window.frameCheck?.n || 0) + 1,
            focal: camera.projectionMatrix.elements[0],
            side: camera.position.z,
            x: camera.position.x,
            eye: camera.position.y,
            pitch: camera.quaternion.y,
            night: scene.background.getHex(),
            clipped: 0,
            tilted: false,
            comfort: 0,
            shellBacks: 0,
            shellLegs: 0,
            green: 0,
            turned: 0,
            blinds: 0,
            tables: 0,
            leaves: 0,
            heads: [],
            pans: [],
            sashes: [],
            ladders: [],
            slides: [],
            loungeSeats: [],
            bags: [],
            flavors: [],
            stamps: [],
            channels: [],
            signs: [],
            lockers: new Set(),
            lids: 0,
            lidsOpen: 0,
          };
          scene.traverse((o) => {
            if (o.name === 'Spreader' && o.parent.parent.parent.visible)
              window.frameCheck.spreader = o.getWorldPosition(new Vector3()).toArray();
            if (o.name.startsWith('Container ')) {
              const at = o.getWorldPosition(new Vector3());
              const rect = renderer.domElement.getBoundingClientRect();
              const pt = at
                .clone()
                .add(new Vector3(0, 1.216, 0))
                .project(camera);
              (window.frameCheck.parcels ??= []).push({
                deck: at.y,
                lane: at.z,
                x: rect.x + ((pt.x + 1) * rect.width) / 2,
                y: rect.y + ((1 - pt.y) * rect.height) / 2,
              });
            }
            if (o.name === 'Window view' && o.visible) {
              // The middle backrest on the left-hand side of the first
              // bay in car 4. Use the real touch path from the aisle.
              const pt = new Vector3(-56.65 - 4.562667 - 0.212, 2.138, -0.985).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              window.frameCheck.single = {
                x: r.left + r.width * (1 + pt.x) * 0.5,
                y: r.top + r.height * (1 - pt.y) * 0.5,
              };
            }
            if (o.material?.name === 'DeckLamp') {
              const pt = new Vector3(-13.824, 2.557, -1.091).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              window.frameCheck.sconce = {
                level: o.material.emissiveIntensity,
                x: r.left + r.width * (1 + pt.x) * 0.5,
                y: r.top + r.height * (1 - pt.y) * 0.5,
              };
            }
            if (o.material?.name === 'StripLamp') window.frameCheck.ceiling = o.material.emissiveIntensity;
            if (o.name.startsWith('Ceiling fan ')) {
              const rect = renderer.domElement.getBoundingClientRect();
              const point = new Vector3().applyMatrix4(o.matrixWorld).project(camera);
              (window.frameCheck.fans ??= []).push({
                angle: o.rotation.z,
                x: rect.left + (rect.width * (point.x + 1)) / 2,
                y: rect.top + (rect.height * (1 - point.y)) / 2,
              });
            }
            if (o.name.startsWith('Suite 301 bed ')) {
              const rect = renderer.domElement.getBoundingClientRect();
              const dir = o.name.endsWith('1') ? -1 : 1;
              const point = new Vector3(dir * 0.504, 0, Math.abs(o.rotation.y) > 1 ? -0.134 : 0.169)
                .applyMatrix4(o.matrixWorld)
                .project(camera);
              (window.frameCheck.beds ??= []).push({
                angle: o.rotation.y,
                x: rect.left + rect.width * (point.x + 1) * 0.5,
                y: rect.top + rect.height * (1 - point.y) * 0.5,
              });
            }
            if (o.name === 'Black keys' || o.name === 'White keys') {
              const points = (window.frameCheck.keys ??= []);
              const rect = renderer.domElement.getBoundingClientRect();
              const transform = new Matrix4();
              for (const [i, key] of o.userData.notes.entries()) {
                o.getMatrixAt(i, transform);
                const black = o.name === 'Black keys';
                const pt = new Vector3(black ? 0 : 0.048, black ? 0.008 : 0.012, 0)
                  .applyMatrix4(transform)
                  .applyMatrix4(o.matrixWorld)
                  .project(camera);
                points[key] = {
                  x: rect.left + 0.5 * rect.width * (1 + pt.x),
                  y: rect.top + 0.5 * rect.height * (1 - pt.y),
                  h: transform.elements[13],
                  active: o.instanceColor.getY(i) !== 1,
                };
              }
              if (!window.notes) window.notes = [];
              for (let i = 0; i < points.length; i++)
                if (points[i]?.active && !window.notes.includes(i)) window.notes.push(i);
            }
            if (
              o.visible &&
              o.parent?.visible &&
              (o.name.startsWith('Dispensed ') || o.name.startsWith('Drink key '))
            ) {
              const point = o.position.clone().project(camera);
              const box = renderer.domElement.getBoundingClientRect();
              const location = {
                x: box.left + box.width * (1 + point.x) * 0.5,
                y: box.top + box.height * (1 - point.y) * 0.5,
                flavor: o.name.split(' ').at(-1),
                height: o.position.y,
              };
              if (o.name.startsWith('Drink key ')) window.frameCheck.flavors.push(location);
              else window.frameCheck.can = location;
            }
            if (
              o.visible &&
              o.parent?.visible &&
              (o.name.startsWith('Stamp key ') || o.name.startsWith('Ticket '))
            ) {
              const printed = o.name.startsWith('Ticket ');
              const center = printed ? o.geometry.boundingSphere.center : o.position.clone().set(0, 0, 0);
              const point = center.clone().applyMatrix4(o.matrixWorld).project(camera);
              const box = renderer.domElement.getBoundingClientRect();
              const spot = {
                x: box.left + 0.5 * box.width * (1 + point.x),
                y: box.top + 0.5 * box.height * (1 - point.y),
                name: o.name,
              };
              if (printed) window.frameCheck.ticket = spot;
              else window.frameCheck.stamps.push(spot);
            }
            if (o.name === 'Saphir premium seats' && o.parent?.visible) {
              const a = o.instanceMatrix.array;
              window.frameCheck.premiumTurn = Array.from({ length: o.count }, (_, i) => a[i * 16 + 1]);
              window.frameCheck.premiumPivots = Array.from({ length: o.count }, (_, i) => [
                a[i * 16 + 12],
                a[i * 16 + 13],
              ]);
            }
            if (o.visible && o.name === 'Sky window') {
              const point = o.position.clone().project(camera);
              const { left, top, width, height } = renderer.domElement.getBoundingClientRect();
              if (Math.abs(point.x) < 1 && Math.abs(point.y) < 1)
                window.frameCheck.sky = {
                  x: left + ((1 + point.x) * width) / 2,
                  y: top + ((1 - point.y) * height) / 2,
                  revision: o.material.map.version,
                };
            }
            if (o.visible && o.name === 'Laview adjustable partition') {
              const point = o.position.clone().project(camera);
              const { left, top, width, height } = renderer.domElement.getBoundingClientRect();
              const { veil, cabin, sun } = o.material.uniforms;
              window.frameCheck.partition = {
                x: left + ((1 + point.x) * width) / 2,
                y: top + ((1 - point.y) * height) / 2,
                frosted: veil.value,
                cabin: cabin.value?.isRenderTargetTexture,
                light: sun.value,
              };
            }
            if (o.visible && (o.name.startsWith('Camera key ') || o.name === 'Survey screen')) {
              const point = o.position.clone().project(camera);
              const { left, top, width, height } = renderer.domElement.getBoundingClientRect();
              const spot = { x: left + ((1 + point.x) * width) / 2, y: top + ((1 - point.y) * height) / 2 };
              if (o.name === 'Survey screen') {
                window.frameCheck.monitor = spot;
                window.frameCheck.feed = o.material.map.isRenderTargetTexture;
              } else window.frameCheck.channels.push(spot);
            }
            if (o.visible && o.name.startsWith('Airport suitcase ')) {
              const point = o.position.clone();
              point.y += 0.338;
              point.project(camera);
              const bounds = renderer.domElement.getBoundingClientRect();
              window.frameCheck.bags.push({
                x: bounds.left + bounds.width * (1 + point.x) * 0.5,
                y: bounds.top + bounds.height * (1 - point.y) * 0.5,
                stowed: o.position.z > 0.972 && Math.abs(o.position.y - 1.241) < 0.0001,
                handle: o.children[0].position.z,
              });
            }
            if (o.name === 'Window view' && o.visible) {
              const { image, repeat, offset } = o.material.map;
              if (
                repeat.x !== -1 ||
                ![0.5, 1].includes(offset.x) ||
                image.height !== Math.ceil(image.width / Math.PI / 16) * 16
              )
                throw Error('Window panorama repeated or cropped');
              const { position, uv } = o.geometry.attributes;
              const i = Math.floor(position.count / 4);
              if (
                Math.abs(uv.getY(i) - (0.5 + position.getY(i) / (2 * o.geometry.parameters.radius))) > 0.00001
              )
                throw Error('Wrong vertical mapping in the window view');
              window.frameCheck.windowView = o.material.map.image.src.split('/').at(-1);
            }
            if (o.isPointLight && o.position.y > 3.65 && o.intensity > 0)
              window.frameCheck.arrival = o.color.b > o.color.r;
            if (o.isInstancedMesh && o.material?.name === 'GoldWeave') {
              const tilt = o.instanceMatrix.array[2];
              if (tilt > 0.36 && tilt < 0.41) window.frameCheck.shellBacks += o.count;
              if (tilt > 0.8) window.frameCheck.shellLegs += o.count;
            }
            if (o.name === 'Test platform' && o.visible) window.frameCheck.platform = o.position.x;
            if (o.name === 'Tsubame lunch' && o.visible) {
              const lid = o.getObjectByName('Silver cloche');
              const plate = o.children.find((c) => c.name.startsWith('Tsubame '));
              window.frameCheck.lunch = {
                dish: plate?.visible && plate.name,
                covered: lid.visible,
                lift: lid.position.y,
              };
            }
            if (o.name === 'Sonic collector' && o.parent.name === 'Sonic trucks')
              window.frameCheck.collectors = (window.frameCheck.collectors ?? 0) + 1;
            if (o.name === 'Sonic print') (window.frameCheck.posters ??= []).push(o.material.name);
            if (o.name === 'Sonic tables open' || o.name === 'Sonic tables down') {
              const m = new Matrix4();
              const open = o.name === 'Sonic tables open';
              const positions = [];
              for (let i = 0; i < o.count; i++) {
                o.getMatrixAt(i, m);
                const e = m.elements;
                if (Math.abs(e[14] - 1.855) < 1e-5 && Math.abs(e[10] - Number(open)) < 1e-5)
                  positions.push(e[12]);
              }
              o.getMatrixAt(6, m);
              const center = new Vector3(0, 0.114, 0.012)
                .applyMatrix4(m)
                .applyMatrix4(o.matrixWorld)
                .project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              window.frameCheck.sonicTable = {
                open,
                count: positions.length,
                rows: new Set(positions).size,
                x: r.left + (1 + center.x) * r.width * 0.5,
                y: r.top + (1 - center.y) * r.height * 0.5,
              };
            }
            if (o.name === 'Azusa trucks' || o.name === 'Sonic trucks') {
              const frame = new Matrix4().multiplyMatrices(o.parent.matrix, o.matrix).elements;
              (window.frameCheck.azusa ??= []).push({
                lean: (Math.asin(o.parent.matrix.elements[6]) * 180) / Math.PI,
                level: Math.abs(frame[6]) < 1e-7 && Math.abs(frame[14]) < 1e-7 && Math.abs(frame[13]) < 1e-7,
              });
            }
            if (o.name === 'Max lift' && o.visible) {
              const r = renderer.domElement.getBoundingClientRect();
              const shelf = o.getObjectByName('Cart platform'),
                cart = o.getObjectByName('Bento trolley');
              const point = cart.position.clone().setZ(0.537).applyMatrix4(shelf.matrixWorld).project(camera);
              window.frameCheck.trolley = {
                floor: shelf.position.z,
                roll: cart.position.x,
                gate: o.getObjectByName('Cart gate').scale.y,
                x: r.left + (1 + point.x) * r.width * 0.5,
                y: r.top + (1 - point.y) * r.height * 0.5,
              };
            }
            if (o.name === 'Tea service' && o.visible) {
              const r = renderer.domElement.getBoundingClientRect();
              const cups = ['Tea left', 'Tea right'].map((name) => {
                const c = o.getObjectByName(name);
                const pt = c.position.clone().setZ(0.061).applyMatrix4(o.matrixWorld).project(camera);
                return {
                  filled: c.visible,
                  z: c.position.z,
                  x: r.left + (1 + pt.x) * r.width * 0.5,
                  y: r.top + (1 - pt.y) * r.height * 0.5,
                };
              });
              window.frameCheck.tea = {
                cups,
                sets: o.children
                  .filter((el) => el.name.startsWith('Glazed tea set') && el.visible)
                  .map((el) => el.name),
              };
            }
            if (o.name === 'Hitoyoshi stamp desk' && o.visible) {
              const seal = o.getObjectByName('Hitoyoshi seal');
              const stamp = o.getObjectByName('Wooden stamp');
              window.frameCheck.stamp = {
                ink: seal.visible,
                lift: seal.parent.position.y,
                wood: stamp.position.x,
              };
            }
            if (o.name === 'Ginga night sky' && o.visible)
              window.frameCheck.planet = o.material.uniforms.time.value;
            if (o.name === 'Daruma stove' && o.visible) {
              const pt = new Vector3(0, 0, 0).applyMatrix4(o.matrixWorld).project(camera);
              const box = renderer.domElement.getBoundingClientRect();
              const snack = o.getObjectByName('Dried squid');
              window.frameCheck.stove = {
                x: box.left + 0.5 * (1 + pt.x) * box.width,
                y: box.top + 0.5 * (1 - pt.y) * box.height,
                curl: snack?.visible ? snack.morphTargetInfluences[0] : 0,
              };
            }
            if (o.name === 'Museum locomotive' && o.visible) {
              const pt = new Vector3(-5.14, 0, 2.075).applyMatrix4(o.matrixWorld).project(camera);
              const box = renderer.domElement.getBoundingClientRect();
              const model = o.children[0],
                wheel = model.children.find((piece) => piece.isBone);
              window.frameCheck.tinyEngine = {
                x: box.left + 0.5 * (1 + pt.x) * box.width,
                y: box.top + 0.5 * (1 - pt.y) * box.height,
                pin: wheel?.matrix.elements[12],
                scale: o.scale.x,
              };
            }
            if (o.name === 'Diesel pistons')
              window.frameCheck.diesel = { z: o.instanceMatrix.array[14], count: o.count };
            if (o.name === 'Far hood') window.frameCheck.far = o.visible;
            if (o.name === 'Cylinder jacket') window.frameCheck.covered = o.visible;
            if (o.name === 'Baggage door') window.frameCheck.loading = o.position.x;
            if (o.name.startsWith('Parcel ')) {
              const pt = new Vector3(0, 0, 0.249).applyMatrix4(o.matrixWorld).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              (window.frameCheck.cases ??= []).push({
                lane: o.position.y,
                x: r.left + (r.width * (1 + pt.x)) / 2,
                y: r.top + (r.height * (1 - pt.y)) / 2,
              });
            }
            if (o.name === 'Turntable bridge' && o.parent.visible) window.frameCheck.bridge = o.rotation.z;
            if (o.name === 'Valve gear') window.frameCheck.axle = o.getWorldPosition(new Vector3()).length();
            if (o.name === 'Roundhouse bay numbers' && o.parent.visible) {
              const positions = o.geometry.getAttribute('position');
              const pt = new Vector3()
                .fromBufferAttribute(positions, 44)
                .lerp(new Vector3().fromBufferAttribute(positions, 47), 0.5)
                .applyMatrix4(o.matrixWorld)
                .project(camera);
              const rect = renderer.domElement.getBoundingClientRect();
              window.frameCheck.bay12 = {
                x: rect.x + ((1 + pt.x) * rect.width) / 2,
                y: rect.y + ((1 - pt.y) * rect.height) / 2,
              };
            }
            if (o.name === 'Overhead bin' && !window.frameCheck.lockers.has(o.instanceMatrix)) {
              window.frameCheck.lockers.add(o.instanceMatrix);
              window.frameCheck.lids += o.count;
              // At full travel the lower edge has swung inward above the aisle.
              for (let i = 0; i < o.count; i++)
                if (o.instanceMatrix.array[i * 16 + 10] < -0.62) window.frameCheck.lidsOpen++;
            }
            if (o.name === 'Kyoto rain curtains' && o.visible) {
              window.frameCheck.curtains = { width: o.instanceMatrix.array[0], panels: o.count };
            }
            if (o.name.startsWith('Spoonful ') && o.visible && o.scale.x > 0.995)
              window.frameCheck.scoop = o.name;
            if (o.name.startsWith('Ice cream ') && o.parent.parent.visible) {
              const p = new Vector3().applyMatrix4(o.matrixWorld).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              (window.frameCheck.flavors ??= []).push({
                x: r.left + (1 + p.x) * r.width * 0.5,
                y: r.top + (1 - p.y) * r.height * 0.5,
                angle: -o.parent.rotation.x,
              });
            }
            if (o.name === 'Plough spray' && o.parent.visible) {
              const u = o.material.uniforms;
              window.frameCheck.plow = {
                speed: u.speed.value,
                travel: u.metres.value,
                dark: u.night.value,
                count: o.geometry.getAttribute('position').count,
              };
            }
            if (o.name === 'Ekiben lid' && o.parent.parent.visible) {
              const p = new Vector3(0, -0.107, 0.017).applyMatrix4(o.matrixWorld).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              window.frameCheck.bento = {
                x: r.left + (1 + p.x) * r.width * 0.5,
                y: r.top + (1 - p.y) * r.height * 0.5,
                angle: -o.rotation.x,
                meal: o.parent.children.at(-1).name,
                table: o.parent.parent.position.toArray(),
              };
            }
            if (o.name.startsWith('Phone key ') && o.parent.visible) {
              const p = new Vector3(0, -0.016, 0).applyMatrix4(o.matrixWorld).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              (window.frameCheck.dial ??= []).push({
                x: r.left + 0.5 * (1 + p.x) * r.width,
                y: r.top + 0.5 * (1 - p.y) * r.height,
                lit: o.material.emissive.r > 0.01,
                height: o.position.y,
              });
            }
            if (o.name.startsWith('Deck bench ')) {
              const side = Math.sign(o.position.y);
              const p = new Vector3(-16.811, side * -0.246, 0.012)
                .applyMatrix4(o.matrixWorld)
                .project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              (window.frameCheck.deckSeats ??= []).push({
                lift: -side * o.matrix.elements[6],
                x: r.left + 0.5 * (1 + p.x) * r.width,
                y: r.top + 0.5 * (1 - p.y) * r.height,
              });
            }
            if (o.name.startsWith('Folding bench ')) {
              const p = new Vector3(0, -0.284, 0.014).applyMatrix4(o.matrixWorld).project(camera);
              const r = renderer.domElement.getBoundingClientRect();
              const seats = (window.frameCheck.pads ??= []);
              seats.push({
                z: o.matrix.elements[6],
                x: r.left + 0.5 * (1 + p.x) * r.width,
                y: r.top + 0.5 * (1 - p.y) * r.height,
              });
            }
            if (o.name === 'Balcony door') {
              const pt = new Vector3(-16.486, 0.812, 2.348).applyMatrix4(o.matrixWorld).project(camera);
              const bounds = renderer.domElement.getBoundingClientRect();
              window.frameCheck.balcony = {
                slide: o.matrix.elements[13],
                x: bounds.left + bounds.width * (1 + pt.x) * 0.5,
                y: bounds.top + bounds.height * (1 - pt.y) * 0.5,
              };
            }
            if (o.name === 'Lower sash') window.frameCheck.sashes.push(o.matrix.elements[14]);
            if (o.name === 'Cab ladder hinge') window.frameCheck.ladders.push(o.rotation.y);
            if (o.name === 'Cab ladder lower section') window.frameCheck.slides.push(o.position.x);
            if (o.material?.userData.originalFabric) {
              const value = o.material.userData.originalFabric.value;
              if (window.frameCheck.original !== undefined && value !== window.frameCheck.original)
                throw Error('Fabric switch lost between car bodies');
              window.frameCheck.original = value;
              const rect = renderer.domElement.getBoundingClientRect();
              const point = new Vector3(-5.359, 2.027, -1.094).project(camera);
              window.frameCheck.middle = {
                x: rect.left + ((1 + point.x) * rect.width) / 2,
                y: rect.top + ((1 - point.y) * rect.height) / 2,
              };
            }
            if (o.name === 'Seasonal headboard') {
              const rect = renderer.domElement.getBoundingClientRect();
              const pos = new Vector3().applyMatrix4(o.matrixWorld).project(camera);
              window.frameCheck.badge = {
                x: rect.left + (1 + pos.x) * rect.width * 0.5,
                y: rect.top + (1 - pos.y) * rect.height * 0.5,
                map: o.material.map.uuid,
              };
            }
            if (o.name === 'Service curtain') {
              window.frameCheck.signs.push(o.material.map.offset.y);
              const pos = o.geometry.attributes.position,
                rect = renderer.domElement.getBoundingClientRect();
              const p = new Vector3()
                .fromBufferAttribute(pos, 12)
                .lerp(new Vector3().fromBufferAttribute(pos, 13), 0.5)
                .applyMatrix4(o.matrixWorld)
                .project(camera);
              (window.frameCheck.blindsAt ??= []).push({
                x: rect.left + ((1 + p.x) * rect.width) / 2,
                y: rect.top + ((1 - p.y) * rect.height) / 2,
              });
            }
            if (o.name === 'Dessert service' && o.visible) window.frameCheck.tray = o.position.y;
            if (o.name === 'Observation pairs') {
              const seats = o.instanceMatrix.array;
              for (let i = 0; i < 16; i++) window.frameCheck.loungeSeats.push(Math.abs(seats[i * 16]));
            }
            if (o.name === 'Coupler face' && o.parent.parent.visible)
              window.frameCheck.heads.push(o.matrixWorld.elements[12]);
            if (o.name === 'Contact head') window.frameCheck.pans.push(o.matrix.elements[14]);
            if (o.isInstancedMesh && o.instanceMatrix.array[2] > 0.19) {
              if (o.material?.name === 'IndigoWeave') window.frameCheck.comfort += o.count;
              if (o.material?.name === 'CocoaWeave' && o.instanceMatrix.array[2] > 0.26)
                window.frameCheck.green += o.count;
            }
            if (o.isInstancedMesh && o.material?.name === 'Folding table' && o.visible) {
              window.frameCheck.leaves += o.count;
              const transforms = o.instanceMatrix.array;
              for (let i = 0; i < o.count; i += 2) {
                // Both leaves of a table are horizontal and on the same
                // level when open, one on each side of the centre hinge.
                const start = i * 16;
                if (
                  transforms[start + 10] > 0.999 &&
                  transforms[start + 26] > 0.999 &&
                  Math.abs(transforms[start + 14] - transforms[start + 30]) < 0.0001 &&
                  Math.abs(Math.abs(transforms[start + 13] - transforms[start + 29]) - 0.233) < 0.0001
                )
                  window.frameCheck.tables++;
              }
            }
            if (o.isInstancedMesh && o.material?.name === 'Sun blind' && o.visible && o.scale.z > 0.999)
              window.frameCheck.blinds += o.count;
            if (
              o.isInstancedMesh &&
              /^(?:(Moss|Violet|Red)Fabric|PlumWeave)$/.test(o.material?.name) &&
              o.instanceMatrix.array[0] < -0.999
            )
              window.frameCheck.turned += o.count;
            if (
              o.isInstancedMesh &&
              o.count === 18 &&
              Math.abs(o.instanceMatrix.array[2] - Math.SQRT1_2) < 1e-5
            )
              window.frameCheck.tilted = true;
            if (o.material?.clippingPlanes?.length) window.frameCheck.clipped++;
          });
        }
        return result;
      };
    });
    await tap('look:N700S');
    await ready();
    assert.ok(seen.has('showroom-stage.js') && !seen.has('scene.js'));
    await fits(390, 844);
    const before = await sample();
    await action('in');
    await p.waitForFunction((f) => window.frameCheck.focal > f * 1.15, before.focal);
    const box = await p.locator('#rr-exhibit canvas').boundingBox();
    await p.mouse.move(box.x + 110, box.y + 255);
    await p.mouse.down();
    await p.mouse.move(box.x + 177, box.y + 275, { steps: 5 });
    await p.mouse.up();
    await p.waitForFunction((x) => Math.abs(window.frameCheck.x - x) > 0.1, before.x);
    const slider = p.locator('.rr-find-car input');
    await action('roof');
    await p.waitForFunction(() => window.frameCheck.eye > 9 && window.frameCheck.x < -96);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 16');
    const height = (await sample()).eye;
    await slider.fill('550');
    await p.waitForFunction(() => window.frameCheck.x < -200);
    assert.equal((await sample()).eye, height);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 9 of 16');
    await action('side');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 9 of 16');
    await action('rear');
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 12 of 16');
    await action('rear');
    await p.waitForFunction(() => window.frameCheck.x < -300);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 16 of 16');
    await action('cab');
    await p.waitForFunction(() => window.frameCheck.x < -390 && window.frameCheck.eye > 3);
    assert.match(await p.locator('.rr-caption span').textContent(), /Rear cab/);
    await action('cab');
    await action('rear');
    await action('light');
    await p.waitForFunction((c) => window.frameCheck.night !== c, before.night);
    await fits(844, 390);
    await action('wheels');
    await p.waitForFunction(() => window.frameCheck.clipped > 0);
    await action('cab');
    await p.waitForFunction(() => window.frameCheck.eye > 3 && window.frameCheck.clipped === 0);
    const seated = await sample();
    assert.equal(await slider.getAttribute('max'), '300');
    assert.equal(await slider.getAttribute('aria-label'), 'Test speedometer');
    await slider.fill('268');
    assert.equal(await slider.getAttribute('aria-valuetext'), '268 km/h');
    assert.equal(await p.locator('.rr-find-car span').textContent(), '268 km/h');
    await fits(320, 568);
    await fits(568, 320);
    await fits(359, 600);
    await fits(393, 852);
    await fits(390, 844);
    await p.locator('#rr-exhibit canvas').press('ArrowRight');
    await p.waitForFunction((q) => Math.abs(window.frameCheck.pitch - q) > 0.001, seated.pitch);
    assert.equal((await sample()).x, seated.x);
    await action('in');
    await action('cab');
    assert.equal(await slider.getAttribute('aria-valuetext'), '268 km/h');
    await action('wheels');
    assert.equal(await slider.getAttribute('max'), '1000');
    assert.equal(await slider.getAttribute('aria-label'), 'Move along the train');
    await action('wheels');
    await action('door');
    await p.waitForFunction(() => window.frameCheck.clipped === 0);
    await action('door');
    await slider.fill('430');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 7 of 16');
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 7 of 16');
    await action('rear');
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 16 of 16');
    await fits(320, 568);
    await fits(1024, 768);
    // WebKit can deliver the last resize after setViewportSize resolves.
    // Count actual display frames so a slow GPU cannot pass an idle check
    // just by blocking the render thread throughout the sample.
    await p.evaluate(async () => {
      let previous = window.frameCheck.n,
        idle = 0;
      for (let i = 0; i < 30; i++) {
        await new Promise(requestAnimationFrame);
        idle = previous === window.frameCheck.n ? idle + 1 : 0;
        if (idle >= 5) return;
        previous = window.frameCheck.n;
      }
      throw Error('Preview did not settle after resize');
    });
    const rest = await sample();
    await p.evaluate(async () => {
      for (let i = 0; i < 9; i++) await new Promise(requestAnimationFrame);
    });
    assert.deepEqual(await sample(), rest, 'Idle preview drew another frame');
    await action('front');
    const recline = p.locator('[data-model=recline]');
    assert.equal(await recline.getAttribute('aria-label'), 'Green Car');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 13');
    await fits(320, 568);
    await action('recline');
    await p.waitForFunction(() => window.frameCheck.comfort === 1123 && window.frameCheck.green === 200);
    assert.equal(await recline.getAttribute('aria-label'), 'Sit up');
    await action('blinds');
    await p.waitForFunction(() => window.frameCheck.blinds === 550);
    await fits(568, 320);
    await action('blinds');
    await action('recline');
    await p.waitForFunction(() => !window.frameCheck.comfort && !window.frameCheck.green);
    await action('tour');
    await action('recline');
    assert.match(await p.locator('.rr-caption span').textContent(), /Green Car.*8/);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 17');
    await action('tour');
    await action('rear');
    await action('tour');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 15 of 15');
    await p.waitForFunction(() => window.frameCheck.x < -393 && window.frameCheck.x > -395);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:923');
    await ready();
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 2 of 7');
    await fits(320, 568);
    await fits(360, 760);
    await fits(568, 320);
    await slider.fill('335');
    await action('roof');
    await p.waitForFunction(
      () => window.frameCheck.eye > 9 && window.frameCheck.x < -49 && window.frameCheck.x > -55,
    );
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 3 of 7');
    await slider.fill('640');
    await action('roof');
    await p.waitForFunction(
      () => window.frameCheck.eye > 9 && window.frameCheck.x < -125 && window.frameCheck.x > -131,
    );
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 7');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:E5');
    await ready();
    // Reduced motion goes straight to the latch. Check the rendered
    // face positions, including both parents, and the real input targets.
    await fits(320, 568);
    await action('join');
    const coupled = () =>
      p.waitForFunction(
        () =>
          window.frameCheck.heads.length === 2 && window.frameCheck.heads.every((x) => Math.abs(x) < 0.0001),
      );
    await coupled();
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Joined');
    await fits(320, 568);
    await fits(568, 320);
    await action('both');
    await p.waitForFunction(() => window.frameCheck.focal < 3.1);
    assert.equal(await p.locator('[data-model=both]').getAttribute('aria-label'), 'Close up');
    await action('couple');
    await p.waitForFunction(() => window.frameCheck.heads[1] < -7);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Apart');
    await slider.fill('490');
    await p.waitForFunction(() => Math.abs(window.frameCheck.heads[1] + 2.1) < 0.0001);
    await action('couple');
    await coupled();
    await action('front');
    await p.waitForFunction(() => window.frameCheck.heads.length === 0);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 1 of 10');
    assert.deepEqual(await state(), initial);
    const lift = p.locator('[data-model=lift]');
    assert.ok(await lift.isHidden());
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 3 of 10');
    assert.equal(await lift.getAttribute('aria-label'), 'Raise arm');
    await fits(320, 568);
    await p.waitForFunction(() => window.frameCheck.pans[0] < 4.61 && window.frameCheck.pans[1] > 5.14);
    await action('lift');
    await p.waitForFunction(() => window.frameCheck.pans[0] > 5.14 && window.frameCheck.pans[1] < 4.61);
    assert.equal(await lift.getAttribute('aria-label'), 'Lower arm');
    await action('partner');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 7 of 10');
    assert.equal(await lift.getAttribute('aria-label'), 'Raise arm');
    await fits(568, 320);
    await action('lift');
    await p.waitForFunction(() => window.frameCheck.pans[0] < 4.61 && window.frameCheck.pans[1] > 5.14);
    await action('front');
    assert.ok(await lift.isHidden());
    const firstClass = p.locator('[data-model=recline]');
    assert.equal(await firstClass.getAttribute('aria-label'), 'GranClass');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 6');
    await fits(320, 568);
    await action('blinds');
    await p.waitForFunction(() => window.frameCheck.blinds === 304);
    await action('blinds');
    await p.waitForFunction(() => window.frameCheck.blinds === 0);
    await action('tour');
    await slider.fill('850');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 14');
    await action('recline');
    assert.equal(await firstClass.getAttribute('aria-label'), 'Recline');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 6');
    await fits(568, 320);
    await action('recline');
    await p.waitForFunction(() => window.frameCheck.tilted);
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 6 of 6');
    await p.waitForFunction(() => window.frameCheck.x < -229 && window.frameCheck.x > -234);
    await action('recline');
    await p.waitForFunction(() => !window.frameCheck.tilted);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 10 of 10');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:H5');
    await ready();
    await action('join');
    await coupled();
    assert.equal(await p.locator('.rr-caption h2').textContent(), 'H5 + E6');
    await action('front');
    await action('recline');
    await fits(320, 568);
    await action('blinds');
    await p.waitForFunction(() => window.frameCheck.blinds === 304);
    await action('recline');
    await p.waitForFunction(() => window.frameCheck.tilted && window.frameCheck.blinds === 304);
    await fits(568, 320);
    await action('blinds');
    await p.waitForFunction(() => window.frameCheck.tilted && window.frameCheck.blinds === 0);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:E2');
    await ready();
    assert.equal(await p.locator('[data-model=join]').count(), 0);
    assert.equal(await p.locator('[data-model=tour]').count(), 0);
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 4 of 10');
    await slider.fill('845');
    await action('door');
    // Car 9 only has its aft entrance. Look toward the Green Car from behind.
    await p.waitForFunction(() => window.frameCheck.x < -230 && window.frameCheck.x > -233);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 9 of 10');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.emulateMedia({ reducedMotion: 'no-preference' });
    await tap('look:E6');
    await ready();
    await action('join');
    await p.waitForFunction(() => window.frameCheck.heads[1] < -6);
    await action('couple');
    const held = await slider.inputValue();
    await p.waitForTimeout(160);
    assert.equal(await slider.inputValue(), held);
    await slider.fill('965');
    await action('couple');
    await coupled();
    await action('light');
    await action('side');
    await p.waitForFunction(() => !window.frameCheck.heads.length);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 11 · 1 of 7');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.emulateMedia({ reducedMotion: 'reduce' });
    await tap('look:E8');
    await ready();
    const blinds = p.locator('[data-model=shade]');
    assert.equal(await blinds.isVisible(), false);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 11 · 1 of 7');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 7');
    await fits(320, 568);
    await fits(568, 320);
    await action('shade');
    await p.waitForFunction(() => window.frameCheck.blinds === 186);
    assert.equal(await blinds.getAttribute('aria-label'), 'Raise blinds');
    await action('tour');
    await slider.fill('200');
    await action('tour');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 11 of 11');
    await action('shade');
    await p.waitForFunction(() => window.frameCheck.blinds === 0);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 12 · 2 of 7');
    await action('rear');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 17 · 7 of 7');
    await action('door');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 11');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:500');
    await ready();
    const smallCab = p.locator('[data-model=meter]');
    assert.equal(await smallCab.getAttribute('aria-label'), 'Kids’ cab');
    await action('meter');
    await p.waitForFunction(() => window.frameCheck.eye < 2.4 && window.frameCheck.x < -187);
    assert.equal(await smallCab.getAttribute('aria-label'), 'Seats');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Kids’ cab · Car 8');
    await slider.fill('183');
    assert.equal(await slider.getAttribute('aria-valuetext'), '183 km/h');
    await fits(320, 568);
    await action('power');
    assert.equal(await slider.getAttribute('aria-valuetext'), '208 km/h');
    await fits(568, 320);
    await action('brake');
    assert.equal(await slider.getAttribute('aria-valuetext'), '183 km/h');
    await slider.fill('0');
    await action('power');
    assert.equal(await slider.getAttribute('aria-valuetext'), '25 km/h');
    await action('meter');
    assert.equal(await p.locator('[data-model=power]').isVisible(), false);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 11 of 11');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 8 of 8');
    await action('front');
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 2 of 8');
    await slider.fill('437');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 20');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 20 of 20');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 4 of 8');
    await action('rear');
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 7 of 8');
    await action('rear');
    await action('tour');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 11 of 11');
    await action('tour');
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 8 of 8/);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:500W');
    await ready();
    const tray = p.locator('[data-model=table]');
    assert.equal(await tray.getAttribute('aria-label'), 'Green Car');
    assert.equal(await p.locator('[data-model=meter]').count(), 0);
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 16');
    await action('table');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Green Car · Car 8');
    assert.equal(await tray.getAttribute('aria-label'), 'Open tables');
    await fits(320, 568);
    await action('table');
    await p.waitForFunction(() => window.frameCheck.tables === 200);
    assert.equal((await sample()).leaves, 400);
    assert.equal(await tray.getAttribute('aria-label'), 'Fold tables');
    await action('tour');
    await slider.fill('530');
    await action('table');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Green Car · Car 9');
    await fits(568, 320);
    await action('table');
    await p.waitForFunction(() => window.frameCheck.leaves === 0);
    await action('rear');
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 13 of 16');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:Kamome');
    await ready();
    assert.equal(await tray.getAttribute('aria-label'), 'Tables');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Reserved · Car 1');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 4 of 11');
    await slider.fill('0');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 11');
    await slider.fill('300');
    await fits(320, 568);
    await action('table');
    await p.waitForFunction(() => window.frameCheck.tables === 158);
    await action('blinds');
    await p.waitForFunction(() => window.frameCheck.tables === 158 && window.frameCheck.blinds === 184);
    await action('tour');
    await slider.fill('417');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Reserved · Car 3');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 12 of 12');
    await fits(568, 320);
    await action('rear');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Inside · Car 6');
    await action('table');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Reserved · Car 2');
    await action('table');
    await p.waitForFunction(() => window.frameCheck.leaves === 0);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    const turn = p.locator('[data-model=turn]');
    await tap('look:Chuo');
    await ready();
    await action('tour');
    assert.equal(await turn.isVisible(), false);
    await action('tour');
    await action('level');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Upstairs · Car 4');
    await fits(320, 568);
    await action('turn');
    await p.waitForFunction(() => window.frameCheck.turned === 180);
    await action('level');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Downstairs · Car 4');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 10 of 10');
    await fits(568, 320);
    await action('tour');
    await slider.fill('366');
    await action('level');
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Upstairs · Car 5');
    await action('turn');
    await p.waitForFunction(() => window.frameCheck.turned === 0);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:800');
    await ready();
    assert.equal(await turn.isVisible(), false);
    await action('door');
    await p.waitForFunction(() => window.frameCheck.x < -20 && window.frameCheck.x > -31);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 12');
    await fits(320, 568);
    await fits(568, 320);
    await action('turn');
    await p.waitForFunction(() => window.frameCheck.turned === 392);
    assert.equal(await turn.getAttribute('aria-label'), 'Turn back');
    await action('tour');
    await action('rear');
    await action('tour');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 14 of 14');
    await action('turn');
    await p.waitForFunction(() => window.frameCheck.turned === 0);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 6 of 6');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:E7');
    await ready();
    const tilt = p.locator('[data-model=recline]');
    assert.equal(await tilt.isVisible(), false);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 6');
    assert.equal(await tilt.getAttribute('aria-label'), 'Recline');
    await fits(320, 568);
    await fits(568, 320);
    await action('recline');
    await p.waitForFunction(() => window.frameCheck.tilted);
    assert.equal(await tilt.getAttribute('aria-label'), 'Sit up');
    assert.equal(await tilt.getAttribute('aria-pressed'), 'true');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 6 of 6');
    await p.waitForFunction(() => window.frameCheck.x > -289 && window.frameCheck.x < -287);
    await action('recline');
    await p.waitForFunction(() => !window.frameCheck.tilted);
    await action('tour');
    assert.equal(await tilt.isVisible(), false);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 12 of 12');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:0');
    await ready();
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Stool 1 of 13');
    await p.waitForFunction(() => Math.abs(window.frameCheck.x + 112.578) < 0.01);
    await fits(320, 568);
    await fits(568, 320);
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Stool 13 of 13');
    await action('meter');
    assert.equal(await slider.getAttribute('max'), '210');
    await slider.fill('210');
    assert.equal(await slider.getAttribute('aria-valuetext'), '210 km/h');
    await fits(390, 844);
    await action('meter');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Stool 13 of 13');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 12');
    await action('rear');
    await action('tour');
    await p.waitForFunction(() => Math.abs(window.frameCheck.x + 214.778) < 0.01);
    await action('meter');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 9 of 12');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:100');
    await ready();
    await action('tour');
    await p.waitForFunction(
      () => window.frameCheck.x < -198 && Math.abs(window.frameCheck.eye - 3.703) < 0.02,
    );
    await fits(390, 844);
    await fits(320, 568);
    await fits(568, 320);
    await fits(1024, 768);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 6');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 6 of 6');
    await p.waitForFunction(() => window.frameCheck.x > -187 && window.frameCheck.x < -185);
    await action('light');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 8 of 16');
    await action('door');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.locator('.rr-shelf-head select').selectOption('3');
    const scroll = () => p.locator('.rr-shelf').evaluate((s) => s.scrollTop);
    await p.setViewportSize({ width: 390, height: 844 });
    await p.locator('[data-ride="look:9600"]').scrollIntoViewIfNeeded();
    const top = await scroll();
    await tap('look:9600');
    await ready();
    await fits(320, 568);
    await p.waitForFunction(() => window.frameCheck.covered === true);
    await action('pistons');
    await p.waitForFunction(() => window.frameCheck.covered === false);
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Pistons · 610 mm stroke');
    await fits(320, 568);
    const revolve = p.locator('[data-model=revolve]');
    assert.equal(await slider.getAttribute('max'), '360');
    await slider.fill('180');
    assert.equal(await slider.getAttribute('aria-valuetext'), '180 degrees');
    assert.equal(await revolve.getAttribute('aria-label'), 'Play');
    await fits(568, 320);
    await slider.fill('359');
    await action('revolve');
    await p.waitForFunction(() => document.querySelector('#rr-exhibit input').valueAsNumber < 135);
    await action('revolve');
    const heldAngle = await slider.inputValue();
    await p.waitForTimeout(130);
    assert.equal(await slider.inputValue(), heldAngle);
    await p.setViewportSize({ width: 390, height: 844 });
    await action('rear');
    await p.waitForFunction(() => window.frameCheck.covered === true);
    assert.equal(await slider.getAttribute('max'), '1000');
    assert.equal(await revolve.isVisible(), false);
    await action('cab');
    await p.waitForFunction(() => window.frameCheck.x > -19 && window.frameCheck.eye > 3);
    assert.doesNotMatch(await p.locator('.rr-caption span').textContent(), /Rear cab/);
    await slider.fill('27');
    assert.equal(await slider.getAttribute('aria-valuetext'), '27 km/h');
    await action('turntable');
    await p.waitForFunction(() => Math.abs(window.frameCheck.bridge + (4.5 * Math.PI) / 20) < 0.0001);
    // Exercise reversals as well as the reduced-motion controls above.
    const safe = await p.evaluate(async () => {
      const { shunter, bays } = await import('./roundhouse.js');
      const t = shunter();
      t.park();
      for (let i = 0; i < 137; i++) t.step(0.017, false);
      if (t.distance < 1) return false;
      for (const bay of [bays - 1, 0, 7]) {
        t.select(bay);
        t.park();
        for (let k = 0; k < 840 && t.active; k++) {
          const before = t.angle,
            previous = t.distance;
          t.step(0.021, false);
          if (before !== t.angle && (previous !== 0 || t.distance !== 0)) return false;
        }
        if (t.active || t.distance < 31 || Math.abs(t.angle + ((bay + 0.5) * Math.PI) / bays) > 1e-5)
          return false;
      }
      return true;
    });
    assert.ok(safe, 'The turntable must wait for the engine to return');
    await fits(320, 568);
    await fits(568, 320);
    await fits(390, 844);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 5');
    const sign12 = (await sample()).bay12;
    await p.touchscreen.tap(sign12.x, sign12.y);
    await p.waitForFunction(() => Math.abs(window.frameCheck.bridge + (11.5 * Math.PI) / 20) < 0.0001);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 12');
    await action('park');
    await p.waitForFunction(() => window.frameCheck.axle > 23.5);
    assert.match(await p.locator('.rr-caption span').textContent(), /Bay 12.*Parked/);
    await action('bay');
    await p.waitForFunction(() => window.frameCheck.axle < 8.19);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 13');
    await slider.fill('19');
    await action('bay');
    await p.waitForFunction(() => Math.abs(window.frameCheck.bridge + (0.5 * Math.PI) / 20) < 0.0001);
    await action('turntable');
    await p.waitForFunction(() => !window.frameCheck.bridge && window.frameCheck.axle < 0.001);
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.windowView === 'pagoda.webp');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 1 of 11');
    await action('rear');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 1 of 10');
    await action('wheels');
    await p.keyboard.press('Escape');
    await closed();
    assert.ok(Math.abs(top - (await scroll())) < 2);
    assert.equal(await p.locator('.rr-shelf-head select').inputValue(), '3');
    await tap('look:D51');
    await ready();
    await fits(320, 568);
    await action('pack');
    await p.waitForFunction(() => window.frameCheck.loading < -0.87 && window.frameCheck.cases?.length === 3);
    await fits(568, 320);
    await fits(320, 568);
    await fits(390, 844);
    const parcels = (await sample()).cases;
    assert.ok(parcels.every(({ lane }) => lane < -2.34));
    await p.touchscreen.tap(parcels[1].x, parcels[1].y);
    await p.waitForFunction(() => window.frameCheck.cases[1].lane > 0.2);
    await action('carry');
    await action('carry');
    await p.waitForFunction(
      () => window.frameCheck.loading === 0 && window.frameCheck.cases.every(({ lane }) => lane > 0.2),
    );
    assert.match(await p.locator('.rr-caption span').textContent(), /3 on board/);
    assert.equal(await p.locator('[data-model=carry]').getAttribute('aria-label'), 'Unload');
    await action('nextcase');
    await slider.fill('1');
    await action('carry');
    await p.waitForFunction(
      () => window.frameCheck.loading < -0.87 && window.frameCheck.cases[1].lane < -2.34,
    );
    const smooth = await p.evaluate(async () => {
      const { porter } = await import('./ohani.js');
      const cart = porter();
      cart.transfer(0);
      cart.transfer(1);
      cart.transfer(2);
      for (let n = 0; n < 184; n++) {
        if (n === 47 || n === 61) cart.transfer(2);
        cart.step(0.02, false);
        if (cart.gap !== 1 && cart.lift.some((x) => x > 0 && x < 1)) return false;
      }
      return cart.aboard === 3 && !cart.busy && cart.gap === 0;
    });
    assert.ok(smooth, 'Keep the doors open until the luggage is clear');
    await action('pack');
    await p.waitForFunction(
      () => window.frameCheck.loading === 0 && window.frameCheck.cases.every(({ lane }) => lane > 0.2),
    );
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 1 of 6');
    await action('side');
    await slider.fill('408');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 1 of 11');
    await action('rear');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 1 of 10');
    await action('close');
    await closed();
    await tap('look:Gunma');
    await ready();
    await p.waitForFunction(() => window.frameCheck.sashes.length === 6);
    await fits(320, 568);
    await action('pistons');
    await fits(320, 568);
    await p.waitForFunction(() => window.frameCheck.covered === false);
    assert.equal(await p.locator('.rr-caption span').textContent(), 'Pistons · 660 mm stroke');
    await action('tour');
    assert.equal(await p.locator('[data-model=pistons]').isVisible(), false);
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Inside · Car 1');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 10 of 10');
    await action('sash');
    await p.waitForFunction(
      () =>
        window.frameCheck.sashes.length === 6 &&
        window.frameCheck.sashes.every((z) => Math.abs(z - 0.445) < 0.0001),
    );
    assert.equal(await p.locator('[data-model=sash]').getAttribute('aria-label'), 'Close windows');
    await fits(568, 320);
    await action('sash');
    await p.waitForFunction(() => window.frameCheck.sashes.every((z) => z === 0));
    await action('door');
    await p.waitForFunction(() => window.frameCheck.covered === true);
    assert.equal(await p.locator('[data-model=sash]').isVisible(), false);
    assert.equal(await p.locator('[data-model=pistons]').isVisible(), true);
    await action('rear');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Inside · Car 6');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await p.locator('.rr-shelf-head select').selectOption('0');
    await tap('look:LSE');
    await ready();
    const curtain = (expected) =>
      p.waitForFunction((n) => {
        const marks = window.frameCheck.signs;
        return marks.length === 2 && marks.every((y) => Math.abs(3 * y + n - 2) < 0.0001);
      }, expected);
    await fits(320, 568);
    await action('mark');
    await curtain(0);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Hakone');
    await action('mark');
    await curtain(1);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Sagami');
    await slider.fill('2');
    await curtain(2);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Enoshima');
    await fits(320, 568);
    await fits(568, 320);
    await action('rear');
    await action('mark');
    await curtain(2);
    assert.match(await p.locator('.rr-caption span').innerText(), /Car 11$/);
    await action('mark');
    await curtain(3);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Hakone');
    await action('panorama');
    await p.waitForFunction(() => window.frameCheck.x < -143);
    await action('panorama');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 9');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:K80000');
    await ready();
    await action('recline');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 7');
    assert.match(await p.locator('.rr-caption span').textContent(), /Premium.*1/);
    await fits(320, 568);
    await action('recline');
    await p.waitForFunction(() => window.frameCheck.shellBacks === 42 && window.frameCheck.shellLegs === 42);
    await action('light');
    await p.waitForFunction(
      () => window.frameCheck.arrival && window.frameCheck.windowView === 'moonrise.webp',
    );
    await action('light');
    await p.waitForFunction(
      () => window.frameCheck.arrival === false && window.frameCheck.windowView === 'torii.webp',
    );
    await fits(568, 320);
    await action('recline');
    await p.waitForFunction(() => !window.frameCheck.shellBacks && !window.frameCheck.shellLegs);
    await action('tour');
    await slider.fill('155');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 13');
    assert.match(await p.locator('.rr-caption span').textContent(), /Regular.*2/);
    await action('rear');
    await action('tour');
    assert.match(await p.locator('.rr-caption span').textContent(), /Premium.*8/);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:400L');
    await ready();
    await fits(320, 568);
    await action('join');
    await p.waitForFunction(
      () =>
        window.frameCheck.heads.length === 2 && window.frameCheck.heads.every((x) => Math.abs(x) < 0.0001),
    );
    assert.equal(await p.locator('.rr-caption h2').textContent(), '200 + 400');
    assert.match(await p.locator('.rr-caption span').textContent(), /Fukushima/);
    await action('both');
    await fits(568, 320);
    await action('couple');
    await p.waitForFunction(() => window.frameCheck.heads[1] < -7);
    await action('front');
    await action('tour');
    assert.match(await p.locator('.rr-caption span').textContent(), /Green Car.*11/);
    await action('shade');
    await p.waitForFunction(() => window.frameCheck.blinds === 204);
    await action('rear');
    await action('tour');
    assert.match(await p.locator('.rr-caption span').textContent(), /Inside.*17/);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:200');
    await ready();
    await fits(320, 568);
    await action('join');
    await p.waitForFunction(
      () =>
        window.frameCheck.heads.length === 2 && window.frameCheck.heads.every((x) => Math.abs(x) < 0.0001),
    );
    await action('front');
    await action('snow');
    await p.waitForFunction(() => window.frameCheck.plow?.speed === 0.5);
    assert.equal(await slider.getAttribute('max'), '240');
    assert.equal(await slider.getAttribute('aria-label'), 'Snowplow speed');
    await slider.fill('240');
    await p.waitForFunction(() => window.frameCheck.plow?.speed === 1);
    const cloud = (await sample()).plow;
    assert.ok(cloud.count > 4000);
    await action('light');
    await p.waitForFunction(() => window.frameCheck.plow?.dark === 1);
    assert.equal((await sample()).plow.travel, cloud.travel);
    await p.emulateMedia({ reducedMotion: 'no-preference' });
    await action('light');
    await p.waitForFunction((x) => window.frameCheck.plow?.travel > x + 0.37, cloud.travel);
    await fits(568, 320);
    await slider.fill('0');
    await p.waitForFunction(() => window.frameCheck.plow?.speed === 0);
    const stopped = (await sample()).plow.travel;
    await action('light');
    await p.waitForFunction(() => window.frameCheck.plow?.dark === 1);
    assert.equal((await sample()).plow.travel, stopped);
    await action('snow');
    await p.waitForFunction(() => !window.frameCheck.plow);
    await p.emulateMedia({ reducedMotion: 'reduce' });
    await action('recline');
    assert.match(await p.locator('.rr-caption span').textContent(), /Green Car.*9/);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 13');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:300');
    await ready();
    await fits(320, 568);
    await action('roof');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 6 of 16');
    await p.waitForFunction(() => window.frameCheck.pans[0] < 4.53 && window.frameCheck.pans[1] > 5.17);
    await action('lift');
    await p.waitForFunction(() => window.frameCheck.pans[0] > 5.17 && window.frameCheck.pans[1] < 4.53);
    await action('partner');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 12 of 16');
    await action('front');
    await action('box');
    for (const [i, name] of [
      [1, 'Matcha'],
      [2, 'Strawberry'],
      [0, 'Vanilla'],
    ]) {
      await fits(...(i === 2 ? [568, 320] : [390, 844]));
      await p.waitForFunction(
        () =>
          window.frameCheck.flavors?.length === 3 && window.frameCheck.flavors.every((f) => f.angle === 0),
      );
      const cup = (await sample()).flavors[i];
      await p.touchscreen.tap(cup.x, cup.y);
      await p.waitForFunction(
        (i) => window.frameCheck.flavors?.[i].angle > 2.05 && window.frameCheck.scoop === 'Spoonful ' + i,
        i,
      );
      assert.equal(await slider.getAttribute('aria-valuetext'), name + ' · Car 7');
      await action('box');
    }
    await action('tour');
    await action('recline');
    assert.match(await p.locator('.rr-caption span').textContent(), /Green Car.*8/);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:RailStar');
    await ready();
    await fits(320, 568);
    await action('recline');
    assert.match(await p.locator('.rr-caption span').textContent(), /Saloon.*4/);
    await action('tour');
    await action('box');
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'miyajima.webp' && window.frameCheck.bento,
    );
    const lunches = ['Takoyaki', 'Steak', 'Sushi', 'Rice balls'];
    const tables = new Set();
    for (const [i, dish] of lunches.entries()) {
      if (i) await action('box');
      await p.waitForFunction(
        (i) => window.frameCheck.bento?.meal === 'Bento ' + i && window.frameCheck.bento.angle === 0,
        i,
      );
      if (i % 2) await fits(568, 320);
      else await fits(390, 844);
      const spot = (await sample()).bento;
      tables.add(spot.table.join());
      await p.touchscreen.tap(spot.x, spot.y);
      await p.waitForFunction(() => window.frameCheck.bento?.angle > 2.045);
      assert.equal(await slider.getAttribute('aria-valuetext'), dish + ' · Room ' + (i + 1));
    }
    assert.equal(tables.size, 4);
    await slider.fill('0');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Shin-Osaka · Room 1');
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'miyajima-moon.webp');
    await action('rear');
    await action('tour');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 9 of 9');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:700');
    await ready();
    await fits(320, 568);
    await action('phone');
    await p.waitForFunction(() => window.frameCheck.dial?.length === 12);
    assert.equal(await slider.getAttribute('aria-valuetext'), '1 · Tokyo');
    for (const [w, h] of [
      [390, 844],
      [568, 320],
    ]) {
      await fits(w, h);
      for (const i of [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0]) {
        const { x, y } = (await sample()).dial[i];
        await p.touchscreen.tap(x, y);
        await p.waitForFunction((i) => window.frameCheck.dial[i].lit, i);
        assert.equal((await sample()).dial.filter((k) => k.lit).length, 1);
        assert.equal((await slider.getAttribute('aria-valuetext')).charAt(0), '123456789*0#'[i]);
      }
    }
    await action('phone');
    assert.equal(await slider.getAttribute('aria-valuetext'), '2 · Shinagawa');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), '# · Shin-Osaka');
    await action('phone');
    await p.keyboard.press('0');
    assert.equal(await slider.getAttribute('aria-valuetext'), '0 · Kyoto');
    await p.waitForFunction(() => window.frameCheck.dial?.every((k) => k.height === 0.996));
    await action('tour');
    await action('recline');
    assert.match(await p.locator('.rr-caption span').textContent(), /Green Car.*8/);
    await action('recline');
    await action('blinds');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:8620');
    await ready();
    await fits(320, 568);
    await action('pistons');
    assert.equal(await p.locator('[data-model=screen]').isVisible(), false);
    assert.equal(await p.locator('[data-model=tip]').isVisible(), false);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Wooden seats · Car 1');
    await p.waitForFunction(() => window.frameCheck.windowView === 'pagoda.webp');
    await fits(320, 568);
    await action('screen');
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'pagoda-rain.webp' && window.frameCheck.curtains?.width > 0.84,
    );
    assert.equal((await sample()).curtains.panels, 18);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Rain curtains · Car 1');
    await fits(390, 844);
    await p.touchscreen.tap(195, 422);
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'pagoda.webp' && !window.frameCheck.curtains,
    );
    await action('tip');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Folding seats · Car 2');
    await p.waitForFunction(() => window.frameCheck.deckSeats?.length === 2 && window.frameCheck.x < -50);
    for (const i of [0, 1]) {
      await fits(568, 320);
      const target = (await sample()).deckSeats[i];
      await p.touchscreen.tap(target.x, target.y);
      await p.waitForFunction(() => window.frameCheck.deckSeats?.every((item) => item.lift > 0.99));
      await action('tip');
      await p.waitForFunction(() =>
        window.frameCheck.deckSeats?.every((item) => Math.abs(item.lift) < 0.001),
      );
    }
    await action('room');
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'pagoda-moon.webp');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Rear deck · Car 2');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:C62');
    await ready();
    await fits(320, 568);
    await action('pistons');
    assert.equal(await p.locator('[data-model=lunch]').isVisible(), false);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Luggage room · Car 1');
    await p.waitForFunction(() => window.frameCheck.windowView === 'biwa.webp');
    await action('lunch');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Lunch · Car 9');
    await p.waitForFunction(() => window.frameCheck.lunch?.covered && !window.frameCheck.lunch.dish);
    await fits(390, 844);
    await p.touchscreen.tap(195, 422);
    await p.waitForFunction(
      () => window.frameCheck.lunch?.dish === 'Tsubame omelet' && !window.frameCheck.lunch.covered,
    );
    assert.equal(await p.locator('[data-model=lunch]').getAttribute('aria-label'), 'Next dish');
    await fits(568, 320);
    await p.touchscreen.tap(284, 152);
    await p.waitForFunction(() => window.frameCheck.lunch?.covered && !window.frameCheck.lunch.lift);
    await action('lunch');
    await p.waitForFunction(() => window.frameCheck.lunch?.dish === 'Tsubame sandwiches');
    await action('lunch');
    await action('lunch');
    await action('light');
    await p.waitForFunction(
      () =>
        window.frameCheck.windowView === 'biwa-moon.webp' &&
        window.frameCheck.lunch?.dish === 'Tsubame beef stew',
    );
    await action('lunch');
    await action('lunch');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Omelet · Car 9');
    await action('room');
    await p.waitForFunction(() => !window.frameCheck.lunch);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Dining car · Car 9');
    await action('balcony');
    await action('balcony');
    await p.waitForFunction(() => window.frameCheck.balcony?.slide === -0.849);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Open deck · Car 13');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:E353');
    await ready();
    await p.evaluate(async () => {
      const { Group, Matrix4, Vector3 } = await import('three');
      const { followCurve, suspension } = await import('./body-tilt.js');
      // Verify the poses submitted for repeated axles as well as the
      // parent objects. The draw batch lives outside the tilting shell.
      const { coachBatches } = await import('./coach.js');
      const { Mesh, BoxGeometry, MeshStandardMaterial } = await import('three');
      const train = new Group(),
        shape = new Group(),
        template = [];
      train.matrix.makeRotationX(0.83).setPosition(10, 20, 30);
      const wheel = new Mesh(new BoxGeometry(), new MeshStandardMaterial());
      shape.add(wheel);
      const batches = coachBatches(train, () => shape, false);
      const expected = [];
      for (const car of [1, 2]) {
        const body = new Group(),
          trucks = new Group();
        const axle = batches.piece(template, car, body);
        train.add(body);
        body.add(trucks);
        trucks.add(axle);
        body.matrix.makeRotationZ(car * 0.043).setPosition(-20 * car, car * 0.65, 0);
        axle.matrix.makeRotationY(0.492).setPosition(-4, 0, 0.405);
        expected.push(body.matrix.clone().multiply(axle.matrix));
        suspension({ body, trucks }, car === 1 ? 1 : -1, true);
      }
      batches.finish();
      batches.update();
      const mesh = train.children.find((o) => o.isInstancedMesh);
      for (const [i, target] of expected.entries()) {
        const placed = new Matrix4();
        mesh.getMatrixAt(i, placed);
        if (placed.elements.some((v, j) => Math.abs(v - target.elements[j]) > 1e-5))
          throw Error('Instanced axle left its truck');
      }
      batches.dispose();
      mesh.geometry.dispose();
      wheel.geometry.dispose();
      wheel.material.dispose();
      for (const side of [-1, 0, 1])
        for (const speed of [0, 16, 36]) {
          const coaches = Array.from({ length: 9 }, (_, i) => {
            const body = new Group();
            body.matrix.makeRotationZ(-side * i * 0.027).setPosition(-20.5 * i, 0, 0);
            return { body, trucks: new Group(), initial: body.matrix.clone() };
          });
          followCurve(coaches, speed);
          for (const { body, trucks, initial, tilt } of coaches) {
            const wheel = new Matrix4().multiplyMatrices(body.matrix, trucks.matrix);
            const spring = new Vector3(0, 0, 0.897);
            if (
              wheel.elements.some((v, i) => Math.abs(v - initial.elements[i]) > 1e-8) ||
              spring.clone().applyMatrix4(body.matrix).distanceTo(spring.applyMatrix4(initial)) > 1e-8 ||
              Math.sign(tilt) !== -Math.sign(side * speed) ||
              Math.abs(tilt) > 1 ||
              (speed === 36 && side && Math.abs(tilt) !== 1) ||
              (speed === 16 && side && Math.abs(tilt) >= 1)
            )
              throw Error('E353 wheels or suspension moved off the curve');
          }
        }
    });
    async function tiltCheck(degrees, label, cars = 9) {
      await p.waitForFunction(
        ([angle, n]) =>
          window.frameCheck.azusa?.length === n &&
          window.frameCheck.azusa.every((o) => o.level && Math.abs(o.lean - angle) < 0.0001),
        [degrees, cars],
      );
      assert.equal(await slider.getAttribute('aria-valuetext'), label);
    }
    await fits(320, 568);
    await action('tilt');
    await tiltCheck(-1.5, '1.50° left');
    await fits(568, 320);
    await action('tilt');
    await tiltCheck(1.5, '1.50° right');
    await slider.fill('500');
    await tiltCheck(0, 'Level');
    await slider.fill('250');
    await tiltCheck(-0.75, '0.75° left');
    await action('azusa');
    await tiltCheck(0, 'Green Car · Car 9');
    await p.waitForFunction(() => window.frameCheck.windowView === 'suwa.webp');
    await action('azusa');
    await tiltCheck(0, 'Azusa seats · Car 4');
    await action('front');
    await action('tour');
    await tiltCheck(0, 'Azusa seats · Car 4');
    await action('room');
    await tiltCheck(0, 'Window seat · Car 4');
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'suwa-moon.webp');
    await slider.fill('1000');
    await tiltCheck(0, 'Suitcase rack · Car 12');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:885');
    await ready();
    await fits(320, 568);
    await action('tilt');
    await tiltCheck(-4.5, '4.50° left', 6);
    await p.waitForFunction(() => window.frameCheck.collectors === 2);
    await fits(568, 320);
    await action('tilt');
    await tiltCheck(4.5, '4.50° right', 6);
    await action('partition');
    await tiltCheck(0, 'Front row · Car 1', 6);
    await p.waitForFunction(() => window.frameCheck.windowView === 'beppu.webp');
    await action('partition');
    const sonicButton = p.locator('[data-model=partition]');
    assert.equal(await sonicButton.getAttribute('aria-label'), 'Clear glass');
    await p.touchscreen.tap(284, 160);
    await p.waitForFunction(
      () => document.querySelector('[data-model=partition]').getAttribute('aria-label') === 'Frost glass',
    );
    await action('room');
    await tiltCheck(0, 'Window table · Car 1', 6);
    await fits(390, 844);
    await action('partition');
    const tablePose = async (open) =>
      p.waitForFunction((state) => {
        const t = window.frameCheck.sonicTable;
        return t?.open === state && t.count === 12 && t.rows === 4;
      }, open);
    await tablePose(true);
    const sonicTray = await p.evaluate(() => window.frameCheck.sonicTable);
    await p.touchscreen.tap(sonicTray.x, sonicTray.y);
    await tablePose(false);
    assert.equal(await sonicButton.getAttribute('aria-label'), 'Open table');
    await slider.fill('438');
    await tiltCheck(0, 'Gallery · Car 3', 6);
    for (const pair of ['800 Hito', 'Kamome Stars', '885 KiHa40']) {
      await p.waitForFunction(
        (expected) => window.frameCheck.posters?.map((m) => m.split(' ').pop()).join(' ') === expected,
        pair,
      );
      await action('partition');
    }
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'beppu-moon.webp');
    await slider.fill('1000');
    await tiltCheck(0, 'Window seat · Car 6', 6);
    await action('close');
    await closed();
    await tap('look:E1');
    const bothDecks = async (premium, last) => {
      await ready();
      const place = async (name, car) =>
        assert.equal(await slider.getAttribute('aria-valuetext'), name + ' · Car ' + car);
      await fits(320, 568);
      await action('tour');
      await place('Six across', 1);
      await action('stairs');
      await place('Downstairs', 1);
      await action('room');
      await place('Upper window', 1);
      await action('stairs');
      await place('Lower window', 1);
      await action('stairs');
      await place('Upper window', 1);
      await fits(568, 320);
      await action('front');
      await action('stairs');
      await place('Green Car', premium);
      await action('stairs');
      await place('Downstairs', premium);
      await action('stairs');
      await place('Green Car', premium);
      await slider.evaluate((e) => {
        e.value = 1000;
        e.dispatchEvent(new Event('input'));
      });
      await place('Lower window', last);
      await action('stairs');
      await place('Upper window', last);
      if (last === 16) {
        await slider.fill('493');
        await place('Lower window', 8);
        await action('room');
        await place('Six across', 9);
        await action('stairs');
        await place('Downstairs', 9);
      }
      if (last === 12) assert.equal(await p.locator('[data-model=cart]').count(), 0);
      if (last === 8 || last === 16) {
        await action('cart');
        const delivery = last === 16 ? 13 : 5;
        await place('Snack lift', delivery);
        await fits(320, 568);
        await fits(568, 320);
        await fits(390, 844);
        async function trolley(floor, inside) {
          await p.waitForFunction(
            ({ floor, inside }) => {
              const t = window.frameCheck.trolley;
              return (
                t &&
                Math.abs(t.floor - floor) < 0.0001 &&
                (inside ? t.gate > 0.99 && t.roll < -0.5 : t.gate < 0.04 && t.roll > 0.492) &&
                !document.querySelector('[data-model=cart]').disabled
              );
            },
            { floor, inside },
          );
          return (await sample()).trolley;
        }
        let cart = await trolley(1.27, false);
        await p.touchscreen.tap(cart.x, cart.y);
        cart = await trolley(2.546, true);
        await place('Upper deck', delivery);
        await fits(320, 568);
        await action('cart');
        cart = await trolley(0.911, true);
        await place('Lower deck', delivery);
        await p.touchscreen.tap(cart.x, cart.y);
        await trolley(1.27, false);
        await place('Snack lift', delivery);
        await action('cart');
        await action('room');
        await place('Upstairs', delivery + 1);
        await p.waitForFunction(() => !window.frameCheck.trolley);
        await action('front');
        await action('cart');
        await place('Snack lift', 5);
        await trolley(1.27, false);
      }
      if (last === 8 || last === 16) {
        await action('front');
        await action('join');
        await p.waitForFunction(
          () =>
            window.frameCheck.heads.length === 2 &&
            window.frameCheck.heads.every((x) => Math.abs(x) < 0.0001),
        );
        assert.equal(await p.locator('.rr-caption h2').textContent(), 'E4 + E4');
        assert.equal(await p.locator('.rr-caption span').textContent(), 'Takasaki · Cars 8 + 9');
        await action('both');
        await fits(320, 568);
        await action('couple');
        await p.waitForFunction(() => window.frameCheck.heads[1] < -7);
        await slider.fill('450');
        await p.waitForFunction(() => {
          const [a, b] = window.frameCheck.heads;
          return Math.abs(a) < 0.0001 && Math.abs(b + 2.1) < 0.0001;
        });
        await action('front');
        await action('stairs');
        await place('Green Car', premium);
      } else assert.equal(await p.locator('[data-model=join]').count(), 0);
      await action('close');
      await closed();
      await p.setViewportSize({ width: 390, height: 844 });
    };
    await bothDecks(9, 12);
    await tap('look:E4');
    await bothDecks(7, 8);
    await tap('look:Max16');
    await bothDecks(7, 16);
    await tap('look:C58');
    await ready();
    await fits(320, 568);
    await action('pistons');
    assert.equal(await p.locator('[data-model=tea]').isVisible(), false);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Blue booths · Car 1');
    await action('tea');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Cherry blossom · Car 3');
    await p.waitForFunction(() => window.frameCheck.tea?.cups.length === 2);
    await fits(390, 844);
    const pot = async (set, fills) => {
      await p.waitForFunction(
        ({ set, fills }) => {
          const t = window.frameCheck.tea;
          return (
            t &&
            t.sets.length === 1 &&
            t.sets[0] === 'Glazed tea set ' + set &&
            t.cups.map((c) => Number(c.filled)).join('') === fills &&
            t.cups.every((c) => (c.filled ? c.z > 0.07 : c.z < 0.03))
          );
        },
        { set, fills },
      );
      return (await sample()).tea.cups;
    };
    const [, rightCup] = await pot(0, '00');
    await p.touchscreen.tap(rightCup.x, rightCup.y);
    await pot(0, '01');
    await fits(568, 320);
    const [leftCup] = await pot(0, '01');
    await p.touchscreen.tap(leftCup.x, leftCup.y);
    await pot(0, '11');
    assert.equal(await p.locator('[data-model=tea]').getAttribute('aria-label'), 'Next set');
    await action('tea');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Red maple · Car 3');
    await pot(1, '00');
    await action('light');
    await action('tea');
    await pot(1, '10');
    await action('tea');
    await pot(1, '11');
    await action('tea');
    await pot(2, '00');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Snow plum · Car 3');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Guard’s desk · Car 5');
    await p.waitForFunction(() => !window.frameCheck.tea);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Paleo');
    await ready();
    await fits(320, 568);
    await action('mark');
    await p.waitForFunction(() => window.frameCheck.badge);
    await fits(568, 320);
    const seasonal = new Set();
    for (const name of ['Blossom', 'River', 'Maple', 'Snow']) {
      assert.equal(await slider.getAttribute('aria-valuetext'), name);
      const face = (await sample()).badge;
      seasonal.add(face.map);
      await p.touchscreen.tap(face.x, face.y);
      await p.waitForFunction((old) => window.frameCheck.badge?.map !== old, face.map);
    }
    assert.equal(seasonal.size, 4);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Blossom');
    await fits(320, 568);
    await action('pistons');
    await fits(320, 568);
    await action('rear');
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.windowView === 'kuma.webp');
    assert.match(await p.locator('.rr-caption span').textContent(), /Inside.*4/);
    await action('sash');
    await p.waitForFunction(
      () =>
        window.frameCheck.sashes.length === 4 &&
        window.frameCheck.sashes.every((z) => Math.abs(z - 0.445) < 0.0001),
    );
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Hito');
    await ready();
    await fits(320, 568);
    await action('pistons');
    assert.equal(await p.locator('[data-model=stamp]').isVisible(), false);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Maple lounge · Car 1');
    await p.waitForFunction(() => window.frameCheck.windowView === 'kuma.webp');
    await action('stamp');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Kuma River · Car 2');
    await p.waitForFunction(() => window.frameCheck.stamp?.ink === false);
    await fits(390, 844);
    await p.touchscreen.tap(195, 422);
    await p.waitForFunction(() => window.frameCheck.stamp?.ink && window.frameCheck.stamp.lift > 0.162);
    assert.equal(await p.locator('[data-model=stamp]').getAttribute('aria-label'), 'Next card');
    await fits(568, 320);
    await p.touchscreen.tap(284, 152);
    await p.waitForFunction(() => window.frameCheck.stamp?.ink === false);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Cherry blossom · Car 2');
    await action('stamp');
    await p.waitForFunction(() => window.frameCheck.stamp?.ink);
    await action('stamp');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Mountain pass · Car 2');
    await action('stamp');
    await action('light');
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'kuma-moon.webp' && window.frameCheck.stamp?.ink,
    );
    await action('stamp');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Kuma River · Car 2');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Little red chair · Car 3');
    await p.waitForFunction(() => !window.frameCheck.stamp);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Ginga');
    await ready();
    await fits(320, 568);
    await action('pistons');
    assert.equal(await p.locator('[data-model=stars]').isVisible(), false);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Star car · Car 1');
    await p.waitForFunction(() => window.frameCheck.windowView === 'kitakami.webp');
    await action('stars');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Planetarium · Car 1');
    assert.ok(!(await sample()).planet);
    await fits(568, 320);
    await fits(390, 844);
    await p.touchscreen.tap(195, 422);
    await p.waitForFunction(() => window.frameCheck.planet === 1);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Scorpius · Car 1');
    await fits(320, 568);
    await fits(568, 320);
    await p.touchscreen.tap(284, 152);
    await p.waitForFunction(() => window.frameCheck.planet === 2);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Sagittarius · Car 1');
    await action('stars');
    await p.waitForFunction(() => window.frameCheck.planet === 3);
    await action('stars');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Cygnus · Car 1');
    await p.waitForFunction(() => window.frameCheck.planet === 4);
    await action('stars');
    await p.waitForFunction(() => !window.frameCheck.planet);
    await action('stars');
    await p.waitForFunction(() => window.frameCheck.planet === 1);
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Library · Car 2');
    await action('light');
    await p.waitForFunction(
      () => !window.frameCheck.planet && window.frameCheck.windowView === 'kitakami-moon.webp',
    );
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Lounge · Car 4');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:C11');
    await ready();
    await fits(320, 568);
    await action('pistons');
    assert.equal(await p.locator('[data-model=grill]').isVisible(), false);
    await p.setViewportSize({ width: 390, height: 844 });
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Tancho car · Car 1');
    await p.waitForFunction(() => window.frameCheck.windowView === 'kushiro.webp');
    await action('grill');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Coal stove · Car 2');
    await fits(320, 568);
    await fits(568, 320);
    await p.setViewportSize({ width: 390, height: 844 });
    await p.waitForFunction(() => window.frameCheck.stove?.y > 320);
    const stove = (await sample()).stove;
    await p.touchscreen.tap(stove.x, stove.y);
    await p.waitForFunction(() => window.frameCheck.stove?.curl > 0.99);
    await action('grill');
    await p.waitForFunction(() => window.frameCheck.stove?.curl < -0.99);
    await action('grill');
    await p.waitForFunction(() => window.frameCheck.stove?.curl === 0);
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Blue saloon · Car 3');
    await p.waitForFunction(() => !window.frameCheck.stove);
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'kushiro-moon.webp');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Coal stove · Car 3');
    await action('grill');
    await p.waitForFunction(() => window.frameCheck.stove?.curl > 0.99);
    await action('room');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Coal stove · Car 4');
    await p.waitForFunction(() => window.frameCheck.stove?.curl === 0);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Yama');
    await ready();
    await fits(320, 568);
    await fits(568, 320);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'D51 200');
    await slider.fill('190');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'C57 1');
    await action('wheels');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'C57 1');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Green Car · Car 1');
    await p.setViewportSize({ width: 390, height: 844 });
    await action('miniature');
    await p.waitForFunction(() => !!window.frameCheck.tinyEngine);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Museum · Car 3');
    const d51 = (await sample()).tinyEngine;
    assert.equal(d51.scale, 1 / 14.7);
    await p.touchscreen.tap(d51.x, d51.y);
    await p.waitForFunction((x) => window.frameCheck.tinyEngine.pin !== x, d51.pin);
    await action('room');
    await action('balcony');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Wood deck · Car 5');
    await action('balcony');
    await p.waitForFunction(() => window.frameCheck.balcony?.slide === -0.849);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Open deck · Car 5');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:C57');
    await ready();
    await fits(320, 568);
    await fits(568, 320);
    await action('pistons');
    assert.equal(await p.locator('[data-model=miniature]').isVisible(), false);
    await action('tour');
    await fits(320, 568);
    await fits(568, 320);
    assert.match(await slider.getAttribute('aria-valuetext'), /Car 5/);
    await p.setViewportSize({ width: 390, height: 844 });
    await action('miniature');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Museum · Car 3');
    await p.waitForFunction(() => !!window.frameCheck.tinyEngine);
    await fits(390, 844);
    const toy = (await sample()).tinyEngine;
    assert.equal(toy.scale, 1 / 14.7);
    assert.ok(Number.isFinite(toy.pin));
    await p.touchscreen.tap(toy.x, toy.y);
    await p.waitForFunction((x) => window.frameCheck.tinyEngine.pin !== x, toy.pin);
    const pin = (await sample()).tinyEngine.pin;
    await p.waitForTimeout(180);
    assert.equal((await sample()).tinyEngine.pin, pin, 'Reduced motion should turn once');
    await p.emulateMedia({ reducedMotion: 'no-preference' });
    await action('miniature');
    await p.waitForFunction((x) => window.frameCheck.tinyEngine.pin !== x, pin);
    assert.equal(await p.locator('[data-model=miniature]').getAttribute('aria-label'), 'Pause');
    await action('miniature');
    assert.equal(await p.locator('[data-model=miniature]').getAttribute('aria-label'), 'Run');
    await p.emulateMedia({ reducedMotion: 'reduce' });
    await action('room');
    await p.waitForFunction(() => !window.frameCheck.tinyEngine);
    await action('balcony');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Observation · Car 1');
    await action('balcony');
    await p.waitForFunction(() => window.frameCheck.balcony?.slide === -0.849);
    await fits(320, 568);
    await fits(568, 320);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Open deck · Car 1');
    await action('room');
    await p.waitForFunction(() => window.frameCheck.balcony.slide === 0);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:DD51');
    await ready();
    await p.waitForFunction(() => window.frameCheck.covered && window.frameCheck.far);
    await action('pistons');
    await p.waitForFunction(
      () => !window.frameCheck.covered && window.frameCheck.far && window.frameCheck.diesel?.count === 12,
    );
    assert.equal(await p.locator('.rr-caption span').textContent(), 'V12 · 200 mm stroke');
    await fits(320, 568);
    await slider.fill('120');
    await p.waitForFunction(
      () => Math.abs(window.frameCheck.diesel.z - 1.763 - 0.483 * Math.cos(Math.PI / 6)) < 0.00001,
    );
    await fits(568, 320);
    await slider.fill('300');
    await p.waitForFunction(
      () => Math.abs(window.frameCheck.diesel.z - 1.763 - 0.283 * Math.cos(Math.PI / 6)) < 0.00001,
    );
    await action('front');
    await p.waitForFunction(() => window.frameCheck.covered && window.frameCheck.far);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Annaka');
    await ready();
    await action('roof');
    assert.equal(await lift.getAttribute('aria-label'), 'Raise arm');
    await action('lift');
    assert.equal(await lift.getAttribute('aria-label'), 'Lower arm');
    await action('partner');
    assert.equal(await lift.getAttribute('aria-label'), 'Raise arm');
    assert.equal(await p.locator('[data-model=partner]').getAttribute('aria-label'), 'See Car 1');
    await action('close');
    await closed();
    await tap('look:EH500');
    await ready();
    await action('yard');
    await p.waitForFunction(() => window.frameCheck.spreader && window.frameCheck.parcels?.length === 24);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Box 1 of 24');
    await action('hoist');
    await p.waitForFunction(() => window.frameCheck.parcels[0].lane > 4.97);
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 3.*23 on board/);
    await slider.fill('23');
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 14.*23 on board/);
    await action('close');
    await closed();
    await tap('look:EF210');
    await ready();
    await action('yard');
    await p.waitForFunction(() => window.frameCheck.spreader && window.frameCheck.parcels?.length === 60);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Box 1 of 60');
    // Empty just the five slots of the first wagon. Its neighbour
    // remains full, even though they share the same shell and boxes.
    for (let i = 0; i < 5; i++) {
      await action('hoist');
      await action('nextbox');
    }
    await p.waitForFunction(() =>
      window.frameCheck.parcels.every((box, i) => (i < 5 ? box.lane > 4.97 : Math.abs(box.lane) < 0.01)),
    );
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 3.*55 on board/);
    await slider.fill('59');
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 13.*55 on board/);
    await action('nextbox');
    await action('hoist');
    await p.waitForFunction(() => window.frameCheck.parcels[0].deck === 1);
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 2.*56 on board/);
    await action('close');
    await closed();
    await tap('look:M250');
    await ready();
    await action('yard');
    await p.waitForFunction(() => window.frameCheck.spreader);
    assert.equal((await sample()).parcels.length, 28);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Box 1 of 28');
    for (const size of [
      [320, 568],
      [568, 320],
      [390, 844],
    ])
      await fits(...size);
    const craneTap = async (i) => {
      const { x, y } = (await sample()).parcels[i];
      await p.touchscreen.tap(x, y);
    };
    await craneTap(0);
    await p.waitForFunction(
      () => window.frameCheck.parcels[0].lane > 4.95 && window.frameCheck.parcels[0].deck < 0.05,
    );
    assert.match(await p.locator('.rr-caption span').textContent(), /27 on board/);
    assert.equal(await p.locator('[data-model=hoist]').getAttribute('aria-label'), 'Load');
    await action('nextbox');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Box 2 of 28');
    await slider.fill('27');
    await action('hoist');
    await p.waitForFunction(() => window.frameCheck.parcels[27].lane > 4.95);
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 16.*26 on board/);
    await action('nextbox');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Box 1 of 28');
    await p.waitForFunction(() => window.frameCheck.spreader[0] > -15);
    await craneTap(0);
    await p.waitForFunction(() => window.frameCheck.parcels[0].deck === 1);
    await p.emulateMedia({ reducedMotion: 'no-preference' });
    await action('hoist');
    await p.waitForFunction(() => window.frameCheck.parcels[0].deck > 1.45);
    const lifting = await sample();
    assert.ok(
      Math.abs(lifting.spreader[1] - lifting.parcels[0].deck - 2.641) < 0.001,
      'Locked to the box corners',
    );
    await action('hoist');
    await p.waitForFunction(() => window.frameCheck.parcels[0].deck === 1);
    await p.emulateMedia({ reducedMotion: 'reduce' });
    await action('yard');
    await p.waitForFunction(
      () =>
        !window.frameCheck.spreader &&
        window.frameCheck.parcels.every((c) => c.deck === 1 && Math.abs(c.lane) < 0.001),
    );
    assert.equal(await slider.getAttribute('aria-label'), 'Move along the train');
    await action('close');
    await closed();
    await tap('look:KiHa40');
    await ready();
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bay 1 of 13');
    await slider.fill('1000');
    await p.waitForFunction(() => window.frameCheck.x < -21.42);
    await action('tickets');
    await p.waitForFunction(() => window.frameCheck.stamps.length === 3);
    const printKey = p.locator('[data-model=tickets]');
    for (const [i, size] of [
      [0, [390, 844]],
      [1, [568, 320]],
      [2, [320, 568]],
    ]) {
      await fits(...size);
      const city = ['Tokyo', 'Kyoto', 'Fuji'][i];
      const key = (await sample()).stamps[i];
      await p.touchscreen.tap(key.x, key.y);
      await p.waitForFunction(
        (name) => window.frameCheck.ticket?.name === name,
        'Ticket ' + (i + 1) + ' ' + city,
      );
      assert.equal(await slider.getAttribute('aria-valuetext'), city);
      assert.equal(await printKey.getAttribute('aria-label'), 'Take ticket');
      const card = (await sample()).ticket;
      await p.touchscreen.tap(card.x, card.y);
      await p.waitForFunction(() => !window.frameCheck.ticket);
      assert.equal(await printKey.getAttribute('aria-label'), 'Print ' + city);
    }
    await action('tickets');
    await p.waitForFunction(() => window.frameCheck.ticket?.name === 'Ticket 4 Fuji');
    await action('tour');
    await p.waitForFunction(() => !window.frameCheck.ticket && !window.frameCheck.stamps.length);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:OM400');
    await ready();
    await action('sit');
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'harbor.webp' && window.frameCheck.x < -59,
    );
    await fits(320, 568);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Single seats · Car 4');
    const put = (await sample()).single;
    await p.touchscreen.tap(put.x, put.y);
    await p.waitForFunction(
      () => Math.abs(window.frameCheck.eye - 2.525) < 0.001 && window.frameCheck.side < -0.96,
    );
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 3 · Car 4');
    await fits(568, 320);
    await action('room');
    await p.waitForFunction(() => window.frameCheck.side > 0.96);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 4 · Car 4');
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'harbor-moon.webp');
    await action('sit');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Single seats · Car 4');
    await action('room');
    await action('room');
    await action('sit');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 15 · Car 4');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Cab window · Car 6');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:G1140');
    await ready();
    await action('lamps');
    await p.waitForFunction(
      () =>
        window.frameCheck.x < -14.7 && window.frameCheck.sconce?.level === 0 && window.frameCheck.ceiling > 3,
    );
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Side lamps · Car 1');
    await fits(320, 568);
    const bulb = (await sample()).sconce;
    await p.touchscreen.tap(bulb.x, bulb.y);
    await p.waitForFunction(() => window.frameCheck.sconce.level > 5 && !window.frameCheck.ceiling);
    assert.equal(await p.locator('[data-model=lamps]').getAttribute('aria-label'), 'Ceiling');
    await action('room');
    await p.waitForFunction(() => window.frameCheck.x < -20 && window.frameCheck.sconce.level > 5);
    await fits(568, 320);
    await action('lamps');
    await p.waitForFunction(() => window.frameCheck.sconce.level === 0 && window.frameCheck.ceiling > 3);
    await action('lamps');
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.sconce.level === 0 && window.frameCheck.ceiling > 3);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:G1000');
    await ready();
    await action('tour');
    await fits(320, 568);
    await action('bell');
    await p.waitForFunction(() => Math.abs(window.frameCheck.platform + 3.055) < 0.001);
    await action('room');
    await p.waitForFunction(() => window.frameCheck.platform === undefined);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Priority seats · Car 1');
    assert.equal(await p.locator('[data-model=bell]').getAttribute('aria-label'), 'Open doors');
    await slider.fill('1000');
    await action('bell');
    await p.waitForFunction(() => Math.abs(window.frameCheck.platform + 96 - 3.055) < 0.001);
    await fits(568, 320);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:205');
    await ready();
    await fits(320, 568);
    await action('tip');
    const pansAt = async (folded) =>
      p.waitForFunction((folded) => {
        const f = window.frameCheck;
        return (
          f.pads?.length === 10 &&
          f.x < -189 &&
          f.x > -192 &&
          f.pads.every((p) => Math.abs(p.z - (folded ? Math.sin(1.54) : 0)) < 0.001)
        );
      }, folded);
    await pansAt(false);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Folding seats · Car 10');
    const pan = (await sample()).pads[4];
    await p.touchscreen.tap(pan.x, pan.y);
    await pansAt(true);
    assert.equal(await p.locator('[data-model=tip]').getAttribute('aria-label'), 'Seats out');
    await fits(568, 320);
    await action('tip');
    await pansAt(false);
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Six doors · Car 10');
    await action('tip');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Standing room · Car 10');
    await p.waitForFunction(() => window.frameCheck.pads?.every((p) => p.z > 0.99));
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Rear cab · Car 11');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:201');
    await ready();
    await fits(320, 568);
    const classAt = (row) =>
      p.waitForFunction(
        (i) =>
          window.frameCheck.signs.length === 2 &&
          window.frameCheck.signs.every((y) => Math.abs(y * 5 + i - 4) < 0.000001),
        row,
      );
    await action('mark');
    await classAt(0);
    await p.waitForFunction(() => window.frameCheck.x > 4 && window.frameCheck.x < 6);
    const blind = (await sample()).blindsAt[0];
    await p.touchscreen.tap(blind.x, blind.y);
    await classAt(1);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Ōme Special Rapid');
    await fits(568, 320);
    await slider.fill('4');
    await classAt(4);
    await action('rear');
    await action('mark');
    await classAt(4);
    assert.match(await p.locator('.rr-caption span').textContent(), /Car 10$/);
    await p.waitForFunction(() => window.frameCheck.x < -204 && window.frameCheck.x > -206);
    const backBlind = (await sample()).blindsAt[1];
    await p.touchscreen.tap(backBlind.x, backBlind.y);
    await classAt(5);
    await action('front');
    await action('tour');
    await fits(390, 844);
    await p.waitForFunction(
      () => window.frameCheck.original === 0 && window.frameCheck.x < -6 && window.frameCheck.x > -7,
    );
    const bench = (await sample()).middle;
    await p.touchscreen.tap(bench.x, bench.y);
    await p.waitForFunction(() => window.frameCheck.original === 1);
    assert.equal(await p.locator('[data-model=cloth]').getAttribute('aria-label'), 'Blue seats');
    await action('room');
    await fits(320, 568);
    assert.equal((await sample()).original, 1);
    await action('cloth');
    await p.waitForFunction(() => window.frameCheck.original === 0);
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Rear cab · Car 10');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:103');
    await ready();
    await fits(320, 568);
    await action('fans');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Ceiling fans · Car 5');
    await fits(390, 844);
    await p.waitForFunction(() => window.frameCheck.fans?.length === 6 && window.frameCheck.x < -91);
    const fanControl = p.locator('[data-model=fans]');
    const blades = (await sample()).fans;
    assert(blades.every((b) => b.angle === 0));
    await p.touchscreen.tap(blades[3].x, blades[3].y);
    await p.waitForFunction(() =>
      window.frameCheck.fans.every((b) => Math.abs(b.angle - Math.PI / 3) < 0.000001),
    );
    assert.equal(await fanControl.getAttribute('aria-label'), 'Spin');
    await p.emulateMedia({ reducedMotion: 'no-preference' });
    await action('fans');
    await p.waitForFunction(() => window.frameCheck.fans.every((b) => b.angle > 1.74));
    assert.equal(await fanControl.getAttribute('aria-label'), 'Stop');
    await p.touchscreen.tap(blades[3].x, blades[3].y);
    assert.equal(await fanControl.getAttribute('aria-label'), 'Spin');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Hanging rings · Car 5');
    await fits(568, 320);
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Back cab · Car 10');
    await action('fans');
    await action('fans');
    await action('tour');
    assert.equal(await fanControl.getAttribute('aria-label'), 'Fans');
    await p.emulateMedia({ reducedMotion: 'reduce' });
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Stars');
    await ready();
    await fits(320, 568);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Engine');
    await action('rear');
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 7 of 7');
    await action('beds');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Suite 301 · Car 3');
    await fits(390, 844);
    await p.waitForFunction(
      () =>
        window.frameCheck.windowView === 'beppu.webp' &&
        window.frameCheck.beds?.length === 2 &&
        window.frameCheck.x < -62,
    );
    const sofas = (await sample()).beds;
    assert.deepEqual(
      sofas.map((b) => b.angle),
      [Math.PI / 2, -Math.PI / 2],
    );
    await p.touchscreen.tap(sofas[0].x, sofas[0].y);
    await p.waitForFunction(() => window.frameCheck.beds.every((b) => !b.angle));
    const [, bed] = (await sample()).beds;
    assert.equal(await p.locator('[data-model=beds]').getAttribute('aria-label'), 'Fold up');
    await p.touchscreen.tap(bed.x, bed.y);
    await p.waitForFunction(() => window.frameCheck.beds.every((b) => Math.abs(b.angle) > 1.57));
    await action('beds');
    await fits(568, 320);
    await action('room');
    await p.waitForFunction(() => window.frameCheck.beds[0].angle > 1.57);
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Picture window · Car 7');
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'beppu-moon.webp');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Blue Moon · Car 1');
    await action('piano');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Piano · Car 1');
    await p.waitForFunction(
      () => window.frameCheck.keys?.[51].x - window.frameCheck.keys?.[39].x > innerWidth / 2,
    );
    const middleC = (await sample()).keys[39];
    await p.evaluate(() => {
      window.notes = [];
    });
    await p.touchscreen.tap(middleC.x, middleC.y);
    await p.waitForFunction(() => window.notes.includes(39));
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:87');
    await ready();
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 10');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Salon · Car 5');
    await action('balcony');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Deck stairs · Car 10');
    await fits(390, 844);
    await p.waitForFunction(
      () =>
        window.frameCheck.x < -201 &&
        window.frameCheck.eye > 3.1 &&
        window.frameCheck.windowView === 'miyajima.webp',
    );
    const stairs = await sample();
    assert.equal(Math.abs(stairs.balcony.slide), 0);
    await p.touchscreen.tap(stairs.balcony.x, stairs.balcony.y);
    await p.waitForFunction(() => window.frameCheck.balcony.slide < -0.87 && window.frameCheck.x < -206.9);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Open deck · Car 10');
    assert.equal(await p.locator('[data-model=balcony]').getAttribute('aria-label'), 'Go back');
    await fits(320, 568);
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'miyajima-moon.webp');
    await action('balcony');
    await p.waitForFunction(
      (x) => Math.abs(window.frameCheck.x - x) < 0.0001 && !window.frameCheck.balcony.slide,
      stairs.x,
    );
    await fits(568, 320);
    await action('balcony');
    await action('room');
    await p.waitForFunction(() => !window.frameCheck.balcony.slide && window.frameCheck.x > -6);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Observation · Car 1');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:E001');
    await ready();
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 10');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Komorebi · Car 5');
    await action('piano');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Piano · Car 5');
    await fits(390, 844);
    // Both the lounge and the keyboard can have the window texture
    // already. Wait for the player to be sitting at the keys before
    // tapping positions projected from the camera.
    await p.waitForFunction(() => {
      const { windowView, keys } = window.frameCheck;
      return windowView === 'sengan.webp' && keys?.[51].x - keys?.[39].x > innerWidth / 2;
    });
    const keys = (await sample()).keys;
    assert.equal(keys.length, 88);
    for (const i of [39, 40, 51]) {
      const key = keys[i];
      await p.touchscreen.tap(key.x, key.y);
      await p.waitForFunction((n) => window.notes.includes(n), i);
    }
    await p.waitForFunction(() => window.frameCheck.keys.every((k) => !k.active));
    assert.deepEqual((await sample()).keys, keys);
    await p.keyboard.press('g');
    await p.waitForFunction(() => window.notes.includes(46));
    await fits(320, 568);
    await action('piano');
    assert.equal(await p.locator('[data-model=piano]').getAttribute('aria-pressed'), 'true');
    await p.waitForFunction(() => window.notes.includes(43));
    await action('piano');
    await fits(568, 320);
    await action('piano');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Dining · Car 6');
    assert.equal(await p.locator('[data-model=piano]').getAttribute('aria-label'), 'Piano');
    await action('light');
    await p.waitForFunction(
      () =>
        window.frameCheck.windowView === 'sengan-moon.webp' && window.frameCheck.keys.every((k) => !k.active),
    );
    for (const title of [
      'Window table · Car 6',
      'Deluxe · Car 7',
      'Upstairs · Car 7',
      'Downstairs · Car 7',
      'Cypress bath · Car 7',
    ]) {
      await action('room');
      assert.equal(await slider.getAttribute('aria-valuetext'), title);
    }
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 10');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:E261');
    await ready();
    await action('ocean');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Premium · Car 1');
    await fits(390, 844);
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'sagami.webp' && window.frameCheck.premiumTurn?.length === 20,
    );
    const seatsAtRest = (await sample()).premiumPivots;
    await p.touchscreen.tap(195, 422);
    await p.waitForFunction(() => window.frameCheck.premiumTurn?.every((v) => Math.abs(v - 0.5) < 0.00001));
    assert.deepEqual((await sample()).premiumPivots, seatsAtRest);
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Window seat · Car 1');
    const coast = (await sample()).pitch;
    await fits(568, 320);
    await action('ocean');
    await p.waitForFunction(
      (old) =>
        Math.abs(window.frameCheck.pitch - old) > 0.05 &&
        window.frameCheck.premiumTurn?.every((v) => Math.abs(v) < 0.00001),
      coast,
    );
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'sagami-moon.webp');
    await action('light');
    await fits(320, 568);
    for (const label of [
      'Six seats · Car 2',
      'Sea view · Car 2',
      'Four seats · Car 3',
      'Corridor · Car 3',
      'Café · Car 4',
      'Counter · Car 4',
      'Green Car · Car 5',
      'Green Car · Car 6',
      'Skylights · Car 7',
      'Tokyo end · Car 8',
    ]) {
      await action('room');
      assert.equal(await slider.getAttribute('aria-valuetext'), label);
    }
    await action('ocean');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Premium · Car 1');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:N100');
    await ready();
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Lounge · Car 1');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Café · Car 1');
    await action('sky');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Spring · Car 1');
    for (const [width, height, season] of [
      [390, 844, 'Summer'],
      [568, 320, 'Autumn'],
      [320, 568, 'Winter'],
    ]) {
      await fits(width, height);
      await p.waitForFunction(() => !!window.frameCheck.sky);
      const { x, y, revision } = (await sample()).sky;
      await p.touchscreen.tap(x, y);
      await p.waitForFunction((prev) => window.frameCheck.sky?.revision > prev, revision);
      assert.equal(await slider.getAttribute('aria-valuetext'), season + ' · Car 1');
    }
    await action('sky');
    for (const caption of [
      'Premium · Car 2',
      'Standard · Car 3',
      'Standard · Car 4',
      'Box seats · Car 5',
      'Suite · Car 6',
      'Compartment · Car 6',
      'Spring · Car 6',
      'Lounge · Car 1',
    ]) {
      await action('room');
      assert.equal(await slider.getAttribute('aria-valuetext'), caption);
    }
    await action('rear');
    await action('sky');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Spring · Car 6');
    await action('sky');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Summer · Car 6');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:001');
    await ready();
    await action('glass');
    const glassKey = p.locator('[data-model=glass]');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 8');
    for (const size of [
      [390, 844],
      [568, 320],
      [320, 568],
    ]) {
      await fits(...size);
      await p.waitForFunction(() => window.frameCheck.partition?.frosted === 0);
      const { x, y } = (await sample()).partition;
      await p.touchscreen.tap(x, y);
      await p.waitForFunction(
        () => window.frameCheck.partition?.frosted === 1 && window.frameCheck.partition.cabin,
      );
      assert.equal(await glassKey.getAttribute('aria-label'), 'Clear glass');
      await action('glass');
      await p.waitForFunction(() => window.frameCheck.partition?.frosted === 0);
      assert.equal(await glassKey.getAttribute('aria-label'), 'Frost glass');
    }
    await action('tour');
    await slider.fill('375');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 15');
    assert.equal(await glassKey.getAttribute('aria-label'), 'Front row');
    await action('glass');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 8');
    await action('rear');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 12');
    assert.equal(await glassKey.getAttribute('aria-label'), 'Front row');
    await action('glass');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 12');
    await action('glass');
    await action('light');
    await p.waitForFunction(
      () => window.frameCheck.partition?.light < 0.7 && window.frameCheck.partition.frosted === 1,
    );
    await action('tour');
    await p.waitForFunction(() => !window.frameCheck.partition);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:E926');
    await ready();
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.feed && window.frameCheck.channels.length === 3);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Wheels · Car 3');
    await action('room');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Roof · Car 3');
    for (const [i, label, size] of [
      [2, 'Rails', [390, 844]],
      [0, 'Wheels', [568, 320]],
      [1, 'Roof', [320, 568]],
    ]) {
      await fits(...size);
      const spot = (await sample()).channels[i];
      await p.touchscreen.tap(spot.x, spot.y);
      assert.equal(await slider.getAttribute('aria-valuetext'), label + ' · Car 3');
    }
    const monitor = (await sample()).monitor;
    await p.touchscreen.tap(monitor.x, monitor.y);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Rails · Car 3');
    await slider.fill('0');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Wheels · Car 3');
    await action('tour');
    await p.waitForFunction(() => !window.frameCheck.feed && !window.frameCheck.channels.length);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:AE');
    await ready();
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 10');
    const dispenser = p.locator('[data-model=drinks]');
    await action('drinks');
    await p.waitForFunction(() => window.frameCheck.flavors.length === 3);
    assert.match(await p.locator('.rr-caption span').textContent(), /Drinks.*4/);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Orange');
    const flavors = ['Orange', 'Melon', 'Soda'];
    for (const [i, size] of [
      [0, [390, 844]],
      [1, [568, 320]],
      [2, [320, 568]],
    ]) {
      await fits(...size);
      const { x, y } = (await sample()).flavors[i];
      await p.touchscreen.tap(x, y);
      await p.waitForFunction((name) => window.frameCheck.can?.flavor === name, flavors[i]);
      assert.equal(await slider.getAttribute('aria-valuetext'), flavors[i]);
      assert.equal(await dispenser.getAttribute('aria-label'), 'Take can');
      const can = (await sample()).can;
      assert.ok(Math.abs(can.height - 1.593) < 0.001);
      await p.touchscreen.tap(can.x, can.y);
      await p.waitForFunction(() => !window.frameCheck.can);
      assert.equal(await dispenser.getAttribute('aria-label'), 'Get ' + flavors[i].toLowerCase());
    }
    await action('drinks');
    await p.waitForFunction(() => window.frameCheck.can?.flavor === 'Soda');
    await action('tour');
    await p.waitForFunction(() => !window.frameCheck.can && !window.frameCheck.flavors.length);
    await slider.fill('562');
    await action('tour');
    assert.match(await p.locator('.rr-caption span').textContent(), /Inside.*5/);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 11');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:E259');
    await ready();
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 10');
    await action('bags');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bag 1 of 3');
    const bagButton = p.locator('[data-model=bags]');
    assert.equal(await bagButton.getAttribute('aria-label'), 'Stow bag');
    await p.waitForFunction(() => window.frameCheck.bags[0]?.handle > 0.8);
    const tapSuitcase = async (i) => {
      const { x, y } = (await sample()).bags[i];
      await p.touchscreen.tap(x, y);
    };
    await tapSuitcase(0);
    await p.waitForFunction(
      () => window.frameCheck.bags[0]?.stowed && window.frameCheck.bags[0].handle < 0.6,
    );
    assert.equal(await bagButton.getAttribute('aria-label'), 'Pick up');
    await slider.fill('500');
    await action('bags');
    await slider.fill('1000');
    await action('bags');
    await p.waitForFunction(
      () => window.frameCheck.bags.length === 3 && window.frameCheck.bags.every((b) => b.stowed),
    );
    await fits(568, 320);
    const threeBags = (await sample()).bags;
    assert.ok(threeBags[0].x < threeBags[1].x && threeBags[1].x < threeBags[2].x);
    await tapSuitcase(1);
    await p.waitForFunction(() => window.frameCheck.bags[1]?.handle > 0.9);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Bag 2 of 3');
    assert.equal(await bagButton.getAttribute('aria-label'), 'Stow bag');
    await action('tour');
    await action('rear');
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.bags.length === 2);
    assert.match(await p.locator('.rr-caption span').textContent(), /Green Car.*6/);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:K50000');
    await ready();
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Observation · Car 1');
    await action('cafe');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Upper café · Car 3');
    await p.waitForFunction(() => window.frameCheck.windowView === 'minoura.webp');
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'coaster.webp');
    await action('light');
    assert.equal(await p.locator('[data-model=room]').getAttribute('aria-label'), 'Downstairs');
    await fits(320, 568);
    await action('cafe');
    await p.waitForFunction(() => Math.abs(window.frameCheck.tray - 2.946) < 0.00001);
    assert.equal(await p.locator('[data-model=cafe]').getAttribute('aria-label'), 'Clear');
    await action('room');
    await p.waitForFunction(() => window.frameCheck.tray === undefined);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Lower café · Car 3');
    await fits(568, 320);
    await action('cafe');
    await p.waitForFunction(() => Math.abs(window.frameCheck.tray - 1.085) < 0.00001);
    await action('cafe');
    await p.waitForFunction(() => window.frameCheck.tray === undefined);
    for (const title of ['Western suite', 'Japanese suite', 'Salon']) {
      await action('room');
      assert.equal(await slider.getAttribute('aria-valuetext'), title + ' · Car 4');
    }
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Observation · Car 6');
    await action('tour');
    await action('cafe');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Upper café · Car 3');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:VSE');
    await ready();
    const facing = (across) =>
      p.waitForFunction((value) => {
        const seats = window.frameCheck.loungeSeats;
        return seats.length === 32 && seats.every((x) => Math.abs(x - value) < 0.0001);
      }, Number(!across));
    await facing(false);
    await fits(320, 568);
    await action('cafe');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Café · Car 8');
    assert.equal(await p.locator('[data-model=cafe]').getAttribute('aria-label'), 'Tables');
    await action('cafe');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Tables · Car 3');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 1 of 4');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 4 of 4');
    await action('panorama');
    await p.waitForFunction(
      () => window.frameCheck.windowView === 'torii.webp' && window.frameCheck.x > -2.6,
    );
    await action('inward');
    await facing(true);
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Lounge · Car 1');
    await fits(568, 320);
    await action('inward');
    await facing(false);
    await action('rear');
    await action('panorama');
    await p.waitForFunction(() => window.frameCheck.x < -144);
    await action('inward');
    await facing(true);
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Lounge · Car 10');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:GSE');
    await ready();
    const ladderPose = (extended) =>
      p.waitForFunction((down) => {
        const { ladders, slides } = window.frameCheck;
        return (
          ladders.length === 2 &&
          slides.length === 2 &&
          ladders.every((y) => Math.abs(y + 1.535 * down) < 0.0001) &&
          slides.every((x) => Math.abs(x + 0.801 * down) < 0.0001)
        );
      }, Number(extended));
    await ladderPose(false);
    await action('panorama');
    await p.waitForFunction(() => window.frameCheck.windowView === 'torii.webp' && window.frameCheck.x > -2);
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Front row · Car 1');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 2 of 4');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Seat 4 of 4');
    await fits(320, 568);
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'moonrise.webp');
    await action('ladder');
    await ladderPose(true);
    assert.equal(await p.locator('[data-model=ladder]').getAttribute('aria-label'), 'Fold up');
    await fits(568, 320);
    await action('ladder');
    await ladderPose(false);
    await action('panorama');
    await action('panorama');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Seats · Car 1');
    await action('rear');
    await action('panorama');
    await p.waitForFunction(() => window.frameCheck.x < -140 && window.frameCheck.eye < 2.5);
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Front row · Car 7');
    await action('ladder');
    await ladderPose(true);
    await action('cab');
    await p.waitForFunction(() => window.frameCheck.x < -136 && window.frameCheck.eye > 3.7);
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:Rapit');
    await ready();
    await p.waitForFunction(() => window.frameCheck.lids === 138);
    const luggage = p.locator('[data-model=locker]');
    assert.equal(await luggage.isVisible(), false);
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Regular · Car 1');
    await fits(320, 568);
    await fits(568, 320);
    await action('locker');
    await p.waitForFunction(() => window.frameCheck.lidsOpen === 138);
    assert.equal(await luggage.getAttribute('aria-label'), 'Close bins');
    await action('special');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Super Seat · Car 5');
    await action('locker');
    await p.waitForFunction(() => window.frameCheck.lidsOpen === 0);
    await action('special');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 11');
    await action('tour');
    await action('rear');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 1 of 8');
    await slider.fill('1000');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 8 of 8');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:285');
    await ready();
    const nextRoom = p.locator('[data-model=room]');
    assert.equal(await nextRoom.isVisible(), false);
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.windowView === 'dawn.webp');
    await fits(320, 568);
    await action('light');
    await p.waitForFunction(() => window.frameCheck.windowView === 'twilight.webp');
    for (const [i, title] of [
      'Upstairs',
      'Downstairs',
      'Bunk beds',
      'Solo',
      'Upper Solo',
      'Mini lounge',
      'Single Deluxe',
      'Sunrise Twin',
      'Nobi Nobi',
      'Carpet berth',
      'Single',
      'Top bunk',
    ].entries()) {
      const caption = title + ' · Car ' + [1, 1, 2, 3, 3, 3, 4, 4, 5, 5, 6, 7][i];
      assert.equal(await p.locator('.rr-caption span').innerText(), caption);
      assert.equal(await slider.getAttribute('aria-valuetext'), caption);
      await action('room');
    }
    assert.equal(await slider.inputValue(), '0');
    await slider.fill('550');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Single Deluxe · Car 4');
    await fits(568, 320);
    await action('tour');
    assert.equal(await nextRoom.isVisible(), false);
    await p.waitForFunction(() => !window.frameCheck.windowView);
    await action('rear');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Top bunk · Car 7');
    await action('close');
    await closed();
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:E233');
    await ready();
    const level = p.locator('[data-model=level]');
    assert.equal(await level.innerText(), 'Green Car');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Inside · Car 1');
    await action('level');
    await p.waitForFunction(
      () => Math.abs(window.frameCheck.eye - 3.594) < 0.01 && window.frameCheck.x < -75,
    );
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Upstairs · Car 4');
    await fits(320, 568);
    await fits(568, 320);
    await fits(390, 844);
    await fits(1024, 768);
    await slider.fill('500');
    await p.waitForFunction(() => Math.abs(window.frameCheck.x + 71.63) < 0.01);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 5 of 9');
    await action('level');
    await p.waitForFunction(() => Math.abs(window.frameCheck.eye - 1.804) < 0.01);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Row 5 of 9');
    assert.equal(await level.innerText(), 'Upstairs');
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 4 of 10');
    await slider.fill('444');
    await action('door');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Upstairs · Car 5');
    await action('level');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Downstairs · Car 5');
    await action('side');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 5 of 10');
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await p.setViewportSize({ width: 390, height: 844 });
    await tap('look:323');
    await ready();
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 1 of 8');
    const testDoor = async (x) => {
      await action('bell');
      await p.waitForFunction(
        (expected) =>
          Math.abs(window.frameCheck.platform - expected) < 0.001 &&
          Math.abs(window.frameCheck.x - expected) < 0.001,
        x,
      );
      assert.equal(await p.locator('[data-model=bell]').getAttribute('aria-label'), 'Close doors');
      await fits(320, 568);
      await fits(568, 320);
      await fits(390, 844);
      await action('bell');
      assert.equal(await p.locator('[data-model=bell]').getAttribute('aria-label'), 'Open doors');
    };
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Section 1 of 3');
    await testDoor(-16.536);
    await slider.fill('500');
    await p.waitForFunction(() => window.frameCheck.platform === undefined);
    await testDoor(-(3.9 + 16.536) * 0.5);
    await action('rear');
    await action('tour');
    // Car 8 is reversed, and the cab cars are 70 mm longer.
    await testDoor(-159.99 + 16.536);
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    await tap('look:E235');
    await ready();
    await action('tour');
    await p.waitForFunction(
      () => Math.abs(window.frameCheck.eye - 2.572) < 0.01 && window.frameCheck.x < -18,
    );
    await testDoor(-17.515);
    await fits(320, 568);
    await fits(568, 320);
    await fits(390, 844);
    await action('tour');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 1 of 11');
    await action('rear');
    await action('tour');
    await p.waitForFunction(() => window.frameCheck.x < -207 && window.frameCheck.x > -208);
    await slider.fill('1000');
    await p.waitForFunction(() => window.frameCheck.x < -220 && window.frameCheck.x > -221);
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Section 4 of 4');
    await action('tour');
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 11 of 11');
    await slider.fill('865');
    await action('tour');
    assert.equal(await p.locator('.rr-caption span').innerText(), 'Inside · Car 10');
    await action('door');
    assert.equal(await slider.getAttribute('aria-valuetext'), 'Car 10 of 11');
    await action('close');
    await closed();
    await tap('train:N700S');
    // A lost or unavailable graphics context must leave the shop usable.
    await p.evaluate(() => {
      const get = HTMLCanvasElement.prototype.getContext;
      HTMLCanvasElement.prototype.getContext = function (...args) {
        if (args[0] === 'webgl2' && this.closest('#rr-exhibit')) {
          HTMLCanvasElement.prototype.getContext = get;
          return null;
        }
        return get.apply(this, args);
      };
    });
    await tap('look:N700S');
    await p.locator('#rr-exhibit strong').filter({ hasText: 'unavailable' }).waitFor();
    await action('close');
    await closed();
    // Also lose the context of a fully drawn model. Releasing it a second
    // time on dialog close emits INVALID_OPERATION in Chromium.
    await tap('look:N700S');
    await ready();
    const lost = await p.locator('#rr-exhibit canvas').evaluate((canvas) => {
      const ext = canvas.getContext('webgl2').getExtension('WEBGL_lose_context');
      ext?.loseContext();
      return !!ext;
    });
    if (!lost) await action('close');
    await closed();
    await tap('look:N700S');
    await ready();
    await action('close');
    await closed();
    assert.deepEqual(await state(), initial);
    assert.ok(await p.locator('.rr-show-photo').isVisible());
    await tap('buy:N700S');
    assert.equal((await state()).train, 'N700S');
    await tap('drive');
    await p.waitForSelector('#kph');
    await p.waitForSelector('#loading', { state: 'hidden' });
    assert.deepEqual(errors, []);
    console.log(
      engine,
      'shop models, cab instruments, orbit, zoom, roof equipment, cutaway, carriage slider, idle rendering and recovery passed',
    );
  } finally {
    await p.close();
  }
}
