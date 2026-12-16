# kaitrain2 build review

## Fleet and 3D viewer · December 2026

### Bogies on curves

The browser ride now steers each bogie on 50 two-bogie passenger sets. The two articulated sets keep their shared pivots. I compared the change with `f2e6a15` on an M4 Mac using WebKit at 390 × 844. I ran the original build, the revised build twice and the original again. Each run used `BROWSER=webkit DEVICE=phone TRAINS=E233,885,Max16,KiHa40,E353,G1000,N700S,E5 FRAMES=74 node Web/fleet-profile.mjs`.

| Outside camera on the Tokyo–Yokohama shuttle | With fixed frames | With steering |
| --- | ---: | ---: |
| Median frame rate after warmup | 60 fps | 60 fps |
| Median of the 95th percentile frame times | 18 ms | 18 ms |
| Mean of the eight median triangle counts | 1,664,821 | 1,664,821 |
| Mean of the eight median draw counts | 258.1 | 262.6 |

The extra draws come mainly from the two kinds of guide links and the pickup shoes on the Ginza train. The two tilting sets need fewer draws with the new shared bogie meshes. This short replay measures desktop WebKit using a phone viewport. A physical device can have different memory and thermal limits.

The [running gear test](../Tests/SteeringTests.h) checks 912 bogies. It compares the rebuilt frames with the stationary model down to individual vertices and checks the wheel contact points against the rail centreline in both directions on an S-bend. The maximum permitted error is 12 mm for this test curve.

### Visible seats

On an M4 Mac I compared `ccc7b9e` with the same build filtering passengers by the camera frustum. The count below is the sum of `renderer.info.render.triangles` for one frame per view. Seven warm-up renders precede each capture. These are individual exterior views on route 22 at 31.7% of the trip.

| Capture set | Triangle count before | After | Reduction | Matching JPEG files |
|---|---:|---:|---:|---:|
| Chromium, 1250 × 740, five views per train | 57,267,691 | 42,535,161 | 25.7% | 25 of 25 |
| WebKit, 390 × 844 viewport, four reverse-trip views per train | 36,985,096 | 12,899,479 | 65.1% | 20 of 20 |

Both sets cover D51 1, 9633, N700S and E235. The desktop set adds C62, the phone-sized set adds E233. Looking across the D51 from beside the train, 80 seated people reached the GPU compared with 425 previously. Looking straight at the engine, all 253 seated people in range still fell inside the view. No avatar meshes or textures changed. A physical phone frame-rate measurement is still outstanding. `Web/seating-test.mjs` covers the projected margins, a shifted lens, turning the camera and empty buffers.

### Shiki-shima lounge

The 3D room tour draws a half-resolution estimate of contact shadows from the depth buffer, then filters the result against the full-resolution edges. It only allocates those targets on entering a room. The route renderer and the outside view skip the effect.

I compared the lounge with the shadow pass on, off, off and on again on an M4 Mac. Each run rotated the camera in alternating directions for 16 warm-up frames, then measured 74 animation frame intervals. The phone layout was 390 × 844 with a 748 × 1520 drawing buffer. Chromium returned a median and 90th percentile of 16.7 ms in all four runs. WebKit returned a median of 17 ms with a 90th percentile of 20 ms with the effect, 18–19 ms without. These timings cover short, warmed-up turns on the Mac. They do not measure physical iPhone graphics, initial shader compilation or performance during a ride.

### Steam motion and model switches

I compared the renderer at `8736d68` with rigid batching of the 20 moving links on the same steam meshes. The test ran `DEVICE=phone TRAINS=D51,C11,C62,8620 FRAMES=90 REPEATS=2 node Web/fleet-profile.mjs` on an M4 Mac, at 390 × 844. Both browsers drew the same triangle counts before and after.

| Steam model | Draw calls before → after | Live buffers before → after |
|---|---:|---:|
| D51 | 203 → 177 | 556 → 508 |
| C11 | 200 → 174 | 550 → 502 |
| C62 | 182 → 156 | 522 → 474 |
| 8620 | 192 → 166 | 554 → 506 |

The first version of the rig increased the time to switch trains. The renderer now releases the old train's geometry immediately and keeps its materials through the next draw so shared shaders stay linked. In the paired run, the median time to the first draw across the seven switches fell from 331 to 138 ms in Chromium and from 622 to 235 ms in WebKit. Frame rates were similar, around 60 and 58 fps respectively. The first D51 draw in a fresh renderer was slower in that run (845 to 2006 ms and 1544 to 1668 ms). That measurement varied substantially across runs. These are short desktop tests with a phone-sized canvas.

I also compared 12 fixed showroom views of the D51, C11 and 9600, including three crank positions with the cylinders exposed. Each pair of JPEGs differed by less than 0.021 per colour channel on average on a 0–255 scale. The browser test checks the resulting vertex positions against the individual link transforms on both sides of every steam engine.

### Mini-Shinkansen and Tsubame seat detail

I compared the new seat rendering with `3cdee0e` using `DEVICE=phone TRAINS=E3,E6,E8,800 FRAMES=50 node Web/fleet-profile.mjs`. The outside camera, journey, weather and rider load stayed the same. Each row is a short 390 × 844 Chromium run on an M4 Mac. Both builds averaged 60 fps after warmup. The gain here is less work for the renderer, measured independently of frame rate. Phone size is a viewport setting. Physical phone GPU performance and sustained frame times still need device tests.

