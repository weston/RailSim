// The save screen shares these controls with the company dashboard.
// Keep both usable before any network or timetable simulation is loaded.
import { icon } from './hud.js';

export const n = (x) => Math.round(x).toLocaleString('en-US');
export const money = (x) =>
  (x < 0 ? '−' : '') +
  '¥' +
  (Math.abs(x) >= 1000
    ? (Math.abs(x) / 1000).toLocaleString('en-US', { maximumFractionDigits: 1 }) + 'm'
    : n(Math.abs(x)) + 'k');
export const btn = (id, label, cls = '', disabled = false, aria = '') =>
  `<button data-j="${id}" ${aria ? 'aria-label="' + aria + '"' : ''} class="${cls}" ${disabled ? 'disabled' : ''}>${label}</button>`;
export const glyph = (id, key, label, cls = '') => btn(id, icon(key), 'jp-glyph ' + cls, false, label);
export const metric = (value, label) => `<span><b>${value}</b>${label}</span>`;
