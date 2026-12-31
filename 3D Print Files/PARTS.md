# Parts list

For one clock with stand. The links are the parts of the first clock, not advertising; a similar part does it too if the dimensions match.

## Electronics

| Qty | Part | What matters | Source |
|---|---|---|---|
| 1 | LED matrix 16x16, WS2812B, flexible | 160 x 160 mm, 10 mm from LED to LED, 5 V. The recess is 161.2 mm wide | [Amazon](https://www.amazon.de/dp/B0DQSLL8P5) |
| 1 | ESP32 board (NodeMCU, ESP32-WROOM-32) | USB-C, 30 pins, about 53 x 28.5 mm, without soldered pin headers | |
| 1 | USB-C socket with mounting plate | **Choose "4pin black"**, the 2-pin version has no data lines. Plate 20 x 7 x 1.9 mm. Sold in packs of 10 | [AliExpress](https://de.aliexpress.com/item/1005008465152216.html) |
| 2 | Wago 221-413 | 3 wires, for 5 V and ground | |
| 1 | Wago 221-412 | 2 wires, for the data line | |
| 1 | USB power supply, 5 V, at least 3 A, with USB-A output | A finished, certified one. It stays outside the clock. The socket has to be rated for the current too | |
| 1 | Cable USB-A to USB-C, about 1.5 m | 3 A, with data lines. A cable from USB-C to USB-C may give no power with this socket | |
| 1 | Second cable USB-A to USB-C | Is cut up: about 20 cm with the USB-C plug go to the ESP32. Red and black at least 0.14 mm² (AWG 26). A flat plug fits best | |

## Screws and small parts

| Qty | Part | For |
|---|---|---|
| 8 | Screw M3 x 10, pan head | Carrier |
| 4 | Screw M3 x 12, pan head | Lid |
| 2 | Cable tie 2.5 x 100 mm | ESP32 |
| up to 8 | Cable tie 2.5 x 100 mm | Cables, through the holes in the grid of the carrier (up to 3.5 mm wide) |
| 0.5 m each | Wire 0.5 mm², red and black | 5 V and ground |
| 0.5 m | Thin wire 0.14 mm², three colours | Data lines |
| a little | Heat-shrink tubing 2 to 6 mm, electronics solder | Solder joints and unused wires |

The screws cut their own thread into the plastic; no inserts, no nuts.

**Only if needed**
- 1 adhesive pad, 1 mm, not conductive: lifts the ESP32 if its USB plug is thicker than 6 mm
- 1 resistor 330 to 470 Ω in the data line close to the matrix, if the LEDs flicker
- 1 electrolytic capacitor 680 µF, at least 10 V, between 5 V and ground at the matrix, if the clock hangs with all LEDs white when you plug it in ([how to](ASSEMBLY.md#all-leds-stay-white))
- 2 resistors 5.1 kΩ, only if a cable from USB-C to USB-C should work and the socket has none
- 2 screws with a 4 mm shank, head 7 to 8.5 mm wide, and wall plugs, to hang the clock on the wall

## Filament

PETG, about 465 g in all.

| Part | Amount | Time |
|---|---|---|
| Front, light layer (white or natural) | about 20 g | 13.5 h together |
| Front, black, must be opaque | about 175 g | |
| Carrier | about 93 g | 6.5 h |
| Lid | about 123 g | 4.5 h |
| Stand (not needed on the wall) | about 56 g | 1.7 h |

Times for a Prusa CORE One with a 0.4 mm nozzle.

## Tools

3D printer with a bed of at least 184 x 184 mm, soldering iron, multimeter, screwdriver for the M3 screws, wire stripper, side cutter, hot air or a lighter for the heat-shrink tubing
