"""Bake Japan's railway alignments for the kid mode map. Run at repository root.

Inputs are MLIT National Land Numerical Information N02, CC BY 4.0. See Art/SOURCES.md.
The map merges stations at the same hub. These paths never change track geometry
or game distances, and have no effect on previously purchased lines.
"""

import collections
import hashlib
import heapq
import json
import math
import subprocess
import zipfile
from pathlib import Path

from shapely.geometry import LineString

cache = Path("BuildLocal/rail-gis")
cache.mkdir(parents=True, exist_ok=True)
base = "https://nlftp.mlit.go.jp/ksj/gml/data/"


def source(name, link, digest):
    path = cache / name
    if not path.exists():
        subprocess.run(["curl", "-fsSL", "--retry", "3", base + link, "-o", str(path)], check=True)
    if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f"Check {path} against official release before using")
    return zipfile.ZipFile(path)


# Each line uses only the corresponding railways, even if a different service
# covers the same endpoints more directly.
lines = [
    "東海道新幹線",
    "東海道線",
    "東北線",
    "総武線",
    "東北線 中央線",
    "東海道線",
    "総武線 成田線",
    "高崎線",
    "東北新幹線",
    "東北新幹線",
    "田沢湖線 奥羽線",
    "東北新幹線 奥羽線",
    "奥羽線 北海道新幹線 函館線",
    "函館線 室蘭線 千歳線",
    "函館線",
    "宗谷線",
    "函館線 千歳線 石勝線 根室線",
    "上越新幹線",
    "北陸新幹線",
    "北陸新幹線",
    "北陸新幹線",
    "北陸新幹線",
    "北陸線 湖西線 東海道線",
    "中央線 篠ノ井線",
    "篠ノ井線 信越線",
    "中央線 篠ノ井線",
    "東海道線",
    "東海道新幹線",
    "東海道線",
    "大阪環状線 関西線",
    "奈良線 関西線",
    "大阪環状線 阪和線",
    "東海道線",
    "山陽線",
    "山陽新幹線",
    "山陽線 鹿児島線",
    "鹿児島線",
    "九州新幹線",
    "九州新幹線",
    "鹿児島線 長崎線 佐世保線 西九州新幹線",
    "日豊線",
    "宇野線 本四備讃線 予讃線",
    "予讃線",
    "予讃線 土讃線",
    "山陽線 伯備線 山陰線",
    "山陰線",
    "東海道線 山陽線 智頭線 因美線",
    "東海道新幹線",
    "山陽新幹線",
    "山陽新幹線",
    "根室線 釧網線",
]


def distance(a, b):
    return math.hypot((a[0] - b[0]) * 90.0, (a[1] - b[1]) * 111.0)


def alignment(sections, corridor, a, b):
    graph = collections.defaultdict(list)
    for line in corridor.split():
        for points in sections[line]:
            length = sum(distance(x, y) for x, y in zip(points, points[1:]))
            graph[points[0]].append((points[-1], length, points, line))
            graph[points[-1]].append((points[0], length, points[::-1], line))
    start, end = (min(graph, key=lambda x: distance(x, pt)) for pt in (a, b))
    # Different station platforms do not always meet at a common GIS vertex.
    buckets = collections.defaultdict(list)
    for p in graph:
        u, v = int(p[0] * 100), int(p[1] * 100)
        for i in range(u - 1, u + 2):
            for j in range(v - 1, v + 2):
                for q in buckets[i, j]:
                    length = distance(p, q)
                    if length > 0.55:
                        continue
                    penalty = length * 2 + 0.4
                    graph[p].append((q, penalty, [p, q], "transfer"))
                    graph[q].append((p, penalty, [q, p], "transfer"))
        buckets[u, v].append(p)
    queue = [(0, start)]
    best = {start: 0}
    prev = {}
    while queue:
        cost, node = heapq.heappop(queue)
        if node == end:
            break
        if cost != best[node]:
            continue
        for other, weight, points, line in graph[node]:
            new = cost + weight
            if best.get(other, math.inf) <= new:
                continue
            prev[other] = points, line
            best[other] = new
            heapq.heappush(queue, (new, other))
    if end not in prev:
        near = min(best, key=lambda p: distance(p, end))
        raise ValueError(f"Disconnected at {near}, {distance(near, end):.2f}km from {end}")
    node, path = end, [end]
    while node != start:
        points, line = prev[node]
        path.extend(reversed(points[:-1]))
        node = points[0]
    path.reverse()
    return path


def main():
    with source(
        "rail.zip",
        "N02/N02-24/N02-24_GML.zip",
        "504eefd4411cd0fd3ad9a50f35da2f5da07949d5144ded7630df0972f8deaac7",
    ) as data:
        rails = json.loads(data.read("UTF-8/N02-24_RailroadSection.geojson"))["features"]
        stations = json.loads(data.read("UTF-8/N02-24_Station.geojson"))["features"]
    code = """
    import {routes,cities} from './Web/routes.js';
    import {stationNames} from './Web/wayfinding.js';
    console.log(JSON.stringify([cities,routes,stationNames]));
    """
    cities, routes, names = json.loads(subprocess.check_output(["node", "--input-type=module", "-e", code]))
    assert len(lines) == len(routes)
    sections = collections.defaultdict(list)
    for section in rails:
        tag = section["properties"]["N02_003"]
        sections[tag].append([tuple(p) for p in section["geometry"]["coordinates"]])
    hubs = {}
    for city, pos in cities.items():
        name = {"Kagoshima": "鹿児島中央", "Narita": "成田空港"}.get(city, names[city])
        choices = [
            x
            for x in stations
            if x["properties"]["N02_005"] == name and "旅客鉄道" in x["properties"]["N02_004"]
        ]
        candidates = [
            LineString(x["geometry"]["coordinates"]).interpolate(0.5, normalized=True).coords[0]
            for x in choices
        ]
        p = min(candidates, key=lambda p: distance(p, pos))
        hubs[city] = tuple(round(v, 5) for v in p)
    output = []
    for route in routes:
        rid = route["id"]
        a, b = hubs[route["a"]], hubs[route["b"]]
        try:
            path = alignment(sections, lines[rid], a, b)
            # Osaka and Shin-Osaka are one game hub. Join the actual stations
            # via the Tokaido Main Line without rerouting the express leg.
            if rid == 0:
                path += alignment(sections, "東海道線", path[-1], b)
            if rid == 48:
                path = alignment(sections, "東海道線", a, path[0]) + path
        except ValueError as exc:
            print(rid, route["name"], str(exc))
            continue
        length = sum(distance(x, y) for x, y in zip(path, path[1:]))
        print(
            rid,
            route["name"],
            round(length, 1),
            route["km"],
            "connectors",
            round(distance(a, path[0]), 2),
            round(distance(b, path[-1]), 2),
        )
        path = list(LineString([a, *path, b]).simplify(0.00034, preserve_topology=False).coords)
        output.append(path)
    if len(output) != len(routes):
        raise ValueError("Check missing alignments")
    with open("Web/alignments.js", "w") as f:
        f.write("// Adapted from MLIT N02-24, CC BY 4.0. See Art/SOURCES.md and Scripts/railway_paths.py.\n")
        f.write("export const hubs = " + json.dumps(hubs, separators=(",", ":")) + ";\n")
        f.write("export const alignments = [\n")
        for p in output:
            f.write("  " + json.dumps(p, separators=(",", ":")) + ",\n")
        f.write("];\n")


if __name__ == "__main__":
    main()
