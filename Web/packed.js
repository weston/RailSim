import { DataUtils } from 'three';
import { file } from './files.js';

// Use the browser's streaming decoder where available. The offline edition
// and older WebKit versions can use the same data with the JS decoder.
export async function unpack(name) {
  const response = await fetch(file('Art/' + name));
  if (!response.ok) throw Error('Could not load ' + name);
  if (response.body && typeof DecompressionStream === 'function') {
    const stream = response.body.pipeThrough(new DecompressionStream('deflate'));
    return new Uint8Array(await new Response(stream).arrayBuffer());
  }
  const { unzlibSync } = await import('./vendor/inflate.js');
  return unzlibSync(new Uint8Array(await response.arrayBuffer()));
}

// The four people in each mesh file have different vertex and triangle
// counts. Preserve their headers, the original winding and every UV bit.
export function meshStreams(bytes, stride, process) {
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.length);
  let at = 4;
  for (let i = 0; i < 4; i++) {
    const vertices = view.getUint32(at, true),
      indices = view.getUint32(at + 4, true);
    at += 8;
    for (const [count, size] of [
      [vertices, stride],
      [indices, 2],
    ]) {
      const end = at + count * size;
      if (end > bytes.length) throw Error('Incomplete passenger mesh');
      process(bytes.subarray(at, end), count, size);
      at = end;
    }
  }
  if (at !== bytes.length) throw Error('Unexpected passenger data');
}

export function restoreMesh(bytes, stride) {
  meshStreams(bytes, stride, (block, count, size) => {
    const packed = new Uint8Array(block);
    let k = 0;
    for (let column = 0; column < size; column++) {
      let value = 0;
      for (let i = column; i < block.length; i += size) block[i] = value += packed[k++];
    }
  });
  return bytes.buffer;
}

// The source Radiance image has a shared exponent for each RGB triplet.
// Compute each possible half-float once, then restore four channels per
// texel directly into the GPU upload buffer. The build verifies every bit
// against the Three.js HDR loader.
export function skyPixels(bytes) {
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.length);
  const width = view.getUint16(0, true),
    height = view.getUint16(2, true);
  const n = width * height;
  if (!n || bytes.length !== 4 + n * 4) throw Error('Incomplete daylight image');
  const table = new Uint16Array(65536);
  for (let e = 0; e < 256; e++) {
    const scale = 2 ** (e - 128) / 255;
    for (let v = 0; v < 256; v++) table[e * 256 + v] = DataUtils.toHalfFloat(Math.min(v * scale, 65504));
  }
  const data = new Uint16Array(n * 4);
  let red = 0,
    green = 0,
    blue = 0,
    exponent = 0;
  for (let i = 4, k = 0; i < 4 + n; i++) {
    red += bytes[i];
    green += bytes[i + n];
    blue += bytes[i + 2 * n];
    exponent += bytes[i + 3 * n];
    const base = (exponent & 255) << 8;
    data[k++] = table[base | ((red + green) & 255)];
    data[k++] = table[base | (green & 255)];
    data[k++] = table[base | ((blue + green) & 255)];
    data[k++] = 0x3c00; // opaque alpha
  }
  return { data, width, height };
}
