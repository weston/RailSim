# kaitrain2 frame times

[Compare the rides](RouteScenery.md) · [Original build](https://github.com/weston/kaitrain2/commit/e09a0ac02c66f29793bd81d4e28577715ee2af38) · [Scenery build](https://github.com/weston/kaitrain2/commit/c88a20c8cf7ad7959db932d10d191826996edb70)

Across all 51 short rides at 8×, the 95th percentile for frame intervals (p95) matched main at **16.7 ms on desktop and 18 ms on both emulated touch screens**. At scenery boundaries the WebKit p95 fell from 27 to 18 ms. One of 95,103 moving intervals on this branch exceeded 50 ms. It measured 54 ms on the first Tokyo → Osaka trip in phone-sized WebKit. The first ticket took longer to prepare on every viewport. The median time to prepare a ticket across the 51 rides fell on all three.

All times are milliseconds. Lower is faster. Frame intervals come from consecutive `requestAnimationFrame` timestamps. These describe the browser’s schedule and cannot show which frames reached a physical display. The 95th percentile is the interval at or below which 95% of the samples fell. “Over 50” counts intervals above 50.05 ms, allowing for rounding of three 60 Hz refreshes.

## Normal play through the UI

The stock [starter ride profile](../Web/ride-profile.mjs) departs Tokyo in an E233, changes camera through the game controls and finishes at Yokohama. It takes 240 frame intervals per section. The four camera columns give p95. Ready measures the time between clicking Drive and seeing the departure button. The last two columns cover all 960 samples in that run. These runs keep the game’s normal choice of weather.

| Viewport | Build | Ready (ms) | Cab | Fly | Outside | Arrival | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chrome • desktop | Main | 1420 | 16.8 | 16.8 | 16.7 | 16.8 | 16.8 | 0 |
| Chrome • desktop | Scenery | 1490 | 16.8 | 16.7 | 16.7 | 16.7 | 16.8 | 0 |
| WebKit • phone | Main | 1695 | 18.0 | 18.0 | 18.0 | 18.0 | 30.0 | 0 |
| WebKit • phone | Scenery | 2766 | 18.0 | 18.0 | 18.0 | 18.0 | 20.0 | 0 |

### Time to reach Go in a fresh browser

The [startup comparison](../Web/route-startup.mjs) repeated the same Drive to Go measurement with matching weather. Each pair used the same E233 ticket at rest in Tokyo, in a fresh browser for each build. The local server supplied the normal game files. The times include initial loading of the 3D scene. The Mac could reuse operating system and graphics caches across runs.

Each viewport had four pairs per sky, twice with main first and twice with scenery first. The table shows **main → scenery** in ms for all 24 pairs. The final column gives the median of the differences within pairs. A positive value means a longer wait on the scenery branch.

| Viewport | Fastest | Median | Slowest | Median change |
| --- | --- | --- | --- | --- |
| Chrome • desktop | 1390 → 1458 | 1408 → 1493 | 1426 → 1508 | +84.5 |
| WebKit • phone | 1244 → 1277 | 1271.5 → 1307 | 2735 → 3245 | +38 |
| WebKit • tablet | 1195 → 1226 | 1283.5 → 1309 | 2760 → 3237 | +27 |

Median waits by sky, in the same order.

| Sky | Chrome • desktop | WebKit • phone | WebKit • tablet |
| --- | --- | --- | --- |
| Sunny | 1422 → 1489.5 | 1266.5 → 1290 | 1251 → 1320.5 |
| Sunset | 1407 → 1497 | 1272 → 1750 | 1276 → 1299 |
| Night | 1412 → 1497.5 | 1260.5 → 1300 | 2731.5 → 2013 |
| Rain | 1408.5 → 1491 | 1280 → 1320.5 | 1983 → 1313 |
| Fog | 1403.5 → 1478 | 1263.5 → 1312 | 1280 → 1305.5 |
| Snow | 1412.5 → 1494 | 1292 → 1336.5 | 2012 → 1303.5 |

### A continuous ride to Osaka

A separate phone-sized WebKit pass followed the entire run from 4% to the approach to Osaka at normal speed. It used the same E233, clear daylight and Driver camera as the accelerated pass. The first two rows used the real menus. A fresh browser loaded a ticket saved at 4% with the train already at cruising speed and the Go button visible. The test tapped Drive and Go, then measured frame intervals until the progress bar reached 99.5%. The last rows repeated the route without the HUD in the controlled profile with `SCALE=1 ROUTES=0` and continued to within two metres of the end.

| Run | Build | Frames | p95 | p99 | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- |
| Game controls | Main | 5,733 | 18 | 19 | 28 | 0 |
| Game controls | Scenery | 5,725 | 18 | 19 | 20 | 0 |
| Controlled profile | Main | 5,988 | 18 | 19 | 57 | 1 |
| Controlled profile | Scenery | 5,988 | 18 | 19 | 36 | 0 |

## All 51 short rides in clear daylight

The [route profile](../Web/route-perf.mjs) holds the train, weather, camera, length and rendering settings constant within each pair. It uses a temporary save, preloads the game’s resources, boards each outbound E233 at 4% with cruising speed restored and warms up for 12 frames. Driver runs to within two metres of the end. Each animation frame advances one 1/60 s simulation step at 8×, which forces scenery to load more frequently. The browser still schedules each animation frame in real time. This run omits the menus and HUD.

The table pools all measured intervals. Boundary p95 uses the 679 frames that crossed a 160 m scenery boundary. Submit uses `performance.now()` to measure simulation, scene update and WebGL submission on the main thread. A long submission can delay the next callback even when the browser assigns it a regular frame timestamp. Draw counts include every renderer pass in the sampled frame. Live buffer counts include instanced meshes.

| Viewport | Build | Frames | Median | p95 | p99 | Max | Over 50 | Boundary p95 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chrome • desktop | Main | 31,701 | 16.7 | 16.7 | 16.8 | 50.0 | 0 | 16.8 |
| Chrome • desktop | Scenery | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.8 |
| WebKit • phone | Main | 31,701 | 17.0 | 18.0 | 21.0 | 122.0 | 2 | 27.0 |
| WebKit • phone | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 54.0 | 1 | 18.0 |
| WebKit • tablet | Main | 31,701 | 17.0 | 18.0 | 22.0 | 125.0 | 1 | 27.0 |
| WebKit • tablet | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 39.0 | 0 | 18.0 |

| Viewport | Build | Drawing buffer | Submit p95 | Submit max | Median draw calls | Median triangles | Peak GL buffers |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chrome • desktop | Main | 2560 × 1440 | 5.7 | 52.9 | 284 | 1,664,316 | 936 |
| Chrome • desktop | Scenery | 2560 × 1440 | 5.1 | 19.4 | 283 | 1,352,032 | 1,071 |
| WebKit • phone | Main | 390 × 844 | 10.0 | 97.0 | 144 | 644,452 | 776 |
| WebKit • phone | Scenery | 390 × 844 | 10.0 | 36.0 | 145 | 452,010 | 898 |
| WebKit • tablet | Main | 1024 × 768 | 6.0 | 102.0 | 148 | 648,928 | 780 |
| WebKit • tablet | Scenery | 1024 × 768 | 6.0 | 34.0 | 149 | 452,560 | 904 |

### Boarding a short ride

Board measures the time to load the ticket and submit the first frame after common resources are ready. It excludes the download and menus. Median boarding times fell across the 51 lines. Preparing larger scenes and approaching trains made the slowest tickets take longer. Tokyo → Osaka always ran first in a new browser and took the longest in each run.

| Viewport | Build | Median board | Board p95 | First ticket |
| --- | --- | --- | --- | --- |
| Chrome • desktop | Main | 174 | 193 | 307 |
| Chrome • desktop | Scenery | 135 | 171 | 418 |
| WebKit • phone | Main | 203 | 213 | 342 |
| WebKit • phone | Scenery | 175 | 311 | 816 |
| WebKit • tablet | Main | 204 | 231 | 338 |
| WebKit • tablet | Scenery | 179 | 245 | 557 |

### The 13 passing services

A long frame could arrive as the first train on the adjacent track came into view. Three successive measurements show where that work moved.

1. [On demand](https://github.com/weston/kaitrain2/commit/9006f7bb0d0c87a5b5bf72954b54692b4dad96e4) prepared the paint as a distant train came out of the fog.
2. [At boarding](https://github.com/weston/kaitrain2/commit/7d19f7d5df858160a865ee7394c9825d918868eb) compiled the paint before the player set off. Leaving each ride also discarded those programs.
3. [Reused](https://github.com/weston/kaitrain2/commit/c88a20c8cf7ad7959db932d10d191826996edb70) keeps the paint and instanced materials for the fixed passing services between rides. Colored panels use one shader with separate color and surface values.

Each cell follows **on demand → at boarding → reused**. Each run covers the same 13 E233 trips, with 8,009 intervals while moving. Peak is the longest moving interval. First draw measures boarding in an already prepared scene. These figures come from whole builds, so other scenery changes and variations between runs can affect the comparison.

| Viewport | Peak | Intervals over 50 | Median first draw |
| --- | --- | --- | --- |
| Chrome • desktop | 133.4 → 16.8 → 16.8 | 10 → 0 → 0 | 160 → 184 → 163 |
| WebKit • phone | 223.0 → 54.0 → 54.0 | 14 → 1 → 1 | 222 → 482 → 237 |
| WebKit • tablet | 222.0 → 33.0 → 34.0 | 13 → 0 → 0 | 215 → 291 → 216 |

## From a standing start at Kushiro

The original phone run revealed a pause on the way out of Kushiro. The short ride now prepares the winter reeds and alders at boarding. This also covers the N700S, whose first open marsh lies beyond the initial set of visible cells.

Each row summarizes three fresh WebKit sessions in portrait. The E233 drives 344 frames and the N700S drives 275, roughly 950 m after departure in each case. Board and Moving p95 give the medians of those three measurements. Peak lists the longest interval during motion in each run, in order. The rightmost column lists the median of those peaks.

| Train | Build | Board | Moving p95 | Peak in each run | Median peak |
| --- | --- | --- | --- | --- | --- |
| E233 | Main | 320 | 18 | 148, 150, 153 | 150 |
| E233 | Scenery | 481 | 18 | 19, 19, 19 | 19 |
| N700S | Main | 370 | 18 | 141, 152, 144 | 144 |
| N700S | Scenery | 515 | 18 | 34, 33, 33 | 33 |

## Frame times by route

Each cell gives the 95th percentile in milliseconds, main → scenery. Open a route to see its Driver and Outside comparisons. The [full results as CSV](RouteTimings.csv) include the median, p95, p99, maximum, intervals over 50 ms and boundary measurements for each ride.

| ID | Short ride | Chrome • desktop | WebKit • phone | WebKit • tablet |
| --- | --- | --- | --- | --- |
| 00 | [Tokyo → Osaka](Captures/Routes/00.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 01 | [Tokyo → Yokohama](Captures/Routes/01.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 02 | [Tokyo → Omiya](Captures/Routes/02.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 03 | [Tokyo → Chiba](Captures/Routes/03.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 19.0 → 18.0 |
| 04 | [Tokyo → Kofu](Captures/Routes/04.webp) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 05 | [Yokohama → Shizuoka](Captures/Routes/05.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 06 | [Chiba → Narita](Captures/Routes/06.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 07 | [Omiya → Takasaki](Captures/Routes/07.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 08 | [Omiya → Sendai](Captures/Routes/08.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 09 | [Sendai → Morioka](Captures/Routes/09.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 10 | [Morioka → Akita](Captures/Routes/10.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 11 | [Morioka → Aomori](Captures/Routes/11.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 12 | [Aomori → Hakodate](Captures/Routes/12.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 13 | [Hakodate → Sapporo](Captures/Routes/13.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 14 | [Sapporo → Asahikawa](Captures/Routes/14.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 15 | [Asahikawa → Wakkanai](Captures/Routes/15.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 19.0 → 18.0 |
| 16 | [Sapporo → Kushiro](Captures/Routes/16.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 17 | [Takasaki → Niigata](Captures/Routes/17.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 18 | [Takasaki → Nagano](Captures/Routes/18.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 19 | [Nagano → Toyama](Captures/Routes/19.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 20 | [Toyama → Kanazawa](Captures/Routes/20.webp) | 16.8 → 16.7 | 19.0 → 18.0 | 18.0 → 18.0 |
| 21 | [Kanazawa → Tsuruga](Captures/Routes/21.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 19.0 → 18.0 |
| 22 | [Tsuruga → Kyoto](Captures/Routes/22.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 23 | [Kofu → Matsumoto](Captures/Routes/23.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 19.0 → 18.0 |
| 24 | [Matsumoto → Nagano](Captures/Routes/24.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 25 | [Matsumoto → Nagoya](Captures/Routes/25.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 26 | [Shizuoka → Nagoya](Captures/Routes/26.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 27 | [Nagoya → Kyoto](Captures/Routes/27.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 28 | [Kyoto → Osaka](Captures/Routes/28.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 29 | [Osaka → Nara](Captures/Routes/29.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 30 | [Kyoto → Nara](Captures/Routes/30.webp) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 31 | [Osaka → Wakayama](Captures/Routes/31.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 19.0 → 18.0 |
| 32 | [Osaka → Kobe](Captures/Routes/32.webp) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 33 | [Kobe → Okayama](Captures/Routes/33.webp) | 16.7 → 16.8 | 19.0 → 18.0 | 18.0 → 18.0 |
| 34 | [Okayama → Hiroshima](Captures/Routes/34.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 35 | [Hiroshima → Kokura](Captures/Routes/35.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 19.0 → 18.0 |
| 36 | [Kokura → Hakata](Captures/Routes/36.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 19.0 → 18.0 |
| 37 | [Hakata → Kumamoto](Captures/Routes/37.webp) | 16.7 → 16.7 | 19.0 → 18.0 | 18.0 → 18.0 |
| 38 | [Kumamoto → Kagoshima](Captures/Routes/38.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 39 | [Hakata → Nagasaki](Captures/Routes/39.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 40 | [Kokura → Beppu](Captures/Routes/40.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 41 | [Okayama → Takamatsu](Captures/Routes/41.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 42 | [Takamatsu → Matsuyama](Captures/Routes/42.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 43 | [Takamatsu → Kochi](Captures/Routes/43.webp) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 44 | [Okayama → Yonago](Captures/Routes/44.webp) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 45 | [Yonago → Tottori](Captures/Routes/45.webp) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 46 | [Kyoto → Tottori](Captures/Routes/46.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 47 | [Tokyo → Nagoya](Captures/Routes/47.webp) | 16.7 → 16.7 | 19.0 → 18.0 | 18.0 → 18.0 |
| 48 | [Osaka → Okayama](Captures/Routes/48.webp) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 49 | [Hiroshima → Hakata](Captures/Routes/49.webp) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 50 | [Kushiro → Shibecha](Captures/Routes/50.webp) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |

## Hardware and checks

One Apple M4 Mac with 16 GB RAM and macOS 27.2 ran one profiling browser at a time. Chrome 158.0.8127.108 used a 2560 × 1440 viewport. Playwright WebKit 26.0 emulated a 390 × 844 touch phone at device scale 3 and a 1024 × 768 touch tablet at scale 2. The game can limit the drawing buffer on mobile. Actual iPhone and iPad timing, memory pressure and thermals still need device measurements.

- The native tests check the two deck widths, wire attachments, station extents, grade transitions and river joins. They also compare every vertex and normal of a tea hedge with the original triangle sequence. The browser bridge uses 16-bit indices for short scenery meshes that fit. The route test compares the triangle order with the 32-bit version. The browser check verifies that each approaching train’s paint shaders were prepared at boarding. It checks that they stay available after leaving the train so that the next ride can reuse them. The cache holds the fixed colors of passing services. On the phone pass in clear daylight the first two lines prepared six distance shaders in total. The other 24 approaches reused them. Each train’s geometry and instance buffers are still released.
- The [passing train test](../Web/route-passing-checks.mjs) compares each scene with and without the approaching train. A second rendering of the unchanged scene acts as a control. All 936 views passed across the three viewports, six skies, Driver and Outside and both directions on all 13 lines. To count, a pixel must remain stable between the two control frames and change by more than 16 levels in at least one channel when the train is removed. The smallest effect in Driver was 838 pixels in fog on the tablet. [The phone gallery](Captures/Routes/Driver-Passing.webp) shows both approaches in clear daylight. It uses an earlier picture on bends to leave room around the nose of the train. The test distance stays fixed.
- As a control, the [previous meeting points](https://github.com/weston/kaitrain2/commit/1ddf277db2f4087040c889175322802f4c6aa029) put two of the approaching trains completely outside the portrait view 45 m before meeting. Removing them changed zero pixels in each case. After moving the encounters along the same curves, a clear-day check at that distance found 3,765 changed pixels heading into Asahikawa and 3,583 heading back to Takamatsu.
- The ticket checks covered 51 lines both ways, 782 route and length combinations in the current fleet and 2,585 including saved lengths. The exhaustive run checked 209,076 streamed cells and 33,248,058 instances. It also checked the full-length surveys.
- The [browser stream check](../Web/route-stream-checks.mjs) follows the moving train in both directions on every line. At every boundary on desktop it also compares 1056 × 594 Driver and Outside frames with the train 0.2 mm on either side. It compares the middle boundary of each ride on the two touch viewports. Pixels count as changed if a color channel differs by more than 32 on a 0–255 scale.
- Repeatedly leaving a ride with the next cell half built and fully built tests disposal across both stages. The last column gives the live GL buffer count after each pair of cancellations.

| Browser | Moving boundary crossings | Image pairs | Largest changed area | Location of largest change | GL buffers on release |
| --- | --- | --- | --- | --- | --- |
| Chrome desktop | 1,358 | 2,716 | 0.3753% | 49 return, 800 m, Outside | 262, 262, 262 |
| WebKit phone | 1,358 | 204 | 0.2330% | 02 outbound, 800 m, Driver | 180, 180, 180 |
| WebKit tablet | 1,358 | 204 | 0.1503% | 28 return, 800 m, Outside | 184, 184, 184 |

### Memory used by geometry

A buffer count treats one short list of positions the same as an entire building. The [storage check](../Web/route-buffer-checks.mjs) also measures the bytes requested for vertex and index buffers, including instance data. It begins after the common scene preload. It accounts for changes in size and deletion. Textures, render targets, driver memory and CPU allocations fall outside this measurement.

This separate run covers all 102 directions. It updates the simulation every step and draws every tenth step, each boundary and both ends. Outbound uses Driver and return uses Outside. The table gives the median and largest peak across those rides in MiB. The final column shows what remained after repeatedly alternating Tokyo → Yokohama and Tokyo → Chiba, then leaving the train. That includes the shared scenery and the player's reusable train.

| Browser | Build | Median peak | Largest peak | Line | After each round |
| --- | --- | --- | --- | --- | --- |
| Chrome • desktop | Main | 84.39 | 103.88 | Asahikawa → Wakkanai | 23.39, 23.39, 23.39 |
| Chrome • desktop | Scenery | 47.86 | 65.99 | Tokyo → Yokohama | 23.67, 23.67, 23.67 |
| WebKit • phone | Main | 65.85 | 82.50 | Asahikawa → Wakkanai | 13.47, 13.47, 13.47 |
| WebKit • phone | Scenery | 34.61 | 47.31 | Nagoya → Kyoto | 13.75, 13.75, 13.75 |
| WebKit • tablet | Main | 65.85 | 82.51 | Asahikawa → Wakkanai | 13.48, 13.48, 13.48 |
| WebKit • tablet | Scenery | 34.62 | 47.33 | Nagoya → Kyoto | 13.76, 13.76, 13.76 |

### Keeping the view steady

The [horizon test](../Web/background-test.mjs) holds the camera still while the train crosses a 160 m boundary, then moves the camera to check parallax. It also puts an opaque wall beyond the fog and turns the sky through a full cycle. Chrome and WebKit both passed with standard and reduced detail. Moving the camera changed the view as expected. With the camera fixed, none of the coordinate changes, the distant wall or the completed sky rotation changed any pixel by more than eight levels in a channel.

### Full-length trips and existing saves

The [full-length check](../Web/route-full-checks.mjs) compared 944 pairs of Driver and Outside frames from main and the scenery build. It covered all 51 lines in both directions, with extra views near Fuji, the Seto bridges and the Senmo wetlands. It also boarded a short ride before selected full-length trips to catch scenery left over from the earlier route. The largest difference was on the return from Takamatsu at 42% in Driver. In that frame, 304 of 921,600 pixels (0.033%) changed by more than 32 in at least one channel.

The [standalone check](../Web/route-offline-checks.mjs) made 102 offline starts in each browser using saves from main. Across these trips it cycled through all 48 trains, all six skies and both directions of every route. After each train moved and saved, the game on main could restore the new position. There were no HTTP requests. The separate PWA test also exercised the precached game with its server stopped.

## Repeat the measurements

Build both commits with `Scripts/web.sh build` in separate checkouts. Run `VIEW=rides Scripts/web.sh profile` and `TOUCH=1 BROWSER=webkit VIEW=rides Scripts/web.sh profile` in each checkout. Run the following from this branch, with `BuildLocal/Before` set to a copy of the original checkout’s staged `BuildLocal/Web`. Run the profiles sequentially. The [other tests and capture commands](RouteScenery.md#reproduce-the-checks-and-images) include the stream checks.

```sh
source BuildLocal/emsdk/emsdk_env.sh
export PLAYWRIGHT_BROWSERS_PATH="$PWD/BuildLocal/playwright"
for device in desktop phone ipad
do
  browser=webkit
  if [ "$device" = desktop ]
  then
    browser=chromium
  fi
  for build in Before Web
  do
    REPORT="BuildLocal/$device-$build.json" BUILD="BuildLocal/$build" \
      BROWSER="$browser" DEVICE="$device" node Web/route-perf.mjs
    REPORT="BuildLocal/$device-$build-buffers.json" BUILD="BuildLocal/$build" \
      BROWSER="$browser" DEVICE="$device" node Web/route-buffer-checks.mjs
  done
done

# Supply the entire main checkout, including its server and staged build.
for device in phone ipad desktop
do
  BEFORE_ROOT=/path/to/main DEVICE="$device" REPORT="BuildLocal/startup-$device.json" \
    node Web/route-startup.mjs
done

# Repeat for three fresh launches of each build at Kushiro.
for build in Before Web
do
  for train in E233 N700S
  do
    frames=344
    if [ "$train" = N700S ]
    then
      frames=275
    fi
    for take in 1 2 3
    do
      REPORT="BuildLocal/kushiro-$train-$build-$take.json" BUILD="BuildLocal/$build" \
        BROWSER=webkit DEVICE=phone ROUTES=50 FROM=0 TRAIN="$train" FRAMES="$frames" \
        node Web/route-perf.mjs
    done
  done
done
```
