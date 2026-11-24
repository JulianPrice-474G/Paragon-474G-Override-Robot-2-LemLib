#include "main.h"
#include "ui_engine.hpp"

// ══════════════════════════════════════════════════════════════════════════════
//  user_screen.cpp  —  THE ONLY FILE YOU EDIT TO CUSTOMIZE YOUR BRAIN SCREEN
//
// ── COORDINATE SYSTEM ─────────────────────────────────────────────────────────
//
//  The LVGL drawing area is 480 px wide × 240 px tall.
//  The top 32 px of the physical screen is the VEX system bar (battery icon,
//  field connection status) — LVGL cannot draw there.
//  Top-left of the LVGL area is (0, 0). X goes right, Y goes down.
//
//       (0,0) ────────────────────────── (480,0)
//         │                                  │
//         │    LVGL drawing area (480×240)   │
//         │                                  │
//       (0,240) ────────────────────── (480,240)
//
// ── IF YOU START FROM SCRATCH/MAKE YOUR OWN UI ─────────────────────────────────────────────────
//
//  These five functions are called by main.cpp and main.h — they MUST exist or
//  the project will not build, even if you delete everything else in this file:
//
//    int         get_selected_auton()  { return SelectedAuton(); }
//    void        handle_ctrl_input()   { }   // can be empty
//    void        build_screens()       { /* your PageAdd/ButtonAdd calls */ }
//    const char* battery_text()        { /* snprintf into static buf */ }
//    const char* ctrl_battery_text()   { /* snprintf into static buf */ }
//
// ── WHAT THIS FILE CONTAINS ───────────────────────────────────────────────────
//
//  build_screens()      — declares all brain screen pages and their widgets.
//                         Called once inside initialize() in main.cpp.
//                         This is where you set up the auton selector layout,
//                         status tab, detail pages, and any custom screens.
//
//  handle_ctrl_input()  — called automatically every opcontrol loop tick from
//                         main.cpp. Handles controller display text and button
//                         navigation. Do not call it yourself.
//                         Customize the text in _ctrl_home(), _ctrl_nav(), and
//                         _ctrl_auton() to match your robot and auton names.
//
//  Helper getters       — battery_text(), ctrl_battery_text(), get_selected_auton().
//                         Used by the brain screen live labels and by main.cpp.
//
// ── COMPETITION CHECKLIST ─────────────────────────────────────────────────────
//
//  Before your first competition match, make these changes:
//
//  □  Change "Team 474G" in build_screens() if needed
//  □  Change the route names in AUTON_NAMES[] (below) - brain buttons, detail
//       pages and the controller menu are all built from it
//  □  Change "474G Robot 2" in _ctrl_home() → your robot name
//  □  Add your actual auton functions to autonomous() in main.cpp/autons.cpp
//  □  Select auton, then HOLD UP + X for 1 second before every match to lock the brain screen
//
// ── DRIVER MODE  ★ READ THIS BEFORE COMPETING ★ ──────────────────────────────
//
//  Driver mode locks the brain screen and frees LEFT/RIGHT/A/B on the controller
//  for robot subsystems (intake, arm, claw, etc.) during a match.
//
//  HOW TO TOGGLE:  HOLD UP + X together for 1 second. Same combo exits.
//                  A quick tap of either button does nothing, so UP and X stay
//                  usable for your subsystems. Change the buttons and the hold
//                  time at DRIVER_MODE_BTN_A / _B / _HOLD_MS below.
//
//  WHAT HAPPENS WHEN ACTIVE:
//    • Brain screen shows "MATCH IN PROGRESS" — touch is fully disabled so
//      nothing gets tapped accidentally during the match.
//    • Controller shows "** DRIVER MODE **" on row 0.
//    • LEFT / RIGHT / A / B no longer navigate the UI — they are free for
//      your subsystem controls in opcontrol().
//    • The auton you selected is preserved — it runs when the field fires.
//
//  COMPETITION WORKFLOW:
//    1. Before the match — tap your auton on the brain screen or select it
//       with the controller.
//    2. Hold UP + X for 1 second → brain screen locks, controller rumbles.
//    3. Field fires autonomous → your selected auton runs.
//    4. Driver control → Pre programed robot functions control your robot subsystems.
//    5. After the match → hold UP + X again to unlock for the next auton pick.
//
//  IMPORTANT: always enter driver mode before the match starts.
//             If you skip this, LEFT/RIGHT/A/B will navigate the controller
//             menu instead of controlling your robot. You can still enter
//             driver mode mid-match incase you want to acces the brain UI.
//
// ── COLOR CONSTANTS ───────────────────────────────────────────────────────────
//
//  UI_GOLD      UI_DARK_GOLD   UI_GREEN     UI_RED      UI_ORANGE
//  UI_BLUE      UI_PURPLE      UI_WHITE     UI_BLACK    UI_GRAY
//  UI_DARK_BG   (or any hex value: 0xRRGGBB)
//
// ── USABLE FUNCTIONS ──────────────────────────────────────────────────────────
//
//  All widget functions are called inside build_screens(). Declare pages first
//  with PageAdd(), then add widgets to them in any order. Call PageShow() last.
//
//  PAGES
//    BgColor(color)                      — set the background color for the next PageAdd call
//    PageAdd("name")                     — declare a new page (must be called before adding widgets)
//    PageShow("name")                    — show this page on the brain; call last in build_screens()
//    PageAnim(style)                     — UI_ANIM_NONE / UI_ANIM_FADE / UI_ANIM_SLIDE
//                                          call once before your first PageAdd; applies to all pages
//    PageClear("name")                   — remove all widgets from a page so it can be rebuilt;
//                                          also resets the page background to its original color
//    PageBgColor("name", color)          — change a page's background color at runtime
//                                          (PageClear resets it back to the original)
//
//  BUTTONS
//    ButtonAdd("page", x, y, w, h, color, "text", "goes_to", animated, auton, radius, on_tap)
//      goes_to  — page name to navigate to when tapped, "popup:name" to open a popup, or nullptr
//      animated — UI_ELEM_NONE / UI_ELEM_GROW / UI_ELEM_FADE / UI_ELEM_SLIDE / UI_ELEM_DROP
//      auton    — index returned by get_selected_auton() when this button is tapped;
//                 use -1 for non-auton buttons (tabs, back buttons, etc.)
//      radius   — corner radius: UI_SHAPE_PILL / UI_SHAPE_SHARP / any pixel value (default 8)
//      on_tap   — optional callback called when tapped: static void my_fn() { ... }
//
//  PRESS ANIMATIONS  (call before ButtonAdd; resets to default after)
//    ButtonPressStyle(UI_PRESS_FLASH)    — opacity dip on touch
//    ButtonPressStyle(UI_PRESS_PULSE)    — scale shrink then snap back
//    ButtonPressStyle(UI_PRESS_RIPPLE)   — expanding circle from touch point
//    ButtonPressStyle(UI_PRESS_NONE)     — no animation (default)
//
//  LABELS
//    LabelAdd("page", x, y, "text", font_size, color, animated)
//      font_size — 14 / 18 / 20 / 24 / 48
//      animated  — same options as buttons (UI_ELEM_NONE is default)
//
//  LIVE LABELS  (text auto-updates from a getter function)
//    LiveLabelAdd("page", x, y, getter, interval_ms, font_size, color)
//      getter      — a function that returns const char*:
//                    const char* my_fn() { static char buf[32]; snprintf(buf,32,"Val: %d",val); return buf; }
//      interval_ms — how often the getter is called and the label refreshed
//    BlinkLabelAdd("page", x, y, getter, should_blink, color, blink_color, interval_ms, font_size)
//      should_blink — a function returning bool; label blinks while it returns true
//      e.g. bool is_low() { return master.get_battery_level() < 20; }
//
//  SHAPES
//    BoxAdd("page", x, y, w, h, color, radius, border_color, border_width)
//    CircleAdd("page", x, y, diameter, color, border_color, border_width)
//    SquareAdd("page", x, y, size, color, border_color, border_width)
//    RoundedBoxAdd("page", x, y, size, color, radius, border_color, border_width)
//    TriangleAdd("page", x, y, w, h, color)
//      upward-pointing triangle that fills the w × h bounding box
//
//  POPUPS  (overlay dialogs that appear on top of any page)
//    PopupAdd("name", w, h, "Title", bg_color, border_color)
//    PopupLabelAdd("popup", x, y, getter, interval_ms, font_size, color)
//      live-refreshing label inside a popup (updates while the popup is visible)
//    goes_to = "popup:name"   — open a popup from a button
//    goes_to = "close"        — close the popup (use on buttons inside the popup)
//
//  BUTTON GRID
//    GridAdd("page", x, y, total_w, total_h, cols, items[], item_count, gap, animated, radius)
//      auto-sizes and positions item_count buttons in a grid of `cols` columns
//      items[] is an array of ui_btn_item: { color, "text", auton_idx, "goes_to", on_tap }
//      declare it like:
//        ui_btn_item items[] = {
//          { UI_GOLD,  "Auton 1", 0, "auton_1", nullptr },
//          { UI_GREEN, "Auton 2", 1, "auton_2", nullptr },
//          { UI_BLUE,  "Skills",  2, "auton_3", nullptr },
//        };
//        GridAdd("page", x, y, w, h, cols, items, 3, gap, UI_ELEM_GROW, 8);
//
//  TOGGLE BUTTON
//    ToggleAdd("page", x, y, w, h, color_off, color_on, "off text", "on text",
//                  animated, radius, on_toggle, init_state)
//      on_toggle(bool state) — called with the new state on every tap
//      init_state            — true to start in the ON position (default false)
//
//  PROGRESS BAR
//    BarAdd("page", x, y, w, h, getter, interval_ms, fill_color, bg_color,
//                radius, warn_color, warn_threshold)
//      getter returns 0–100; bar turns warn_color when value is at or below warn_threshold
//
//  LIVE COLOR DOT
//    DotAdd("page", x, y, diameter, getter, interval_ms)
//      getter returns a UI_* color — e.g. UI_GREEN when OK, UI_RED when a device faults
//
//  SLIDER
//    SliderAdd("page", x, y, w, h, min, max, default_val, color, on_change)
//      on_change(int value) — called on every drag movement with the current value
//      current value is displayed automatically to the right of the slider
//
//  COUNTDOWN TIMER
//    CountdownAdd("page", x, y, seconds, font_size, color, warn_color, warn_secs, on_expire)
//      displays MM:SS; starts paused. Call CountdownStart() to begin.
//    CountdownStart()           — start or restart from full duration
//    CountdownStop()            — pause/stop the countdown
//    CountdownRemaining()       — whole seconds remaining (0 if not started or expired)
//
//  SPINNER
//    SpinnerAdd("page", x, y, size, color, speed_ms, arc_deg)
//      animated loading arc
//      speed_ms — ms per full revolution (lower = faster, default 1200)
//      arc_deg  — arc length in degrees 1–360 (default 75)
//
//  FIELD MAP
//    FieldMapAdd("page", x, y, size, positions[], count, field_color, border_color, marker_size)
//      draws a square field with circular auton-selector markers on top
//      size        — width AND height of the square field in pixels
//      positions[] — array of ui_field_pos:
//                    { field_x, field_y, color, "label", auton_idx, "goes_to", on_tap }
//                    field_x / field_y are 0.0-1.0 (0.0 = left/top, 1.0 = right/bottom)
//      count       — number of entries in positions[]
//      draw game zones with BoxAdd() BEFORE this call so markers render on top
//
//  CONTROLLER SCREEN  (3 rows, ~15 chars visible — the VEX LCD is narrower than the 19-char API limit)
//
//    handle_ctrl_input() is already wired into opcontrol() in main.cpp and runs
//    once per loop tick — do not call it yourself.
//
//    On the first opcontrol tick it automatically reasserts the home screen,
//    overriding any EZ-Template startup text left on the controller.
//
//    Calling CtrlLabel() on a row automatically cancels any CtrlLive() running
//    on the same row, so switching pages always shows the correct static text.
//
//    ── What to customize ─────────────────────────────────────────────────────
//
//    _ctrl_home()
//      The default screen shown on startup and when pressing B from any auton page.
//      → Row 0: change "Custom Brain UI" to your team number or robot name.
//      → Row 1: live brain battery — keep or replace with any getter.
//      → Row 2: navigation hint — tells the driver what LEFT/RIGHT does.
//
//    _ctrl_nav()
//      Shown when the driver presses LEFT or RIGHT from the home screen.
//      → Edit the hint text to match your preferred button labels.
//
//    _ctrl_auton(int idx)
//      One screen per auton — cycles with LEFT/RIGHT, selected with A.
//      → Names come from AUTON_NAMES[].  To add an auton: add a name there and a
//        matching case in autonomous() in main.cpp.  (Old notes follow:)
//      → To add a 4th auton: add CTRL_A3 to the enum below, a matching case in
//        the switch inside handle_ctrl_input(), and case 3 in autonomous() in main.cpp.
//
//    ── State map ─────────────────────────────────────────────────────────────
//
//      CTRL_HOME    — default: robot name + live battery + nav hint
//      CTRL_NAV     — auton select entry (LEFT or RIGHT from HOME)
//      CTRL_A0/1/2  — one screen per auton (A from NAV, then LEFT/RIGHT to cycle)
//
//    ── Button map ────────────────────────────────────────────────────────────
//
//      LEFT / RIGHT        — switch between HOME and NAV
//      A  (on NAV)         — enter auton pages (goes to CTRL_A0)
//      LEFT / RIGHT        — cycle between auton pages
//      A  (on auton page)  — select that auton + navigate brain screen to it
//      B  (on auton page)  — return to HOME
//      UP + X (hold 1s)    — toggle driver mode (locks brain screen for the match)
//
//    ── Ctrl* functions (usable anywhere, not just in handle_ctrl_input) ──────
//
//    CtrlLabel(row, "text")              — write static text to row 0 / 1 / 2
//                                          also cancels any CtrlLive on that row
//    CtrlLabelFmt(row, "Bat:%d%%", val) — printf-style static text; also cancels CtrlLive
//    CtrlLive(row, getter, interval_ms) — auto-refreshing row from a getter function
//    CtrlClear(row)                      — clear a row and cancel its live timer;
//                                          pass -1 to clear all three rows
//    CtrlFlush()                         — immediately write all live rows without waiting
//    CtrlRumble("pattern")               — vibrate the controller
//                                          '.' = short  '-' = long  ' ' = pause
//                                          example: "..-" = short, short, long
//
//  ENGINE
//    EngineDriverMode(true / false) — lock or unlock brain screen touch input
//                                     true  = locked ("MATCH IN PROGRESS"; touch fully disabled)
//                                     false = unlocked (interactive)
//                                     Already called inside handle_ctrl_input() on UP+X.
//                                     Call it directly if you want to lock from other code.
//
//    ForceSelectAuton(idx)          — set the active auton from code instead of a screen tap
//                                     idx matches the auton number you gave ButtonAdd
//                                     Use this when the driver picks autons from the controller:
//                                       ForceSelectAuton(0);   // lock in auton 0
//                                       PageShow("auton_1");   // then navigate the brain screen
//                                     get_selected_auton() returns whichever idx was last set
//                                     (by a screen tap or by ForceSelectAuton).
//
// ══════════════════════════════════════════════════════════════════════════════

