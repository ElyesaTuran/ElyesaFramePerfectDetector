# Elyesa Frame Perfect Detector

[![Android64 build](https://github.com/ElyesaTuran/ElyesaFramePerfectDetector/actions/workflows/android64.yml/badge.svg)](https://github.com/ElyesaTuran/ElyesaFramePerfectDetector/actions/workflows/android64.yml)

A Geometry Dash / Geode project for analyzing frame-perfect input-window width and converting it to an equivalent FPS value.

## Target
- Geometry Dash Android 2.2091
- Geode 6.1+
- Android ARM64 (Android64)

## Included
- Geode project scaffold and pause-menu entry button
- C++ frame-window analysis core
- Inclusive frame counting and equivalent FPS calculation
- Validation of bounded success windows, conflicting samples, and disjoint ranges
- Canonical replay data model in src/ReplayData.hpp
- Replay adapter interface and registry for format-specific decoders
- Standalone math and replay-data tests

## Replay integration status

The canonical replay model normalizes input events into zero-based frame positions, optional timestamps, player/control identifiers, input values, and press/release state. Format-specific adapters are designed to decode external recordings into this model.

No third-party replay format is claimed as supported yet. Eclipse, XDBot, ToastyReplay, zBot, Silicate, skkBot, GDH, Mega Hack, TASBot, and other tools remain integration targets until a real sample file can be decoded and covered by tests. An adapter must not be marked supported based only on its file extension.

## Important detector limitation

This is not yet a finished live detector. The current Geode entry point adds a pause-menu button, but it does not hook gameplay inputs, repeat the same game state at different offsets, collect live samples, or show analysis results.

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

g++ -std=c++17 -Wall -Wextra -pedantic tests/math_tests.cpp -o fpd_math_tests
./fpd_math_tests
g++ -std=c++17 -Wall -Wextra -pedantic tests/replay_data_tests.cpp -o fpd_replay_tests
./fpd_replay_tests

## Build

The GitHub Actions workflow in .github/workflows/android64.yml builds an Android64 .geode artifact on pushes to main. A successful workflow run is required before an installable package exists.
