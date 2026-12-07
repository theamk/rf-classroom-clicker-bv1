// RF Classroom Clicker teacher station enclosure, revision 1.
// See README.md in this directory.
//
// Coordinates: X to the right and Y up as seen from the front; Z points at
// the viewer. The front wall is at the top (z = INNER_Z .. INNER_Z + WALL), so
// the default top view shows the panel as the teacher sees it. The back is
// open (z = 0) and is closed by a 7x9 cm PCB resting on the corner mounting
// blocks, recessed inside the walls. Print front face down.
//
// In preview (F5) the parts and the lid PCB are shown overlaid on a
// translucent enclosure; render (F6) / STL export produces the enclosure only.
// MODE selects other outputs (used by the Makefile, e.g. -D 'MODE="print"').
//
// Values marked "ESTIMATE" were scaled from product photos and must be
// checked with calipers before printing.

// "auto": as described above; "print": enclosure only, front face down on
// z = 0, ready to slice; "assembly": opaque enclosure with parts, no lid
MODE = "auto";  // [auto, print, assembly]

/* [Box] */
WALL = 2;
INNER_Z = 35;  // internal height, front wall to lid PCB

LID_PCB_X = 71;
LID_PCB_Y = 91;
LID_PCB_T = 1.6;
INNER_X = LID_PCB_X + 0.5;
INNER_Y = LID_PCB_Y + 0.5;

// lid PCB mounting holes, offsets from PCB edges (from example-box-7x9-18650)
MNT_OFFS_X = 3.0;
MNT_OFFS_Y = 4.0;
MNT_HEIGHT = 5;
MNT_HOLE_D = 2;

/* [Screws] */
// pilot hole for M2 self-tapping screws
SCREW_PILOT_D = 1.8;
// blind screw holes stop this far from the front face
FRONT_SKIN = 0.6;

/* [Screen: 2.2" ILI9341 module, portrait, header at the top] */
// Module coordinates: origin at the PCB's bottom-left corner seen from the
// front; the 9-pin header and the glass's flex cable are at the top.
TFT_PCB_W = 40.1;
TFT_PCB_H = 67.2;
TFT_PCB_T = 1.6;
TFT_HOLE_INSET = 3.0;  // hole centers from PCB edges: (67.2-61.2)/2, (40.1-34.1)/2
TFT_HOLE_D = 3.0;      // From photo
TFT_GLASS_W = 37.7;    // From photo
TFT_GLASS_H = 54.6;    // From photo
TFT_GLASS_T = 2.4;     // From photo
TFT_GLASS_X = (TFT_PCB_W - TFT_GLASS_W) / 2;
TFT_GLASS_Y = 5.5;     // From photo: glass bottom edge from PCB bottom
// active area: 2.2" 240x320 panels are 33.84 x 45.12 mm
TFT_ACTIVE_W = 33.84;
TFT_ACTIVE_H = 45.12;
TFT_ACTIVE_CX = TFT_PCB_W / 2;
TFT_ACTIVE_CY = 31.5;  // From photo: active area center from PCB bottom
TFT_WINDOW_MARGIN = 0.5;  // window is this much larger than the active area
TFT_WINDOW_CHAMFER = 1.0; // outward chamfer of the window on the front face
TFT_BOSS_D = 4.5;
TFT_STANDOFF = TFT_GLASS_T;  // glass rests against the front wall
TFT_TOP_MARGIN = 3;          // from inner top wall to PCB top edge
// PCB bottom-left corner position
TFT_X = (INNER_X - TFT_PCB_W) / 2;
TFT_Y = INNER_Y - TFT_TOP_MARGIN - TFT_PCB_H;

