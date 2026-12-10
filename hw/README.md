Teacher Station Hardware
========================

Revision 1
----------

| Front | Front, 3/4 view | Inside (lid removed) | Left side, 3/4 view |
|-------|-----------------|----------------------|---------------------|
| ![front](renders/teacher-station-r1-front.png) | ![front 3/4](renders/teacher-station-r1-front-iso.png) | ![inside](renders/teacher-station-r1-inside.png) | ![left 3/4](renders/teacher-station-r1-left-iso.png) |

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

Front view, inner dimensions 71.5 x 91.5 mm:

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
  The screw holes are 3 mm from the PCB's long edges and 4 mm from its short edges
  (`MNT_OFFS_X`, `MNT_OFFS_Y`).
- Parameters: `WALL` (2 mm) is the thickness of all walls, and `INNER_Z` (35 mm) is the internal
  height from the front wall to the lid PCB. Outer size with defaults is 75.5 x 95.5 x 39 mm.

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
| 1     | POWER       | SS12D10 slide switch                       | battery switch, see Power |
| 4-6   | BLINK LEDS  | 12x12 mm tactile button with cap           | GP6 to GND             |
| 8     | (mounting)  |                                            |                        |
| 10-12 | SETUP       | 12x12 mm tactile button, 6.5 mm plunger, no cap | GP5 to GND        |
| 15-17 | CLEAR FIRST | 12x12 mm tactile button with cap           | GP4 to GND             |
| 19    | (mounting)  |                                            |                        |
| 21-23 | CLEAR ALL   | 12x12 mm tactile button with cap           | GP3 to GND             |
| 26    | MASK        | SS12D10 slide switch                       | GP2 to GND (on = MASK) |

- Across the strip, rows are numbered 1-6 from the bottom. The 12x12 buttons span three holes
  along the strip, with their pins in rows 1 and 6 (12.7 mm apart, for the buttons' 12.5 mm pin
  spacing), so they are centered on row 3.5. The slide switches have their pins in rows 2, 4
  and 6, so they are centered on row 4, 1.27 mm higher. Each control's row is in `CTL_PARTS`.
- The slide switches are mounted vertically, so they slide up/down. They sit on the first and
  last hole, so their bodies overhang the board ends by about 2 mm. That makes the assembly
  70.2 mm wide, leaving 0.65 mm to each side wall. (If the box gets narrower, the side walls
  automatically get shallow pockets behind the switches to keep `SW_CLEARANCE` = 0.5 mm.)
- The board hangs `CTL_STANDOFF` (9 mm) behind the front wall: deep enough that the button cap
  flanges (measured 8.7 mm above the board) clear the wall by 0.3 mm. The slide switch bodies
  are only 6.8 mm tall, so the wall has 2.2 mm pads behind them (with the lever slot through
  them), which they rest against when the levers are pushed. If the switches are mounted on a
  spacer instead, set `SW_RAISE` to its height and the pads shrink accordingly.
- Mounting: holes 8 and 19, at both edges of the strip, are drilled out to 2.2 mm (4 screws).
  There is only about 3.3 mm between button bodies there, so instead of round bosses the front
  wall has a 2.6 mm wide rib along each of these columns, across the whole strip. The ribs also
  support the board where the buttons are pressed. The pilot holes are 1.6 mm, tight for M2,
  because the ribs are narrow. Screws: M2 x 8 mm (up to 12 mm fits).
- Button caps are mushroom-shaped: 11.5 mm diameter, 5.7 mm tall including a 12.7 mm x 1.1 mm
  flange at the bottom; installed, the flange top is 8.7 mm above the board. The cap goes
  through the front wall and sticks out 2.3 mm; the flange stays behind the wall and keeps the
  cap from being pulled off. The mounting ribs have a small relief where a flange passes next
  to them (0.3 mm clearance).
- The SETUP button's plunger (9 mm above the board) is 2 mm below the front face, so it needs
  a fingertip pushed into its 7 mm hole, or a pen. That protects it from accidental presses.
