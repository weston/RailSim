# DreamRail for browsers

![D51 on the test track in Chrome](Captures/WebSteam.jpg)

## Playing

[Play DreamRail on GitHub Pages](https://weston.github.io/RailSim/). The first visit downloads the game and assets. Progress is stored in the browser you use to play. The hosted game starts with a separate company from the local and offline editions.

Open a packaged **DreamRail.html** in a desktop browser to play directly from disk. The single file contains the simulation, scenery, textures, train gallery and renderer. No account or network connection is needed. You can also run the web launcher in a source checkout. Both editions require JavaScript, WebAssembly and ES modules. The 3D railway also needs hardware-accelerated WebGL 2.

**Japan** opens the [national campaign](Japan.md). Select two neighboring station hubs, compare directional demand, choose a train, then build a service. Use **Plan a loop around Osaka** for a three-city example. Use **Company** to find active services and **Goals** to see the victory conditions. Choose **Build railway** for a custom route and **Find journey** to trace transfers. Each campaign leg streams its full game distance in 3D. Choose **Platform → Board** to approach on foot, or **Ride** to join in motion. Use **Auto → Time** to fast-forward. Choose **Map** to resume management.

**Test track** is free. Select a train, choose **Try train**, then **Board**. The walk takes several seconds. Choose **Drive** and hold **Power**, or choose **Auto** to leave the driving to the crew. To try another train, choose **Return** at the bottom of the screen. The test line is 1.28 km long. Some of the fastest trains cannot reach their top speed before braking.

**Midori** starts with ¥185,000. Buy the line, choose a model and select **Use train**. Confirm **Start service** to pay for the train. Each additional service includes a second or third track. The departure crew boards passengers or loads freight and collects payment at the next stop. Select a town name to see it from above. Select it again to return. The number to the right of each train's load shows its operating profit so far. Use **12×** to follow a full journey quickly.

While you ride a company train, **Drive** takes control and **Auto** hands it back. The driver handles station stops. When you choose **Midori** or **Test track** the crew continues operating your services. The company clock pauses when the browser hides the game tab.

| Action | Browser control |
| --- | --- |
| Open the picker | Choose train, M or C at the platform |
| Browse families and trains | Page Up or Page Down, arrows and Enter |
| Confirm a preview or cancel | Enter or Escape |
| Board or stand | E |
| Walk and look | WASD and drag on the scene |
| Driver, seat, chase, trackside, walk | 1 through 5 |
| Change decks on a 100, E4 or 285 | Repeat 2 |
| Power, brake, horn | Hold ↑, ↓ or H |
| Switch driver | A outside walking mode |
| Return to the test station | R on the test track |
| Switch between company and test track | B |
| Buy line, start service or book a replacement | Enter at the company |
| Ride or drive the selected service | R or D at the company |
| Inspect either town | Q or E at the company |
| Pause or choose 1×, 4× or 12× | Space or 1 through 3 at the company |
| Lower or raise ticket price | Minus or equals at the company |

Drag up to look up and down to look down. In **Outside**, dragging up brings the camera down toward train height, keeping the train in view. To reverse vertical movement, select **Settings → When I drag up → Look down**. The browser remembers this choice for mouse and touch independently of your company save.

Tap the speaker to mute audio. The settings button switches between **High detail** and **Light**. Light mode caps resolution and disables dynamic shadows. The small-screen controls support tapping, holding and dragging. Free walking needs a keyboard or controller. Testing has covered desktop Chrome and Playwright WebKit at desktop and phone-sized viewports. Physical phones, tablets, controllers, Edge and the Safari application have not been verified.

### Saves

The national campaign saves to `DreamRail.Japan.v1` every three seconds, after orders and when you leave. Midori uses local storage under `DreamRail.Midori.company-v2`. Progress saves every five seconds, after purchases and on leaving the page. A failed read or a conflicting save in a different tab disables writes for the session. Moving a standalone file, switching browser profiles, opening a different address or clearing site data can give you a separate or empty company. Use the same local server address for repeat play if your browser limits storage for local files. The native and web players have independent saves.

## Build and test

The [Publish DreamRail workflow](../.github/workflows/pages.yml) builds and deploys the contents of `BuildLocal/Web` to GitHub Pages when the browser code, simulation, artwork, web build script or workflow changes on `main`. To republish the current version, run **Publish DreamRail** from the repository's Actions tab on `main`.

Run from the repository root in Bash on a Mac with Git, Python 3 and curl. The build script fetches Emscripten SDK 4.0.23 into `BuildLocal/emsdk` and uses its Node.js installation. The npm lockfile pins Three.js 0.180.0, esbuild 0.25.11 and playwright-core 1.56.1. First build and WebKit test need network access. All other assets are in Git. No changes to shell startup files are needed.

| Command | Result |
| --- | --- |
| `Scripts/web.sh run` | Builds as needed, starts a loopback-only server and opens the default browser |
| `Scripts/web.sh serve` | Same server at [127.0.0.1:8787](http://127.0.0.1:8787/) without opening a window |
| `Scripts/web.sh build` | Rebuilds the static distribution in `BuildLocal/Web` |
| `Scripts/web.sh package` | Creates a single portable `BuildLocal/DreamRail.html` |
| `Scripts/web.sh test` | Runs the Japan campaign, Midori, driving, rendering and save tests in installed Google Chrome |
| `BROWSER=webkit Scripts/web.sh test` | Downloads Playwright WebKit locally and runs the same tests |
| `Scripts/web.sh test-offline` | Surveys a custom line, joins a national service and drives a D51 offline in both engines |
| `Scripts/test.sh` | Runs the shared simulation tests with a C++20 compiler |

The server edition uses relative URLs and can be served from a subdirectory. Copy the contents of `BuildLocal/Web` to a static host that serves `.wasm` as `application/wasm` and `.mjs` as JavaScript. Use the standalone edition for direct file access. Keep the included Three.js MIT license and [art credits](../Art/SOURCES.md) with the game. The offline edition embeds both notices.

![Returning to Aobane in Chrome](Captures/WebCab.jpg)
