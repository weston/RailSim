# A view from every cab

[Five from Driver](Captures/Track/Driver.webp) · [Five from Outside](Captures/Track/Outside.webp) · [How the track works and source photographs](TrackScenery.md) · [Original 51-line comparison](RouteScenery.md#driver-and-outside-checklist)

Try the two rides from Takamatsu. Both pass a railcar turning at Tadotsu. One stays on the coast and meets a freight train at the paper mill. The other loses its wires and winds into the gorge below the vine bridge.

The comparison sheets show [main at d152282](https://github.com/weston/kaitrain2/commit/d1522824200d03a61ee48fec5171ff14a7ef5322) beside [the scenery branch at cd0612b](https://github.com/weston/kaitrain2/commit/cd0612b59865852a7e49ef1ec87fb7e57c11779a). Main already includes the [first round of scenery](https://github.com/weston/kaitrain2/pull/1). Each line name in the tables opens that earlier sheet so you can also compare it with the original common ride.

## Reading the sheets

- The regional sheets contain **204 matched pairs** from the running game. Each pair uses the same short E233 ticket, camera, direction, progress, daytime sky and hidden HUD. The desktop Driver and Outside views both go out. Outside looks back. The phone views go out and back in portrait WebKit at 390 × 844.
- The last two numeric columns give percentages from the **boarding station**. A return view at 10 means 10% of the way back. The camera often sees the same place before reaching it in either direction. The [visibility test](../Web/route-sight-checks.mjs) checks the [phone positions](../Web/route-sights.mjs) in all four layouts.
- The first two numeric columns describe the outbound E233. The number of tracks counts the open running lines. The two grades give the steepest planned climb and descent in metres per kilometre. The diagrams sample the built track every eight metres. Their right panel shows where the other tracks move closer or farther away. Other trains can have different distances and approaches.
- Another **42 pairs** cover six crossings and fifteen night rides. In these sheets Outside shows the return. The five-ride samplers reuse frames from the regional galleries.
- The [longer E5 tickets from Driver](Captures/Track/E5-Driver.webp) and [Outside](Captures/Track/E5-Outside.webp) add **20 more pairs**. Look for the airport train on the rising branch at Hineno, and try both directions along Yokohama’s waterfront. These are still short rides. The game selects a longer stretch of track for this train.

| Special views | Driver, outbound | Outside, return |
| --- | --- | --- |
| Six crossings | [Approaching the gates](Captures/Track/Crossings-Driver.webp) | [Looking back over the road](Captures/Track/Crossings-Outside.webp) |
| Fifteen night rides | [Lights ahead](Captures/Track/Night-Driver.webp) | [Lights behind](Captures/Track/Night-Outside.webp) |

## Tokyo and the Kanto plain

[Driver](Captures/Track/Kanto-Driver.webp) · [Outside](Captures/Track/Kanto-Outside.webp) · [Phone in both directions](Captures/Track/Phone-Kanto.webp) · [Track diagrams](Captures/Track/Track-Kanto.webp)

| Line | km · tracks | Up / down (‰) | Driver / Outside | Phone out / back | What to find with the HUD hidden |
| --- | ---: | ---: | ---: | ---: | --- |
| [01 Tokyo → Yokohama](Captures/Routes/01.webp) | 1.28 · 2 | 11 / 12 | 51 / 54 | 41 / 4 | The other track draws in between the houses. Meet the E233 on the straight Tama span, then watch the big wheel across the water. |
| [03 Tokyo → Chiba](Captures/Routes/03.webp) | 1.60 · 2 | 5 / 7 | 64 / 83 | 64 / 12 | Follow the canal past cranes and container stacks. Look up for the blue train hanging below the guideway. |
| [02 Tokyo → Omiya](Captures/Routes/02.webp) | 1.60 · 2 | 8 / 9 | 66.5 / 78 | 62 / 21 | Leave the viaduct for the levee and red truss. Spot the preserved D51 and its tender by the workshops. |
| [06 Chiba → Narita](Captures/Routes/06.webp) | 1.60 · 2 | 8 / 8 | 61.5 / 94 | 57 / 5 | Curve past the ponds and watch a jet descend over the approach lights. The terminal follows the runway. |
| [04 Tokyo → Kofu](Captures/Routes/04.webp) | 2.24 · 2 | 24 / 21 | 60 / 80 | 58 / 19 | Climb through the wooded cutting. The tunnel mouth opens onto grape trellises and the brick winery above Katsunuma. |
| [07 Omiya → Takasaki](Captures/Routes/07.webp) | 2.24 · 2 | 9 / 4 | 51 / 67 | 51 / 31 | Between the leek fields, find the brick arches of Fukaya and the loaded onion truck waiting at the crossing. |

## Tohoku and Hokkaido

[Driver](Captures/Track/North-Driver.webp) · [Outside](Captures/Track/North-Outside.webp) · [Phone in both directions](Captures/Track/Phone-North.webp) · [Track diagrams](Captures/Track/Track-North.webp)

| Line | km · tracks | Up / down (‰) | Driver / Outside | Phone out / back | What to find with the HUD hidden |
| --- | ---: | ---: | ---: | ---: | --- |
| [08 Omiya → Sendai](Captures/Routes/08.webp) | 2.88 · 2 | 16 / 11 | 25 / 44 | 25 / 54 | Count both red silo caps on the dairy curve. A cow lifts her head by the calf before the line dips towards the peach rows. |
| [09 Sendai → Morioka](Captures/Routes/09.webp) | 2.88 · 2 | 7 / 3 | 53 / 62 | 53 / 38 | Beyond the carp streamers, follow the avenue of cherry trees to the riverside festival. Try the lanterns at night. |
| [10 Morioka → Akita](Captures/Routes/10.webp) | 2.24 · 1 | 22 / 19 | 55.3 / 64.5 | 55 / 34 | The line splits under a snow shed. Pass the red and white Komachi waiting among the maples at Shidonai. Look for the road arch behind it on the return. |
| [11 Morioka → Aomori](Captures/Routes/11.webp) | 2.88 · 2 | 18 / 16 | 78 / 87 | 76 / 14 | After the two tunnels, look for picking ladders, wooden apple boxes and a white farm truck below Hakkoda. |
| [12 Aomori → Hakodate](Captures/Routes/12.webp) | 2.24 · 2 | 21 / 21 | 28 / 32 | 28 / 28 | Count three rails on one track. Descend from the coastal turbines into Seikan, then climb back towards the fishing shore. |
| [13 Hakodate → Sapporo](Captures/Routes/13.webp) | 2.88 · 2 | 13 / 11 | 58.9 / 79 | 58 / 18 | Wind past the Onuma islets. From Hakodate the portal frames the Muroran furnaces. On the return the white bridge appears first. |
| [14 Sapporo → Asahikawa](Captures/Routes/14.webp) | 2.24 · 2 | 10 / 7 | 85.5 / 95 | 84 / 4 | Pass the tractor and yellow fields. Curve round the reflecting pool to the family of flower bears before Asahikawa. |
| [15 Asahikawa → Wakkanai](Captures/Routes/15.webp) | 2.88 · 1 | 19 / 17 | 58.5 / 87 | 57 / 7 | Follow timber sleepers through snow fences and wrapped hay bales. Look for two groups of three coastal turbines. |
| [16 Sapporo → Kushiro](Captures/Routes/16.webp) | 2.88 · 1 | 21 / 19 | 25 / 49 | 26 / 48 | Between the tunnels, find both patterned towers against the Tomamu ridge. Horse paddocks and a headland follow the divide. |
| [50 Kushiro → Shibecha](Captures/Routes/50.webp) | 2.56 · 1 | 0 / 0 | 37 / 43 | 37.5 / 25.5 | Follow the bends of the winter river through the reeds. Watch for cranes lifting over the single line and timber sleepers showing through snow. |

## The mountains and the Sea of Japan

[Driver](Captures/Track/Chubu-Driver.webp) · [Outside](Captures/Track/Chubu-Outside.webp) · [Phone in both directions](Captures/Track/Phone-Chubu.webp) · [Track diagrams](Captures/Track/Track-Chubu.webp)

| Line | km · tracks | Up / down (‰) | Driver / Outside | Phone out / back | What to find with the HUD hidden |
| --- | ---: | ---: | ---: | ---: | --- |
| [17 Takasaki → Niigata](Captures/Routes/17.webp) | 2.88 · 2 | 23 / 17 | 39 / 58 | 39 / 45 | Climb from the cutting into the tunnel. Watch two Yuzawa ropeway cabins pass over the tracks before the snow fences. |
| [18 Takasaki → Nagano](Captures/Routes/18.webp) | 2.24 · 2 | 25 / 17 | 14 / 36 | 14 / 62 | Follow the old Usui alignment past brick arches, then climb away through the tunnel and larches. |
| [19 Nagano → Toyama](Captures/Routes/19.webp) | 2.88 · 2 | 16 / 14 | 66 / 83 | 66 / 15 | Come out of the headland and line up with the red stays of the Kurobe crossing before the fields. |
| [20 Toyama → Kanazawa](Captures/Routes/20.webp) | 1.60 · 2 | 8 / 4 | 61 / 91 | 61 / 3 | Leave the tulips behind. The curve brings Kanazawa’s two timber drums, glass canopy and fountain into view. |
| [21 Kanazawa → Tsuruga](Captures/Routes/21.webp) | 2.24 · 2 | 14 / 11 | 39.5 / 59 | 43 / 40 | After the river watch for the long neck and two smaller dinosaurs, then the tunnel into the Tsuruga yard. |
| [22 Tsuruga → Kyoto](Captures/Routes/22.webp) | 2.24 · 2 | 13 / 14 | 43 / 58 | 43 / 36 | Emerge beside Lake Biwa. The gate at Shirahige and two rows of arrow-shaped fish traps sit to the left going south. |
| [23 Kofu → Matsumoto](Captures/Routes/23.webp) | 2.24 · 2 | 19 / 22 | 60 / 90 | 61 / 7 | Greenhouses give way to a gorge and tunnel. Follow Lake Suwa to the black keep beside the moat. |
| [24 Matsumoto → Nagano](Captures/Routes/24.webp) | 1.60 · 1 | 24 / 23 | 50 / 66 | 50 / 30 | Watch the local train reverse at Obasute, high above the line descending through the rice terraces. |
| [25 Matsumoto → Nagoya](Captures/Routes/25.webp) | 2.88 · 2 | 14 / 15 | 16 / 26 | 16 / 76 | Pass the dark timber shopfronts at Narai, duck into the mountain and run through the narrow Kiso valley. |

## The Tokaido and Kansai

[Driver](Captures/Track/Kansai-Driver.webp) · [Outside](Captures/Track/Kansai-Outside.webp) · [Phone in both directions](Captures/Track/Phone-Kansai.webp) · [Track diagrams](Captures/Track/Track-Kansai.webp)

| Line | km · tracks | Up / down (‰) | Driver / Outside | Phone out / back | What to find with the HUD hidden |
| --- | ---: | ---: | ---: | ---: | --- |
| [00 Tokyo → Osaka](Captures/Routes/00.webp) | 2.88 · 2 | 14 / 8 | 65.3 / 90 | 72 / 5 | Pass tea fields and freight sidings. Pick out the white shaft of Kyoto Tower before the dark roofs of Toji on the opposite side. |
| [47 Tokyo → Nagoya](Captures/Routes/47.webp) | 2.88 · 2 | 13 / 10 | 59 / 58 | 36 / 47 | Watch the orange-striped local fall behind at Lake Hamana. Meet a 700 Series before the last curve towards the Nagoya skyline. |
| [05 Yokohama → Shizuoka](Captures/Routes/05.webp) | 2.24 · 2 | 15 / 14 | 41 / 58 | 41 / 42 | The track swings out along the cliffs onto the red Nebukawa bridge, then ducks under the hill towards fishing boats and tea. |
| [26 Shizuoka → Nagoya](Captures/Routes/26.webp) | 2.88 · 2 | 6 / 8 | 40 / 53 | 40 / 39 | At Bentenjima, pick out the gate against the road bridge. Water and fishing boats give way to the car terminal. |
| [27 Nagoya → Kyoto](Captures/Routes/27.webp) | 2.24 · 2 | 17 / 17 | 34 / 47 | 34 / 56 | Between the sheltered fields and the tunnel, look across the snow fences for the track sprays at Sekigahara. |
| [28 Kyoto → Osaka](Captures/Routes/28.webp) | 1.60 · 4 | 9 / 11 | 39 / 59 | 35 / 35 | Watch two extra tracks open up and curve past the barrel stacks and copper gate at Yamazaki. Meet a freight train by the Yodo. |
| [29 Osaka → Nara](Captures/Routes/29.webp) | 1.60 · 2 | 13 / 9 | 74 / 86 | 74 / 23 | Leave the Osaka loop for the river narrows. A stag looks up as the last curve reaches the deer park. |
| [30 Kyoto → Nara](Captures/Routes/30.webp) | 1.60 · 2 | 16 / 12 | 25 / 32 | 24 / 68 | Find the tunnel of gates at Inari, the tea rows at Uji and the stone gate at the Kuze pedestrian crossing. |
| [31 Osaka → Wakayama](Captures/Routes/31.webp) | 1.60 · 2 | 22 / 21 | 27 / 40 | 24 / 56 | At Hineno the airport express climbs away on the right. Look left for two locals in the depot. Beyond the hills a truck loaded with oranges waits at the crossing. |
| [32 Osaka → Kobe](Captures/Routes/32.webp) | 1.60 · 2 | 12 / 14 | 38 / 84 | 38 / 16 | Turn from the freight yard towards the red lattice tower and white sails at Kobe. Look for the lights on the quay. |

## The Sanyo coast and Kyushu

[Driver](Captures/Track/West-Driver.webp) · [Outside](Captures/Track/West-Outside.webp) · [Phone in both directions](Captures/Track/Phone-West.webp) · [Track diagrams](Captures/Track/Track-West.webp)

| Line | km · tracks | Up / down (‰) | Driver / Outside | Phone out / back | What to find with the HUD hidden |
| --- | ---: | ---: | ---: | ---: | --- |
| [33 Kobe → Okayama](Captures/Routes/33.webp) | 2.24 · 2 | 17 / 17 | 18.5 / 50 | 18 / 48 | Round Suma beach and spot the Akashi tower beside the green hall. Pass under the approach before the Himeji castle bend. |
| [48 Osaka → Okayama](Captures/Routes/48.webp) | 2.24 · 2 | 14 / 15 | 26.5 / 40 | 19 / 54 | Look for a tiered waterfall in the brief opening at the Shin-Kobe platform. The next portal frames the run towards Himeji. |
| [34 Okayama → Hiroshima](Captures/Routes/34.webp) | 2.24 · 2 | 13 / 13 | 24.5 / 32.5 | 45 / 30 | Follow the through platform under Fukuyama Castle. The bend along the Onomichi channel frames the shipyard cranes. |
| [49 Hiroshima → Hakata](Captures/Routes/49.webp) | 2.88 · 2 | 14 / 16 | 74 / 90 | 72 / 10 | After Tokuyama and Shin-Kanmon, a blue monorail crosses on top of its beams. Look for the white train approaching on the return. |
| [35 Hiroshima → Kokura](Captures/Routes/35.webp) | 2.88 · 2 | 16 / 22 | 12 / 32 | 12 / 68 | Look for the gate in the Miyajima shallows. The line swings through the works before the long descent under Kanmon. |
| [36 Kokura → Hakata](Captures/Routes/36.webp) | 1.60 · 2 | 15 / 18 | 18 / 38 | 18 / 44 | Follow the industrial sidings past the ladle cars. Count three white stoves beside the furnace, then look for the stadium dome. |
| [37 Hakata → Kumamoto](Captures/Routes/37.webp) | 2.24 · 2 | 6 / 7 | 31 / 57 | 31 / 43 | Round the levee towards the two towers of the Chikugo lift bridge. Greenhouses follow on the way into Kumamoto. |
| [38 Kumamoto → Kagoshima](Captures/Routes/38.webp) | 2.24 · 2 | 23 / 16 | 14 / 19.5 | 61 / 13 | Find the Relay Tsubame across the Shin-Yatsushiro platform and the turtle park opposite. Later, spot both wheelhouses on the ferry. |
| [39 Hakata → Nagasaki](Captures/Routes/39.webp) | 2.24 · 2 | 16 / 17 | 9 / 37 | 8 / 52 | Follow the balloon field along its temporary platform. The hot spring gate leads into the tunnel towards Omura Bay. |
| [40 Kokura → Beppu](Captures/Routes/40.webp) | 2.24 · 2 | 16 / 15 | 71 / 80 | 71 / 20 | After the fishing shore the line turns inland. Beyond the tunnel, steam rises over the bathhouses near Beppu. |

## Shikoku and the Sanin lines

[Driver](Captures/Track/Inland-Driver.webp) · [Outside](Captures/Track/Inland-Outside.webp) · [Phone in both directions](Captures/Track/Phone-Inland.webp) · [Track diagrams](Captures/Track/Track-Inland.webp)

| Line | km · tracks | Up / down (‰) | Driver / Outside | Phone out / back | What to find with the HUD hidden |
| --- | ---: | ---: | ---: | ---: | --- |
| [41 Okayama → Takamatsu](Captures/Routes/41.webp) | 2.24 · 2 | 15 / 18 | 40 / 58 | 44.5 / 38.5 | The stay cables open out to the houses on Iwakuro and the white lighthouse on Nabeshima. Look for the next suspension tower. |
| [42 Takamatsu → Matsuyama](Captures/Routes/42.webp) | 2.88 · 2 | 14 / 9 | 10 / 16 | 38 / 42 | See the turntable at Tadotsu, then follow the coast past the paper mill. Citrus rows and a hilltop castle mark the approach to Matsuyama. |
| [43 Takamatsu → Kochi](Captures/Routes/43.webp) | 2.24 · 1 | 24 / 21 | 45 / 54 | 44 / 40 | Leave the same turntable for a single mountain line. Beyond Oboke, watch for the woven footbridge over the Yoshino and high terraces. |
| [44 Okayama → Yonago](Captures/Routes/44.webp) | 2.24 · 2 | 22 / 12 | 31 / 44 | 28 / 54 | Between the Takahashi crossings, follow the green footbridge to the waterfall at Ikura. The quarry conveyor and the view towards Daisen follow. |
| [45 Yonago → Tottori](Captures/Routes/45.webp) | 2.24 · 1 | 12 / 6 | 70 / 85 | 69 / 12 | The bus stops below the Hokuei turbines. After the pear rows, look for the pink chairs circulating above the sand fences. |
| [46 Kyoto → Tottori](Captures/Routes/46.webp) | 2.88 · 2 | 23 / 19 | 62 / 66 | 59 / 32 | Pass the Akashi approach, then turn inland. After the overhead wires end, find the hearts on the pink shelters at Koi-Yamagata. |
