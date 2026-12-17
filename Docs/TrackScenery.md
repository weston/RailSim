# The railway from the cab

[Checklist and diagrams for all 51 rides](TrackChecklist.md) · [Cab views by train and direction](TrackFleetSightlines.csv) · [Boarding and frame times](#boarding-and-frame-times) · [Frame times by line](TrackPerformance.md#frame-times-by-line) · [Driver comparisons](Captures/Track/Driver.webp) · [Outside comparisons](Captures/Track/Outside.webp) · [First pass on all 51 routes](RouteScenery.md)

Start in Tokyo and head for Yokohama. The far line bends towards yours after the platform. Look through the windscreen for the second E233 crossing the Tama. The two tracks used to stay 12 metres apart even here.

## Where the lines meet

On the 44 short rides with an opposing track, the centres stay 12 metres apart over the full length of the platforms. Both ends allow room for the longest train that uses the ticket. The second line then eases in over 240 metres on a conventional railway or 320 metres on a high-speed line. The curve starts and ends with zero sideways slope and curvature.

On Kyoto → Osaka the player and the oncoming freight stay on the outside tracks. Two local tracks split off between them and run round the Yamazaki curve and over the Yodo. See [the four tracks from Yamazaki](https://express22.xsrv.jp/maintarminal/jrkyotolineguide/) and [a photograph of the curve](https://commons.wikimedia.org/wiki/File:JR_West_225_and_223_at_Suntory_Curve_2023-12-16.jpg). Beyond the platforms, 120-metre turnouts lead to four centres spaced 4 metres apart. The lattice portals carry all four wires. [The native builder](../Source/kaitrain2/Core/LocalLines.cpp) extends the bearers beside the switch rails and then the local lines share the existing sleeper draws.

At Yamazaki, two stacks of barrels face into the bend on either side of a copper gate. The brick gables and warm windows separate the yard from the houses. The [distillery walk](https://www.suntory.com/factory/yamazaki/map/) shows the copper entrance, visitor building and casks that inspired this compressed scene.

On the other routes the game uses 4.4 metres between ordinary tracks, 4.6 on high-speed lines and 5 on the double-deck Seto crossing. These are scenery choices. They allow the widest trains in the game to pass on curves. The [original Sanyo design comparison, table 1](https://www.jstage.jst.go.jp/article/coj1963/8/10/8_1/_pdf#page=2) lists 4.2 metres for the Tokaido Shinkansen and 4.3 for the Sanyo.

The Tama and Seto decks need two parallel straight tracks. When a saved ticket gives an unusually long train too little room to converge, the [route planner](../Web/route-profile.js) keeps those lines farther apart. Shortening the approach by half cuts the sideways move to a quarter. Both directions use the same layout.

The [track layout](../Source/kaitrain2/Core/TrackLayout.cpp) keeps the player's line as the distance reference. Buildings, banks and bridges follow the centre of the pair. The other line, its wires, the sleepers and the bogies of each approaching train follow the same curve. The seven single lines centre the scenery on the running line. The full surveys, driving controls, train physics and rules for ticket length stay the same.

The ten-car E233 keeps the original short ticket, even on a line where the normal distance for that formation would be longer. The scenery leaves room for its 222-metre platform on those tickets too. That keeps the station curve in the same place when another service covers the same distance.

On a short ride from Osaka to Wakayama, the fishing boats now lie between two orange groves. The blue crossing ends before the final three 160-metre sections. All 51 routes leave that much room at each end, even when resuming the shortest ticket in a 16-car train. This includes the single line out of Matsumoto where the first tunnel now sits beyond the third section.

The [platform test](../Web/route-platform-checks.mjs) checks both edges of the yellow strip at two-metre intervals. It also checks for obstacles above the open walkway. A separate test checks that bridges and tunnels stay clear of the longest platform and its approach steps at every supported distance.

The 500 Series Kodama has longer end cars. A [native test](../Tests/SceneryTests.h) walks from one coupler to the next and uses the two bogie positions to check where each car sits and which way it points. It checks all eight cars in both directions on each track as the lines come together and spread apart.

The [passing-train test](../Web/route-loop-checks.mjs) lines up the first bogie with a row of rail fasteners near the middle of the approach. It checks the directions of the bogie and its two axles in the actual WebAssembly poses against that row. Across 11 passenger encounters in both directions, all 26 reachable approaches agreed within one millionth of a degree in plan view on the 70-train build. Using the player’s track direction instead made the error as large as 3.41° on the 285.

## Arriving at the platform

The [arrival test](../Web/route-arrival-checks.mjs) drives each of the 54 formations in the comparison builds over every short ride in both directions. It starts from rest, checks the cab camera and speed on the way and asks the game to let the driver step off at the far end. All 5,508 journeys on each build stopped within 1.19 metres of the target. Every ticket matched the distance on [the main build](TrackChecklist.md#reading-the-sheets).

A different climb changes how hard the existing controller has to work. Of the 5,508 comparisons, 4,020 arrived on the same simulation step. The time difference was under 0.2 seconds for 95% of the pairs. The largest change came on Kumamoto → Kagoshima, where the 8620 took 126.38 seconds instead of 127.72. For the E233 the largest change was 0.083 seconds on Kobe → Osaka.

The test counts simulation steps of 1/120 second. It groups steps with the normal speed controls away from the stop and takes them one at a time on the last few metres. An independent pass with single steps throughout gave the same arrival step and final position on 140 journeys.

### All 70 trains

I ran the [arrival test](../Web/route-arrival-checks.mjs) again on [main at 77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) and [the scenery build at da89d10](https://github.com/weston/kaitrain2/commit/da89d10467f524093786516a5c10370a095e5618). All 7,140 pairs had identical ticket lengths and stopped within 1.19 m of the target. The existing controller reached 4,989 stops on exactly the same step. At the 95th percentile the absolute difference was 22 steps, or 0.183 s. The E353 from Kumamoto to Kagoshima had the largest difference. The trip took 155.01 s with the new grades and 156.91 s on main. In the E233 the largest difference was 0.125 s from Kobe to Osaka. I reran 15 trains on every line at one simulation step per call. All 1,530 runs matched the arrival steps and positions from the grouped test.

The [survey check](../Web/route-checks.mjs) covered 986 distinct line and length combinations in the current fleet. It also covered the 2,585 combinations the save reader accepts, including current tickets, in 160 m steps up to 10.24 km. With both length options enabled, the test inspected 46,132,638 instances in 266,890 sections. It checked both directions, including the ground at each end of the platform.

The [full-length check](../Web/route-full-checks.mjs) compared 944 pairs of E233 pictures from Driver and Outside, including the Fuji views, the Bisan crossing and the bridge on the Senmo line. Every decoded pair matched pixel for pixel. The [offline check](../Web/route-offline-checks.mjs) resumed a ticket from main on every line both ways in WebKit, using all 70 trains across the 102 tests. None of the resumed games made a network request.

To run the same trips, set `BEFORE_BUILD` to the staged `BuildLocal/Web` directory from [77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7). Run the [browser setup](#reproduce-the-comparisons) and the following from the scenery checkout.

```sh
ALL_LENGTHS=1 SAVED_LENGTHS=1 node Web/route-checks.mjs
CHECKOUT="$BEFORE_BUILD/../.." REPORT=BuildLocal/stops-main.json node Web/route-arrival-checks.mjs
REPORT=BuildLocal/stops-scenery.json node Web/route-arrival-checks.mjs
SINGLE_STEP=1 TRAINS=E233,RailStar,400L,Paleo,Max16,E353,885,700,300,200,8620,C58,D51,9600,E4 \
  REPORT=BuildLocal/stops-single.json node Web/route-arrival-checks.mjs
BEFORE_BUILD="$BEFORE_BUILD" node Web/route-full-checks.mjs
Scripts/web.sh package
BEFORE_BUILD="$BEFORE_BUILD" BROWSER=webkit node Web/route-offline-checks.mjs
```

## What lies under the rails

| Where to look | What to look for |
| --- | --- |
| Tokyo → Osaka and Nagoya → Kyoto | Loose stone, two steel rail seats and a cast concrete sleeper. The [Tokaido maintenance team](https://saiyo.jr-central.co.jp/poj/tab_sp/koike.php) describes the ballast on this route. |
| Tokyo → Yokohama, Chiba → Narita and Okayama → Takamatsu | Raised concrete edges, exposed sleepers and narrow drainage channels on the elevated sections or bridge decks. |
| Omiya → Sendai, Morioka → Aomori and Takasaki → Niigata | Look for the circle at each joint on the solid slabs in snow country. |
| Aomori → Hakodate | Three rails on each track. The two close together face the middle of the tunnel. |
| Nagano → Toyama, Toyama → Kanazawa and the newer western high-speed lines | Pairs of openings between the rails in the frame slabs. Exposed sections on the Hokuriku line also use solid panels. |
| Asahikawa → Wakkanai and Kushiro → Shibecha | Timber sleepers on the open line and concrete by town. [A view from the Soya line](https://note.com/seriese201/n/n34e5bef4bd1d) and [Hokkaido timber history](https://gomenome.jp/others/4854/) informed the shape and finish. |

The [Japan Railway Construction, Transport and Technology Agency photographs](https://www.jrtt.go.jp/english/construction/track.html) show the two slab forms and the direct-fastened sleepers at Narita. The [Hokuriku design paper](https://www.jstage.jst.go.jp/article/rtriqr/42/1/42_1_35/_pdf#page=1) illustrates five-metre panel spacing. The [Hokuriku track construction photographs](https://www.jrtt.go.jp/project/asset/pdf/hokuriku/PamphletOrbit.pdf#page=2) show the continuous concrete base, panel joints and paths beside the track. These are condensed visual references. All geometry is original. No photograph is bundled in the game.

Each panel has eight pairs of fastenings. The [instanced renderer](../Web/route-sleepers.js) uses one shared casting per type, with separate placements for plates and panels. Where individual sleepers and steel seats coincide, both draw from one placement buffer owned by the section. Each 160 m section has 32 slabs per track on panelled lines. The near-camera stone chips stop at the change of surface. The distant timber and slab tops share the same vertices and texture coordinates as the close views. Their smaller index buffers leave out the sides and circular caps. Unloading a section releases its instance buffers.

## Six crossings

[Approach from the cab](Captures/Track/Crossings-Driver.webp) · [Look back on the return trip](Captures/Track/Crossings-Outside.webp)

Percentages give the crossing itself on the default E233 ride from the first station. The cab photos stop just before that point. The returning train goes a little farther so you can still see the road over its shoulder.

| Ticket | Where | Look beside the track |
| --- | ---: | --- |
| Omiya → Takasaki | 38.2% | A truck waits with crates of green onions just before the brick station. [Shibano crossing in Fukaya](https://www.ryuji.org/activity/2023/05/691/) shows the striped equipment and small vehicles. |
| Sapporo → Asahikawa | 52.5% | A red tractor waits between [Takikawa’s yellow fields](https://www.city.takikawa.lg.jp/site/kanko/2209.html). The striped height bars borrow their shape from this [Hokkaido crossing at Futomi](https://photock.org/photo/tobetsu-futomi-gakuentoshi-crossing) on a different line. |
| Asahikawa → Wakkanai | 53.6% | A blue-banded tanker collects milk near [Toyotomi’s pastures](https://toyotomi-milk.co.jp/production.html). Red-tipped snow poles mark the road. |
| Kyoto → Nara | 56.5% | A stone torii, a little wooden shrine and a flight of steps lead up to a foot crossing. These [photos of Kuze Shrine in Joyo](https://www.rail-travel.net/archives/12921) show the approach from both sides. |
| Osaka → Wakayama | 56.5% | A pale blue flatbed carries crates out of the orange groves, with the blue bridge ahead. [Wakayama harvest photos](https://wakayamafunbase.com/features/harvest) informed the load. |
| Yonago → Tottori | 40.4% | A yellow bus stops below the turbines. [Hokuei’s local routes](https://www.e-hokuei.net/soshiki/3/1209.html) inspired the traffic. The bus has its own paint scheme. |

The [location and animation code](../Web/route-crossings.js) selects a clear space in the same district on every ticket. Rails continue across the [road panels](../Source/kaitrain2/Core/Crossing.cpp), with gaps at the wheel flanges. The [striped arms and lamps](../Web/wayside-crossing.js) react to the nearer train. On the Sorachi ride the local from Asahikawa can hold the gates down too. The last car must pass before the arms rise. The figures are compressed for play. [JR East’s photographs](https://www.jreast.co.jp/en/company/csr/safe-cx/safety-efforts/crossing/) illustrate contemporary crossing equipment.

## After dark

[Fifteen outbound views from the cab](Captures/Track/Night-Driver.webp) · [Fifteen returning views from Outside](Captures/Track/Night-Outside.webp)

Try these with the HUD hidden. Short rides combine sights you could see on several different days, from the blossom festival to the autumn balloon fiesta. The same applies to special illuminations. There is no calendar or timetable for them in the game.

- **Tokyo → Yokohama and Tokyo → Chiba.** Look beyond the passing train for the coloured spokes of [Cosmo Clock 21](https://cosmoworld.jp/cosmoclock21/). The two faces of the clock stay on the legs as sixty cabins turn above them. The short ride brings the wheel closer to the river and eases the return curve so that the rotating rim is visible beyond the catenary. The low neighbouring spans take their proportions from [the lower Tama](https://www.ktr.mlit.go.jp/keihin/keihin00613.html). On the Chiba line, watch for a line of bright windows **under** the guideway above the tracks. See the [monorail operator’s photo locations](https://chiba-monorail.co.jp/sightseeing/feature/recommend-photo/).
- **Tokyo → Kofu.** After the tunnel the track turns across stepped vineyards towards the arched windows of a brick cellar. Small farm roofs mark the lower terrace. [Photographs of the vine terraces at Katsunuma](https://www.maff.go.jp/j/nousin/sekkei/museum/m_siki/25_katunuma/) and [Koshu’s winery guide](https://www.city.koshu.yamanashi.jp/docs/2021061600037/file_contents/11web_katsunuma_4-23.pdf#page=15) informed the scene.
- **Sendai → Morioka.** Strings of lanterns sag above the stalls where the cherry avenue opens onto the river. See [JR East’s Kitakami festival photographs](https://media.jreast.co.jp/articles/5777). Farther north, look for the glow of [Muroran’s waterfront works](https://www.visit-hokkaido.jp/spot/detail_11427.html).
- **Kanazawa, Kobe and Himeji.** Light falls across the paired wooden drums of [Tsuzumimon](https://www.hot-ishikawa.jp/photo/detail_1111111877.html), the red lattice and white sails of [Kobe’s waterfront](https://kobewaterfront.com/experience/night), and the pale plaster of [Himeji Castle](https://www.city.himeji.lg.jp/castle/0000023439.html).
- **Kobe → Okayama and Okayama → Takamatsu.** From the shoreline at Maiko, the illuminated [Akashi cables](https://www.jb-honshi.co.jp/customer_index/kanko_event/lightup/lightup-akashi.html) stretch across the windscreen. On [Seto Ohashi](https://www.jb-honshi.co.jp/seto-ohashi/info/lightup.html), the lamps recede down the walkways and pick out sections of steelwork above the train.
- **The Sanyo coast.** Watch the red gantries close over an unfinished ship at Onomichi. From Hiroshima, the curve takes you towards the lights of [Miyajima](https://www.miyajima.or.jp/sightseeing/ss_lightup.html). The fast service instead takes you through the [refineries at Tokuyama](https://www.city.shunan.lg.jp/site/kanko/1442.html).
- **The Yosan line.** Look down the siding for the circular centres of the reels and the timber cradles below them. A row of service lamps leads to the [paper works at Shikokuchuo](https://www.skr.mlit.go.jp/kikaku/88-kei/scenery/pdf/88-kei_66%28en%29.pdf#page=1).
- **Kyushu.** Compare [Saga’s glowing tethered balloons](https://www.sibf.jp/en/montgolfier/) with the steel towers of the [Chikugo lift bridge](https://www.crossroadfukuoka.jp/spot/11199). Look for the bathhouses below the [Beppu steam](https://www.city.beppu.oita.jp/sisetu/sangyou_kankou/yukemuri.html). The Kagoshima approach puts the two wheelhouses and pink deck braces of a car ferry against the bay. The [city’s ferry photographs](https://www.city.kagoshima.lg.jp/sakurajima-ferry/gaiyo/shokai-ship.html) show Sakura Angel from the side.

The [lighting code](../Web/wayside-light.js) packs the lamp colour into the existing instance colours. The vertex shader recovers the paint separately, so red steel and amber walls can stay dark next to a lit window. It uses the existing day, sunset and night values, with no extra lights, render pass or per-lamp draw call. [Browser checks](../Web/route-light-checks.mjs) remove the emission from a disposable ticket to verify daylight paint and actual light through the windscreen. All shapes are original. These references supply no in-game images.

## Along the Tama and into Yokohama

Look behind the rim of the wheel for the bowed edge of the [sail-shaped hotel](https://www.icyokohama-grand.com/en/aboutus/). On the longer short rides, the near bank of the river has room for a baseball diamond, backstop and dugouts, modelled on [Ota’s riverside ball fields](https://www.city.ota.tokyo.jp/shisetsu/sports/baseball/tamagawa_rokugoubashi.html). Past the wheel, look for the white sails of [Nippon Maru](https://www.nippon-maru.or.jp/english/) in [No. 1 Dock](https://minatomirai21.com/special/154026). The rails set into the boardwalk follow the old freight line along [Kishamichi](https://www.yokohamajapan.com/things-to-do/detail.php?bbid=738).

The compressed layout brings the waterfront up to the line. The planner reserves the dry plaza first. It adds the dock only if another cell is available and moves it farther down the quay on long approaches, so the return driver can see the wheel. The hull test measures both sides against the curved banks and the water level supplied by the native renderer.

## Landing at Narita

From Chiba, watch for the blue tail crossing the wires. The jet flattens out over the runway while the track curves towards a second aircraft, parked beside the terminal. On the way back, the jet crosses the windscreen while the baggage carts are still in view. Try it from the LSE in [Driver](Captures/Track/Narita-Driver.webp) or [Outside](Captures/Track/Narita-Outside.webp).

The [photos from Sakura-no-Yama](https://www.nrtk.jp/enjoy/shikisaisai/sakura-kan.html) show aircraft low over the approach to Narita. The short ride brings the runway and lights up to the line. The [airliner](../Web/wayside-sky.js) crossing the line has a longer wingspan than the parked one. Its path depends on the train’s distance from the crossing, so loading the same ticket brings it back to the same position.

Watch [six frames from the Chuo Rapid](Captures/Track/Narita-Chuo.webp). The [flight test](../Web/route-flight-checks.mjs) measures how long the moving aircraft stays in the window, including any interruption from a pillar. Every third frame at 60 Hz the test takes two normal views to measure noise. A third exposure hides only the moving plane, leaving its shadow in place. The values below give the longest continuous stretch in seconds, before and after changing the aircraft and its descent.

| Layout | Chiba → Narita | Narita → Chiba |
| --- | ---: | ---: |
| Chromium desktop | 4.55 → 4.65 | 2.25 → 5.35 |
| WebKit portrait | 2.70 → 2.90 | 3.65 → 3.80 |

## Between Sagami Bay and Yui

On Yokohama → Shizuoka, follow the coast onto the red bridge at Nebukawa. [This Rail Hobidas photograph](https://rail.hobidas.com/todaysshot/535547/) shows the bridge and Sagami Bay from a farm road above the citrus groves. The short ride compresses the distance between the two bays. After the tunnel, the water beside the train represents Suruga Bay.

As the Saphir straightens up, look beyond the wipers for two pink shrimp. The [Shizuoka tourism board’s walk from Yui Station](https://www.hellonavi.jp/article/yui_shizuoka-port-walk) shows the arch over the old Tokaido, the pink and blue shutters and the yellow floats on the white fishing boats. The game brings the street and quay closer to the line. On the way back, the boats are on the right and the fish market is on the left.

On a 2.24 km ticket the boats are 1,680 m from Yokohama and the arch is 1,736 m along the line. The approach through the tunnel turns the windscreen towards the arch. The sides exchange places on the return. Both views use the same models, built from the existing instances in [the harbour scenery](../Web/wayside-yui.js). The boats and mooring lines use the water height from the survey.

## Between the mountains and the sea

### A second railway at Maruyama

On the way from Takasaki to Nagano, look for the shorter train below the arches. Two coaches and a diesel engine climb a green girder bridge in front of two brick halls. The coach facing up the pass has open windows. The nearer end of the trolley line disappears first when the main line turns towards the viaduct.

The [Usui Pass Railway Heritage Park](https://www.usuitouge.com/bunkamura/installation/installation9/) shows the old track and the observation end of the trolley. [Annaka’s photographs](https://www.city.annaka.lg.jp/page/2062.html) show the battery room and machine hall at Maruyama. The short ride draws those places together. The trolley stays on its own incline below the disused arches. Its six axles follow the same slope as its rail heads.

### The road out at sea

From Nagano the first headland opens onto bare rocks. At the second opening a highway bows away from the cliff on concrete piers. An orange coach and a blue one follow the outer curve of the cliff. A tanker passes them on the seaward side. The red stays of the Kurobe bridge follow the next tunnel.

The reference is the [Niigata civil engineers’ gallery of the Oyashirazu viaduct](https://jsce-niigata.com/introduction/article/011/art011.html). The curved road over the sea and the columns appear at a smaller scale here, beside the train. The [motion check](../Web/route-mountain-checks.mjs) follows all three vehicles across the join between sections of road loaded separately. At a shared boundary only one section holds each moving vehicle.

### The wooden bridge at Narai

Between Matsumoto and Nagoya, the dark shop fronts of the old post town reach almost to the railway. Across the track a timber arch rises above the Narai River. Look beneath the handrails for the criss-crossed beams. Stone steps land on each bank. The river is clear under the middle of the bridge.

[Shiojiri’s photographs of Kiso no Ohashi](https://tokimeguri.jp/guide/narai-ohashi/) show the cypress arch near Narai Station in different seasons and after dark. Follow the roofs of the post town into the pass. Look for the [overhanging upper storeys](https://www.naraijuku.com/narai/point/) and [water troughs](https://www.naraijuku.com/narai/charm/) between shops. Beyond the bridge, the railway enters a tunnel and the granite narrows of the Kiso valley.

The bridge, roadside traffic and trolley use the existing instanced scenery shapes. The photographs provided visual references. All three scenes are drawn in code.

### What fits through the window

The [extra cab checks](../Web/route-sight-checks.mjs) measure these three sights separately from the brick arches, the Kurobe crossing and the post town. At Maruyama the check counts only the trolley. At Oyashirazu it counts only moving vehicles. The rest of each view stays in place.

The table gives the stretch of consecutive E233 views on the [60-train build](https://github.com/weston/kaitrain2/commit/fbfcf6a019aee382cf5e696d16c7e411bfd8997c), sampled every 20 metres with shadows held fixed. The test looks up to 80 metres either side, so a reading of 160 metres means all nine positions passed. Each pair gives the outward and return values in that order. Percentages start at the boarding station.

| Sight | Where to look | Desktop in metres | Portrait phone in metres |
| --- | --- | --- | --- |
| Maruyama trolley | 8.4% / 78.6% | 100 / 60 | 120 / 120 |
| Traffic at Oyashirazu | 39.49% / 52.1% | 140 / 120 | 140 / 140 |
| Kiso no Ohashi | 20% / 70.1% | 160 / 160 | 160 / 160 |

```sh
RIDGES=1 APPROACH=1 DETAILS=1 node Web/route-sight-checks.mjs
RIDGES=1 APPROACH=1 DETAILS=1 DEVICE=phone BROWSER=webkit node Web/route-sight-checks.mjs
```

## The islands under Seto Ohashi

Coming from Okayama, first watch for cables fanning out from the towers. The trusses then open to reveal the stepped houses and boats on the right. On the left, a short causeway leads from Yoshima to the white dome of Nabeshima lighthouse. The diagonal braces close in again under the last suspension span. Look through the right-hand openings for the lantern on the way back.

The [bridge operator’s itinerary](https://www.jb-honshi.co.jp/customer_index/guide/route-guide/use_d.html), [Marine Liner photos](https://genic-web.com/articles/3484460) and [Sakaide’s photographs of the lighthouse](https://sakaide-kankou.com/spots/827/) informed the order and silhouettes. The real [six bridges](https://www.mlit.go.jp/sogoseisaku/region/infratourism/infralist/kagawa/index01.html) are compressed into three types of span in the short ride. The lamp shows a red phase of its real red and green light. The [islands](../Web/wayside-shiwaku.js) use the same shared rock, buildings and tree meshes as the rest of the game. The [bridge](../Web/wayside-bridges.js) clips long stays and the causeway to the cells they cross. The full-distance Bisan crossing keeps its own native model.

## Two lakes and three ways to see them

Tsuruga → Kyoto comes down the western shore of Biwa, with the wooded hillside on the right and the red gate on the left. The [Shirahige shore](https://biwacommon.com/cat003/shirahigejinja/) inspired the sightline through the bend. Beyond the slope, look for pointed rows of stakes leading out from the shore. They trace the arrow shape of [Shiga’s fixed eri fishing nets](https://www.pref.shiga.lg.jp/gf00/7216.html).

Shizuoka → Nagoya crosses Lake Hamana between the raft farms and a tidal flat. [These views of Bentenjima](https://mdai.jp/photo/2022bentenjima.html) show the red top of the gate, the boats and the raised middle of the [Hamana road bridge](https://www.mlit.go.jp/common/001083769.pdf#page=7). Tokyo → Nagoya sees the same landmarks from farther inland. The [conventional railway runs on the seaward side](https://www.uraken.net/rail/station/jrt/03.html), between the Shinkansen and the gate. Watch the little orange-striped train fall behind. It is scenery on a separate bridge, independent of the opposing service on the player's line.

On the run from Tokyo, before the lake, look for a white coach sliding sideways at the Hamamatsu works. The scene combines the [transfer table demonstration](https://travel.jr-central.co.jp/plan/area/shizuoka/hamakou/) and the [yellow inspection trains at an earlier open day](https://www.tetsudo.com/report/469/3.html). The visibility check isolates the orange gantry and table. The sheds and parked trains stay in the control view.

Both [Biwa](../Web/wayside-biwa.js) and [Hamana](../Web/wayside-hamana.js) use the connected water surface in the native survey. [Tests](../Web/route-water-checks.mjs) measure the complete local train at three positions on each length of bridge, including the return direction.

## Through Kyoto and into the workshops

On Tokyo → Osaka, watch the right-hand window for the [tower north of Kyoto Station](https://www.michikusa-travel.com/en/kyoto-station-views.html), then look left for [Toji’s five roofs](https://www.michikusa-travel.com/artworks/window-trip/index.html). The observation deck sits low enough to fit below the cab roof. A row of tiled machiya opens up the view on the approach. Their two eaves, timber lattice and plaster gables draw on [Kyoto City’s townhouse photographs](https://kyomachiya.city.kyoto.lg.jp/en/english/). The steel grid and taxi rank condense the [station building](https://www.kanebako-se.co.jp/works/view/240), and the warm wood and tiled garden wall draw on [the temple photographs](https://toji.or.jp/smp/guide/gojunoto/). At night the white tower and the amber pagoda appear on opposite sides of the same bend.

On the other side of Tokyo, a shallow bend past the Omiya works opens a view of the steam engine in its brick shelter on the return as well. On the Kofu → Matsumoto ride the line now rounds the moat past the black keep and then the red bridge. See the [castle guide and site plan](https://www.matsumoto-castle.jp/wp/wp-content/themes/m-castle2023/img/info/pamphlet/2026/jp.pdf#page=1).

## Four stations on the way

These are pass-through views. They do not add stops. The [survey](../Web/route-platforms.js) fits an intermediate platform to the available level ground and the [deck](../Source/kaitrain2/Core/ThroughStation.cpp) follows the outside rail round the bend. The roof stays behind the wire supports. Its columns, windbreaks, benches and ends belong to the same eight-metre sections as the ballast.

- On Okayama → Hiroshima, the blue fascia opens onto the white wall by [Fukuyama Castle](https://www.city.fukuyama.hiroshima.jp/uploaded/attachment/74603.pdf#page=6).
- On Kumamoto → Kagoshima look right for the park and left for the train waiting across the platform at Shin-Yatsushiro.
- On Osaka → Okayama, look across the piers at [Shin-Kobe, between two tunnels](https://trainfrontview.sakura.ne.jp/ssj/kobe.htm).
- On Hakata → Nagasaki, open scaffolding and an uncovered deck mark [the seasonal Balloon Saga platform](https://www.sibf.jp/access/jr.html) near [the Kase River bridge](https://commons.wikimedia.org/wiki/File:Kasegawa_Bridge_of_Nagasaki_Main_Line_from_Balloon_Saga_Station.jpg). Look for patchwork and striped balloons in two rows, based on [the festival’s aerial photograph](https://www.sibf.jp/assets/img/top/main2_2_pc.jpg).

The [platform checks](../Web/route-platform-checks.mjs) use both edges of the yellow strip from the WebAssembly meshes. They compare the height and distance to the rail across cells, in both directions, including a long train on a shorter saved ticket.

## Two trams by the station

As you leave Hiroshima for Kokura, look left and up. The [platform above the street](https://www.hiroden.co.jp/company/csr/society/hiroshimastation.html) is level with the upper windows of the concourse. Watch for a short middle section between the two longer ends and a green stripe below the doors. [Hiroden’s photographs of the 1000 series](https://www.hiroden.co.jp/train/train-list/gm1000.html) guided the shape and 18.6 m length.

In Toyama look down at street level. The [Portram](https://www.city.toyama.lg.jp/shisei/machizukuri/1015396/1010287/1011334.html) has just one joint. Two purple door bays frame it. The [side views and dimensions](https://www.uraken.net/rail/chiho/toyama/600.html) show how the two halves fit into 18.4 m. Both short rides compress the tram stops into the station forecourt.

The [tram models](../Web/approach-trams.js) share the platform, overhead wire and turning points. Each car uses one batch of boxes including its lights. Separate bands for the glass and body panels keep the distant windows from flashing as the train passes a cell boundary. The [station test](../Web/route-station-checks.mjs) follows both cars to each end of the track and back.

The [side window in Driver](Captures/Track/Trams-Driver.webp) and [view across the train in Outside](Captures/Track/Trams-Outside.webp) compare two versions of this branch, [c7317d5](https://github.com/weston/kaitrain2/commit/c7317d5e4ef9cce60a606676fcc547749b178aab) and [fbfcf6a](https://github.com/weston/kaitrain2/commit/fbfcf6a019aee382cf5e696d16c7e411bfd8997c). These four pairs are separate from the comparisons against main. Each pair uses the same drag angles and keeps the whole frame.

In [this close-up](Captures/Track/TramWindows.webp), find the tram behind the yellow train. At 320 m out of Hiroshima, a dark inset was just a centimetre inside the white panel. A 0.4 mm move across a change of world origin could turn the end of the tram white. The largest change in a 12 × 12 square fell from 68 pixels to five on the Ginza Retro and from 68 to three on the E5. The test searches the whole screen on each build. The crops stay on the same patch of glass.

To repeat the comparison, set `BEFORE_BUILD` and `AFTER_BUILD` to the two built web directories, in that order.

```sh
TRAMS=1 BEFORE_BUILD="$BEFORE_BUILD" AFTER_BUILD="$AFTER_BUILD" node Web/track-review.mjs
TRAMS=1 BEFORE_BUILD="$BEFORE_BUILD" BUILD="$AFTER_BUILD" OUT=Docs/Captures/Track node Web/route-glass-checks.mjs
```

## The old transfer at Shin-Yatsushiro

For a few years passengers on the new Kyushu Shinkansen stepped across the same platform to reach the [Relay Tsubame](https://www.mlit.go.jp/hakusyo/mlit/h15/hakusho/h16/html/F2062c10.html). The return from Kagoshima gives a particularly clear view of its [sloping cab and four lamps](https://www.uraken.net/railstation/ressha/ltdexp_rtsubame.html). This short ride combines that historic view with the later [Miyazaki highway bus](https://en.www.sankobus.jp/bus/bsmiyazaki/) and the [park south of the station](https://www.city.yatsushiro.lg.jp/kiji00319394/index.html). The bronze dragon-turtle and the red roofs over the shelter reflect the [Gamesan Park photographs](https://cxc-kumamoto.com/gamesanpark/).

The [siding](../Source/kaitrain2/Core/RelaySiding.cpp) follows the bend along the second edge of the island platform. Each parked car sits across two eight-metre bays. The tests check both yellow strips and the two narrow-gauge rail heads, including their joins across streamed cells.

## Shin-Kobe between the portals

From Osaka, look right as the station comes into view. The taller stream tumbles down three ledges. From Okayama, the train looks up at the shorter drop across the same footpath. The [Nunobiki walk](https://www.city.kobe.lg.jp/d49614/kuyakusho/chuoku/shoukai/nunoichi/nunobikihiking.html) leads uphill from the station in real life. In this compressed valley, the two [falls and plunge pools](https://www.feel-kobe.jp/en/attractions/detail_1014.html) share a rocky outcrop next to the line.

In the [LSE cab](Captures/Track/Nunobiki-Driver.webp) the window divider passes across the water just after the tunnel. The upper stream now spreads over a broader shelf, with rocks to either side, as in these [photographs from the footpath](https://www.feel-kobe.jp/column/nunobikifalls_morning/). On the way out of Osaka the stretch of consecutive desktop samples that showed the falling water grew from 60 to 120 metres. [Look back from Outside](Captures/Track/Nunobiki-Outside.webp) to see the pool beyond the passing train.

The [windscreen check](../Web/route-sight-checks.mjs) hides only the falling water. The spray, rocks and footbridges remain in view. The [portal check](../Web/route-bore-checks.mjs) also removes the far entrance in a test render, to check that the lining fades at the same distance as its hillside. Only the tunnel enclosing the train or immediately ahead or behind keeps its own dark haze.

## The Nara approach

On Osaka → Nara, the last bend out of the Yamato gorge brings two groups of spotted deer into the cab window. A stag raises its head when a train draws near. On the return, watch the left fence as the line turns back to the river. The [Nara City deer photographs](https://narashikanko.or.jp/en/feature/deer) informed the spots, ears and forked antlers. The path of [Kasugataisha stone lanterns](https://narashikanko.or.jp/en/spot/detail_10058.html) runs behind the deer. This short ride brings the park and its festival lights up to the line. In Nara the [park is a walk from the station](https://www.japan.travel/en/spot/ma_150/).

## Towers at Maiko and Yahata

From Kobe, look for the nearest suspension tower beside the green octagonal hall. From Okayama, the curve opens up the anchorage above fishing boats. [The view from the JR Kobe Line](https://kobe.ikidane.com/jr/) informed the proportions. The [tower at Maiko Park](https://www.jb-honshi.co.jp/english/miniiko/kobe/images/akashi_keyvisual.jpg) shows the crossed steel braces above and below the road. The first tower stands 80 metres out on the starter ride. On longer, straighter approaches it moves up to 20 metres closer to shore so you can see its cross bracing through the front window before it passes behind the E5 or N700S cab pillar. The bridge also crosses the Kyoto → Tottori ride, where the next bend takes the train into the hills.

On the return from Hiroshima, the top of the red gantry and the ribs of a ship come into view as the tunnel opens. A long enough gap matters here. The [route test](../Web/route-checks.mjs) keeps the mouth at least 200 metres from the centre of the slipway on every ticket, including older lengths. The short ride brings [the view across the Onomichi channel](https://mdai.jp/photo/2017onomichi_kaigan.html) and [the shipyard itself](https://onozo.co.jp/recruitment/photo/) up to the line.

On Kokura → Hakata, count the three white stoves beside the dark ironwork. The return curve separates their rounded tops from the pale chimney as you come off the river. [Views of Higashida No. 1](https://kitakyu-fc.com/blog/?p=20142) and [a close look at the pipes and valves](https://ogino.c.ooco.jp/gijutu/hgsd.htm) informed the miniature. The [windscreen test](../Web/route-sight-checks.mjs) measures the Akashi towers and the Yahata stoves separately from the roadway and mill. The [clearance check](../Web/route-branch-checks.mjs) measures the furnace, chimney and shed against the siding and pipe rack in both directions.

## A ferry through the gate at Miyajima

On the local line from Hiroshima, look left as the platform ends. A white car ferry with orange shoulders crosses the bay. The track eases right and the red gate stays in the front window before the shrine passes the side window. In Outside, look back from the train at 27% to see both against open water. From Kokura the shrine comes first. Around 72% of the E233 ride the boat crosses the gap between the red pillars in the right half of the windscreen.

[Views from the Sanyo Line](https://allabout.co.jp/gm/gc/63207/) show where the sea opens up after Miyajimaguchi. [Iwakuni’s photographs](https://www.city.iwakuni.lg.jp/site/myiwakuni/26606.html) show the rails against the shore, islands and the factories on the return. The short ride brings the channel much closer. The through-the-gate view borrows the perspective of [the ferry from Miyajimaguchi](https://jr-miyajimaferry.co.jp/point/).

The [Miyajima Tourist Association’s close view](https://www.miyajima.or.jp/sightseeing/ss_ootorii.html) informed the two main trunks, four smaller supports, upswept ridge and framed plaque. [JR West’s ferry photographs](https://jr-miyajimaferry.co.jp/ferry/) show the Misen Maru’s paired loading ramps and open decks. The game builds both with its own instanced shapes. The photographs are references only.

The [water checks](../Web/route-water-checks.mjs) count the six posts at sea level and check their clearance from the sloping bank. The [motion checks](../Web/route-motion-checks.mjs) sample the ferry from both directions, check that its wake stays in line and return to the original spot after a jump forward.

The E233 cab test samples every 20 m from 80 m before to 80 m after each viewing point. It counts the boat without the foam and the gate without the island.

| Sight | Towards Kokura | Towards Hiroshima | Desktop span out / back | Phone span out / back |
| --- | ---: | ---: | ---: | ---: |
| Car ferry | 5.07% | 72.08% | 160 / 160 m | 160 / 140 m |
| Gate | 12% | 68% | 160 / 160 m | 160 / 160 m |

```sh
MIYAJIMA=1 APPROACH=1 DETAILS=1 node Web/route-sight-checks.mjs
MIYAJIMA=1 APPROACH=1 DETAILS=1 DEVICE=phone BROWSER=webkit node Web/route-sight-checks.mjs
```

## Two kinds of monorail

On Tokyo → Chiba the cars hang from paired runways. On the Hiroshima → Hakata short ride, a four-car monorail rides astride one of two beams. Watch it leave the curved canopy and enter the larger building opposite. On the return trip, look above the approaching Shinkansen.

[Station photographs from Kokura](https://www.mjws.org/in-kitakyushu-newkokura.html) and [the JR station view](https://trainfrontview.sakura.ne.jp/ssj/kokura.htm) informed the two station silhouettes. The real route runs out of the station towards Heiwadori. The game brings this crossing in front of the windscreen. A [mesh check](../Web/route-monorail-checks.mjs) follows all eight wheelsets and checks the clearance between the beam and the skirts. At Chiba it follows the supports inside both overhead beams and checks that the glass and doors have separate openings.

In Outside the camera normally looks towards a point in the first car, 22 to 25 metres away. On short rides that leaves room for a 35 cm near plane, giving distant windows and cables more depth precision. The [clipping check](../Web/route-depth-checks.mjs) renders the space between the old and new near planes as the train moves. It also makes a longer control draw at departure to confirm that the test can see nearby geometry. The cab and full-length trips retain their original depth range.

## The entrance at Ikura

On Okayama → Yonago, look past the boat on the Takahashi for a slender waterfall between the limestone walls. The separate streams fan over the ledge and hit the river in a diagonal line. That lets the driver see the white water nearly edge on when coming back from Yonago. The green walkway climbs on concrete piers from the near bank to a small roof at the cave mouth. The returning train frames it through the red railway truss. [Okayama’s account of the visit](https://www.opief.or.jp/welcome/30089/) and [photographs of the river and entrances](https://as76.net/plc/ikurado.php) informed the scene. The cab test counts only the falling water.

## The sand lift before Tottori

From Yonago the train crosses the river before the dunes. [Tottori Prefecture’s guide](https://www.pref.tottori.lg.jp/265288.htm) places the Hamasaka dunes on the right bank of the Chiyo. The [prefecture’s railway photographs](https://www.pref.tottori.lg.jp/263974.htm) show the old crossing to the west of town. Look left between the diagonals of the silver through truss for the low girders of the older freight line. The two crossings and the dunes share a short approach to Tottori in the game.

Look left past the pear trellises for two rows of pink seats passing above the dune fences. The [city’s photographs of the lift](https://www.torican.jp/spot/detail_1065.html) show the shade roofs, curved hangers and the view from the hill. The real dunes are a bus ride from Tottori Station. The short trip brings this visit onto the railway.

The [22 chairs](../Web/wayside-lift.js) travel on a continuous loop, flattening out at both boarding platforms and staying upright as the cable climbs. They share a single instanced draw. The [geometry check](../Web/route-lift-checks.mjs) tracks a chair around both ends and restarts the scene at the same instant partway round. The cab test removes just the moving chairs so the observation deck cannot stand in for them.

## Leaving Tadotsu on two different lines

Watch the right-hand side after Takamatsu on the Yosan and Dosan rides. A green-striped railcar turns on the [Tadotsu workshop turntable](https://www.town.tadotsu.kagawa.jp/material/files/group/14/81768118.pdf). The rim, bridge and three leads use the [dimensions of the stone pit](https://japanheritage.jp/ja/kagawa/heritage/jr-tadotsu-station-turntable). The cab and gangway follow a [photograph of a single-ended KiHa 185](https://railf.jp/news/2018/06/08/140000.html). The rotation is timed to the passing train, inspired by [a recorded turnaround at Tadotsu](https://www.youtube.com/watch?v=yBgieCr4iTs).

The [branch tests](../Web/route-branch-checks.mjs) check that the pivot stays put, the car stays in the yard and the rails line up at the beginning, middle and end of the turn. The two lines then separate towards the coast and the Yoshino gorge.

## Through the Yoshino gorge

The Takamatsu → Kochi ride bends left as a [roofed excursion boat](https://shikoku-tourism.com/en/see-and-do/13516) passes below the right window. A footbridge spans the gap. From Kochi the woven handrails first show up through the blue truss. The [Iya vine bridge](https://nishi-awa.jp/english/contents/660/) is a bus ride from Oboke in real life. The short ride brings it into the gorge and includes its [night lighting](https://miyoshi-tourism.jp/en/spot/46/?spot_classification=nature).

## The view beside the boiler

From the steam cab, the boiler fills much of the right side of the windscreen. The cab and the front of the engine stay in place. Four short routes have a second subject on the opposite bank. Both subjects stay where they are when the train turns around.

- **Tokyo to Kofu.** Look left near the end of the curve through the vineyards. A pair of rusty rails survives between the footpaths. Follow them to a brick arch with a dark lining. [Koshu’s photograph of Ohikage](https://www.koshu-kankou.jp/map/m5110.html) shows the entrance and [the industrial heritage record](https://hosp.jp/japan-industrial-heritage/en/s/65.html) describes the conversion of the old Chuo tunnel into a promenade. The playable tunnel is farther up the pass. This one ends in the hillside for scenery, with a separate grape trellis beside it.
- **Kyoto to Tsuruga.** Look left for two lanterns and the flared roof over the steps, then find the matching red gate out in Lake Biwa. [Takashima’s photographs](https://www.city.takashima.lg.jp/kanko_bunka_sports/kanko_tokusan_rekishi_bunkazai/4/6256.html) and [Shirahige Shrine](https://shirahigejinja.com/) informed the shore and the roofline. In reality Route 161 runs between the shrine and its offshore torii. This ride brings the railway to the water’s edge to show both in the same view.
- **Nagano to Matsumoto.** Bundles of rice hang over long poles above the terraces. Look between the timber legs to see the next step down the hill. [The Chikuma harvest photographs](https://tsukino-miyako.jp/16076/) show the sheaves and supports at Obasute. The short ride brings harvest and flooded plots together. On the way to Nagano, look across the track for the local reversing beside its platform.
- **Hakata to Kumamoto.** Follow the paddies to three wheels that lift water. The smallest turns fastest. [Asakura’s tourism association](https://amagiasakura.net/sightseeing_post/sanrensuisha/) shows the working wheels at Hishino. The Horikawa canal draws water from the Chikugo. This short ride brings the upstream wheels and the lift bridge downstream into one journey. They are separate excursions in the real valley.

The pictures above are references. All four models use the game’s own shared shapes, colours and lighting. The wheels rotate from elapsed game time about three fixed axles. A [placement check](../Web/route-hillside-checks.mjs) tests their speeds and keeps tree trunks clear of both the shrine and the old rails, even when a tree belongs to the next streamed section.

## From the park to the packing shed

Four more routes use both sides of the train. On a return ticket, try the other window. The positions below are measured from the first station on each line, even when travelling back. These are condensed scenes. The models are original instanced geometry, with no photographs or third-party meshes in the build.

- **Morioka to Aomori.** At the second tunnel exit, the railway bends towards six chestnut posts in a clearing. The top of the structure stays open so the sky shows between the crosspieces. Its two rows follow the [centre’s 4.2 m spacing](https://sannaimaruyama.pref.aomori.jp/wp-content/uploads/2026/06/704368d89947ae0bcef3cc7e4c561010.pdf#page=30). The [Sannai-Maruyama photo archive](https://sannaimaruyama.pref.aomori.jp/materials/photo/remains/) shows the reconstruction and the neighbouring raised buildings. Here they share a view with the apple orchards at 78%. Look across the track for the loading bay, then back for a pickup, sorting shade and boxes in the near row.
- **Toyama to Kanazawa.** Follow the curve above the river. Look up early to see all three flowers. By the time the front of the train reaches the park at 45%, the spiral stairs are at eye level and the flowers are above the windscreen. [Tonami’s design](https://www.city.tonami.lg.jp/info/5085p/) and the [Shogawa park photographs](https://shogawa1073.jp/content/435) show a 26 m tower, the green leaves and the red, white and yellow varieties above it. The short ride brings the park alongside the line before the approach to Kanazawa.
- **Shizuoka to Nagoya.** At Lake Hamana, follow the two wakes opposite Bentenjima’s gate. The separate bows, blue glazing and angled red supports come from [the photographs of *Hibiscus*](https://www.inhamamatsu.com/japanese/activity/hamanako-sightseeing-cruiser.php). [Hamamatsu’s description](https://jp-hamamatsu.com/nishi-ward/hamanako-pleasure-boat/) identifies the 150-passenger catamaran. The real sightseeing service runs farther north. The short ticket brings the boat into the channel between the rafts at 47%. Its progress follows the train’s distance so the same view returns after a resume.
- **Osaka to Wakayama.** The blue truss gives way to a bend through a terraced grove. At 80%, watch a small red motor haul crates up one sloping rail. [Suzuki Farm’s harvest photographs](https://www.mikanfarm.com/s/2004/hakobiya/1224.html) show the equipment at Shimotsu, south of the destination. The [Japan Society of Mechanical Engineers’ record of the Monorack M-1](https://www.jsme.or.jp/kikaiisan/data/images/pamphlet2019.pdf#page=6) shows how the trailers follow the rail. For this ride the carrier and boxes are enlarged and the grove is just below the Izumi hills.

The [motion checks](../Web/route-motion-checks.mjs) compare the tractor’s heading, grade and travel with the actual instanced rail, and check the boat against the surveyed water level and a restored position. Each moving group uses at most three draw calls per pass. The [route sweep](../Web/route-checks.mjs) checks the space either side of each site, including where its footprint extends into the next streamed cell.

## Watch the local reverse at Obasute

Coming from Matsumoto, look left above the descending railway. A two-car local runs past the footbridge, pauses on the headshunt, changes its lights and backs towards the platform. The benches face the other way, over the flooded terraces. These [views from the train and footbridge](https://www.rail-travel.net/archives/18522) show which side the station sits on and how the real switchback works. See also [JR East’s Obasute guide](https://www.jreast.co.jp/nagano/trip/obasute/).

The playable line stays on its grade. Both station roads and the brick platform edges share a separate, level surface above it. The short ride shows the reversing move beside the through line without a playable turnout. The [branch tests](../Web/route-branch-checks.mjs) check the pause, the return to the platform and clearance from the buffer stops.

## A departure at Hineno

On Osaka → Wakayama watch the train on the right. Its red tail lamps turn away on a climbing pair of tracks as the Hanwa line heads into the hills. From the other direction the same curve shows the white nose and blue skirt. [A photograph at Hineno](https://www.uraken.net/rail/station/jrw/line_kansaikuko.html) informed the appearance of the train. The [station guide](https://train.skygrass.net/railway/jrw/st27/hineno.html) explains the actual division of trains. The game condenses the junction into a covered platform and a separate airport service.

In Outside on the E5 back towards Osaka, look up to the right as the train draws level with the platforms. The blue beam at the end of the roof sits inside the white trim. When both surfaces lined up, the beam could flash as the origin shifted by 160 metres. The [camera test](../Web/route-stream-checks.mjs) includes that point on both approaches to Hineno.

On the way out, the two parked trains sit to the left of the airport ramp, as in [the view from the end of the platforms](https://nacl.sakura.ne.jp/rosen/hanwakansaikukosen/025hineno.htm). The longer ride opens up more of the Izumisano plain. Look for pale spans of plastic over the fields and rows of vegetables outside. The [Kinki agriculture bureau’s visit to a grower in Izumisano](https://www.maff.go.jp/kinki/tiiki/osaka/2025photo/5_mizunasu/sensyu.html) shows the two ways of growing Senshu eggplants.

On the shortest ticket, the branch curves from a point 24 metres to the right of the centreline. The last car clears the canopy just as the rails start to turn away in a portrait phone view. From a Shinkansen the approach is a broader curve. The station and the ramp turn together to keep the roof from hiding the departing train. Each car follows the two bogie positions on the outside track. A [test of the actual rail and vehicle meshes](../Web/route-branch-checks.mjs) checks the gaps and wheel contact through the bend. The [windscreen test](../Web/route-sight-checks.mjs) hides just the moving train for its comparison. It does the same with the suspended train in Chiba, the jet at Narita, the Yuzawa gondolas, the Kokura monorail and the Kushiro cranes.

## Mountain and station approaches

Coming out of the Joetsu tunnel, look for two cabins passing above the wires. The lower cabin crosses on the town side and the higher one climbs into the trees. Moving the snow shed farther down the slope gives the return trip a clear view too. See the [Yuzawa Kogen ropeway](https://www.yuzawakogen.com/green/ropeway/).

At Kanazawa the train turns towards the wooden drum pillars. The arch of the glass roof, the lattice and the little jets in front come from [Ishikawa’s photographs](https://www.pref.ishikawa.lg.jp/toshi/keikantaisho/kako_jushou/h17/motenashidome.html) and the [station walking guide](https://www.kanazawa-kankoukyoukai.or.jp/article/detail_307.html). The fountain is a miniature, with a fixed row of jets in place of the changing letters. The next ride rounds the Fukui dinosaur garden on a longer curve, giving a clearer view of the long neck from both directions.

## Under the strait

Count the rails on the approach to Seikan. [JR Hokkaido](https://www.jrhokkaido.co.jp/network/seikan/02.html) describes how freight trains and the Shinkansen share the tunnel. The [track photograph with gauges](https://www.mlit.go.jp/page/content/001893206.pdf#page=8) and [rail positions](https://www.mlit.go.jp/common/001151881.pdf#page=8) informed the shape. In the game, measure from the inside face of the shared outside rail. The first gap is 1,067 mm and the second is 1,435 mm. Each head has its own seat and fasteners. The short ride represents this shared stretch throughout. Every playable train keeps its usual wheel paths.

In the long Seikan and Kanmon bores, the last visible ring of the lining fades into shadow. The fade recedes as the actual exit comes within range. A [browser check](../Web/route-bore-checks.mjs) changes the colour of the sky behind the tunnel and counts the pixels that change in the cab and Outside. It checks for darkness inside and daylight through both portals.

The E5 and H5 have side windows high enough to show the sky above the cutting. From outside the tunnel the test projects the bounds of the first 160 metres of concrete lining into the cab view, including the whole opening and two pixels around it. This keeps the sky above the trees out of the measurement. Inside the tunnel it still checks the entire frame.

## A Komachi in the maples

On Morioka → Akita the single line curves through the mountain and divides under a pitched snow shed. A seven-car Komachi waits on the uphill track at Shidonai. Follow the red arch over the valley, then watch the rails come together beneath the second roof. [A photograph from the 1970s](https://kumanotaira.com/chiisanatabi-2.htm) shows the roof over the points and the long screen beside the railway. [Autumn views of the pass](https://ameblo.jp/tokyo-traing/entry-12091038922.html) show the Komachi on the approach. The short ride brings the bridge and the maples closer together.

The [turnouts](../Source/kaitrain2/Core/LocalLines.cpp) and overhead wire follow the same curve for 120 metres at each end. The waiting train uses the existing E6 model. Both driving ends stay between the points. The leading cab faces Morioka in both directions. The [clearance check](../Web/route-clearance.mjs) follows the diverging line under both [snow sheds](../Web/wayside-shidonai.js). The cab test hides the train and leaves the surrounding trees and track in place.

After the loop, look through the trunks on the left for a stone gate and steps leading into the cedar grove. The [Tohoku Regional Forest Office photographs](https://www.rinya.maff.go.jp/tohoku/introduction/gaiyou_kyoku/annai/midokoro/midokoro_kinpoujinjyanosuginamiki.html) show rows of tall sugi at a shrine in Semboku, a drive from Kakunodate. The condensed ride puts a shorter avenue beside the railway. The [trees](../Web/wayside-sugi.js) share a single trunk and canopy mesh. A gap in the rows opens the view towards the steps. Compare both directions through the [LSE windscreen](Captures/Track/LSE-Driver.webp) or [look back at the loop](Captures/Track/LSE-Outside.webp).

## North through the farms

On Omiya → Sendai, look for both red domes as the pasture comes into view. A Guernsey looks up beside its calf and the water trough, then lowers its muzzle again. The herd takes its markings from the [spring turnout at Minamigaoka Farm](https://www.minamigaoka.co.jp/info/detail/314) in the Nasu highlands. The silhouettes, fences and farm buildings are a composite.

On Morioka → Aomori the tunnel opens into the apple harvest. Look for a little white truck, picking ladders and stacks of wooden boxes where the rows break, with the Hakkoda massif behind them. See [field photographs from an Aomori harvest](https://furufumu.jp/knowledge/5910) and the [growers’ illustrated calendar](https://www.aomori-ringo.or.jp/method/). On the return from Aomori, a second loading point across the line brings the harvest into the right-hand pane as the shed goes behind the left pillar. The visibility check removes only the equipment and loaded boxes. The packing shed alone cannot pass it.

## Across Hokkaido

On the Ozora, the two [Tomamu hotel towers](https://www.snowtomamu.jp/winter/hotel/tower/) appear together below the cab roof. The green and red walls break into pale panels towards the top. The two silhouettes separate in the view from either tunnel. The height field uses a fixed point near Tomamu for the whole short ride, even as the line sweeps into the Tokachi pasture. The [resort access guide](https://www.snowtomamu.jp/summer/en/access/) locates the resort on the train journey.

On the Hokuto, coming from Hakodate, the tunnel mouth frames the three furnaces of Muroran. Coming from Sapporo, the line bends around the quay and reveals white suspension cables. The [city’s night photographs](https://www.city.muroran.lg.jp/gallery/p01/) and [Hakucho Bridge guide](https://muro-kanko.com/see/hakuchouoohashi.html) informed the towers and lights. The [view along the deck](https://muro-kanko.com/wp-content/themes/muro-kanko/image/see/keikan/hakuchouoohashi/image_01_pc.jpg) shows the round foundations and the braces below the top crossbeam. The cab check measures the white bridge independently of the blue crane and tank farm. This is a compressed harbour view. The bridge crosses the bay beside the railway. On the Sanyo ride through Ube, the mill still stands alone.

The turn out of Asahikawa opens onto the family of flower bears at [Kitasaito Garden](https://kawatabi-hokkaido.com/2022/03/09/14321/). The pale bear by the flowerbeds faces arrivals. A brown bear with a raised paw looks back towards departing trains. Farther north on the Soya line, two groups of three turbines line up across the grass. This condenses the [Sarobetsu coast and Otonrui wind farm](https://www.north-hokkaido.com/itineraries/detail_10.html) into the train journey. The groups at Hokuei and the Tsugaru Strait keep their staggered spacing.

## A yellow flag at Kayanuma

On the short ride from Kushiro, watch for a yellow flag on the right two thirds of the way to Shibecha. Look across the rails for a pair of cranes opening their wings. You can also see birds bending their necks to feed. On the return, the log station passes on the left. Both flights over the river are still there.

[JR Hokkaido’s guide to the Senmo Line](https://www.jrhokkaido.co.jp/global/pdf/e-audio-senmou.pdf) describes the cranes that used to be fed by the station staff. In the [local account in Asahi](https://www.asahi-mullion.com/column/article/station/1402), the stationmaster began feeding them in 1964. The following winter a yellow flag told passengers when birds had arrived. The flag in the game recalls that practice. The [platform photographs and historical pictures](https://ishikari210.blog.fc2.com/blog-entry-1053.html) show the dark logs, the pale gable over orange doors, the short paved area and the feeding ground opposite. I used [these crane photographs](https://orbis-pictus.jp/en/article/tancho.php) for the folded feathers, bent necks and red crowns. The models use the game's own shapes and materials. No photographs are bundled.

The [snowbanks](../Source/kaitrain2/Core/Wetland.cpp) leave room for a 72 m platform on the outside of the curve. Each four-metre section uses the local rail frame. The [platform test](../Web/route-platform-checks.mjs) follows the kerb and both edges of the path in the actual mesh. The [waiting room](../Web/wayside-kayanuma.js) and snow clearing share one coordinate, 65% of the booked distance from Kushiro. Passing here adds no stop. The moving wings opposite the shelter use four instances of the same wing as the birds in flight.

Compare the [daylight and evening views](TrackChecklist.md#a-yellow-flag-at-kayanuma) through six different cabs. For the [visibility check](../Web/route-sight-checks.mjs) the E233 approaches each side of the platform twice. The first pass measures the waiting room’s log walls, doors and gable. The second measures the birds across the line. Each pass compares a frame to an identical one with only the subject removed, every 20 m. The two cab layouts use the same points in both directions.

| Subject | Towards Shibecha | Towards Kushiro | Desktop span out / back | Phone span out / back |
| --- | ---: | ---: | ---: | ---: |
| Log station | 62.84% | 32.95% | 60 / 60 m | 100 / 100 m |
| Feeding ground | 63.1% | 33.1% | 120 / 120 m | 100 / 100 m |

```sh
MARSH=1 APPROACH=1 DETAILS=1 BUILD="$SCENERY_60" node Web/route-sight-checks.mjs
MARSH=1 APPROACH=1 DETAILS=1 BUILD="$SCENERY_60" DEVICE=phone BROWSER=webkit node Web/route-sight-checks.mjs
```

## Snow on the Senmo line

Between Kushiro and Shibecha, two flights of red-crowned cranes cross the rails in opposite directions. Look for their black and white wings fanning out above the reeds. The [wings](../Web/wayside-cranes.js) share a single instanced draw per flock. Watch the shallow snow between the rails. Groups of sleepers emerge on both sides of the river and the raised drifts leave the flangeways open. The same snow sits on the same sleepers on the way back. The birds keep their height above the rails and cross farther ahead so their wings are visible through the top of the windscreen. See [Seiya Nakai’s winter photographs of the line](https://www.sanyo-chemical.co.jp/magazine/wp/wp-content/uploads/2021/02/no524yurutetsu.pdf#page=2) and the [national park’s guide to winter birds](https://www.env.go.jp/nature/nationalparks/list/kushiro-shitsugen/try/course/01/).

On the longer tickets, watch [the flight from both directions in the E5](Captures/Track/Cranes.webp). Three birds pass before the larger V when you first reach the river. The flight covers less sky per metre on a faster ticket. [Tsurui Village’s photograph](https://www.vill.tsurui.lg.jp/soshikikarasagasu/sangyoshinkoka/shokokankogakari/1/tancho/638.html) shows the open V. The [Hokkaido Development Bureau’s view of the marsh](https://www.hkd.mlit.go.jp/ky/kn/dou_kei/ud49g7000000iig7-att/04a.pdf#page=6) shows the river bends and three birds flying in a diagonal line. The extra birds use the same geometry and drawing calls as the others.

The [moving test](../Web/route-flight-checks.mjs) starts 205 metres before the first flock. It drives at normal E5 speed and checks the birds every three frames. The test repeats the normal view to check for noise, then hides just the flying birds and leaves their shadows on the snow. Each qualifying view must pass the same size and screen position thresholds as the other landmarks. In desktop Chromium the longest run of consecutive samples spanned 1.85 seconds towards Shibecha and 1.75 on the return. On the earlier build the figures were 0.70 and 0.50 seconds. Portrait WebKit measured 2.20 and 2.25 seconds on the revised ride. The [earlier build](https://github.com/weston/kaitrain2/commit/0908fc7528f6172e95d69a7da901d4dc4e6f9fc6) and the [revised one](https://github.com/weston/kaitrain2/commit/52d5d5d90b91e5e0808db500ce2ce46efed3d4fb) use matching positions and simulation steps in the sheet.

The shallow windows of the raised observation cabs made the first flock brief on the return from Shibecha. On the 2,560 m ride I tried spacing the leading trio about 28 m, 40 m and 55 m ahead of the V. At 55 m, the uninterrupted run of 20 m samples doubled from 40 m to 80 m in both raised cabs on desktop. The first group now leads by at least 55 m, increasing to 82 m on longer rides. All twelve birds still share the wing geometry.

These are the longest uninterrupted views in seconds on the moving train. Each cell compares [the earlier flight](https://github.com/weston/kaitrain2/commit/6bebf5f517e6325a00a3e39e9d91dcca83c785e8) with [the revised flight](https://github.com/weston/kaitrain2/commit/98f7e5cdb49ff092a43632754cd2394fe3ed9de9). Both runs use the same daylight, tick rate, camera and train. The photos show three instants per direction, starting about 132 m from the crossing. The new group has already flown past by the third frame.

| Cab and photos | Layout | To Shibecha | To Kushiro |
| --- | --- | ---: | ---: |
| [GSE](Captures/Track/Cranes-GSE.webp) | Desktop | 3.45 → 4.70 | 2.25 → 3.30 |
| [VSE](Captures/Track/Cranes-VSE.webp) | Desktop | 3.30 → 4.40 | 2.10 → 3.10 |
| GSE | Phone | 5.00 → 5.85 | 3.60 → 5.40 |
| VSE | Phone | 5.05 → 5.85 | 3.65 → 5.40 |

With the repeat exposure and fixed shadows, both desktop VSE return measurements were one sample (0.05 s) shorter. I repeated the revised flights with the [60-train fleet](#which-window-to-watch). In that version the VSE gave 4.50 s out and 3.45 s back on desktop, 5.85 s out and 5.70 s back on the phone. The E5 and GSE reproduced the earlier revised times in both directions and layouts. The Chuo Rapid also reproduced both revised views of the [jet at Narita](#landing-at-narita).

## A steadier view into the station

On the Shizuoka approach, watch the strip of dark glass run around the cream building. The windows and the ceramic wall used to overlap. From far away the renderer could draw either surface in front. The glass now sits in its own opening, like the end windows in the vaulted halls at Kanazawa and Takamatsu. At Shibecha you can see the red edge of the roof under a single blanket of snow.

To draw these fine details from the cab, [the renderer](../Web/scene.js) uses the empty space immediately around the driver's eye. The [cab check](../Web/route-cab-checks.mjs) measures the closest fitting in every train, including the space behind the driver. The corners of the near clipping plane fit within a 15 cm radius on all five test layouts. This leaves the eye, field of view, angle and instruments in place. Full trips keep the original settings.

At each 160 m boundary the [streaming test](../Web/route-stream-checks.mjs) compares both camera views over 0.4 mm of travel. It checks the whole frame and every 12 × 12 square within it. Even a single window that flashes can fail the test.

The [approach to Yokohama](Captures/Track/Yokohama-Boards.webp) shows a smaller change. Look inside the square on the hanging board. At 1,120 m the 323 driver is still 77 m from the board. In the [earlier view](https://github.com/weston/kaitrain2/commit/18505d547c1bafe6f04da494af64e964f95781a6) the dark casing sits 3 mm behind the printed name. Sometimes it covers the lettering. On the [revised platform](https://github.com/weston/kaitrain2/commit/c434f047e30958c2fb4e0869b52fad4569b31d48) the print closes an opening in the frame. The exit signs and timetables use the same construction.

The two close views are 0.4 mm apart on the 1,280 m ticket. Both use daylight in portrait WebKit at 390 × 844 with the HUD hidden. Of the 144 pixels inside the small square, 94 changed in the first build and one in the second. The count uses the original frames and a change greater than 32 on any colour channel. The upper views crop the windscreen. The lower ones enlarge the same 48 × 46 pixels without smoothing. The [geometry test](../Tests/SceneryTests.h) also checks the reverse face of each sign at both ends of the line.

The front glass also reflects the landscape. On the snow at Kushiro, the first face of the reflection cube could pick up a shadow from 160 m away. On short rides [the reflection](../Web/finish.js) now waits one frame at boarding and when the local origin changes. The normal frame updates the shadow map, so no extra shadow pass is needed.

Follow the [windscreen through the Tama crossing, Seto Ohashi and the Kofu tunnel](Captures/Track/Reflections.webp). A bridge or tunnel used to reset the reflection, so the glass went dark for six frames. The previous reflection now stays visible while the train moves across. The [moving test](../Web/route-reflection-checks.mjs) runs the E233 at normal speed and samples the same rectangle in Outside, one frame apart. It checks every change between open track, bridge and tunnel in each direction, plus the first 160 m boundary on every trip. The sheet shows the same crop of the train from both builds.

A thinner object could still flash across a large area of glass. At 640 m out of Yokohama a single mast filled a column of the small reflection texture. [The same patch of glass](Captures/Track/Glass.webp) shows the effect as the train moves 0.4 mm across the boundary. The largest change in a 12 × 12 square fell from 96 pixels to four on the Shimakaze and from 144 to four on the Hinotori. The [comparison](../Web/route-glass-checks.mjs) checks every square in each 1,056 × 594 frame after the reflections settle. The enlargement stays on the original spot.

On short rides the windows now sample four directions half a texel to either side of the reflected ray. They share the existing 192 × 192 cube faces. This adds no scene pass, no texture and no new material. The compact renderer skips the probe. The full-length rides continue to use the single sample.

To reproduce that sheet, combine [scenery at cbcb287](https://github.com/weston/kaitrain2/commit/cbcb28741bf28360153454dcd9acdf29eea0f3ec) with [main at 2efbeaf](https://github.com/weston/kaitrain2/commit/2efbeaf12f73909c2be2c413e9b36b458a734af4) in a separate test checkout. Build once with `Scripts/web.sh build`. Set `BEFORE_BUILD` to a copy of that staged Web directory and `BUILD` to a second copy containing the revised `finish.js` from this branch. Run the test on the branch with those paths and `OUT` set to the destination directory. Both versions have the same six-car Shimakaze and eight-car Hinotori. Omit `BEFORE_BUILD` and `OUT` for a check of just the current build.

```sh
BEFORE_BUILD="$BEFORE_BUILD" BUILD="$BUILD" OUT="$OUT" node Web/route-glass-checks.mjs
```

Watch the cars on the Tokyo side of the Chiba canal from Outside. They used to vanish a block at a time when the train crossed an invisible boundary. The [traffic renderer](../Web/life.js) now follows each car individually out to the haze. The near and distant models share their vertices and paint. Beyond 190 m the wheels keep their tyres and lose the small metal fittings. The test matches each car ahead of the viewer within two millimetres on either side of the boundary.

From the LSE on the way back from Chiba, watch the [freight yard through the right window](Captures/Track/Chiba-Freight.webp). The red container was 25 m from the cab. On the [first pass](https://github.com/weston/kaitrain2/commit/0cf91e2f0441bf7477f7d445b0b11a7904ecd1be), two lids competed for the same pixels. The [corrugated mesh](../Web/wayside-land.js) now supplies the walls and the steel plates close both ends. That also removes 96 triangles from every detailed container. The [test](../Web/route-water-checks.mjs) looks down at the lid and up at the base. It found two hits at the same height on the old model and one after the change.

Each column shows the same 0.4 mm movement on a 2,080 m ticket at 1,280 m from Chiba. I counted 111 changing pixels in the outlined 12 × 12 square before the [repair](https://github.com/weston/kaitrain2/commit/f8b8e33cdd440f9c06c280c5fd73319d71cd5996) and zero afterwards. The busiest square anywhere in the new frame had four. Both runs used Chromium at 1,056 × 594, in daylight with the HUD hidden.

The same check caught a flash across Lake Hamana on the longer Tokyo → Nagoya ticket. The high windows at the paper works now sit between the wall panels, including at the ends of the sheds. At Tsuruga the gallery beam extends beyond the workshop glazing. At the Yodo the service walkway overlaps the end of the iron bridge. You can see both ends from Outside. The quick test now covers both station throats and the transitions between open line, bridge and tunnel on the actual ticket.

The [coach renderer](../Web/coach.js) reuses the fixed paint finishes of the passing services. The game releases their geometry when the ride ends. The streaming test boards Tokyo → Yokohama three times, alternating with the Chiba line. On the final two visits it checks that the paint shaders have the same IDs and the same number of materials using them.

A quick exit can unload the passing train while Chromium is still linking its shaders. The train leaves the scene and releases its geometry immediately. The game waits for Three.js to finish linking before it releases the local materials. The [quick exit test](../Web/route-release-checks.mjs) delays the completion signal, leaves each of the 14 affected lines in both directions and checks that the browser frees the programs safely. On the Tama it also draws the second E233 from Outside. It checks that the instance buffers go away as soon as the train leaves and that the same number of shader programs remain after each pass.

### A flash beside the steam cab

From the left window of the Yamaguchi, the first few metres of concrete can fill a corner of the glass. Look at the trackside end of the platform in the [four pairs of close views](Captures/Track/PlatformEnds.webp). On the short rides the [dark strip](../Source/kaitrain2/Core/Platform.cpp) used to overlap the ends of both concrete beams. It now fits the 6 mm gap between them. This only changes the two exposed ends. The paving, yellow line, doors and stopping point stay in place.

The [test](../Web/route-glass-checks.mjs) takes a frame 0.2 mm before the last change of origin and a second 0.2 mm after. The numbers below count the most changed 12 × 12 square anywhere in the frame, so the square can move. A pixel counts when a colour channel changes by more than 32 out of 255. The sheet enlarges the same area on both builds.

| Cab and station | WebKit layout | [Before](https://github.com/weston/kaitrain2/commit/0b089d372d635ec7ef497e293d34f155157f9ef3) | [After](https://github.com/weston/kaitrain2/commit/da89d10467f524093786516a5c10370a095e5618) |
| --- | --- | ---: | ---: |
| Yamaguchi at Okayama | Portrait phone | 71 | 10 |
| D51 at Chiba | Portrait phone | 48 | 18 |
| Yamaguchi at Osaka | Tablet | 71 | 11 |
| Yamaguchi at Takasaki | Tablet | 62 | 16 |

The same four views now fail the automated check if 48 or more pixels change in a square. I repeated the last 160 m boundary in every cab on 14 lines both ways. Of those 7,840 comparisons the highest count was 29 on desktop, 28 on a portrait phone, 30 on a tablet and 23 on a landscape phone. These are browser layouts on a Mac.

For a wider check on [the preceding build](https://github.com/weston/kaitrain2/commit/0b089d372d635ec7ef497e293d34f155157f9ef3), I followed the E233 over all 51 short lines in both directions on desktop and portrait phone. I also checked the Paleo Express, Sunrise, 885, Rail Star, 16-car Max, E353 and 400 on the same 14 lines as the platform test. Driver and Outside gave 25,016 pairs of frames at 12,508 boundaries. The test matched 449,775 positions of moving road vehicles across those boundaries. The busiest square in the two cameras changed by 63 pixels.

To repeat the platform comparison, set `BEFORE_BUILD` to the staged `BuildLocal/Web` directory from [0b089d3](https://github.com/weston/kaitrain2/commit/0b089d372d635ec7ef497e293d34f155157f9ef3). Run the following from the current checkout after the [browser setup](#reproduce-the-comparisons).

```sh
PLATFORMS=1 BEFORE_BUILD="$BEFORE_BUILD" OUT=BuildLocal/ends node Web/route-glass-checks.mjs
lines=1,3,4,8,17,28,31,33,34,35,40,41,44,50
FLEET_ARRIVALS=1 ROUTES="$lines" node Web/route-stream-checks.mjs
for layout in phone ipad landscape; do
  BROWSER=webkit DEVICE="$layout" FLEET_ARRIVALS=1 ROUTES="$lines" node Web/route-stream-checks.mjs
done
```

## How an approaching train takes the curve

On the Hakubi Line from Okayama, the Sunrise sleeper comes towards the cab north of the waterfall. The passing train follows the curve of the other railway. It can be partway through the change of track spacing while the player is still on a straight section.

Each car rests on two bogies. Their centres can be at different distances from the ends of the car. The six-car Rapi:t, for example, has more overhang under the cab than at the gangway. The [carriage calculation](../Source/kaitrain2/Core/Journey.cpp) counts cars from the leading end and places each bogie in the direction the train actually faces. It takes the chord between them to turn the car body. Car zero needs an explicit direction too. Changing the sign of a zero index used to leave that information out.

On the ten-car VSE and eleven-car LSE, consecutive cars share a bogie. The [articulation check](../Tests/VseTests.h) follows the joints and both wheelsets over the station curves. It checks the shared pivots to within 1 mm and the wheel contacts to within 4 mm.

The [native check](../Tests/SceneryTests.h) walks the 500 Series, Rapi:t, GSE, VSE and LSE from the leading coupler. At four positions across the two station approaches it compares the midpoint and direction of every bogie pair with the rails beneath them. It covers both tracks, both directions and the reversed route. A test build that kept the offset facing forwards failed on the reversed train.

The [Seto walkway comparison](Captures/Track/Seto-Walkway.webp) shows the Sunrise nearing Takamatsu. In Outside, the concrete and steel at the lower left of the picture used to share an end face. At the 1,920 m boundary in Chromium, a ray from the camera hit both surfaces at 20.62584 m. The walkway now fits between the concrete kerb and the outer girder, and the concrete sits on the slab. The full-length Bisan crossing keeps its deeper deck.

The upper row shows the full 1,056 × 594 view. The lower row enlarges the same 60 × 58 pixels at the lower left. Each build uses two samples, 0.2 mm either side of the boundary. The largest number of changing pixels in any 12 × 12 square fell from 103 on [6a0e625](https://github.com/weston/kaitrain2/commit/6a0e625e1b3ac04af481971e2934a38ff29215e8) to 8 on [18505d5](https://github.com/weston/kaitrain2/commit/18505d547c1bafe6f04da494af64e964f95781a6) in **both directions**. The test still rejects 96 or more. The [native check](../Tests/SceneryTests.h) now measures where the three surfaces meet at both ends and on both sides of the deck.

```sh
TRAIN=285 ROUTES=41 ALL_SEAMS=1 node Web/route-stream-checks.mjs
BROWSER=webkit DEVICE=phone TRAIN=285 ROUTES=41 ALL_SEAMS=1 node Web/route-stream-checks.mjs
```

## The seven cars at Yonago

On the short ride towards Okayama, a cream cab appears beside the blue truss. Count the two rows of windows as the sleeper goes past. The last red lights disappear around the curve near Yonago. The sequence takes the train from the Hino River country into town in a few seconds. See [hiyukiro’s photograph of the Sunrise Izumo on the Hino River bridge](https://raillab.jp/photo/536790) and [JR West’s route and car diagrams](https://www.jr-odekake.net/railroad/train/sunriseseto_izumo/). Neither photograph nor diagram ships in the game. The encounter can happen in daylight or at night regardless of the real timetable.

The earlier pictures used the short three-car workshop 285. The opposing train now uses the seven-car formation from the game, including the different lengths of the two end cars. The scene keeps the tail visible until the last car clears the viewing distance. The [passing train](../Web/Bridge.cpp) carries the full exterior, the original pattern of openings and thin partitions behind the sleeping compartments. It leaves out the beds and furnishings inside the private cabins. Boarding the 285 still gives you all 158 places.

I compared three versions of the passing train at ten positions before, during and after the encounter. I used the E233, Max16, 285 and E353, both directions and both cameras. Each layout had 160 views per version. The table shows the highest draw count and highest number of triangles recorded by the renderer in the **E233 Driver** subset. The two peaks can occur on different frames.

| Layout | Three-car workshop model | Seven cars with beds | Seven cars with partitions |
| --- | ---: | ---: | ---: |
| Desktop | 387 draws · 1,955,506 triangles | 526 · 2,652,938 | 446 · 2,196,386 |
| Portrait | 227 draws · 727,404 triangles | 328 · 1,172,740 | 280 · 900,868 |

The partitions save 48 draws and 271,872 triangles at the portrait peaks compared with the fully furnished version. The longer train still costs more to draw than the short one. These counts describe rendering work at the encounter. See [frame times](TrackPerformance.md) for measured intervals.

The [daytime](Captures/Track/Hakubi-Driver.webp) and [night](Captures/Track/Hakubi-Outside.webp) sheets compare [32f1e12](https://github.com/weston/kaitrain2/commit/32f1e12f30595b73d52785c12c51c1d40ce37603) with [0b089d3](https://github.com/weston/kaitrain2/commit/0b089d372d635ec7ef497e293d34f155157f9ef3). Each row keeps the same 2,240 m E233 ticket, progress, sky, camera and hidden HUD. The centre display belongs to the cab. To repeat the shots, set `BEFORE_BUILD` to the earlier staged Web folder and run these commands against the later game.

```sh
HAKUBI=1 node Web/track-review.mjs
PANELS=1 OUT=Docs/Captures/Track node Web/route-glass-checks.mjs
PANELS=2 OUT=Docs/Captures/Track node Web/route-glass-checks.mjs
```

The last two commands also work without `BEFORE_BUILD` or `OUT` for a check of the current build. At eight boundaries, the camera moves 0.2 mm either side of the point where the game moves the origin. The test compares two settled 1,056 × 594 frames. It scans the whole frame, then counts the largest number of changed pixels in any 12 × 12 square. The [streaming test](../Web/route-stream-checks.mjs) requires fewer than 48 in those particular desktop views. The magnified crops below use the same place in all four frames.

- [Narita, Sapporo and Yonago](Captures/Track/Panels.webp) show the leading edge of a parked plane’s tail, the windows in the station and the sleeper in each camera. The worst patches went from 60, 62, 67 and 60 changed pixels to 10, 11, 35 and 5.
- [Tama, Fukuyama, Yuzawa and Kushiro](Captures/Track/Edges.webp) show where two car ends met the body panels, the stone sill below the ropeway and a reflector on a snow post. The counts went from 69, 71, 58 and 79 to 5, 10, 20 and 9. The end panels stop at the inside of the side sheets on the passing E233 and 500. The player’s models keep their original bodies.

## Changing trains between rides

I also checked the [combined renderer](https://github.com/weston/kaitrain2/commit/08db81d3e3c6b5b384763c50f607d833d8ec52ef) against [main with the Chuo Rapid and revised steam motion](https://github.com/weston/kaitrain2/commit/147d72b458241c3520376d75e1baee0a701d31e7). These two builds have 55 trains. All 5,610 journeys on each build reached the mark within 1.19 m. Ticket lengths matched, and 4,124 journeys ended on the same simulation step. The largest difference was 1.11 s on the 8620, and 0.092 s on the E233.

When the player changes lines, the next train can reuse the previous train’s paint programs for its first draw. A passing service can be out of view and still compiling when you leave. On this pair the [train change test](../Web/route-swap-checks.mjs) boards ten tickets three times, including a D51 and C11 with moving rods, both E233s and the Komachi waiting at Shidonai. The last two passes must have identical geometry, program and buffer counts after every ride.

With the [revised Sunrise and 323](https://github.com/weston/kaitrain2/commit/c434f047e30958c2fb4e0869b52fad4569b31d48), the test adds eight tickets per pass. One change takes you from passing the Sunrise on the Hakubi Line in a steam train to driving a Sunrise past another one, then across Seto Ohashi. The test also visits the Osaka Loop train and the airport express. The test counted reuse of shared programs on all three layouts. With the GSE and VSE there are 22 tickets per pass. The LSE adds two more, from the coast at Shizuoka to the waiting Komachi.

On the Akita line the train in the loop is waiting to go to Morioka. Drive past it in the other direction and it should still say Morioka. The [sign check](../Web/route-destination-checks.mjs) reads the English lettering as the game paints each sign. It checks both trains on all 14 routes with another service. The LSE has a curtain with three service names. The 201 has a separate service blind below its destination board. The test checks each curtain at both ends, including the Holiday Rapid panel on the 201. Steam engines and freight trains have no passenger destination board. Neither does the DF200 on Seven Stars. A passenger train coming the other way still needs the correct destination.

With the [60-train fleet](https://github.com/weston/kaitrain2/commit/d48ed22de2ec4e122e4f8968e54786524dcbfaef), the sign checks covered 1,680 tickets per layout. The swap checks verify that the browser keeps the same program object for each shared finish. Removing the one-frame delay in a test copy caused the E233 to rebuild its paint when changing from the Tama crossing to the Chiba canals.

On the [70-train build](https://github.com/weston/kaitrain2/commit/da89d10467f524093786516a5c10370a095e5618) the player and passing train signs matched their destinations on 1,960 tickets per layout in desktop Chromium and portrait WebKit. The swap test checked 72 departures on each of the desktop, phone and tablet layouts. All three reused the shared paint programs. The quick exit test also passed on all three, releasing 266 programs on each layout.

```sh
node Web/route-swap-checks.mjs
BROWSER=webkit DEVICE=phone node Web/route-swap-checks.mjs
BROWSER=webkit DEVICE=ipad node Web/route-swap-checks.mjs
export TRAINS=E233,E5,H5,N700S,Kamome,Chuo,GSE,VSE,LSE,E6,E7,923,0,500,E4,E235,E259,KiHa40,285,100,200,700,800,E8,E3,E2,D51,C62,C11,C57,C58,8620,9600,103,201,205,G1000,OM400,Rapit,K80000,K50000,N100,001,AE,E261,Stars,E001,87,EF210,EH500,DD51,M250,300,E1,E956,500W,Gunma,323,E926,G1140,Annaka,Yama,Ginga,Hito,RailStar,400L,Paleo,Max16,E353,885
node Web/route-destination-checks.mjs
BROWSER=webkit DEVICE=phone node Web/route-destination-checks.mjs
unset TRAINS
```

## Which window to watch

The [fleet guide](TrackFleetSightlines.csv) gives a landmark for each train, line and direction. It covers 70 trains on all 51 lines both ways, with 96 different subjects. On 59 of the 102 journeys, switching trains can change which landmark the guide suggests. In 107 of the 7,140 rows the same landmark has different viewing points on desktop and phone.

The [previous guide](https://github.com/weston/kaitrain2/blob/3efd2814bc8fd9352fa0f12dbedf52d939807c9d/Docs/TrackFleetSightlines.csv) still works with the 60-train game. Of its 6,120 tickets, 606 have a different length in the 70-train game on both branches. For example, the E4 now reaches the red truss at a different percentage of the ride. Each guide uses the distances from its own build.

[Look through six of the new cabs](Captures/Track/Six-Windows.webp). On the Max leaving Asahikawa, the flower bear comes into view on the left. Look at 8.44% on a phone or 9.01% on desktop. On the Paleo Express from Osaka, look past the boiler for a blue bridge at 61.86%. On Seven Stars coming back from Tottori, the wiper can hide the chairlift over the dunes. Look out for the pear crates and ladders at 42.48% instead.

[Find the lighthouse between the bridge posts](Captures/Track/Cab-Sightlines.webp). On the 200 series from Takamatsu the centre pillar hides much of the lighthouse at 43.21%. At 44.68%, about 80 metres farther on, look to its right for the white tower and dark lantern room. The desktop check found 3,780 pixels of the light at the new point, up from 471. On the 400 series going the other way, look for the red roofs of Iwakuro at 39.27% on the phone. On desktop, watch them cross the right window at 41.92%.

The same sheet shows the E2 meeting the E233 on the Tama crossing. The narrow windscreen crops the rim of the Ferris wheel farther along the line. The meeting at 52.44% fits between the wipers on both screens.

On the E6 from Shizuoka, the red bridge at Nebukawa first looks like a small red arch at the end of the tunnel. At 45.76% the red beams surround the cab. On longer Tokaido tickets the guide uses the approach to the truss from the boarding end to find that view.

The low sunblind in the 201 series leaves a narrow view above the dashboard. Going to Chiba, look for the orange funnel of the canal boat at 14.88%. On the way back it appears at 68.88%. From Nagasaki, the tunnel exit frames the red gate at Takeo Onsen at 40.39%. All three views work on both screens.

The [earlier sheet of six windscreens](Captures/Track/CabWindows.webp) from the [60-train guide](https://github.com/weston/kaitrain2/blob/3efd2814bc8fd9352fa0f12dbedf52d939807c9d/Docs/TrackFleetSightlines.csv) shows how the same scene fits in a desktop window and on a portrait phone. From Akita, the waiting Komachi sits in the middle of both E233 views at 34% of the trip. From Nagoya on the C57, the catamaran on Lake Hamana appears through the front window at 42.24% on the phone. On desktop, look through the left window at 50.99% to see its two bows. The columns show two screen sizes on the same game build.

On the Senmo line from Kushiro, look through the front window of the D51 as you approach Kayanuma. At 70 metres from the platform centre, look left for the crane families. On a wide screen the nearest pair passes the side window 30 metres later. On the way back, watch for the log station with a yellow flag. You can see its gable between the pillar and the boiler.

The [viewing positions](../Web/route-viewpoints.mjs) describe the photographs. They never move the camera or any scenery in the game. On longer short tickets the cab can reach the same view at a different percentage. Most positions follow a named landmark by distance. For example, the Seikan check starts 26 metres before the tunnel on longer tickets. On a narrow phone screen a pillar can hide something you can see through the side window on desktop. The guide can give two positions for the same subject. An engine with a long boiler may offer a better view of a different landmark on that line.

With `APPROACH=1`, the [browser check](../Web/route-sight-checks.mjs) takes samples every 20 metres up to 80 metres before and after the listed position. At least four consecutive samples have to show the subject, including the view at the listed point. Visibility can extend beyond the last sample. The game draws the normal scene twice to measure noise. Then the test hides just the subject and holds the shadows fixed. A crane's shadow on the snow can still be visible after the bird disappears behind the cab roof.

I checked 128,278 positions around the 14,280 photographs. A few checks near a station end at the limit of the ticket. Across both screens, 10,706 views showed the subject over the full 160 m. The shortest stretches lasted 60 m.

| Visible stretch | Desktop Chromium | Portrait WebKit |
| --- | ---: | ---: |
| 160 m | 5,442 | 5,264 |
| 140 m | 467 | 823 |
| 120 m | 581 | 587 |
| 100 m | 326 | 361 |
| 80 m | 270 | 95 |
| 60 m | 54 | 10 |

I also took the E233 over the 102 journeys in WebKit on a 1,024 × 768 tablet layout and an 844 × 390 landscape phone layout. The shortest visible stretch was 80 m on both. On the tablet, 78 of the 102 subjects stayed visible across all 160 m. On the landscape phone, 75 did. For 14 additional views of the mountains, marsh and Miyajima the shortest stretch was 80 m on the tablet and 60 m on the landscape phone.

The [same thresholds](../Web/route-sights.mjs) apply to every cab. A pixel counts if removing the subject changes a colour channel by more than 22 out of 255, provided two normal renders agreed to within eight. The subject must cover more than 0.05% of the screen and change more than twice as many pixels as the repeat render. After excluding the leftmost and rightmost 5% of the frame, at least 0.03% of the full image must still show the subject. It takes a person to judge how easy the landmark is to recognise.

The [six examples between the pillars](Captures/Track/Cab-Sightlines.webp) have one extra check. For these examples, at the centre of the approach, pixels inside the edge margins must cover at least 0.1% of the full screen. In every example one of the two earlier photos fell below that mark. Both screens now clear it in all six examples. The general approach test keeps the same thresholds for every train.

I checked the 30 revised journeys in WebKit on the tablet and landscape phone layouts too. On the G1000 and G1140 the edge of the cab on a tablet hides the feeding area at Kayanuma. From Kushiro, look instead for a flock crossing in front of the train at 37.81%. On the way back, watch for the cranes feeding beside the station at 32.46%. The landscape phone can use the desktop views in both directions.

```sh
for cab in G1000 G1140; do
  for layout in ipad landscape; do
    BROWSER=webkit DEVICE="$layout" TRAIN="$cab" ROUTES=50 APPROACH=1 DETAILS=1 node Web/route-sight-checks.mjs || exit 1
  done
done
```

The [report](../Web/route-sight-report.mjs) checks the train, direction, landmark, camera position and screen size. It checks every visibility flag against the saved pixel counts, requires a complete set of samples within the ride and matches the middle sample to the saved view. In the ordinary `test-rides` run, the [survey checks](../Web/route-checks.mjs) verify that both proposed positions lie inside each ticket and the scene contains the chosen subject.

I repeated all 70 trains on [38067d6](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f). The report matched the [earlier guide](https://github.com/weston/kaitrain2/blob/a558660ecb101c3d34838b0e6acfd1e140dc76be/Docs/TrackFleetSightlines.csv) byte for byte. After inspecting the photographs I changed where to look on 30 journeys across 18 trains. I retook the affected views on that same build. Each of the 58 new photos shows more of the chosen subject inside the frame. Moving the centre of a set of samples can shorten the measured stretch, particularly where a subject is about to leave the side window.

To repeat the survey, follow the build and browser setup in [Reproduce the comparisons](#reproduce-the-comparisons). Use the game and test scripts in this checkout. The commands use Chromium at 1280 × 720 and WebKit at 390 × 844. For one train, set `TRAINS` to its code, such as `323`. Each browser checks 102 journeys per train.

```sh
export TRAINS=E233,E5,H5,N700S,Kamome,Chuo,GSE,VSE,LSE,E6,E7,923,0,500,E4,E235,E259,KiHa40,285,100,200,700,800,E8,E3,E2,D51,C62,C11,C57,C58,8620,9600,103,201,205,G1000,OM400,Rapit,K80000,K50000,N100,001,AE,E261,Stars,E001,87,EF210,EH500,DD51,M250,300,E1,E956,500W,Gunma,323,E926,G1140,Annaka,Yama,Ginga,Hito,RailStar,400L,Paleo,Max16,E353,885
printf '%s\n' "$TRAINS" | tr ',' '\n' | while IFS= read -r train; do
  TRAIN="$train" APPROACH=1 OUT="BuildLocal/sights/$train-desktop" node Web/route-sight-checks.mjs || exit 1
  TRAIN="$train" APPROACH=1 DEVICE=phone BROWSER=webkit OUT="BuildLocal/sights/$train-phone" node Web/route-sight-checks.mjs || exit 1
done
REPORT=BuildLocal/TrackFleetSightlines.csv node Web/route-sight-report.mjs
unset TRAINS
```

To make the [views between the pillars](Captures/Track/Cab-Sightlines.webp), run the survey with at least `E2,200,400L,E8,103,G1000` and use `EXAMPLES=clear node Web/route-sight-sheet.mjs`. This writes `BuildLocal/Cab-Sightlines.webp`.

To make the [six new examples](Captures/Track/Six-Windows.webp), run the survey with at least `RailStar,400L,E353,Max16,Paleo,885` and use `EXAMPLES=70 node Web/route-sight-sheet.mjs`. This writes `BuildLocal/Six-Windows.webp`. For the [earlier examples](Captures/Track/CabWindows.webp), run the survey with at least `GSE,E233,0,C57,E7,103` and use `node Web/route-sight-sheet.mjs`. This writes `BuildLocal/CabWindows.webp` from the saved full frames. To use a different folder set `INPUT` for both the report and the sheet.

## How to check that the mountains stay put

The [horizon test](../Web/route-horizon-checks.mjs) reads the sky and terrain before the local railway draws over them. A camera remains twelve metres high at the midpoint of the ticket while the train moves from near departure to an open stretch near halfway and then to the approach at the far end. The camera and the track share the same change of coordinates every 160 metres. The distant landscape should stay still throughout. Moving the camera sideways by 160 metres must change the view.

On [the 70-train build](https://github.com/weston/kaitrain2/commit/da89d10467f524093786516a5c10370a095e5618), all 204 fixed views from the E233 and E5 stayed identical across changes of origin. Every sideways move changed the distant landscape.

## How to read the track diagrams

The [regional diagrams](TrackChecklist.md) show heading, elevation and spacing along the same ticket. The [plotter](../Web/route-traces.mjs) samples the native railway every eight metres and measures the shift of the formation centre. At Kyoto the two local lines use the [turnout curve](../Source/kaitrain2/Core/LocalLines.cpp) between the outside tracks. On the Akita diagram the second line appears only at Shidonai. A dashed line can disappear underneath the solid one where the two versions agree. Shading marks spans, bores, intermediate platforms and crossings on the new alignment.

The fleet affects the shape even on a ticket with the same length. On 23 E233 rides, the [station planner](../Web/route-profile.js) allows room for the C62 with its longer train. On the 60-train builds the EF210 needed 286 metres. On the 70-train builds the C62 needs 302. With eight metres of clearance, the reserved straight at each end grew from 294 to 310 metres.

On Takamatsu → Kochi this leaves slightly less room for the climb to the gorge. The steepest planned grades changed from 23.79 to 23.27 metres per kilometre uphill and from 20.82 to 20.36 downhill. The [checklist](TrackChecklist.md#shikoku-and-the-sanin-lines) rounds them to 23 and 20. The plot shows the steepest sampled slope as a percentage.

On the E233, try [Toyama → Kanazawa](Captures/Track/Line-20.webp) and [Kyoto → Osaka](Captures/Track/Line-28.webp). Both rides cover 1.60 km. At 45% of each ticket the first train points 2.14° to the right of its starting direction, the second 5.99° to the left. In the first cab, look for the wooden drums of Tsuzumimon. In the second, count the four tracks over the Yodo.

The [shape check](../Web/route-shape-checks.mjs) reads the direction of the rails from WebAssembly every 5% of each ticket, from 5% to 95%. A longer version of the same curve would have the same readings. It checks each return in reverse order and compares both directions against every other line, including different ticket lengths. At least one reading has to differ by more than 2°. This is a check for repeated track shapes. The [cab guide](TrackFleetSightlines.csv) and the screenshots check the actual view.

The 70-train build has 986 distinct combinations of line and ticket length. I compared 952,862 pairs of journeys. For each pair I kept the **largest** difference at the 19 sample points. A small value means that even where the turns differ most, the rails still point in similar directions relative to departure.

| Journeys on the [Driver sheet](Captures/Track/Turns-Driver.webp) | Where to look | Largest difference |
| --- | --- | ---: |
| Closest across the fleet, Takasaki → Niigata on the E233 and Aomori → Hakodate on the M250 | 80% on 2.88 and 2.72 km tickets | 2.32° |
| Closest on the E233, Okayama → Takamatsu and Niigata → Takasaki | 20% on 2.24 and 2.88 km tickets | 2.33° |
| Two equal E233 tickets, Toyama → Kanazawa and Kyoto → Osaka | 45% on two 1.60 km tickets | 8.13° |

Look back from [Outside](Captures/Track/Turns-Outside.webp) at the first two journeys. The Niigata train has small white houses across the water behind it. Behind the M250’s blue containers, look for the tunnel mouth. To print the closest pairs and their positions, run `SHAPES=1 node Web/route-checks.mjs` after building.

On the [60-train build](https://github.com/weston/kaitrain2/commit/c7317d5e4ef9cce60a606676fcc547749b178aab), 884 combinations of line and current ticket length produced 765,862 comparisons between different lines. The closest pair was [Takasaki → Niigata](Captures/Track/Line-17.webp) at 3.04 km and [Aomori → Hakodate](Captures/Track/Line-12.webp) at 2.40 km. Their greatest difference was 2.22° at 80% of the trip. These were also the closest two lines on E233 tickets, at 2.88 and 2.24 km. Here the greatest difference was 2.50°, again at 80%. Look up for the ropeway over the tracks at Yuzawa, then down for the third rail through Seikan.

The [26 side-by-side comparisons](TrackChecklist.md#left-or-right) put two E233s at the same distance on different lines. The [capture script](../Web/track-pairs.mjs) checks the ticket length and position in the simulation to within a millimetre. The first pair is one kilometre out of Tokyo. In the four additional sets a distance in metres can be a different fraction of each ticket. At 1,008 metres the train for Kochi has covered 45% of its journey, while the one for Matsuyama has covered 35%.

## Boarding and frame times

[All 408 measurements](TrackRailTimings.csv) cover the E233 on the 51 outbound short routes, with the HUD hidden. In desktop Chromium, p95 was 16.7 ms at 8× speed on both builds. Across the three WebKit touch layouts, p95 was 18 ms on both builds. The longest interval in 126,804 samples on the scenery branch was 44 ms on the tablet layout between Kofu and Matsumoto. In a separate normal-speed run of the first five lines, the longest of the 21,600 intervals on the branch was 34 ms. I ran these tests on a 16 GB M4 Mac mini. I have no readings from physical iPhones or iPads.

The [startup test](../Web/route-startup.mjs) can time each message on the boarding screen. To separate the wait inside the page from test automation, I used this option during a second set of [288 fresh starts](TrackStartupTimings.csv). I used the same E233 and Tokyo → Yokohama ticket. Each sky appears in eight pairs per layout. Each build goes first four times per sky.

Click to ready runs from the game's click event to hiding the loading screen. Drive to Go in the CSV includes the test runner sending the input and waiting until it can see Go. The engine column ends at “Loading the scenery”. The next column includes asset loading, scene creation and the first update of the route. The last phase runs from “Finishing the lighting” until the loading screen disappears. It includes uploading textures and waiting for graphics programs. The times in the middle columns are medians in milliseconds. They need not add up to the median total.

| Layout | Build | Engine | Scenery | Lighting | Click to ready | Slowest click to ready | Over 2 s |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Desktop | Main | 106 | 644.5 | 308 | 1066.5 | 1136 | 0 |
| Desktop | Scenery | 107 | 653 | 340.5 | 1104 | 1197 | 0 |
| Portrait | Main | 120 | 524.5 | 463 | 1111 | 2934 | 10 |
| Portrait | Scenery | 122 | 535.5 | 463 | 1127 | 2956 | 7 |
| Tablet | Main | 119 | 524.5 | 460.5 | 1115.5 | 2931 | 10 |
| Tablet | Scenery | 123 | 532 | 494.5 | 1158.5 | 2956 | 13 |

In each of the 48 pairs per layout, I subtracted main’s click-to-ready time from the scenery build’s. The median change was **+41 ms** on desktop, **+9 ms** in portrait and **+27 ms** on tablet. The tests above measure the wait through Playwright as well. That extra wait can obscure a change this small.

There were 20 WebKit starts over two seconds on each build. In all 40 cases the lighting step took at least 1.56 s. In separate trials I watched the graphics driver’s response while the programs linked. The browser continued checking roughly every 10 ms during the long waits. Sending work to the driver explicitly after each compile request did not eliminate them. The game keeps the wait on the boarding screen.

Use the browser setup in [Reproduce the comparisons](#reproduce-the-comparisons) with the game built from [38067d6](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f) and this checkout’s startup script. Set `BEFORE_ROOT` to a separate, built [77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) checkout. Each report records times from the same in-page clock at the input, click, engine, art, lighting and ready events. Subtract successive timestamps for the individual stages.

```sh
for DEVICE in phone ipad desktop
do
    BEFORE_ROOT="$BEFORE_ROOT" DEVICE="$DEVICE" PHASES=1 REPEATS=8 \
        REPORT="BuildLocal/boarding-$DEVICE.json" node Web/route-startup.mjs
done
```

## The first street and the first reflection

On the way to Kofu a train can emerge from a wooded cut with the first houses still outside the area the game has drawn. The glass and the walls use the same paint across many houses. Drawing all those houses together requires a different graphics program from drawing one. The browser had already prepared the single house when boarding, but had to compile the other version and upload the shopfront picture during the ride.

The [streamer](../Web/stream.js) now prepares the programs for groups of houses, road traffic and railway fixtures on a temporary plane. It disposes of the plane before departure. On short tickets the [scene](../Web/scene.js) also sends the shopfront picture to the graphics card before the train moves. Only a short Senmo ticket prepares the alders, willows and their shadows here. On desktop that ticket also prepares the view of the train from the river. The [mirror](../Web/reflect.js) uses different lighting from the cab and needs its own programs. Compact layouts skip that reflection in Driver and Outside.

The [first-use test](../Web/route-shader-checks.mjs) watches WebGL draws and texture uploads. It failed on the previous scenery build and passed in desktop Chromium and in the portrait, landscape and tablet layouts in WebKit. The test checks for specific new programs during a draw so a faster computer cannot hide a late compile. It runs on the desktop and phone layouts in `Scripts/web.sh test-rides`.

The [54 measurements](TrackFirstUseTimings.csv) use separate browser launches, one per ticket. I ran each case three times, rotating the order of [main](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7), [the previous scenery build](https://github.com/weston/kaitrain2/commit/da89d10467f524093786516a5c10370a095e5618) and [the new build](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f). Each cell gives the **longest frame interval in each run**, in milliseconds. The [frame time notes](TrackPerformance.md) describe the M4 Mac mini and the emulated touch layouts. The E233 runs at normal speed in clear daylight with the HUD hidden.

| Journey | Layout | Start | Main | Previous | New |
| --- | --- | --- | --- | --- | --- |
| Tokyo → Kofu · Driver | Portrait | 51.5% | 20 / 23 / 34 | 47 / 47 / 46 | 20 / 33 / 19 |
| Tokyo → Kofu · Driver | Landscape | 51.5% | 36 / 21 / 20 | 47 / 49 / 49 | 19 / 32 / 34 |
| Tokyo → Kofu · Driver | Tablet | 51.5% | 19 / 35 / 36 | 47 / 46 / 48 | 20 / 19 / 20 |
| Tokyo → Kofu · Driver | Desktop | 51.5% | 16.8 / 16.8 / 16.8 | 16.8 / 16.8 / 16.8 | 16.8 / 16.8 / 16.8 |
| Kushiro → Shibecha · Driver | Portrait | 4% | 34 / 29 / 28 | 28 / 31 / 35 | 27 / 30 / 34 |
| Shibecha → Kushiro · Outside | Desktop | 25% | 216.7 / 216.6 / 216.7 | 216.7 / 216.6 / 216.6 | 16.8 / 16.8 / 16.8 |

Over the 43,200 intervals the clearest change came on the return from Shibecha. The longest frame in each of the six earlier runs took 216.6 or 216.7 ms. The three new runs peaked at 16.8 ms. In all nine runs the 95th percentile was 16.8 ms or less. Looking at that percentile alone would miss the pause.

At Kofu, the longest interval **crossing a 160 m section boundary** fell from 46–49 ms in the nine WebKit runs on the previous scenery build to 17–19 ms on the new build. On the way out of Kushiro, it fell from 26–28 ms to 17–18 ms. The latter ride still had individual frames of 27–34 ms elsewhere. The CSV includes both the longest interval anywhere and the longest across a boundary. The last column gives the longest time to step the simulation and submit the frame to WebGL. GPU work can continue after submission.

To repeat the six cases, set `BUILD` to the chosen staged `BuildLocal/Web` directory and use the [browser setup](#reproduce-the-comparisons) in this checkout. Use a separate `OUT` folder for each revision and repetition.

```sh
(
    set -eu
    unset BACK LANDMARKS LAPS
    export BUILD TRAIN=E233 SCALE=1 SKY=0
    mkdir -p "$OUT"
    for DEVICE in phone landscape ipad desktop
    do
        BROWSER=webkit
        if [ "$DEVICE" = desktop ]
        then
            BROWSER=chromium
        fi
        DEVICE="$DEVICE" BROWSER="$BROWSER" ROUTES=4 CAMERA=1 FROM=0.515 FRAMES=720 \
            REPORT="$OUT/kofu-$DEVICE.json" node Web/route-perf.mjs
    done
    DEVICE=phone BROWSER=webkit ROUTES=50 CAMERA=1 FROM=0.04 FRAMES=1200 \
        REPORT="$OUT/alders.json" node Web/route-perf.mjs
    DEVICE=desktop BROWSER=chromium ROUTES=50 BACK=1 CAMERA=3 FROM=0.25 FRAMES=720 \
        REPORT="$OUT/river.json" node Web/route-perf.mjs
)
```

## Photographing the markers

See the [five rides home](TrackChecklist.md#five-rides-home) on [main at 77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) and [the scenery build at 38067d6](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f). I photographed the two locations on all 51 lines, out and back, on all four layouts. That gives 816 pairs. The [photo script](../Web/route-captures.mjs) uses the same [locations](../Web/track-views.mjs), cruising speed and drawing buffers as the timing runs. It checks the weather, camera and ticket and verifies the position to within a millimetre. I took the pictures in separate browsers so reading pixels would never delay a timed frame.

The [regional sheets](TrackChecklist.md#the-51-lines-on-the-70-train-builds) show all 204 desktop comparisons. Each line has Driver and Outside views in both directions. The [sheet script](../Web/route-marker-sheets.mjs) keeps both windows of the 2560 × 1440 cab in view. The wider crop lets the Akashi bridge continue across the pillar into the left window. Outside uses the entire frame. The percentages refer to the E233's distance from the boarding station in both cameras.

On the Tokaido line, compare the [outbound Outside view](Captures/Track/Markers-Kansai-Outside.webp) from Tokyo to Nagoya at 60% with [Driver on the way back](Captures/Track/Home-Kansai-Driver.webp) at 40%. The E233 is over the same part of Lake Hamana. On the return the nose of the white bullet train fills the left window, and an orange stripe runs past the red gate on the right. The [return Outside view](Captures/Track/Home-Kansai-Outside.webp) at 40.5% looks back towards Fuji.

I also repeated the pictures on [da89d10](https://github.com/weston/kaitrain2/commit/da89d10467f524093786516a5c10370a095e5618), before changing when the game prepares the first houses, willows and reflections. Of those 816 JPEGs, 805 matched 38067d6 byte for byte. In the remaining 11, all WebKit views of the Senmo line, the largest difference in any colour channel after decoding was 7 out of 255. Opening that line on its own produced 12 identical WebKit pairs across the three layouts. In a separate test all 944 full-length pictures on 38067d6 still matched 77ceac0 pixel for pixel.

After the [browser setup](#reproduce-the-comparisons), set `MAIN_WEB` and `SCENERY_WEB` to the respective staged `BuildLocal/Web` directories. For a quick check use just `desktop`, export `ROUTES=1,3,4,41,50` after the unset line, leave out the outbound call and omit `REGIONS=1`.

```sh
(
    set -eu
    unset BACK ROUTES TRAIN FULL SKY POINTS VIEWS GALLERY
    photos=BuildLocal/markers
    for DEVICE in desktop phone landscape ipad
    do
        BROWSER=webkit
        if [ "$DEVICE" = desktop ]
        then
            BROWSER=chromium
        fi
        export DEVICE BROWSER
        for side in main scenery
        do
            BUILD=$MAIN_WEB
            if [ "$side" = scenery ]
            then
                BUILD=$SCENERY_WEB
            fi
            export BUILD OUT="$photos/$DEVICE/$side" LANDMARKS=1
            BACK=1 node Web/route-captures.mjs
            node Web/route-captures.mjs
        done
    done
    BEFORE="$photos/desktop/main" AFTER="$photos/desktop/scenery" \
        REGIONS=1 OUT="$photos" node Web/route-marker-sheets.mjs
)
```

## Timings at the photographed locations

The [70-train measurements](TrackLocationTimings.csv) cover both directions and both cameras on every line in four layouts. That gives 816 pairs. I used desktop Chromium and three touch layouts in WebKit on a 16 GB M4 Mac mini. These results cannot predict frame times on a physical iPhone or iPad.

Each build supplied 293,760 intervals. Every segment on the scenery branch had a 95th percentile of 19 ms or less. One interval took **159 ms** from the cab on the way back from Shibecha in landscape WebKit. No interval on main exceeded 50 ms. The segment covered 892.8 to 1,092.8 m, passing the 38% marker. The frame crossing the 960 m boundary took 15 ms and the longest time on the main thread to step and submit a frame was 18 ms. The recording does not establish what caused the delay.

On main, Outside at the Kofu marker was the one segment whose 95th percentile exceeded 22 ms. It reached 33.2 ms. This segment measured 16.8 ms on the scenery build. I repeated both cases twice on both builds in fresh browsers. The Kofu repeats began with lines 0 and 3, and the Kushiro repeats with 0 and 49. Kofu measured 16.8 ms at the 95th percentile in all four repeats. The two Kushiro repeats on the scenery build peaked at 24 and 32 ms.

I then ran each of the two sets of 51 lines twice more on both builds. The trip to Kushiro came last on every pass. Its longest intervals on the scenery build were 26 and 25 ms. On main, Kofu’s 95th percentile stayed at 16.8 ms. Of the 155,520 extra intervals in the short and full sets, none exceeded 50 ms. The [comparison of all five runs at each marker](TrackRepeatTimings.csv) lists the originals as repeat 0 and gives the length of each sequence in lines. To repeat just the short sets, use `ROUTES=0,3,4` on desktop with `CAMERA=3`, and `ROUTES=0,49,50` in landscape with `BACK=1 CAMERA=1`. Run main first in the first pair and scenery first in the second.

The earlier [816 pairs on the 60-train builds](TrackLandmarkTimings.csv) used [4fe326e](https://github.com/weston/kaitrain2/commit/4fe326eb43a8e2c0a30a792a84ab73bfc6c9ea42) and [fbfcf6a](https://github.com/weston/kaitrain2/commit/fbfcf6a019aee382cf5e696d16c7e411bfd8997c). Nine intervals on main and 20 on the scenery build exceeded 50 ms. None coincided with a section boundary. I repeated all 23 flagged locations twice on both builds. The longest repeat interval was 35 ms. Both CSVs retain their original measurements.

The [daylight sheets](../Web/track-views.mjs) use two positions on each line. The train passes the Driver position first. Farther along, Outside looks back at the same stretch. The camera positions match the timing markers. Passing vehicles can move between a paused photograph and a timed run that starts 80 metres earlier. On the return journey the [profile](../Web/route-perf.mjs) swaps the cameras at those two positions. On Tokyo → Yokohama the two markers are 51% and 53% of the outbound trip. From Yokohama they are 47% in Driver and 49% in Outside.

With `LANDMARKS=1` the E233 starts 80 metres before each marker. The browser draws 12 warm-up frames, then measures 360 frames with one 1/60 s simulation step per frame. It has to cross the marker. The [report](../Web/route-landmark-report.mjs) checks the two tickets against the photos and compares the actual start and end metres, layout, drawing buffer and number of samples. It counts 160 m boundaries crossed in those six seconds. If there are none, the corresponding time is blank.

To repeat the 70-train measurements, build [77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) and [38067d6](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f) with `Scripts/web.sh build` in separate checkouts. Set `MAIN_WEB` and `SCENERY_WEB` to their absolute `BuildLocal/Web` paths. Run the browser setup from [Reproduce the comparisons](#reproduce-the-comparisons) in this checkout. The builds take turns going first.

```sh
(
    set -eu
    unset ROUTES SCALE FRAMES LAPS TRAIN SKY FROM
    export INPUT=BuildLocal/landmarks
    mkdir -p "$INPUT"
    for DEVICE in desktop phone ipad landscape
    do
        BROWSER=webkit
        if [ "$DEVICE" = desktop ]
        then
            BROWSER=chromium
        fi
        export DEVICE BROWSER
        for way in out back
        do
            unset BACK
            if [ "$way" = back ]
            then
                export BACK=1
            fi
            for view in Driver Outside
            do
                CAMERA=1
                if [ "$view" = Outside ]
                then
                    CAMERA=3
                fi
                case "$way-$view" in
                    out-Driver|back-Outside) set -- main scenery ;;
                    *) set -- scenery main ;;
                esac
                for version in "$@"
                do
                    BUILD=$MAIN_WEB
                    if [ "$version" = scenery ]
                    then
                        BUILD=$SCENERY_WEB
                    fi
                    REPORT="$INPUT/$DEVICE-$way-$view-$version.json"
                    BUILD="$BUILD" CAMERA="$CAMERA" LANDMARKS=1 REPORT="$REPORT" node Web/route-perf.mjs
                done
            done
        done
    done
    REPORT=BuildLocal/TrackLocationTimings.csv node Web/route-landmark-report.mjs
)
```

## Reproduce the comparisons

Each pair uses the same short ticket, train, direction, camera, percentage, lighting and hidden HUD. The regional, crossing and night sheets use an E233. The [longer ticket comparisons](../Web/track-review.mjs) use an E5 and include the return from Yokohama. Driver crops the same part of each windscreen. Outside shows the full frame and looks back, so it often stops a little later. The [six views of each line](TrackChecklist.md#reading-the-sheets) reuse both regional frames and add two more points in each camera. The five starter comparisons use frames from the regional sheets. For the crossings and night rides, Outside shows the return journey.

Build [the main branch used for these comparisons](https://github.com/weston/kaitrain2/commit/0908fc7528f6172e95d69a7da901d4dc4e6f9fc6) separately with `Scripts/web.sh build`. Set `BEFORE_BUILD` to its staged `BuildLocal/Web` directory. The 500 comparisons on the 54-train build use the game from [52d5d5d](https://github.com/weston/kaitrain2/commit/52d5d5d90b91e5e0808db500ce2ce46efed3d4fb) and the [desktop](../Web/track-views.mjs), [phone](../Web/route-sights.mjs) and [special](../Web/track-review.mjs) review positions from this checkout. Run these commands here to compare the same views with the current code.

```sh
Scripts/test.sh
Scripts/web.sh build
Scripts/web.sh test-rides
source BuildLocal/emsdk/emsdk_env.sh
export PLAYWRIGHT_BROWSERS_PATH="$PWD/BuildLocal/playwright"
BROWSER=webkit DEVICE=phone node Web/route-release-checks.mjs
REPORT=BuildLocal/arrivals.json node Web/route-arrival-checks.mjs
CHECKOUT="$BEFORE_BUILD/../.." REPORT=BuildLocal/arrivals-main.json node Web/route-arrival-checks.mjs
SINGLE_STEP=1 ROUTES=0,1,3,4,10,12,24,28,32,37,38,41,43,50 TRAINS=E233,E5,C11,EF210,N700S node Web/route-arrival-checks.mjs
node Web/route-horizon-checks.mjs
TRAIN=E5 node Web/route-horizon-checks.mjs
node Web/route-depth-checks.mjs
node Web/route-cab-checks.mjs
ALL_ROUTES=1 ALL_SEAMS=1 node Web/route-stream-checks.mjs
# From each cab, check the last 160 m boundary before every stop.
FLEET_ARRIVALS=1 ALL_ROUTES=1 node Web/route-stream-checks.mjs
BROWSER=webkit DEVICE=phone FLEET_ARRIVALS=1 ALL_ROUTES=1 node Web/route-stream-checks.mjs
BEFORE_BUILD="$BEFORE_BUILD" OUT=Docs/Captures/Track node Web/route-reflection-checks.mjs
BEFORE_BUILD="$BEFORE_BUILD" OUT=Docs/Captures/Track node Web/route-flight-checks.mjs
DEVICE=phone BROWSER=webkit node Web/route-flight-checks.mjs
for train in E233 E5 H5 N700S Kamome Chuo GSE VSE LSE; do
  TRAIN="$train" APPROACH=1 OUT="BuildLocal/sights/$train-desktop" node Web/route-sight-checks.mjs
  TRAIN="$train" APPROACH=1 DEVICE=phone BROWSER=webkit OUT="BuildLocal/sights/$train-phone" node Web/route-sight-checks.mjs
done
TRAINS=E233,E5,H5,N700S,Kamome,Chuo,GSE,VSE,LSE REPORT=BuildLocal/TrackSightlines.csv node Web/route-sight-report.mjs
node Web/route-light-checks.mjs
node Web/route-bore-checks.mjs
TRAIN=H5 node Web/route-bore-checks.mjs
BEFORE_BUILD="$BEFORE_BUILD" node Web/track-review.mjs
BEFORE_BUILD="$BEFORE_BUILD" node Web/track-sequences.mjs
BEFORE_BUILD="$BEFORE_BUILD" node Web/track-pairs.mjs
BEFORE_BUILD="$BEFORE_BUILD" node Web/track-phone-review.mjs
```

For the next 24 pairs use [main at 32c2cee](https://github.com/weston/kaitrain2/commit/32c2ceeb38c3eeb5f96f408a6b9ad974013f0452) and [scenery at 18505d5](https://github.com/weston/kaitrain2/commit/18505d547c1bafe6f04da494af64e964f95781a6). Set `MAIN_57` and `SCENERY_57` to their staged Web directories. Take the [12-car Chuo Rapid](Captures/Track/Chuo-Driver.webp) from Tokyo to Kofu and back. [Outside](Captures/Track/Chuo-Outside.webp) looks back at 20%, 40%, 60% and 80% in both directions. Driver looks ahead at 25%, 38%, 58% and 79% going out, then at 21%, 42%, 62% and 75% coming back. On the Hakubi Line the E233 meets the Sunrise from [Driver in daylight](Captures/Track/Sunrise-Driver.webp) and [Outside at night](Captures/Track/Sunrise-Outside.webp). The capture checks all 24 positions against each train’s 2,240 m ticket to within a millimetre.

```sh
FLEET=1 BEFORE_BUILD="$MAIN_57" AFTER_BUILD="$SCENERY_57" node Web/track-review.mjs
```

For the [GSE](Captures/Track/GSE-Driver.webp) and [VSE](Captures/Track/VSE-Driver.webp) comparisons build [main at 837e5ae](https://github.com/weston/kaitrain2/commit/837e5aea50d7714191af22f60c2fe4d14b601868) and [scenery at 98f7e5c](https://github.com/weston/kaitrain2/commit/98f7e5cdb49ff092a43632754cd2394fe3ed9de9). Set `MAIN_OBS` and `SCENERY_OBS` to those Web directories. For the crane sequences only, use [the scenery revision before the change to the flock](https://github.com/weston/kaitrain2/commit/6bebf5f517e6325a00a3e39e9d91dcca83c785e8) as `EARLY_FLIGHT`. All three builds have the same raised cabs. The GSE uses a 1,600 m ticket to Yokohama. The VSE uses 2,240 m to Shizuoka. Each camera measures from the boarding station and checks its position to within a millimetre.

```sh
OBSERVATION=1 BEFORE_BUILD="$MAIN_OBS" AFTER_BUILD="$SCENERY_OBS" node Web/track-review.mjs
for train in GSE VSE; do
  TRAIN="$train" BEFORE_BUILD="$EARLY_FLIGHT" BUILD="$SCENERY_OBS" OUT=BuildLocal/Flights node Web/route-flight-checks.mjs
  TRAIN="$train" BUILD="$SCENERY_OBS" BROWSER=webkit DEVICE=phone node Web/route-flight-checks.mjs
done
```

For the eleven-car LSE, build [main at b2b5648](https://github.com/weston/kaitrain2/commit/b2b5648e48160cc984bff649729547b6c89e8235) and [scenery at 7aae997](https://github.com/weston/kaitrain2/commit/7aae997c7fbe242814ee80da52bf72cc9082b9a0). Set `MAIN_LSE` and `SCENERY_LSE` to their staged Web directories. The [LSE comparison](../Web/track-review.mjs) takes 40 pairs with the HUD hidden. Narita uses 2,080 metres, Akita and Shin-Kobe each use 2,240 metres. The return trip visits the same places in reverse order. A few locations have different capture points for each direction so the driver can see the landmark approaching. Each pair keeps the same distance on both builds. To compare the two Narita flights from the Chuo Rapid, set `EARLY_JET` to the staged Web directory from [the previous descent](https://github.com/weston/kaitrain2/commit/0cf91e2f0441bf7477f7d445b0b11a7904ecd1be).

```sh
OBSERVATION=LSE BEFORE_BUILD="$MAIN_LSE" AFTER_BUILD="$SCENERY_LSE" node Web/track-review.mjs
AIRPORT=1 BUILD="$SCENERY_LSE" BEFORE_BUILD="$EARLY_JET" OUT=Docs/Captures/Track node Web/route-flight-checks.mjs
AIRPORT=1 DEVICE=phone BROWSER=webkit BUILD="$SCENERY_LSE" node Web/route-flight-checks.mjs
```

For the [steam cab comparisons](TrackChecklist.md#the-view-beside-the-boiler), keep the same main build used for the LSE. Set `SCENERY_D51` to the staged Web directory from [scenery at 827dc0d](https://github.com/weston/kaitrain2/commit/827dc0d01978957cdeb9be937c77dabe063b27e1). Matsumoto to Nagano uses a 1,600-metre ticket. The other three journeys use 2,240 metres. The Driver sheets include the lower part of the side window where the rice drying racks pass close to the D51.

```sh
STEAM=1 BEFORE_BUILD="$MAIN_LSE" AFTER_BUILD="$SCENERY_D51" node Web/track-review.mjs
```

The [four additional round trips](TrackChecklist.md#from-the-park-to-the-packing-shed) and [twenty questions](TrackChecklist.md#more-from-the-cab) use [the same 58-train main build](https://github.com/weston/kaitrain2/commit/b2b5648e48160cc984bff649729547b6c89e8235). Build [a12e238](https://github.com/weston/kaitrain2/commit/a12e238dca51c70666d8e7a2c1b4b8492a81ebb9) and set `FIELDS_BUILD` to its staged Web directory. Run these commands from the checkout containing the new capture scripts.

```sh
FIELDS=1 BEFORE_BUILD="$MAIN_LSE" AFTER_BUILD="$FIELDS_BUILD" node Web/track-review.mjs
MORE=1 BEFORE_BUILD="$MAIN_LSE" AFTER_BUILD="$FIELDS_BUILD" node Web/track-pairs.mjs
```

For the [Saphir and C11 comparisons](TrackChecklist.md#two-windows-on-the-way-to-the-coast), build [7c6c745](https://github.com/weston/kaitrain2/commit/7c6c745aa99875e8059742c0cabdc5e0914382f4) and [3602d65](https://github.com/weston/kaitrain2/commit/3602d65967659f4aee8bc8a95493d520f89b44fa) independently. Set `MAIN_59` and `YUI_BUILD` to their respective staged Web directories.

```sh
BAYS=1 BEFORE_BUILD="$MAIN_59" AFTER_BUILD="$YUI_BUILD" node Web/track-review.mjs
```

The C11 uses the left window alongside the boiler. The Saphir has a wide windscreen over a deep console. [The capture script](../Web/track-capture.mjs) uses the same crop on both sides of each pair. Only the HUD is hidden. All signals, wipers and instruments are still in the scene.

For [the three mountain round trips](TrackChecklist.md#through-the-passes-of-central-japan), keep `MAIN_59` at the same revision. Set `PASSES_BUILD` to the Web directory from [3041c8b](https://github.com/weston/kaitrain2/commit/3041c8b6f76f32e03f7dde703846b18950a827df). Use the capture script on this branch.

```sh
RIDGES=1 BEFORE_BUILD="$MAIN_59" AFTER_BUILD="$PASSES_BUILD" node Web/track-review.mjs
```

For the six track diagrams, build [77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) and [38067d6](https://github.com/weston/kaitrain2/commit/38067d69ab72cd2b325a7726199617c7677b340f). Set `MAIN_WEB` and `SCENERY_WEB` to the two staged Web directories. Use the scripts in this checkout. The optional `CHECKLIST` path checks the recorded route names, distances, track counts, rounded grades and photograph positions against the rides and the capture scripts. In the northern diagram, the short gold band on line 50 is the platform opposite the feeding ground.

```sh
BEFORE_BUILD="$MAIN_WEB" BUILD="$SCENERY_WEB" OUT=BuildLocal/diagrams \
    CHECKLIST=Docs/TrackChecklist.md node Web/route-traces.mjs
```

To reproduce the [Miyajima photographs](TrackChecklist.md#a-ferry-through-the-gate-at-miyajima), build [4fe326e](https://github.com/weston/kaitrain2/commit/4fe326eb43a8e2c0a30a792a84ab73bfc6c9ea42) and [c7317d5](https://github.com/weston/kaitrain2/commit/c7317d5e4ef9cce60a606676fcc547749b178aab) separately. Set `MAIN_60` and `SCENERY_60` to their Web directories. Use this checkout for the scripts.

```sh
MIYAJIMA=1 BEFORE_BUILD="$MAIN_60" AFTER_BUILD="$SCENERY_60" node Web/track-review.mjs
```

For the [five round trips with the instruments in view](TrackChecklist.md#five-short-rides-with-the-instruments-in-view), use [0fd075b](https://github.com/weston/kaitrain2/commit/0fd075b57fef742e9032f760e72ce8fa5cd0d5cb) and [aefafff](https://github.com/weston/kaitrain2/commit/aefafffeb6a414033b5c846edc9a60c1df7ef9f9) as `MAIN_103` and `SCENERY_103`. The capture checks the length of each short ticket and the train’s position on both builds. Each pair uses the same weather, camera and distance from departure. The camera stays in its usual place. The game is paused for each photograph.

```sh
FIVE_TRAINS=1 BEFORE_BUILD="$MAIN_103" AFTER_BUILD="$SCENERY_103" node Web/track-review.mjs
```

For the [six round trips on the 70-train builds](TrackChecklist.md#six-trains-from-the-vines-to-the-springs), use [77ceac0](https://github.com/weston/kaitrain2/commit/77ceac0c2ba61a1fc7e6e099c64c508719e567d7) as `MAIN_70` and [32f1e12](https://github.com/weston/kaitrain2/commit/32f1e12f30595b73d52785c12c51c1d40ce37603) as `SCENERY_70`. Use the [capture script](../Web/track-review.mjs) from this checkout. It keeps the full frame for both cameras. The two angles after an Outside caption reproduce a drag of the orbit camera in radians, with the same horizontal and vertical movement on both builds. Driver uses the normal forward view.

```sh
SIX_TRAINS=1 BEFORE_BUILD="$MAIN_70" AFTER_BUILD="$SCENERY_70" node Web/track-review.mjs
```

For [the curves](TrackChecklist.md#reading-the-curves), use the same `MAIN_70` with [0b089d3](https://github.com/weston/kaitrain2/commit/0b089d372d635ec7ef497e293d34f155157f9ef3) as `SCENERY_70`. Both cameras use the same percentages from the boarding station.

```sh
TURNS=1 BEFORE_BUILD="$MAIN_70" AFTER_BUILD="$SCENERY_70" node Web/track-review.mjs
```

For the [Kayanuma photographs](TrackChecklist.md#a-yellow-flag-at-kayanuma), use the same `MAIN_60` with [d48ed22](https://github.com/weston/kaitrain2/commit/d48ed22de2ec4e122e4f8968e54786524dcbfaef) as `SCENERY_60` and set `KAYANUMA=1` in place of `MIYAJIMA=1`.

To reproduce the [earlier Chuo sheets](https://github.com/weston/kaitrain2/blob/2e8dd835d20de1fc95b93f0e8009594837771964/Docs/TrackChecklist.md#reading-the-sheets) on the 55-train pair, set `CHUO=1` in place of `FLEET=1` and use the two staged Web directories from [Changing trains between rides](#changing-trains-between-rides).

For the [five-train cab guide](https://github.com/weston/kaitrain2/blob/110ed664cfb83678a3071c6a91c1818b0c03cef2/Docs/TrackSightlines.csv) on the earlier build, omit `Chuo`, `GSE`, `VSE` and `LSE` from both train lists above. For the [six-train measurements](https://github.com/weston/kaitrain2/blob/9e687cccdb4942b24621f1e2ef95e577f8b22d10/Docs/TrackSightlines.csv), omit `GSE`, `VSE` and `LSE` and use the [build with the revised station signs](https://github.com/weston/kaitrain2/commit/c434f047e30958c2fb4e0869b52fad4569b31d48). For the [eight-train guide](https://github.com/weston/kaitrain2/blob/acf0c26f784c8bbc7b6bc770d95a10fcbcec8fdf/Docs/TrackSightlines.csv), omit `LSE` and use [the build with the GSE and VSE](https://github.com/weston/kaitrain2/commit/98f7e5cdb49ff092a43632754cd2394fe3ed9de9).

The [nine-train guide](TrackSightlines.csv) records the earlier test at [9bfd224](https://github.com/weston/kaitrain2/commit/9bfd224745c9e1120f5f584eeb2163d64bf9626e). Use that checkout to reproduce those positions. The [fleet survey](#which-window-to-watch) selects positions for the other cabs too and excludes changes in the shadows.

For the browser checks, use `BROWSER=webkit` with `DEVICE=phone`, `DEVICE=landscape` or `DEVICE=ipad` to exercise a touch layout. These use desktop WebKit with an emulated viewport.

Use `(cd Docs/Captures/Track && shasum -a 256 -c SHA256SUMS)` on a clean checkout to verify the stored sheets. Fresh renders can differ with browser, graphics hardware and fonts.