| Model | Draw calls before → after | Triangles before → after |
|---|---:|---:|
| E3 | 235 → 206 | 1,642,488 → 1,168,228 |
| E6 | 221 → 198 | 1,491,378 → 1,070,658 |
| E8 | 232 → 210 | 1,546,318 → 1,091,622 |
| 800 | 234 → 210 | 1,796,697 → 1,324,729 |

I inspected the 800 with its seats turned and compared nine 1152 × 752 showroom captures of the E3, E6 and E8 before and after the change. The close rows kept their woven covers, handgrips and wood trim. In each capture fewer than 0.02% of the decoded colour samples changed by more than 15 levels on the 0–255 scale. The web tests exercise turning, motion around curves, the changeover distances and the fully hidden case.

### Longer commutes

I checked the approaches to all 51 short routes after lengthening the E233 and E235. Five routes needed room for the longer commuter trains. Twelve more had a bridge or tunnel too close for a player switching from a shorter train to a 16-car set. Both directions now leave the outer three cells clear. The automated check covers 2,585 possible saved distances across the routes, including old tickets. `ALL_LENGTHS=1 node Web/route-checks.mjs` also built all 833 current route and distance combinations in both directions, checking 54,952 cells.

I compared the sliding door batches against `9895ef9` with the same 10-car E233 and 11-car E235. In Chrome on the M4 Mac I ran `TOUCH=1 REPEATS=2 TRAINS=E233,E235,N700S,E2,100 FRAMES=90 node Web/fleet-profile.mjs`. Both builds averaged 60 fps in this short, sunny exterior view. The 390 × 844 drawing buffer simulates a phone viewport. These are desktop GPU results.

| Train | Draw calls before | Draw calls after | Triangles in both |
|---|---:|---:|---:|
| E233 Shonan | 319 | 255 | 1,759,922 |
| E235 Yamanote | 255 | 217 | 1,655,099 |
| N700S | 285 | 221 | 1,515,881 |
| E2 Yamabiko | 260 | 235 | 1,493,192 |
| 100 Series Grand Hikari | 350 | 291 | 1,804,737 |

The showroom comparison used 56 pairs of 920 × 580 Chrome frames across these five trains, Doctor Yellow and ALFA-X. Of 29,881,600 pixels, 107 changed by more than 30 levels in any RGB channel, mostly at one vertical door edge on the E233. The browser checks also compare sliding vertices to the original door transforms and reject idle uploads.

### Earlier fleet checks

