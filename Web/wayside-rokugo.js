// Recreational grounds on the Ota floodplain. On longer tickets the
// first span passes the field before the main river channel opens out.
export function rokugo(p) {
  const bank = p.water(0, 69);
  bank.box(67, 0, 0.29, 134, 132, 1.98, 0x738946);
  bank.beam(134, 0, 1.04, 143, 0, -0.45, 132, 0x93905d, 0.51);
  for (const d of [-1, 1]) {
    bank.beam(67, d * 66, 1.02, 67, d * 70, -0.41, 134, 0x6e8448, 0.58);
    bank.box(66, d * 59, 1.32, 132, 3.72, 0.15, 0xb2a784);
  }
  const dirt = 0xad805e,
    net = 0x2f6a50,
    chalk = 0xfff5dc;
  const home = bank.offset(22, -41, 1.31);
  home.drum(14, 14, 0.018, 26, 0.12, dirt);
  home.drum(12.7, 12.7, 0.196, 2.53, 0.26, 0x976648);
  home.box(12.7, 12.7, 0.345, 0.29, 0.91, 0.052, chalk);
  for (const x of [0, 24]) for (const y of [0, 24]) home.box(x, y, 0.17, 0.84, 0.84, 0.11, chalk);
  home.box(47, 0, 0.114, 94, 0.229, 0.069, chalk);
  home.box(0, 47, 0.114, 0.229, 94, 0.069, chalk);
  for (const [x, y] of [
    [94, 0],
    [0, 94],
  ])
    home.drum(x, y, 4.33, 0.096, 8.69, 0xefb535);
  const stop = home.offset(-5.4, -5.4, 0, -Math.PI / 4);
  for (let x = -12; x <= 12; x += 3) stop.box(x, 0, 3.48, 0.18, 0.18, 7, net);
  for (let z = 0.42; z < 7.1; z += 0.83) stop.box(0, 0, z, 24, 0.089, 0.091, net);
  stop.box(0, 0, 0.59, 24.1, 0.28, 1.18, net);
  for (const side of [-1, 1]) {
    const bench = side < 0 ? home.offset(23, -10, 0) : home.offset(-10, 23, 0, Math.PI / 2);
    bench.box(0, 0, 2.73, 12, 3.34, 0.24, 0x326e96);
    bench.box(0, 0, 0.56, 10.8, 0.88, 0.19, 0xe4e6d2);
    for (const x of [-5, 0, 5]) bench.box(x, -0.56, 1.36, 0.16, 0.16, 2.72, net);
  }
  for (let i = 0; i < 14; i++) bank.tree(118 + (i % 3) * 3, i * 7 - 40, 1.06, 4.33 + (i % 4), 1);
}