/* [LED bars: 8x WS2812 5050] */
// Bar coordinates: origin at the PCB's bottom-left corner, bar vertical,
// LEDs along the right side (x = LED_CX), mounting holes along the left.
LED_PCB_W = 10.5;
LED_PCB_H = 57;
LED_PCB_T = 1.6;
LED_COUNT = 8;
LED_PITCH = LED_PCB_H / LED_COUNT;
LED_SIZE = 5;
LED_H = 1.6;       // 5050 package height
LED_CX = 7.1;      // LED centers from the bar's left edge
LED_HOLE_X = 2.3;  // holes between LEDs 2-3 and 6-7
LED_HOLE_D = 3.1;
LED_HOLES_Y = [2 * LED_PITCH, 6 * LED_PITCH];
LED_WINDOW = 5.4;  // square window over each LED
LED_BOSS_D = 3.6;  // small, to clear the neighbouring LEDs
LED_STANDOFF = LED_H;  // LEDs rest against the front wall
// Bars are centered in the space beside the screen and vertically on it.
// The left bar has LEDs towards the screen; the right one is rotated 180
// degrees so its LEDs also face the screen (and its DIN end is at the top).
LED_LEFT_X = TFT_X / 2 - LED_PCB_W / 2;
LED_Y = TFT_Y + TFT_PCB_H / 2 - LED_PCB_H / 2;

/* [Control board: perfboard strip below the screen] */
// Board coordinates: origin at the board's bottom-left corner. Positions are
// given as perfboard hole numbers: along the strip 1-26, left to right as
// seen from the front, and across it rows 1-6, bottom to top.
PITCH = 2.54;
CTL_COLS = 26;
CTL_ROWS = 6;
CTL_W = CTL_COLS * PITCH;
CTL_H = CTL_ROWS * PITCH;
CTL_T = 1.6;
CTL_X = (INNER_X - CTL_W) / 2;
CTL_Y = (TFT_Y - CTL_H) / 2;  // centered in the space below the screen
// [type, center hole, label, center row]. 12 mm buttons span three holes
// along the strip (e.g. 4-6), with pins in rows 1 and 6 (12.7 mm apart), so
// they are centered on row 3.5. Slide switches have their pins in rows 2, 4
// and 6, so they are centered on row 4, half a hole higher.
CTL_PARTS = [
    ["slide", 1, "POWER", 4],
    ["btn12", 5, "BLINK LEDS", 3.5],
    ["btn12p", 11, "SETUP", 3.5],
    ["btn12", 16, "CLEAR FIRST", 3.5],
    ["btn12", 22, "CLEAR ALL", 3.5],
    ["slide", 26, "MASK", 4],
];
// Mounting: holes along these columns are drilled out for M2 screws, at
// both edges of the strip. The gap between button bodies there is only
// ~3.3 mm, so the front wall has a thin rib along each column instead of
// round bosses; it also supports the board where the buttons are pressed.
CTL_MOUNT_COLS = [8, 19];
CTL_MOUNT_ROWS = [1, 6];
CTL_HOLE_D = 2.2;
CTL_RIB_W = 2.6;        // clears the 12 mm button bodies by ~0.3 mm
CTL_PILOT_D = 1.6;      // tight pilot for M2, as the rib is narrow

function ctl_x(hole) = (hole - 0.5) * PITCH;
function ctl_y(row) = (row - 0.5) * PITCH;

// SS12D10 slide switch, mounted to slide up/down. Centered on the first and
// last hole, so its body overhangs the board ends by ~2 mm.
SW_BODY_W = 6.7;
SW_BODY_L = 12.7;
SW_BODY_H = 6.8;
SW_LEVER_W = 4;    // measured 3.9
SW_LEVER_L = 4;    // along travel, measured 3.9
SW_LEVER_H = 4.8;  // above body
SW_TRAVEL = 2.5;
SW_RAISE = 0;      // if the switches are raised above the board on a spacer
SW_SLOT_CLEARANCE = 0.3;  // per side, around the lever
SW_SLOT_W = SW_LEVER_W + 2 * SW_SLOT_CLEARANCE;              // across travel
SW_SLOT_L = SW_LEVER_L + SW_TRAVEL + 2 * SW_SLOT_CLEARANCE;  // along travel
// Minimum clearance around the switch bodies; if they are closer than this
// to the side walls, the walls get a shallow pocket behind them.
SW_CLEARANCE = 0.5;

