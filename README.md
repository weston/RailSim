# DreamRail · Aobane test line

Choose from [13 Japanese-inspired trains](Docs/Fleet.md), draw your own variation or describe it, then board and drive the 1.28 km test line. The depot across the track is scenery. The graphics are in development and have not passed the photographic quality target.

![Train gallery in the Mac player](Docs/Captures/FleetUI.png)

## Play on this Mac

Double-click **Play DreamRail.command** in Finder. The launcher reuses the local app and builds it when needed. You can also open **BuildLocal/DreamRail.app** directly after building.

For a quick ride, click **Models** or press **M**, choose a picture, then click **Try train**. This leaves your saves alone. Click **Board**, then **Drive** and **Auto**. For the E4 or 285 with three or more cars, press **2** to cycle through both decks and the front car.

1. Choose **Create a train**. Type “a blue bullet train with a really long nose” and choose **Preview**. Alternatively choose **Draw**, draw one wide side outline with its nose pointing right, and preview it. **Photo…** accepts a cropped, well-lit drawing on white paper. Choose a strong color for the outline.
2. Try the paint, nose, car count and speed buttons. **My trains** cycles three slots. **Load train** previews a saved train. **Save & build** replaces the selected slot and returns to the platform. Cancel discards the preview.
3. Choose **Board** and wait until the walk finishes. Choose **Drive**, then hold **↑** or click **Auto**. The door closes before the train pulls away. Hold **↓** to brake. Use **Window** or **Outside** during the ride.
4. **Return** takes you back to Aobane with the same design. You can start another trip or edit the train. There are no objectives or losses.

The sketch recognizer estimates nose or cab length within the selected model and the nearest supported paint. It works best on a single clean silhouette. It cannot reproduce arbitrary objects, text, fine decoration, or a whole page of trains. The small local text classifier handles a limited color and shape vocabulary, car counts and speeds. The route is too short to reach the highest design speeds.

### Controls

| Action | Keyboard or mouse | Gamepad while playing |
| --- | --- | --- |
| Browse trains | M from the Mac platform, left and right arrows in the UE studio | Shoulder buttons in the studio |
| Walk and look | WASD and drag on Mac, mouse look in UE | Left and right sticks |
| Board, drive or stand up | E | Bottom face button |
| Create from platform or drive from train | C | Top face button |
| Doors at the platform | O | Left face button |
| Accelerate and brake | Up and Down arrows or Space to brake | Right and left triggers |
| Auto in seated or exterior view | A | D-pad up |
| Horn | H | Left shoulder |
| Cab, passenger, chase, trackside, walk | 1 to 5 | D-pad left for passenger, right shoulder for exterior |
| Return to Aobane | R | Right face button |

Use the D-pad in the studio to change paint, nose, cars and speed. The bottom button saves, the right button cancels and the top button tries a train without saving. Controller bindings are implemented but physical controller testing is pending.

## Build and test

The Mac player uses Apple Clang, AppKit, SceneKit on Metal, GameController and AVFoundation. It was built on an M4 Mac mini with the Command Line Tools. A fresh Mac needs `xcode-select --install`. The app is locally signed for development. The art is in Git. No account, model download, API key or network connection is needed to play.

```sh
Scripts/mac.sh run
Scripts/test.sh
SANITIZE=1 Scripts/test.sh
Scripts/mac.sh smoke
Scripts/mac.sh capture
Scripts/mac.sh profile
```

Smoke uses an isolated save under BuildLocal and closes its own window. Captures go to BuildLocal/Shots and the UI captures go to BuildLocal. Normal Mac saves live in `~/Library/Application Support/DreamRail/train-1.json` through `train-3.json`. The last selected saved train opens on launch. Sketches, imported photos and prompts stay in memory.

## Unreal Engine 5.8

**Primary Windows target, pending compilation and rendering on a machine with Unreal installed.** The Mac player shares the C++ train, world, driving, design, motion and audio code. It uses a separate platform renderer and interface. Its captures cannot establish Unreal visual quality or performance.

* Install UE 5.8 with the [Epic Games Launcher](https://dev.epicgames.com/documentation/en-us/unreal-engine/install-unreal-engine) and Python 3.9+ for the launcher script.
* On Windows use Windows 11, a DX12 SM6 GPU with current drivers, Visual Studio 2022 17.14 or newer with Game development with C++, MSVC and Windows SDK 10.0.22621.0 or newer. See [Epic's compiler table](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine?application_version=5.8) and [renderer requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/hardware-and-software-specifications-for-unreal-engine?application_version=5.8).
* On Mac use full Xcode with Metal tools for an Unreal build. Epic lists Xcode 26.1.1 for UE 5.8 and flags 26.4 as incompatible. Confirm host OS compatibility in the [Mac requirements](https://dev.epicgames.com/documentation/en-us/unreal-engine/macos-development-requirements-for-unreal-engine?application_version=5.8). This checkout was developed with standalone command-line tools and no Unreal installation.

```powershell
python Scripts/unreal.py doctor
python Scripts/unreal.py play
```

Use `python3` on Mac. For nonstandard installations set `UE_ROOT` or append `--engine "D:/Epic/UE_5.8"`. The script builds the editor target, runs the Unreal Python material generator and launches standalone game mode. Use `build` to generate assets only after compilation or `editor` to open the editor. The script rewrites generated materials under /Game/RailMaterials. Keep authored changes outside that directory. Gameplay builds the level in BeginPlay on the engine Entry map. Use Play to see it. UE saves go to Saved/Trains and startup checks slot 1.

In the Unreal studio, use the left and right arrows to choose a model and F10 to try it without saving. Type a description and press Enter for a preview. Tab opens the drawing pad. Draw with the left mouse button, Backspace clears the pad, Enter interprets the drawing and Tab backs out. F1–F4 change paint, nose, car count and speed. F5 and F6 undo and redo. F7 selects a slot, F8 loads, F9 saves and Escape cancels. Photo import is currently Mac player only.

## Project notes

[Architecture and design](Docs/Architecture.md) · [Verification and captures](Docs/Review.md) · [Roadmap](Docs/Roadmap.md) · [Asset records](Art/SOURCES.md) · [Save schema](Docs/Train.schema.json)
