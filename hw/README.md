Teacher Station Hardware
========================

Revision 1
----------

`teacher-station-r1.scad` is the 3D-printed enclosure. Open it in OpenSCAD:
- Preview (F5) shows the screen, LED bars and lid PCB overlaid on a translucent enclosure.
- Render (F6) / STL export produces the enclosure only.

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
|      (buttons, ~20 mm)        |
| o                           o |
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

### Space budget

- Width: the screen plus both LED bars take 67.1 mm of the 70.5 mm inner width, leaving 2.35 mm
  between each bar and the wall, and between each bar and the screen.
- Height: the screen takes the top 70 mm, leaving about 20 mm at the bottom for the button row.
- Depth (`INNER_Z` = 25 mm), from the front: the screen stack takes about 7 mm (glass 2.4 + PCB 1.6
  + SD slot on the back). Wires from its rear header add more. A Pico on headers on the lid takes
  about 12 mm. This fits if the screen wires are soldered directly or use a right-angle header,
  and the Pico isn't directly behind the screen header. Increase `INNER_Z` if standard dupont
  connectors are used.

### Open items

- Button row: not designed yet.
- USB access: the station is powered from the Pico's USB port, which needs a cutout in a side wall
  once the Pico's position on the lid PCB is decided.
- Student-facing LED strip: placement and mounting not designed yet.
- Firmware: the current screen layouts are landscape (26 x 10 characters). Portrait gives 20 x 13
  characters at the same font size, so the layouts need redoing, along with the TFT orientation
  setting (`TFT_MADCTL`).
