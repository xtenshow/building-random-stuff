# FakeFPS (SA-MP / SAMPFUNCS)

FakeFPS is a SAMPFUNCS plugin for **SAMPFUNCS 5.4.1-final rel.21 / SA-MP 0.3.7-R1**.

It does not draw its own counter. It writes the float read by SAMPFUNCS' existing FPS getter, so the existing `fps` console command and the built-in indicator remain responsible for visibility, placement, font, shadow, and color.

## Console commands

Open the SAMPFUNCS console and enter:

- `fakefps 1020` — hold the displayed value at exactly 1020.
- `fakefps 1020 1500` — choose an integer from 1020 through 1500, inclusive, and change it every 250 ms. There is no arbitrary 10,000-FPS cap; the maximum exact whole-number value is 16,777,216 because the built-in counter stores its value as a 32-bit float.
- `fakefps off` — stop forcing the value and allow the live value to return.

Continue using the original `fps` command to toggle the original indicator.

## Installation

Copy `FakeFPS.sf` into the `SAMPFUNCS` folder inside your GTA San Andreas game directory (for example, `GTA San Andreas\\SAMPFUNCS\\FakeFPS.sf`). Do not place it next to `gta_sa.exe`; this is an SF plugin, not a regular ASI plugin. Keep `SAMPFUNCS.asi` in the game root as usual.

## Compatibility and safety

The plugin checks the bytes of the FPS getter before writing. If the SAMPFUNCS module does not match the analyzed layout, it refuses to modify memory. The initial target is specifically SAMPFUNCS 5.4.1-final rel.21 (SA-MP 0.3.7-R1), not other builds.

This project is not yet runtime-tested in a live GTA:SA/SA-MP process. A successful CI build only confirms that the binary compiles; in-game behavior still needs to be tested.

## Build

GitHub Actions checks out the public SAMPFUNCS SDK and builds a Win32 (x86) ASI using MSVC. The resulting `FakeFPS.sf` is published as a workflow artifact.
