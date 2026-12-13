# Development roadmap

## Playable now

The [browser campaign](Japan.md) starts with Tokyo–Osaka and supports 50 corridors, directional demand, 42 growing hubs, freight, shuttles, circular schedules, optional milestones and a victory condition. The 3D dispatch view uses one shared section. National network simulation currently runs in the browser editions.

The original Midori company runs in a browser and on Mac with 48 train profiles, including seven steam locomotives and four freight trains. Aobane and Hinode share one paid route with up to three independent services. The player can choose stock trains, sell tickets, set fares, take control, grow neighborhoods and reinvest in new or replacement trains. The separate test track preserves free experimentation. The Unreal integration awaits engine testing.

## P0 · Finish visual and usability validation

1. **Verify the Unreal target.** Build on a UE 5.8 Windows workstation, run the import commandlet, verify the Entry map bootstrap, test controller input and capture the same seven views. Check shader logs, input conflicts and cooked material references. Record frame pacing and memory before a visual sign-off.
2. **Match the photographic reference.** Keep the short line. Refine the nose, recessed windshield, flush lamp lenses, door seals, wheel housings and mechanical clearances. Validate PBR exposure and reflection response under the canopy. Replace temporary trees, mountains, houses, field rows, console bars, seating and depot fixtures with art-directed geometry and scanned materials. Bake suitable static meshes and inspect Nanite and Lumen results.
3. **Validate the full ride.** Test boarding at each nose length with a physical gamepad, moving passenger views, stopping, reset and recovery. Fix any clipping in the operating envelope. Add door edge sensors for real character volumes, audio based on licensed recordings and a supported interior glass material.
4. **Deferred while only stock models are offered.** With permission, evaluate local photo preprocessing and the sketch regressor on varied real drawings. Add exposure and perspective correction, explicit feedback about ignored details and a whole-consist preview. Verify that an eight-year-old can complete the loop without coaching.
5. **Protect saves.** Add autosave history, reversible slot replacements, version migrations and a generated-part cache. Preserve offline play. Add asynchronous cancellation, retry and revision checks before enabling slower providers.

## P1 · Strengthen the company loop

1. Test the purchase and first delivery with families. Tune demand, service spacing and the operating quote. Make the advisor explain concrete comparisons between two designs.
2. Replace the fixed parallel track limit with block reservations, signals and route switching. Validate conflicting paths, platform occupancy, safe takeover and save recovery in headless tests before allowing shared tracks.
3. Add physical crowds, company platform boarding on foot and service dispatch animations. Model upkeep intervals and permit station upgrades. Retain the current easy defaults.
4. Add an editable construction preview, station placement and constrained route drawing. Use shared geometry checks for proposed bridges, tunnels and grade limits.

## Second simulator milestone after visual acceptance

Make the maintenance hall explorable with a skippable build sequence. Support traversable gangways, more varied modular interiors, full steam valve gear, a boiler model and UE exhaust, voice, dynamic weather, then a second small environment. Profile every addition against the 1440p target.

## Later

Extend passenger destinations and expand freight into industrial supply chains, tourist and express services, optional opportunities, a record testing facility, technology progression, advanced and unlimited company settings and eventually competitors. Add assisted and simulation driving controls, more Japanese train families and a validated companion action interface. Keep all services independent of camera distance.
