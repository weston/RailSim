# The railway from the cab

[Driver comparisons](Captures/Track/Driver.webp) · [Outside comparisons](Captures/Track/Outside.webp) · [First pass on all 51 routes](RouteScenery.md)

Start in Tokyo and head for Yokohama. The far line bends towards yours after the platform. Look through the windscreen for the second E233 crossing the Tama. The two tracks used to stay 12 metres apart even here.

## Where the lines meet

On the 44 double-track short rides, the centres stay 12 metres apart over the full length of the platforms. Both ends allow room for the longest train that uses the ticket. The second line then eases in over 240 metres on a conventional railway or 320 metres on a high-speed line. The curve starts and ends with zero sideways slope and curvature.

The game uses 4.4 metres between ordinary tracks, 4.6 on high-speed lines and 5 on the double-deck Seto crossing. These are scenery choices. They allow the widest trains in the game to pass on curves. The [Japanese railway engineering association’s examples](https://www.jrcea.or.jp/static/5fce728c72fc709171f74fc5ff9619cc/hosenkentei2025expert-kansen_1.pdf#page=9) give 4.2 metres for the Tokaido Shinkansen and 4.3 on later lines.

The Tama and Seto decks need two parallel straight tracks. When a saved ticket gives an unusually long train too little room to converge, the [route planner](../Web/route-profile.js) keeps those lines farther apart. Shortening the approach by half cuts the sideways move to a quarter. Both directions use the same layout.

The [track layout](../Source/kaitrain2/Core/TrackLayout.cpp) keeps the player's line as the distance reference. Buildings, banks and bridges follow the centre of the pair. The other line, its wires, the sleepers and the bogies of each approaching train follow the same curve. The seven single lines keep their alignments. Full-length trips, driving controls and journey times are unchanged.

## What lies under the rails

| Where to look | What to look for |
| --- | --- |
| Tokyo → Osaka and Nagoya → Kyoto | Loose stone, two steel rail seats and a cast concrete sleeper. The [Tokaido maintenance team](https://saiyo.jr-central.co.jp/poj/tab_sp/koike.php) describes the ballast on this route. |
| Tokyo → Yokohama, Chiba → Narita and Okayama → Takamatsu | Raised concrete edges, exposed sleepers and narrow drainage channels on the elevated sections or bridge decks. |
| Omiya → Sendai, Morioka → Aomori, Aomori → Hakodate and Takasaki → Niigata | Look for the circle at each joint on the solid slabs in snow country. |
| Nagano → Toyama, Toyama → Kanazawa and the newer western high-speed lines | Pairs of openings between the rails in the frame slabs. Exposed sections on the Hokuriku line also use solid panels. |
| Asahikawa → Wakkanai and Kushiro → Shibecha | Timber sleepers on the open line and concrete by town. [A view from the Soya line](https://note.com/seriese201/n/n34e5bef4bd1d) and [Hokkaido timber history](https://gomenome.jp/others/4854/) informed the shape and finish. |

The [Japan Railway Construction, Transport and Technology Agency photographs](https://www.jrtt.go.jp/english/construction/track.html) show the two slab forms and the direct-fastened sleepers at Narita. The [Hokuriku design paper](https://www.jstage.jst.go.jp/article/rtriqr/42/1/42_1_35/_pdf#page=1) illustrates five-metre panel spacing. The [Hokuriku track construction photographs](https://www.jrtt.go.jp/project/asset/pdf/hokuriku/PamphletOrbit.pdf#page=2) show the continuous concrete base, panel joints and paths beside the track. These are condensed visual references. All geometry is original. No photograph is bundled in the game.

Each panel has eight pairs of fastenings. The [instanced renderer](../Web/route-sleepers.js) uses one shared casting per type, with separate placements for plates and panels. Each 160 m section has 32 slabs per track on panelled lines. The near-camera stone chips stop at the change of surface. The distant timber and slab tops share the same vertices and texture coordinates as the close views. Their smaller index buffers leave out the sides and circular caps. Unloading a section releases its instance buffers.

## Six crossings

[Approach from the cab](Captures/Track/Crossings-Driver.webp) · [Look back on the return trip](Captures/Track/Crossings-Outside.webp)

Percentages give the crossing itself on the default E233 ride from the first station. The cab photos stop just before that point. The returning train goes a little farther so you can still see the road over its shoulder.

| Ticket | Where | Look beside the track |
| --- | ---: | --- |
| Omiya → Takasaki | 38.2% | A truck waits with crates of green onions just before the brick station. [Shibano crossing in Fukaya](https://www.ryuji.org/activity/2023/05/691/) shows the striped equipment and small vehicles. |
| Sapporo → Asahikawa | 52.5% | A red tractor waits between [Takikawa’s yellow fields](https://www.city.takikawa.lg.jp/site/kanko/2209.html). The striped height bars borrow their shape from this [Hokkaido crossing at Futomi](https://photock.org/photo/tobetsu-futomi-gakuentoshi-crossing) on a different line. |
| Asahikawa → Wakkanai | 53.6% | A blue-banded tanker collects milk near [Toyotomi’s pastures](https://toyotomi-milk.co.jp/production.html). Red-tipped snow poles mark the road. |
| Kyoto → Nara | 56.5% | A stone torii, a little wooden shrine and a flight of steps lead up to a foot crossing. These [photos of Kuze Shrine in Joyo](https://www.rail-travel.net/archives/12921) show the approach from both sides. |
| Osaka → Wakayama | 66.5% | A pale blue flatbed carries crates out of the orange groves, with the blue bridge ahead. [Wakayama harvest photos](https://wakayamafunbase.com/features/harvest) informed the load. |
| Yonago → Tottori | 40.4% | A yellow bus stops below the turbines. [Hokuei’s local routes](https://www.e-hokuei.net/soshiki/3/1209.html) inspired the traffic. The bus has its own paint scheme. |

The [location and animation code](../Web/route-crossings.js) selects a clear space in the same district on every ticket. Rails continue across the [road panels](../Source/kaitrain2/Core/Crossing.cpp), with gaps at the wheel flanges. The [striped arms and lamps](../Web/wayside-crossing.js) react to the nearer train. On the Sorachi ride the local from Asahikawa can hold the gates down too. The last car must pass before the arms rise. The figures are compressed for play. [JR East’s photographs](https://www.jreast.co.jp/en/company/csr/safe-cx/safety-efforts/crossing/) illustrate contemporary crossing equipment.

## Reproduce the comparisons

Each pair uses the same E233 ticket, direction, camera, percentage, clear day and hidden HUD. Driver crops the same part of each windscreen. Outside shows the full frame and looks back, so it often stops a little later.

Build [main with the new Shinkansen models](https://github.com/weston/kaitrain2/commit/8a2a2111319a46b53cec7e918fbaca32cdf7f811) separately with `Scripts/web.sh build`. Set `BEFORE_BUILD` to its staged `BuildLocal/Web` directory. Then run these commands from this checkout.

```sh
Scripts/test.sh
Scripts/web.sh build
Scripts/web.sh test-rides
source BuildLocal/emsdk/emsdk_env.sh
export PLAYWRIGHT_BROWSERS_PATH="$PWD/BuildLocal/playwright"
BEFORE_BUILD="$BEFORE_BUILD" node Web/track-review.mjs
(cd Docs/Captures/Track && shasum -a 256 -c SHA256SUMS)
```
