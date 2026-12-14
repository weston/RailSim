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

// Reconstruct each row from its difference to the preceding row.
export function restoreGrid(pixels) {
  if (pixels.length !== 2048 * 2048) throw Error('Incomplete national elevation map');
  for (let i = 2048; i < pixels.length; i++) pixels[i] += pixels[i - 2048];
  return pixels;
}
