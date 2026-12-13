// Generate the service worker from the exact staged distribution. Nothing
// outside the game directory, including browser saves, enters this list.
import { createHash } from 'node:crypto';
import { readFile, readdir, writeFile } from 'node:fs/promises';
import { resolve } from 'node:path';
const root = resolve('BuildLocal/Web');
const assets = {};
let bytes = 0;
const source = await readFile('Web/service-worker.in', 'utf8');
const content = (await readdir(root, { recursive: true, withFileTypes: true })).filter((v) => v.isFile());
for (const file of content) {
  const path = resolve(file.parentPath, file.name)
    .slice(root.length + 1)
    .replaceAll('\\', '/');
  if (path.startsWith('.') || path.includes('/.') || ['worker.js', 'distribution.json'].includes(path))
    continue;
  const data = await readFile(resolve(root, path));
  assets[path] = createHash('sha256').update(data).digest('base64');
  bytes += data.length;
}
const json = JSON.stringify(assets, Object.keys(assets).sort());
const digest = createHash('sha256').update(source).update(json).digest('hex').slice(0, 24);
await writeFile(
  resolve(root, 'worker.js'),
  source.replace('BUILD_HASH', JSON.stringify(digest)).replace('BUILD_ASSETS', json),
);
await writeFile(resolve(root, 'distribution.json'), JSON.stringify({ digest, bytes, files: Object.keys(assets).length }));
