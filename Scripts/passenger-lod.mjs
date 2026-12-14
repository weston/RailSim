// Bake distance indices against the same fitted vertices used up close.
// Run after Scripts/passengers.py. Only the index lists ship in the game.
import { readFile, writeFile } from 'node:fs/promises';
import { MeshoptSimplifier as simplify } from '../BuildLocal/lod/node_modules/meshoptimizer/index.js';
import { readHeads, readOutfits } from '../Web/portraits.js';
import { traveller } from '../Web/travellers.js';

const bytes = async (name) => new Uint8Array(await readFile('Art/' + name + '.bin')).buffer;
const heads = readHeads(await bytes('Commuters')),
  outfits = readOutfits(await bytes('Outfits'));
await simplify.ready;
const packed = [Buffer.from('DRL1')];
for (let i = 0; i < 4; i++) {
  const seated = traveller(false, i, heads[i], outfits[i]),
    standing = traveller(true, i, heads[i], outfits[i]);
  const { region, position, color, uv } = seated.attributes;
  const indices = seated.index.array;
  const attrib = new Float32Array(position.count * 11);
  for (let j = 0; j < position.count; j++) {
    const k = j * 11;
    for (let c = 0; c < 3; c++) {
      attrib[k + c] = standing.attributes.position.array[j * 3 + c];
      attrib[k + 3 + c] = color.array[j * 3 + c];
      attrib[k + 8 + c] = seated.attributes.normal.array[j * 3 + c];
    }
    attrib[k + 6] = uv.getX(j);
    attrib[k + 7] = uv.getY(j);
  }
  // Protect the eyes and eyebrows from getting collapsed into the face.
  const parts = [
    [[2], 1560],
    [[13], 112],
    [[14], 52],
    [[15], 1050],
    [[18, 19, 20, 21, 22, 23], 1950],
    [[24, 25], 240],
    [[26, 27], 368],
  ];
  const triangles = [],
    counts = [];
  for (const [tags, limit] of parts) {
    const all = [];
    for (let j = 0; j < indices.length; j += 3) {
      if (tags.includes(region.getX(indices[j]))) all.push(indices[j], indices[j + 1], indices[j + 2]);
    }
    const [coarse] = simplify.simplifyWithAttributes(
      new Uint32Array(all),
      position.array,
      3,
      attrib,
      11,
      [0.72, 0.72, 0.72, 0.08, 0.08, 0.08, 0.088, 0.088, 0.009, 0.009, 0.009],
      null,
      Math.min(all.length, 3 * limit),
      0.045,
      ['Sparse'],
    );
    triangles.push(...coarse);
    counts.push(coarse.length / 3);
  }
  console.log(i, indices.length / 3, '->', triangles.length / 3, 'triangles', counts.join(','));
  if (position.count > 65535 || triangles.length > 65535) throw Error('16 bit index overflow');
  packed.push(Buffer.from(new Uint16Array([position.count, triangles.length, ...triangles]).buffer));
}
await writeFile('Art/Travellers.bin', Buffer.concat(packed));
