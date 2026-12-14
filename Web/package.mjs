// Pack the already-built WebGL distribution into an offline file. Use the
// exact same renderer and assets as the server, including third-party notices.
import { build } from 'esbuild';
import { readFile, readdir, writeFile } from 'node:fs/promises';
import { resolve, extname } from 'node:path';

const root = resolve('BuildLocal/Web');
const text = (name) => readFile(resolve(root, name), 'utf8');
const bundled = await build({
  entryPoints: [resolve(root, 'game.js')],
  bundle: true,
  write: false,
  format: 'esm',
  target: 'es2022',
  minify: true,
  alias: { three: resolve(root, 'vendor/three.module.min.js'), fflate: resolve(root, 'vendor/inflate.js') },
});
const types = {
  '.wasm': 'application/wasm',
  '.bin': 'application/octet-stream',
  '.hdr': 'application/octet-stream',
  '.jpg': 'image/jpeg',
  '.mp3': 'audio/mpeg',
  '.webp': 'image/webp',
  '.png': 'image/png',
};
const art = await readdir(resolve(root, 'Art'), { recursive: true });
const content = ['core.wasm', ...art.filter((path) => types[extname(path)]).map((path) => 'Art/' + path)];
const embedded = [];
for (const path of content) {
  const bytes = await readFile(resolve(root, path));
  embedded.push(
    `dreamRailFiles[${JSON.stringify(path.replaceAll('\\', '/'))}] = makeFile('${bytes.toString('base64')}','${types[extname(path)]}');`,
  );
}
const script = `
globalThis.dreamRailFiles = Object.create(null);
function makeFile(data, type) {
  const source = atob(data);
  const bytes = new Uint8Array(source.length);
  for (let i=0; i<bytes.length; ++i) bytes[i] = source.charCodeAt(i);
  return URL.createObjectURL(new Blob([bytes], {type}));
}
${embedded.join('\n')}
${bundled.outputFiles[0].text}`;
const notices = [
  await text('vendor/THREE-LICENSE.txt'),
  await text('vendor/FFLATE-LICENSE.txt'),
  await text('Art/SOURCES.md'),
].join('\n');
const css = (await text('style.css')) + (await text('japan.css')) + (await text('rides.css'));
const html = (await text('index.html'))
  .replace(/<link rel="(?:manifest|apple-touch-icon|icon|modulepreload)"[^>]*>/g, '')
  .replace('<link rel="stylesheet" href="./japan.css" />', '')
  .replace('<link rel="stylesheet" href="./rides.css" />', '')
  .replace('<link rel="stylesheet" href="./style.css" />', () => '<style>' + css + '</style>')
  .replace(/<script type="importmap">[\s\S]*?<\/script>/, '')
  .replace(
    '<script type="module" src="./game.js"></script>',
    () =>
      '<!--\n' +
      notices +
      '\n-->\n<script type="module">\n' +
      script.replaceAll('</script', '<\\/script') +
      '\n</script>',
  );
if (!html.includes('globalThis.dreamRailFiles') || html.includes('./style.css'))
  throw Error('Unexpected HTML template');
await writeFile('BuildLocal/DreamRail.html', html);
console.log('Standalone browser game in BuildLocal/DreamRail.html');
