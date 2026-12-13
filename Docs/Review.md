# Build review · Aobane

## Verification on the development machine

The local machine reported macOS 27.2, Apple M4 with 10 GPU cores, 16 GB shared memory, Apple Clang 21 and a 1920 × 1080 display. Full Xcode, Epic Games Launcher and Unreal Editor were absent. The Unreal launcher preflight reports missing Xcode, Mac/Build.sh and UnrealEditor. The UE module, generated materials, packaged game, Windows GPU behavior and physical controllers remain unverified.

| Check | Result |
| --- | --- |
| Portable C++20 suite | Train round trips, invalid input, preview and undo, sketches, doors, assisted and manual boarding, braking, speed limiting, end stop, deterministic geometry and finite mesh data passed |
| Address and undefined-behavior sanitizers | Shared suite passed |
| Windows cross-compile | MinGW-w64 produced a PE32+ x86-64 test executable. Execution and MSVC compilation remain pending |
| Native Mac smoke | Launched a window, replayed drawing strokes, entered a description, previewed, saved, loaded, boarded, ran Auto, changed views and returned |
| Model check | Synthetic holdout of 3,000 examples gave 63.5 cm mean absolute nose-length error and 130.6 cm at the 90th percentile. No measured accuracy on children's drawings |
| Asset validation | Checked SHA-256 for the HDR sky and all downloaded surface maps |

### Instrumented rendering

The Mac Metal test rendered to 2560 × 1440 textures. For each view it discarded 10 warm-up frames and measured 90 frames, including a GPU completion wait per frame. The test uses one sample per pixel, no on-screen event loop, no HUD and no present. The normal Mac window requests 2× MSAA. The captures below are separate runs. These numbers cannot establish in-game frame rate or Unreal performance.

| View | GPU median | GPU p95 | Serial frame median | Serial frame p95 |
| --- | ---: | ---: | ---: | ---: |
| Platform | 6.59 ms | 7.09 ms | 7.49 ms | 8.09 ms |
| Driving | 6.01 ms | 6.42 ms | 7.00 ms | 7.45 ms |
| Chase | 7.00 ms | 7.86 ms | 10.31 ms | 11.72 ms |

## Visual acceptance remains open

The Mac capture command renders the actual shared geometry through SceneKit. UI shots come from the native view snapshot with the running AppKit panels drawn on top. They are not Unreal captures. No concept art stands in for gameplay.

[Tokyo Station E5 reference](https://commons.wikimedia.org/wiki/File:Shinkansen_E5_at_Tokyo_Station_2025-03-13.jpg) shows long continuous reflected bands, recessed panels, a dark laminated windshield and clear shadow gradients below the canopy. DreamRail approximates the major profile, scale and color break. The body still needs subtler contours, material variation, fixtures, proper sill and roof transitions, and more convincing contact shadows. The graphic quality falls short of that photograph.

| View | Evidence and remaining work |
| --- | --- |
| [Platform](Captures/StationUI.png) | Bilingual signage and doorway now read correctly. The station and depot rely on repeating parts. Vary concrete joints, weathering, cables, fixtures and overhead construction. |
| [Studio](Captures/CreatorUI.png) | Full-size preview shows the long blue design. The full consist extends beyond the field of view. Add a dedicated whole-train framing option. |
| [Cab](Captures/DriverUI.png) | Driver sees the route and moving needle. The adjacent display bars are decorative. Replace them with useful live instrumentation. Windshield mullion and wiper geometry need finer scale. |
| [Interior](Captures/aisle.png) and [window](Captures/seat.png) | Lead-car aisle and view out work. Shell and seats need trim, upholstery scans, richer lighting and curved surfaces. Window reflections from inside are absent. |
| [Exterior](Captures/custom.png) and [trackside](Captures/trackside.png) | Roof equipment and the changed silhouette are visible. Some poles still pass through the foreground. Paddies, distant mountains and houses expose repetition and flat shading. The short route needs convincing horizon occlusion. |

Reproduction uses `Scripts/mac.sh capture`, `Scripts/mac.sh smoke` and `Scripts/mac.sh profile`. For Windows acceptance, capture the same shot list in the actual UE build, review motion at speed and capture Unreal Insights plus GPU timings at 1440p. The target is 16.67 ms per frame at 60 FPS.
