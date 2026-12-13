# Aobane model guide

![Model picker in the Mac player](Captures/FleetUI.png)

Choose **Models** on the platform or press **M** in the Mac player. Click a train and try the paint, nose or cab length, speed and car count. **Try train** puts it on the platform for this session and leaves all three saves alone. **Save & build** writes the selected slot. You can return with **R** and pick another train. In the studio, the model name opens the gallery and the two arrows browse the lineup.

On the Unreal target, open the studio with **C**, use the left and right arrows and press **F10** to try a model. In both builds the studio also recognizes short English descriptions such as “a purple Yamanote with two cars”, “Doctor Yellow”, “0 series” and “KiHa 40”. The model gallery thumbnails are actual Mac renders of the procedural meshes.

## Trains

These are original interpretations adapted to one fictional line. The names below identify visual references. The short formations, train dimensions, drive parameters and synthesized sounds are gameplay choices. All models share the test line's gauge and platform height. No operator endorsement or exact vehicle specification is implied.

| Save ID | Model and render | Look for | Photo or operator reference |
| ---: | --- | --- | --- |
| 0 | [E5 Hayabusa](../Art/Fleet/E5.jpg) | Jade shoulders and pink belt, long tapered nose | [E5 at Tokyo](https://commons.wikimedia.org/wiki/File:Shinkansen_E5_at_Tokyo_Station_2025-03-13.jpg) |
| 1 | [E6 Komachi](../Art/Fleet/E6.jpg) | Swept crimson hood, narrow body and tall headlight clusters | [JR East E6](https://www.jreast.co.jp/train/shinkan/e6.html) |
| 2 | [E7 Kagayaki](../Art/Fleet/E7.jpg) | Blue crown, copper pinstripes and ivory flanks | [JR East E7](https://www.jreast.co.jp/train/shinkan/e7.html) |
| 3 | [N700S Nozomi](../Art/Fleet/N700S.jpg) | Wide bill, sculpted shoulders and twin navy lines | [N700S photo](https://commons.wikimedia.org/wiki/File:JR_Series-N700S-J30_Nozomi-4.jpg) |
| 4 | [923 Doctor Yellow](../Art/Fleet/923.jpg) | Yellow inspection train with roof pods and fewer passenger windows | [923 photo](https://commons.wikimedia.org/wiki/File:Type923-T4.jpg) |
| 5 | [0 Series Hikari](../Art/Fleet/0.jpg) | Rounded nose cover, circular lights and analog cab | [0 Series photo](https://commons.wikimedia.org/wiki/File:Shinkansen_Series0_R67_JNRcolor.jpg) |
| 6 | [500 Series Kodama](../Art/Fleet/500.jpg) | Long silver taper, rounded sections and dark canopy | [500 Series photo](https://commons.wikimedia.org/wiki/File:JRW-500-nozomi.jpg) |
| 7 | [E4 Max](../Art/Fleet/E4.jpg) | High shoulder, pink waist and double-deck center coach | [E4 photo](https://commons.wikimedia.org/wiki/File:Series-E4-P20.jpg) |
| 8 | [E235 Yamanote](../Art/Fleet/E235.jpg) | Green door panels, dot pattern, benches and hanging straps | [JR East E235](https://www.jreast.co.jp/train/local/e235.html) |
| 9 | [E233 Chuo](../Art/Fleet/E233.jpg) | Orange bands, angled windshield and twin lamp pairs | [JR East E233](https://www.jreast.co.jp/train/local/e233.html) |
| 10 | [E259 Narita](../Art/Fleet/E259.jpg) | Raised airport cab, dark center face and red roof | [E259 photo](https://commons.wikimedia.org/wiki/File:Series-E259_NE018.jpg) |
| 11 | [KiHa 40 Local](../Art/Fleet/KiHa40.jpg) | Central cab door, exposed jumper hoses and low diesel motor note | [KiHa 40 photo](https://commons.wikimedia.org/wiki/File:JRE-Kiha40-1005.jpg) |
| 12 | [285 Sunrise](../Art/Fleet/285.jpg) | High cab, burgundy panels and sleeping berths | [285 photo](https://commons.wikimedia.org/wiki/File:Series285-0_I2.jpg) |

## Things to try

* **Ride both levels.** On the E4 and 285, use at least three cars to include a double-deck coach. Board and press **2** repeatedly for the upper deck, lower deck and lead car. Mac buttons show the next available view. The deck views are seated perspectives. Walking remains in the lead car.
* **Walk the commuter aisle.** Board the E235 and turn around to see the benches and grab loops. Only the first platform-side door operates. The remaining doors are modeled in the closed position.
* **Compare acceleration.** Use Auto from the station in the KiHa 40 and then the N700S. Mass, tractive effort and power vary. The short line limits peak speed.
* **Keep an older train.** Version 1 files load into the E5 profile with the previous paint and dimensions. Upgrading a file on disk requires explicitly saving that slot.

## Developer checks

Run `Scripts/test.sh` to exercise all models at their shortest, standard and longest front lengths. `Scripts/mac.sh smoke` checks the gallery, isolated save files, boarding and driving in the app. `Scripts/mac.sh fleet` renders exteriors, cab views and selected interior views into BuildLocal/Fleet. After visual review, `Scripts/mac.sh cards` regenerates the 13 JPEGs under Art/Fleet. Rebuild the app to bundle the new pictures.
