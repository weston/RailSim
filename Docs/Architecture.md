# Architecture and design

## First ride

Aobane is a fictional Japanese station on a dedicated test track. A single known boarding point and a short return action keep the ride repeatable. The child can use one button to walk to the door or walk the whole way with the movement controls. A stop near the buffer does not change the approved train. No account or progression system is involved.

## Responsibilities

| Owner | Boundary |
| --- | --- |
| Source/DreamRail/Core/Design | Train schema, strict import, local text classifier and learned sketch regression |
| Core/Studio and SketchPad | Preview transactions, 32 changes of history, brush strokes and rasterization |
| Core/Fleet, Geometry, Noses, Vehicle and World | Meter-scale geometry, surface definitions, nose lofts, equipment and deterministic corridor segments |
| Core/Journey | Route frames, traction, stop envelope, walking constraints, doorway and cameras |
| Core/Sound | Mono synthesized motor, wheel, wind and horn source |
| Private/RailGameMode | Unreal pawn, HUD, input, procedural meshes, material instances, atmosphere and audio queue |
| Scripts/materials.py | Editor-time texture import and generation of Unreal PBR materials |
| Mac | Native inspection and play build, Metal rendering via SceneKit, UI, local files, photo picker and performance capture |

The portable core uses right-handed meters with X forward, Y left and Z up. Unreal converts to centimeters and negates Y. Metal scene coordinates use minus Y, Z and minus X. Mesh indices, normals and UVs travel together. Each surface forms one mesh section per component. The hosts retain meshes on speed and color edits. Changing series, car count or nose length currently rebuilds the consist. Wheel sets, door, speed needle, body and terrain have independent transforms. The Mac player clones the middle coach when possible. No persistent generated mesh cache exists yet.

## Design boundary

The only persistent input is a train specification. The [schema](Train.schema.json) covers six integer fields in version 2. Version 1 files are migrated in memory to series 0 (E5). Fleet.h defines stable series indices, size ranges, liveries and traction parameters. The decoder accepts at most 512 bytes, rejects malformed and duplicate keys, unknown versions, fractional or out-of-range values, and leaves the current train untouched on failure. Save commits use a temporary replacement in Unreal and atomic text writes on Mac. A slot is replaced when the player explicitly approves it.

A provider returns a Proposal. Studio validates every proposal before it can affect a preview. Failed proposals never mutate the train. Undo and cancel remain local. The text path combines a nearest-example spelling classifier with explicit numeric units. It is intentionally narrow. Unsupported details can be ignored if another part of a request is recognized.

The drawing path detects dark or saturated pixels on a light background, measures a 16-bin roof contour and estimates the nose with a 10-unit hidden layer. A separate nearest-color match selects the finish. The network was trained on synthetic side outlines with randomized slope, tilt and noise. Rebuild it with `python3 Scripts/train_sketch.py`. The weights are included in source. This is a small supervised model, with no cloud model or unrestricted agent. The host need never send a photo, raw sketch or text to a server. Both design paths are synchronous. Expensive future providers should return cancellable, revision-tagged proposals through the same validation boundary.

## Simulation and rendering

The scalar simulation advances at 120 Hz and caps catch-up to 250 ms. Tractive effort is limited by available power, adhesion and car count. The resistance model includes grade, rolling and aerodynamic terms. Brake and power commands are jerk-limited. Easy driving estimates a braking envelope for a single end stop. A half-meter integration table corrects longitudinal projection for both curve and gradient. Tests check for a 55 cm car gap within 1 cm at four locations. Each body uses a chord between the bogie centers. The current links are visual and have no slack model.

On the straight station section, the foot position passes through an animated door aperture and becomes relative to the lead body. The platform, columns, benches, aisle and doorway use explicit walk constraints. This keeps the player attached to a moving train without a moving-floor rigid-body dependency. The middle car offers upper and lower seated views on the E4 and 285. Remaining cars and the depot are outside the walkable space. The occupied car glass is suppressed from interior views pending a real two-sided glazing solution.

UE streams CPU generation of the later 160 m sections to a worker pool and commits them on the game thread. The Mac build precomputes all ten sections and culls distant segments. Both use profile-specific 20 to 25 m bodies with 55 cm between cars. Lumen, DX12 SM6, TSR, virtual shadows and ray tracing are configured for Windows. Actual support and performance require testing. The runtime sections use [ProceduralMeshComponent](https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/ProceduralMeshComponent/UProceduralMeshComponent/CreateMeshSectio-?application_version=5.8). They have no baked Nanite representation. A future environment pass should bake static authoring assets, keep the adjustable parts dynamic and validate hardware ray tracing costs. The [editor material API](https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/MaterialEditingLibrary) builds the render assets independently of the save format.
