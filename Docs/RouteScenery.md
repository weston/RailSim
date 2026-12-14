# Short rides in DreamRail

The short ride is a sequence of highlights. Sight lines, distances between landmarks and the side of a valley that is visible are artistic compressions. Use the full-length option for the original regional survey, including the long Seto crossing, Fuji and the full Senmo marsh.

## Driver and Outside review

Each link opens a sheet with six pairs of actual WebGL captures. The left column is the original game at `e8410c7`. Both columns use the same E233, clear daytime setting, ride percentage and default camera at 1280 × 720. Outside looks back at the train, so its stops are usually a little farther along. The harness hides the lobby and HUD. It uses the in-game instruments, C++ poses, streamed meshes and Three.js renderer.

| ID | Ride and comparisons | Watch from the cab | Visual and geographic references |
| --- | --- | --- | --- |
| 01 | [Tokyo → Yokohama](Captures/Routes/01.webp) | Bend between tiled homes, pass beneath the pedestrian bridge and meet a train above the Tama. Look for the wheel on the Yokohama bank. | [Tama River rail bridge](https://commons.wikimedia.org/wiki/File%3ATrain_bridge_above_the_Tama_River_separating_Tokyo_and_Yokohama_%28Japan%29.jpg), [Cosmo Clock 21](https://cosmoworld.jp/cosmoclock21/?lang=en) |
| 03 | [Tokyo → Chiba](Captures/Routes/03.webp) | Curve alongside the canal and barge. Container wagons give way to a blue train suspended from its guideway. | [Sobu track layout](https://www.haisenryakuzu.net/documents/jr/east/sobu/?lang=en), [Chiba monorail photographs](https://commons.wikimedia.org/wiki/Category%3ATrains_at_Chiba_Station_%28Chiba_Urban_Monorail%29) |
| 04 | [Tokyo → Kofu](Captures/Routes/04.webp) | Climb through a cedar cutting, crest the pass and break into the basin above stepped grape trellises and a winery. | [Katsunuma](https://www.yamanashi-kankou.jp/english/uncover/katsunuma.html), [Ohikage Tunnel](https://hosp.jp/japan-industrial-heritage/en/s/65.html) |
| 41 | [Okayama → Takamatsu](Captures/Routes/41.webp) | Swing onto a straight double deck. White trusses frame small islands, fishing villages, a ferry and a coastal freighter. | [Minami Bisan-Seto drawings](https://www.jb-honshi.co.jp/english/corp_index/technology/introduction/introduction_minamibisan.html), [the six bridges](https://www.gov-online.go.jp/eng/publicity/book/hlj/html/202403/202403_04_en.html) |
| 50 | [Kushiro → Shibecha](Captures/Routes/50.webp) | Leave the town for single track, bend around snowy reed beds, cross the lower Kushiro and look for cranes near the winding channel. | [Winter Wetland Train](https://www.visit-hokkaido.jp/en/spot/detail_11290.html) |

## Building and inspecting

`Web/route-scenery.js` gives outbound percentages, headings, grades, districts and individual sights by route ID. The ticket supplies the simulated distance, including longer trips for faster trains and older saved distances. `Web/route-profile.js` fits districts to the 160 m streaming cells and preserves a straight 132 m minimum platform tangent at each station. The native corridor integrates unit tangents, centres the line on the fixed geographic frame and reverses the same samples for the return journey. Local scenery uses roadside frames from that path. The renderer reuses unit geometry and materials across cells and releases instance buffers with each cell.

Run these commands at the root. For comparisons, copy an unmodified staged `BuildLocal/Web` to `BuildLocal/Before` before building this branch. Captures and sheets remain outside the playable distribution.

```sh
Scripts/test.sh
Scripts/web.sh build
Scripts/web.sh test-rides
VIEW=rides Scripts/web.sh profile
source BuildLocal/emsdk/emsdk_env.sh
node Web/route-checks.mjs
export ROUTES=1,3,4,41,50
BUILD=BuildLocal/Before OUT=BuildLocal/before node Web/route-captures.mjs
node Web/route-captures.mjs
BACK=1 node Web/route-captures.mjs
node Web/route-sheets.mjs
(cd Docs/Captures/Routes && shasum -a 256 -c SHA256SUMS)
```

The capture tool also accepts `POINTS=20,45,70`, `VIEWS=1,3`, `TRAIN=N700S`, `FULL=1`, `SKY=3` and `TOUCH=1`. Omit `ROUTES` to capture all lines. The paired frames use the default stops in `Web/route-frames.mjs`. All local photographs are reference links only. Sources and licensing for the shared terrain, foliage and lighting are in [Art/SOURCES.md](../Art/SOURCES.md).
