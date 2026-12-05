Teacher Station Hardware
========================

Revision 1
----------

| Front | Front, 3/4 view | Inside (lid removed) |
|-------|-----------------|----------------------|
| ![front](renders/teacher-station-r1-front.png) | ![front 3/4](renders/teacher-station-r1-front-iso.png) | ![inside](renders/teacher-station-r1-inside.png) |

[`teacher-station-r1.stl`](teacher-station-r1.stl) is ready to print: it is oriented front face
down. GitHub shows it in a 3D viewer.

`teacher-station-r1.scad` is the source. Open it in OpenSCAD:
- Preview (F5) shows the screen, LED bars, control board and lid PCB overlaid on a translucent
  enclosure.
- Render (F6) / STL export produces the enclosure only, in the design orientation (front up).

After changing the .scad file, run `make` in this directory to regenerate the STL and the renders,
and commit them. This needs OpenSCAD; it was tested with version 2019.05.

`example-box-7x9-18650.scad` is an earlier, unrelated box. It is the reference for the
mounting block dimensions.

### Layout

Front view, inner dimensions 70.5 x 90.5 mm:

```
+-------------------------------+
| o                           o |  o  lid PCB mounting blocks (in the back)
|       +---------------+       |
|  +-+  |  TFT 2.2"     |  +-+  |
|  |#|  |  portrait     |  |#|  |  #  8 LEDs per bar; users 1-8 on the left,
|  |#|  |  40.1 x 67.2  |  |#|  |     9-16 on the right, top to bottom
|  |#|  |               |  |#|  |
|  |#|  |               |  |#|  |
|  +-+  |               |  +-+  |
|       +---------------+       |
| +---------------------------+ |
| | PWR set CLR CLR test MASK | |  control board (perfboard strip)
| +---------------------------+ |
+-------------------------------+
```

- The box is a single printed part: front wall, side walls, and four corner mounting blocks for the
  lid. Print it front face down.
- The back is closed by a 7x9 cm perfboard, which carries the Pico and other electronics. It sits
  on the mounting blocks, recessed inside the walls, and is held by 4 screws into the blocks.
- Parameters: `WALL` (2 mm) is the thickness of all walls, and `INNER_Z` (25 mm) is the internal
  height from the front wall to the lid PCB. Outer size with defaults is 74.5 x 94.5 x 29 mm.

### Parts

All parts mount from the inside onto bosses on the front wall. They are held with M2 self-tapping
screws into blind pilot holes (`SCREW_PILOT_D` = 1.8 mm), which stop 0.6 mm short of the front face.

**Screen**: 2.2" 240x320 SPI TFT with ILI9341 (red PCB, 9-pin header plus SD card slot). See
`img/tft22-dimensions.jpg` and `img/tft22-image.png`.
- It is mounted in portrait, with the 9-pin header at the top.
- The front wall has a window over the active area (33.84 x 45.12 mm, plus 0.5 mm margin). The
  window is chamfered outwards on the front face for a better viewing angle.
- Four bosses as tall as the glass, so the glass rests against the wall. Screws: M2 x 5 mm
  (longer ones would break through the front).

**Teacher-facing LEDs**: two 8x WS2812 5050 bars, 57 x 10.5 mm, each with two mounting holes
between LEDs 2-3 and 6-7. See `img/ws2812-8.png`.
- One bar on each side of the screen, with LEDs on the side closer to the screen. The right bar is
  rotated 180 degrees relative to the left one.
- A square 5.4 mm window over each LED.
- Bosses as tall as the LEDs (1.6 mm), so the LEDs rest against the wall. Screws: M2 x 4 mm.
- Wiring: chain the bars so the left bar runs top to bottom (users 1-8), then the right bar top
  to bottom (users 9-16). This matches the two columns on the screen. Check which end of each bar
  is DIN; the firmware can remap the order if needed.

**Control board**: a perfboard strip, 27 x 7 holes (68.6 x 17.8 mm), carrying all controls as a
single assembly. Left to right as seen from the front:

