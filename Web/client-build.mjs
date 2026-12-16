// Keep the map independent of the simulation download. Build the small
// catalogue directly from the exact Wasm binary that will drive the trains.
import { build } from 'esbuild';
import { copyFile, readFile, rm, writeFile } from 'node:fs/promises';
import { resolve } from 'node:path';
import start from '../BuildLocal/Web/core.mjs';
import { mapVectors } from './map-vectors.mjs';

const root = resolve('BuildLocal/Web');
await mapVectors(root);
await copyFile('Web/terrain-client.mjs', resolve(root, 'terrain-grid.js'));
await rm(resolve(root, 'elevation.js'), { force: true });
const core = await start({ wasmBinary: await readFile(resolve(root, 'core.wasm')) });
const catalog = JSON.stringify(core.catalogue());
const result = await build({
  stdin: { contents: await readFile('Web/game.js', 'utf8'), resolveDir: root, sourcefile: 'game.js' },
  bundle: true,
  write: false,
  format: 'esm',
  minify: true,
  target: 'es2022',
  // Each on-demand module lives alongside the entry file. Their own
  // imports are shared by URL, including the vendor copy of Three.js.
  external: [
    './core.mjs',
    './japan.js',
    './station-game.js',
    './ride-trip.js',
    './scene.js',
    './showroom.js',
    './train-gallery.js',
    // Share the decoded survey with the renderer and the Tycoon map.
    './alignments.js',
    './coast.js',
  ],
  plugins: [
    {
      name: 'catalogue',
      setup(build) {
        build.onResolve({ filter: /^\.\/catalogue\.js$/ }, () => ({ path: 'catalogue', namespace: 'fleet' }));
        build.onLoad({ filter: /.*/, namespace: 'fleet' }, () => ({ contents: catalog, loader: 'json' }));
      },
    },
  ],
});
await writeFile(resolve(root, 'game.js'), result.outputFiles[0].contents);

// Keep the regional models in focused source files without a long chain
// of requests on the first ride. Leave the three public modules separate
// so the ticket can load the route profiles without the scenery meshes.
const entries = ['route-profile.js', 'route-stations.js', 'wayside.js'];
const scenery = await build({
  entryPoints: entries.map((name) => 'Web/' + name),
  outdir: root,
  format: 'esm',
  target: 'es2022',
  bundle: true,
  minify: true,
  metafile: true,
  external: ['three', ...entries.map((name) => './' + name)],
});
// Only prune the staged copies now included in the bundles. The service
// worker would otherwise download the original source modules as well.
for (const path of Object.keys(scenery.metafile.inputs)) {
  const name = path.slice(4);
  if (/^Web\/(?:route-|wayside-|approach-)[\w-]+\.js$/.test(path) && !entries.includes(name))
    await rm(resolve(root, name), { force: true });
}
