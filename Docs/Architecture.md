# Architecture and design

## The first ride and the train shop

The browser opens `Web/journeys.js` by default. `Web/rides.js` owns the wallet, station income, trains, lines and saved tickets. `Web/saves.js` keeps `DreamRail.Rides.v1` separate from both company games. Each end of a line can have an unfinished ticket. Turning a line swaps the active ticket and the parked one. Only a stop within two metres of the destination can pay the ¥100 fare. A completed ticket is removed before the return trip.

`Web/ride-trip.js` converts a ticket into the same rail simulation used for national services. New fast departures can use a longer short route, calculated by `shortRideMetres` in C++. The saved length takes precedence mid-ride. The inset map follows distance along the active route. Landscape motion uses metres in world space.

Buying a model records the payment and ownership, selects the train and writes the save. The shop then borrows the Trainworks scene for an 18-second `delivery` using `Web/production.js`. Its clock drives cranes, welding, wheels, paint, the doors and the camera. Skip, Back and the end of the film release the scene and return to the same ticket. This scene never updates the ride checkpoint or starts a speed trial. The recording on Pages is optional review footage. All assembly steps in the game run locally from the train meshes.

## Hokkaido and regional railways

The Japan campaign stores a version 4 save. The Senmo line takes ID 50. The version 3 migration shifts each older custom route ID in the parsed save, including loop legs, pending through services, industry buyers, records, stops and the train being followed. Junction names use their own sequence. The loader validates the resulting company before installing it. `Web/fixtures/japan-v3-freight.json` comes from a company created with commit `8979f8a`.

Kushiro allows a regional start. `Network.reindex` indexes every station and also walks the connected component of Tokyo for national star rewards. The timetable still requires actual services and connections to transfer passengers. Wear uses tenths of a kilometre so that repeated 48.1 km legs survive a save round trip.

`Core/Wetland.cpp` uses metre chainage from Kushiro in either direction and cuts a channel through the snow for six steel spans. `Web/marsh.js` samples vegetation roots in individual snow triangles. Detailed near trees share tapered branch meshes. Background stems and reeds use a runtime atlas and projected shadows. `Web/flurries.js` keeps the repeating snow field independent of chunk shifts. The crossing uses a second camera with a selection of bridge, shoreline and rolling stock materials. `Web/exhaust.js` takes driver radius from the axle model and resolves four exhaust beats per turn.

## Platform approach

`Web/scenic.js` uses the same isolated forecast for scenic trips and approaching a clear platform. It checks the original save again before committing. A campaign checkpoint holds the booking, driver, position and speed at the start of the challenge. The world stays at that checkpoint until the driver hands back control or keeps the run. The currently held fare remains unpaid until normal arrival.

`Core/Approach.cpp` integrates a ramp in deceleration at 120 Hz. The same integral predicts distance at a given pressure, including cases where the wheels stop while the brakes are taking effect. For the first target, it solves in a frame moving at the desired platform speed. A bounded search finds the pressure for each target. A short precision band expands the last few metres of error for touch. Auto intervenes when a safe stop is out of reach. This is a game model of a level platform with a fixed entry speed.

Station records store signed centimetres, model, service edge, direction and clock. The score preview is pure. Keeping a result pays the difference in stars and completes the booked arrival in one save when stopped at the platform. An early stop continues with the regular automatic driver. Retries reset physical state alone.

## Assembly hall and proving ground

`Core/Trainworks.cpp` builds the hall, deck and reusable machinery in metres. A `Corridor` flag substitutes the straight approach with an inspection walk and ramp for the first part of a test trip. `buildCar` can separate the bogie frame from the shell. The browser parents the existing animated axles to that frame. The lift subtracts body height from the truck transform until the car settles. The closing clamps, paint, gate, sparks, machine audio and camera cuts share a scrub clock in `Web/works-motion.js`. The factory instantiates reusable parts and uses a reflected camera for selected objects on the resin floor.

