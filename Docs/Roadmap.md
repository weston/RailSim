# Development roadmap

## Playable now

The [default browser game](Web.md) starts with the E233 from Tokyo to Yokohama and back. Rides fund a collection of 53 trains and 51 lines. The train shop plays a skippable factory sequence after a purchase. Players can change the weather, follow their train on the live map, switch cameras and resume their progress. The company systems below are available through **Settings → Advanced → Railway Tycoon**.

### Kid mode

- [x] Choose a new sky for each departure, keep it on resume and let the player change it.
- [x] Run [longer Shinkansen](Fleet.md#shinkansen-lengths) on short and full rides and extend platforms to match.
- [x] Open the map before loading the simulator. Draw once per frame during gestures, rest while idle and verify the detail in the smaller downloads.
- [x] Give all 51 routes smooth turns based on the mapped railway. Keep station approaches straight and follow the same curves home.
- [ ] Measure long sessions on physical phones and tablets, including a cold start, a full network, a saved ride and an offline update.

### Optional company game

The Senmo winter service opens a second region on a starting budget. It has steam and diesel choices, a C11 photo trip, a rider milestone and a physical link to the national network through Sapporo. The company save migrates custom routes and deliveries in progress.

Every running service in Japan can offer a station stop challenge. A driver can retry the approach with the same booking, earn construction funds and rail, then step out or continue to the next stop. The company saves personal bests per station.

The Japan campaign opens a walkable factory with a skippable assembly sequence for all 53 models. The 18 km test line measures acceleration, speed and braking. Players can compare stored runs or return to an open purchase.

The Seto trip links company growth to a new playable location. Choose between expanding through Kobe and building the Shinkansen to Okayama, review a savings forecast, then take the Sunrise over the Inland Sea. The browser includes six distinct spans, a second road deck, moving ships, island communities and a sunset postcard.

The Japan campaign has freight-fed steelworks, a two-day production forecast, buyer choice, a delivery milestone and a second furnace upgrade. The yard and its machinery appear on the 3D route. A player can inspect a working shift and take over the actual departing service.

The web release adds stereo field recordings, moving train sounds, acoustic transitions and lighting at individual tunnel portals. National routes have local 3D fasteners, gravel and tunnel fittings. The native build shares the sleeper and rail sections and uses synthesized locomotive audio.

The Tokaido service offers two photo trips using the operating timetable. The browser renders a moving skyline from the Japanese elevation grid with a higher resolution inset around Mount Fuji and new Shizuoka fields. Players can revisit saved shots through Goals.

The national train planner supports multi-stop out-and-back passenger and freight services. It shows the impact of a new stop on the original line, simulates a full day and lets one train use several corridors. Riders can continue in the same seat at a station.

The browser has an occupied carriage view, interactive seating, a saved seat on national trips, animated station arrivals and an N700S interior with 212 places. Town growth is visible in streamed shops, offices, housing and night lighting. The visual review and repeatable browser frame tests are in [Review.md](Review.md).

The [browser campaign](Japan.md) starts with Tokyo–Osaka and supports 51 corridors, directional demand, 43 growing hubs, freight, shuttles, circular schedules, optional milestones and a victory condition. Players can add 32 custom links and place stations. Both passengers and freight can transfer. Track blocks, station slots, maintenance, contracts, loans, upgrades and three difficulty modes affect dispatch and finance. Each 3D trip streams its full game distance, with neighborhoods and industry derived from town growth. National network simulation currently runs in the browser editions.

The original Midori company runs in a browser and on Mac with 53 train profiles, including seven steam locomotives and four freight trains. Aobane and Hinode share one paid route with up to three independent services. The player can choose stock trains, sell tickets, set fares, take control, grow neighborhoods and reinvest in new or replacement trains. The separate test track preserves free experimentation. The Unreal integration awaits engine testing.

The map now includes direct train and station selection, a touch sheet and a 24-hour capacity comparison. The web editions have backup import and export, local recovery and touch walking. The hosted edition can cache the game for offline play.

## P0 · Validate the first ride and visual quality

- Watch new players complete the first round trip, buy a train, skip the assembly and open a new track on an iPhone and iPad. Test switching devices via the exported file and recovering after an interrupted purchase.
- Review the [route scenery work](RouteSceneryBrief.md) on short rides in both directions. Check that young players can tell routes apart without reading the station signs. Keep the high-speed, save and weather checks passing.

### Platform and simulator checks

1. **Verify the Unreal target.** Build on a UE 5.8 Windows workstation, run the import commandlet, verify the Entry map bootstrap, test controller input and capture the same seven views. Check shader logs, input conflicts and cooked material references. Record frame pacing and memory before a visual sign-off.
2. **Match the photographic reference.** Keep the short line. Refine the nose, recessed windshield, flush lamp lenses, door seals, wheel housings and mechanical clearances. Validate PBR exposure and reflection response under the canopy. Replace temporary trees, mountains, houses, field rows, console bars, seating and depot fixtures with art-directed geometry and scanned materials. Bake suitable static meshes and inspect Nanite and Lumen results.
3. **Validate the full ride.** Test boarding at each nose length with a physical gamepad, moving passenger views, stopping, reset and recovery. Fix any clipping in the operating envelope. Add door edge sensors for real character volumes, train-specific licensed recordings and a supported interior glass material.
4. **Check devices.** Exercise storage pressure, thermal limits, home-screen launch and cross-device file transfer on physical iPhones and iPads.

## P1 · Optional company game

1. Test the first delivery, station placement, transfer planner and time controls with families. Compare the fare forecast with actual costs on congested lines.
2. Extend the eight-train dispatcher with passing sidings and intersecting junctions. Simulate intermediate stops along shared alignments and visualize platform occupation.
3. Make the same buildings visible from all approaches to a city. Expand the single-door boarding sample into platform-wide queues, improve walking paths and link arrival and departure scenes without a reset.
4. Improve the terrain survey. Validate structure lengths, curve radii, slope transitions, earthworks and real surveyed paths. Add rail editing, priced rebuilds and underground links.

## Second simulator milestone after visual acceptance

Add model-specific assembly steps for steam engines and freight locomotives. Extend gangway walking to double-deck and locomotive-hauled passenger stock. Improve modular interiors, steam valve gear, the boiler model, UE exhaust and weather transitions. Profile every addition against the 1440p target.

## Later

Expand freight into specific commodities and factory production chains. Extend the proving ground to measure loaded performance and energy use. Add assisted and simulation driving controls, more Japanese train families and competitors. Keep all services independent of camera distance.
