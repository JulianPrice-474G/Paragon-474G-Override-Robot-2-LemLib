# Robot 2 setup — to do

Everything is in `src/main.cpp` unless it says otherwise. Tick a box (`[x]`)
when it's done, and delete the `PLACEHOLDER` comment on that line.

## Ports and measurements
- [ ] **IMU port** — `IMU_PORT` (line 16)
- [ ] **Left drive motors** — `left_drive` ports (line 13). Negative = reversed.
- [ ] **Right drive motors** — `right_drive` ports (line 14). Push the left
      stick forward: both sides must drive forward. Check the cartridge too
      (`blue` = 600 rpm).
- [ ] **Horizontal drift** — `HORIZONTAL_DRIFT` (line 22). 2 with all omni
      wheels, 8 with traction wheels in the middle.
- [ ] **Odom wheel info** (lines 32–40), for each tracking wheel:
  - [ ] port (`VERTICAL_PORT`, `HORIZONTAL_PORT`) — negative reverses it
  - [ ] wheel size (`VERTICAL_WHEEL`, `HORIZONTAL_WHEEL`)
  - [ ] offset from the robot's centre, in inches (`VERTICAL_OFFSET`,
        `HORIZONTAL_OFFSET`)
  - [ ] check on the controller's **Odom** page: push the robot forward → V goes
        up; push it right → H goes up
  - Both `USE_` switches are already `true`. If a sensor isn't really on port
    11 / 12 yet, odometry reads zero — set that switch back to `false` until
    the port is right.

Already filled in: `TRACK_WIDTH` 10.5, `DRIVE_RPM` 360. Delete their
`PLACEHOLDER` comments once you've confirmed them.

## Tuning (needs the robot)
- [ ] **Tune lateral PID** — `lateral_pid` (line 48). Pick the **Lateral** slot,
      run with LEFT+B. Should stop at y = 24 with no overshoot.
- [ ] **Tune angular PID** — `angular_pid` (line 49). **Angular** slot. Should
      stop at 90°.
- [ ] **Check odometry** — **Odom** slot drives a square; should end near
      `x0 y0 h0`.

## Autons
- [ ] **`chassis.setPose` start position** — `autonomous()` (line 123) sets
      `0, 0, 0`. To use field coordinates (e.g. from path.jerryio), set each
      auton's real starting spot at the top of that routine in
      `src/autons.cpp`, e.g. `chassis.setPose(-60, -36, 90);`.