The national game lends the scene an empty vehicle for a test. The campaign clock and dispatch stop during assembly and testing. `Trial::measure` runs at the same 120 Hz as wheel motion. It starts on first movement, interpolates threshold crossings and seals the result only at the far platform. `Web/trials.js` verifies bounded traces and stores each model's best run, last run, previous best time and count under optional `trials` in the version 3 save. The three-family reward uses the existing milestone ledger. The scorecard only reads saved results. Tests cover timeline scrubbing, equipment clearance, multiple frame rates, malformed saves, closing without a purchase and returning to an order.

## Inland Sea and savings

`Web/investment.js` restores a private network from the active save and steps it until the order can be funded. It returns a bounded daily history and a proposed save. `advance` compares the original save before applying the forecast and stopping the clock. Contract failure, a recovery payment or additional debt disqualifies the projection. The order screen still calls `Network.quote` and `Network.order` after the clock stops.

The dual-deck crossing uses 160 m survey intervals and 640 m bridge sectors measured from Okayama in both directions. `Core/InlandSea.cpp` fits the deck to the distance-integrated track frame, carrying the 1% grades into traction and braking. `Web/strait.js` keeps distant trusses and towers visible beyond the ordinary track window. `Web/inlet.js` renders a local elevation grid, the shoreline and the sea. `Web/shores.js` samples the matching triangles for village lots and canopy instances. The crossing, four vessel paths and local camera share the same coordinate origin and water level when the player rides back to Honshu.

## Company and test track

Midori Railway starts with two towns, a factory design and a cash budget. The management screen follows a service or inspects a town. The model picker uses the existing Studio preview transaction. A purchased train owns a copy of the approved design. Changing a preview or overwriting a slot cannot alter a running service. All hosts keep the same company alive while changing cameras and editing.

### Free test rides

Aobane is a fictional Japanese station on a dedicated test track. A single known boarding point and a short return action keep the ride repeatable. The child can use one button to walk to the door or walk the whole way with the movement controls. A stop near the buffer does not change the approved train. No account or progression system is involved.

## Responsibilities

[steel.js](../Web/steel.js) owns per-station inventory, batch progress and freight dispatch. Freight delivered to its final station may supply a furnace. Manufactured parts use real train capacity and can never become raw stock. Space is reserved for every in-flight order until delivery in case a schedule edit recalls the train. The save validator checks the mass balance across the fleet, stock, deliveries, production history and elapsed time.

[steel-plan.js](../Web/steel-plan.js) uses temporary companies to compare two days of output and find a real freight departure. Travel commits only against an unchanged snapshot. [Steelworks.cpp](../Source/DreamRail/Core/Steelworks.cpp) builds the plant and its moving assemblies. [steel-yard.js](../Web/steel-yard.js) positions those meshes by the rail frames and reads production state. The crane's visual cycle is independent of the simulation clock.

The national campaign uses [through.js](../Web/through.js) for linear out-and-back services. The outbound legs form a simple path containing the home corridor. The return trip mirrors every direction. Both edge and direction identify the next leg. A train keeps its home slot when visiting another line. Each track can also stay open without a resident train. Saving verifies the ordered path, track ownership, compatibility, platform length and any deferred edit before replacing the live company.

[lineplanner.js](../Web/lineplanner.js) compares two isolated copies over exactly one day. Plans spend available resources only on confirmation. The live train keeps its block, load, progress and pending payment. Through reservations keep their destination and occupy seats while waiting. A new departure sells only the remaining places. The company counts each traveller or tonne once on completion, while line throughput and fares accrue on each leg.

| Owner | Boundary |
| --- | --- |
| Source/DreamRail/Core/Design | Train schema, strict import, local text classifier and learned sketch regression |
| Core/Company | Fixed-step service motion, passenger queues, fare contracts, accounting, growth, trade-ins and save validation |
| Core/Play | Company view, prototype preservation, visits, control transfer and camera selection |
| Core/Studio and SketchPad | Preview transactions, 32 changes of history, brush strokes and rasterization |
| Core/Fleet, Geometry, Noses, Scenic, Engines, Vehicle and World | Meter-scale geometry, surface definitions, nose lofts, equipment and deterministic corridor segments |
| Core/Journey | Route frames, traction, stop envelope, walking constraints, doorway and cameras |
| Core/Sound | Mono synthesized motor, wheel, wind and horn source |
| Private/RailGameMode | Unreal pawn, HUD, input, procedural meshes, material instances, atmosphere and audio queue |
| Scripts/materials.py | Editor-time texture import and generation of Unreal PBR materials |
| Mac | Native inspection and play build, Metal rendering via SceneKit, UI, local files, photo picker and performance capture |