// 12x12 tactile button, 7.3 mm total height, with a mushroom-shaped round
// cap: 11.5 mm diameter, 5.7 mm tall including a 12.7 mm x 1.1 mm flange at
// the bottom. The cap goes through the front wall; the flange stays behind it
// and keeps the cap from being pulled off.
BTN12_BODY_H = 3.6;
BTN12_STEM_H = 7.3;
BTN12_CAP_D = 11.5;
BTN12_CAP_H = 5.7;
BTN12_FLANGE_D = 12.7;
BTN12_FLANGE_H = 1.1;
BTN12_FLANGE_TOP = 8.7;  // measured: board to top of flange, cap installed
BTN12_CAP_BOTTOM = BTN12_FLANGE_TOP - BTN12_FLANGE_H;  // above board
BTN12_CAP_TOP = BTN12_CAP_BOTTOM + BTN12_CAP_H;
BTN12_HOLE_D = BTN12_CAP_D + 0.7;
// Clearance around the flange: relief cut into the mounting ribs, and a
// shallow ring recess in the front wall's inner face if the flange reaches it.
BTN12_FLANGE_CLEARANCE = 0.3;

// 12x12 tactile button with a round 6.5 mm plunger, no cap
BTN12P_PLUNGER_D = 6.5;
BTN12P_H = 9;
BTN12P_HOLE_D = BTN12P_PLUNGER_D + 0.5;

// The board sits deep enough that the cap flanges clear the front wall, and
// at least deep enough for the slide switch bodies. If the switch bodies
// don't reach the wall, the wall gets pads for them to rest against, so they
// are supported when the levers are pushed.
CTL_STANDOFF = max(SW_BODY_H + SW_RAISE, BTN12_FLANGE_TOP + BTN12_FLANGE_CLEARANCE);
SW_PAD_H = CTL_STANDOFF - SW_BODY_H - SW_RAISE;

/* [Left side wall cutouts] */
// Positions are measured on the lid PCB: from its top edge, and above its
// inner (component) face, which is at z = 0. "Left" is as seen from the front.
LID_PCB_TOP_Y = (INNER_Y + LID_PCB_Y) / 2;

// Cable to the student-facing LEDs, attached to the lid PCB and lying on it.
// The opening is a U-notch open to the back rim, so the cable drops in when
// the lid goes on.
CABLE_D = 4;
CABLE_FROM_TOP = 12;
CABLE_Z = CABLE_D / 2;
CABLE_SLOT_W = CABLE_D + 0.5;

// Radio antenna, a 1 mm wire from the lid PCB; also a U-notch.
ANT_D = 1;
ANT_FROM_TOP = 22;
ANT_Z = ANT_D / 2;
ANT_SLOT_W = ANT_D + 0.6;

// Pico's micro USB port (Pico soldered flat on the lid PCB).
USB_FROM_TOP = 63;
USB_Z = 2.7;         // connector center above the PCB face
USB_HOLE_W = 12;     // along the wall
USB_HOLE_H = 7;
// The hole's bottom is 0.8 mm below the PCB face, leaving a thin strip of
// wall above the back rim; set to true to open the hole to the rim.
USB_OPEN_TO_RIM = false;

$fn = 32;
E = 0.01;

// ---------------------------------------------------------------------------
// Part modules. Each part is modeled with its front face at z = 0, extending
// towards -z. "*_mounts" adds bosses to the front wall, "*_cutouts" removes
// windows and screw holes; both use the same local coordinates.

