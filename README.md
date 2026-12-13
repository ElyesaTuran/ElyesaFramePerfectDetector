# Elyesa Frame Perfect Detector

[![Android64 build](https://github.com/ElyesaTuran/ElyesaFramePerfectDetector/actions/workflows/android64.yml/badge.svg)](https://github.com/ElyesaTuran/ElyesaFramePerfectDetector/actions/workflows/android64.yml)

A Geometry Dash / Geode project for analyzing frame-perfect input-window width
and converting it to an equivalent FPS value.

## Target
- Geometry Dash Android 2.2091
- Geode 6.0+
- Android ARM64 (Android64)

## Included
- Geode project scaffold
- C++ frame-window analysis core
- Inclusive frame counting
- Validation that the first and last successful offsets are bounded by tested failures
- Detection of conflicting samples and disjoint success windows
- Equivalent FPS calculation
- Standalone tests

## Important status note
This is **not yet a finished live detector**. The Geode entry point currently only
logs that the analysis core loaded. It does not hook gameplay inputs, repeat the
same game state at different offsets, collect live samples, or show an in-game HUD.

A single successful click cannot reveal the full valid input window. Reliable
measurement requires testing the same action from the same deterministic state at
multiple frame offsets, with failures immediately outside the successful range.

## 240 Hz examples

| Window width | Equivalent FPS |
|---:|---:|
| 1 frame | 240 FPS |
| 2 frames | 120 FPS |
| 3 frames | 80 FPS |
| 4 frames | 60 FPS |

Formula: equivalent FPS = refresh rate / window width.

## Test the math core
```bash
g++ -std=c++17 -Wall -Wextra -pedantic tests/math_tests.cpp -o fpd_tests
./fpd_tests
```

## Build
The GitHub Actions workflow in `.github/workflows/android64.yml` is intended
to build an Android64 `.geode` artifact on pushes to `main`. A successful
workflow run is required before an installable package exists.
