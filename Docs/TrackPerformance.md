# Frame times on the 54-train builds

[Ride checklist](TrackChecklist.md) · [Why the tracks change shape](TrackScenery.md) · [54 trains · 306 measurements](TrackTimings.csv) · [First scenery pass](RoutePerformance.md)

On both builds, 95% of frames across the 51 short rides took at most 16.7 ms on desktop and 18 ms on the phone and tablet layouts at 8× speed. On the scenery build one of 95,103 intervals took more than 50 ms. It was 55 ms on Tokyo → Nagoya. The [five regular-speed rides](#five-rides-at-normal-speed) supplied 16,200 intervals on the scenery build. All were under 50 ms.

The comparison is between [main at 0908fc7](https://github.com/weston/kaitrain2/commit/0908fc7528f6172e95d69a7da901d4dc4e6f9fc6) and [scenery at 52d5d5d](https://github.com/weston/kaitrain2/commit/52d5d5d90b91e5e0808db500ce2ce46efed3d4fb). Both include the first scenery pass, all 54 trains through the six-car Kamome, the N700S windscreen and the same change to track interpolation on five-metre samples. The first 500 [comparisons](TrackChecklist.md) use this pair of builds.

I measured the game on an Apple M4 Mac mini with 16 GB of memory running macOS 27.2. Chromium 159.0.8154.59 used a 2560 × 1440 desktop window. WebKit 26.0 used touch emulation at 390 × 844 and 1024 × 768. **These measurements cover the Mac. They cannot establish frame times on a physical iPhone or iPad.**

The tables give frame intervals in milliseconds. An arrow runs from main to scenery. Frame intervals come from consecutive `requestAnimationFrame` timestamps. The 95th percentile (p95) means 95% of samples took that long or less. A 60 Hz display normally schedules a frame every 16.7 ms. The last column in the first table counts intervals longer than 50.05 ms to allow for rounding.

## Tokyo to Yokohama through the game controls

The [regular ride profile](../Web/ride-profile.mjs) starts the game, selects Drive, waits for Go and runs to the arrival screen. Ready measures the wait between those two buttons. The next four columns give p95 over 240 intervals per section, starting in Driver, switching to Fly, looking back from Outside on the bridge and returning to Driver for the approach. The game picks its own weather for this test. The controlled comparisons below hold the weather fixed.

| Viewport | Build | Ready | Cab | Fly | Outside | Arrival | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 1565 | 16.8 | 16.7 | 16.7 | 16.7 | 16.8 | 0 |
| Chromium · desktop | Scenery | 1596 | 16.8 | 16.8 | 16.7 | 16.8 | 16.8 | 0 |
| WebKit · phone | Main | 2485 | 18.0 | 18.0 | 18.0 | 18.0 | 23.0 | 0 |
| WebKit · phone | Scenery | 2906 | 18.0 | 18.0 | 18.0 | 18.0 | 22.0 | 0 |

## Five rides at normal speed

The five scene comparisons use the [same profiler](../Web/route-perf.mjs) with the E233 in clear daylight and the HUD hidden. Each row starts at the percentage of the actual ride shown below. Driver covers 12 seconds of travel and Outside covers six, one sixtieth of a second per frame. These are **p95 frame intervals**. Each pair used a fresh browser for each build. Both versions reached the same end position in every row. The test ran without recording video.

| Ride | Camera | Start | Desktop | Phone | Tablet |
| --- | --- | --- | --- | --- | --- |
| Tokyo → Yokohama | Driver | 33% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Yokohama | Outside | 49% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Driver | 55% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Outside | 78% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Driver | 51.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 17.0 |
| Tokyo → Kofu | Outside | 76% | 33.3 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Driver | 28.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Outside | 51.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 17.0 |
| Kushiro → Shibecha | Driver | 30.4% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 17.0 |
| Kushiro → Shibecha | Outside | 58.25% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |

Each viewport supplied 5,400 intervals per build. On scenery none of the 16,200 intervals exceeded 50 ms. The longest was 16.8 ms on desktop, 37 ms on phone and 41 ms on tablet. On main I measured 54 ms once on the tablet approaching Seto Ohashi. The largest difference in p95 was the Outside view on Tokyo → Kofu, 33.3 → 16.7 ms in Chromium. The trials cover the same place and time, but a single pair cannot tell us whether that difference will repeat.

## All 51 short rides in daylight

The [streaming profile](../Web/route-perf.mjs) rides each route once in the outbound direction with the HUD hidden. A temporary E233 ticket starts at 4% at cruising speed. After 12 warm-up frames, every browser callback advances the simulation by a 1/60 s step at 8× speed. Sampling stops within two metres of the destination. This stresses scenery loading. The normal-speed run above is closer to what a player sees.

The first table pools all 31,701 intervals per build and viewport. Boundary timings use the 679 of those intervals when the train crossed the edge of a 160 m cell. Each pair covers the same distances with the same number of frames and the same drawing buffer.

| Viewport | Build | Frames | Median | p95 | p99 | Max | Over 50 | Boundary p95 | Boundary max |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.7 | 16.8 |
| Chromium · desktop | Scenery | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.8 | 16.8 |
| WebKit · phone | Main | 31,701 | 17.0 | 18.0 | 19.0 | 116.0 | 3 | 18.0 | 24.0 |
| WebKit · phone | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 33.0 | 0 | 18.0 | 25.0 |
| WebKit · tablet | Main | 31,701 | 17.0 | 18.0 | 19.0 | 105.0 | 11 | 18.0 | 105.0 |
| WebKit · tablet | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 55.0 | 1 | 18.0 | 27.0 |

The single 55 ms interval on the revised tablet run was away from a cell boundary. The slowest boundary on that run was 27 ms. Main had three intervals above 50 ms on the phone and eleven on the tablet. The longest of those, 116 ms on Osaka → Nara, was also away from a boundary. Each of these is a single run. A long interval can include time spent outside the game.

### Work per frame

Submit includes simulation, scene update and WebGL submission on the main thread, measured with `performance.now()`. It excludes waiting for the next frame. Calls and triangles count all rendering passes, including reflections. Peak buffers counts live WebGL buffers. The separate storage test below measures their size.

| Viewport | Build | Drawing buffer | Submit p95 | Submit max | Median calls | Median triangles | Peak buffers |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 2560 × 1440 | 3.3 | 15.4 | 262 | 1,585,526 | 1,019 |
| Chromium · desktop | Scenery | 2560 × 1440 | 5.4 | 20.5 | 260 | 1,561,200 | 1,090 |
| WebKit · phone | Main | 390 × 844 | 4.0 | 16.0 | 144 | 543,642 | 865 |
| WebKit · phone | Scenery | 390 × 844 | 4.0 | 20.0 | 144 | 545,258 | 938 |
| WebKit · tablet | Main | 1024 × 768 | 4.0 | 22.0 | 146 | 544,216 | 873 |
| WebKit · tablet | Scenery | 1024 × 768 | 5.0 | 28.0 | 147 | 545,364 | 940 |

### Boarding and first load

Within the profile above, boarding runs from selecting the ticket through submitting the first stationary frame. The common art is already loaded. The first ride is Tokyo → Osaka. Subsequent rides can reuse shaders.

| Viewport | Build | Median board | Board p95 | First ticket | Max |
| --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 153 | 201 | 537 | 537 |
| Chromium · desktop | Scenery | 153 | 196 | 481 | 481 |
| WebKit · phone | Main | 213 | 319 | 649 | 649 |
| WebKit · phone | Scenery | 211 | 296 | 711 | 711 |
| WebKit · tablet | Main | 213 | 317 | 665 | 665 |
| WebKit · tablet | Scenery | 214 | 448 | 686 | 686 |

The [fresh browser comparison](../Web/route-startup.mjs) measures Drive to Go including the first load of the 3D scene. It uses the same starter ticket for both games and a local server. For each sky, two pairs ran main first and two ran scenery first. The change column takes the median of the 24 differences within pairs.

| Viewport | Fastest | Median | Slowest | Median paired change |
| --- | --- | --- | --- | --- |
| Chromium · desktop | 1459 → 1460 | 1527 → 1499 | 1589 → 1598 | -6.5 |
| WebKit · phone | 1390 → 1405 | 1443 → 1464.5 | 3356 → 3351 | +26.5 |
| WebKit · tablet | 1358 → 1397 | 1451.5 → 1445 | 3346 → 3339 | -17 |

| Sky | Chromium · desktop | WebKit · phone | WebKit · tablet |
| --- | --- | --- | --- |
| Sunny | 1522 → 1517.5 | 1448.5 → 1454.5 | 1484 → 1460.5 |
| Sunset | 1527.5 → 1486 | 1418 → 1492 | 1442 → 1454.5 |
| Night | 1527 → 1500.5 | 2053.5 → 1449 | 1453.5 → 1434 |
| Rain | 1515.5 → 1494.5 | 1424 → 1480 | 1447 → 1501 |
| Fog | 1520.5 → 1487 | 1674 → 1481.5 | 1438.5 → 1432.5 |
| Snow | 1521 → 1588 | 1495 → 1433 | 2298 → 1460 |

The phone took 421 ms longer to reach Go in the single regular ride at the top. The median of the paired differences over 24 fresh starts was +26.5 ms on the phone. Both WebKit builds had starts over three seconds. Within the 51-ride test, the median time to board differed by at most 2 ms. The tablet’s p95 rose from 317 to 448 ms, so some rides took noticeably longer to board.

### Geometry storage

The [buffer check](../Web/route-buffer-checks.mjs) measures vertex, index and instance buffer allocations after the common preload. It subtracts deleted buffers. Driver covers the 51 outbound runs and Outside covers the returns. The game advances on each step and draws every tenth step, at each boundary and at the ends. The release column is the storage still in use after six more alternating Tokyo → Yokohama and Tokyo → Chiba rides. Both the bytes and buffer count were stable over the final two Chiba releases. This excludes textures, render targets and driver overhead.

| Viewport | Build | Median peak (MiB) | Highest peak (MiB) | Largest ride | After release (MiB) | Buffers left |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 60.81 | 79.85 | Osaka → Tokyo | 30.78 | 360 |
| Chromium · desktop | Scenery | 61.49 | 79.15 | Osaka → Tokyo | 30.97 | 400 |
| WebKit · phone | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.27 | 296 |
| WebKit · phone | Scenery | 49.22 | 65.19 | Kyoto → Nagoya | 15.47 | 336 |
| WebKit · tablet | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · tablet | Scenery | 49.22 | 65.19 | Kyoto → Nagoya | 15.47 | 338 |

The revised scenery retained 40 extra buffers on each layout. Together they occupied 205,274 bytes (0.196 MiB). The game reuses shared meshes for sleepers, fasteners and road vehicles and releases the per-cell placements when those cells leave the stream.

### Three trips around the network

I repeated the storage test with the full list of 51 lines three times in the same browser. Each pass covered the same 102 journeys. Loading a passing service or a different track bed for the first time can leave reusable buffers available on later rides. The last two columns measure what was still allocated after leaving the final Shibecha → Kushiro train. The previous table ends on Tokyo → Chiba.

| Viewport | Build | First pass peak (MiB) | Later peak (MiB) | Largest later ride | After each pass (MiB) | After each pass (buffers) |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 79.85 | 80.78 | Osaka → Tokyo | 40.06 | 479 |
| Chromium · desktop | Scenery | 79.15 | 80.25 | Osaka → Tokyo | 40.26 | 519 |
| WebKit · phone | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · phone | Scenery | 65.19 | 66.06 | Kyoto → Nagoya | 35.75 | 515 |
| WebKit · tablet | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · tablet | Scenery | 65.19 | 66.06 | Kyoto → Nagoya | 35.75 | 515 |

Both builds returned to the same byte and buffer counts at the end of all three passes on each layout. For the second and third passes, every one of the 102 individual journeys also ended with exactly the same counts. The largest change in peak storage between those two passes was a decrease of 2,888 bytes on the phone. The desktop and tablet peaks matched on each journey.

## What the camera sees

- The [landmark check](../Web/route-sight-checks.mjs) renders the cab twice at rest, then repeats with the landmark removed. A pixel counts if it changes by more than 22 in one colour channel and stays within eight in the control. Each view needs more than 0.05% of the frame, more than twice the control noise and at least 0.03% inside the central 90% of the screen width. The two minimum columns report the smallest interior count in each group of 102 views. The [first 500 pairs of HUD-free images](TrackChecklist.md) show how the scene reads from the cab and from Outside. No children took part in these tests.
- The [lighting check](../Web/route-light-checks.mjs) tests both directions in daylight and after dark. The [tunnel check](../Web/route-bore-checks.mjs) looks into Seikan from both ends, including the longer E5 approach. It also checks the Shin-Kobe reveal in portrait. The extra landscape layout uses 844 × 390 WebKit.
- The [13 approaching trains](../Web/route-passing-checks.mjs) were visible from both cameras in both directions in all six skies on desktop and phone. The waiting Komachi at Shidonai is part of the landmark check.

| Viewport | E233 minimum pixels | E5 minimum pixels | Day and night views | Tunnel views |
| --- | --- | --- | --- | --- |
| Chromium · desktop | 546 | 618 | 88 | 42 |
| WebKit · phone | 770 | 545 | 88 | 47 |
| WebKit · landscape | 218 | 237 | 88 | 42 |
| WebKit · tablet | 631 | 458 | 88 | 42 |

At Seikan the new E5 cab revealed sky through its side window above the trees. The original full-frame check counted that sky as a hole in the tunnel. The approach test now projects the entire first 160 m of concrete lining, including the opening. The interior check still measures the whole frame. To verify the test, I put just [the old tunnel code](https://github.com/weston/kaitrain2/blob/d9026708b3e33e76f4a6173a7679620dc57d09e4/Web/route-bore.js) back in the same staged build. All 24 approaches failed, with 315 to 823 sky pixels. The current code measured 0 to 8. The thresholds and camera positions stayed the same.

The [sightlines for the 54-train build](https://github.com/weston/kaitrain2/blob/110ed664cfb83678a3071c6a91c1818b0c03cef2/Docs/TrackSightlines.csv) give the landmark and how far along the ticket to look for it. I checked each approach at 20 m intervals in desktop Chromium and portrait WebKit. The E233 used 912 positions per layout. The E5, H5, N700S and Kamome each used 918. Across all 9,168 samples, every approach had a stretch of five or more consecutive views with the landmark visible, spanning at least 80 m. The centre position had to belong to that run. The test looked up to 80 m to either side, so a 160 m result can extend beyond the measured stretch.

Three runs were too short through the revised E5 windscreen. I checked the same landmarks at the same positions before and after the changes to the orchard, tower and waterfall. [Compare the three views](Captures/Track/E5-Windscreen.webp). In the table, zero means there was no qualifying stretch that included the chosen position. The first column uses the [earlier scenery with the new E5 cab](https://github.com/weston/kaitrain2/commit/c94189e169b189625cca44fc27422a103da375cc).

| Ride in the E5 | Earlier desktop | Desktop | Phone |
| --- | ---: | ---: | ---: |
| Aomori → Morioka, apple harvest | 0 m | 140 m | 120 m |
| Kobe → Okayama, Akashi Kaikyo Bridge | 40 m | 120 m | 160 m |
| Yonago → Okayama, Ikura falls | 0 m | 160 m | 100 m |

In the Kushiro marshes, the [moving test](../Web/route-flight-checks.mjs) sampled the approaching cranes 20 times per second. Each sample compares the moving cab with the same frame and just the flying birds hidden. From the first qualifying sample to the last in the longest uninterrupted run, the result was 0.70 → 1.85 seconds towards Shibecha and 0.50 → 1.75 seconds towards Kushiro in Chromium. The revised game gave 2.20 and 2.25 seconds in phone WebKit. [Compare six frames from the moving train](Captures/Track/Cranes.webp).

### Motion and streaming

The [streaming check](../Web/route-stream-checks.mjs) drives both ways and verifies the next scenery is ready and old geometry is released. It then compares the same camera 0.2 mm before and after each cell boundary. The table counts both Driver and Outside and gives the largest fraction of pixels changing by more than 32 in any colour channel. A pair fails if a change covers 1% of the image or 96 pixels in any 12 × 12 square. The second test catches small, dense flashes such as a shop sign changing colour for one frame. Desktop uses 1056 × 594 for this pass.

The same test holds time still and compares the world coordinates of every car in front of the camera within 650 m on desktop and 500 m on phone. It checks from both frames so it catches appearances and disappearances. Each position must match to within 2 mm. The test also boards the Tama service three times to check that it reuses its paint shaders without accumulating extra materials.

The [Outside depth sweep](../Web/route-depth-checks.mjs) checks the space between 0.035 and 0.35 m in front of the camera at the listed poses. It draws that slice at 64 × 36 with the game’s vertex shaders so trees stay in their actual positions on the slopes. A control at 32 m must detect geometry on each departure. The narrow slice checks for surfaces that the short ride’s near plane could hide. None of these samples contained a clipped surface.

The [cab check](../Web/route-cab-checks.mjs) draws the train and compares every triangle near the driver’s eye with the corners of the nearest visible plane. It checks all 54 models in five layouts, including a 3440 × 1440 window and a landscape phone with the controls open. The farthest corner is 15 cm from the eye. The nearest fitting is 16.71 cm away in the E1.

| Viewport | Train | Matched frame pairs | Largest change | Where | Max pixels per 12 × 12 | Car positions | Outside poses |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | E233 | 2,716 | 0.128% | Sapporo → Asahikawa · 1,760 m · Outside | 72 | 58,538 | 78,448 |
| Chromium · desktop | E5 | 9,180 | 0.117% | Akita → Morioka · 2,880 m · Outside | 70 | 166,342 | 113,325 |
| WebKit · phone | E233 | 2,716 | 0.139% | Matsumoto → Nagoya · 960 m · Outside | 65 | 37,966 | 78,448 |
| WebKit · phone | E5 | 9,180 | 0.133% | Tokyo → Kofu · 3,360 m · Outside | 78 | 127,244 | 113,325 |

The first run at Tsuruga found 144 changing pixels in one square where a gallery beam ended flush with a window. The same test on the E5 found 113 pixels at the end of the Yodo walkway. The revised ends measured 13 and 12 pixels on the same shots. On the E5 back to Osaka, a blue beam on the Hineno platform canopy lay flush with the white trim. At 5,120 m the largest patch went from 113 changed pixels to seven when I recessed the beam. The [streaming check](../Web/route-stream-checks.mjs) samples the next boundary after the airport branch even in its shorter run.

In Kushiro the reflection in the E233 windscreen sampled the previous section’s shadows. Letting the main camera refresh the shadow map first reduced the largest patch across the first boundary to 27 pixels or fewer in both directions. The thresholds stayed the same throughout.

Driving across a bridge revealed a second problem that two stationary frames could miss. In the [moving check](../Web/route-reflection-checks.mjs), the E233 travels at normal speed across every change between open track, bridge and tunnel, plus a control boundary at 160 m. The test reads a 164 × 91 patch around the front glass. It measures the fraction of green channel values that change by more than 22 levels from one frame to the next. At the [Tama, Seto Ohashi and Kofu](Captures/Track/Reflections.webp) the readings went from 94.74%, 87.11% and 50.74% to 0%, 0% and 0.05%. The maximum across 418 checks on the new build was 2.84%. This check uses desktop Outside. The compact renderer does not use this reflection.

Chromium reported `GL_INVALID_VALUE` while changing trains during the first desktop horizon run. Leaving a ride could unload an approaching train while the browser was still linking its shaders. A small WebGL reproduction outside the game also failed when programs were released before the parallel compiler signalled completion. The [fix](../Web/scene.js) detaches the train and releases its geometry straight away. It lets Three.js finish linking before disposing of the local materials.

The [regression test](../Web/route-release-checks.mjs) holds back the browser’s completion signal. It leaves all 14 rides with passing or waiting trains in both directions, then draws the second E233 from Outside on the Tama. I ran the same test against three builds.

- On [9245645](https://github.com/weston/kaitrain2/commit/9245645e37ceac932684015784f6ee7ae44c5bfa), Chromium counted 268 shader programs deleted before the signal.
- On [c94189e](https://github.com/weston/kaitrain2/commit/c94189e169b189625cca44fc27422a103da375cc), the instance buffers stayed allocated after leaving the Tama ride. In WebKit on the tablet layout three buffers held 1,152 bytes until linking finished.
- On [52d5d5d](https://github.com/weston/kaitrain2/commit/52d5d5d90b91e5e0808db500ce2ce46efed3d4fb), Chromium on desktop and WebKit at both mobile sizes released the instance buffers immediately. Each test held 335 queries and freed all 274 programs after completion. The number of live programs and the buffer totals matched after each pass.

In ten fresh Chromium sessions I alternated Tokyo → Yokohama and Tokyo → Chiba, 90 boardings in all. Each group of three ended with 246 buffers. The instrumentation recorded 129,392 WebGL program operations, with no reference to a deleted program.

The [horizon check](../Web/route-horizon-checks.mjs) held a camera fixed in world coordinates as the train moved from 5% of each ride to an open stretch near the middle and then to 95%. Across 102 journeys per train and viewport, no horizon pixel changed by more than two levels in any colour channel. Moving the camera 160 metres sideways changed at least 0.86% of pixels on desktop and 0.30% on phone for the E233. The lower bounds for the E5 were 1.30% and 0.53%.

### Arrivals, full trips and offline saves

The [station test](TrackScenery.md#arriving-at-the-platform) reached all 5,508 destinations on each build. Every ticket was the same length as before. The largest change in arrival time from rest was 1.33 seconds on the 8620 and 0.083 seconds on the starter E233. A separate set of 140 runs advanced a single 1/120-second simulation step at a time. All 140 matched the batched results in both step count and stopping position. The moving starts used in the frame tests reached the same position after the same number of frames on both builds.

The [full-length regression](../Web/route-full-checks.mjs) compared 944 pairs of Driver and Outside captures, including the Fuji stretches, Seto Ohashi and Senmo. Every captured RGB pixel matched across the 944 pairs. The [survey and clearance test](../Web/route-checks.mjs) covered 833 current combinations of line and ticket length and all 2,585 lengths accepted across the lines, including older saves. It checked 43,199,750 scenery instances in 255,466 cells. The [offline resume test](../Web/route-offline-checks.mjs) created saves with main and resumed them in the standalone scenery build. All 102 journeys advanced without a network request, covering all 54 formations.

The staged game grew by **169,359 bytes (0.49%)**. Main has 239 files and 34,895,324 bytes (`2b22c8343d4b8e2aa6d3b881`). Scenery has 240 files and 35,064,683 bytes (`83ccf6b7a5f217ff9f76f508`). The comparison sheets and timing files stay outside the offline game.

## Through the new windscreens

In the N700S from Kobe, look to the left at **29.2%**. The nearer Akashi tower used to meet the window pillar just as the train turned. I compared the final build with a copy that kept the earlier 80 m distance from the shore. Both tests used the same viewpoint and the same pixel thresholds.

| From Kobe, first tower | Desktop, 80 m offshore | Desktop, 60 m offshore | Phone, 80 m offshore | Phone, 60 m offshore |
| --- | ---: | ---: | ---: | ---: |
| N700S, 6.56 km ride | 0 m | 160 m | 60 m | 140 m |
| E5, 7.36 km ride | 100 m | 120 m | 100 m | 160 m |

The short E233 still passes the tower at the original distance. The H5 and E5 returned the same landmark spans on all 102 journeys in both layouts.

On the return from Okayama through Shin-Kobe, the N700S pillar covered the waterfall at the original checkpoint, 178 m before the falls. Looking earlier, at 240 m, puts the cascade in front of the train in both layouts. The water and the railway stay in the same place. At that point the N700S gave a 100 m run on desktop and 120 m in portrait.

I checked destination boards on 140 rides per layout by following all 14 passing and waiting services both ways on each of the five trains. The player’s train and each passenger service showed the expected destinations. The workshop uses the leading car length and wheel position. The crossing gates and waiting trains use the whole formation.

## Frame times by line

These are p95 frame intervals for the 54-train builds in the daylight 8× test. Each name links to its region’s comparison sheets. The [CSV](TrackTimings.csv) includes route IDs, build revisions, drawing buffers, timing, draw counts and peak buffer bytes in each direction.

| ID | Short ride | Chromium · desktop | WebKit · phone | WebKit · tablet |
| --- | --- | --- | --- | --- |
| 00 | [Tokyo → Osaka](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.8 | 18.0 → 18.0 | 17.0 → 18.0 |
| 01 | [Tokyo → Yokohama](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 02 | [Tokyo → Omiya](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 03 | [Tokyo → Chiba](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.7 | 18.0 → 17.0 | 17.0 → 18.0 |
| 04 | [Tokyo → Kofu](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 05 | [Yokohama → Shizuoka](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 06 | [Chiba → Narita](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.8 | 18.0 → 18.0 | 17.0 → 18.0 |
| 07 | [Omiya → Takasaki](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 08 | [Omiya → Sendai](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 09 | [Sendai → Morioka](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 10 | [Morioka → Akita](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 11 | [Morioka → Aomori](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 12 | [Aomori → Hakodate](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 13 | [Hakodate → Sapporo](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 14 | [Sapporo → Asahikawa](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.8 | 18.0 → 17.0 | 18.0 → 18.0 |
| 15 | [Asahikawa → Wakkanai](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 17.0 | 18.0 → 18.0 |
| 16 | [Sapporo → Kushiro](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 17 | [Takasaki → Niigata](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 18 | [Takasaki → Nagano](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 19 | [Nagano → Toyama](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.7 | 18.0 → 18.0 | 19.0 → 18.0 |
| 20 | [Toyama → Kanazawa](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 21 | [Kanazawa → Tsuruga](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.7 | 18.0 → 17.0 | 18.0 → 18.0 |
| 22 | [Tsuruga → Kyoto](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.8 | 18.0 → 17.0 | 18.0 → 18.0 |
| 23 | [Kofu → Matsumoto](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 24 | [Matsumoto → Nagano](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 25 | [Matsumoto → Nagoya](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.8 | 18.0 → 18.0 | 19.0 → 18.0 |
| 26 | [Shizuoka → Nagoya](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 27 | [Nagoya → Kyoto](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 28 | [Kyoto → Osaka](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 29 | [Osaka → Nara](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.8 | 18.0 → 17.0 | 18.0 → 18.0 |
| 30 | [Kyoto → Nara](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 31 | [Osaka → Wakayama](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 32 | [Osaka → Kobe](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.8 | 19.0 → 18.0 | 18.0 → 18.0 |
| 33 | [Kobe → Okayama](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 34 | [Okayama → Hiroshima](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.7 | 18.0 → 17.0 | 18.0 → 18.0 |
| 35 | [Hiroshima → Kokura](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 19.0 → 18.0 | 18.0 → 18.0 |
| 36 | [Kokura → Hakata](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 37 | [Hakata → Kumamoto](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 38 | [Kumamoto → Kagoshima](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 39 | [Hakata → Nagasaki](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |
| 40 | [Kokura → Beppu](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 41 | [Okayama → Takamatsu](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 17.0 | 17.0 → 18.0 |
| 42 | [Takamatsu → Matsuyama](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 43 | [Takamatsu → Kochi](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 18.0 | 17.0 → 18.0 |
| 44 | [Okayama → Yonago](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 19.0 |
| 45 | [Yonago → Tottori](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 19.0 |
| 46 | [Kyoto → Tottori](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 17.0 | 18.0 → 18.0 |
| 47 | [Tokyo → Nagoya](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 48 | [Osaka → Okayama](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 49 | [Hiroshima → Hakata](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 |
| 50 | [Kushiro → Shibecha](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 |

## Reproduction

Build the two commits separately with `Scripts/web.sh build`. Use the [comparison instructions](TrackScenery.md#reproduce-the-comparisons) for the browser environment. Set `BEFORE_ROOT` to the absolute path of the main checkout. Run the regular profiles in each checkout. Run the remaining commands from the scenery checkout at `52d5d5d`.

```sh
VIEW=rides Scripts/web.sh profile
BROWSER=webkit TOUCH=1 VIEW=rides Scripts/web.sh profile

export BEFORE_BUILD="$BEFORE_ROOT/BuildLocal/Web"
NETWORK=$(node -p 'Array.from({length: 153}, (_, i) => i % 51).join(",")')
ALL_LENGTHS=1 SAVED_LENGTHS=1 node Web/route-checks.mjs
node Web/route-full-checks.mjs
node Web/route-cab-checks.mjs
BROWSER=webkit DEVICE=phone node Web/route-cab-checks.mjs
node Web/route-reflection-checks.mjs
node Web/route-flight-checks.mjs
DEVICE=phone BROWSER=webkit node Web/route-flight-checks.mjs
Scripts/web.sh package
BROWSER=webkit node Web/route-offline-checks.mjs

for DEVICE in desktop phone ipad
do
    BROWSER=webkit
    if [ "$DEVICE" = desktop ]
    then
        BROWSER=chromium
    fi
    export DEVICE BROWSER
    for side in main scenery
    do
        BUILD=BuildLocal/Web
        if [ "$side" = main ]
        then
            BUILD="$BEFORE_BUILD"
        fi
        BUILD="$BUILD" REPORT="BuildLocal/$DEVICE-$side.json" node Web/route-perf.mjs
        while read -r id driver outside
        do
            BUILD="$BUILD" TRAIN=E233 ROUTES="$id" SCALE=1 SKY=0 CAMERA=1 FROM="$driver" FRAMES=720 \
                REPORT="BuildLocal/$DEVICE-$side-$id-Driver.json" node Web/route-perf.mjs
            BUILD="$BUILD" TRAIN=E233 ROUTES="$id" SCALE=1 SKY=0 CAMERA=3 FROM="$outside" FRAMES=360 \
                REPORT="BuildLocal/$DEVICE-$side-$id-Outside.json" node Web/route-perf.mjs
        done <<'SAMPLES'
1 0.3300 0.4900
3 0.5500 0.7800
4 0.5150 0.7600
41 0.2850 0.5150
50 0.3040 0.5825
SAMPLES
        BUILD="$BUILD" REPORT="BuildLocal/buffers-$DEVICE-$side.json" node Web/route-buffer-checks.mjs
        BUILD="$BUILD" REPORT="BuildLocal/passes-$DEVICE-$side.json" ROUTES="$NETWORK" node Web/route-buffer-checks.mjs
    done
    BEFORE_ROOT="$BEFORE_ROOT" REPORT="BuildLocal/startup-$DEVICE.json" REPEATS=4 node Web/route-startup.mjs
done
unset DEVICE BROWSER BUILD

for TRAIN in E233 E5
do
    TRAIN="$TRAIN" node Web/route-horizon-checks.mjs
    TRAIN="$TRAIN" BROWSER=webkit DEVICE=phone node Web/route-horizon-checks.mjs
    TRAIN="$TRAIN" APPROACH=1 node Web/route-sight-checks.mjs
    TRAIN="$TRAIN" BROWSER=webkit DEVICE=phone APPROACH=1 node Web/route-sight-checks.mjs
    TRAIN="$TRAIN" node Web/route-depth-checks.mjs
    TRAIN="$TRAIN" BROWSER=webkit DEVICE=phone node Web/route-depth-checks.mjs
    TRAIN="$TRAIN" ALL_ROUTES=1 ALL_SEAMS=1 node Web/route-stream-checks.mjs
    TRAIN="$TRAIN" BROWSER=webkit DEVICE=phone ALL_ROUTES=1 ALL_SEAMS=1 node Web/route-stream-checks.mjs
done
unset TRAIN
```
