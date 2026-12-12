# Practice plan: five drills on your own robot

Do them in this order. Each one stands on the one before.

| Drill | What to do | Done when |
|---|---|---|
| **D1 See the line** | Slide the sensor bar across the line by hand and log the position. Try it under a lamp and in the shade. | The position moves smoothly, with no jumps. |
| **D2 Follow** | PD at one low speed. Raise P to the first wobble, then add D. | Ten clean laps. |
| **D3 Speed** | Speed from the line. Raise the top speed in 10 % steps to the first DNF, then go back one step. | The fastest setting that still finishes every lap. |
| **D4 Features** | One strip of tape for each feature. Add them one at a time, at the slowest speed first. | Every strip passed at low speed. |
| **D5 Unseen** | Move the tape. Change nothing in the code. | Three clean runs on the new layout. |

## A practice track in an hour

- 20 mm black tape on a light floor.
- One 100 mm radius curve, one crossing at 90 degrees, one gap and one 90-degree corner.
- For Advanced, add one strip each for: white on black, a fork that rejoins, a dead end and a zigzag.
- Take the lengths and widths from the rulebook you received from the organisers. Check the current edition.
- Move two or three corners between sessions. Keep one layout aside that you never tune on: that one is the judge.

## The four days

| Day | On your robot | Before you stop for the day |
|---|---|---|
| **Sat 12** | Freeze the hardware. Tape a practice track. Calibrate. Drill D1. | Time a lap with today's code: your last known good version. |
| **Sun 13** | Drills D2 and D3. | Ten clean laps, saved. |
| **Mon 14** | Wheel-speed loops (no encoders: scale the PWM by the battery voltage). The state machine. Drill D4. | Every feature strip passed at low speed. |
| **Tue 15** | Tune with a score. Move the tape. Drill D5. Speed modes on a button. | Freeze the code. Charge the batteries. |
| **Wed 16** | Race day: calibrate at the venue, wipe the tyres, bank a finished run first. | |

## Three rules

1. **Hardware is frozen from Saturday.** Change software only.
2. **One change at a time**, judged on a layout you did not tune on. A change stays only if the robot still finishes with it.
3. **Finish first, then go faster.** Any finished run beats a DNF.

## Keep a log

`lap-log.csv` has one row per run: the layout, the battery voltage, what you changed, the lap time, how many times you touched the robot, and whether it finished. A log makes it plain which change helped.
