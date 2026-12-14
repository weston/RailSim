import { offlineButton, setupOffline } from './offline.js';
import { btn, glyph, money, metric, n } from './labels.js';
import { icon } from './hud.js';
import { former, importHistory } from './legacy.js';

const names = ['Japan', 'Midori', 'Rides'];
const keys = ['kaitrain2.Japan.v1', 'kaitrain2.Midori.company-v2', 'kaitrain2.Rides.v1'];
const limit = 4 * 1024 * 1024;
const historySize = 10;
const pinLimit = 24;
const interval = 3 * 60 * 1000;
const format = 'kaitrain2.backup.v1';
function checksum(text) {
  // Detect accidental file corruption. Independently validate the contents
  // against the game rules on every read, even for local recovery points.
  let h = 0x811c9dc5;
  for (let i = 0; i < text.length; i++) h = Math.imul(h ^ text.charCodeAt(i), 0x01000193);
  return (h >>> 0).toString(16).padStart(8, '0');
}
export function backup(slot, data, at = Date.now()) {
  return { format, company: names[slot], at, data, checksum: checksum(names[slot] + data) };
}
export function decode(text) {
  if (typeof text !== 'string' || text.length > limit) throw Error('Invalid backup');
  if (text.startsWith('kaitrain2Company ') || text.startsWith(former + 'Company ')) return backup(1, text);
  const save = JSON.parse(text);
  if (save?.kind === 'kaitrain2.Rides' || save?.kind === former + '.Rides') return backup(2, text);
  if (save && Number.isInteger(save.version) && Array.isArray(save.lines)) return backup(0, text);
  if (
    (save?.format !== format && save?.format !== former + '.backup.v1') ||
    !names.includes(save.company) ||
    typeof save.data !== 'string' ||
    !Number.isSafeInteger(save.at) ||
    save.at < 0 ||
    save.at > 8e15 ||
    checksum(save.company + save.data) !== save.checksum
  )
    throw Error('Damaged or unknown backup');
  return save;
}

// The latest state stays synchronous for pagehide. Use bounded IndexedDB history so
// a failed archive or interrupted write cannot evict that latest state.
function openArchive() {
  return new Promise((resolve, reject) => {
    const request = indexedDB.open('kaitrain2.Saves', 1);
    request.onupgradeneeded = () => {
      request.result.createObjectStore('copies', { autoIncrement: true, keyPath: 'id' });
      request.result.createObjectStore('meta');
    };
    request.onsuccess = () => {
      const db = request.result;
      db.onversionchange = () => db.close();
      importHistory(db).then(
        () => resolve(db),
        (error) => {
          db.close();
          reject(error);
        },
      );
    };
    request.onblocked = request.onerror = () => reject(Error('Recovery storage unavailable'));
  });
}
let database;
async function archive(slot, mutate) {
  if (!database) database = openArchive();
  const db = await database;
  return new Promise((resolve, reject) => {
    const tx = db.transaction('copies', mutate ? 'readwrite' : 'readonly');
    const store = tx.objectStore('copies'),
      req = store.getAll();
    let result, failed;
    req.onsuccess = () => {
      try {
        const copies = req.result.reverse().filter((c) => c.company === names[slot]);
        result = mutate ? mutate(store, copies) : copies;
      } catch (error) {
        failed = error;
        tx.abort();
      }
    };
    tx.oncomplete = () => resolve(result);
    tx.onabort = tx.onerror = () => reject(failed || tx.error || Error('Storage failed'));
  });
}
function addCopy(slot, data, reason) {
  const pin = reason === 'Pinned';
  return archive(slot, (store, copies) => {
    if (pin && copies.filter((c) => c.pin).length >= pinLimit) throw Error('Full');
    if (!pin && reason === 'Auto' && copies.find((c) => !c.pin)?.data === data) return;
    store.add({ ...backup(slot, data), reason, pin });
    if (!pin) for (const old of copies.filter((c) => !c.pin).slice(historySize - 1)) store.delete(old.id);
  });
}
const erase = (slot, id) =>
  archive(slot, (store, copies) => {
    if (copies.some((v) => v.id === id && v.pin)) store.delete(id);
  });

