// Projects compete for the same construction budget as fleet and track.
export const projects = [
  {
    id: 'regen',
    name: 'Regenerative braking',
    price: 94000,
    rail: 3,
    lines: 2,
    benefit: 'Save 15% on running costs across your fleet.',
  },
  {
    id: 'control',
    name: 'Digital signaling',
    price: 148000,
    rail: 5,
    lines: 4,
    benefit: 'Add a passing block to every line. Trains can depart closer together.',
  },
  {
    id: 'cargo',
    name: 'Freight terminals',
    price: 168000,
    rail: 6,
    lines: 5,
    benefit: 'Earn 25% more on freight and attract 30% more goods.',
  },
  {
    id: 'rapid',
    name: 'High-speed upgrades',
    price: 215000,
    rail: 8,
    lines: 7,
    benefit: 'Raise high-speed limits by 40 km/h and regional limits by 15 km/h.',
  },
];
export const contracts = [
  { name: 'Commuter pass', field: 'riders', amount: 15000, fee: 8000, bonus: 35000, rail: 1, days: 3 },
  { name: 'Port supplies', field: 'tonnes', amount: 3000, fee: 14000, bonus: 51000, rail: 4, days: 4 },
  { name: 'Connected cities', field: 'transfers', amount: 650, fee: 16000, bonus: 66000, rail: 4, days: 5 },
];
export const patterns = ['Auto', 'Express', 'Timed', 'Rush hour'];
export const modes = ['Easy', 'Advanced', 'Creative'];
export const industrialLevel = (town) => Math.min(3, Math.floor(town.delivered / 1200));
export const town = () => ({
  growth: 0,
  flow: 0,
  platforms: 1,
  changes: 0,
  delay: 0,
  wait: {},
  depot: {},
  delivered: 0,
});
export const measures = {
  speed: ['Speed on a 3D trip', 'km/h'],
  riders: ['Riders in a train', 'riders'],
  tonnes: ['Freight in a train', 't'],
  span: ['Longest train', 'm'],
  distance: ['Longest service leg', 'km'],
};
export const strategy = () => ({
  records: {},
  mode: 0,
  projects: [],
  contract: null,
  fulfilled: 0,
  debt: 0,
  transfers: 0,
  transshipments: 0,
  delays: 0,
  custom: [],
  lost: 0,
});
export const clockText = (t) =>
  String(Math.floor((t % 120) / 5)).padStart(2, '0') +
  ':' +
  String(Math.floor((t % 5) * 12)).padStart(2, '0');
export function overhead(g) {
  if (g.creative) return 0;
  const upkeep = g.lines.reduce((sum, l) => sum + l.fleet.length * 80 + g.routes[l.id].km * 2, 0);
  return Math.ceil(upkeep * (g.s.mode === 1 ? 2.25 : 1) + g.s.debt * 0.02);
}
export function dayEnd(g) {
  const s = g.s;
  if (s.contract && s.clock >= s.contract.due) {
    const c = contracts[s.contract.id];
    s.contract = null;
    g.events.push(c.name + ' ended · Entry fee spent');
  }
  const expense = overhead(g);
  s.cash -= expense;
  s.today.expenses += expense;
  if (s.cash < 0) {
    if (s.mode === 1) {
      s.cash += 120000;
      s.debt += 120000;
      g.events.push('Emergency loan · ¥120m added to debt');
    } else {
      s.cash = 60000;
      g.events.push('Recovery grant · Try a busier route or a cheaper train');
    }
  }
}
export function settleContract(g) {
  const s = g.s,
    deal = s.contract;
  if (!deal) return;
  const c = contracts[deal.id];
  if (s[c.field] - deal.base < c.amount) return;
  s.cash += c.bonus;
  s.rail += c.rail;
  s.fulfilled++;
  s.contract = null;
  g.events.push(c.name + ' delivered · +¥' + c.bonus / 1000 + 'm · +' + c.rail + ' rail');
}