// ══════════════════════════════════════════════════════════════════════════════
//  AUTON SLOTS - one name per slot.  The index is the auton_idx: it must match
//  the case numbers in autonomous() (src/main.cpp).  Brain buttons, detail
//  pages and the controller menu are all built from this list.
//  "\n" splits a name over two lines on the brain button.
// ══════════════════════════════════════════════════════════════════════════════
static const char* AUTON_NAMES[] = { "Auton 1", "Auton 2", "Skills",
                                     "Lateral", "Angular", "Odom" };
static const int   NUM_AUTONS    = (int)(sizeof(AUTON_NAMES) / sizeof(AUTON_NAMES[0]));

// Controller-sized names (one line, no "\n").
static const char* auton_short(int idx) { return AUTON_NAMES[idx]; }

// ══════════════════════════════════════════════════════════════════════════════
//  DRIVER MODE TOGGLE — change these two buttons to fit your robot
// ══════════════════════════════════════════════════════════════════════════════
//
//  Both buttons must be held TOGETHER for DRIVER_MODE_HOLD_MS before the mode
//  flips.  A quick tap of either one does NOTHING, so both buttons stay fully
//  usable for your subsystems.
//
//  The controller rumbles to confirm:  "-" entering driver mode, "." leaving it.
//
static const pros::controller_digital_e_t DRIVER_MODE_BTN_A   = DIGITAL_UP;
static const pros::controller_digital_e_t DRIVER_MODE_BTN_B   = DIGITAL_X;
static const int                          DRIVER_MODE_HOLD_MS = 1000;