function localSlot(slot, get, inspect, notice) {
  let previous = null,
    error = '',
    stamp = 0,
    checkpoint = 0,
    archiveOK = true;
  const key = keys[slot];
  function warn(text) {
    if (!error) notice(text);
    error = text;
    document.getElementById('jp-saves')?.classList.add('unsaved');
  }
  function rotate(data) {
    checkpoint = Date.now();
    addCopy(slot, data, 'Auto').catch(() => {
      archiveOK = false;
    });
  }
  try {
    previous = localStorage.getItem(key);
    const incoming = previous ?? localStorage.getItem(key.replace('kaitrain2', former));
    if (incoming !== null) {
      if (!inspect(incoming, true)) {
        if (previous === null)
          addCopy(slot, incoming, 'Original').catch(() => {
            archiveOK = false;
          });
        warn(names[slot] + ' save unreadable. Open Saves for recovery.');
      } else if (previous === null) write();
      else rotate(previous);
    }
  } catch {
    warn('Browser storage unavailable. Keep a file backup.');
  }
  function write() {
    if (error) return false;
    try {
      if (localStorage.getItem(key) !== previous) {
        warn(names[slot] + ' changed in another tab. Export this copy or reload.');
        return false;
      }
      const data = get();
      if (previous !== data) {
        localStorage.setItem(key, data);
        previous = data;
        stamp = Date.now();
        if (stamp - checkpoint >= interval) rotate(data);
      }
      return true;
    } catch {
      warn('Could not save ' + names[slot] + '. Export a file backup.');
      return false;
    }
  }
  async function replace(data) {
    if (!inspect(data, false)) throw Error('Invalid backup');
    const old = localStorage.getItem(key);
    if (old !== previous) throw Error('Another tab is using this company. Reload first.');
    // Do not discard an unreadable original, even after the player selects a
    // different valid backup. It remains available as a raw download.
    if (old !== null && !inspect(old, false)) await addCopy(slot, old, 'Original');
    else await addCopy(slot, get(), 'Before restore');
    if (localStorage.getItem(key) !== previous)
      throw Error('Another tab is using this company. Reload first.');
    localStorage.setItem(key, data);
    if (!inspect(data, true)) {
      if (previous === null) localStorage.removeItem(key);
      else localStorage.setItem(key, previous);
      throw Error('Backup check failed');
    }
    previous = data;
    error = '';
    stamp = checkpoint = Date.now();
    archiveOK = true;
  }
  return {
    get,
    inspect,
    write,
    replace,
    get error() {
      return error;
    },
    get stamp() {
      return stamp;
    },
    get archiveOK() {
      return archiveOK;
    },
  };
}

export function rideSlot(game, notice) {
  return localSlot(
    2,
    () => game.save(),
    (data, apply) => game.read(data, apply),
    notice,
  );
}
export function midoriSlot(core, notice) {
  return localSlot(
    1,
    () => core.save(),
    (data, apply) => core.inspectCompany(data, apply),
    notice,
  );
}
export function japanSlot(game, notice, emptyNetwork) {
  return localSlot(
    0,
    () => game.save(),
    (data, apply) => {
      const target = apply ? game : emptyNetwork();
      if (!target.restore(data)) return null;
      return {
        day: target.day,
        lines: target.count,
        cash: target.s.cash * 1000,
        creative: target.creative,
        trains: target.lines.reduce((total, v) => total + v.fleet.length, 0),
      };
    },
    notice,
  );
}

