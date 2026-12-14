// Independently verify the build-time coefficient checks with each browser's
// JPEG decoder. Compare raw pixels before the renderer applies lighting.
import assert from 'node:assert/strict';
import { readdir, readFile } from 'node:fs/promises';

export async function textureChecks(browser) {
  const dir = 'BuildLocal/Web/Art/';
  const page = await browser.newPage();
  let changed = 0,
    saved = 0;
  try {
    for (const name of await readdir(dir)) {
      if (!name.endsWith('_1k.jpg')) continue;
      const source = await readFile('Art/' + name);
      const packed = await readFile(dir + name);
      if (packed.equals(source)) continue;
      assert.ok(packed.length < source.length, name);
      const diff = await page.evaluate(
        async (pair) => {
          const canvas = document.createElement('canvas');
          canvas.width = canvas.height = 1024;
          const ctx = canvas.getContext('2d', { willReadFrequently: true });
          async function pixels(encoded) {
            const img = new Image();
            img.src = 'data:image/jpeg;base64,' + encoded;
            await img.decode();
            if (img.naturalWidth !== canvas.width || img.naturalHeight !== canvas.height)
              throw Error('Wrong material texture dimensions');
            ctx.drawImage(img, 0, 0);
            return ctx.getImageData(0, 0, canvas.width, canvas.height).data;
          }
          const a = await pixels(pair[0]);
          const b = await pixels(pair[1]);
          for (let i = 0; i < a.length; i++) if (a[i] !== b[i]) return i;
          return -1;
        },
        [source.toString('base64'), packed.toString('base64')],
      );
      assert.equal(diff, -1, `${name} differs at pixel ${Math.floor(diff / 4)}`);
      saved += source.length - packed.length;
      changed++;
    }
    assert.ok(changed > 0, 'No material textures optimized');
    console.log(`Packed ${changed} textures with identical pixels, saving ${saved} bytes`);
  } finally {
    await page.close();
  }
}
