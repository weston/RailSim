// Reversible packing for the largest binary art on the first journey.
// Never overwrite the source files shared with the native builds.
import { readFile, writeFile } from 'node:fs/promises';
import { deflateSync } from 'node:zlib';
import { build } from 'esbuild';
import { unzlibSync } from 'fflate';
import { HDRLoader } from 'three/examples/jsm/loaders/HDRLoader.js';
import { meshStreams, restoreMesh, skyPixels } from './packed.js';

const root = 'BuildLocal/Web/';
await build({
  stdin: { contents: "export { unzlibSync } from 'fflate';", resolveDir: process.cwd() + '/Web' },
  bundle: true,
  minify: true,
  format: 'esm',
  outfile: root + 'vendor/inflate.js',
});

function differences(plane) {
  for (let i = plane.length - 1; i > 0; i--) plane[i] -= plane[i - 1];
}
async function pack(name, bytes, expected, decode) {
  const packed = deflateSync(bytes, { level: 9 });
  const restored = Buffer.from(decode(unzlibSync(packed)));
  if (!restored.equals(expected)) throw Error('Lossless verification failed for ' + name);
  await writeFile(root + 'Art/' + name, packed);
}

for (const [source, name, stride] of [
  ['Commuters', 'Faces.bin', 14],
  ['Outfits', 'Clothes.bin', 17],
]) {
  const original = await readFile(root + 'Art/' + source + '.bin');
  const bytes = new Uint8Array(original);
  meshStreams(bytes, stride, (block, count, size) => {
    const input = block.slice();
    for (let c = 0; c < size; c++) {
      const plane = block.subarray(c * count, (c + 1) * count);
      for (let i = 0; i < count; i++) plane[i] = input[i * size + c];
      differences(plane);
    }
  });
  await pack(name, bytes, original, (data) => restoreMesh(data, stride));
}

// Decode the four Radiance scanline planes while they are still bytes.
// After subtracting green, adjacent values tend to be nearly equal.
const hdr = await readFile(root + 'Art/sky.hdr');
const { width, height, data } = new HDRLoader().parse(hdr);
const marker = Buffer.from('-Y ' + height + ' +X ' + width + '\n');
let pos = hdr.indexOf(marker);
if (pos < 0) throw Error('Unsupported sky orientation');
pos += marker.length;
const n = width * height;
const bytes = Buffer.alloc(4 + 4 * n);
bytes.writeUInt16LE(width, 0);
bytes.writeUInt16LE(height, 2);
const planes = [0, 1, 2, 3].map((c) => bytes.subarray(4 + c * n, 4 + (c + 1) * n));
for (let y = 0; y < height; y++) {
  if (hdr.readUInt16BE(pos) !== 0x0202 || hdr.readUInt16BE(pos + 2) !== width)
    throw Error('Unsupported sky scanline ' + y);
  pos += 4;
  for (const plane of planes) {
    for (let x = 0; x < width; ) {
      const tag = hdr[pos++],
        run = tag > 128 ? tag - 128 : tag,
        start = y * width + x;
      if (!run || x + run > width) throw Error('Invalid sky data');
      if (tag > 128) plane.fill(hdr[pos++], start, start + run);
      else {
        plane.set(hdr.subarray(pos, pos + run), start);
        pos += run;
      }
      x += run;
    }
  }
}
for (const colour of [planes[0], planes[2]]) for (let i = 0; i < n; i++) colour[i] -= planes[1][i];
for (const plane of planes) differences(plane);
await pack('Daylight.bin', bytes, Buffer.from(data.buffer), (pixels) => skyPixels(pixels).data.buffer);
