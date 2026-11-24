#include "main.h"
#include "ui_engine.hpp"
#include "auton_timer.hpp"   // 15 s cut-off for LEFT+B runs - see the file

// ══════════════════════════════════════════════════════════════════════════════
//  ROBOT 2 - PORTS AND DRIVETRAIN
//  Everything marked PLACEHOLDER is a guess.  Measure the robot and fix it
//  before trusting any auton or odometry reading.
// ══════════════════════════════════════════════════════════════════════════════

// Drive motors.  Negative = reversed.  Both sides must drive the robot FORWARD
// on a positive command - check by pushing the left stick up.
pros::MotorGroup left_drive ({-1, -2, -3}, pros::MotorGearset::blue);  // PLACEHOLDER
pros::MotorGroup right_drive({ 4,  5,  6}, pros::MotorGearset::blue);  // PLACEHOLDER

constexpr int8_t IMU_PORT = 10;                    // PLACEHOLDER

constexpr float TRACK_WIDTH     = 10.5;            // in, wheel centre to wheel centre - PLACEHOLDER
constexpr float DRIVE_WHEEL     = lemlib::Omniwheel::NEW_325;  // PLACEHOLDER
constexpr float DRIVE_RPM       = 360;             // wheel rpm after gearing - PLACEHOLDER
// 2 with all omni wheels, 8 with traction wheels in the middle (LemLib docs).
constexpr float HORIZONTAL_DRIFT = 2;              // PLACEHOLDER

// ── Tracking wheels (rotation sensors) ───────────────────────────────────────
// Leave a wheel's USE_ switch false until it is wired - an unplugged sensor
// reads zero and odometry would think the robot never moves.  With the
// vertical wheel off, LemLib uses the drive motor encoders instead.
//
// Offset = distance from the tracking centre of the robot, in inches:
//   vertical wheel:   + right of centre, - left of centre
//   horizontal wheel: + in front of centre, - behind centre
constexpr bool   USE_VERTICAL_WHEEL   = true;
constexpr int8_t VERTICAL_PORT        = 11;        // PLACEHOLDER (negative reverses)
constexpr float  VERTICAL_WHEEL       = lemlib::Omniwheel::NEW_2;  // PLACEHOLDER
constexpr float  VERTICAL_OFFSET      = 0;         // PLACEHOLDER

constexpr bool   USE_HORIZONTAL_WHEEL = true;
constexpr int8_t HORIZONTAL_PORT      = 12;        // PLACEHOLDER (negative reverses)
constexpr float  HORIZONTAL_WHEEL     = lemlib::Omniwheel::NEW_2;  // PLACEHOLDER
constexpr float  HORIZONTAL_OFFSET    = 0;         // PLACEHOLDER

// ══════════════════════════════════════════════════════════════════════════════
//  PID - LemLib's starting values from its docs.  Tune with the "Lateral" and
//  "Angular" slots on the brain (src/autons.cpp).
// ══════════════════════════════════════════════════════════════════════════════
// kP, kI, kD, anti-windup range, small error (in / deg), small error timeout
// (ms), large error, large error timeout, max acceleration (slew, 0 = off)
lemlib::ControllerSettings lateral_pid(10, 0, 3, 3, 1, 100, 3, 500, 20);
lemlib::ControllerSettings angular_pid( 2, 0, 10, 3, 1, 100, 3, 500, 0);

// Stick curves: deadband, minimum output, curve strength (1 = linear).
lemlib::ExpoDriveCurve throttle_curve(3, 10, 1.019);
lemlib::ExpoDriveCurve steer_curve   (3, 10, 1.019);

// ══════════════════════════════════════════════════════════════════════════════

pros::Controller master(pros::E_CONTROLLER_MASTER);
pros::Imu        imu(IMU_PORT);

pros::Rotation vertical_rot(VERTICAL_PORT);
pros::Rotation horizontal_rot(HORIZONTAL_PORT);
lemlib::TrackingWheel vertical_wheel  (&vertical_rot,   VERTICAL_WHEEL,   VERTICAL_OFFSET);
lemlib::TrackingWheel horizontal_wheel(&horizontal_rot, HORIZONTAL_WHEEL, HORIZONTAL_OFFSET);

// Inches each tracking wheel has rolled since calibrate() - for checking the
// wheels on the controller's Odom page.  NaN when the wheel is switched off.
float vertical_wheel_in()   { return USE_VERTICAL_WHEEL   ? vertical_wheel.getDistanceTraveled()   : NAN; }
float horizontal_wheel_in() { return USE_HORIZONTAL_WHEEL ? horizontal_wheel.getDistanceTraveled() : NAN; }

lemlib::Drivetrain drivetrain(&left_drive, &right_drive, TRACK_WIDTH, DRIVE_WHEEL,
                              DRIVE_RPM, HORIZONTAL_DRIFT);