module tft22() {
    z_pcb = -TFT_STANDOFF - TFT_PCB_T;
    color("red") difference() {
        translate([0, 0, z_pcb]) cube([TFT_PCB_W, TFT_PCB_H, TFT_PCB_T]);
        tft22_holes() translate([0, 0, z_pcb - 1]) cylinder(d = TFT_HOLE_D, h = TFT_PCB_T + 2);
    }
    color("white") translate([TFT_GLASS_X, TFT_GLASS_Y, -TFT_GLASS_T])
        cube([TFT_GLASS_W, TFT_GLASS_H, TFT_GLASS_T]);
    color("black") translate([TFT_ACTIVE_CX - TFT_ACTIVE_W / 2, TFT_ACTIVE_CY - TFT_ACTIVE_H / 2, -E])
        cube([TFT_ACTIVE_W, TFT_ACTIVE_H, 2 * E]);
    // 9-pin header on the back, 1.5 mm from the top edge
    color("gold") for (i = [0:8])
        translate([TFT_PCB_W / 2 + (i - 4) * 2.54, TFT_PCB_H - 1.5, z_pcb - 8.5])
            cylinder(d = 0.64, h = 8.5);
}

module tft22_holes() {
    for (x = [TFT_HOLE_INSET, TFT_PCB_W - TFT_HOLE_INSET])
        for (y = [TFT_HOLE_INSET, TFT_PCB_H - TFT_HOLE_INSET])
            translate([x, y, 0]) children();
}

module tft22_mounts() {
    tft22_holes() translate([0, 0, -TFT_STANDOFF]) cylinder(d = TFT_BOSS_D, h = TFT_STANDOFF + E);
}

module tft22_cutouts() {
    w = TFT_ACTIVE_W + 2 * TFT_WINDOW_MARGIN;
    h = TFT_ACTIVE_H + 2 * TFT_WINDOW_MARGIN;
    c = TFT_WINDOW_CHAMFER;
    translate([TFT_ACTIVE_CX, TFT_ACTIVE_CY, 0]) hull() {
        translate([-w / 2, -h / 2, -E]) cube([w, h, E]);
        translate([-w / 2 - c, -h / 2 - c, WALL]) cube([w + 2 * c, h + 2 * c, E]);
    }
    tft22_holes() translate([0, 0, -TFT_STANDOFF - 1])
        cylinder(d = SCREW_PILOT_D, h = TFT_STANDOFF + 1 + WALL - FRONT_SKIN);
}

module led_bar() {
    z_pcb = -LED_STANDOFF - LED_PCB_T;
    color("black") difference() {
        translate([0, 0, z_pcb]) cube([LED_PCB_W, LED_PCB_H, LED_PCB_T]);
        led_bar_holes() translate([0, 0, z_pcb - 1]) cylinder(d = LED_HOLE_D, h = LED_PCB_T + 2);
    }
    color("white") led_bar_leds()
        translate([-LED_SIZE / 2, -LED_SIZE / 2, -LED_H]) cube([LED_SIZE, LED_SIZE, LED_H]);
}

module led_bar_leds() {
    for (i = [0:LED_COUNT - 1]) translate([LED_CX, (i + 0.5) * LED_PITCH, 0]) children();
}

module led_bar_holes() {
    for (y = LED_HOLES_Y) translate([LED_HOLE_X, y, 0]) children();
}

module led_bar_mounts() {
    led_bar_holes() translate([0, 0, -LED_STANDOFF]) cylinder(d = LED_BOSS_D, h = LED_STANDOFF + E);
}

module led_bar_cutouts() {
    led_bar_leds() translate([-LED_WINDOW / 2, -LED_WINDOW / 2, -E]) cube([LED_WINDOW, LED_WINDOW, WALL + 2 * E]);
    led_bar_holes() translate([0, 0, -LED_STANDOFF - 1])
        cylinder(d = SCREW_PILOT_D, h = LED_STANDOFF + 1 + WALL - FRONT_SKIN);
}

