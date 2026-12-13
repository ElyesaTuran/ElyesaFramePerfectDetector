# Elyesa Frame Perfect Detector

[![Android64 build](https://github.com/ElyesaTuran/ElyesaFramePerfectDetector/actions/workflows/android64.yml/badge.svg)](https://github.com/ElyesaTuran/ElyesaFramePerfectDetector/actions/workflows/android64.yml)

A Geometry Dash / Geode project for analyzing frame-perfect input-window width and converting it to an equivalent FPS value.

## Target
- Geometry Dash Android 2.2091
- Geode 6.1+
- Android ARM64 (Android64)

## Included
- Pause-menu EFPD panel with detector status and 240 Hz reference table
- C++ frame-window analysis core
- Inclusive frame counting and equivalent FPS calculation
- Validation of bounded success windows, conflicting samples, and disjoint ranges
- Canonical replay data model in src/ReplayData.hpp
- Replay adapter interface and registry
- EFPD CSV v1 adapter in src/EfpdCsvAdapter.hpp
- Unified ReplayImporter in src/ReplayImporter.hpp with adapter dispatch and explicit unsupported-format errors
- Standalone math, replay-data, CSV-adapter, and importer-dispatch tests

## EFPD CSV v1 interchange format

The first implemented reader is EFPD's own documented interchange format, not a third-party tool format. Files must use the `.efpd.csv` extension and this exact header:

```csv
frame,player,kind,control,value,pressed,timestamp_us
0,1,button,1,1,1,0
1,1,button,1,0,0,4167
```

- `frame`: zero-based frame index
- `player`: player number, starting at 1
- `kind`: `button`, `analog`, or `unknown`
- `control`: source-specific control identifier
- `value`: numeric input value
- `pressed`: `1`/`true` or `0`/`false`
- `timestamp_us`: timestamp in microseconds, or `-` if absent

Quoted CSV fields are not supported; all fields are plain scalar values.

## Third-party replay integration status

No third-party replay format is claimed as supported yet. Eclipse, XDBot, ToastyReplay, zBot, Silicate, skkBot, GDH, Mega Hack, TASBot, and other tools remain integration targets until a real sample file can be decoded and covered by tests. An adapter must not be marked supported based only on its file extension.

## Important detector limitation

The pause-menu panel is an initial status UI, not yet a live detector. Gameplay input hooks, repeatable state capture, live sample collection, and a result HUD are not implemented yet.

A single successful click or replay cannot reveal the full valid input window. Reliable measurement requires comparable attempts from the same deterministic state at multiple frame offsets, with failures immediately outside the successful range.

## 240 Hz examples

| Window width | Equivalent FPS |
|---:|---:|
| 1 frame | 240 FPS |
| 2 frames | 120 FPS |
| 3 frames | 80 FPS |
| 4 frames | 60 FPS |

Formula: equivalent FPS = refresh rate / window width.

## Run standalone tests

```sh
g++ -std=c++17 -Wall -Wextra -pedantic tests/math_tests.cpp -o fpd_math_tests
./fpd_math_tests
g++ -std=c++17 -Wall -Wextra -pedantic tests/replay_data_tests.cpp -o fpd_replay_tests
./fpd_replay_tests
g++ -std=c++17 -Wall -Wextra -pedantic tests/csv_adapter_tests.cpp -o fpd_csv_tests
./fpd_csv_tests
g++ -std=c++17 -Wall -Wextra -pedantic tests/replay_importer_tests.cpp -o fpd_importer_tests
./fpd_importer_tests
```

## Build

The GitHub Actions workflow in .github/workflows/android64.yml builds an Android64 .geode artifact on pushes to main. A successful workflow run is required before an installable package exists.
