# Frame times on the short rides

[All 51 lines](#frame-times-by-line) · [Normal speed at each landmark](#normal-speed-at-each-landmark) · [70-train measurements](TrackRailTimings.csv) · [Desktop and portrait views](Captures/Track/CabWindows.webp) · [Ride checklist](TrackChecklist.md) · [First scenery pass](RoutePerformance.md)

**With 70 trains available, frame times at the 95th percentile held at 16.7 ms on desktop and 18 ms on all three WebKit layouts.** That covers 51 short rides at 8× speed on each build. At normal speed the slowest frame on the five starter rides took 34 ms with the new scenery.

The [test at 816 viewpoints](#normal-speed-at-each-landmark) caught one longer pause on the scenery branch. A frame on the return to Kushiro took 159 ms. I kept the original result and repeated the run four times. The slowest frame in those four visits took 32 ms.

The new scenery added 0.46% to the 70-train web build. In the [boarding test](TrackScenery.md#boarding-and-frame-times), the median time from a click to a playable cab increased by 9 to 41 ms depending on the layout. After [three trips around the network](#loading-and-unloading-scenery), the amount of geometry left in memory was steady.

## Which builds to compare

Each row uses two builds with the same trains and controls. The arrows go from main to scenery. All five pairs already include the [first pass](https://github.com/weston/kaitrain2/pull/1). Compare across each row. Between rows, the train models, shaders and other parts of the game changed too.

| Trains | Main | Scenery | Measurements | Web build (bytes) | Change |
| --- | --- | --- | --- | --- | --- |
| 70 | [77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) | [38067d6](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f) | [408 rows](TrackRailTimings.csv) | 48,891,619 → 49,116,794 | +225,175 (0.46%) |
| 60 | [4fe326e](https://github.com/weston/kaitrain2/commit/4fe326eb43a8e2c0a30a792a84ab73bfc6c9ea42) | [fbfcf6a](https://github.com/weston/kaitrain2/commit/fbfcf6a019aee382cf5e696d16c7e411bfd8997c) | [408 rows](TrackFleetTimings.csv) | 43,329,675 → 43,550,297 | +220,622 (0.51%) |
| 58 | [b2b5648](https://github.com/weston/kaitrain2/commit/b2b5648e48160cc984bff649729547b6c89e8235) | [a12e238](https://github.com/weston/kaitrain2/commit/a12e238dca51c70666d8e7a2c1b4b8492a81ebb9) | [408 rows](TrackCurrentTimings.csv) | 37,093,706 → 37,286,028 | +192,322 (0.52%) |
| 57 | [837e5ae](https://github.com/weston/kaitrain2/commit/837e5aea50d7714191af22f60c2fe4d14b601868) | [98f7e5c](https://github.com/weston/kaitrain2/commit/98f7e5cdb49ff092a43632754cd2394fe3ed9de9) | [408 rows](TrackIntegratedTimings.csv) | 36,871,401 → 37,043,716 | +172,315 (0.47%) |
| 54 | [0908fc7](https://github.com/weston/kaitrain2/commit/0908fc7528f6172e95d69a7da901d4dc4e6f9fc6) | [52d5d5d](https://github.com/weston/kaitrain2/commit/52d5d5d90b91e5e0808db500ce2ce46efed3d4fb) | [306 rows](TrackTimings.csv) | 34,895,324 → 35,064,683 | +169,359 (0.49%) |

I ran Chromium 159.0.8154.59 at 2560 × 1440 and WebKit 26.0 in three touch layouts on a 16 GB Apple M4 Mac mini running macOS 27.2. Portrait and landscape use 390 × 844 and 844 × 390. The tablet layout uses 1024 × 768. **The WebKit tests measure this Mac. Frame times on a physical iPhone or iPad remain unmeasured.**

Times are in milliseconds. A p95 of 18 means 95% of the measured intervals took 18 ms or less. A display running at 60 Hz allows 16.7 ms per frame. I measured intervals between successive browser animation callbacks. The over-50 column counts intervals longer than 50.05 ms to allow for rounding.

## The first five at normal speed

The following sections use the 70-train builds until the [repeat runs](#repeat-runs-and-earlier-builds). The [camera test](../Web/route-perf.mjs) takes the E233 along the same short ride at the same speed in clear daylight with the HUD hidden. Each view starts at the listed percentage from the boarding station. A Driver segment lasts 720 frames and Outside lasts 360. Each frame advances the simulation by 1/60 s. Each build starts and ends at the same points. The first table gives p95 per segment. The second shows the largest p95 of the ten segments and the longest individual frame on each layout.

| Ride | Camera | Start | Desktop | Phone | Tablet | Landscape |
| --- | --- | --- | --- | --- | --- | --- |
| Tokyo → Yokohama | Driver | 33% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Yokohama | Outside | 49% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Driver | 55% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Outside | 78% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Driver | 51.5% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Outside | 76% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Driver | 28.5% | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Outside | 51.5% | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Driver | 30.4% | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Outside | 58.25% | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |

| Layout | Build | Frames | Largest segment p95 | Longest frame | Over 50 |
| --- | --- | --- | --- | --- | --- |
| Desktop | Main | 5,400 | 16.8 | 50.0 | 0 |
| Desktop | Scenery | 5,400 | 16.8 | 16.8 | 0 |
| Portrait | Main | 5,400 | 18.0 | 42.0 | 0 |
| Portrait | Scenery | 5,400 | 18.0 | 32.0 | 0 |
| Tablet | Main | 5,400 | 18.0 | 54.0 | 1 |
| Tablet | Scenery | 5,400 | 18.0 | 34.0 | 0 |
| Landscape | Main | 5,400 | 18.0 | 43.0 | 0 |
| Landscape | Scenery | 5,400 | 18.0 | 33.0 | 0 |

In 21,600 intervals per build, the only one above 50 ms was 54 ms on main from the cab approaching the Seto crossing on the tablet layout. The longest on the scenery branch was 34 ms from Tokyo to Yokohama. In the Kofu cab, the slowest frame crossing a section boundary on the scenery branch took 18 ms in portrait, 17 ms on the tablet and 19 ms in landscape. The [repeat visits in fresh browsers](TrackScenery.md#the-first-street-and-the-first-reflection) show why a single late shader could escape the p95 measurement.

## Normal speed at each landmark

Each row includes 51 rides at the [photographed locations](TrackScenery.md#timings-at-the-photographed-locations). The E233 starts 80 m before each landmark and runs for six seconds with 360 animation callbacks. The camera, distance, clear daylight and hidden HUD match on each pair of builds. Out and back use the same two positions along the track, exchanging Driver and Outside. The results include the original slow frames even when they did not recur.

The [70-train measurements](TrackLocationTimings.csv) cover 816 pairs. Of 293,760 intervals on each build, 0 on main and 1 with the new scenery exceeded 50 ms. The longest intervals were 47 and 159 ms respectively.

| Layout | Direction | Camera | Frame p95 | Longest frame | Intervals over 50 ms | Boundary p95 | Submit p95 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Desktop | Out | Driver | 16.7 → 16.8 | 33.4 → 16.8 | 0 → 0 | 16.8 → 16.8 | 5.4 → 5.5 |
| Desktop | Out | Outside | 16.7 → 16.7 | 33.4 → 33.4 | 0 → 0 | 16.8 → 16.8 | 5.4 → 5.7 |
| Desktop | Back | Driver | 16.7 → 16.7 | 16.8 → 16.8 | 0 → 0 | 16.7 → 16.7 | 5.5 → 5.4 |
| Desktop | Back | Outside | 16.7 → 16.7 | 16.8 → 16.8 | 0 → 0 | 16.7 → 16.7 | 5.6 → 5.6 |
| Portrait | Out | Driver | 18 → 18 | 43 → 41 | 0 → 0 | 19 → 18 | 10 → 11 |
| Portrait | Out | Outside | 18 → 18 | 41 → 44 | 0 → 0 | 18 → 18 | 5 → 5 |
| Portrait | Back | Driver | 18 → 18 | 38 → 41 | 0 → 0 | 18 → 18 | 11 → 10 |
| Portrait | Back | Outside | 18 → 18 | 37 → 37 | 0 → 0 | 18 → 19 | 5 → 5 |
| Tablet | Out | Driver | 18 → 18 | 47 → 44 | 0 → 0 | 18 → 18 | 11 → 11 |
| Tablet | Out | Outside | 18 → 18 | 39 → 36 | 0 → 0 | 18 → 19 | 5 → 5 |
| Tablet | Back | Driver | 18 → 18 | 43 → 43 | 0 → 0 | 18 → 18 | 11 → 11 |
| Tablet | Back | Outside | 18 → 18 | 34 → 37 | 0 → 0 | 18 → 18 | 5 → 5 |
| Landscape | Out | Driver | 18 → 18 | 44 → 41 | 0 → 0 | 18 → 18 | 11 → 11 |
| Landscape | Out | Outside | 18 → 18 | 43 → 37 | 0 → 0 | 18 → 18 | 5 → 5 |
| Landscape | Back | Driver | 18 → 18 | 42 → 159 | 0 → 1 | 18 → 18 | 11 → 10 |
| Landscape | Back | Outside | 18 → 18 | 35 → 37 | 0 → 0 | 18 → 18 | 5 → 5 |

Every segment on the scenery build had a p95 of 19 ms or less. The only interval over 50 ms was **159 ms** on the way back from Shibecha in the landscape phone layout. The frame crossing the nearest 160 m boundary took 15 ms. On main, Outside near Kofu was the only segment whose p95 exceeded 22 ms. It reached 33.2 ms.

I repeated each of those two measurements four times on both builds. Two repeats used three lines and two used all 51. Over those 155,520 additional intervals, the longest took 45 ms. The [four Kushiro repeats](TrackRepeatTimings.csv) on the scenery build peaked at 24, 32, 26 and 25 ms. The [test notes](TrackScenery.md#timings-at-the-photographed-locations) explain what the measurements tell us about the original delay. I could not reproduce it.

<details>
<summary>Measurements at the same locations with 60 trains</summary>

The [60-train measurements](TrackLandmarkTimings.csv) cover 816 pairs. Of 293,760 intervals on each build, 9 on main and 20 with the new scenery exceeded 50 ms. The longest intervals were 118 and 101 ms respectively.

| Layout | Direction | Camera | Frame p95 | Longest frame | Intervals over 50 ms | Boundary p95 | Submit p95 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Desktop | Out | Driver | 16.7 → 16.7 | 16.8 → 16.8 | 0 → 0 | 16.7 → 16.8 | 2.7 → 4.9 |
| Desktop | Out | Outside | 16.8 → 16.8 | 33.5 → 83.3 | 0 → 4 | 16.8 → 16.7 | 5 → 5 |
| Desktop | Back | Driver | 16.8 → 16.7 | 16.8 → 16.8 | 0 → 0 | 16.7 → 16.8 | 5.2 → 4.8 |
| Desktop | Back | Outside | 16.7 → 16.7 | 33.4 → 33.4 | 0 → 0 | 16.8 → 16.7 | 4.6 → 3.7 |
| Portrait | Out | Driver | 18 → 18 | 46 → 35 | 0 → 0 | 18 → 19 | 10 → 11 |
| Portrait | Out | Outside | 18 → 18 | 118 → 34 | 7 → 0 | 19 → 18 | 4 → 5 |
| Portrait | Back | Driver | 18 → 18 | 38 → 86 | 0 → 9 | 19 → 18 | 7 → 6 |
| Portrait | Back | Outside | 18 → 18 | 32 → 101 | 0 → 6 | 18 → 18 | 3 → 3 |
| Tablet | Out | Driver | 18 → 18 | 42 → 36 | 0 → 0 | 18 → 17 | 7 → 10 |
| Tablet | Out | Outside | 18 → 18 | 55 → 51 | 2 → 1 | 18 → 19 | 3 → 3 |
| Tablet | Back | Driver | 18 → 18 | 31 → 33 | 0 → 0 | 18 → 18 | 10 → 10 |
| Tablet | Back | Outside | 18 → 18 | 28 → 33 | 0 → 0 | 18 → 18 | 5 → 5 |
| Landscape | Out | Driver | 18 → 18 | 30 → 36 | 0 → 0 | 18 → 18 | 11 → 11 |
| Landscape | Out | Outside | 18 → 18 | 34 → 35 | 0 → 0 | 18 → 18 | 5 → 5 |
| Landscape | Back | Driver | 18 → 18 | 32 → 37 | 0 → 0 | 18 → 18 | 10 → 11 |
| Landscape | Back | Outside | 18 → 18 | 30 → 28 | 0 → 0 | 18 → 18 | 5 → 5 |

I repeated both builds twice at all 23 locations where either run had a frame over 50 ms or a 95th percentile above 22 ms. The longest interval in those 92 repeats was 35 ms.

</details>

## Riding through the controls

The [regular ride profile](../Web/ride-profile.mjs) covers Tokyo → Yokohama on the same builds. The game chooses the weather. Ready measures Drive to Go. The four sections each give p95 over 240 intervals. Outside looks back from the bridge. Arrival uses Driver.

| Viewport | Build | Ready | Cab | Fly | Outside | Arrival | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 1468 | 16.8 | 16.7 | 16.7 | 16.7 | 16.8 | 0 |
| Chromium · desktop | Scenery | 1464 | 16.8 | 16.7 | 16.8 | 16.8 | 16.8 | 0 |
| WebKit · phone | Main | 1457 | 18.0 | 18.0 | 18.0 | 18.0 | 20.0 | 0 |
| WebKit · phone | Scenery | 1885 | 18.0 | 18.0 | 18.0 | 18.0 | 22.0 | 0 |

## Streaming at eight times normal speed

The [network run](../Web/route-perf.mjs) takes the E233 from 4% of each outbound ticket to within two metres of the destination. The camera stays in Driver with the HUD hidden in clear daylight. I let each scene draw 12 warm-up frames. Each subsequent browser callback advances the simulation by one 1/60 s step at 8× speed. This loads several stretches of track in quick succession. The two builds sample the same start and end positions, frame counts and drawing buffer for each ride.

Each row pools all 51 rides. Of the 31,701 intervals on each layout, 679 include crossing the boundary of a 160 m cell. The last two columns use those 679 intervals.

| Viewport | Build | Frames | Median | p95 | p99 | Max | Over 50 | Boundary p95 | Boundary max |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.8 | 16.8 |
| Chromium · desktop | Scenery | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.7 | 16.8 |
| WebKit · phone | Main | 31,701 | 17.0 | 18.0 | 19.0 | 37.0 | 0 | 18.0 | 36.0 |
| WebKit · phone | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 38.0 | 0 | 18.0 | 38.0 |
| WebKit · tablet | Main | 31,701 | 17.0 | 18.0 | 19.0 | 35.0 | 0 | 18.0 | 30.0 |
| WebKit · tablet | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 44.0 | 0 | 18.0 | 37.0 |
| WebKit · landscape | Main | 31,701 | 17.0 | 18.0 | 19.0 | 51.0 | 1 | 18.0 | 31.0 |
| WebKit · landscape | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 33.0 | 0 | 18.0 | 33.0 |

Each build supplied 126,804 intervals across four layouts. Desktop p95 was 16.7 ms on both builds. All three WebKit layouts measured 18 ms on both builds. The only interval above 50 ms was 51 ms on main between Tokyo and Osaka on the landscape layout. The longest on the scenery build was 44 ms between Kofu and Matsumoto on the tablet layout. Neither interval crossed a section boundary. The longest interval crossing a boundary on the scenery build was 38 ms on the way from Tsuruga to Kyoto in portrait.

### Drawing the scene

Submit includes the simulation, scene update and WebGL submission using the main thread timer. The GPU can still be busy after submission. Calls and triangles include reflections and other passes. The last column counts live WebGL buffers.

| Viewport | Build | Drawing buffer | Submit p95 | Submit max | Median calls | Median triangles | Peak buffers |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 2560 × 1440 | 5.6 | 20.9 | 264 | 1,527,212 | 1,018 |
| Chromium · desktop | Scenery | 2560 × 1440 | 5.7 | 22.4 | 262 | 1,502,900 | 1,164 |
| WebKit · phone | Main | 390 × 844 | 6.0 | 32.0 | 144 | 484,390 | 863 |
| WebKit · phone | Scenery | 390 × 844 | 6.0 | 30.0 | 145 | 485,954 | 1,016 |
| WebKit · tablet | Main | 1024 × 768 | 6.0 | 25.0 | 146 | 484,976 | 871 |
| WebKit · tablet | Scenery | 1024 × 768 | 6.0 | 36.0 | 147 | 486,080 | 1,018 |
| WebKit · landscape | Main | 844 × 390 | 6.0 | 48.0 | 147 | 485,016 | 871 |
| WebKit · landscape | Scenery | 844 × 390 | 6.0 | 28.0 | 147 | 486,088 | 1,018 |

Desktop submission p95 rose from 5.6 to 5.7 ms. It stayed at 6 ms in all three touch layouts. Median calls per frame fell by two on desktop, rose by one in portrait and on the tablet and stayed at 147 in landscape. The median desktop triangle count fell by 24,312. In the three touch layouts the increases ranged from 1,072 to 1,564 triangles.

## Frame times by line

Each entry gives p95 in the 8× test on the 70-train builds. The [CSV](TrackRailTimings.csv) includes route IDs, revisions, browser versions, buffer sizes, drawing work, timing and peak buffer bytes in both directions. Each ride name opens the regional list of screenshots.

| ID | Short ride | Chromium · desktop | WebKit · phone | WebKit · tablet | WebKit · landscape |
| --- | --- | --- | --- | --- | --- |
| 00 | [Tokyo → Osaka](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 01 | [Tokyo → Yokohama](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 02 | [Tokyo → Omiya](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 03 | [Tokyo → Chiba](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 04 | [Tokyo → Kofu](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 05 | [Yokohama → Shizuoka](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 06 | [Chiba → Narita](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 07 | [Omiya → Takasaki](TrackChecklist.md#tokyo-and-the-kanto-plain) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 08 | [Omiya → Sendai](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 09 | [Sendai → Morioka](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 10 | [Morioka → Akita](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 11 | [Morioka → Aomori](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 12 | [Aomori → Hakodate](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 13 | [Hakodate → Sapporo](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 14 | [Sapporo → Asahikawa](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 15 | [Asahikawa → Wakkanai](TrackChecklist.md#tohoku-and-hokkaido) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 16 | [Sapporo → Kushiro](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 17 | [Takasaki → Niigata](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 18 | [Takasaki → Nagano](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 19 | [Nagano → Toyama](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 20 | [Toyama → Kanazawa](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 21 | [Kanazawa → Tsuruga](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 22 | [Tsuruga → Kyoto](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.7 | 18.0 → 19.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 23 | [Kofu → Matsumoto](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 24 | [Matsumoto → Nagano](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 25 | [Matsumoto → Nagoya](TrackChecklist.md#the-mountains-and-the-sea-of-japan) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 26 | [Shizuoka → Nagoya](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 27 | [Nagoya → Kyoto](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 28 | [Kyoto → Osaka](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 29 | [Osaka → Nara](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 30 | [Kyoto → Nara](TrackChecklist.md#the-tokaido-and-kansai) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 31 | [Osaka → Wakayama](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 32 | [Osaka → Kobe](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 33 | [Kobe → Okayama](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 34 | [Okayama → Hiroshima](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 35 | [Hiroshima → Kokura](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 36 | [Kokura → Hakata](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 37 | [Hakata → Kumamoto](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 38 | [Kumamoto → Kagoshima](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 39 | [Hakata → Nagasaki](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 40 | [Kokura → Beppu](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 41 | [Okayama → Takamatsu](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 42 | [Takamatsu → Matsuyama](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 43 | [Takamatsu → Kochi](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 44 | [Okayama → Yonago](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 45 | [Yonago → Tottori](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 46 | [Kyoto → Tottori](TrackChecklist.md#shikoku-and-the-sanin-lines) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 47 | [Tokyo → Nagoya](TrackChecklist.md#the-tokaido-and-kansai) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 19.0 → 18.0 |
| 48 | [Osaka → Okayama](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 49 | [Hiroshima → Hakata](TrackChecklist.md#the-sanyo-coast-and-kyushu) | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| 50 | [Kushiro → Shibecha](TrackChecklist.md#tohoku-and-hokkaido) | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |

## Loading and unloading scenery

Boarding covers selecting a ticket and submitting the first stationary frame in the network run. By this point the browser has loaded the common art. Tokyo → Osaka is always first. Later rides can reuse shaders.

| Viewport | Build | Median board | Board p95 | First ticket | Max |
| --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 89 | 148 | 494 | 494 |
| Chromium · desktop | Scenery | 87 | 145 | 460 | 460 |
| WebKit · phone | Main | 91 | 198 | 676 | 676 |
| WebKit · phone | Scenery | 92 | 179 | 624 | 624 |
| WebKit · tablet | Main | 98 | 197 | 701 | 701 |
| WebKit · tablet | Scenery | 98 | 189 | 613 | 613 |
| WebKit · landscape | Main | 99 | 368 | 1073 | 1073 |
| WebKit · landscape | Scenery | 99 | 182 | 646 | 646 |

The [startup comparison](../Web/route-startup.mjs) measures Drive to Go in a fresh browser, including the first load of the scene from a local server. Within each set of four pairs for a given sky, main runs first twice and scenery runs first twice. The last column is the median of the 24 paired differences.

| Viewport | Fastest | Median | Slowest | Median paired change |
| --- | --- | --- | --- | --- |
| Chromium · desktop | 1470 → 1469 | 1515 → 1492.5 | 1606 → 1549 | -19.5 |
| WebKit · phone | 1408 → 1335 | 1483.5 → 1430 | 3364 → 3348 | -52.5 |
| WebKit · tablet | 1315 → 1404 | 1430 → 1430.5 | 3342 → 3370 | +3 |

<details>
<summary>Drive to Go for each sky</summary>

| Sky | Chromium · desktop | WebKit · phone | WebKit · tablet |
| --- | --- | --- | --- |
| Sunny | 1524.5 → 1485 | 1655 → 1439.5 | 1432 → 1411.5 |
| Sunset | 1525 → 1510 | 1423.5 → 1405 | 1416 → 1432.5 |
| Night | 1497.5 → 1495 | 1456.5 → 1429.5 | 1431 → 1468.5 |
| Rain | 1515.5 → 1511.5 | 1449 → 1427.5 | 1434 → 1439.5 |
| Fog | 1520 → 1482 | 2833 → 1425.5 | 1415.5 → 1619.5 |
| Snow | 1491 → 1487.5 | 3325.5 → 1445.5 | 1448.5 → 1872 |

</details>

The phone profile through the controls took 428 ms longer to reach Go on the scenery build. Across 24 matched pairs the median difference was 52.5 ms faster. On desktop the median paired change was −19.5 ms and on tablet it was +3 ms. WebKit gave occasional waits over two seconds on both builds. In portrait that happened nine times on main and once on the scenery branch. On tablet the counts were three and seven.

I also timed [the steps inside the game](TrackScenery.md#boarding-and-frame-times) in 288 more starts. Comparing each pair before including any delay from the test runner, boarding took a median 41 ms longer on desktop, 9 ms longer in portrait and 27 ms longer on tablet. The [raw measurements](TrackStartupTimings.csv) include both clocks.

The [geometry test](../Web/route-buffer-checks.mjs) counts WebGL buffer storage allocated after preload and subtracts freed bytes. These figures exclude texture memory, the JavaScript heap and driver overhead. Each layout covers 51 outbound journeys in Driver and 51 returns in Outside. The browser draws every tenth step, at cell boundaries and on arrival. A final sequence alternates six rides past a meeting train and a freight yard. The last two columns show what remains after releasing the last freight yard.

| Viewport | Build | Median peak (MiB) | Highest peak (MiB) | Largest ride | After release (MiB) | Buffers left |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 57.34 | 72.42 | Osaka → Tokyo | 28.13 | 360 |
| Chromium · desktop | Scenery | 57.97 | 73.61 | Osaka → Tokyo | 28.33 | 404 |
| WebKit · phone | Main | 45.32 | 59.86 | Kyoto → Nagoya | 14.80 | 295 |
| WebKit · phone | Scenery | 46.35 | 60.72 | Yonago → Okayama | 15.00 | 339 |
| WebKit · tablet | Main | 45.33 | 59.86 | Kyoto → Nagoya | 14.81 | 297 |
| WebKit · tablet | Scenery | 46.36 | 60.72 | Yonago → Okayama | 15.01 | 341 |
| WebKit · landscape | Main | 45.40 | 59.86 | Kyoto → Nagoya | 14.81 | 297 |
| WebKit · landscape | Scenery | 46.36 | 60.72 | Yonago → Okayama | 15.01 | 341 |

| Layout | Change in retained bytes | Change in buffer count |
| --- | --- | --- |
| Desktop | +209,630 | +44 |
| Portrait | +209,630 | +44 |
| Tablet | +209,630 | +44 |
| Landscape | +209,630 | +44 |

In the first pass over the 102 journeys, the highest desktop allocation came on Osaka → Tokyo. It rose from 72.42 to 73.61 MiB. Across the three touch layouts the highest reading rose from 59.86 MiB on Kyoto → Nagoya to 60.72 MiB on Yonago → Okayama.

The largest change on any one ride came on Morioka → Akita, where the [seven-car Komachi](TrackScenery.md#a-komachi-in-the-maples) waits in the siding. The outbound peak rose from 47.99 to 61.42 MiB on desktop and from 30.73 to 42.82 MiB on the portrait phone layout. Both are below the highest readings on their respective layouts.

I then alternated three times between the rides from Tokyo to Yokohama and Chiba. With the whole network already visited, the highest desktop reading on the way to Yokohama reached 72.90 MiB on main and 74.45 MiB on the scenery branch. After the last Chiba ride the revised game held 44 additional buffers on each layout, totalling 209,630 bytes (0.20 MiB). On every layout the last three Chiba releases returned to exactly the same number of bytes and buffers.

I then ran the 102 journeys three times in one browser on desktop, portrait phone and tablet. The last two columns give the usage after each pass. On each build, for each layout, the byte and buffer counts at the end of every individual trip in pass three matched pass two.

| Viewport | Build | First pass peak (MiB) | Later peak (MiB) | Largest later ride | After each pass (MiB) | After each pass (buffers) |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 72.42 | 73.35 | Osaka → Tokyo | 36.14 | 481 |
| Chromium · desktop | Scenery | 73.61 | 74.72 | Osaka → Tokyo | 36.34 | 525 |
| WebKit · phone | Main | 59.86 | 60.66 | Kyoto → Nagoya | 31.64 | 477 |
| WebKit · phone | Scenery | 60.72 | 61.46 | Yonago → Okayama | 31.84 | 521 |
| WebKit · tablet | Main | 59.86 | 60.66 | Kyoto → Nagoya | 31.64 | 477 |
| WebKit · tablet | Scenery | 60.72 | 61.46 | Yonago → Okayama | 31.84 | 521 |

## Repeat runs and earlier builds

I repeated the desktop streaming run for all five pairs. In this table only, each arrow compares **the first run and a repeat of the same build**. Each repeat covers the same 31,701 intervals and 679 boundaries as its first run.

| Trains | Build | Frame p95 | Longest frame | Boundary p95 | Submit p95 | Longest submit |
| --- | --- | --- | --- | --- | --- | --- |
| 70 | Main | 16.7 → 16.7 | 16.8 → 16.8 | 16.8 → 16.7 | 5.6 → 5.8 | 20.9 → 23.7 |
| 70 | Scenery | 16.7 → 16.7 | 16.8 → 16.8 | 16.7 → 16.7 | 5.7 → 5.6 | 22.4 → 21.8 |
| 60 | Main | 16.7 → 16.7 | 16.8 → 16.8 | 16.7 → 16.7 | 5.6 → 5.7 | 22.8 → 24.3 |
| 60 | Scenery | 16.7 → 16.7 | 16.8 → 16.8 | 16.7 → 16.7 | 5.6 → 5.6 | 22.7 → 23.6 |
| 58 | Main | 16.8 → 16.7 | 16.8 → 16.8 | 16.8 → 16.7 | 5.7 → 5.7 | 24.5 → 23.2 |
| 58 | Scenery | 16.7 → 16.7 | 16.8 → 16.8 | 16.7 → 16.7 | 5.7 → 5.6 | 23.6 → 21.6 |
| 57 | Main | 16.7 → 16.7 | 100.0 → 16.8 | 16.8 → 16.7 | 3.6 → 5.3 | 21.1 → 14.0 |
| 57 | Scenery | 16.7 → 16.7 | 16.8 → 16.8 | 16.7 → 16.7 | 5.2 → 5.4 | 21.2 → 23.4 |
| 54 | Main | 16.7 → 16.7 | 16.8 → 16.8 | 16.7 → 16.8 | 3.3 → 5.7 | 15.4 → 20.4 |
| 54 | Scenery | 16.7 → 16.7 | 16.8 → 16.8 | 16.8 → 16.7 | 5.4 → 5.7 | 20.5 → 20.1 |

Across all ten repeats, p95 was 16.7 ms and the slowest frame took 16.8 ms. The 100 ms frame on Matsumoto → Nagoya on the 57-train main build did not recur.

The time spent submitting frames varied even when the frame intervals were steady. On the two earliest main builds, submission p95 rose by 2.4 and 1.7 ms between runs of the same game. On the 70-train builds it changed by 0.2 ms or less. A difference of a few tenths in a single comparison is too small to establish which build does more work.

<details>
<summary>Results on the 60-train builds</summary>

### Across the network

| Viewport | Build | Frames | Median | p95 | p99 | Max | Over 50 | Boundary p95 | Boundary max |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.7 | 16.8 |
| Chromium · desktop | Scenery | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.7 | 16.8 |
| WebKit · phone | Main | 31,701 | 17.0 | 18.0 | 19.0 | 38.0 | 0 | 18.0 | 38.0 |
| WebKit · phone | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 38.0 | 0 | 18.0 | 38.0 |
| WebKit · tablet | Main | 31,701 | 17.0 | 18.0 | 19.0 | 45.0 | 0 | 18.0 | 34.0 |
| WebKit · tablet | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 41.0 | 0 | 18.0 | 32.0 |
| WebKit · landscape | Main | 31,701 | 17.0 | 18.0 | 19.0 | 41.0 | 0 | 18.0 | 35.0 |
| WebKit · landscape | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 45.0 | 0 | 18.0 | 37.0 |

| Viewport | Build | Drawing buffer | Submit p95 | Submit max | Median calls | Median triangles | Peak buffers |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 2560 × 1440 | 5.6 | 22.8 | 262 | 1,586,186 | 1,019 |
| Chromium · desktop | Scenery | 2560 × 1440 | 5.6 | 22.7 | 260 | 1,561,280 | 1,111 |
| WebKit · phone | Main | 390 × 844 | 6.0 | 31.0 | 144 | 543,590 | 865 |
| WebKit · phone | Scenery | 390 × 844 | 6.0 | 33.0 | 145 | 545,124 | 959 |
| WebKit · tablet | Main | 1024 × 768 | 6.0 | 29.0 | 146 | 544,176 | 873 |
| WebKit · tablet | Scenery | 1024 × 768 | 6.0 | 26.0 | 147 | 545,280 | 961 |
| WebKit · landscape | Main | 844 × 390 | 6.0 | 31.0 | 147 | 544,216 | 873 |
| WebKit · landscape | Scenery | 844 × 390 | 6.0 | 40.0 | 147 | 545,282 | 961 |

| Viewport | Build | Median board | Board p95 | First ticket | Max |
| --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 90 | 152 | 494 | 494 |
| Chromium · desktop | Scenery | 92 | 143 | 485 | 485 |
| WebKit · phone | Main | 98 | 193 | 666 | 666 |
| WebKit · phone | Scenery | 100 | 182 | 1044 | 1044 |
| WebKit · tablet | Main | 100 | 215 | 674 | 674 |
| WebKit · tablet | Scenery | 100 | 184 | 654 | 654 |
| WebKit · landscape | Main | 95 | 240 | 674 | 674 |
| WebKit · landscape | Scenery | 98 | 187 | 684 | 684 |

### Normal speed

| Viewport | Build | Ready | Cab | Fly | Outside | Arrival | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 1523 | 16.7 | 16.7 | 16.7 | 16.8 | 16.8 | 0 |
| Chromium · desktop | Scenery | 1468 | 16.7 | 16.8 | 16.7 | 16.8 | 16.8 | 0 |
| WebKit · phone | Main | 1415 | 18.0 | 18.0 | 18.0 | 18.0 | 20.0 | 0 |
| WebKit · phone | Scenery | 3340 | 18.0 | 18.0 | 18.0 | 18.0 | 24.0 | 0 |

| Ride | Camera | Start | Desktop | Phone | Tablet | Landscape |
| --- | --- | --- | --- | --- | --- | --- |
| Tokyo → Yokohama | Driver | 33% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Yokohama | Outside | 49% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Driver | 55% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Outside | 78% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Driver | 51.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Outside | 76% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Driver | 28.5% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Outside | 51.5% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Driver | 30.4% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Outside | 58.25% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |

| Layout | Build | Frames | Largest segment p95 | Longest frame | Over 50 |
| --- | --- | --- | --- | --- | --- |
| Desktop | Main | 5,400 | 16.8 | 50.0 | 0 |
| Desktop | Scenery | 5,400 | 16.8 | 16.8 | 0 |
| Portrait | Main | 5,400 | 18.0 | 47.0 | 0 |
| Portrait | Scenery | 5,400 | 18.0 | 46.0 | 0 |
| Tablet | Main | 5,400 | 18.0 | 56.0 | 2 |
| Tablet | Scenery | 5,400 | 18.0 | 48.0 | 0 |
| Landscape | Main | 5,400 | 18.0 | 51.0 | 1 |
| Landscape | Scenery | 5,400 | 18.0 | 50.0 | 0 |

### Fresh browser starts

| Viewport | Fastest | Median | Slowest | Median paired change |
| --- | --- | --- | --- | --- |
| Chromium · desktop | 1447 → 1444 | 1470 → 1477.5 | 1560 → 1497 | +10.5 |
| WebKit · phone | 1366 → 1375 | 1401 → 1417 | 3320 → 3324 | +12 |
| WebKit · tablet | 1331 → 1369 | 1402.5 → 1405.5 | 3324 → 3328 | +5 |

| Sky | Chromium · desktop | WebKit · phone | WebKit · tablet |
| --- | --- | --- | --- |
| Sunny | 1472 → 1478 | 1411 → 1409.5 | 1405 → 1408 |
| Sunset | 1464 → 1470.5 | 1397.5 → 1421.5 | 3314 → 1405.5 |
| Night | 1461 → 1488.5 | 1409.5 → 1411.5 | 1391.5 → 1483.5 |
| Rain | 1484 → 1468.5 | 2373 → 2372.5 | 1388 → 1403.5 |
| Fog | 1469.5 → 1486.5 | 1396 → 1413.5 | 1388 → 1482 |
| Snow | 1469.5 → 1474 | 1377 → 1432 | 1408.5 → 1398 |

### Geometry in memory

| Viewport | Build | Median peak (MiB) | Highest peak (MiB) | Largest ride | After release (MiB) | Buffers left |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 60.81 | 77.96 | Osaka → Tokyo | 30.78 | 360 |
| Chromium · desktop | Scenery | 61.47 | 79.16 | Osaka → Tokyo | 30.98 | 404 |
| WebKit · phone | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.27 | 296 |
| WebKit · phone | Scenery | 49.24 | 65.20 | Kyoto → Nagoya | 15.47 | 340 |
| WebKit · tablet | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · tablet | Scenery | 49.24 | 65.21 | Kyoto → Nagoya | 15.48 | 342 |
| WebKit · landscape | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · landscape | Scenery | 49.24 | 65.21 | Kyoto → Nagoya | 15.48 | 342 |

| Viewport | Build | First pass peak (MiB) | Later peak (MiB) | Largest later ride | After each pass (MiB) | After each pass (buffers) |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 77.96 | 78.89 | Osaka → Tokyo | 40.06 | 479 |
| Chromium · desktop | Scenery | 79.16 | 80.26 | Osaka → Tokyo | 40.26 | 523 |
| WebKit · phone | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · phone | Scenery | 65.20 | 66.07 | Kyoto → Nagoya | 35.76 | 519 |
| WebKit · tablet | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · tablet | Scenery | 65.21 | 66.07 | Kyoto → Nagoya | 35.76 | 519 |

</details>

<details>
<summary>Results on the 58-train builds</summary>

### Across the network

| Viewport | Build | Frames | Median | p95 | p99 | Max | Over 50 | Boundary p95 | Boundary max |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 31,701 | 16.7 | 16.8 | 16.8 | 16.8 | 0 | 16.8 | 16.8 |
| Chromium · desktop | Scenery | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.7 | 16.8 |
| WebKit · phone | Main | 31,701 | 17.0 | 18.0 | 19.0 | 41.0 | 0 | 18.0 | 34.0 |
| WebKit · phone | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 37.0 | 0 | 18.0 | 34.0 |
| WebKit · tablet | Main | 31,701 | 17.0 | 18.0 | 19.0 | 37.0 | 0 | 18.0 | 34.0 |
| WebKit · tablet | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 43.0 | 0 | 18.0 | 32.0 |
| WebKit · landscape | Main | 31,701 | 17.0 | 18.0 | 19.0 | 53.0 | 1 | 18.0 | 32.0 |
| WebKit · landscape | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 58.0 | 1 | 18.0 | 33.0 |

| Viewport | Build | Drawing buffer | Submit p95 | Submit max | Median calls | Median triangles | Peak buffers |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 2560 × 1440 | 5.7 | 24.5 | 262 | 1,585,944 | 1,019 |
| Chromium · desktop | Scenery | 2560 × 1440 | 5.7 | 23.6 | 260 | 1,560,778 | 1,111 |
| WebKit · phone | Main | 390 × 844 | 6.0 | 36.0 | 144 | 543,644 | 865 |
| WebKit · phone | Scenery | 390 × 844 | 6.0 | 30.0 | 145 | 545,126 | 959 |
| WebKit · tablet | Main | 1024 × 768 | 6.0 | 29.0 | 146 | 544,216 | 873 |
| WebKit · tablet | Scenery | 1024 × 768 | 6.0 | 38.0 | 147 | 545,262 | 961 |
| WebKit · landscape | Main | 844 × 390 | 6.0 | 49.0 | 147 | 544,216 | 873 |
| WebKit · landscape | Scenery | 844 × 390 | 6.0 | 54.0 | 147 | 545,286 | 961 |

| Viewport | Build | Median board | Board p95 | First ticket | Max |
| --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 92 | 153 | 495 | 495 |
| Chromium · desktop | Scenery | 91 | 144 | 490 | 490 |
| WebKit · phone | Main | 98 | 195 | 630 | 630 |
| WebKit · phone | Scenery | 100 | 190 | 632 | 632 |
| WebKit · tablet | Main | 101 | 203 | 660 | 660 |
| WebKit · tablet | Scenery | 102 | 189 | 692 | 692 |
| WebKit · landscape | Main | 96 | 373 | 1079 | 1079 |
| WebKit · landscape | Scenery | 97 | 192 | 1087 | 1087 |

### Normal speed

| Viewport | Build | Ready | Cab | Fly | Outside | Arrival | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 1585 | 16.7 | 16.8 | 16.7 | 16.7 | 16.8 | 0 |
| Chromium · desktop | Scenery | 1483 | 16.8 | 16.7 | 16.8 | 16.7 | 16.8 | 0 |
| WebKit · phone | Main | 2514 | 18.0 | 18.0 | 18.0 | 18.0 | 21.0 | 0 |
| WebKit · phone | Scenery | 2529 | 18.0 | 18.0 | 18.0 | 18.0 | 20.0 | 0 |

| Ride | Camera | Start | Desktop | Phone | Tablet | Landscape |
| --- | --- | --- | --- | --- | --- | --- |
| Tokyo → Yokohama | Driver | 33% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Yokohama | Outside | 49% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Driver | 55% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Outside | 78% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Driver | 51.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Outside | 76% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Driver | 28.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Okayama → Takamatsu | Outside | 51.5% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Driver | 30.4% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Outside | 58.25% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |

| Layout | Build | Frames | Largest segment p95 | Longest frame | Over 50 |
| --- | --- | --- | --- | --- | --- |
| Desktop | Main | 5,400 | 16.8 | 50.1 | 1 |
| Desktop | Scenery | 5,400 | 16.8 | 16.8 | 0 |
| Portrait | Main | 5,400 | 18.0 | 41.0 | 0 |
| Portrait | Scenery | 5,400 | 18.0 | 49.0 | 0 |
| Tablet | Main | 5,400 | 18.0 | 55.0 | 1 |
| Tablet | Scenery | 5,400 | 18.0 | 44.0 | 0 |
| Landscape | Main | 5,400 | 18.0 | 50.0 | 0 |
| Landscape | Scenery | 5,400 | 18.0 | 48.0 | 0 |

### Fresh browser starts

| Viewport | Fastest | Median | Slowest | Median paired change |
| --- | --- | --- | --- | --- |
| Chromium · desktop | 1449 → 1457 | 1471 → 1481 | 1578 → 1599 | +5.5 |
| WebKit · phone | 1360 → 1377 | 1408 → 1398.5 | 3320 → 3336 | -6.5 |
| WebKit · tablet | 1367 → 1378 | 1385 → 1397 | 3316 → 3326 | +11.5 |

| Sky | Chromium · desktop | WebKit · phone | WebKit · tablet |
| --- | --- | --- | --- |
| Sunny | 1472.5 → 1517 | 1477.5 → 1389.5 | 1397 → 1486.5 |
| Sunset | 1468 → 1468.5 | 1407.5 → 2388 | 1378 → 1390.5 |
| Night | 1473 → 1476.5 | 1418 → 1394 | 1398 → 1391 |
| Rain | 1467.5 → 1478 | 1413 → 2004 | 1400.5 → 2358.5 |
| Fog | 1470 → 1482 | 1458 → 1384 | 1382 → 1390 |
| Snow | 1512 → 1479.5 | 1396 → 1397 | 1595.5 → 1420 |

### Geometry in memory

| Viewport | Build | Median peak (MiB) | Highest peak (MiB) | Largest ride | After release (MiB) | Buffers left |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 60.81 | 77.96 | Osaka → Tokyo | 30.78 | 360 |
| Chromium · desktop | Scenery | 61.47 | 79.16 | Osaka → Tokyo | 30.98 | 404 |
| WebKit · phone | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.27 | 296 |
| WebKit · phone | Scenery | 49.24 | 65.20 | Kyoto → Nagoya | 15.47 | 340 |
| WebKit · tablet | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · tablet | Scenery | 49.24 | 65.21 | Kyoto → Nagoya | 15.48 | 342 |
| WebKit · landscape | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · landscape | Scenery | 49.24 | 65.21 | Kyoto → Nagoya | 15.48 | 342 |

| Viewport | Build | First pass peak (MiB) | Later peak (MiB) | Largest later ride | After each pass (MiB) | After each pass (buffers) |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 77.96 | 78.89 | Osaka → Tokyo | 40.06 | 479 |
| Chromium · desktop | Scenery | 79.16 | 80.26 | Osaka → Tokyo | 40.26 | 523 |
| WebKit · phone | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · phone | Scenery | 65.20 | 66.07 | Kyoto → Nagoya | 35.76 | 519 |
| WebKit · tablet | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · tablet | Scenery | 65.21 | 66.07 | Kyoto → Nagoya | 35.76 | 519 |

</details>

<details>
<summary>Results on the 57-train builds</summary>

### Across the network

| Viewport | Build | Frames | Median | p95 | p99 | Max | Over 50 | Boundary p95 | Boundary max |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 31,701 | 16.7 | 16.7 | 16.8 | 100.0 | 2 | 16.8 | 16.8 |
| Chromium · desktop | Scenery | 31,701 | 16.7 | 16.7 | 16.8 | 16.8 | 0 | 16.7 | 16.8 |
| WebKit · phone | Main | 31,701 | 17.0 | 18.0 | 19.0 | 49.0 | 0 | 18.0 | 34.0 |
| WebKit · phone | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 40.0 | 0 | 18.0 | 29.0 |
| WebKit · tablet | Main | 31,701 | 17.0 | 18.0 | 19.0 | 73.0 | 2 | 18.0 | 44.0 |
| WebKit · tablet | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 40.0 | 0 | 18.0 | 32.0 |
| WebKit · landscape | Main | 31,701 | 17.0 | 18.0 | 19.0 | 77.0 | 3 | 18.0 | 38.0 |
| WebKit · landscape | Scenery | 31,701 | 17.0 | 18.0 | 19.0 | 37.0 | 0 | 18.0 | 30.0 |

| Viewport | Build | Drawing buffer | Submit p95 | Submit max | Median calls | Median triangles | Peak buffers |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 2560 × 1440 | 3.6 | 21.1 | 262 | 1,585,944 | 1,019 |
| Chromium · desktop | Scenery | 2560 × 1440 | 5.2 | 21.2 | 260 | 1,562,206 | 1,090 |
| WebKit · phone | Main | 390 × 844 | 5.0 | 44.0 | 144 | 543,644 | 865 |
| WebKit · phone | Scenery | 390 × 844 | 5.0 | 26.0 | 144 | 545,304 | 938 |
| WebKit · tablet | Main | 1024 × 768 | 4.0 | 23.0 | 146 | 544,216 | 873 |
| WebKit · tablet | Scenery | 1024 × 768 | 6.0 | 27.0 | 147 | 545,422 | 940 |
| WebKit · landscape | Main | 844 × 390 | 6.0 | 27.0 | 147 | 544,216 | 873 |
| WebKit · landscape | Scenery | 844 × 390 | 6.0 | 24.0 | 147 | 545,628 | 940 |

| Viewport | Build | Median board | Board p95 | First ticket | Max |
| --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 84 | 148 | 510 | 510 |
| Chromium · desktop | Scenery | 91 | 146 | 594 | 594 |
| WebKit · phone | Main | 95 | 198 | 643 | 643 |
| WebKit · phone | Scenery | 100 | 190 | 652 | 652 |
| WebKit · tablet | Main | 105 | 217 | 1108 | 1108 |
| WebKit · tablet | Scenery | 102 | 303 | 1126 | 1126 |
| WebKit · landscape | Main | 97 | 203 | 673 | 673 |
| WebKit · landscape | Scenery | 103 | 188 | 690 | 690 |

### Normal speed

| Viewport | Build | Ready | Cab | Fly | Outside | Arrival | Max | Over 50 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 1543 | 16.7 | 16.7 | 16.7 | 16.8 | 16.8 | 0 |
| Chromium · desktop | Scenery | 1587 | 16.8 | 16.7 | 16.7 | 16.7 | 16.8 | 0 |
| WebKit · phone | Main | 1410 | 18.0 | 18.0 | 18.0 | 18.0 | 20.0 | 0 |
| WebKit · phone | Scenery | 1473 | 18.0 | 18.0 | 18.0 | 18.0 | 22.0 | 0 |

| Ride | Camera | Start | Desktop | Phone | Tablet | Landscape |
| --- | --- | --- | --- | --- | --- | --- |
| Tokyo → Yokohama | Driver | 33% | 16.7 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Yokohama | Outside | 49% | 16.8 → 16.8 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Driver | 55% | 16.7 → 16.7 | 18.0 → 18.0 | 17.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Chiba | Outside | 78% | 16.8 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |
| Tokyo → Kofu | Driver | 51.5% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 17.0 → 18.0 |
| Tokyo → Kofu | Outside | 76% | 33.3 → 16.7 | 18.0 → 17.0 | 18.0 → 18.0 | 17.0 → 17.0 |
| Okayama → Takamatsu | Driver | 28.5% | 16.7 → 16.7 | 18.0 → 17.0 | 18.0 → 18.0 | 18.0 → 17.0 |
| Okayama → Takamatsu | Outside | 51.5% | 16.7 → 16.7 | 17.0 → 18.0 | 17.0 → 17.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Driver | 30.4% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 17.0 | 18.0 → 18.0 |
| Kushiro → Shibecha | Outside | 58.25% | 16.7 → 16.7 | 18.0 → 18.0 | 18.0 → 18.0 | 18.0 → 18.0 |

| Layout | Build | Frames | Largest segment p95 | Longest frame | Over 50 |
| --- | --- | --- | --- | --- | --- |
| Desktop | Main | 5,400 | 33.3 | 66.6 | 1 |
| Desktop | Scenery | 5,400 | 16.8 | 16.8 | 0 |
| Portrait | Main | 5,400 | 18.0 | 39.0 | 0 |
| Portrait | Scenery | 5,400 | 18.0 | 47.0 | 0 |
| Tablet | Main | 5,400 | 18.0 | 54.0 | 1 |
| Tablet | Scenery | 5,400 | 18.0 | 42.0 | 0 |
| Landscape | Main | 5,400 | 18.0 | 38.0 | 0 |
| Landscape | Scenery | 5,400 | 18.0 | 39.0 | 0 |

### Fresh browser starts

| Viewport | Fastest | Median | Slowest | Median paired change |
| --- | --- | --- | --- | --- |
| Chromium · desktop | 1480 → 1491 | 1620 → 1607 | 2083 → 1994 | +3.5 |
| WebKit · phone | 1399 → 1347 | 1445.5 → 1452.5 | 3026 → 3347 | +22.5 |
| WebKit · tablet | 1363 → 1400 | 1432 → 1451.5 | 3337 → 3348 | +14 |

| Sky | Chromium · desktop | WebKit · phone | WebKit · tablet |
| --- | --- | --- | --- |
| Sunny | 1625 → 1661 | 1465 → 1508.5 | 1435.5 → 2123 |
| Sunset | 1558.5 → 1580 | 1458.5 → 1466.5 | 1421.5 → 1432.5 |
| Night | 1628.5 → 1558.5 | 1417.5 → 1442 | 1416 → 1448 |
| Rain | 1615.5 → 1733 | 1449 → 1447.5 | 1416 → 1692.5 |
| Fog | 1620 → 1714.5 | 1420.5 → 1451 | 1682 → 1440 |
| Snow | 1703 → 1632.5 | 2133.5 → 2239.5 | 2374.5 → 1450 |

### Geometry in memory

| Viewport | Build | Median peak (MiB) | Highest peak (MiB) | Largest ride | After release (MiB) | Buffers left |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 60.81 | 77.96 | Osaka → Tokyo | 30.78 | 360 |
| Chromium · desktop | Scenery | 61.50 | 79.16 | Osaka → Tokyo | 30.97 | 400 |
| WebKit · phone | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.27 | 296 |
| WebKit · phone | Scenery | 49.23 | 65.20 | Kyoto → Nagoya | 15.47 | 336 |
| WebKit · tablet | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · tablet | Scenery | 49.23 | 65.20 | Kyoto → Nagoya | 15.47 | 338 |
| WebKit · landscape | Main | 48.46 | 65.23 | Kyoto → Nagoya | 15.28 | 298 |
| WebKit · landscape | Scenery | 49.23 | 65.20 | Kyoto → Nagoya | 15.47 | 338 |

| Viewport | Build | First pass peak (MiB) | Later peak (MiB) | Largest later ride | After each pass (MiB) | After each pass (buffers) |
| --- | --- | --- | --- | --- | --- | --- |
| Chromium · desktop | Main | 77.96 | 78.89 | Osaka → Tokyo | 40.06 | 479 |
| Chromium · desktop | Scenery | 79.16 | 80.26 | Osaka → Tokyo | 40.26 | 519 |
| WebKit · phone | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · phone | Scenery | 65.20 | 66.07 | Kyoto → Nagoya | 35.75 | 515 |
| WebKit · tablet | Main | 65.23 | 66.03 | Kyoto → Nagoya | 35.56 | 475 |
| WebKit · tablet | Scenery | 65.20 | 66.07 | Kyoto → Nagoya | 35.75 | 515 |

</details>

<details>
<summary>54-train builds, including the original camera and streaming checks</summary>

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

## Earlier frame times by line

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

</details>

## Reproduction

Build the main and scenery revisions in the chosen row separately with `Scripts/web.sh build`. Follow the [browser setup](TrackScenery.md#reproduce-the-comparisons). Set `BEFORE_ROOT` to the absolute path of the matching main checkout. Run the two `profile` commands in each checkout. Run the rest from the matching scenery checkout. The [normal-speed landmark test](TrackScenery.md#timings-at-the-photographed-locations) and the [second boarding test](TrackScenery.md#boarding-and-frame-times) have separate instructions. For the 54-train results omit `landscape` from the first loop. For a repeat run, use new filenames with the same `route-perf.mjs` command on desktop.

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

for DEVICE in desktop phone ipad landscape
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
        if [ "$DEVICE" = landscape ]
        then
            continue
        fi
        BUILD="$BUILD" REPORT="BuildLocal/passes-$DEVICE-$side.json" ROUTES="$NETWORK" node Web/route-buffer-checks.mjs
    done
    if [ "$DEVICE" = landscape ]
    then
        continue
    fi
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
