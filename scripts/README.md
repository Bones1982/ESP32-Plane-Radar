# Development scripts

Normal builds use checked-in data and do not run these generators.

- `run_host_tests.py`: host C++ checks; no Python third-party modules required.
- `build_hub_terrain.py`: requests, numpy, Pillow; downloads public Terrarium tiles into a sibling terrain-tiles cache and generates 2-km grids for configured airport centers.
- `build_hub_water.py`: Pillow, shapely; expects sibling `natural-earth-ocean.geojson`, `natural-earth-lakes.geojson`, `natural-earth-lakes-na.geojson`, `natural-earth-rivers.geojson`. Obtain the corresponding Natural Earth 10m datasets. Generates fixed-50-NM map spans.
- `build_large_airports.py`: original upstream runway-data generator.
- `export_upstream_diff.py`: creates a text comparison against the preserved original commit, excluding generated local build folders and reserved assets.
- `package_source.py`: allowlisted source/document export; never package flash/NVS dumps.

See docs/UPSTREAM.md for data attribution. Network access is only needed when deliberately regenerating external datasets/dependencies.

- `build_airline_splashes.py`: CairoSVG and Pillow (plus a native Cairo installation); renders checked-in airline SVGs to compiled startup spans. Normal builds use the generated header and do not need Cairo.