// Returns true exactly once per completed hold.  The buttons must be released
// before it can fire again, so holding them does not toggle repeatedly.
static bool _driver_mode_combo_fired() {
  static int  held_ms       = 0;
  static bool already_fired = false;

  if (master.get_digital(DRIVER_MODE_BTN_A) && master.get_digital(DRIVER_MODE_BTN_B)) {
    held_ms += LOOP_MS;   // handle_ctrl_input() runs once per opcontrol tick
    if (held_ms >= DRIVER_MODE_HOLD_MS && !already_fired) {
      already_fired = true;
      return true;
    }
  } else {
    held_ms       = 0;
    already_fired = false;
  }
  return false;
}

// ── Getters for live labels ──────────────────────────────────────────────────

// Odometry pose, e.g. "x12.3 y-4.0 h90.0".  Fits a controller row.
const char* pose_text() {
  static char buf[24];
  lemlib::Pose p = chassis.getPose();
  snprintf(buf, sizeof(buf), "x%.1f y%.1f h%.1f", p.x, p.y, p.theta);
  return buf;
}

// Zeroes the odometry pose.  Wired to the Reset button in the "pose" popup
// and to A on the controller's Odom page.
static void do_pose_reset() { chassis.setPose(0, 0, 0); }

// ── Controller Odom page - one getter per row, each <= 15 chars ─────────────
// "x12.3 y-4.0"
static const char* odom_xy_text() {
  static char buf[20];
  lemlib::Pose p = chassis.getPose();
  snprintf(buf, sizeof(buf), "x%.1f y%.1f", p.x, p.y);
  return buf;
}

