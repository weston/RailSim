import { existsSync } from 'node:fs';
import { fileURLToPath } from 'node:url';

export function launch(engine) {
  if (engine.name() !== 'chromium') return engine.launch();
  const chrome = '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome';
  if (process.platform === 'darwin' && existsSync(chrome)) {
    return engine.launch({
      executablePath: fileURLToPath(new URL('../Scripts/chrome-test.sh', import.meta.url)),
    });
  }
  return engine.launch({ channel: 'chrome' });
}
