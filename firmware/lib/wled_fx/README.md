# wled_fx

The effects of [WLED](https://github.com/wled/WLED) **v16.1.0** as a plain renderer for the WordClock.
`src/WledFx.h` is the interface, everything else is internal.

## License

Copyright (c) 2016-present Christian Schwinne and individual WLED contributors, among them Harm Aldick,
Blaz Kristan and Damian Schneider. The authors of single effects are named in `src/FX.cpp`.

Licensed under the **EUPL v1.2 or later**, see [LICENSE](LICENSE). The parts that come from
[FastLED](https://github.com/FastLED/FastLED) (`src/src/dependencies/fastled_slim`, the palettes and some
functions in `colors.*` and `util.cpp`) are licensed under the **MIT license**, see
[LICENSE.txt](src/src/dependencies/fastled_slim/LICENSE.txt).

## Origin of the files and changes (2026-12-25)

| File | Change to WLED v16.1.0, folder `wled00` |
|---|---|
| `FXparticleSystem.*`, `palettes.cpp`, `wled_math.cpp`, `prng.h`, `colors.h`, `src/dependencies/fastled_slim/*` | none |
| `FX.cpp` | without "Scrolling Text" and "Copy Segment"; "PS Dancing Shadows" no longer writes in front of its particle array when no particle is free |
| `FX.h` | class `WS2812FX` reduced to a renderer for one segment |
| `FX_fcn.cpp` | class `Segment` only, no transitions between effects, LEDs are always RGB |
| `FX_2Dfcn.cpp` | without `setUpMatrix()` |
| `colors.cpp` | without `loadCustomPalettes()` |
| `util.cpp`, `fcn_declare.h`, `palette_names.cpp` | extracts of `util.cpp`, `fcn_declare.h` and `FX_fcn.cpp` |
| `wled.h`, `WledFx.h`, `WledFx.cpp` | written for the WordClock; `wled.h` contains some constants of WLED |

The effect "Image" is not included either: WLED compiles it only with GIF support. Effects that react to
music use WLED's simulated sound, because the clock has no microphone.