The portable core uses right-handed meters with X forward, Y left and Z up. Unreal converts to centimeters and negates Y. Metal scene coordinates use minus Y, Z and minus X. Mesh indices, normals and UVs travel together. Each surface forms one mesh section per component. The hosts retain meshes on speed and color edits. Changing series, car count or nose length currently rebuilds the consist. Wheel sets, door, speed needle, body and terrain have independent transforms. The Mac player clones the middle coach when possible. No persistent generated mesh cache exists yet.

## Browser host

On each build, `Web/client-build.mjs` instantiates the compiled simulation once to export its fleet catalogue. It bundles the catalogue and the map interface into the initial module. The first ride or factory visit loads the simulator, survey and renderer concurrently. Only company mode loads the timetable and station challenges. `Web/package.mjs` follows the same deferred imports when producing the standalone file. The browser tests check which resources a new player actually requests.

The map applies every drag and zoom delta and draws once per animation frame. `Web/ride-terrain.js` clips the full-detail land polygons outside a padded viewport and reuses them while the player pans. The map and ride inset keep independent clipping bounds. A test compares land coverage to the uncut polygons for each track and screen size.

The map in kid mode checks the wallet once a second while idle. A departure wakes the render loop immediately. While paused, the game still polls the controller and redraws when the player resizes the window or changes a setting. The dashboard skips unchanged readings. On devices where uploading the whole dashboard stalls repeatedly, the game updates just the two changing displays during motion.

`Web/terrain-grid.js` decodes the original tiles for development and tests. `Web/client-build.mjs` installs `Web/terrain-client.mjs` under the same module name in the distribution. Both supply the same 2048 by 2048 survey grid. Route queries use the original grid and rendering gets its own copy. The two detailed surveys store signed changes between neighbouring rows and columns. The builder verifies all three round trips.

On a ride, `Web/coach.js` batches repeated opaque coach and axle meshes in groups spanning up to four cars. Glass, the cab and factory lift parts stay independent. Each wheel receives its own pose relative to its moving car. The renderer updates group bounds when the railway shifts origin. The test suite checks wheel and body transforms on a bend and compares the visibility bounds of real train and track geometry with Three.js.

Web/scenic.js forecasts a photo trip on a validated copy of the company. It advances fixed ticks up to the approach and checks the current leader's separation before setting the selected train's precise position within its tick. A changed source save invalidates the transaction. Web/landmarks.js owns the allowed coordinates, camera bounds for each composition, stamp checks and album validation. The optional album in version 3 stores one small JPEG per place and limits each encoded print to 48 KiB. Web/postcards.js owns the preview. Camera entry uses the same C++ ride and flight controls as an ordinary passenger.

