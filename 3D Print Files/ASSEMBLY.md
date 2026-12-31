# Assembly

[![The parts go together step by step](../docs/images/assembly.webp)](../docs/assembly.mp4)

[Watch as a video (MP4)](../docs/assembly.mp4) · [Parts list](PARTS.md) · [Print settings](README.md#print-settings)

> **Electricity:** the clock runs on 5 V, but a power supply for 3 A can make a short circuit hot enough to burn. Do all the wiring with the
> power supply unplugged, measure before you switch it on, and have someone with experience look at it if you are not sure.
> The clock is a hobby project without any test or approval; use it at your own risk.

## Before you start

1. **Check the socket:** connect only the socket, the cable and the power supply. There must be about 5 V between V and G, plus on V. Turn the plug round and measure again.
2. **Check the matrix:** at most 161 mm wide and high.
3. **Install the firmware:** connect the ESP32 alone to the computer and use the [installation page](https://onceuponatime78.github.io/WordClock-16x16-LED-matrix-Rewrite/). Set a low brightness and choose your front plate.

## Putting it together

1. **Lay the front face down** on a soft, clean cloth. Remove threads of plastic from the light chambers.
2. **Put in the matrix**, LEDs down, each in the middle of its chamber, cables up. Do not bend it or press hard.
3. **Set the carrier on top** and thread the cables of the matrix through the grid. The opening for the USB socket faces the row with the minutes. The solder joints of the matrix must lie free between the bars; if a bar presses on one, stop.
4. **Fasten the carrier** with 8 screws M3 x 10, crosswise. Stop as soon as the tabs touch.
5. **Solder the socket:** about 15 cm of wire each, red to V, black to G, thin ones to D+ and D−. Check for shorts and cover each joint with heat-shrink tubing. Push the plate into its slot until it sits at the bottom. Only the lid keeps it in place, so do not pull the cable while the lid is off.
6. **Strap down the ESP32:** solder about 20 cm of thin wire to GPIO 32 (go by the print on the board), lay the board against the stop and fix it with 2 cable ties, hand-tight and not across components. The pin 5V stays free.
7. **Snap in the clamps**, levers up. Whenever you open a lever, hold the clamp down with your thumb, or it comes out of its hooks.

## Wiring

![Photo of the wired carrier: ESP32 with the cut USB cable at the top, the three clamps in the middle, the USB-C socket at the bottom](../docs/images/photo-inside.jpg)

*The finished wiring. Clamps from left to right: data, ground, 5 V. Go by the table, not by the colours: here the ground wire of the matrix is white.*

Strip 11 mm, close the lever, pull at every wire.

| Clamp | Wires |
|---|---|
| 1 (221-413), 5 V | red from the socket (V) · red of the matrix (5V) · red of the cut USB cable |
| 2 (221-413), ground | black from the socket (G) · black of the matrix (GND) · black of the cut USB cable |
| 3 (221-412), data | wire from GPIO 32 · data wire of the matrix at **DIN**, not DOUT |

8. **USB data lines** (only needed to install firmware through the socket): D+ to the green, D− to the white wire of the cut USB cable, each insulated. Colours are not standardised, so measure first. Then plug the USB-C plug into the ESP32.
9. **Insulate** all unused wires of the matrix one by one.

## Testing and closing

10. **Measure:** no continuity between clamp 1 and clamp 2.
11. **Test it open** with low brightness. After 10 minutes the cables, clamps and socket may be warm to the hand at most. If anything smells, unplug it at once. Never connect the ESP32 to a computer or a second power supply at the same time.
12. **Tie down the cables:** unplug, lay them on the grid and fix them with cable ties through the holes in the bars. Leave the three wires of the matrix out, so that the front comes off easily. Nothing may lie on the screw columns.
13. **Put on the lid**, cable channel down, with no wire at the edge, and close it with 4 screws M3 x 12, hand-tight.
14. **Set it in the stand** with the cable through the gap at the back, or hang it on two screws, level, 100 mm apart, with the heads about 4 mm from the wall.

## All LEDs stay white

If all LEDs light up white when you plug the clock in, and it only starts the second time, unplug it soon: the cables and the power supply can get hot.
Probably the voltage drops for a moment and the ESP32 does not start. Of two clocks built so far one did this, so it may depend on the ESP32 board or the power supply.

What cured it: an electrolytic capacitor, 680 µF and at least 10 V, soldered directly to the matrix between 5V and GND.

- Unplug the clock first and pull at every wire in the clamps; a loose one can cause the same.
- **Mind the polarity:** the leg on the side with the stripe is minus and goes to GND. The wrong way round the capacitor can burst.
- Insulate the legs. The capacitor must not press on the matrix or the lid.
- When you measure between clamp 1 and clamp 2 afterwards, the multimeter may beep for a moment while the capacitor charges. It must not keep beeping.

## Changing the front

No soldering needed: unplug the clock, take off the lid, take the three wires of the matrix out of clamps 1, 2 and 3, unscrew the carrier.
Then choose the new plate under *Settings → Front plate*.
