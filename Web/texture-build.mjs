// Build-only entropy packing for the 1k material maps. Keep the original
// DCT coefficients, quantization tables, metadata and sampling unchanged.
// Only handle the single interleaved baseline scan in those source files.
// Progressive, multi-scan and restart-coded inputs pass through untouched.
import { readdir, readFile, writeFile } from 'node:fs/promises';

function readScan(jpeg) {
  if (jpeg.length < 4 || jpeg.readUInt16BE(0) !== 0xffd8) return;
  const keep = [jpeg.subarray(0, 2)],
    tables = new Map(),
    sampling = new Map();
  let rows, columns, scan;
  for (let p = 2; p + 4 < jpeg.length; ) {
    const id = jpeg.readUInt16BE(p),
      start = p;
    const n = jpeg.readUInt16BE(p + 2);
    if (n < 2 || p + 2 + n > jpeg.length) return;
    p += 2 + n;
    if (id === 0xffc0) {
      if (sampling.size || n < 11 || n !== 8 + 3 * jpeg[start + 9]) return;
      const height = jpeg.readUInt16BE(start + 5),
        width = jpeg.readUInt16BE(start + 7);
      if (width !== 1024 || height !== 1024 || jpeg[start + 4] !== 8 || ![1, 3].includes(jpeg[start + 9]))
        return;
      let sx = 1,
        sy = 1;
      for (let i = start + 10; i < p; i += 3) {
        const h = jpeg[i + 1] >> 4,
          v = jpeg[i + 1] & 15;
        if (sampling.has(jpeg[i]) || h < 1 || v < 1 || h > 2 || v > 2) return;
        sampling.set(jpeg[i], h * v);
        sx = Math.max(sx, h);
        sy = Math.max(sy, v);
      }
      rows = Math.ceil(height / (8 * sy));
      columns = Math.ceil(width / (8 * sx));
    } else if (id === 0xffc4) {
      // Expand each canonical Huffman code to a 16-bit prefix table.
      for (let i = start + 4; i < p; ) {
        const key = jpeg[i++],
          lengths = jpeg.subarray(i, i + 16);
        if (i + 16 > p || tables.has(key) || key & ~0x13) return;
        const lookup = new Uint16Array(65536);
        i += 16;
        let code = 0;
        for (let k = 1; k <= 16; k++) {
          const span = 1 << (16 - k);
          for (let j = 0; j < lengths[k - 1]; j++) {
            if (i >= p || code + span > 65536) return;
            lookup.fill((k << 8) | jpeg[i++], code, code + span);
            code += span;
          }
        }
        tables.set(key, { key, lookup, counts: new Uint32Array(256) });
      }
      continue;
    } else if (id === 0xffda) {
      if (
        !sampling.size ||
        jpeg[start + 4] !== sampling.size ||
        n !== 6 + sampling.size * 2 ||
        jpeg[p - 3] !== 0 ||
        jpeg[p - 2] !== 63 ||
        jpeg[p - 1] !== 0
      )
        return;
      const mcu = [];
      for (let i = start + 5; i < p - 3; i += 2) {
        const select = jpeg[i + 1];
        const pair = { dc: tables.get(select >> 4), ac: tables.get(16 | (select & 15)) };
        if (!pair.dc || !pair.ac || !sampling.has(jpeg[i])) return;
        for (let j = 0; j < sampling.get(jpeg[i]); j++) mcu.push(pair);
      }
      scan = jpeg.subarray(start, p);
      // Save the table index, run/size symbol and amplitude bits for
      // each coefficient or zero run. A block has at most 64 tokens.
      const tokens = new Uint32Array(rows * columns * mcu.length * 64);
      let at = 0,
        reg = 0,
        padding = 0,
        bits = 0;
      function token(table) {
        while (bits < 16) {
          if (p >= jpeg.length) throw Error('Truncated JPEG');
          let byte = jpeg[p++];
          // FF 00 represents one data byte. Pad only the lookup beyond
          // the last byte, leaving the actual end marker unconsumed.
          if (byte === 255 && jpeg[p++] !== 0) {
            p -= 2;
            byte = 0;
            padding += 8;
          }
          reg = (reg << 8) | byte;
          bits += 8;
        }
        const value = table.lookup[(reg >>> (bits - 16)) & 65535];
        const size = value >>> 8,
          symbol = value & 255;
        if (!size) throw Error('Invalid JPEG code');
        bits -= size;
        const length = symbol & 15;
        if (padding && bits - padding < length) throw Error('Truncated JPEG scan');
        while (bits < length) {
          const byte = jpeg[p++];
          if (byte === 255 && jpeg[p++] !== 0) throw Error('Missing JPEG amplitude');
          reg = (reg << 8) | byte;
          bits += 8;
        }
        bits -= length;
        const raw = (reg >>> bits) & ((1 << length) - 1);
        tokens[at++] = (table.key << 24) | (symbol << 16) | raw;
        table.counts[symbol]++;
        return symbol;
      }
      for (let i = 0; i < rows * columns; i++)
        for (const block of mcu) {
          token(block.dc);
          for (let k = 1; k < 64; ) {
            const s = token(block.ac);
            if (!s) break;
            k += 1 + (s >>> 4);
            if (k > 64) throw Error('Invalid JPEG run');
          }
        }
      if (p + 2 !== jpeg.length || jpeg.readUInt16BE(p) !== 0xffd9 || bits - padding > 7) return;
      if ([...tables.values()].some((table) => !table.counts.some(Boolean))) return;
      return { keep: Buffer.concat(keep), tables, scan, tokens: tokens.subarray(0, at) };
    } else if (id === 0xffdd || id === 0xffc2) return;
    keep.push(jpeg.subarray(start, p));
  }
}
function codes({ key, counts }) {
  // The extra symbol reserves the all-ones padding code.
  const symbols = Array.from(counts.keys())
    .filter((i) => counts[i])
    .sort((a, b) => counts[b] - counts[a]);
  const nodes = symbols.map((s) => ({ weight: counts[s] }));
  nodes.push({ weight: 1 });
  const histogram = new Uint16Array(258);
  while (nodes.length > 1) {
    nodes.sort((a, b) => b.weight - a.weight);
    const a = nodes.pop(),
      b = nodes.pop();
    nodes.push({ weight: a.weight + b.weight, a, b });
  }
  function visit(node, k) {
    if (!node.a) histogram[k]++;
    else {
      visit(node.a, k + 1);
      visit(node.b, k + 1);
    }
  }
  visit(nodes[0], 0);
  // JPEG limits codes to 16 bits. Move pairs of deep leaves into a
  // shorter subtree before assigning short codes to frequent symbols.
  for (let i = 257; i > 16; i--)
    while (histogram[i]) {
      let k = i - 2;
      while (k > 0 && !histogram[k]) k--;
      if (!k || histogram[i] < 2) throw Error('Invalid tree');
      histogram[i] -= 2;
      histogram[i - 1]++;
      histogram[k]--;
      histogram[k + 1] += 2;
    }
  let max = 16;
  while (!histogram[max]) max--;
  histogram[max]--;
  let code = 0,
    index = 0;
  const out = new Uint32Array(256);
  for (let k = 1; k <= 16; k++) {
    for (let i = 0; i < histogram[k]; i++) out[symbols[index++]] = (k << 16) | code++;
    code <<= 1;
  }
  const dht = Buffer.from([key, ...histogram.slice(1, 17), ...symbols]);
  return { key, dht, out };
}
function optimize(jpeg) {
  const frame = readScan(jpeg);
  if (!frame) return jpeg;
  const { keep, tables, scan, tokens } = frame;
  const dict = Array.from(tables.values(), codes);
  const dht = Buffer.concat(dict.map((d) => d.dht));
  const lut = [];
  for (const d of dict) lut[d.key] = d.out;
  const bits = Buffer.alloc(jpeg.length);
  let p = 0,
    n = 0,
    reg = 0;
  function emit(value, size) {
    reg = (reg << size) | value;
    n += size;
    while (n >= 8) {
      n -= 8;
      const byte = (reg >>> n) & 255;
      bits[p++] = byte;
      if (byte === 255) bits[p++] = 0;
    }
  }
  for (const token of tokens) {
    const symbol = (token >>> 16) & 255;
    const v = lut[token >>> 24][symbol];
    emit(v & 65535, v >>> 16);
    emit(token & 65535, symbol & 15);
  }
  if (n) emit((1 << (8 - n)) - 1, 8 - n);
  if (p + keep.length + dht.length + scan.length + 6 >= jpeg.length) return jpeg;
  const length = dht.length + 2;
  const result = Buffer.concat([
    keep,
    Buffer.from([255, 196, length >> 8, length & 255]),
    dht,
    scan,
    bits.subarray(0, p),
    Buffer.from([255, 217]),
  ]);
  // Decode the output and require an exact match of the original
  // coefficient stream and every non-Huffman header before publishing.
  const check = readScan(result);
  const bytes = (t) => Buffer.from(t.buffer, 0, t.byteLength);
  if (
    !check ||
    !check.keep.equals(keep) ||
    !check.scan.equals(scan) ||
    !bytes(check.tokens).equals(bytes(tokens))
  )
    throw Error('JPEG coefficient verification failed');
  return result;
}

export async function packTextures(folder) {
  for (const name of await readdir(folder)) {
    if (!name.endsWith('_1k.jpg')) continue;
    const file = folder + '/' + name;
    const source = await readFile(file);
    const packed = optimize(source);
    if (packed.length < source.length) await writeFile(file, packed);
  }
}
