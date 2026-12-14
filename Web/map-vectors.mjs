// Preserve the integer survey coordinates of every vertex, including
// coincident points and island closures. Store deltas with variable width.
import { deepStrictEqual } from 'node:assert';
import { writeFile } from 'node:fs/promises';
import { resolve } from 'node:path';
import { alignments, hubs } from './alignments.js';
import { coast } from './coast.js';

function encode(path, scale) {
  const last = [0, 0];
  let text = '';
  const exact = [];
  for (const point of path) {
    // Interpolated station approaches may have more decimal places than
    // the rest of the survey. Keep their full precision as literal pairs.
    if (point.some((v) => Math.round(v * scale) / scale !== v)) {
      text += '!';
      exact.push(point);
      continue;
    }
    for (let axis = 0; axis < 2; axis++) {
      const value = Math.round(point[axis] * scale);
      const delta = value - last[axis];
      last[axis] = value;
      let n = (delta << 1) ^ (delta >> 31);
      while (n >= 32) {
        text += String.fromCharCode(95 + (n & 31));
        n >>>= 5;
      }
      text += String.fromCharCode(63 + n);
    }
  }
  return [text, ...exact];
}

// This is the only function shipped to the browser. It is included in both
// map modules so the map can load without a second round trip for a decoder.
function decode(paths, scale) {
  return paths.map(([line, ...exact]) => {
    let i = 0,
      x = 0,
      y = 0,
      j = 0;
    function delta() {
      let n = 0,
        b,
        shift = 0;
      do {
        b = line.charCodeAt(i++) - 63;
        n |= (b & 31) << shift;
        shift += 5;
      } while (b & 32);
      return (n >>> 1) ^ -(n & 1);
    }
    const points = [];
    while (i < line.length) {
      if (line[i] === '!') {
        points.push(exact[j++]);
        i++;
        continue;
      }
      x += delta();
      y += delta();
      points.push([x / scale, y / scale]);
    }
    return points;
  });
}

export async function mapVectors(root) {
  for (const [name, paths, scale] of [
    ['alignments', alignments, 100000],
    ['coast', coast, 1000],
  ]) {
    const lines = JSON.stringify(paths.map((p) => encode(p, scale)));
    deepStrictEqual(decode(JSON.parse(lines), scale), paths, name + ' changed during map packing');
    const source = [
      '// Generated from Web/' + name + '.js. See Art/SOURCES.md for attribution.',
      decode.toString(),
      'export const ' + name + ' = decode(' + lines + ',' + scale + ');',
      name === 'alignments' ? 'export const hubs = ' + JSON.stringify(hubs) + ';' : '',
    ];
    await writeFile(resolve(root, name + '.js'), source.join('\n'));
  }
}