function date(at) {
  return new Date(at).toLocaleString(undefined, {
    year: 'numeric',
    month: 'short',
    day: 'numeric',
    hour: 'numeric',
    minute: '2-digit',
  });
}
function card(meta) {
  if (meta.rides != null)
    return `<div class="jp-stats">${metric(n(meta.rides), 'Rides')}${metric(meta.trains, meta.trains === 1 ? 'Train' : 'Trains')}${metric('¥' + n(meta.cash), 'Money')}</div>`;
  return `<div class="jp-stats">${metric('Day ' + n(meta.day), 'Progress')}${metric(meta.trains, meta.trains === 1 ? 'Train' : 'Trains')}${metric(meta.creative ? '∞' : money(meta.cash / 1000), 'Cash')}</div>`;
}
function shareFile(save) {
  return new File(
    [JSON.stringify(save)],
    'kaitrain2-' +
      save.company +
      '-' +
      new Date(save.at).toISOString().slice(0, 16).replaceAll(':', '-') +
      '.json',
    { type: 'application/json' },
  );
}
function download(file) {
  const link = document.createElement('a');
  link.download = file.name;
  link.href = URL.createObjectURL(file);
  document.body.append(link);
  link.click();
  link.remove();
  setTimeout(() => URL.revokeObjectURL(link.href), 30000);
}
export function saveMenu(root, slots, reset, first = 0) {
  const dialog = document.createElement('dialog');
  dialog.id = 'jp-archive';
  dialog.setAttribute('aria-label', 'Saved games');
  root.append(dialog);
  const picker = document.createElement('input');
  picker.accept = '.json,application/json,.txt,text/plain';
  picker.type = 'file';
  picker.hidden = true;
  let slot = first,
    pending = null,
    removeId = null,
    work = false,
    token = 0;
  function message(text) {
    const el = dialog.querySelector('[role="status"]');
    if (el) el.textContent = text;
  }
  const warn = () => {
    document.getElementById('jp-saves').classList.toggle(
      'unsaved',
      slots.some((v) => v.error),
    );
  };
  const close = () => {
    dialog.close();
    token++;
    pending = null;
    removeId = null;
    warn();
  };
  const current = () => backup(slot, slots[slot].get());
  function header(title) {
    return `<div class="jp-between"><h2>${title}</h2>${glyph('exit', 'close', 'Close saved games')}</div><small role="status"></small>`;
  }
  function show(i = first, notification = '') {
    const request = ++token;
    slot = i;
    pending = null;
    removeId = null;
    const player = slots[i];
    const state = player.get(),
      meta = player.inspect(state, false);
    if (!meta) return;
    let canShare = false;
    try {
      canShare = !!navigator.canShare?.({ files: [shareFile(current())] });
    } catch {}
    dialog.innerHTML =
      header('Saved games') +
      `${first === 2 ? '' : '<div class="jp-actions jp-kind">' + slots.map((_, id) => btn('storage:' + id, icon(id ? 'building' : 'map') + names[id], slot === id ? 'jp-picked' : '')).join('') + '</div>'}
      <div class="jp-box">
        <div class="jp-between"><b>${names[slot]}</b><span class="jp-pill">${player.error ? 'Autosave off' : player.stamp ? 'Saved just now' : 'Local autosave'}</span></div>
        ${card(meta)}
        <div class="jp-actions">${btn('pin', icon('archive') + ' Keep a copy', 'jp-primary') + btn('import', icon('upload') + ' Load file')}</div>
      </div>
      <div class="jp-actions jp-gap">${btn('download', icon('download') + ' Save to Files') + (canShare ? btn('share', icon('share') + ' Share') : '')}</div>
      <div class="jp-between jp-caption">On this device
        ${navigator.storage?.persist ? btn('persist', 'Protect saves', 'jp-link') : ''}</div>
      <section class="jp-offline"></section>
      <section class="jp-copies">Checking for copies…</section>
      ${slot === first ? btn('restart', icon('plus') + (first === 2 ? ' New railway' : ' New Japan company'), 'jp-flat') : ''}
      ${first === 0 ? btn('rides', icon('home') + ' Back to kid mode', 'jp-guide') : ''}`;
    dialog.append(picker);
    if (!dialog.open) dialog.showModal();
    dialog.scrollTop = 0;
    message(notification || player.error || '');
    offlineButton(dialog.querySelector('.jp-offline'));
    const recovery = dialog.querySelector('.jp-copies');
    archive(i)
      .then((copies) => {
        if (request !== token) return;
        if (!copies.length) {
          recovery.textContent = 'Recovery points appear here as you play.';
          return;
        }
        recovery.innerHTML = copies
          .sort((a, b) => Number(b.pin) - Number(a.pin))
          .map((entry) => {
            const valid =
              entry.checksum === checksum(names[i] + entry.data) && player.inspect(entry.data, false);
            return `<div class="jp-backup">${
              valid
                ? btn(
                    'restore:' + entry.id,
                    `<span><b>${entry.pin ? 'Pinned' : entry.reason === 'Before restore' ? 'Before restore' : 'Auto'} · ${valid.rides != null ? n(valid.rides) + ' rides' : 'Day ' + n(valid.day)} · ${valid.trains} train${valid.trains === 1 ? '' : 's'}</b><small>${date(entry.at)}</small></span>${icon('right')}`,
                    'jp-item',
                  )
                : btn('recover:' + entry.id, icon('download') + ' Download damaged copy', 'jp-item')
            }
          ${entry.pin ? glyph('forget:' + entry.id, 'close', 'Remove pinned copy') : ''}</div>`;
          })
          .join('');
      })
      .catch(() => {
        recovery.textContent = 'History unavailable. Save a file to keep a copy.';
      });
    const persist = dialog.querySelector('[data-j="persist"]');
    if (persist)
      navigator.storage
        .persisted?.()
        .then((v) => {
          if (v) persist.textContent = 'Protected';
        })
        .catch(() => {});
  }
  function preview(save, restart = false) {
    const target = names.indexOf(save.company);
    const meta = slots[target]?.inspect(save.data, false);
    if (!meta) throw Error('Invalid save');
    slot = target;
    pending = save;
    dialog.innerHTML =
      header(restart ? 'Start a new railway?' : 'Load ' + names[slot] + '?') +
      `<div class="jp-box"><b>${restart ? (first === 2 ? 'Tokyo – Yokohama' : 'Tokyo – Osaka') : names[slot] + ' · ' + date(save.at)}</b>
        ${card(meta)}</div><p>A copy of your current game will be kept on this device.</p>
        <div class="jp-actions">${btn('cancelLoad', 'Cancel') + btn('confirmLoad', icon('check') + (restart ? 'Start' : 'Load game'), 'jp-primary')}</div>`;
    dialog.scrollTop = 0;
  }
  async function attempt(action) {
    if (work) return;
    const old = token;
    work = true;
    try {
      await action();
    } catch (error) {
      if (error.name === 'AbortError') return;
      if (token !== old) return;
      const full = error.message === 'Full';
      message(
        full
          ? '24 pinned saves. Remove one to keep another.'
          : error.message.startsWith('Another tab')
            ? error.message
            : 'Could not complete this action. Check the file and device storage.',
      );
    } finally {
      work = false;
    }
  }
  picker.onchange = () =>
    attempt(async () => {
      const file = picker.files?.[0],
        old = token;
      picker.value = '';
      if (!file) return;
      if (file.size > limit) {
        message('This file is too large for a kaitrain2 backup.');
        return;
      }
      const data = await file.text();
      if (old !== token) return;
      try {
        preview(decode(data));
      } catch {
        message('This backup could not be read. Your game is unchanged.');
      }
    });
  dialog.oncancel = (e) => {
    e.preventDefault();
    if (!work) close();
  };
  dialog.onclick = (e) => {
    e.stopPropagation();
    if (e.target === dialog && !work) return close();
    const button = e.target.closest('[data-j]');
    if (!button) return;
    const [cmd, id] = button.dataset.j.split(':');
    attempt(async () => {
      if (cmd === 'exit') return close();
      if (cmd === 'rides' && first === 0) {
        const url = new URL(location.href);
        url.searchParams.delete('mode');
        location.assign(url);
        return;
      }
      if (cmd === 'storage') return show(Number(id));
      if (cmd === 'cancelLoad') return show(slot);
      if (cmd === 'import') return picker.click();
      if (cmd === 'pin') {
        await addCopy(slot, slots[slot].get(), 'Pinned');
        return show(slot, 'Copy saved.');
      }
      if (cmd === 'offline') {
        await setupOffline();
        return;
      }
      if (cmd === 'persist') {
        const result = await navigator.storage.persist();
        return show(
          slot,
          result ? 'Persistent storage enabled.' : 'Keep a file backup. Your browser manages storage.',
        );
      }
      if (cmd === 'download') return download(shareFile(current()));
      if (cmd === 'share') return navigator.share({ files: [shareFile(current())] });
      if (cmd === 'restart') return preview(backup(first, reset(false)), true);
      if (cmd === 'restore' || cmd === 'recover') {
        const found = (await archive(slot)).find((v) => v.id === +id);
        if (cmd === 'recover') return download(shareFile(found));
        return preview(decode(JSON.stringify(found)));
      }
      if (cmd === 'forget') {
        removeId = Number(id);
        dialog.innerHTML =
          header('Remove this copy?') +
          `<p>The game you are playing will stay as it is.</p>
          <div class="jp-actions">${btn('cancelLoad', 'Cancel') + btn('remove', 'Remove copy', 'jp-primary')}</div>`;
        return;
      }
      if (cmd === 'remove' && removeId !== null) {
        await erase(slot, removeId);
        return show(slot);
      }
      if (cmd === 'confirmLoad' && pending !== null) {
        await slots[slot].replace(pending.data);
        close();
        reset(true, slot);
      }
    });
  };
  warn();
  return {
    open() {
      slots[first].write();
      show();
    },
    get active() {
      return dialog.open;
    },
  };
}