| Control     | Part                    | Wiring             |
|-------------|-------------------------|--------------------|
| POWER       | SS12D10 slide switch    | see below (SPDT)   |
| SETUP       | 6x6 mm tactile button   | GP5 to GND         |
| CLEAR ALL   | 12x12 mm tactile button | GP3 to GND         |
| CLEAR FIRST | 12x12 mm tactile button | GP4 to GND         |
| LED TEST    | 6x6 mm tactile button   | GP6 to GND         |
| MASK        | SS12D10 slide switch    | GP2 to GND (on = MASK) |

- The parts are laid out symmetrically on the 2.54 mm grid: big buttons at +-3 holes from the
  center, small buttons at +-7.5, switches at +-10.5 (`CTL_PARTS`). The slide switches are mounted
  vertically, so they slide up/down.
- The board hangs `CTL_STANDOFF` (= switch body height) behind the front wall, so the slide
  switch bodies rest against the wall when the levers are pushed.
- Mounting: six perfboard holes drilled out to 2.2 mm, at the four corners and above/below the
  center between the big buttons (`CTL_HOLES`). The center screws keep the board from flexing when
  the big buttons are pressed. Screws: M2 x 8 mm.
- Front wall openings:
  - 7.5 x 4 mm slots for the slide switch levers
  - 12.2 mm round holes for the 12x12 buttons, which need round caps (about 11.5 mm)
  - 4.2 mm holes for the 6x6 plungers
- Button height: with the default standoff, 9.5 mm tall 6x6 buttons stick out 1 mm. 8 mm ones
  are recessed 0.5 mm, which helps avoid pressing Setup or LED Test by accident.
- POWER: for now the station runs from the Pico's USB port. The switch's outer pins go to VSYS
  and GND; its common pin drives 3V3_EN and the switched 5V rail for the LEDs and 74AHCT125, so
  OFF shuts down the Pico (and the TFT, which is on 3V3) and cuts the LEDs. It must be
  break-before-make. See "Power stage" in the top-level README.md for details and current
  limits. Once the station runs from a battery, the switch will disconnect the battery.

### Measure before printing

The product images only give the PCB outlines and the screen's mounting hole positions. These
values were estimated from photos (marked `ESTIMATE` in the .scad file) and need checking with
calipers:
- Screen: glass size, thickness and position (`TFT_GLASS_*`), active area center (`TFT_ACTIVE_CY`),
  mounting hole diameter (`TFT_HOLE_D`). The window size is fixed by the panel spec; only its
  position is estimated.
- LED bars: LED center offset from the edge (`LED_CX`), mounting hole position and diameter
  (`LED_HOLE_X`, `LED_HOLE_D`). With the estimates, the LED bosses clear the neighbouring LEDs by
  only about 0.1 mm.
- Control board: SS12D10 body height and lever size/travel (`SW_*`; the body height sets the
  board depth), 12x12 button body height, cap diameter and cap height (`BTN12_*`). Also check
  the SS12D10 pin pitch against the 2.54 mm grid; if it doesn't match, bend the pins or drill
  the holes.

### Space budget

- Width: the screen plus both LED bars take 67.1 mm of the 70.5 mm inner width, leaving 2.35 mm
  between each bar and the wall, and between each bar and the screen.
- Height: the screen takes the top 70 mm, and the control board fits in the remaining 20.3 mm,
  with 1.26 mm to spare above and below.
- Depth (`INNER_Z` = 25 mm), from the front: the screen stack takes about 7 mm (glass 2.4 + PCB 1.6
  + SD slot on the back). Wires from its rear header add more. A Pico on headers on the lid takes
  about 12 mm. This fits if the screen wires are soldered directly or use a right-angle header,
  and the Pico isn't directly behind the screen header. Increase `INNER_Z` if standard dupont
  connectors are used. The control board's back side, including solder joints, is about 10 mm
  behind the front wall, so it leaves 15 mm above the lid.

### Open items

- USB access: the station is powered from the Pico's USB port, which needs a cutout in a side wall
  once the Pico's position on the lid PCB is decided.
- Student-facing LED strip: placement and mounting not designed yet.
- Firmware: the current screen layouts are landscape (26 x 10 characters). Portrait gives 20 x 13
  characters at the same font size, so the layouts need redoing, along with the TFT orientation
  setting (`TFT_MADCTL`).