// "h90.0 IMU ok" - IMU X means it is unplugged or not detected.
static const char* odom_heading_text() {
  static char buf[20];
  snprintf(buf, sizeof(buf), "h%.1f IMU %s", chassis.getPose().theta,
           imu.is_installed() ? "ok" : "X");
  return buf;
}

// "V12.3 H-0.4" - inches each tracking wheel has rolled.  Push the robot
// forward: V should go up.  Push it right: H should go up.
static const char* odom_wheels_text() {
  static char buf[20], v[8], h[8];
  float vi = vertical_wheel_in(), hi = horizontal_wheel_in();
  if (std::isfinite(vi)) snprintf(v, sizeof(v), "%.1f", vi); else snprintf(v, sizeof(v), "off");
  if (std::isfinite(hi)) snprintf(h, sizeof(h), "%.1f", hi); else snprintf(h, sizeof(h), "off");
  snprintf(buf, sizeof(buf), "V%s H%s", v, h);
  return buf;
}

// Drive motor temperatures, hottest of each side - "L45 R47C".
static const char* ctrl_temps_text() {
  static char buf[20];
  double l = 0, r = 0;
  for (double t : left_drive.get_temperature_all())  if (t > l) l = t;
  for (double t : right_drive.get_temperature_all()) if (t > r) r = t;
  snprintf(buf, sizeof(buf), "L%d R%dC", (int)l, (int)r);
  return buf;
}

