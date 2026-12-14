// Installed as terrain-grid.js in the browser build. The map in kid mode
// does not import the survey until the first departure.
import { unpack, restoreGrid } from './decode.js';
const pixels = restoreGrid(await unpack('JapanRelief.bin'));
export function terrainGrid() {
  return pixels;
}
