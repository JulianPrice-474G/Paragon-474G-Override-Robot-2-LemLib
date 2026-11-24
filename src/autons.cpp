#include "main.h"

// Slot run in a real match when nothing is picked on the brain.
//   0 Auton 1, 1 Auton 2, 2 Skills, 3 Lateral, 4 Angular, 5 Odom, -1 nothing
int MATCH_DEFAULT_AUTON = -1;

// LemLib motions are ASYNC by default: each call returns at once and the robot
// moves in the background.  The next motion waits for the one before it to
// finish, so a plain list of motions runs in order.  Use
// chassis.waitUntilDone() before anything that is not a motion (a piston, a
// delay), or chassis.waitUntil(inches) to act partway through a move.
//
// Coordinates are inches from where the robot started (autonomous() sets the
// pose to 0, 0, 0): +y forward, +x right, heading in degrees clockwise.

void auton_1() {
  // chassis.moveToPoint(0, 24, 2000);
  // chassis.turnToHeading(90, 1000);
}

void auton_2() {
}

void skills() {
}

/////
// Tuning - pick the slot on the brain and run it with LEFT+B.  Watch the
// controller (x, y, heading) or the "Pose" popup on the brain.
/////

// Lateral PID: should stop at y = 24 without overshooting or oscillating.
// Raise kP until it oscillates a little, then raise kD until it stops.
void tune_lateral() {
  chassis.moveToPoint(0, 24, 3000);
  chassis.waitUntilDone();
}

// Angular PID: should stop at 90 deg the same way.
void tune_angular() {
  chassis.turnToHeading(90, 2000);
  chassis.waitUntilDone();
}

// Odometry: a 24 in square back to the start.  It should end near (0, 0, 0).
// Drifting on straight lines -> check the tracking wheel diameters.  Drifting
// after turns -> check the tracking wheel offsets.
void tune_odom() {
  chassis.moveToPoint(0, 24, 3000);
  chassis.turnToHeading(90, 1500);
  chassis.moveToPoint(24, 24, 3000);
  chassis.turnToHeading(180, 1500);
  chassis.moveToPoint(24, 0, 3000);
  chassis.turnToHeading(270, 1500);
  chassis.moveToPoint(0, 0, 3000);
  chassis.turnToHeading(0, 1500);
  chassis.waitUntilDone();
}
