// Current desktop review points. Route ID, Driver %, Outside %, caption.
// Both look at the same outbound ride. Outside looks back down the line.
export const daytime = [
  [0, 65.3, 90, 'Kyoto Tower above the tiled roofs'],
  [1, 51, 53, 'Meeting an E233 over the Tama'],
  [2, 65.5, 78, 'The D51 display at the Omiya works'],
  [3, 63, 84.5, 'Chiba’s suspended railway above the sidings'],
  [4, 59, 80, 'Grapes and a brick cellar beyond the tunnel'],
  [5, 41, 58, 'The red bridge at Nebukawa'],
  [6, 60.75, 94, 'The airport approach'],
  [7, 51, 67, 'Fukaya’s brick arches'],
  [8, 25, 44, 'The two red domes at the Nasu dairy'],
  [9, 53, 62, 'Festival stalls along the Kitakami'],
  [10, 55.3, 64.5, 'A Komachi waits at Shidonai'],
  [11, 78, 87, 'An apple harvest below Hakkoda'],
  [12, 28, 32, 'Three rails under the Tsugaru Strait'],
  [13, 58.9, 80, 'Muroran furnaces through the tunnel mouth'],
  [14, 85.5, 95, 'The bears at Kitasaito Garden'],
  [15, 58.5, 91, 'The turbines beyond the hay bales'],
  [16, 27, 49, 'The twin towers at Tomamu'],
  [17, 40, 58, 'The ropeway between two portals'],
  [18, 14, 36, 'The brick arches of Usui Pass'],
  [19, 66, 83, 'The red stays over the Kurobe River'],
  [20, 63, 94, 'The drum gate at Kanazawa'],
  [21, 40, 59, 'Fukui’s dinosaurs'],
  [22, 42, 58, 'Lake Biwa and the fishing stakes'],
  [23, 62, 90, 'The black keep and moat at Matsumoto'],
  [24, 51, 64.5, 'The reversing local above the terraces'],
  [25, 16, 26, 'A post town before the Kiso gorge'],
  [26, 40, 53, 'Bentenjima on Lake Hamana'],
  [27, 36, 47, 'Snow-clearing jets at Sekigahara'],
  [28, 32, 47, 'Four tracks past the barrels at Yamazaki'],
  [29, 74, 86, 'Deer along the last curve into Nara'],
  [30, 25, 32, 'Vermilion gates below the trees'],
  [31, 27.5, 36, 'The airport express climbs away at Hineno'],
  [32, 41, 81.5, 'Kobe’s red tower and white sails'],
  [33, 18.5, 52, 'The green hall below Akashi Kaikyo Bridge'],
  [34, 22.5, 32.5, 'Fukuyama platform by the castle'],
  [35, 12, 27, 'The gate at Miyajima'],
  [36, 24.5, 40, 'The furnace and three white stoves at Yahata'],
  [37, 31, 57, 'The Chikugo lift bridge'],
  [38, 15, 22, 'The platform and park at Shin-Yatsushiro'],
  [39, 9, 37, 'Saga’s launch field and seasonal platform'],
  [40, 71, 80, 'Steam rising over the Beppu baths'],
  [41, 40, 57, 'The houses at Iwakuro on Seto Ohashi'],
  [42, 10, 16, 'A railcar turns at Tadotsu'],
  [43, 45, 54, 'The vine bridge across the gorge'],
  [44, 30, 43, 'The waterfall at the Ikura footbridge'],
  [45, 69.5, 82.5, 'Pink chairs over the Tottori dunes'],
  [46, 60, 66, 'The heart panels at Koi-Yamagata'],
  [47, 59.5, 60, 'Passing trains on Lake Hamana'],
  [48, 30, 47, 'The waterfall at the Shin-Kobe exit'],
  [49, 74, 90, 'Monorail over the Kokura approach'],
  [50, 37.25, 62, 'Cranes and timber sleepers in the marsh'],
];

// Driver looks ahead, Outside looks back. For the return trip photograph
// the same stretches in the opposite order from the new departure.
export function marker(id, view, reverse) {
  const [line, driver, outside] = daytime[id];
  if (line !== id || (view !== 1 && view !== 3)) throw Error('Invalid photograph on line ' + id);
  const percent = (view === 1) !== reverse ? driver : outside;
  return reverse ? 100 - percent : percent;
}
