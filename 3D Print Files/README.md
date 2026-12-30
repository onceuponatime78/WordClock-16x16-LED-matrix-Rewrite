# WordClock 16x16 Studio: the clock to print

![The clock in its stand](../docs/images/clock.jpg)

<p>
  <img src="../docs/images/photo-front.jpg" width="32%" alt="Photo of the printed clock in its stand, showing IT IS TWENTY TO TWELVE + 4 MINUTES in red">
  <img src="../docs/images/photo-full-front.jpg" width="32%" alt="Photo of the clock with the front Full Front English, showing IT IS TWENTY PAST TWELVE in warm white over a blue effect">
  <img src="../docs/images/photo-office.jpg" width="32%" alt="Photo of the clock with the front Office English, showing IT IS HALF PAST EIGHT + 2 MINUTES and SEND MORE COFFEE">
  <img src="../docs/images/photo-back.jpg" width="32%" alt="Photo of the back with the cable, the holes for the wall and the slots for air">
  <img src="../docs/images/photo-side.jpg" width="32%" alt="Photo of the flat clock from the side">
  <img src="../docs/images/photo-inside.jpg" width="32%" alt="Photo of the wired carrier with the ESP32, the three clamps and the USB-C socket">
</p>

*Photos of the printed clock. Top: Bottom Half Clock, Full Front and Office in English. Below: the back, the side and the inside*

A flat clock, 184 x 184 x 36 mm, with three word fields in eight languages. It is not a copy of the AWSW
case: the parts do not fit the AWSW parts, but the firmware runs on both.

**[Parts list](PARTS.md)** · **[Assembly with video](ASSEMBLY.md)** · **[Firmware](../README.md)** · **[Changing the design](tools/README.md)** · **[Printables](https://www.printables.com/model/1985629)**

- The letters are behind a smooth, light face, stay faint and stand out when they light up
- One USB-C cable for power and for updates
- The front can be changed without soldering
- Stands in its stand or hangs on the wall

> **Status:** built and running with all three fronts in English, and with the carrier, lid and stand from this folder. The fronts in the
> other languages have the same geometry apart from the letters. They are checked in the slicer and against the firmware, not printed.

## Folders

| Folder | Content |
|---|---|
| `source/` | The editable design (3D Builds text format), with dimensions as parameters and the strength tests |
| `step/` | The parts and the whole clock as STEP, for any CAD program |
| `stl/` | The printed parts, in the orientation for the print bed; the front only as Bottom Half Clock English |
| `prusaslicer/` | Projects for PrusaSlicer (Prusa CORE One, 0.4 mm nozzle, PETG) with the settings below; all 24 fronts are in `prusaslicer/fronts/` |
| `trial-pieces/` | Small pieces to try the holders for the clamps and the USB-C socket |
| `tools/` | Scripts and data for word fields, print files, pictures and film, with a [guide to changing the clock](tools/README.md) |

## Print settings

PETG, 0.2 mm layers, no supports.

| Part | Walls | Infill | Filament |
|---|---|---|---|
| Front | 3 | 100 % | light for the first 0.4 mm, then black |
| Carrier (`carrier`) | 4 | 40 % | any |
| Lid (`lid`) | 3 | 20 % | any |
| Stand (`stand`) | 3 | 40 % | any |

**Front:** the projects in `prusaslicer/fronts/` pause for the filament change at 0.6 mm, the first black layer. With the STL files, load
`front-face-light.stl` and `front-mask-dark.stl` together as one object with two parts, so that they keep their
position. Do not put the mask on the bed by itself. Use at least 8 solid bottom layers, otherwise
light shines through the mask.

## Fronts

Each in English, German, Spanish, French, Italian, Dutch, Polish and Swedish. The letters are in [`firmware/plates`](../firmware/plates).

| Front | Idea |
|---|---|
| Bottom Half Clock | The time in the lower half, the day above it: TODAY or TOMORROW with PAPER BIN, BIRTHDAY or TEMPERATURE |
| Full Front | The same words, the time spread over the whole plate |
| Office | Phrases for the office door, like DO NOT DISTURB or COFFEE TIME |

The words of the languages other than English and German have not been checked by native speakers yet. Corrections are welcome.

## Licence

Everything in this folder, the design, the STL files and the PrusaSlicer projects, is licensed under
[CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) (Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International),
see [LICENSE](LICENSE). You may print, share and change it if you name the source (onceuponatime78, on [Printables](https://www.printables.com/model/1985629) Oceans78, with a link to this repository)
and say what you changed, but not use it commercially. Share changed versions under the same licence.

The rest of the repository, including the firmware, has its own licence, see the [main README](../README.md#origin-and-licence).
