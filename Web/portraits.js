// Created by Scripts/passengers.py from the credited CC0 MakeHuman assets.
// The four heads are reused across every train and every station.
import { file } from './files.js';
import * as T from 'three';

export function readHeads(bytes) {
  const view = new DataView(bytes),
    heads = [];
  let offset = 0;
  function word() {
    const value = view.getUint32(offset, true);
    offset += 4;
    return value;
  }
  if (word() !== 0x31505244) throw Error('Outdated passenger file. Reload to update your game.');
  for (let i = 0; i < 4; i++) {
    const count = word(),
      faces = word();
    if (count > 15000 || faces % 3 || faces > 70000) throw Error('Invalid passenger mesh.');
    const attrs = offset;
    offset += count * 14;
    const indices = new Uint16Array(bytes, offset, faces);
    offset += faces * 2;
    heads.push((model) => {
      const first = model.point.length / 3;
      for (let i = 0; i < count; i++) {
        const a = attrs + i * 14;
        const p = [
          view.getInt16(a, true) / 20000,
          view.getInt16(a + 2, true) / 20000,
          view.getInt16(a + 4, true) / 20000,
        ];
        const color = view.getUint8(a + 10) * 65536 + view.getUint16(a + 11, false);
        model.vertex(
          p,
          color,
          view.getUint8(a + 13),
          view.getUint16(a + 6, true) / 65535,
          view.getUint16(a + 8, true) / 65535,
        );
      }
      for (const n of indices) model.faces.push(first + n);
    });
  }
  if (offset !== bytes.byteLength) throw Error('Incomplete passenger file.');
  return heads;
}
export function readOutfits(bytes) {
  const view = new DataView(bytes),
    outfits = [];
  let offset = 0;
  function word() {
    const value = view.getUint32(offset, true);
    offset += 4;
    return value;
  }
  if (word() !== 0x31575244) throw Error('Outdated outfits. Reload to update your game.');
  for (let i = 0; i < 4; i++) {
    const count = word(),
      faces = word();
    if (count > 26000 || faces % 3 || faces > 110000) throw Error('Invalid clothing mesh.');
    const attrs = offset;
    offset += count * 17;
    const indices = new Uint16Array(faces);
    for (let j = 0; j < faces; j++, offset += 2) indices[j] = view.getUint16(offset, true);
    outfits.push((model, standing, skin) => {
      const first = model.point.length / 3;
      for (let i = 0; i < count; i++) {
        const a = attrs + i * 17,
          b = a + (standing ? 6 : 0),
          tag = view.getUint8(a + 16);
        const p = [
          view.getInt16(b, true) / 14000,
          view.getInt16(b + 2, true) / 14000,
          view.getInt16(b + 4, true) / 14000,
        ];
        model.vertex(
          p,
          tag > 25 ? skin : tag > 23 ? 0x282224 : 0xffffff,
          tag,
          view.getUint16(a + 12, true) / 65535,
          view.getUint16(a + 14, true) / 65535,
        );
      }
      for (const n of indices) model.faces.push(first + n);
    });
  }
  if (offset !== bytes.byteLength) throw Error('Incomplete outfit file.');
  return outfits;
}
export function readDistant(bytes) {
  const view = new DataView(bytes);
  if (view.getUint32(0, true) !== 0x314c5244) throw Error('Outdated passenger detail file.');
  let offset = 4;
  const details = [];
  for (let i = 0; i < 4; i++) {
    const count = view.getUint16(offset, true),
      size = view.getUint16(offset + 2, true);
    offset += 4;
    const indices = new Uint16Array(bytes, offset, size);
    if (!size || size % 3 || indices.some((v) => v >= count)) throw Error('Invalid passenger detail.');
    details.push({ count, indices });
    offset += size * 2;
  }
  if (offset !== bytes.byteLength) throw Error('Incomplete passenger detail file.');
  return details;
}

export async function loadFaces(renderer) {
  const [atlas, heads, cloth, outfits, distant] = await Promise.all([
    new T.TextureLoader().loadAsync(file('Art/Commuters.png')),
    fetch(file('Art/Commuters.bin')).then(async (r) => {
      if (!r.ok) throw Error('Could not download passenger models.');
      return readHeads(await r.arrayBuffer());
    }),
    new T.TextureLoader().loadAsync(file('Art/Outfits.jpg')),
    fetch(file('Art/Outfits.bin')).then(async (r) => {
      if (!r.ok) throw Error('Could not download clothing.');
      return readOutfits(await r.arrayBuffer());
    }),
    fetch(file('Art/Travellers.bin')).then(async (r) => {
      if (!r.ok) throw Error('Could not download distant passengers.');
      return readDistant(await r.arrayBuffer());
    }),
  ]);
  for (const map of [atlas, cloth]) {
    map.flipY = false;
    map.colorSpace = T.SRGBColorSpace;
    map.anisotropy = 4;
    renderer.initTexture(map);
  }
  return { heads, atlas, cloth, outfits, distant };
}