- Slide levers (3.9 x 3.9 mm, 2.5 mm travel) stick out only 0.6 mm through the pads and wall.
  To make them easier to move, mount the switches on a spacer and set `SW_RAISE`; each 1 mm
  of raise adds 1 mm of lever.
- Front wall openings:
  - 4.6 x 7.1 mm slots for the slide switch levers (lever plus travel, 0.3 mm clearance)
  - 12.2 mm round holes for the 11.5 mm button caps
  - a 7 mm round hole for the SETUP button's 6.5 mm plunger
- POWER disconnects the battery (see Power below). Use the common pin and one outer pin; the
  slider position that connects them is ON.

**Left side wall** (positions measured on the lid PCB, from its top edge and above its
component face):
- Student-facing LED cable (4 mm), 12 mm from the top, lying on the PCB: a 4.5 mm wide U-notch
  open to the back rim, so the cable, already attached to the PCB, drops in when the lid goes
  on.
- Radio antenna (1 mm wire), 22 mm from the top: a 1.6 mm wide U-notch, also open to the rim.
- Pico micro USB port, 63 mm from the top, connector center 2.7 mm above the PCB (Pico
  soldered flat): a 12 x 7 mm hole centered on it. Its bottom edge is 0.8 mm below the PCB
  face, leaving a 1.2 mm strip of wall above the back rim. If that breaks, or a cable
  doesn't fit, set `USB_OPEN_TO_RIM = true` to make it a notch instead.

### Wiring

| Pico pin | Connects to |
|----------|-------------|
| GP1  | SYN480R radio receiver DAT |
| GP2  | MASK switch (to GND) |
| GP3  | CLEAR ALL button (to GND) |
| GP4  | CLEAR FIRST button (to GND) |
| GP5  | SETUP button (to GND) |
| GP6  | BLINK LEDS button (to GND) |
| GP14 | student-facing WS2812 strip DIN, via 74HCT00 |
| GP15 | teacher-facing WS2812 bars DIN, via 74HCT00 |
| GP17 | TFT CS |
| GP18 | TFT SCK |
| GP19 | TFT SDI/MOSI |
| GP20 | TFT DC/RS |
| GP21 | TFT RESET |
| GP22 | TFT LED (backlight) |
| GP26 | battery voltage after the POWER switch, via 1:1 divider |
| GP24 | (on the Pico board) USB power present; used to show charging |
| 3V3 (pin 36) | TFT VCC, SYN480R VCC |
| VSYS (pin 39) | switched battery, via Schottky diode |
| VBUS (pin 40) | TP4056 module IN+ |
| GND | TP4056 module IN-/OUT- (system ground) |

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
- WS2812 LED strip: two separate ones, buffered with a 74HCT00
  - Each strip uses two NAND gates in series (inputs of each gate tied together), so the
    signal is not inverted; the four gates cover both strips.
  - LEDs and 74HCT00 are powered from the switched battery (see power stage), so they are
    unpowered when the station is off. The data lines idle low, so they don't back-feed them.
  - The 74HCT00 is specified for 4.5-5.5V, so on battery (3.0-4.2V) it is out of spec, though
    800kHz WS2812 data is slow for it. If it glitches on battery, drive the strips directly
    from the Pico: at up to 4.2V, its 3.3V output meets the WS2812 input threshold.
  - Student-facing LED strip: at GP14, 16 LEDs, LED 1 = user 1
  - Teacher-facing LED strip: at GP15, two 8-LED bars chained: left bar (users 1-8), then
    right bar (users 9-16), each top to bottom
  - If a strip or bar is wired in the opposite direction, add -D LEDS_STUDENT_REVERSED=1,
    -D LEDS_TEACHER_LEFT_REVERSED=1 or -D LEDS_TEACHER_RIGHT_REVERSED=1 to build_flags
    in platformio.ini. The LED wiring test (USB serial key `t`) lights users 1-16 in order,
    which shows the wiring.
  - Brightness: student LEDs at 160/255, teacher at half that. If a frame's estimated
    current exceeds 300mA (assuming 20mA per color channel at full), all LEDs are dimmed
    evenly to fit, e.g. for all-white during MASK or the LED wiring test. See src/led_frame.h.
