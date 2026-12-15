// For the cab comparisons only. Distance in metres is measured from the
// boarding station. Last field selects the answer, 0 on the left, 1 on the right.
export const districts = [
  ['Spotting', 'Train spotting', [
    [20, 31, 426, 'Which train goes to Wakayama?', 1],
    [6, 24, 910, 'Which line runs past Narita Airport?', 0],
    [10, 12, 1250, 'Which train goes to Akita?', 0],
    [49, 0, 2035, 'Which train came from Tokyo?', 1],
    [34, 37, 700, 'Which train goes to Kumamoto?', 1],
  ]],
  ['Water', 'Across the water', [
    [22, 21, 894, 'Which line runs beside Lake Biwa?', 0],
    [1, 50, 640, 'Which train goes to Shibecha?', 1],
    [43, 42, 1008, 'Both left Takamatsu. Which train goes to Kochi?', 0],
    [27, 5, 887, 'Which train came from Yokohama?', 1],
    [38, 40, 1550, 'Which train goes to Kagoshima?', 0],
  ]],
  ['Harvest', 'Off to the country', [
    [8, 16, 749, 'Which train goes to Kushiro?', 1],
    [11, 9, 2110, 'Which train goes to Aomori?', 0],
    [14, 39, 231, 'Which train goes to Nagasaki?', 1],
    [4, 23, 1370, 'Which train goes to Matsumoto?', 1],
    [45, 46, 1613, 'Both go to Tottori. Which train left Yonago?', 0],
  ]],
  ['Towers', 'From the window', [
    [36, 32, 390, 'Which train goes to Kobe?', 1],
    [15, 13, 1755, 'Which train goes to Wakkanai?', 0],
    [7, 18, 1190, 'Which train goes to Nagano?', 1],
    [17, 19, 1152, 'Which train goes to Niigata?', 0],
    [25, 35, 432, 'Which train goes to Nagoya?', 0],
  ]],
];
