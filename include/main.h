/**
 * \file main.h
 *
 * Contains common definitions and header files used throughout the project.
 */

#ifndef _PROS_MAIN_H_
#define _PROS_MAIN_H_

/**
 * If defined, some commonly used enums will have preprocessor macros which give
 * a shorter, more convenient naming pattern (DIGITAL_A, MOTOR_BRAKE_HOLD, ...).
 */
#define PROS_USE_SIMPLE_NAMES

/**
 * If defined, C++ literals will be available for use (e.g. 10_ms).
 */
#define PROS_USE_LITERALS

#include "api.h"
#include "lemlib/api.hpp"

#include "robot.hpp"

#ifdef __cplusplus
extern "C" {
#endif
void autonomous(void);
void initialize(void);
void disabled(void);
void competition_initialize(void);
void opcontrol(void);
#ifdef __cplusplus
}
#endif

#endif  // _PROS_MAIN_H_