I checked the [700 Series leaving a tunnel](Fleet.md#coming-out-of-a-tunnel) in both directions, by day and at night. Each end uses its own position on the route. For a performance comparison against `7b712c8`, I ran `TOUCH=1 SKY=2 TRAINS=700,N700S,E5,D51,E233,OM400,E956 FRAMES=64 REPEATS=2 VIEW=fleet Scripts/web.sh profile` and repeated with `SKY=0`. At night, the glow added one draw call and 4–48 triangles per frame in the measured view. In sunshine the counts stayed the same. On the second pass all seven trains averaged 60 fps over 64 frames, with a 95th percentile frame interval of 16.7–16.8 ms in Chrome at 390 × 844 on the M4 Mac. This test uses a mobile viewport on desktop hardware.

The [E956](Fleet.md#two-ends-of-the-alfa-x) has different cab positions and separate window strips. The 500 Series and E6 use arched roofs. A head-on camera revealed that the wheelhouse liner protruded through the 500 Series nose. The revised liner tapers around the front truck. Native tests intersect its edges with the actual nose triangles on all 18 Shinkansen at three lengths.

With the two-door N700S and the revised noses, `TOUCH=1 REPEATS=2 VIEW=fleet Scripts/web.sh profile` measured 14 models on the same sunny stretch between Tokyo and Yokohama. Chrome on an M4 Mac used a 390 × 844 drawing buffer. Each sample covers 104 display intervals after 16 warm-up frames. The median interval was 16.7 ms and the 95th percentile was at most 16.8 ms. On the second pass, each train used the same number of live GPU buffers as on the first pass. These figures apply to the tested Mac and viewport. Physical Apple phones and tablets still need testing.

Combining the painted panels on each rigid part reduced the draw count while keeping the geometry. Each triangle still uses its own paint colour, roughness and metalness. The before and after columns show the median calls per frame in the same test.

| Train | Cars in ride | Separate paint | Batched paint | Median triangles |
|---|---:|---:|---:|---:|
| N700S | 16 | 303 | 285 | 1,514,241 |
| 300 Series | 16 | 305 | 287 | 1,634,337 |
| E1 Max | 12 | 266 | 246 | 1,853,782 |
| E956 ALFA-X | 10 | 237 | 227 | 1,240,344 |
| 500 Series | 8 | 216 | 200 | 1,135,970 |
| E6 Komachi | 7 | 207 | 195 | 1,129,322 |

In a separate 2560 × 1440 run, the E233, N700S, E956, D51, E1, E6 and 500 Series each averaged 60 fps over the same short test. This measures a warmed-up view on one stretch of track. It excludes initial loading, station departures and changes of weather.

The paint comparison used 26 daylight, 24 night and 24 rain views at 960 × 540 and eight 1024 × 768 frames of the E5 in the factory. WebKit rendered the rain test and Chrome rendered the others. Of the 82 pairs, 70 matched pixel for pixel. Across the eight stages of the factory comparison, only five pixels changed, by at most 10 levels per colour channel. The fleet test checks the panel vertices, material assignments, clear coat and order of the paint sweep for every train.

The [seven inspection views](Fleet.md#inspect-a-train) use the same meshes as the browser rides. The [cab captures](Fleet.md#reading-the-cab) show the shop speed test in Chrome. The [wet N700S](Captures/N700S-rain.jpg) shows a WebKit ride. Cabin proportions, some equipment and the shared track gauge are adapted for the game. See the [photo references](../Art/SOURCES.md) for the real vehicles.

For the WebGL batching comparison, the camera followed the train from outside on the Tokyo to Yokohama short ride. Chrome on an M4 Mac used a phone-sized 390 × 844 drawing buffer. The median number of draw calls fell from 377 to 281 on the N700S and from 268 to 216 on the E233, with the same number of triangles for each train. These measurements isolate the change in `f5f08f4`. They don't predict frame rates on an iPhone.

The cab checks trace lines from the driver's eye to the speed scale and handles through the actual body mesh at three nose lengths. They also check the forward view over the GSE and VSE observation lounges. Browser checks cover the instrument's position against the ride controls at nine screen sizes for each train.

The review entries below describe earlier builds. The Fly, factory and roster captures have been refreshed. Other historical comparisons retain the original visuals.

## Map, curves and longer trains · December 2026

The [starter E233](Captures/E233-Tokyo.jpg), [16-car N700S](Captures/N700S-Tokaido.jpg) and [12-car E7](Captures/E7-Senmo.jpg) are Fly camera frames from the browser renderer. The three shots use the short Tokyo to Yokohama ride at 86%, the Tokaido Shinkansen at 26% and the Senmo Line at 50%. The E7 is a player choice for that line. Rolling stock placement in kid mode is unrestricted.

### First visit

These are medians of three runs of each build on the same M4 Mac. Chrome used a fresh profile, a 390 × 844 viewport, an empty cache and a local server with 10 Mbps download speed and 65 ms latency. The test waits for the Tokyo Bay map and ticket photo before tapping Drive. The cab time includes the initial map visit.

| Milestone | Before · `2ac0e18` | After · `9f53491` |
| --- | ---: | ---: |
| Map controls available | 4.40 s | 0.45 s |
| Local map and ticket photo | 5.33 s | 1.38 s |
| Tap Drive to cab controls | 22.86 s | 16.82 s |
| Launch to cab controls | 28.25 s | 18.24 s |
| Resources through cab opening, before HTTP compression | 33.48 MB | 21.46 MB |

Run `VIEW=loading REPEATS=3 Scripts/web.sh profile` to repeat the test. Weather can change the audio files requested. On GitHub Pages, three returns to the same train in one session required no new downloads. From the tap to the second frame with cab controls, Chrome took 56 to 65 ms. After a page reload with cached files it took 699 ms.

### Map gestures and visual checks

The map profile sends three input events per frame. At 390 × 844 in WebKit, median intervals while dragging the starter map fell from 84 to 17 ms and wheel zoom from 117 to 17 ms. The 51-line map went from 67 to 17 ms for dragging and from 35 to 17 ms for zoom. At 1180 × 820 the new build measured 17 ms in all four cases. The idle map requested zero frames during each 350 ms observation. These tests use the Mac's GPU. They do not measure heat or battery life on physical phones and tablets.

The pinch test sent three pairs of touch moves per frame on both maps at phone and tablet sizes. Each 100-frame sequence produced 100 redraws with a median interval of 17 ms. On a hosted Tokyo to Yokohama drive in rain, phone-sized WebKit recorded 4,288 intervals at normal speed. The median was 17 ms, the 95th percentile was 18 ms and the longest interval was 26 ms.

The final map pass grouped streets by width and direction and reused projected track points. In a separate 1180 × 820 Chrome run with sixfold CPU slowdown, median time in the drawing callback during a drag fell from 2.2 to 0.9 ms in Tokyo and from 6.6 to 2.8 ms on all 51 lines. Across 960 frames of dragging, wheel zoom and pinching, two intervals exceeded 25 ms. The GPU ran at normal speed. Repeat with `VIEW=map TOUCH=tablet CPU_SLOWDOWN=6 FRAMES=160 Scripts/web.sh profile`.

On the shared Nagoya to Kyoto section, four of five WebKit taps on the highlighted arrow previously chose the longer Tokyo to Osaka ticket. After giving the arrow priority over the rails beneath it, all five selected the highlighted route in both engines. The map tests check this after zooming.

In Fly view the 16-car N700S went from 630 to 333 median draw calls in the same phone-sized replay. Both runs rendered about 1.54 million triangles per frame. The renderer shares the meshes of matching coaches and wheelsets while keeping each car on its own stretch of rail.

The build checks all 13,441 track and coastline points, terrain elevations, texture coefficients, sky lighting and passenger meshes. Both browsers compared the decoded material textures with the original art. All 72 ride images matched the build before the latest terrain and texture packing. Those checks used the E233, N700S, E5 and C11 at three distances in Driver, Outside and Fly, with daylight in Chrome and snow in WebKit.

The curves follow smoothed railway traces. The station approaches stay straight. Tests cover all 51 routes, both directions and 833 route and distance combinations, including short rides scaled for fast trains. The long Shinkansen use the same bogie spacing and per-car geometry throughout each ride. The abbreviated train in the assembly hall and the company fleet retain their shorter formations.

## Tokyo to Yokohama and the train shop · December 2026

[Watch the E5 purchase](https://weston.github.io/kaitrain2/Trainworks.mp4) from a test save in the browser game. This 1280 × 720 recording includes the purchase, the full real-time assembly with sound, and the selected ticket. In [the E4 reveal on a landscape phone](Captures/E4-delivery.jpg), the shorter playback bar leaves the nose visible. The factory uses the shared machinery described below.

The E233 [before](Captures/E233-seats-before.jpg) and [after](Captures/E233-seats.jpg) views use the same inspection camera down the aisle. The collar fit now leaves the chin intact and the hands rest on the lap. Distant passengers use fewer triangles from their own meshes. Four base characters still repeat. This inspection angle is outside the three kid-mode cameras.

Both Chromium and WebKit bought all 47 additional trains in fresh test profiles. Tests covered reloading the game during assembly, skipping it, returning to a saved ride, and buying a train offline.

On the M4 Mac the 1440p Chromium factory profile sampled 110 frames per shot. Median frame intervals were 16.7 ms in all five shots. Welding had the longest interval at 50 ms. A separate WebKit run on the hosted starter ride used a 390 × 844 touch viewport. The four 240-frame samples each measured a 17 ms median and an 18 ms 95th percentile. Physical iPhone and iPad performance, thermal behaviour and storage pressure remain unverified.

## Ride comfort and winter line · December 2026

The camera test replays five rides at mixed 60, 90 and 120 Hz frame intervals. It measures the eye, aim and up direction in the moving car's coordinates. In the first seat test at 282 km/h the old image moved about 37 mm across the carriage. A straight-track frame could deviate by 646 mm from the expected travel. After removing artificial sway, aligning the up vector with the carriage and sampling the unused fraction of a physics tick, movement relative to the carriage measured below 0.001 mm and straight-track error below 0.1 mm. This measures transforms. Comfort still depends on the screen, frame rate and viewer.

[C11 at departure](Captures/C11-Snow.jpg) and [Kushiro River](Captures/Kushiro-River.jpg) are Chrome captures. [JR Hokkaido's photographs](https://www.jrhokkaido.co.jp/global/english/train/guide/sl.html) informed the tank engine profile, round headboard and open marsh setting. The side piping and connecting rods read well at train height. Snow banks, smoke, tree variation and distant marsh terrain still need work. Two 2560 × 1440 Chrome passes on the development M4 with `VIEW=winter REPEATS=2 Scripts/web.sh profile` recorded p95 frame intervals of 16.7–16.8 ms at 1×, 8×, 32× and 96×.

## Precision stops · December 2026

The [Osaka approach](Captures/Precision-Osaka.jpg) shows the N700S braking in the Chrome build. The black rings, plates and off-track cantilever take their visual cues from the [Nagoya example](https://isok.jp/rail/term/term_re/stoppos.htm) and [Japanese railway signage](https://www.hoan-supply.co.jp/products/railway/). The diamond, companion square and their placement are simplified for play. The game uses fictional scoring tolerances. The cab surround still needs trim, reflected light and surface detail.

The first timing pass caught a 150 ms interval at the first input. The build now renders a frame before showing the lever. Two passes of `VIEW=arrival REPEATS=2 Scripts/web.sh profile` on the development M4 took 1.89 and 1.27 seconds to reach the controls at 2560 × 1440. Chrome recorded 240 frame intervals per phase for station entry, brake release and the final alignment. All six samples had a 16.7–16.8 ms 95th percentile and a maximum of 16.8 ms.

Touch tests in Chrome and WebKit tried an early stop, a retry, rotation, a reload, a three-star arrival and automatic hand-off on the way back. Desktop tests used keyboard events and an emulated standard gamepad. Physical iOS devices and physical controllers remain untested.

## Trainworks · December 2026

The [assembly hall](Captures/Trainworks.jpg) and [welding shot](Captures/Trainworks-welding.jpg) are real-time renders from the N700S test in Chrome. [Nippon Sharyo’s production photographs](https://www.n-sharyo.co.jp/business/tetsudo/making/maiking.htm) informed the wheel installation, underframe details, overhead lifting gear and industrial palette. The model and textures are original or use existing licensed materials. The photographs are reference only.

The follow-up pass corrected the sign orientation, opened the suspended forks above the deck, brought the arc to the width of each body and added contact shading, journal covers, dampers, air suspension and piping. The 18-second sequence compresses and stylizes assembly. Train families share its machinery, the cabin is already fitted, and some rods and bodywork meet imperfectly. The gallery windows and work areas repeat, the floor reflects a subset of objects and there are no people on the work floor. The test course has invented terrain. The [comparison](Captures/Trainworks-results.jpg) shows measured game speeds and braking distances.

On the development M4, `VIEW=factory REPEATS=2 Scripts/web.sh profile` measured 110 intervals per shot with a moving camera at 2560 × 1440. Two Chrome runs took about 1.36 seconds each to enter from a locally served map. The p95 across the five shots was 16.7–16.8 ms. Two `VIEW=fuji` runs with the revised underframes also recorded 16.7–16.8 ms p95 at 1×, 8×, 32× and 96×. These samples exclude the loading screen, the very first frames after a cut and sustained physical phone use.

## Inland Sea · December 2026

The browser [Sunrise screenshot](Captures/Seto-Sunrise.jpg) is an in-game camera at 39.43 km on the outbound Okayama service. The [bridge operator’s route guide](https://www.jb-honshi.co.jp/english/customer_index/guide/route-guide/use_d.html) supplied bridge and main-span lengths. The [Minami Bisan drawing and photographs](https://www.jb-honshi.co.jp/english/corp_index/technology/introduction/introduction_minamibisan.html) guided the double deck, truss panels and tower bracing. The [Kagawa exhibition](https://www.pref.kagawa.lg.jp/kouryu/park/setooohashi/tenjimokei_en.html) informed the grade and clearance treatment. Artist-built vessels draw on the proportions and deck layouts in [Shikoku Kisen’s fleet](https://shikokukisen.com/about_ship/) and [Imoto’s container ships](https://www.imotoline.co.jp/news/202611241501715/).

The six major crossings stand out as three suspension bridges, two cable-stayed bridges and a deep truss section. Island positions, supporting spans, highway access, rooms and rolling stock remain approximations. The sea mirrors selected objects with a lower-resolution pass and uses a modeled shadow under the highway. Fine cables shimmer at distance. Villages repeat a few plans, island vegetation relies on flat tree images at distance and the shipping lanes are scripted. The game does not reproduce an exact engineering alignment or a live marine timetable.

On the development M4, `VIEW=seto REPEATS=2 Scripts/web.sh profile` measured a moving chase view at 2560 × 1440. Chrome recorded 264 frame intervals per speed in each run at 1×, 8×, 32× and 96×. A repeatable 83 ms stall at the first city after the crossing came from compiling scenery for the paint reflection. Preparing that pass before departure gave a p95 of 16.7–16.8 ms, a longest interval of 33.3 ms and no intervals above 50 ms in either repeat. Local loading to a running train took 1.66–1.67 seconds. This test used desktop graphics and local assets.

## Steelworks · December 2026

The [rolling mill](Captures/Tokyo-works.jpg) and [night shift](Captures/Tokyo-steel.jpg) are in-engine captures with two furnaces. The [Kimitsu works overview](https://www.nipponsteel.com/company/publications/works_brochure/east_nippon_kimitsu_en.pdf#page=2) provided a visual reference for the arrangement of sheds, pipes, stacks and storage. The larger industrial complex is compressed into a single fictional city block. The volumes, conversion rate and buyers are game rules. The crane moves slabs between rollers, with heat reflected on the apron. The hall still has repeated bays and limited interior detail. The pillar shadows and reflections are approximations. The public road and railway are modeled, while the mill itself is viewed from the train or a flying camera.

On the development M4, `VIEW=yard REPEATS=2 Scripts/web.sh profile` opened a Creative company, ordered an EF210 and visited Tokyo with two active furnaces. Chrome rendered 264 intervals per lighting preset per run at 2560 × 1440. Day, sunset, night and rain each measured 16.7–16.8 ms p95 with no interval over 50 ms. Local scene load took about 1.1 seconds. These results measure a stopped train and an operating yard. They exclude internet download times and physical phone thermal limits.

## Under the mountains · December 2026

The [tunnel](Captures/Tokaido-tunnel.jpg) and [track](Captures/Tokaido-rail.jpg) are captures from the browser game. The test camera sits at 137.193 km and 129.89 km on the Tokyo to Osaka line. The covered portals and concrete lining draw on [JRTT construction examples](https://www.jrtt.go.jp/english/asset/Railway%20Construction.pdf#page=29) and [Shinkansen hood photographs](https://www.jstage.jst.go.jp/article/jsmeb/49/3/49_3_761/_pdf#page=2). The repeatable portal shape, rounded numbers, fixed lighting intervals and uniform wall wear remain visible simplifications. The signs count stretches of tunnel in the game survey. They do not represent official Japanese tunnel names or surveyed lengths.

The shared rail profile follows the dimensions in [Nippon Steel’s JIS 60 kg section](https://www.nipponsteel.com/product/catalog_download/__icsFiles/afieldfile/2026/06/05/K003en.pdf#page=7). Browser fastener shapes use the [Kowa ballast track illustrations](https://www.kowakasei.co.jp/dcms_media/other/kidou2505.pdf#page=3) as a visual reference. The game uses one track gauge throughout. Narrow gauge and slab construction remain open. High detail adds small angular stones over scanned gravel. The train casts dynamic shadows in this mode.

The M4 Chrome test described below initially showed one 217 ms interval at 96×. It did not repeat during tracing. After pooling sign materials and preparing their shaders, two full repeats measured 16.7–16.8 ms p95 across the four speeds, 33.3 ms maximum and zero intervals over 50 ms. Trip setup took 1.24 seconds on loopback. The headlight exposure was tuned after these samples.

The browser tests render seven seconds of stereo in Chrome and WebKit. They check the platform, door transient, running sounds, channel separation and pause. Both produced a peak below 0.69 on a full scale of 1. Tests also check both directions on every corridor, listener position at portals, actual offline decoding of all eight recordings, NPC traffic proximity and the drop in pitch as a train passes a stationary camera. This is a layered sound design. A measured acoustic survey and physical speaker listening tests remain open.

## Shizuoka photo run · December 2026

The [2560 × 1440 shutter output](Captures/Tokaido-Fuji.jpg) comes from the first company N700S. Open Mt Fuji on the train card and confirm the preview. The [JR Central Shizuoka photographs](https://global.jr-central.co.jp/en/onlinebooking/contents/hello_shizuoka/) informed the snow channels, bluish distant slopes and clipped tea rows. The silhouette comes from a coarser grid than the real summit. Important differences remain in the repetitive tree line, low-frequency clouds, front wheel exposure and lack of fine lineside infrastructure. The scene is a geographic interpretation of this area.

On the development Apple M4 with Chrome 158.0.8127.108, `VIEW=fuji REPEATS=2 Scripts/web.sh profile` starts a moving N700S near 126.4 km. It samples 264 frame intervals per speed on a 2560 × 1440 WebGL buffer. The first tunnel previously showed a 333 ms interval. After avoiding HDR background conversion and preparing scenery shaders, both repeats reported 16.7–16.8 ms p95 for each of 1×, 8×, 32× and 96×. Neither repeat had a travel interval over 50 ms. The 1.15–1.16 s local load at the start of each run is separate. These headless samples exclude downloading, other GPUs and sustained mobile use.

## Passenger experience · December 2026

[Occupied N700S carriage](Captures/N700S-coach.jpg) and [touch seat picker](Captures/Seat-map.jpg) from local Chrome runs. The new interior was checked against [N700S ordinary-class interior photographs](https://style.design-the-sight.com/?p=3416). The four-car game train uses an offset aisle, blue woven cushions, antimacassars, folding trays, power sockets, luggage racks, overhead lighting and next-stop displays. The door and seat tap sequence, moving aisle, portrait and landscape layouts, seat swap, browser reload and trip resume passed in Chromium and WebKit using isolated profiles.

The seated population is tied to the manifest. The visible boarding queue samples up to eight riders at one door. There are four close-up outfits. Repetition, short walking cycles, occasional hair or clothing intersections, simplified window reveals and uneven interior shadows are still visible. These are game captures. The browser results do not establish photographic realism or sustained frame rates on physical iOS hardware.

`VIEW=aisle Scripts/web.sh profile` exercised the occupied second car on the Tokyo–Osaka service with 212 riders. On the same Apple M4 and Chrome 158.0.8127.108, the WebGL drawing buffer was 2560 × 1440. The test measured 264 animation intervals per clock setting and checked that the selected speed remained active. P95 was 16.7 ms at 1×, 16.7 ms at 8×, 16.8 ms at 32× and 16.7 ms at 96×. These are callback intervals. They do not capture GPU completion or input latency.

## Station districts and moving browser profile · December 2026

These are [day](Captures/Tokyo-streets.jpg) and [night](Captures/Tokyo-night.jpg) renders of the Tokyo departure in WebGL. We used the [station in daylight](https://4travel.jp/travelogue/10467779) and [Marunouchi at night](https://4travel.jp/travelogue/10985189) for comparison. Apartment balconies, shopfronts, utility routes and office towers now break up the horizon. The skyline changes with the town's development. The street grid, passing traffic and silhouettes are still repetitive. The game compresses the rail approaches into one or two tracks and uses an illustrative city layout. The scene falls short of photographic realism.

On Apple M4, headless Chrome 158.0.8127.108 reported a 2560 × 1440 drawing buffer. The 20 m start used an N700S at 278 km/h, high quality, daylight and an exterior chase camera. `Scripts/web.sh profile` sampled 264 consecutive animation frame intervals at each speed on the Tokyo to Osaka service. The full transition from the map to driving took about 0.91 seconds in this run.

| Clock | Median | p95 | Slowest |
| --- | ---: | ---: | ---: |
| 1× | 16.7 ms | 16.7 ms | 33.4 ms |
| 8× | 16.7 ms | 16.8 ms | 49.9 ms |
| 32× | 16.7 ms | 16.7 ms | 16.8 ms |
| 96× | 16.7 ms | 16.7 ms | 16.8 ms |

A prior cold run had a 750 ms stall at 8×. Textures and terrain shaders now initialize before departure. Three diagnostic repeats at 1×, 8× and 96× showed no intervals longer than 50 ms during the sampled sections. Driver caches can affect the result. These browser callback intervals exclude initial loading, do not isolate GPU execution and do not establish sustained performance on other devices. Physical iOS and Windows gaming hardware still need testing.

## N700S and station review · December 2026

The Japan captures show the [Tokyo platform](Captures/Tokyo-platform.jpg), [N700S in the countryside](Captures/N700S-chase.jpg) and [driver's seat in rain](Captures/N700S-rain.jpg). These are frames from the game. The station layout and skyline are fictional. The vehicle uses a short game formation.

Compared with the [N700S J30 reference](https://commons.wikimedia.org/wiki/File:JR_Series-N700S-J30_Nozomi-4.jpg), the new windshield, blue bands, shoulder lamps, underbody shading and weather reflections read more clearly than in the first model. The front profile still needs a closer study of the shoulder breaks. Piers, apartment fronts and vegetation repeat, and platform travelers lack natural movement. The field network has limited terrain relief. The station and interior need finer materials, varied lighting and weathering. The result falls short of the photographic target.

A fresh native Mac profile of the Midori route on Apple M4 used 2560 × 1440 render targets. Each result covers 90 frames after ten warm-up frames. The serial time includes a wait for GPU completion.

| View | Median GPU | GPU p95 | Median serial | Serial p95 |
| --- | ---: | ---: | ---: | ---: |
| Platform | 7.26 ms | 7.65 ms | 8.09 ms | 9.02 ms |
| Driving | 6.25 ms | 6.54 ms | 7.05 ms | 7.32 ms |
| Chase | 7.80 ms | 8.77 ms | 8.87 ms | 9.99 ms |
| Company | 7.91 ms | 8.68 ms | 9.56 ms | 11.00 ms |

The web tests use Chrome and Playwright WebKit on this Mac. They check camera controls, a rain capture, dispatch and resuming a saved flight. Mobile viewports exercise touch input and local JPEG downloads. Hardware testing on iOS and in Windows Unreal remains open.

## Prior verification on the development machine

The local machine reported macOS 27.2, Apple M4 with 10 GPU cores, 16 GB shared memory, Apple Clang 21 and a 1920 × 1080 display. Full Xcode, Epic Games Launcher and Unreal Editor were absent. The Unreal launcher preflight reports missing Xcode, Mac/Build.sh and UnrealEditor. The UE module, generated materials, packaged game, Windows GPU behavior and physical controllers remain unverified.

| Check | Result |
| --- | --- |
| Portable C++20 suite | Train round trips, invalid input, preview and undo, sketches, doors, assisted and manual boarding, braking, speed limiting, end stop, deterministic geometry and finite mesh data passed |
| Address and undefined-behavior sanitizers | Shared suite passed |
| Windows cross-compile | MinGW-w64 produced a PE32+ x86-64 test executable. Execution and MSVC compilation remain pending |
| Native Mac smoke | Launched a window, replayed drawing strokes, entered a description, previewed, saved, loaded, boarded, ran Auto, changed views and returned |
| Model check | Synthetic holdout of 3,000 examples gave 63.5 cm mean absolute nose-length error and 130.6 cm at the 90th percentile. No measured accuracy on children's drawings |
| Asset validation | Checked SHA-256 for the HDR sky and all downloaded surface maps |

### Instrumented rendering

The Mac Metal test rendered to 2560 × 1440 textures. For each view it discarded 10 warm-up frames and measured 90 frames, including a GPU completion wait per frame. The test uses one sample per pixel, no on-screen event loop, no HUD and no present. The normal Mac window requests 2× MSAA. The captures below are separate runs. These numbers cannot establish in-game frame rate or Unreal performance.

| View | GPU median | GPU p95 | Serial frame median | Serial frame p95 |
| --- | ---: | ---: | ---: | ---: |
| Platform | 6.59 ms | 7.09 ms | 7.49 ms | 8.09 ms |
| Driving | 6.01 ms | 6.42 ms | 7.00 ms | 7.45 ms |
| Chase | 7.00 ms | 7.86 ms | 10.31 ms | 11.72 ms |

## Visual acceptance remains open

The Mac capture command renders the actual shared geometry through SceneKit. UI shots come from the native view snapshot with the running AppKit panels drawn on top. They are not Unreal captures. No concept art stands in for gameplay.

[Tokyo Station E5 reference](https://commons.wikimedia.org/wiki/File:Shinkansen_E5_at_Tokyo_Station_2025-03-13.jpg) shows long continuous reflected bands, recessed panels, a dark laminated windshield and clear shadow gradients below the canopy. kaitrain2 approximates the major profile, scale and color break. The body still needs subtler contours, material variation, fixtures, proper sill and roof transitions, and more convincing contact shadows. The graphic quality falls short of that photograph.

| View | Evidence and remaining work |
| --- | --- |
| [Platform](Captures/StationUI.png) | Bilingual signage and doorway now read correctly. The station and depot rely on repeating parts. Vary concrete joints, weathering, cables, fixtures and overhead construction. |
| [Studio](Captures/CreatorUI.png) | Full-size preview shows the long blue design. The full consist extends beyond the field of view. Add a dedicated whole-train framing option. |
| [Cab](Captures/DriverUI.png) | Driver sees the route and moving needle. The adjacent display bars are decorative. Replace them with useful live instrumentation. Windshield mullion and wiper geometry need finer scale. |
| [Interior](Captures/aisle.png) and [window](Captures/seat.png) | Lead-car aisle and view out work. Shell and seats need trim, upholstery scans, richer lighting and curved surfaces. Window reflections from inside are absent. |
| [Exterior](Captures/custom.png) and [trackside](Captures/trackside.png) | Roof equipment and the changed silhouette are visible. Some poles still pass through the foreground. Paddies, distant mountains and houses expose repetition and flat shading. The short route needs convincing horizon occlusion. |

Reproduction uses `Scripts/mac.sh capture`, `Scripts/mac.sh smoke` and `Scripts/mac.sh profile`. For Windows acceptance, capture the same shot list in the actual UE build, review motion at speed and capture Unreal Insights plus GPU timings at 1440p. The target is 16.67 ms per frame at 60 FPS.

## Fleet expansion

The [model picker](Captures/FleetUI.png) uses native renders of 13 designs. The Mac smoke test selected each series, saved it to an isolated slot, selected a different model, reloaded the slot, boarded and drove with Auto. The C++ suite exercised 39 model and front-length combinations, plus car spacing, deck selection, audio samples and migration. It passed with address and undefined-behavior sanitizers. The current Windows test executable was cross-compiled only. Unreal still needs separate validation.

The comparison pass covered all 13 exteriors and driving views. It led to tapered side bands, smoother lower body sections around the wheelsets and a revised distance calculation on curves. See the [E235 aisle](Captures/E235-aisle.png), [KiHa 40 cab](Captures/KiHa40-cab.png), [Sunrise upper berth](Captures/285-upper.png) and [E4 lower window](Captures/E4-lower.png). The instrument layout, extra closed doors, simplified coach shell transitions and fixed boarding point still need work. These models suit the short test line and remain below the photographic target. The timing table above is the original E5 baseline.

## Midori Railway company slice

The Mac smoke run used the actual studio and company commands, bought the connection, ran a custom two-car E235, reinvested in the E4 and E5, switched between a seat, the return cab and automatic operation, and exchanged the first train at a station. A second process loaded the saved company, rode the second service and recorded additional ticket sales. The renderer-independent suite verifies demand, progressive boarding, fare locking, pause, handoff, changing days, bidirectional trips for all 13 families, trade-ins and transactional save validation. Clang, address and undefined-behavior sanitizer runs passed. MinGW cross-compilation passed. Unreal and Windows runtime validation remain pending.

| Native capture | Inspection |
| --- | --- |
| [Two passing trains](Captures/PassingUI.png) | The E235 and Max E4 run simultaneously with independent paint, speed, riders and position markers. Trees can interrupt the aerial view. |
| [Hinode](Captures/HinodeUI.png) | Neighborhoods appear at the delivery thresholds. The identical roof modules, ground repetition, simple temporary houses and empty platforms remain conspicuous. |
| [Return cab](Captures/ReturnCab.png) | The tail cockpit faces the track back toward Aobane. The view stays level after camera changes. Instruments and lighting need further detailing. |
| [Station exchange](Captures/ReplacedTrain.png) | The new service and retiring design on the test line are both visible. Passenger boarding is represented by the counts and working lead door. No crowd or physical factory assembly is depicted. |

The same offscreen Metal test described above with three company services measured 9.76 ms median GPU time and 11.61 ms p95, with serial frames at 12.98 ms median and 16.18 ms p95. An earlier run with unsplit tracks took 15.93 ms median and 19.24 ms p95 for serial frames. These are single-run measurements on this Mac. They exclude the dashboard, screen presentation and startup. The photographic and sustained live frame-rate targets remain open.

## Japanese fleet expansion

The Mac app rendered exterior and cab views for all 48 models. The gallery smoke run checked visibility, selection, slot saves, reloads, boarding, driving and automatic operation. The second process restored a running company, switched a passenger service to an EH500, delivered freight and opened the crew view. The crew position was moved after a capture showed a solid wall. The rounded express windows now follow the aperture boundary, and the steam wind deflectors no longer show a black triangle.

The portable tests cover all 48 model names and codes, 144 front-length variants, six gallery groups, separate goods and passenger demand, legacy company migration, freight revenue and the effect of load on acceleration. They also check that each connecting rod meets its crank and piston over a revolution. The command paths were tested without a physical gamepad.

Review the [Shinkansen](Captures/FleetUI.png), [steam](Captures/Steam.png), [express](Captures/Express.png), [D51 exterior](Captures/SteamChase.png) and [freight dashboard](Captures/CargoUI.png). These are Mac captures. Pressed metal seams, class-specific instrumentation, separate tender articulation, full luxury accommodation, loading animations and authentic recorded audio remain open. The new models have not had an Unreal render review.

The optional `RAIL_MIXED=1 Scripts/mac.sh profile` run used the D51 on the test track, followed by a company with a D51, E8 and EH500 at different points on the line. On this M4 the offscreen 1440p company view took 8.12 ms median and 8.24 ms p95 per serial frame. The D51 chase view took 8.23 ms median and 8.74 ms p95. Camera position and the visible fleet differ from the earlier company run. This test excludes the interface and display presentation.

## Browser and stock model release

The stock train picker replaces the creation interface in the current release. Earlier creator and slot screenshots above document past versions. The new Mac smoke run selected, boarded and drove all 48 models, confirmed hidden editing commands did not affect the train, ran the three-service company and restored it in another process. The C++ suite also passed with address and undefined-behavior sanitizers. The Unreal menu change awaits engine testing.

| Browser view | Visual check |
| --- | --- |
| [Company at Aobane](Captures/WebCompany.jpg) | A platform-side camera keeps the E5 nose, windshield and station sign clear of the dashboard and overhead supports. |
| [Gallery](Captures/WebGallery.jpg) | All 15 bullet train cards fit on the desktop capture. The narrow-screen layout uses two columns and scrolls. |
| [Steam preview](Captures/WebSteam.jpg) | The D51 sits beyond the canopy with visible wheels and rods. The presentation pose does not move the train on the platform. |
| [N700S return cab](Captures/WebCab.jpg) | The camera faces the return route. The animated speed dial is visible. Instrument displays and surrounding scenery still need detailing. |

The [browser tests](Web.md) exercised the actual WebGL player through the UI. They selected a train, paid for infrastructure, collected passenger and freight revenue, changed views, restored the company, drove on the test track and verified protection of an unreadable save. A separate WebAssembly instance checked the emitted geometry, poses and synthesized samples for every series. The standalone HTML ran a D51 in both engines without HTTP or HTTPS requests.

One local headless run on the M4 at 1360 × 820 sampled 60 requestAnimationFrame intervals from a stationary test cab with two active company services. Median and p95 were 16.7 and 16.7 ms in Chrome and 17 and 18 ms in Playwright WebKit. These measurements include browser scheduling and cover a short, fixed view. Sustained performance on a moving route at 1440p, physical mobile devices and the Unreal rendering target remain unverified.
