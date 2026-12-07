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
  - Blink LEDs: when pressed, every student and teacher LED shows a random color.
    - Short press: the colors stay while the button is held.
    - Held for more than 1 second: the lights "run off": the two center lights turn off, then
      the two next to them, and so on outwards (one pair every 150ms), until all are dark.
      Once started, the run-off finishes even if the button is released.
    - When the blink finishes (button released, or run-off done), it acts as "Clear all".
- An small screen to show each response in order received, and time to respond.

Setup mode:
- In setup mode, screen displays all 16 user IDs (as hex humbers) + last received code
- One of the User IDs is "selected", it is surrounded by [ ] brackets
- User ID corresponding to latest code is highlighted
- Buttons are redefined:
  - "Clear all" and "Clear first" change selected user
  - "Blink LEDs" writes last recevied code to the selected user id
  - "Setup" exits setup mode. If any changes were made, they are recorded to flash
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
- Long-press is 1 second. Either short or long press of "Setup" enters or exits setup mode.
- Answers keep being recorded in setup mode (so LEDs can be used to test remotes); leaving setup
  mode clears all answers.
- Presses from remotes not assigned to any user are ignored, and shown on the status line.
- Settings are stored in the last 4KB sector of flash; uploading new firmware keeps them.
- For testing without buttons, USB serial keys simulate them: c=Clear all, f=Clear first,
  s=Setup short press, l=Setup long press, b=Blink LEDs (press; again to release),
  B=Blink LEDs held for 1 second. t runs an LED wiring test: users 1-16 lit in turn, then all
  red, green, blue and white.

Teacher Station Hardware
------------------------

Enclosure, parts, wiring and pinout: see [hw/README.md](hw/README.md).