// Control board. Local z = 0 is the front wall's inner face, like the other
// parts; the board's front face is at z = -CTL_STANDOFF.

module control_board() {
    z_pcb = -CTL_STANDOFF - CTL_T;
    color("tan") difference() {
        translate([0, 0, z_pcb]) cube([CTL_W, CTL_H, CTL_T]);
        control_board_holes() translate([0, 0, z_pcb - 1]) cylinder(d = CTL_HOLE_D, h = CTL_T + 2);
    }
    control_board_parts() translate([0, 0, -CTL_STANDOFF]) control_part($ctl_type);
}

module control_part(type) {
    if (type == "slide") translate([0, 0, SW_RAISE]) {
        color("dimgray") translate([-SW_BODY_W / 2, -SW_BODY_L / 2, 0]) cube([SW_BODY_W, SW_BODY_L, SW_BODY_H]);
        // lever shown in the "up" position
        color("black") translate([-SW_LEVER_W / 2, SW_TRAVEL / 2 - SW_LEVER_L / 2, SW_BODY_H])
            cube([SW_LEVER_W, SW_LEVER_L, SW_LEVER_H]);
    } else if (type == "btn12") {
        color("dimgray") translate([-6, -6, 0]) cube([12, 12, BTN12_BODY_H]);
        color("gray") cylinder(d = 3.5, h = BTN12_STEM_H);
        color("yellow") translate([0, 0, BTN12_CAP_BOTTOM]) {
            cylinder(d = BTN12_FLANGE_D, h = BTN12_FLANGE_H);
            cylinder(d = BTN12_CAP_D, h = BTN12_CAP_H);
        }
    } else if (type == "btn12p") {
        color("dimgray") translate([-6, -6, 0]) cube([12, 12, BTN12_BODY_H]);
        color("black") cylinder(d = BTN12P_PLUNGER_D, h = BTN12P_H);
    }
}

// Places children at each control's center, with $ctl_type set.
module control_board_parts() {
    for (p = CTL_PARTS) {
        $ctl_type = p[0];
        translate([ctl_x(p[1]), ctl_y(p[3]), 0]) children();
    }
}

module control_board_holes() {
    for (c = CTL_MOUNT_COLS) for (r = CTL_MOUNT_ROWS)
        translate([ctl_x(c), ctl_y(r), 0]) children();
}

module control_board_mounts() {
    for (c = CTL_MOUNT_COLS)
        translate([ctl_x(c) - CTL_RIB_W / 2, 0, -CTL_STANDOFF]) cube([CTL_RIB_W, CTL_H, CTL_STANDOFF + E]);
    // pads the slide switch bodies rest against
    if (SW_PAD_H > 0) control_board_parts() if ($ctl_type == "slide")
        translate([-SW_BODY_W / 2, -SW_BODY_L / 2, -SW_PAD_H]) cube([SW_BODY_W, SW_BODY_L, SW_PAD_H + E]);
}

module control_board_cutouts() {
    control_board_parts() translate([0, 0, -E]) {
        if ($ctl_type == "slide") {
            translate([-SW_SLOT_W / 2, -SW_SLOT_L / 2, -SW_PAD_H - E])
                cube([SW_SLOT_W, SW_SLOT_L, SW_PAD_H + WALL + 3 * E]);
            c = SW_CLEARANCE;
            translate([-SW_BODY_W / 2 - c, -SW_BODY_L / 2 - c, -CTL_STANDOFF + SW_RAISE])
                cube([SW_BODY_W + 2 * c, SW_BODY_L + 2 * c, SW_BODY_H]);
        } else if ($ctl_type == "btn12") {
            cylinder(d = BTN12_HOLE_D, h = WALL + 2 * E);
            // room for the cap flange: in the mounting ribs, and in the wall
            c = BTN12_FLANGE_CLEARANCE;
            translate([0, 0, -CTL_STANDOFF + BTN12_CAP_BOTTOM - c])
                cylinder(d = BTN12_FLANGE_D + 2 * c, h = BTN12_FLANGE_H + 2 * c);
        } else if ($ctl_type == "btn12p") {
            cylinder(d = BTN12P_HOLE_D, h = WALL + 2 * E);
        }
    }
    control_board_holes() translate([0, 0, -CTL_STANDOFF - 1])
        cylinder(d = CTL_PILOT_D, h = CTL_STANDOFF + 1 + WALL - FRONT_SKIN);
}

