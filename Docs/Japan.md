# Railways of Japan

[Play DreamRail](https://weston.github.io/RailSim/) · [Build and controls](Web.md)

You own an N700S on the Tokaido Shinkansen between Tokyo and Osaka. The crew is already selling tickets. You have ¥164 million and eight units of rail to expand.

**Unite Japan** by reaching the three stars at Sapporo, Matsuyama and Kagoshima, carrying 100,000 passengers and delivering 5,000 tonnes. Open **Goals** to check progress and see one-time rewards. The game records your victory day and pauses when you win. Press **1×** to keep playing. There is no time limit.

![Campaign overview in Chrome](Captures/Japan.jpg)

## Choosing a line

1. Select a city on the map. You can drag the map, zoom with the mouse wheel or use the three buttons on the right. Choose a neighboring city on the map or a destination card. The white dashed routes are available from your network. **All lines** also shows future routes.
2. Compare the two directions. The people icon shows expected passengers per day and the crate shows tonnes per day. **Show demand** colors corridors by average daily traffic, counting one tonne as three passengers for the map. On a computer, hover over a line to see the figures. Open lines show the actual waiting queues as well.
3. Check the track price, then **Change train**. Compare the estimated operating profit, trip cost and load. The order total includes the train, any longer platforms and the cost of track. Choose **Build & run** when you can afford both the money and rail.
4. New lines attract residents at both ends. Customers arriving by rail create demand for onward trips. A growing interchange can make a previously quiet branch worthwhile. Each week one market gets a 40% demand boost. Check **Company** to see which market is busy.
5. Use **4×** or **12×** to run faster. The company earns money on arrival, after the driver, energy and maintenance costs. You earn one unit of rail per day, plus one for every 1,800 tonnes delivered. You can also buy three units for ¥48 million. If cash is negative at day end, a recovery grant preserves the company.

## Three ways to start

| First move | What to weigh |
| --- | --- |
| Tokyo to Chiba | The EF210 can carry freight. Deliveries earn extra rail and help towards the tonnage goal. You may want a second passenger train for commuters. |
| Tokyo to Omiya | A short, busy run rewards acceleration and capacity. This line also gives access to the north. |
| Plan a loop around Osaka | Open Kyoto–Osaka, Osaka–Nara and Kyoto–Nara. A C57 fits the short platforms. On its line, choose either circuit under **Service pattern**. |

![A running loop in Chrome](Captures/Kansai.jpg)

Shuttles serve both directions. A loop calls at each station and boards from the queue in its direction. Loop trips earn a 30% premium, but the train spends longer away from its home station. Other trains keep their schedules and share those queues. You can change back to **Back & forth**. A schedule change returns the uncompleted load to its departure queue without earning revenue. All tracks must be open, compatible and long enough. Use **Extend platforms** to accommodate a longer train.

Use **Company** to manage any owned service. Raise ticket prices to earn more per rider or lower them to attract more riders. The next departure uses the new ticket price. Each corridor can host two trains. A trade-in credits 65% of the old model's purchase price. The current trip completes before the new train starts. Return a loop to a shuttle before exchanging the train.

## Driving a delivery

Select an operating line and choose **Ride**, **Crew seat** or **Drive**. The selected train carries its booked load on a shared 1.28 km 3D track. This is a condensed driving section using the existing scenery and station signs. The HUD shows the national destination. **Power** starts the train, **Brake** slows it down and **Auto** hands it to the crew. Stop at the end to settle this delivery once. **Map** returns to management. Leaving early resumes the original scheduled leg. Other national services continue at 1× during the drive.

The map, model chooser and campaign work in the browser and offline file. **Midori** opens the separate Aobane–Hinode company. **Test track** still lets you try every train for free. The national campaign has its own browser save. It pauses while the tab is hidden, while comparing models and while visiting Midori or the test track.

## Coverage and references

The game includes 50 selectable corridors and 42 hubs across the four main islands. A corridor can represent a section, a through service or a linked journey. Tokyo–Osaka is treated as one end-to-end service. Shorter corridors can share parts of its alignment. City hubs consolidate nearby stations such as Osaka and Shin-Osaka. Only the endpoints count as connected. The map follows simplified waypoints and offers a selection of real links. Train assignments, market demand, freight eligibility, costs, platform lengths, speeds and timings are game rules. They do not represent a live timetable or a financial model of the operators.

Line and service references include [JR Central's network guide](https://global.jr-central.co.jp/en/company/data-book/_pdf/2025.pdf), [JR East's routes](https://www.jreast.co.jp/e/routemaps/shinkansen.html) and [eastern network map](https://www.jreast.co.jp/e/downloads/pdf/multi_pass_e.pdf), [JR West's network](https://www.westjr.co.jp/global/en/ir/library/fact-sheets/2026/pdf/fact2026.pdf), [JR Hokkaido's area map](https://www3.jrhokkaido.co.jp/webunkou/pdf/areamap_en.pdf), [JR Shikoku](https://www.jr-shikoku.co.jp/global/pdf_numbering/map.pdf) and [JR Kyushu](https://www.jrkyushu.co.jp/english/pdf/jrkyushu_routemap_en.pdf). The game distributes original line data and drawings. See [art credits](../Art/SOURCES.md) for geographic data.

## Maintenance

The route array in [routes.js](../Web/routes.js) and fleet enum are save IDs. Append entries or write a migration before changing their order. [network.js](../Web/network.js) advances 120 fixed steps per day. [patterns.js](../Web/patterns.js) checks simple circuits. The canvas and dashboard only read simulation state and issue commands. Local storage key `DreamRail.Japan.v1` holds cash in thousands of yen, stock, the clock, both directional queues, pending exchanges, trip manifests, settlement growth, rewards and victory. The simulation checks connectivity, capacity, platform fit and circuits on load. An unreadable save or a write from another tab disables autosave for that session.

Run `Scripts/web.sh test` and `BROWSER=webkit Scripts/web.sh test` for both browser suites. [Campaign tests](../Web/campaign-test.mjs) use the built WebAssembly catalogue. They cover invalid purchases, fares, queues, both directions of a loop, rolling stock changes, round trips through saves, two paths to victory and a 100-train network. `Scripts/web.sh test-offline` checks the packaged game with network requests blocked.

The coast and relief assets are checked in. To rebuild them on macOS from the project root, use the following commands. The relief crop covers 128–148° E and 30–46° N at 60 samples per degree.

```sh
mkdir -p BuildLocal
curl -fL https://naturalearth.s3.amazonaws.com/10m_cultural/ne_10m_admin_0_countries.zip -o BuildLocal/countries.zip
curl -fL https://naturalearth.s3.amazonaws.com/10m_raster/SR_HR.zip -o BuildLocal/shaded.zip
python3 -m venv BuildLocal/geo
BuildLocal/geo/bin/python -m pip install pyshp==2.3.1
BuildLocal/geo/bin/python Scripts/japan_coast.py
unzip -p BuildLocal/shaded.zip SR_HR.tif > BuildLocal/shade.tif
sips --cropToHeightWidth 960 1200 --cropOffset 2640 18480 -s format jpeg -s formatOptions best BuildLocal/shade.tif --out Art/Japan.jpg
```
