# Development roadmap

## P0 · Finish the first slice

1. **Verify the Unreal target.** Build on a UE 5.8 Windows workstation, run the import commandlet, verify the Entry map bootstrap, test controller input and capture the same seven views. Check shader logs, input conflicts and cooked material references. Record frame pacing and memory before a visual sign-off.
2. **Match the photographic reference.** Keep the short line. Refine the nose, recessed windshield, flush lamp lenses, door seals, wheel housings and mechanical clearances. Validate PBR exposure and reflection response under the canopy. Replace temporary trees, mountains, houses, field rows, console bars, seating and depot fixtures with art-directed geometry and scanned materials. Bake suitable static meshes and inspect Nanite and Lumen results.
3. **Validate the full ride.** Test boarding at each nose length with a physical gamepad, moving passenger views, stopping, reset and recovery. Fix any clipping in the operating envelope. Add door edge sensors for real character volumes, audio based on licensed recordings and a supported interior glass material.
4. **Test creation with users.** With permission, evaluate local photo preprocessing and the sketch regressor on varied real drawings. Add exposure and perspective correction, explicit feedback about ignored details and a whole-consist preview. Verify that an eight-year-old can complete the loop without coaching.
5. **Protect creations.** Add autosave history, reversible slot replacements, version migrations and a generated-part cache. Preserve offline play. Add asynchronous cancellation, retry and revision checks before enabling slower providers.

## P1 · Second milestone after visual acceptance

Make the maintenance hall explorable with a skippable build sequence. Support traversable gangways, more varied modular interiors, steam valve gear and exhaust, voice, dynamic weather, then a second small environment. Profile every addition against the 1440p target.

## Later

Extend the rail network to multiple destinations with switches, signal blocks and additional traffic. Introduce assisted and simulation controls, additional train families, a validated companion action interface and route drawing only after the core design and driving experience is convincing.