// ---------------------------------------------------------------------------
// Placement on the front wall (local z = 0 is the wall's inner face).

module place_tft() {
    translate([TFT_X, TFT_Y, INNER_Z]) children();
}

module place_control_board() {
    translate([CTL_X, CTL_Y, INNER_Z]) children();
}

module place_led_bars() {
    translate([LED_LEFT_X, LED_Y, INNER_Z]) children();
    translate([INNER_X - LED_LEFT_X, LED_Y + LED_PCB_H, INNER_Z]) rotate([0, 0, 180]) children();
}

// ---------------------------------------------------------------------------
// Enclosure

module lid_mounting_blocks(outer) {
    for (ox = [0, 1]) for (oy = [0, 1])
        translate([ox * INNER_X, oy * INNER_Y, 0])
            mirror([ox, 0, 0]) mirror([0, oy, 0])
                if (outer) {
                    translate([-E, -E, 0]) cube([MNT_OFFS_X + WALL, MNT_OFFS_Y + WALL, MNT_HEIGHT]);
                } else {
                    translate([MNT_OFFS_X, MNT_OFFS_Y, -1]) cylinder(d = MNT_HOLE_D, h = MNT_HEIGHT + 2, $fn = 10);
                }
}

module lid_pcb() {
    color("green", 0.6) difference() {
        translate([(INNER_X - LID_PCB_X) / 2, (INNER_Y - LID_PCB_Y) / 2, -LID_PCB_T])
            cube([LID_PCB_X, LID_PCB_Y, LID_PCB_T]);
        translate([0, 0, -LID_PCB_T - 1]) lid_mounting_blocks(false);
    }
}

// Slot through the left wall, open to the back rim, with a round top at z.
module left_wall_u_notch(y, z, w) {
    hull() {
        translate([-WALL - 1, y, z]) rotate([0, 90, 0]) cylinder(d = w, h = WALL + 2);
        translate([-WALL - 1, y - w / 2, -WALL - 1]) cube([WALL + 2, w, E]);
    }
}

module left_wall_cutouts() {
    left_wall_u_notch(LID_PCB_TOP_Y - CABLE_FROM_TOP, CABLE_Z, CABLE_SLOT_W);
    left_wall_u_notch(LID_PCB_TOP_Y - ANT_FROM_TOP, ANT_Z, ANT_SLOT_W);
    // USB opening
    usb_y = LID_PCB_TOP_Y - USB_FROM_TOP;
    bottom = USB_OPEN_TO_RIM ? -WALL - 1 : USB_Z - USB_HOLE_H / 2;
    translate([-WALL - 1, usb_y - USB_HOLE_W / 2, bottom])
        cube([WALL + 2, USB_HOLE_W, USB_Z + USB_HOLE_H / 2 - bottom]);
}

// cable stub, for preview
module led_cable() {
    color("dimgray") translate([-15, LID_PCB_TOP_Y - CABLE_FROM_TOP, CABLE_Z]) rotate([0, 90, 0])
        cylinder(d = CABLE_D, h = 25);
}