Web/geography.js maps each trip onto the national path. Web/horizon.js samples the [credited elevation textures](../Art/SOURCES.md#shizuoka-and-the-japanese-skyline) out to about 90 km. A short ride uses a fixed survey midpoint and stretches the terrain mesh along the entire track, allowing for the corridor's bends and grades. Only the coordinate origin changes when the ride crosses a 160 m section. Full-length journeys follow the survey at the train's interpolated position. Web/woodland.js plants instanced tree views on generated hill patches.

Web/backdrop.js renders the sky and distant terrain together. Distant buildings, tunnel slopes and track sections fade toward the exact background behind them before they leave the streaming window. The fade follows the train so it also covers a camera flying ahead of or behind it. The main view retains its own depth buffer and resolution. Web/background-test.mjs holds the camera still through a section change, moves it to check parallax, and compares the visible background before and after removing a distant wall.

The national corridor's WebGL renderer builds the station district in [neighborhood.js](../Web/neighborhood.js). The layout is stable relative to the station in both directions of travel. The survey supplies pavement height and local track axes. The game places a mix of occupied homes, shops and high rises according to growth, preserving the adjacent loading yards reserved by the industry simulation. The city shader uses room coordinates for lights, blinds, window reflections and interior depth. One opaque batch per block and separate point lights keep street detail independent of draw calls per building. The other hosts keep the shared C++ lots. [Three.js texture initialization and asynchronous compilation](https://threejs.org/docs/pages/WebGLRenderer.html) prepare countryside surfaces before the first 3D departure.

The [Japan campaign](Japan.md) runs a fixed-step economic simulation in Web/network.js. Web/patterns.js finds compatible circuits over the owned network. Local queues belong to a direction on a corridor. Web/traffic.js builds separate directed passenger and freight graphs. Multi-leg queues belong to a station and final destination. Only travellers and goods changing trains join a transfer queue. Web/strategy.js owns projects, industry levels, contracts and overnight expenses. The dispatcher reserves one path and one platform slot before loading, with age priority for competing departures. Trains own their manifests and carry them to the next station. Delivery updates the traversed corridor, destination population and company ledger once. Web/atlas.js caches terrain, labels and track separately from moving train markers. Web/japan.js owns the map UI and a versioned save, separate from Midori.

Web/dispatch.js assigns a physical track and limits simultaneous movements by the available signal blocks. Each track admits only one direction at a time. Entry also requires the nearest train to clear the first section. The clock processes leading trains first and enforces a separation in metres. It models reserved capacity and following distances, with no passing within a track. The cab receives a moving end of authority. The map and nearby 3D trains interpolate the same movements. Up to three peers within 940 metres of the cab have full assemblies in the browser. Web/timetable.js simulates 120 ticks from an isolated save, recording actual dispatch events and the resulting ledger. The preview stays fixed until the player applies a pattern or closes it.

Save schema 3 records signal levels, priorities, departure offsets, track assignments and signal holds. The storage key stays unchanged. Import reconstructs track assignments for schema 1 or 2. If overlapping legacy trains cannot share a track, a resumed cab takes priority and other loads return to their directional queues, including any transfers.

The engine supplies prices, capacity and formation physics through the fleet catalogue. The map loads before the 3D scene. A driving visit suspends the chosen train's scheduled leg and uses the C++ motion model for the full corridor. The active manifest is paid once, on arrival. Position and speed return to the map save on exit. The bridge restores the Midori company on exit. National services outside the cab continue on the fixed clock.

Web/survey.js decodes only the needed elevation tiles and generates a height, heading and structure trace. Source/DreamRail/Core/Corridor.cpp integrates unit tangents every five metres with a grade limit of 1.1%. Web/stream.js retains nearby 160 m chunks, rebases their coordinates around the active train, and disposes obsolete GPU geometry. Web/life.js instances road vehicles and platform travelers. Scenery generation is deterministic for a given route and stage of city growth. Weather and traffic animation are visual effects.

[Web/Bridge.cpp](../Web/Bridge.cpp) compiles the portable C++ sources with Emscripten. Embind provides a narrow command interface for model selection, service purchases, controls and validated company serialization. A short-lived typed array supplies camera and part transforms. Static mesh arrays are copied before the generating C++ object is destroyed. No mesh array points at resizable WebAssembly memory after assembly. A separate module instance owns each tab's simulation.

Web/scene.js turns the interleaved vertices and indices into Three.js buffer geometry in WebGL 2. The scene root rotates the Z-up simulation into browser Y-up coordinates. A train owns its livery and moving parts. The renderer disposes the old resources on replacement. A presentation-only pose puts locomotive previews on the test track between gantries. Web/game.js manages controls, visibility, local storage and Web Audio. Web/hud.js displays the company, roster, preview and driving controls.

## Design boundary

The playable interface currently offers stock models only. The native presentation flag `showDesigner` is false. The web command interface omits customization entirely. Legacy native saves remain readable. The following design details document the retained implementation.

Stored train designs use a versioned specification. The [schema](Train.schema.json) covers six integer fields in version 2. Version 1 files are migrated in memory to series 0 (E5). Fleet.h defines stable series indices, size ranges, liveries and traction parameters. The decoder accepts at most 512 bytes, rejects malformed and duplicate keys, unknown versions, fractional or out-of-range values, and leaves the current train untouched on failure. Save commits use a temporary replacement in Unreal and atomic text writes on Mac. A slot is replaced when the player explicitly approves it.

A provider returns a Proposal. Studio validates every proposal before it can affect a preview. Failed proposals never mutate the train. Undo and cancel remain local. The text path combines a nearest-example spelling classifier with explicit numeric units. It is intentionally narrow. Unsupported details can be ignored if another part of a request is recognized.

The drawing path detects dark or saturated pixels on a light background, measures a 16-bin roof contour and estimates the nose with a 10-unit hidden layer. A separate nearest-color match selects the finish. The network was trained on synthetic side outlines with randomized slope, tilt and noise. Rebuild it with `python3 Scripts/train_sketch.py`. The weights are included in source. This is a small supervised model, with no cloud model or unrestricted agent. The host need never send a photo, raw sketch or text to a server. Both design paths are synchronous. Expensive future providers should return cancellable, revision-tagged proposals through the same validation boundary.

## Passenger service

Company is a renderer-independent C++ simulation. Each service has a dedicated running track, so opposing trains never need to share a block. The test line remains separate. Four sections per service track allow independent culling. All tracks share the test line's curves and grade with a fixed lateral translation. The lead nose's position is the reference distance in either direction. On return, motion decreases that distance, the grade changes sign and the driver camera and instruments use the tail cab. No cars turn around at the buffers.

The simulated clock runs at 120 Hz with pause, 1×, 4× or 12×. Demand accumulates separately in each town, with a maximum of 1,200 waiting per stop. Lower fares and local development increase arrivals. The doors open during a six-second stop. People board over the last five seconds up to the design capacity. The first boarding fixes the price for that departure. On arrival the company records delivered passengers, tickets and per-trip expenses exactly once. It then exchanges any approved replacement, changes direction and starts the next dwell. In manual control the train waits for power. Taking a seat or leaving a service restores the automatic driver.

Game prices are fictional. Manufacturing depends on car count, speed, body type and nose length. The operating quote adds a driver, energy based on mass, speed rating and propulsion, and maintenance based on cars, decks and speed rating. An E235 has extra standing capacity. A Max E4 gains capacity from each intermediate double-deck coach. Longer noses take space away from passengers. The motion system also uses each family's traction, power and mass. These are aggregate gameplay capacities. Individual passenger models and seat assignments are future work.

The first track and two platforms cost ¥80,000. Later services add ¥20,000 of infrastructure each. The starting ¥185,000 covers the line and any one validated design. If all three tracks are occupied, trade-ins credit up to 75% of the retiring train's cost with a minimum ¥5,000 exchange fee. Operating deficits receive only enough aid to bring cash back to zero. Developing a town at 200, 650 and 1,500 delivered visitors adds new building clusters in both renderers. Each town starts with its own baseline neighborhood.

### Locomotives and freight

Each vehicle has a stable series ID and a gallery group. Noses uses parameterized sections for high-speed sets and conventional cabs. Scenic resolves the glazing boundary on the curved face of the express trains. Engines generates locomotive bodies, containers and a list of moving parts. Both renderers use the same position-based transforms for powered axles, rods and pistons. The slider position uses the fixed rod length and the height of the rotating crank pin. The opposite crank has a quarter-turn phase offset. The Mac build adds a particle emitter at the chimney. The traction model and synthesized exhaust are simplified. There is no steam pressure model.

Short locomotive-hauled formations use a driving trailer for the return trip. Steam and Seven Stars use the following coach for the passenger seat. Freight uses a cab crew position. The EH500 has a fixed split body and the tender shares its locomotive's frame. Each of the two towns has a separate goods queue. Freight bookings reserve tonnes at a fixed tariff and add their mass to the moving train. Earnings and delivered tonnes are accounted separately from tickets and riders. Both deliveries and passenger arrivals contribute to development.

### Company persistence

The local company-v2.txt file begins with DreamRailCompany and format number 2. It adds goods queues, shipping revenue and tonnes to the ledgers. Format 1 remains readable and the hosts keep the original file on migration. It embeds ordinary train JSON records for the approved workshop design, active fleet and any pending exchange. Other fields record clock ticks and remainder, fares, investment, aid and trade-in costs, daily and lifetime ledgers, town queues and arrivals, and each service's motion, load, dwell and locked fare. The reader bounds input to 8 KiB and validates into a temporary company. It checks that fleet earnings sum to company earnings, arrivals match deliveries, and asset costs plus retired costs match investment. Corrupt saves cannot partially replace a live session. Both hosts protect an unreadable file from autosave. A reload starts in management at 1× with crew control and the saved positions. It does not simulate time spent outside the app.

## Simulation and rendering

The scalar simulation advances at 120 Hz and caps catch-up to 250 ms. Tractive effort is limited by available power, adhesion and car count. The resistance model includes grade, rolling and aerodynamic terms. Brake and power commands are jerk-limited. Easy driving estimates a braking envelope for the approaching terminus. A half-meter integration table corrects longitudinal projection for both curve and gradient. Tests check for a 55 cm car gap within 1 cm at four locations. Each body uses a chord between the bogie centers. The current links are visual and have no slack model.

On the straight station section, the foot position passes through an animated door aperture and becomes relative to the lead body. The platform, columns, benches, aisle and doorway use explicit walk constraints. This keeps the player attached to a moving train without a moving-floor rigid-body dependency. The middle car offers upper and lower seated views on the E4 and 285. Remaining cars and the depot are outside the walkable space. The occupied car glass is suppressed from interior views pending a real two-sided glazing solution.

UE streams CPU generation of the later 160 m sections to a worker pool and commits them on the game thread. The Mac build precomputes all ten sections and culls distant segments. Both use profile-specific 12.75 to 25 m bodies with 55 cm between cars. Lumen, DX12 SM6, TSR, virtual shadows and ray tracing are configured for Windows. Actual support and performance require testing. The runtime sections use [ProceduralMeshComponent](https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/ProceduralMeshComponent/UProceduralMeshComponent/CreateMeshSectio-?application_version=5.8). They have no baked Nanite representation. A future environment pass should bake static authoring assets, keep the adjustable parts dynamic and validate hardware ray tracing costs. The [editor material API](https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/MaterialEditingLibrary) builds the render assets independently of the save format.

### Riding a scheduled service

The carriage generator emits seat centers in metres, including the reversed tail, double decks and inward-facing benches. The browser instantiates detailed chairs from those positions. The C++ journey accepts picks by car and seat index from the active assembly. A local camera travels with the chosen carriage. The boarding door and seat hit tests project through the same view used for touch controls. Explicit seat selections on national journeys round-trip with the trip in `resume.place`. Old saves with no seat preference follow the default ride camera.

The campaign owns all reservations and payments. `Web/seating.js` gives the renderer a stable ordering of available seats. A seated player replaces the visual passenger in that spot without altering the manifest. The starter N700S has 36 + 70 + 70 + 36 places in a short four-car formation. Other services sample the booked load against their interior. Standing room, sleepers and non-revenue areas can make seat counts differ from ticket capacity. Only the active boarding door is animated. A bounded group boards or exits there and the rest are represented inside. Walking and seated passengers have separate visibility and distance budgets. No individual character is persisted.

`Scripts/passengers.py` and `Scripts/wardrobe.py` create indexed portraits and fit clothing to two rest poses. The game batches close characters by outfit and reuses simpler models at a distance. See [the source register](../Art/SOURCES.md). The native games share the seating layout and journey logic. The character renderer, carriage picker, live destination screens and detailed replacement seats are specific to the browser.
