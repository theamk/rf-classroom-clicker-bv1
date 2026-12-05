RF Classroom Clicker "BV1"
==========================

("budget version", version 1)

Student Stations
----------------

Use any EV1527 compatible remotes, 2 buttons preferred

Up to 16 remotes are supported.

The buttons will be called A/RED and B/GREEN, if there is a 3rd one, it will be C/BLUE

Button labels don't always correspond to same bits. We support the following remotes:
- Type 1 (small black 2 button with chrome edge, or small white 2-3 button): A=2, B=4, C=1 (if present)

  <img src="img/clicker-1a.png" width="150" alt="Type 1, small black 2 button"> <img src="img/clicker-1b.png" width="150" alt="Type 1, small white 3 button">

- Type 2 (large white): A=4, B=2

  <img src="img/clicker-2.png" width="150" alt="Type 2">

- Type 3 (stick-type, comes in different colors): A=8, B=4, C=2, D=1 (ignored)

  <img src="img/clicker-3.png" width="150" alt="Type 3">

There is also small white 1 button remote which has A=1, but it does not have enough buttons
to be useful.

Teacher Station
---------------

Student-facing lights (one per student, made from WS2812 LED)
- Each student has one light asssigned
- Light is off by default, and lights up when response is received
  - Answers=MASK: always light up as white
  - Answers=SHOW: light up as red/green/blue

Teacher console Controls:
- Teacher-facing lights (same colors as a a student facing, but 50% brightness)
  - Always light up as red/green/blue
- Toggles:
  - Answers: MASK/SHOW
- Buttons:
  - Clear all
  - Clear first (use to implement "press button if you want to ask a question" functionality)
  - Setup (used to enter setup mode)
  - Test LEDs (runs animation on studend and teacher leds)
- An small screen to show each response in order received, and time to respond.

Setup mode:
- In setup mode, screen displays all 16 user IDs (as hex humbers) + last received code
- One of the User IDs is "selected", it is surrounded by [ ] brackets
- User ID corresponding to latest code is highlighted
- Buttons are redefined:
  - "Clear all" and "Clear first" change selected user
  - Long-press of "setup" writes last recevied code to the selected user id
  - Short-press of "setup" exits setup mode. If any changes were made, they are recorded to flash
- Always teach remote using RED button
- We store both ID and Button, because different remotes use different bit for same-labeled button.
- LED lights work as usual during teaching process. Test the button mappings of
  each remote after teaching a remote to make sure buttons are not swapped!

Edge cases:
- If multiple buttons are pressed at once, they are ignored
- Students can change their answer.
  - Teacher's screen shows students in order of first press; but time is of the last press.
- Response time is measured from the last "Clear all" (or power-on).
- "Clear first" removes the earliest entry; others move up. If that student presses again,
  they are added at the end.
- Long-press is 1 second. In normal mode, either short or long press of "Setup" enters setup mode.
- Answers keep being recorded in setup mode (so LEDs can be used to test remotes); leaving setup
  mode clears all answers.
- Presses from remotes not assigned to any user are ignored, and shown on the status line.
- Settings are stored in the last 4KB sector of flash; uploading new firmware keeps them.
- For testing without buttons, USB serial keys simulate them: c=Clear all, f=Clear first,
  s=Setup short press, l=Setup long press.

Teacher Station Wiring
----------------------
- Raspberry Pi Pico as main brain.
- Radio: SYN480R 433MHz receiver
   - DAT -> GP1
- 2.2 TFT SPI 240x320 IL9341 driver non-touch
   - VCC  -> 3V3 (Pico pin 36). Powered off with the Pico by the power switch.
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
  - LEDs and 74AHCT125 are powered from the switched 5V rail (see power stage)
  - Student-facing LED strip: at GP14
  - Teacher-facing LED strip: at GP15
- UX inputs, all short to ground:
   - "Hide Answers" -> GP2
   - "Clear all" -> GP3
   - "Clear first" -> GP4
   - "Setup" -> GP5
   - "Test LEDs" -> GP6
- Power stage:
   - Initial version is via USB port on Pi Pico
     - In this mode, firmware limits max brightness to limit max current.
     - Power switch (SS12D10, SPDT): outer pins to VSYS and GND, common pin to 3V3_EN
       and to the switched 5V rail (LEDs + 74AHCT125 VCC):
       ```
       VSYS --o
               \___o-- common: 3V3_EN, switched 5V (LEDs, 74AHCT125)
       GND ----o
       ```
       - ON (common to VSYS): 3V3_EN high (its normal state; Pico has 100k pull-up to VSYS),
         LEDs powered at VSYS, ~4.6-4.7V (USB minus Pico's input diode).
       - OFF (common to GND): Pico's 3.3V regulator shuts down (so the Pico and TFT are off),
         and the LED rail is grounded, so LEDs go dark. Standby draw is ~50uA.
       - Nothing powered may stay connected to the Pico's pins when it is off, or it back-feeds
         them. That's why the 74AHCT125 is on the switched rail and the TFT is on 3V3.
     - The switch must be break-before-make, or it shorts VSYS to GND mid-travel. Check: put
       a continuity tester across the two outer pins, slide slowly; it must never beep.
     - Current limit: everything on the switched rail flows through the switch (SS12D10
       typically rated 0.5A) and the Pico's VBUS-VSYS diode (1A). Firmware brightness cap must
       keep total LED current under ~0.5A, including ~1mA per LED when off.
     - LED bulk capacitor: 220-470uF. Larger ones cause an inrush current spike through the
       switch at power-on.
   - Later, we may switch to rechargeable Li-Ion battery.
     - Then we'll need a switch and DC/DC boost for LEDs.
