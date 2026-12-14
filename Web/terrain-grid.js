// The checked-in Mapzen tiles feed the tests and offline asset builder.
// The browser build supplies this same grid through terrain-client.mjs.
import { tiles } from './elevation.js';
let pixels;
export function terrainGrid() {
  if (pixels) return pixels;
  pixels = new Uint8Array(2048 * 2048);
  for (const [i, tile] of tiles.entries()) {
    const source = atob(tile);
    const origin = (i >> 3) * 256 * 2048 + (i & 7) * 256;
    let p = 0;
    for (let j = 0; j < source.length; j++) {
      const value = source.charCodeAt(j);
      if (!value) p += source.charCodeAt(++j);
      else {
        pixels[origin + (p >> 8) * 2048 + (p & 255)] = value;
        p++;
      }
    }
    if (p !== 65536) throw Error('Incomplete terrain tile ' + i);
  }
  return pixels;
}
