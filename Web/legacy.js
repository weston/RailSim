// Both Pages addresses use the same browser origin. Leave old files and
// keys intact for a second tab or an older installation on the same device.
export const former = 'DreamRail';

export function importPreferences() {
  for (const name of ['invertVerticalDrag', 'hideRideMap', 'muted', 'quality']) {
    try {
      const key = 'kaitrain2.' + name;
      if (localStorage.getItem(key) !== null) continue;
      const value = localStorage.getItem(former + '.' + name);
      if (value !== null) localStorage.setItem(key, value);
    } catch {
      // Private browsing can prevent writes. The player can still drive.
    }
  }
}

function previousCopies(name) {
  return new Promise((resolve, reject) => {
    const request = indexedDB.open(name);
    request.onupgradeneeded = () => {
      // A fresh browser has no old database. Abort its creation.
      request.transaction.abort();
      resolve([]);
    };
    request.onerror = (e) => {
      e.preventDefault();
      reject(request.error);
    };
    request.onsuccess = () => {
      const db = request.result;
      if (!db.objectStoreNames.contains('copies')) {
        db.close();
        return resolve([]);
      }
      const entries = db.transaction('copies').objectStore('copies').getAll();
      entries.onsuccess = () => resolve(entries.result);
      entries.onerror = () => reject(entries.error);
      db.close();
    };
  });
}

// Preserve pins and recovery points from all three modes. The migration
// marker and copies commit together or the next launch can try again.
export async function importHistory(db) {
  const name = former + '.Saves';
  const imported = await new Promise((resolve, reject) => {
    const req = db.transaction('meta').objectStore('meta').get(name);
    req.onsuccess = () => resolve(req.result);
    req.onerror = () => reject(req.error);
  });
  if (imported) return;
  const entries = await previousCopies(name);
  await new Promise((resolve, reject) => {
    const tx = db.transaction(['copies', 'meta'], 'readwrite');
    const meta = tx.objectStore('meta');
    const check = meta.get(name);
    check.onsuccess = () => {
      // Another tab may have completed the import while this one waited.
      if (check.result) return;
      const store = tx.objectStore('copies');
      for (const { id, ...entry } of entries) store.add(entry);
      meta.put(true, name);
    };
    tx.oncomplete = resolve;
    tx.onabort = () => reject(tx.error);
  });
}
