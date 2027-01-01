# Build log: obstacle avoidance robot

Newest first. Each entry: what I tried, what happened, what I changed, what's next.

## 1-2 Jan 2027: MG90S servo, written from the datasheet (no library)

**Setup:** ESP32-S3 (N16R8), servo signal on GPIO 17, PWM at 50 Hz and 14 bits.

**Goal:** control the servo with general commands, using only its datasheet.

| # | Problem | Cause | Fix |
|---|---|---|---|
| 1 | Servo did nothing | Frequency and resolution were set before PWM had started on the pin, so both were ignored | Call `analogWrite(pin, 0)` first, then resolution, then frequency. 50 Hz is not possible at the default 8 bits, so resolution must come first |
| 2 | No serial output | Not confirmed. Likely USB serial was off | Added the two `ARDUINO_USB_...` build flags. Not confirmed yet |
| 3 | Code ran, servo still dead | The 5V pin on this S3 board is input only, so the servo had no power | Used another power source. [fill in: which one, 3V3?] |
| 4 | Only about 90 degrees of total swing | Datasheet says 1-2 ms is the full range. On my servo that covers only about 90 degrees | Widened to about 0.5-2.5 ms |
| 5 | 0 and 45 degrees were the same position | `angle/90` with whole numbers: 45/90 = 0 in C++ | Made `angle` a `float` |
| 6 | 0 to 180 only moved 90 degrees | My formula counts from the middle (-90 to 90), but I sent it 180 | Kept the datasheet's system: -90, 0, 90 |
| 7 | Nothing useful past 90 | I asked for 180, 270 and 360. This servo only swings about 180 degrees in total | Stay within -90 to 90 |
| 8 | Sudden huge jump in the slow sweep | `moveSlowly` only counted up, so moves to a smaller angle did nothing | Added a second loop that counts down. Still has a bug, see below |
| 9 | Went too far and stayed there | Calibration | Middle 1.5 -> 1.55 ms, swing 1.0 -> 0.95 ms per side |
| 10 | Sending 90 turns the arm left, the datasheet says right | Direction depends on the servo and on which side I look from | Not changed yet. To flip it: `1.55 - angle/90 * 0.95` |

**Current formula:** `ms = 1.55 + angle/90 * 0.95`

| Angle | Pulse |
|---|---|
| -90 | 0.60 ms |
| 0 | 1.55 ms |
| 90 | 2.50 ms |

**Still open**

- [ ] `moveSlowly`, counting down: the loop starts at `end-1`, it should be `start-1`. Right now it does nothing.
- [ ] `loop()` still uses full-speed jumps. Switch back to `moveSlowly`, with `delay(20)` to match the 20 ms cycle.
- [ ] Turning right into 0 (so coming from +90, since + is left), the arm stops short and then corrects. Cause not confirmed. Retest with `moveSlowly`, then with a real 5 V supply.
- [ ] Get a proper 5 V supply for the servo.

**What I learned**

- PWM duty is just time, counted in steps: 20 ms = 16,384 steps, so 1.5 ms is about 1229.
- PWM is a digital signal. The servo reads how long the pulse is, not its voltage.
- When the datasheet and my own measurement disagree, trust the measurement.

## 30 Dec 2026: two motors with the TB6612

**Setup:** SparkFun library. AIN1 4, AIN2 5, PWMA 6, BIN1 10, BIN2 11, PWMB 12, STBY 15. Power from four 1.5 V Li-ion AA cells.

- Motor 2 was dead. It started working after I removed 3 capacitors. Cause not confirmed: they were the right way round, so maybe a loose wire got moved.
- The robot fell off the table. After that the ESP32 lost power from time to time. Moved all power to one rail.
- The demo then faded: back stopped working, then forward, then single motors.
- **Measured:** 6 V at most, dropping to 5.4 V and sometimes 4.3 V with the motors running. The voltage dips are probably resetting the ESP32.
- **Plan:** power the ESP32 separately and keep the grounds joined. [fill in: did this fix it?]

## Next steps

1. Fix `moveSlowly` and finish the servo test.
2. Check the HC-SR04 on 3V3 against a ruler. Add a timeout to `pulseIn`.
3. Combine them: sweep, pause, measure, print angle and distance.
4. Write my own TB6612 motor code, using `millis()` instead of `delay()`.