const char* battery_text() {
  static char buf[20];
  snprintf(buf, sizeof(buf), "Bat: %d%%", (int)pros::battery::get_capacity());
  return buf;
}

const char* ctrl_battery_text() {
  static char buf[20];
  // get_battery_capacity() is the percentage; get_battery_level() is not.
  int pct = master.get_battery_capacity();
  if (pct < 0) pct = 0;   // PROS_ERR when the controller is not connected
  snprintf(buf, sizeof(buf), "Ctrl: %d%%", pct);
  return buf;
}

int get_selected_auton() { return SelectedAuton(); }

// Which auton is selected, so a tap on the brain (or A on the controller) has
// visible confirmation.
static const char* selected_auton_text() {
  static char buf[48];
  int idx = SelectedAuton();
  if (idx < 0 || idx >= NUM_AUTONS) {
    const int d = MATCH_DEFAULT_AUTON;
    snprintf(buf, sizeof(buf), "Selected: none (match: %s)",
             (d >= 0 && d < NUM_AUTONS) ? auton_short(d) : "none");
  } else {
    snprintf(buf, sizeof(buf), "Selected: %s", auton_short(idx));
  }
  for (char* c = buf; *c; c++) if (*c == '\n') *c = ' ';
  return buf;
}

// ══════════════════════════════════════════════════════════════════════════════
//  CONTROLLER MENU
//    HOME  - robot name + battery.  LEFT/RIGHT cycle HOME -> NAV -> ODOM
//    NAV   - "Auton Select".        A -> first auton
//    ODOM  - live pose, heading, tracking wheels.  A zeroes the pose
//    AUTON - one page per slot.     LEFT/RIGHT cycle, A selects, B -> HOME
//  Keep strings <= 15 chars - the VEX LCD is narrower than the API limit.
// ══════════════════════════════════════════════════════════════════════════════

