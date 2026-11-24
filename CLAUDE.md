# Paragon 474G Robot 2 — robot code (LemLib)

VEX V5 competition robot, team 474G — the second robot, with odometry. PROS +
LemLib, with the custom LVGL brain UI carried over from Paragon
(`JulianPrice-474G/Paragon-474G-Override`). The code is the source of truth for
ports and values; this file records what the code does *not* make obvious.

## Working with Julian

- **Short, direct answers.** No long preambles or recaps. Lead with the answer.
- **Commit after every change**, with a real message. **Push only when asked** —
  not after every commit.
- **If asked for steps, give steps — do not edit files.** Only edit when asked
  to make the change.
- **Ask before starting when a request has two reasonable readings** that lead
  to different code (which motor, which button, which direction). Don't guess
  on those; do guess on routine details.
- **Verify before claiming.** Build every change. Say plainly what is verified
  (compiles, links) versus untested on the robot. Read the source (PROS
  headers, `include/lemlib/`) instead of guessing.

## Toolchain

- kernel **4.2.2**, liblvgl **8.3.9**, **LemLib 0.5.6** (stable release zip).
- PROS 4.2.x is built **hard-float**. LemLib 0.5.6's published `LemLib.a` is
  already hard-float (`Tag_ABI_VFP_args: VFP registers`) — no rebuild needed,
  unlike EZ-Template on Paragon. Check any new `.a` with
  `arm-none-eabi-readelf -A lib.a | grep ABI_VFP_args`.
- No okapilib, no EZ-Template.
- The PROS CLI and toolchain live in the VS Code extension:
  `~/Library/Application Support/Code/User/globalStorage/sigbots.pros/install/`
  (`pros-cli-macos/`, `pros-toolchain-macos/bin`). They are not on the shell
  PATH by default.

## Files

| file | what it holds |
|---|---|
| `src/main.cpp` | ports, drivetrain + tracking wheel config, PID, `initialize()`, `autonomous()`, `opcontrol()` |
| `src/autons.cpp` | auton routines, tuning routines, `MATCH_DEFAULT_AUTON` |
| `src/user_screen.cpp` | brain UI pages and controller menu (team-specific) |
| `src/ui_engine.cpp` | UI engine — shared with the template repo, see below |
| `src/auton_timer.cpp` / `include/auton_timer.hpp` | 15 s match-accurate cut-off for LEFT+B runs — `AUTON_TIMER_ON` (off by default) |
| `include/robot.hpp` | externs, auton and UI declarations, `LOOP_MS` |

## Setup status — PLACEHOLDERS

Every port, wheel size, track width, rpm and tracking-wheel offset at the top
of `main.cpp` is marked `PLACEHOLDER`. Nothing has been measured or run on the
robot. The tracking wheels are **off** (`USE_VERTICAL_WHEEL` /
`USE_HORIZONTAL_WHEEL` = false) until wired — an unplugged rotation sensor reads
zero and odometry would think the robot never moves. With the vertical wheel
off, LemLib uses the drive motor encoders.

PID values are LemLib's documented starting values, untuned.

## LemLib notes

- Motions are **async by default**: each call returns at once. The next motion
  waits for the previous one, so a list of motions runs in order. Use
  `chassis.waitUntilDone()` before a non-motion action, `chassis.waitUntil(in)`
  to act partway through a move.
- Pose is inches from `setPose()` (`autonomous()` sets 0, 0, 0): +y forward,
  +x right, heading in degrees clockwise.
- `chassis.cancelAllMotions()` stops the running and queued motions.

## Brain UI

- Auton slots are one list, `AUTON_NAMES[]` in `user_screen.cpp`. The brain
  buttons, detail pages and controller menu are built from it; the index must
  match the `case` in `autonomous()`. Slots 3–5 are tuning routines (blue).
- Driver mode: hold **UP+X** 1 s. In a real match it turns on by itself.
  Outside it the UI owns LEFT/RIGHT/A/B for the menu. LEFT+B held 1 s runs the
  selected auton (outside driver mode, off a comp switch).
- Controller in driver mode: row 1 pose `x y h`, row 2 drive temps.
- The engine (`ui_engine.cpp` / `.hpp`) is also published at
  `github.com/JulianPrice-474G/Custom-V5-Brain-UI-Template`. Engine fixes
  belong in both — ask before pushing to the template repo.

## Traps (carried over from Paragon)

- **Stale VS Code tabs.** If a file changed on disk while its tab was open,
  saving overwrites the change. Tell Julian to run **File: Revert File**.
- `get_digital_new_press()` is **consumed by the first caller**. The UI reads
  LEFT/RIGHT/A/B that way outside driver mode.
- Keep `pros::lcd::initialize()` in `initialize()` — on Paragon, removing it
  data aborted. **Do not `lv_obj_clean(lv_scr_act())` after it** — LLEMU keeps
  pointers to its objects.
- `lv_obj_remove_style_all()` strips width and height — set them back.
- `PROS_ERR_F` is NaN; test for a *good* value, not a bad one.
- `pros::Task` has no destructor — use one long-lived worker, never `delete`.
- **The auton task can be deleted at any instruction** (end of auton). Never
  hold a `pros::Mutex` across a wait in code an auton calls.
- `pros::Rotation::get_position()` is **centidegrees**; motors are degrees.
