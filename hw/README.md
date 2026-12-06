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
| | PWR test set CLR CLR MASK | |  control board (perfboard strip)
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
- It is mounted in portrait, with the 9-pin header at the top. The firmware's `TFT_MADCTL` setting
  (in `src/ili9341.c`) must match: 0x88 for header at the top, 0x48 if the picture is upside down.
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
  is DIN; if a bar runs the other way, the firmware can reverse it (see Wiring below).

**Control board**: a perfboard strip, 26 x 6 holes (66.0 x 15.2 mm), carrying all controls as a
single assembly. Positions are hole numbers along the strip, 1-26 left to right as seen from the
front (`CTL_PARTS`):

| Holes | Control     | Part                                       | Wiring                 |
|-------|-------------|--------------------------------------------|------------------------|
| 1     | POWER       | SS12D10 slide switch                       | GP7 to GND (on = OFF)  |
| 4-6   | LED TEST    | 12x12 mm tactile button with cap           | GP6 to GND             |
| 8     | (mounting)  |                                            |                        |
| 10-12 | SETUP       | 12x12 mm tactile button, 6.5 mm plunger, no cap | GP5 to GND        |
| 15-17 | CLEAR FIRST | 12x12 mm tactile button with cap           | GP4 to GND             |
| 19    | (mounting)  |                                            |                        |
| 21-23 | CLEAR ALL   | 12x12 mm tactile button with cap           | GP3 to GND             |
| 26    | MASK        | SS12D10 slide switch                       | GP2 to GND (on = MASK) |

- The 12x12 buttons span three holes along the strip, with their pins in holes 1 and 6 across
  it (12.7 mm apart, for the buttons' 12.5 mm pin spacing). All controls are centered across
  the strip.
- The slide switches are mounted vertically, so they slide up/down. They sit on the first and
  last hole, so their bodies overhang the board ends by about 2 mm. That makes the assembly
  70.2 mm wide in the 70.5 mm inner space; the side walls have 0.35 mm deep pockets behind
  the switches for clearance (`SW_CLEARANCE`).
- The board hangs `CTL_STANDOFF` (= switch body height) behind the front wall, so the slide
  switch bodies rest against the wall when the levers are pushed.
- Mounting: holes 8 and 19, at both edges of the strip, are drilled out to 2.2 mm (4 screws).
  There is only about 3.3 mm between button bodies there, so instead of round bosses the front
  wall has a 2.6 mm wide rib along each of these columns, across the whole strip. The ribs also
  support the board where the buttons are pressed. The pilot holes are 1.6 mm, tight for M2,
  because the ribs are narrow. Screws: M2 x 8 mm.
- Front wall openings:
  - 7.5 x 4 mm slots for the slide switch levers
  - 12.2 mm round holes for the 12x12 buttons with caps (about 11.5 mm)
  - a 7 mm round hole for the SETUP button's plunger
- POWER: for now the station runs from the Pico's USB port, and POWER is an ordinary input:
  when it connects GP7 to GND, the firmware turns off the screen and all LEDs, so the station
  appears off. Use the common pin and one outer pin; the slider position that closes them is
  OFF. Once the station runs from a battery, the switch will disconnect the battery instead.

### Wiring

| Pico pin | Connects to |
|----------|-------------|
| GP1  | SYN480R radio receiver DAT |
| GP2  | MASK switch (to GND) |
| GP3  | CLEAR ALL button (to GND) |
| GP4  | CLEAR FIRST button (to GND) |
| GP5  | SETUP button (to GND) |
| GP6  | LED TEST button (to GND) |
| GP7  | POWER switch (to GND = off) |
| GP14 | student-facing WS2812 strip DIN, via 74AHCT125 |
| GP15 | teacher-facing WS2812 bars DIN, via 74AHCT125 |
| GP17 | TFT CS |
| GP18 | TFT SCK |
| GP19 | TFT SDI/MOSI |
| GP20 | TFT DC/RS |
| GP21 | TFT RESET |
| GP22 | TFT LED (backlight) |
| 3V3 (pin 36) | TFT VCC, SYN480R VCC |
| VBUS (pin 40) | WS2812 strips and 74AHCT125 VCC |

The firmware's pin definitions are in `src/pins.h`.

Details:

- Raspberry Pi Pico as main brain.
- Radio: SYN480R 433MHz receiver
   - DAT -> GP1
- 2.2 TFT SPI 240x320 IL9341 driver non-touch
   - VCC  -> 3V3 (Pico pin 36).
     The module's on-board regulator then drops ~0.2V; if the board has jumper J1
     (bypasses the regulator), close it.
   - CS - -> GP17
   - RESET -> GP21
   - DC/RS -> GP20
   - SDI/MOSI -> GP19
   - SCK -> GP18
   - LED -> GP22 (make sure board has transistor)
   - SDO/MISO -> no connect
- WS2812 LED strip: two separate ones, buffered with 74AHCT125
  - LEDs and 74AHCT125 are powered from VBUS (see power stage)
  - Student-facing LED strip: at GP14, 16 LEDs, LED 1 = user 1
  - Teacher-facing LED strip: at GP15, two 8-LED bars chained: left bar (users 1-8), then
    right bar (users 9-16), each top to bottom
  - If a strip or bar is wired in the opposite direction, add -D LEDS_STUDENT_REVERSED=1,
    -D LEDS_TEACHER_LEFT_REVERSED=1 or -D LEDS_TEACHER_RIGHT_REVERSED=1 to build_flags
    in platformio.ini. "Test LEDs" lights users 1-16 in order, which shows the wiring.
  - Brightness: student LEDs at 160/255, teacher at half that. If a frame's estimated
    current exceeds 300mA (assuming 20mA per color channel at full), all LEDs are dimmed
    evenly to fit, e.g. for all-white during MASK or LED test. See src/led_frame.h.
- UX inputs, all short to ground:
   - "Mask" -> GP2. Closed (to GND) = MASK: student LEDs show white instead of answer colors.
   - "Clear all" -> GP3
   - "Clear first" -> GP4
   - "Setup" -> GP5
   - "Test LEDs" -> GP6
   - "Power" -> GP7. Closed (to GND) = OFF: the firmware turns off the screen and all LEDs
     and ignores inputs, so the station appears off. The Pico keeps running.
- Power stage:
   - Initial version is via USB port on Pi Pico
     - In this mode, firmware limits max brightness to limit max current.
     - LEDs and 74AHCT125 are powered from VBUS (USB 5V, Pico pin 40), the TFT from 3V3.
       The Pico, screen and LEDs are always powered while USB is connected.
     - Total LED current must stay within what the USB port provides (~0.5A); the firmware
       brightness cap takes care of this. Each WS2812 draws ~1mA even when dark.
     - LED bulk capacitor: 220-470uF across the LED supply, close to the strips.
   - Later, we may switch to rechargeable Li-Ion battery.
     - Then we'll need a switch and DC/DC boost for LEDs.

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
  board depth), 12x12 button body height, cap diameter and cap height (`BTN12_*`), and the
  height of the SETUP button's plunger (`BTN12P_H`, assumed 10 mm above the board, which sticks
  out 1.5 mm). Also check the SS12D10 pin pitch against the 2.54 mm grid; if it doesn't match,
  bend the pins or drill the holes.

### Space budget

- Width: the screen plus both LED bars take 67.1 mm of the 70.5 mm inner width, leaving 2.35 mm
  between each bar and the wall, and between each bar and the screen.
- Height: the screen takes the top 70 mm, and the control board fits in the remaining 20.3 mm,
  with 2.5 mm to spare above and below.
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
