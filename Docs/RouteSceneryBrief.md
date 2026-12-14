# Make every kaitrain2 ride recognizable

Take ownership of route scenery and track shape in [weston/kaitrain2](https://github.com/weston/kaitrain2). Implement the changes in the existing Three.js and C++/WebAssembly game. [Play the current build](https://weston.github.io/kaitrain2/) first. Work in a separate clone or worktree on `scenery/routes` from the latest `origin/main`. Push the branch regularly and open a pull request against `main`.

An eight-year-old should recognize the line from the driver's seat with the controls hidden. Give every route in `Web/routes.js` its own journey. Design the sequence of curves, gradients, cuttings, bridges, tunnels, openings in the skyline, passing activity and station approaches. Give each ride at least one memorable local moment visible through the windshield. Test in the default **Short** mode first. A new seed, sign or colour palette alone won't be enough.

## Make five rides playable first

Use these ideas as creative starting points. Check geography and real railway photography before placing landmarks. Short rides can condense the highlights.

| Route ID | Journey | What a child might remember |
| --- | --- | --- |
| 1 | Tokyo to Yokohama | Close houses give way to the wide Tama River, with a train alongside on the crossing. The city closes in again on the approach. |
| 3 | Tokyo to Chiba | Canals and freight yards lead to a suspended monorail gliding above the street. |
| 4 | Tokyo to Kofu | Wooded cuttings and a tunnel open into a bright basin of vineyards. |
| 41 | Okayama to Takamatsu | The rails climb onto the Seto crossing with islands, ships and moving light on the water below. |
| 50 | Kushiro to Shibecha | A quiet winding river, reeds, cranes and long views across the marsh. |

Ship the five as a reviewable milestone. Continue in regional groups until every line has been checked, including the routes that share part of a corridor. Preserve geographical continuity where sections overlap.

## Work with the ride system

- Read `Web/ride-trip.js`, `Web/survey.js`, `Web/stream.js`, `Web/geography.js`, `Web/horizon.js`, `Web/landscape.js` and `Source/kaitrain2/Core/{Corridor.cpp,Corridor.h,World.cpp}`. The short ride currently adds bridges or tunnels at the middle of just a few lines. Replace that shortcut with deterministic, route-specific profiles and scenery. Keep new logic in focused modules keyed by route ID.
- Short ride length depends on the train and may be restored from a save. Use the active ride's length to place features in order. Keep objects and distant terrain fixed in world space at metre scale. Return trips should pass the same places in reverse order. Verify which functions already reverse the profile before transforming it.
- Keep platforms level, bends and grades smooth, and buildings clear of trains and overhead lines. Maintain clearance and sight lines for the longest train. Avoid shake, sliding mountains, abrupt scenery changes and objects popping into view.
- Preserve the full-distance rides, the existing Fuji, Seto and wetland scenes, and the live map. Leave train speeds, trip distances, ride timing, weather controls, passengers, purchases, UI, route IDs, gameplay modes and saved games intact. AI creation stays out of scope.
- Check iPhone, iPad and desktop. Reuse materials and instance repeated detail. Stream nearby assets and release unloaded geometry. Use licensed art, record sources in `Art/SOURCES.md`, update `Art/SHA256SUMS`, and support GitHub Pages and offline play.

## Prove it in the game

Use **Settings → Unlimited money** in a clean test profile to open more lines. Keep the player's saves untouched. Add automated coverage for all 51 lines in both directions with short and full journeys. Check the starter E233, a fast Shinkansen and a steam engine. Test an in-progress save in both directions.

```sh
Scripts/test.sh
Scripts/web.sh build
Scripts/web.sh test-rides
VIEW=rides Scripts/web.sh profile
Scripts/web.sh test-offline
```

Capture actual before-and-after renders with identical weather, train, camera and progress, hiding the HUD. Include Driver and Outside shots at departure, mid-ride, the signature moment and arrival. Inspect them, fix weak sections, then attach comparison sheets, hardware details, frame times and a route checklist to the pull request. Prioritize recognizable, smooth, playable rides.