module enclosure() {
    difference() {
        union() {
            difference() {
                translate([-WALL, -WALL, -WALL]) cube([INNER_X + 2 * WALL, INNER_Y + 2 * WALL, INNER_Z + 2 * WALL]);
                translate([0, 0, -WALL - 1]) cube([INNER_X, INNER_Y, INNER_Z + WALL + 1]);
            }
            lid_mounting_blocks(true);
            place_tft() tft22_mounts();
            place_led_bars() led_bar_mounts();
            place_control_board() control_board_mounts();
        }
        lid_mounting_blocks(false);
        place_tft() tft22_cutouts();
        place_led_bars() led_bar_cutouts();
        place_control_board() control_board_cutouts();
        left_wall_cutouts();
    }
}

// ---------------------------------------------------------------------------

echo(str("Inner size ", INNER_X, " x ", INNER_Y, " x ", INNER_Z,
         ", outer ", INNER_X + 2 * WALL, " x ", INNER_Y + 2 * WALL, " x ", INNER_Z + 2 * WALL));
echo(str("Control board ", CTL_W, " x ", CTL_H, ": ", CTL_X, " mm to side walls, ",
         CTL_Y, " mm to bottom wall and to screen PCB"));
for (p = CTL_PARTS) echo(str("  ", p[2], " (", p[0], ") at hole ", p[1], ", row ", p[3],
                             ": x = ", CTL_X + ctl_x(p[1]), ", y = ", CTL_Y + ctl_y(p[3])));
echo(str("Control board with slide switch overhang: ", ctl_x(CTL_COLS) - ctl_x(1) + SW_BODY_W,
         " mm, clearance to side walls ", CTL_X + ctl_x(1) - SW_BODY_W / 2, " mm, side wall pocket ",
         max(0, SW_CLEARANCE - (CTL_X + ctl_x(1) - SW_BODY_W / 2)), " mm deep"));
echo(str("Protrusion through the front: caps ", BTN12_CAP_TOP - CTL_STANDOFF - WALL, " mm, SETUP plunger ",
         BTN12P_H - CTL_STANDOFF - WALL, " mm, slide levers ", SW_LEVER_H - SW_PAD_H - WALL, " mm"));
echo(str("Slide lever slot ", SW_SLOT_W, " x ", SW_SLOT_L, " mm"));
echo(str("Cap flange: ", BTN12_CAP_BOTTOM - BTN12_BODY_H, " mm above button body, its top ",
         BTN12_CAP_BOTTOM + BTN12_FLANGE_H - CTL_STANDOFF, " mm past the wall's inner face; wall recess ",
         max(0, BTN12_CAP_BOTTOM + BTN12_FLANGE_H + BTN12_FLANGE_CLEARANCE - CTL_STANDOFF), " mm deep"));
echo(str("Control board standoff ", CTL_STANDOFF, " mm, slide switch pads ", SW_PAD_H, " mm"));
echo(str("Left wall: cable notch at y = ", LID_PCB_TOP_Y - CABLE_FROM_TOP, ", antenna notch at y = ",
         LID_PCB_TOP_Y - ANT_FROM_TOP, ", USB hole at y = ",
         LID_PCB_TOP_Y - USB_FROM_TOP, ", z ", USB_Z - USB_HOLE_H / 2, "..", USB_Z + USB_HOLE_H / 2,
         " (rim at z = ", -WALL, ")"));
echo(str("LED bar side clearance: ", LED_LEFT_X, " mm to wall, ",
         TFT_X - LED_LEFT_X - LED_PCB_W, " mm to screen"));

module parts() {
    place_tft() tft22();
    place_led_bars() led_bar();
    place_control_board() control_board();
    led_cable();
}

if (MODE == "print") {
    // flip front face down, outer corner at the origin
    translate([WALL, INNER_Y + WALL, INNER_Z + WALL]) rotate([180, 0, 0]) enclosure();
} else if (MODE == "assembly") {
    parts();
    color("whitesmoke") enclosure();
} else if ($preview) {
    parts();
    lid_pcb();
    color("lightgray", 0.4) enclosure();
} else {
    enclosure();
}