static void _ctrl_home() {
  CtrlLabel(0, "474G Robot 2");  // ← robot name
  CtrlLabel(1, battery_text());
  CtrlLabel(2, "(< >) Nxt pg");
}

static void _ctrl_nav() {
  CtrlLabel(0, "Auton Select");
  CtrlLabel(1, "(A)enter");
  CtrlLabel(2, "(< >)Nxt pg");
}

// Live rows - CtrlLabel() on another page cancels them.
static void _ctrl_odom() {
  CtrlLive(0, odom_xy_text,      250);
  CtrlLive(1, odom_heading_text, 250);
  CtrlLive(2, odom_wheels_text,  250);
}

static void _ctrl_auton(int idx) {
  CtrlLabel(0, auton_short(idx));
  CtrlLabel(1, "(A)sel  (B)back");
  CtrlLabel(2, "(< >) Nxt Auton");
}

// Confirmation after A selects an auton - otherwise the display looks the same
// before and after the press.
static void _ctrl_selected(int idx) {
  CtrlLabel(0, auton_short(idx));
  CtrlLabel(1, "** SELECTED **");
  CtrlLabel(2, "(< >) Nxt Auton");
  CtrlRumble(".");
}

static char _page_names[16][12];   // "auton_1" ... - one per slot
static const char* auton_page(int idx) { return _page_names[idx]; }

