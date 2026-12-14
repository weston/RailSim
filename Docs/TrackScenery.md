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

## Reproduce the comparisons

The two sheets use the same E233 ticket, camera, percentage, clear day and hidden HUD. Driver crops the same part of each windscreen. Outside shows the full frame and looks back, so it often stops a little later.

Build [main with the new E233](https://github.com/weston/kaitrain2/commit/72d52cbcacc24f961d3364b7adaf8cd6145e3563) separately with `Scripts/web.sh build`. Set `BEFORE_BUILD` to its staged `BuildLocal/Web` directory. Then run these commands from this checkout.

```sh
Scripts/test.sh
Scripts/web.sh build
Scripts/web.sh test-rides
source BuildLocal/emsdk/emsdk_env.sh
export PLAYWRIGHT_BROWSERS_PATH="$PWD/BuildLocal/playwright"
BEFORE_BUILD="$BEFORE_BUILD" node Web/track-review.mjs
(cd Docs/Captures/Track && shasum -a 256 -c SHA256SUMS)
```
