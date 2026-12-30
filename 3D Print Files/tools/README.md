# Changing the clock

Everything the print files, the pictures and the film were made from. The dimensions and shapes are in [`../source`](../source), the words in
[`../../firmware/plates`](../../firmware/plates) and [`word-fields/`](word-fields).

## What do you want to change?

| Change | How |
|---|---|
| Size, thickness, a holder, a hole | Edit the design in `source/` with 3D Builds, or a part in `step/` with any CAD program (FreeCAD, Fusion, Onshape) |
| Another matrix, socket or ESP32 board | The same; their dimensions are parameters in `matrix.part.txt`, `usb_c.part.txt` and `esp32.part.txt` |
| Other words on a front | `word-fields/adapt.py`, see [below](#other-words). The present 24 fronts are fixed; a changed front becomes a new one |
| The shape of a letter | The line `let b_…` in `front.part.txt` **and** `sichtschicht.part.txt` |
| Print settings | In PrusaSlicer; for all projects at once `prusaslicer.ini` |
| Pictures and film | `film/`, needs [Blender](https://www.blender.org) 5 and ffmpeg |

**3D Builds** is a type of artifact in Claude. Give Claude the folder `source/` and ask to open it as a 3D Builds design. The text files hold
every dimension as a parameter, for example `param skin = 0.4 mm`. In `main.asm.txt`, `sprache` (language, 1 to 8) and `layout` (1 Full Front, 2 Bottom Half
Clock, 3 Office) choose the front. The comments and names in the design are in German.

**STEP files** have the exact shapes but not the parameters, and changes there do not go back into `source/`. The front in `step/` is Bottom Half Clock English;
the bought parts in `clock-complete.step` are simplified.

## Scripts

Python 3 with `pip install -r requirements.txt`. All commands run in this folder.

| Script | Does |
|---|---|
| `word-fields/adapt.py` | Makes a new front from an existing one, with other words |
| `word-fields/add_phrases.py` | Adds phrases to existing fronts from words that are on them already, without a new print |
| `letters.py` | Transfers the word fields of the firmware to `source/` |
| `prusaslicer_project.py export.3mf result.3mf 3 100 front` | Makes a PrusaSlicer project from a 3MF of 3D Builds: walls, infill and, for a front, the pause for the filament change |
| `stl_from_3mf.py` | Writes `stl/` from the projects in `prusaslicer/` |
| `check_fronts.py` | Compares all 24 fronts to print with the word fields of the firmware |

For other parts, leave out `front`: carrier `4 40`, lid `3 20`, stand `3 40`.

### Other words

The letters of the 24 fronts are fixed, because the firmware has to light up the right letters on fronts that are printed already. `firmware/plates/locked.txt`
has a fingerprint of each, and the firmware tests fail if a letter or the order of the plates changes. A front with other words is therefore a new plate with
a number of its own, and the old one keeps working. This is the same for all languages and layouts, English included:

```sh
cd word-fields
python adapt.py en2026 "MAIL=POST"            # shows the new letters and what moved; en2026 = Bottom Half Clock English
python adapt.py en2026 "MAIL=POST" --write    # adds it to the firmware as en2026-2
bash ../../../firmware/test/run.sh accept     # tests every minute of the day, also on the new plate
cd .. && python letters.py en2026-2           # the design in source/ shows the new front in place of en2026: export it for printing
python letters.py                             # and brings the original back
```

- `"OLD=NEW"` replaces a phrase, `"OLD="` removes one, `"=NEW"` adds one; several at once are possible. A plate has at most 25 phrases.
- Plates are called language + `2026` (Bottom Half Clock), `2026full` or `2026office`, for example `de2026full`. An adapted plate can be adapted again.
- The words of the time never move. Of the other words, as few as possible move, and the filler letters stay as well. The same change always gives the same result.
- If the words do not fit, the script says so after about a minute. Take shorter words or remove a phrase.
- Undo `--write` with git as long as nothing is printed.

### A whole new word field

`solve.py` makes a word field from a word list in `vocab.py`, for another language or layout; `finish.py` adds the filler letters and `write_firmware.py`
writes the seven languages to the firmware. They made the present fronts, and they refuse to replace them. Run `add_phrases.py --write` afterwards: it holds the phrases that were added later. `english_full.py` and `english_office.py` hold the
places of the words that were set by hand for these two English fronts (they need the word list `/usr/share/dict/words`).

### Pictures and film

```sh
cd film
blender -b --factory-startup -P still.py -- hero
blender -b --factory-startup -P still.py -- office-english      # or any other name in prusaslicer/fronts
for i in 0 1 2; do blender -b --factory-startup -P film.py -- all $i 3 & done; wait    # about 20 minutes
python cut.py                                                                          # glow, captions, pictures, MP4 and WebP
```

The printed parts come from `stl/`. The bought parts, cables and movements are in `scene.py` and `film.py`, the captions in `captions.py` (font: Helvetica Neue of macOS).

## After a change

1. In 3D Builds, run the checks and the strength tests (`*.test.txt`): pressure on the front, plugging and unplugging the cable, wall hooks.
2. Print a [trial piece](../trial-pieces) first if the holders for the clamps or the socket change.
3. Export again: `source/`, `step/`, `prusaslicer/`, `stl/`, then run `check_fronts.py`.