// Called once per opcontrol loop tick from main.cpp.  Never blocks.
void handle_ctrl_input() {
  enum { HOME, NAV, ODOM, AUTON };
  static int  state       = HOME;
  static int  auton       = 0;      // which auton page, while state == AUTON
  static bool driver_mode = false;
  static bool first_call  = true;

  // First tick: paint the home screen.  In a real match go straight into
  // driver mode, so the subsystems work without anyone holding UP+X.
  bool enter_driver = false;
  if (first_call) {
    first_call = false;
    if (pros::competition::is_connected()) enter_driver = true;
    else                                   _ctrl_home();
  }

  // ── Driver mode toggle ────────────────────────────────────────────────────
  if (enter_driver || _driver_mode_combo_fired()) {
    driver_mode = enter_driver ? true : !driver_mode;
    EngineDriverMode(driver_mode);  // locks or unlocks brain screen touch input
    CtrlRumble(driver_mode ? "-" : ".");
    if (driver_mode) {
      CtrlLabel(0, "* DRIVER MODE *");
      CtrlLive(1, pose_text, 200);         // x, y, heading
      CtrlLive(2, ctrl_temps_text, 1000);  // drive temperatures
    } else {
      state = HOME;
      _ctrl_home();
    }
  }

  // ── Menu navigation - blocked in driver mode so LEFT/RIGHT/A/B are free ───
  if (driver_mode) return;

  // new_press: once per press.  It is CONSUMED by the first caller, so nothing
  // else may read these four with new_press outside driver mode.
  bool left_new  = master.get_digital_new_press(DIGITAL_LEFT);
  bool right_new = master.get_digital_new_press(DIGITAL_RIGHT);
  bool a_new     = master.get_digital_new_press(DIGITAL_A);
  bool b_new     = master.get_digital_new_press(DIGITAL_B);

  // HOME, NAV and ODOM form a loop: RIGHT goes forward, LEFT goes back.
  if (state == HOME || state == NAV || state == ODOM) {
    int next = state;
    if (right_new) next = (state == ODOM) ? HOME : state + 1;
    if (left_new)  next = (state == HOME) ? ODOM : state - 1;
    if (next != state) {
      state = next;
      if      (state == HOME) _ctrl_home();
      else if (state == NAV)  _ctrl_nav();
      else                    _ctrl_odom();
      return;   // one page change per tick - ignore A/B this tick
    }
  }

  switch (state) {
    case HOME:
      break;

    case NAV:
      if (a_new) { state = AUTON; auton = 0; _ctrl_auton(auton); }
      break;

    case ODOM:
      if (a_new) { do_pose_reset(); CtrlRumble("."); }
      if (b_new) { state = HOME; _ctrl_home(); }
      break;

    case AUTON:
      if (left_new)  { auton = (auton + NUM_AUTONS - 1) % NUM_AUTONS; _ctrl_auton(auton); }
      if (right_new) { auton = (auton + 1) % NUM_AUTONS;              _ctrl_auton(auton); }
      if (a_new) {
        ForceSelectAuton(auton);
        PageShow(auton_page(auton));
        _ctrl_selected(auton);
      }
      if (b_new) { state = HOME; _ctrl_home(); }
      break;
  }
}