lemlib::OdomSensors odom_sensors(USE_VERTICAL_WHEEL   ? &vertical_wheel   : nullptr,
                                 nullptr,
                                 USE_HORIZONTAL_WHEEL ? &horizontal_wheel : nullptr,
                                 nullptr,
                                 &imu);

lemlib::Chassis chassis(drivetrain, lateral_pid, angular_pid, odom_sensors,
                        &throttle_curve, &steer_curve);

/**
 * Runs initialization code. This occurs as soon as the program is started.
 */
void initialize() {
  pros::lcd::initialize();  // starts LVGL - on Paragon, removing it data aborted

  // Leave LLEMU's objects alone - lv_obj_clean(lv_scr_act()) here would free
  // them while LLEMU kept pointers, and the next LLEMU call would data abort.
  // The spinner goes on a screen of its own.  remove_style_all() strips width
  // and height too, so set them back.
  lv_obj_t* boot = lv_obj_create(nullptr);
  lv_obj_remove_style_all(boot);
  lv_obj_set_size(boot, LV_HOR_RES, LV_VER_RES);
  lv_obj_set_pos(boot, 0, 0);
  lv_obj_set_style_bg_color(boot, lv_color_hex(UI_DARK_BG), 0);
  lv_obj_set_style_bg_opa(boot,   LV_OPA_COVER,             0);
  lv_obj_clear_flag(boot, LV_OBJ_FLAG_SCROLLABLE);
  lv_scr_load(boot);

  lv_obj_t* spinner = lv_spinner_create(boot, 1200, 75);
  lv_obj_set_size(spinner, 100, 100);
  lv_obj_center(spinner);
  lv_obj_set_style_arc_color(spinner, lv_color_hex(UI_GOLD),   LV_PART_INDICATOR);
  lv_obj_set_style_arc_width(spinner, 8,                        LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(spinner, lv_color_hex(0x3A3A3A), LV_PART_MAIN);
  lv_obj_set_style_arc_width(spinner, 8,                        LV_PART_MAIN);
  lv_task_handler();

  chassis.calibrate();   // IMU + tracking wheels; the spinner stays up meanwhile
  master.rumble(imu.is_calibrating() || !imu.is_installed() ? "---" : ".");

  EngineInit();
  build_screens();
  CtrlFlush();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
  chassis.setPose(0, 0, 0);
  chassis.setBrakeMode(MOTOR_BRAKE_HOLD);

  // The number in each case must match the auton_idx given to that ButtonAdd
  // in build_screens().  Nothing picked in a real match runs the default.
  int auton = get_selected_auton();
  if (auton < 0 && pros::competition::is_connected()) auton = MATCH_DEFAULT_AUTON;

  switch (auton) {
    case 0: auton_1();      break;
    case 1: auton_2();      break;
    case 2: skills();       break;
    case 3: tune_lateral(); break;
    case 4: tune_angular(); break;
    case 5: tune_odom();    break;
    default: break;
  }
}

void opcontrol() {
  chassis.setBrakeMode(MOTOR_BRAKE_COAST);
  static bool ctrl_flushed = false;

  while (true) {
    handle_ctrl_input();
    if (!ctrl_flushed) { ctrl_flushed = true; CtrlFlush(); }

    // Split arcade: left stick forward/back, right stick turns.
    chassis.arcade(master.get_analog(ANALOG_LEFT_Y), master.get_analog(ANALOG_RIGHT_X));

    // ── Add your subsystem controls here ──────────────────────────────────
    // Gated on driver mode: outside it the UI owns LEFT/RIGHT/A/B for the menu.
    if (DriverModeActive()) {
    }

    // ── LEFT+B held 1 s: run the selected auton (testing, off a comp switch) ─
    // get_digital(), not get_digital_new_press(): a new press is CONSUMED by
    // the first caller, and handle_ctrl_input() reads LEFT/B that way for the
    // menu.  Held for a second so brushing the buttons cannot start a routine.
    static const int AUTON_COMBO_HOLD_MS = 1000;
    static int  auton_combo_ms    = 0;
    static bool auton_combo_fired = false;
    bool auton_combo_pressed = false;

    if (master.get_digital(DIGITAL_B) && master.get_digital(DIGITAL_LEFT)) {
      auton_combo_ms += LOOP_MS;
      if (auton_combo_ms >= AUTON_COMBO_HOLD_MS && !auton_combo_fired) {
        auton_combo_fired   = true;
        auton_combo_pressed = true;
      }
    } else {
      auton_combo_ms    = 0;
      auton_combo_fired = false;
    }

    if (!pros::competition::is_connected() && !DriverModeActive() && auton_combo_pressed) {
      master.rumble("-");
      auton_run_timed();   // autonomous(), cut at 15 s if AUTON_TIMER_ON
      chassis.setBrakeMode(MOTOR_BRAKE_COAST);
    }

    pros::delay(LOOP_MS);
  }
}
