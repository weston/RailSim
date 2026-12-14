import assert from 'node:assert/strict';

// Start the default game cold with network access disabled. This must work in
// both the cached Pages app and the standalone file.
export async function offlineRide(page, url) {
  await page.goto(url);
  const train = page.locator('.rr-portrait img');
  await train.evaluate((img) => img.decode());
  assert.ok(await train.evaluate((img) => img.naturalWidth > 720));
  const cash = () => page.evaluate(() => JSON.parse(localStorage['DreamRail.Rides.v1']));
  const fresh = await cash();
  assert.equal(fresh.lines[0].id, 1);
  assert.equal(fresh.cash, 0);
  await page.locator('[data-ride="drive"]').click();
  await page.locator('#loading').waitFor({ state: 'hidden' });
  await page.locator('.rr-go').click();
  await page.waitForFunction(() => Number(document.querySelector('#kph')?.textContent) > 5);
  await page.locator('#rr-top [data-action="japan"]').click();
  await page.reload();
  await page.locator('[data-ride="drive"]').waitFor();
  const saved = await cash();
  assert.ok(saved.lines[0].trip.position > 0);
  assert.equal(saved.lines[0].trip.running, true);
  assert.match(await page.locator('#rr-actions').innerText(), /Continue to Yokohama/);
}
