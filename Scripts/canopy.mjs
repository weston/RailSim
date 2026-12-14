// Offline vegetation LOD baker. Render the four credited CC0 glTF models from
// several sides with their real cutout maps. The high-resolution source meshes
// stay in BuildLocal. No runtime download, remote API or tracking service.
import { chromium } from '../Web/node_modules/playwright-core/index.mjs';
import { createHash } from 'node:crypto';
import { createReadStream, existsSync } from 'node:fs';
import { createServer } from 'node:http';
import { readFile, writeFile, mkdir } from 'node:fs/promises';
import { execFileSync } from 'node:child_process';
import { basename, resolve } from 'node:path';

const root = resolve('BuildLocal/botany');
await mkdir(root, { recursive: true });
const { models, files } = JSON.parse(await readFile('Scripts/canopy.json', 'utf8'));
const source = new Map();
for (const [file, url, start, digest] of files) {
  const path = resolve(root, file);
  if (!existsSync(path)) {
    console.log('Loading', file);
    execFileSync('curl', [
      '-fsSL',
      '--retry',
      '3',
      ...(start ? ['--range', start + '-'] : []),
      url,
      '-o',
      path,
    ]);
  }
  let bytes = await readFile(path);
  const hash = (data) => createHash('sha256').update(data).digest('hex');
  if (hash(bytes) !== digest && start && bytes.length > start) {
    bytes = bytes.subarray(start);
    if (hash(bytes) === digest) await writeFile(path, bytes);
  }
  if (hash(bytes) !== digest) throw Error('Different source version for ' + file);
  source.set(file, path);
}
const browser = await chromium.launch({ channel: 'chrome' });
// Stream the source meshes directly, outside the browser automation
// protocol. A single high-detail glTF buffer can exceed 90 MB.
const local = createServer((req, res) => {
  const name = basename(req.url);
  if (!name) {
    res.setHeader('Content-Type', 'text/html');
    res.end('<!DOCTYPE html><body></body>');
    return;
  }
  if (['three.module.min.js', 'three.core.min.js'].includes(name)) {
    res.setHeader('Content-Type', 'text/javascript');
    createReadStream(resolve('Web/node_modules/three/build', name)).pipe(res);
    return;
  }
  if (name === 'favicon.ico') {
    res.writeHead(204).end();
    return;
  }
  if (!source.has(name)) {
    res.writeHead(404).end();
    return;
  }
  createReadStream(source.get(name)).pipe(res);
});
try {
  await new Promise((resolve) => local.listen(0, '127.0.0.1', resolve));
  const p = await browser.newPage();
  p.on('console', (msg) => console.log(msg.text().slice(0, 320)));
  await p.goto('http://127.0.0.1:' + local.address().port + '/');
  // Build a tileable layer of clipped leaves from three intact sprigs in
  // the shrub atlas. Each leaf casts a small shadow on the layer below.
  const foliage = await p.evaluate(async () => {
    async function load(url) {
      const image = new Image();
      image.src = url;
      await image.decode();
      return image;
    }
    const diffuse = await load('shrub_01_diff_1k.jpg'),
      mask = await load('shrub_01-alpha.jpg');
    function paint(w, h) {
      const c = document.createElement('canvas');
      c.width = w;
      c.height = h;
      return c.getContext('2d');
    }
    const leaves = [
      [131, 0, 76, 104],
      [210, 112, 69, 104],
      [63, 124, 82, 104],
    ].map(([x, y, w, h]) => {
      const ctx = paint(136, 202);
      const draw = (image) =>
        ctx.drawImage(
          image,
          (x / 300) * image.width,
          (y / 300) * image.height,
          (w / 300) * image.width,
          (h / 300) * image.height,
          0,
          0,
          136,
          202,
        );
      draw(mask);
      const channel = ctx.getImageData(0, 0, 136, 202).data;
      draw(diffuse);
      const pixels = ctx.getImageData(0, 0, 136, 202);
      for (let i = 0; i < channel.length; i += 4) pixels.data[i + 3] = channel[i];
      ctx.putImageData(pixels, 0, 0);
      return ctx.canvas;
    });
    const size = 1024,
      target = paint(size, size);
    let seed = 817;
    const rand = () => ((seed = (Math.imul(seed, 1664525) + 1013904223) | 0) >>> 0) / 4294967296;
    target.fillStyle = '#2a4112';
    target.fillRect(0, 0, size, size);
    target.shadowBlur = 4;
    target.shadowColor = 'rgba(13,27,4,.88)';
    target.shadowOffsetX = 4;
    target.shadowOffsetY = 7;
    for (let n = 0; n < 3200; n++) {
      const x = rand() * size,
        y = rand() * size,
        theta = rand() * Math.PI * 2;
      const blade = leaves[Math.floor(rand() * leaves.length)];
      const h = 37 + rand() * 47,
        w = h * (0.37 + rand() * 0.29);
      for (const a of [x, x - size, x + size])
        for (const b of [y, y - size, y + size]) {
          if (a < -72 || b < -72 || a > size + 72 || b > size + 72) continue;
          target.save();
          target.translate(a, b);
          target.rotate(theta);
          target.drawImage(blade, -w * 0.5, -h * 0.5, w, h);
          target.restore();
        }
    }
    return target.canvas.toDataURL('image/webp', 0.94).split(',')[1];
  });
  const tips = Buffer.from(foliage, 'base64');
  if (tips.toString('ascii', 8, 12) !== 'WEBP') throw Error('Tea requires WebP support');
  await writeFile('Art/Tea.webp', tips);
  console.log('Tea', tips.byteLength, createHash('sha256').update(tips).digest('hex'));
  if (!process.argv.includes('--tea')) {
    const result = await p.evaluate(async (models) => {
      const T = await import('/three.module.min.js');
      const target = document.createElement('canvas');
      const size = 512;
      target.width = size * 4;
      target.height = size * 4;
      const ctx = target.getContext('2d');
      const renderer = new T.WebGLRenderer({ alpha: true, antialias: true, preserveDrawingBuffer: true });
      renderer.setSize(size * 2, size * 2);
      renderer.shadowMap.enabled = true;
      renderer.shadowMap.type = T.PCFShadowMap;
      const load = async (name) => {
        const tex = await new T.TextureLoader().loadAsync('/' + name);
        tex.wrapS = tex.wrapT = T.RepeatWrapping;
        tex.flipY = false;
        tex.anisotropy = 4;
        return tex;
      };
      for (const [row, { id, mesh, offset }] of models.entries()) {
        const g = await fetch('/' + id + '.gltf').then((r) => r.json());
        const bytes = await fetch('/' + id + '.bin').then((r) => r.arrayBuffer());
        const scene = new T.Scene(),
          group = new T.Group();
        const get = (i) => {
          const v = g.accessors[i],
            view = g.bufferViews[v.bufferView];
          if (view.byteStride) throw Error('Unexpected attribute stride');
          const n = { VEC3: 3, VEC2: 2, SCALAR: 1 }[v.type];
          const type = { 5123: Uint16Array, 5125: Uint32Array, 5126: Float32Array }[v.componentType];
          return new T.BufferAttribute(
            new type(bytes, (v.byteOffset || 0) + (view.byteOffset || 0) - offset, n * v.count),
            n,
          );
        };
        scene.add(group);
        for (const primitive of g.meshes[mesh].primitives) {
          const { attributes, material, indices } = primitive;
          const surface = g.materials[material];
          const tex = surface.pbrMetallicRoughness.baseColorTexture;
          const base = g.images[g.textures[tex.index].source].uri.split('/').at(-1);
          const map = await load(base);
          map.colorSpace = T.SRGBColorSpace;
          const transform = tex.extensions?.KHR_texture_transform;
          if (transform?.offset) map.offset.fromArray(transform.offset);
          if (transform?.scale) map.repeat.fromArray(transform.scale);
          const foliage = ['BLEND', 'MASK'].includes(surface.alphaMode);
          const alphaMap = foliage ? await load(id + '-alpha.jpg') : null;
          const geo = new T.BufferGeometry();
          geo.setAttribute('position', get(attributes.POSITION));
          geo.setAttribute('normal', get(attributes.NORMAL));
          const uv = attributes['TEXCOORD_' + (tex.texCoord || 0)];
          if (uv !== undefined) geo.setAttribute('uv', get(uv));
          else {
            // The fir's exposed stem has no UV channel in the source glTF.
            const pos = geo.attributes.position,
              values = new Float32Array(pos.count * 2);
            for (let i = 0; i < pos.count; i++) {
              values[i * 2] = Math.atan2(pos.getZ(i), pos.getX(i)) / (Math.PI * 2);
              values[i * 2 + 1] = pos.getY(i) / 2;
            }
            geo.setAttribute('uv', new T.BufferAttribute(values, 2));
          }
          geo.setIndex(get(indices));
          if (id === 'shrub_01') {
            // Multiple growth stages sit side by side in a single mesh.
            // Bake one mature plant, keeping the real branch silhouettes.
            const points = geo.attributes.position;
            for (let i = 0; i < points.count; i++)
              if (points.getX(i) > -2.21) points.setXYZ(i, -2.34, 0.1, 0);
          }
          const mat = new T.MeshLambertMaterial({
            color: 0xffffff,
            map,
            alphaMap,
            side: T.DoubleSide,
            alphaTest: foliage ? 0.37 : 0,
            alphaToCoverage: foliage,
          });
          const tree = new T.Mesh(geo, mat);
          tree.receiveShadow = tree.castShadow = true;
          group.add(tree);
        }
        const bounds = new T.Box3().setFromObject(group, true);
        const dims = bounds.getSize(new T.Vector3());
        group.position.copy(bounds.getCenter(new T.Vector3())).negate();
        group.position.y -= 0.04 * dims.y;
        const h = dims.y * 1.14,
          w = 1.15 * Math.max(dims.x, dims.z);
        console.log(
          id,
          w / h,
          'width/height',
          group.children.reduce((s, v) => s + v.geometry.index.count / 3, 0),
          'triangles',
        );
        const camera = new T.OrthographicCamera(-w / 2, w / 2, h / 2, -h / 2, 0.03, 12 * h);
        const sky = new T.HemisphereLight(0xe4efff, 0xcaccac, 1.47);
        const sun = new T.DirectionalLight(0xfff2d6, 2.76);
        sun.castShadow = true;
        const span = Math.max(w, h) * 0.68;
        Object.assign(sun.shadow.camera, {
          left: -span,
          right: span,
          top: span,
          bottom: -span,
          near: 0.03,
          far: h * 10,
        });
        sun.shadow.camera.updateProjectionMatrix();
        sun.shadow.mapSize.set(2048, 2048);
        sun.shadow.normalBias = h * 0.00055;
        sun.shadow.bias = -0.00006;
        scene.add(sun, sky);
        for (let i = 0; i < 4; i++) {
          const theta = 0.317 + i * 1.593;
          camera.position.set(Math.cos(theta) * h * 4, 0.22 * h, Math.sin(theta) * h * 4);
          camera.lookAt(0, 0, 0);
          sun.position.set(1.6 * Math.cos(theta + 0.9) * h, 2.29 * h, 1.6 * Math.sin(theta + 0.9) * h);
          renderer.render(scene, camera);
          ctx.drawImage(renderer.domElement, i * size, row * size, size, size);
        }
        group.traverse((m) => {
          m.geometry?.dispose();
          m.material?.map?.dispose();
          m.material?.alphaMap?.dispose();
          m.material?.dispose();
        });
        sun.shadow.dispose();
      }
      renderer.dispose();
      return target.toDataURL('image/webp', 0.91).split(',')[1];
    }, models);
    const output = Buffer.from(result, 'base64');
    if (output.toString('ascii', 8, 12) !== 'WEBP') throw Error('Canopy requires WebP support');
    await writeFile('Art/Canopy.webp', output);
    console.log('Canopy', output.byteLength, createHash('sha256').update(output).digest('hex'));
  }
} finally {
  local.close();
  await browser.close();
}
