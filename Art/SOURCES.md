# Source art

Poly Haven publishes these assets under [CC0](https://polyhaven.com/license). The source files are unchanged apart from the local sky filename. Scripts/assets.sh downloads them from the official CDN and checks the recorded SHA-256 digests.

| Author page | Files | Use |
| --- | --- | --- |
| [Kloppenheim 06 Pure Sky](https://polyhaven.com/a/kloppenheim_06_puresky) | sky.hdr (2k) | Mac sky and reflections |
| [Gravel Floor 02](https://polyhaven.com/a/gravel_floor_02) | gravel_floor_02_* | Ballast |
| [Concrete Floor 02](https://polyhaven.com/a/concrete_floor_02) | concrete_floor_02_* | Platform and concrete |
| [Fir Tree 01](https://polyhaven.com/a/fir_tree_01) | fir_tree_01_twig_* | Foliage diffuse and alpha |
| [Grass Path 2](https://polyhaven.com/a/grass_path_2) | grass_path_2_* | Ground |

Textures are 1k JPEG color, tangent normals (DirectX for Unreal, OpenGL for Mac) and roughness. All rail vehicles, buildings, track and landscape geometry are original procedural work. [Tokyo Station reference photo](https://commons.wikimedia.org/wiki/File:Shinkansen_E5_at_Tokyo_Station_2025-03-13.jpg) was used for visual review only and is excluded from the game and repository.

The original Aobane test sign and Midori Line signs for Aobane and Hinode use macOS system text drawing. Run Scripts/Sign.swift with Swift on macOS, passing Aobane, Midori or Hinode as the first argument to regenerate that PNG. No font files are bundled.

Art/Fleet contains original thumbnails made with the DreamRail Mac renderer. [Model reference photographs](../Docs/Fleet.md) were used for visual comparison only. No reference photographs, operator logos or third-party train models are distributed.

The expanded gallery uses the same original geometry and capture pipeline. The [fleet guide](../Docs/Fleet.md) links to design and photography references. The 35 additions use no downloaded train meshes, liveries, operator logos or sounds. Reference photographs are excluded from the app.

The Japan map uses Natural Earth [1:10m country boundaries](https://naturalearth.s3.amazonaws.com/10m_cultural/ne_10m_admin_0_countries.zip) and [shaded relief](https://naturalearth.s3.amazonaws.com/10m_raster/SR_HR.zip). Both datasets are [public domain](https://www.naturalearthdata.com/about/terms-of-use/). Web/coast.js contains reduced coastline rings and Art/Japan.jpg contains a georeferenced crop. [Rebuild instructions and operator references](../Docs/Japan.md) accompany the campaign.

The offline survey grid in Web/elevation.js was derived from [Terrain Tiles on AWS](https://registry.opendata.aws/terrain-tiles/) using Scripts/elevation.py. [Mapzen terrain attribution](https://github.com/tilezen/joerd/blob/master/docs/attribution.md) follows.

Mapzen. Global ETOPO1 terrain data U.S. National Oceanic and Atmospheric Administration. Global GMTED2010 and SRTM terrain data courtesy of the U.S. Geological Survey.

DreamRail quantizes the heights, groups sea samples and estimates structure types for gameplay. Mapzen and the source agencies have no role in those estimates.