// ══════════════════════════════════════════════════════════════════════════════
//  BRAIN SCREEN
// ══════════════════════════════════════════════════════════════════════════════
void build_screens() {
  BgColor(UI_DARK_BG);
  PageAnim(UI_ANIM_FADE);

  // Declare all pages first — widgets can be added in any order after this.
  PageAdd("auton_tab");    // auton picker (shown first)
  PageAdd("status_tab");   // battery / pose
  for (int i = 0; i < NUM_AUTONS; i++) {
    snprintf(_page_names[i], sizeof(_page_names[i]), "auton_%d", i + 1);
    PageAdd(_page_names[i]);
  }

  // ── Pose popup - opened from every auton page and the status tab ──────────
  PopupAdd(     "pose", 300, 180, "Odom Pose", UI_DARK_BG, UI_GREEN);
  PopupLabelAdd("pose",  30,  62, pose_text, 100, 24, UI_WHITE);   // 10x/sec
  ButtonAdd(    "pose",  20, 120, 120, 40, UI_ORANGE, "Reset",
                nullptr, UI_ELEM_NONE, -1, 8, do_pose_reset);    // stays open so
                                                                 // you see 0, 0, 0
  ButtonAdd(    "pose", 160, 120, 120, 40, UI_GREEN,  "Close", "close");

  // ── Auton Selector tab ─────────────────────────────────────────────────────
  BoxAdd(   "auton_tab",   0,  0, 480, 34, UI_DARK_BG, 0);
  ButtonAdd("auton_tab",   0,  0, 240, 34, 0x252525, "Auton Selector", nullptr);
  ButtonAdd("auton_tab", 240,  0, 240, 34, UI_DARK_BG, "Robot Status", "status_tab");
  BoxAdd(   "auton_tab",   0, 31, 240,  3, UI_GOLD, 0);  // gold underline = active tab
  BoxAdd(   "auton_tab",   0, 33, 480,  1, UI_GRAY, 0);

  // One button per slot, spread evenly across the 480 px screen.  Tuning slots
  // (3 and up) are blue so they are not picked for a match by mistake.
  const int gap = 5;
  const int w   = (480 - gap * (NUM_AUTONS + 1)) / NUM_AUTONS;
  ButtonPressStyle(UI_PRESS_RIPPLE);
  for (int i = 0; i < NUM_AUTONS; i++) {
    ButtonAdd("auton_tab", gap + i * (w + gap), 44, w, 158,
              i < 3 ? UI_GOLD : UI_BLUE, AUTON_NAMES[i], auton_page(i),
              UI_ELEM_GROW, i);
  }
  ButtonPressStyle(UI_PRESS_NONE);

  LiveLabelAdd("auton_tab", 10, 208, selected_auton_text, 200, 18, UI_GREEN);

  // ── Robot Status tab ───────────────────────────────────────────────────────
  BoxAdd(   "status_tab",   0,  0, 480, 34, UI_DARK_BG, 0);
  ButtonAdd("status_tab",   0,  0, 240, 34, UI_DARK_BG, "Auton Selector", "auton_tab");
  ButtonAdd("status_tab", 240,  0, 240, 34, 0x252525, "Robot Status", nullptr);
  BoxAdd(   "status_tab", 240, 31, 240,  3, UI_GOLD, 0);
  BoxAdd(   "status_tab",   0, 33, 480,  1, UI_GRAY, 0);

  LabelAdd(    "status_tab",  20,  50, "Team 474G", 24, UI_WHITE);
  LabelAdd(    "status_tab",  20,  88, "Brain Battery:", 18, UI_GRAY);
  LiveLabelAdd("status_tab", 200,  88, battery_text, 500, 18, UI_GREEN);
  LabelAdd(    "status_tab",  20, 116, "Controller:", 18, UI_GRAY);
  LiveLabelAdd("status_tab", 160, 116, ctrl_battery_text, 1000, 18, UI_GREEN);
  LabelAdd(    "status_tab",  20, 144, "Pose:", 18, UI_GRAY);
  LiveLabelAdd("status_tab", 100, 144, pose_text, 100, 18, UI_GREEN);
  ButtonAdd(   "status_tab", 350, 138, 110, 32, UI_GREEN, "Pose", "popup:pose");

  // ── Auton detail pages — add a route description, notes, etc. ─────────────
  for (int i = 0; i < NUM_AUTONS; i++) {
    const char* pg = auton_page(i);
    ButtonAdd(pg,  10, 10, 80, 32, UI_GOLD, "< Back", "auton_tab");
    LabelAdd( pg, 130, 18, auton_short(i), 20, UI_WHITE);
    ButtonAdd(pg, 390, 10, 80, 32, UI_GREEN, "Pose", "popup:pose");
    BoxAdd(   pg,   0, 52, 480,   2, UI_GRAY, 0);
    // Panel added BEFORE the label so the label draws on top (creation order).
    BoxAdd(   pg,  10, 62, 460, 168, UI_GOLD, 12);
    LabelAdd( pg, 140, 137, "Put auton info here", 18, UI_BLACK);
  }

  PageShow("auton_tab");
}
