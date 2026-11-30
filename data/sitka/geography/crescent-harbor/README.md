# Crescent Harbor Float 2

From shore, hold Volume Up and touch the left side of the pad to travel to the Crescent Harbor gangway. Pad up walks toward the finger floats. Pad down walks back to shore. Select takes the net bundle, signs it over alongside berth 2-4, delivers tags alongside berth 2-10 and files the receipt at the gangway. Filing pays 60 credits once, up to the existing purse cap. The same travel chord returns to the practice bay. Volume Up and pad right still opens the NOAA/USGS survey from the bay.

On the Crescent float, touch the right edge of the pad to look around from deck height. Touch the left edge for the overhead view. Pad up and down walk the same measured route in either view. Select still handles the delivery and the marked cast.

The centerline is 124.498 m each way. Its points are in metres relative to UTM 480000 E, 6322900 N (EPSG:32608). The gangway is municipal Docks feature 31. The connected main float and fingers are feature 38. The walker's handoffs are on the deck alongside the two moorings. The moorings themselves are the city's Slip Points features 2534 (2-4) and 2540 (2-10). All segments and their 0.30 m buffer fit inside the union of the municipal footprint polygons. The other floats appear in the harbor view. The current walking route serves Float 2.

## Geometry and provenance

The City and Borough of Sitka Harbor Department publishes the Crescent Harbor Map. Its Docks and Slip Points layers supplied the plan positions. The archived JSON holds seven exterior dock rings rounded to the nearest millimetre, nine slip points, the source queries and SHA-256 digests of their full ArcGIS responses. The source service supplied EPSG:32608 through its `outSR` parameter. The city data item was last modified in September 2024. [Municipal map](https://www.arcgis.com/home/item.html?id=0498ca4122b04d0bb9907566cbc0a1c7) · [City GIS data service](https://services7.arcgis.com/EozEvrS4g3SEhtG3/arcgis/rest/services/Harbor_Data/FeatureServer) · [Acquisition record](municipal-docks.json)

Run `python3 scripts/sitka/build_crescent_deck.py` with Shapely 2.1 to reproduce the checked-in 94,214-byte mesh from the archived footprint. The APK build verifies the source SHA-256 and fits the gangway to the bank in the staged scene. Municipal feature 31 rises 2.05 m from Float 2 to the shoreward end. Along the adjoining chart-land boundary, 266 vertical faces (530 triangles) connect the archived elevated land edge to the authored water surface. These sides are visual closure in the game’s vertical frame. They do not supply cliff survey or sounding data. The native module validates the staged scene CRC. The seven features yield 2,536 triangles including float skirts. Nine authored boats occupy mapped slips on Floats 2 and 3. Their hulls face along the adjacent dock edges, with space for their beams and mooring lines to the float. The dinghy, skiffs, pilothouse boats and trawler use the player boat meshes. The vessel assignments and paint, deck height, trim, water surface and delivery are authored for play. Geographic boating, additional casts and tide-dependent depths remain open.

The V7 journal stores progress, position along the deck and the current location. V5 and V6 journals import into the same slot. The native geographic EGL test walks both directions, renders both eyes, reopens midway, and retries a failed settlement save.

## Fishing from Float 2

A blue mark between the two delivery stops identifies the mapped cast. Select there to cast, select again on the bite and hold to reel. Releasing the button eases tension. Volume Up cancels. Landed catches use the normal journal, inventory and sale price at the practice harbor office. A paid delivery points the walker back to the mark. The cast is also available during the delivery.

The float lands on one NOAA sounding at 57.0501578° N, 135.3286259° W, 3.9 m below mean lower low water. Its projected position is 480063.584 E, 6323017.253 N. The adjoining NOAA depth area spans 3.6–5.4 m. The game uses the sounding for this specific cast. It never extends the measurement to neighboring cells or adds it to the independent USGS terrain elevations. The chart cell credits a January 2011 source. The fish mix and bites are the game's simulation. Neither dock access rights nor real-world fishing permission or safety are established by these map features.

The host controller replay cancels one cast, casts again, waits for a fresh press on the bite, reels, recovers a failed write and reopens the caught fish in the shared creel. It then leaves the float, walks to the practice office and sells the fish through the harbor menu. [NOAA sounding and chart-cell receipt](float2-sounding.json)

## Lincoln Street buildings

From the gangway or Float 2, look inland to see nine mapped buildings, the
nearest about 48 m from the gangway. The exteriors use the individual source
outlines and tagged heights. They are scenery along the Crescent walking route.
Roof shapes, colors, windows and exposed concrete foundations are game art.

The retained OpenStreetMap ways are closed single-ring polygons with an
explicit metre height. The GeoJSON records each way ID, version, timestamp,
original coordinates, extraction URL and SHA-256 of the downloaded response.
Each building also overlaps a corresponding FEMA/ORNL USA Structures
footprint by at least 50% intersection-over-union in this sample. That check
corroborates its location and does not supply a facade, height or local name.
[Map extract](crescent-buildings.geojson) · [OpenStreetMap copyright](https://www.openstreetmap.org/copyright) · [USA Structures footprint layer](https://services2.arcgis.com/FiaPA4ga0iQKduv3/arcgis/rest/services/USA_Structures_View/FeatureServer/0)

Run `python3 scripts/sitka/build_crescent_buildings.py` with GDAL's Python
bindings to regenerate the separate building database. The exporter intersects
the projected outlines with every covered triangle in the packaged NOAA/3DEP
tile r02-c02. Skirts extend from the lowest ground to a level slab touching
the highest ground. The package reads the resulting 2,483-byte layer once
when assembling the Crescent scene. The layer and its editable GeoJSON are
available under ODbL 1.0. The existing municipal dock layer and source terrain
remain separate downloads. [Database and reuse notice](BUILDING-DATA-NOTICE.txt)