- UX inputs, all short to ground:
   - "Mask" -> GP2. Closed (to GND) = MASK: student LEDs show white instead of answer colors.
   - "Clear all" -> GP3
   - "Clear first" -> GP4
   - "Setup" -> GP5
   - "Blink LEDs" -> GP6
- Power stage: 18650 Li-ion cell (unprotected), charged by a TP4056 + protection module
  (DW01A + FS8205A), with the POWER switch after it:
  ```
  USB 5V (Pico VBUS, pin 40) --> TP4056 IN+       OUT+ --> POWER switch --> switched battery
  GND -------------------------> TP4056 IN-       OUT- = system ground
  cell + --> B+, cell - --> B- (B- connects to nothing else!)

  switched battery --> WS2812 strips + 74HCT00 VCC (3.0-4.2V)
                   --> Schottky diode --> Pico VSYS (pin 39)
                   --> 100k --+-- 100k --> GND
                              +--> GP26, 100nF to GND
  ```
   - The module's protection switches the cell's negative side, so system ground must be the
     module's OUT- (on these modules IN- and OUT- are connected), never B-. It disconnects
     the cell below ~2.4V, deep enough to wear it, so the firmware warns well before that.
   - Charge current: replace the module's R_PROG (1.2k = 1A) with 3k for ~400mA, so charging
     plus the station stays within a USB port's 500mA.
   - With USB plugged in, the Pico is powered through its on-board VBUS diode no matter where
     the switch is. When the switch is off, GP26 reads 0V and the firmware pretends to be
     off: screen and backlight off, inputs ignored; the LEDs are unpowered anyway. Without
     USB, switching off removes all power.
   - The firmware shows the battery level in the title bar ("85%", or "85+" while USB power is
     present), shows "Battery low" below 3.45V and "Charge battery now!" (with a red title bar)
     below 3.3V. While charging, the reading is the charging voltage, so the level reads high.
     Build with -D BATTERY_SENSE=0 if the divider is not wired: GP26 would otherwise float and
     switch the station on and off randomly.
   - The TP4056 is not a "power path" charger: while the station runs from USB, its load on
     the cell keeps the charger from detecting the end of charge, so the cell is held at
     4.2V. Optional fix (load sharing): a P-channel MOSFET from OUT+ to the switch, gate to
     VBUS with 100k to ground, and a Schottky diode from VBUS to the switch. With USB present
     the station then runs from USB and the cell charges normally.
   - Everything flows through the POWER switch (SS12D10, typically rated 0.5A); the firmware's
     LED current limit (300mA) keeps the total under that.
   - LED bulk capacitor: 220-470uF across the LED supply, close to the strips.
   - On battery, the LEDs run at 3.0-4.2V; below ~3.6V blue and white get dimmer. A 5V boost
     converter for the LEDs would fix that, if needed.

### Space budget

- Width: the screen plus both LED bars take 67.1 mm of the 71.5 mm inner width, leaving 2.6 mm
  between each bar and the wall, and between each bar and the screen.
- Height: the screen takes the top 70 mm, and the control board fits in the remaining 21.3 mm,
  with 3 mm to spare above and below.
- Depth (`INNER_Z` = 35 mm), from the front: the screen stack takes about 7 mm (glass 2.4 + PCB 1.6
  + SD slot on the back), plus its rear header and wires. The control board's back side,
  including solder joints, is about 12.6 mm behind the front wall. That leaves about 22 mm above
  the lid PCB for the Pico on headers (about 12 mm) and the wiring. The lid mounting blocks are
  5 mm tall (`MNT_HEIGHT`).

### Open items

- 18650 battery holder (about 77 x 21 x 20 mm) and TP4056 module: placement on the lid PCB
  and any enclosure features for them not designed yet.
- Student-facing LED strip: placement and mounting not designed yet (the station only has the
  cable exit for it).
