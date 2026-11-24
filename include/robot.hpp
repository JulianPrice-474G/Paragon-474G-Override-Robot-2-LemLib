#pragma once
#include "main.h"   // PROS + LemLib - main.h includes this file after them

// Everything shared between files: devices, the chassis, autons and the UI.
// Ports and tuning values live at the top of src/main.cpp.

// One opcontrol() loop tick.  Hold timers (driver mode, LEFT+B) count in it.
constexpr int LOOP_MS = 10;

/////
// Devices
/////
extern pros::Controller master;

extern pros::MotorGroup left_drive;
extern pros::MotorGroup right_drive;
extern pros::Imu        imu;

extern lemlib::Chassis  chassis;

// Inches each tracking wheel has rolled since calibrate(); NaN when that
// wheel's USE_ switch in main.cpp is off.
float vertical_wheel_in();
float horizontal_wheel_in();

/////
// Autons - src/autons.cpp
/////
// Slot numbers match the auton_idx given to each ButtonAdd in build_screens()
// (src/user_screen.cpp) and the switch in autonomous() (src/main.cpp).
void auton_1();
void auton_2();
void skills();
void tune_lateral();   // drive 24 in forward - lateral PID
void tune_angular();   // turn to 90 deg - angular PID
void tune_odom();      // drive a square and come back to (0, 0, 0)

// Picked when a real match starts with no auton selected on the brain.
// -1 = do nothing.
extern int MATCH_DEFAULT_AUTON;

/////
// Brain UI - src/user_screen.cpp
/////
void build_screens();
void handle_ctrl_input();
int  get_selected_auton();
const char* battery_text();
const char* ctrl_battery_text();
const char* pose_text();
