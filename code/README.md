# Code

Two files to start from. Neither is a finished robot, and neither holds tuned settings.

## `follower_skeleton.c`

The software-only methods of the workshop in plain C: position from eight sensors, PD steering, speed from the line, battery compensation, and a small state machine so that a lost line never stops the robot.

- Write the four hardware functions at the top for your own board.
- Every number marked `TUNE` is a neutral starting value. Find your own with the drills in `../practice/practice-plan.md`.
- Call `control_step()` at a fixed period from a timer interrupt.
- The Advanced features (white on black, fork, dead end, zigzag) are not in it. The slide "RoboDash Advanced" gives the rule for each; add them to the state machine one at a time.
- The search is the simplest one: it turns to the side where the line was last seen. For a sweep to both sides, reverse the turn after a set angle or time.

It compiles as it is, with the hardware functions left for you:

```
gcc -Wall -c follower_skeleton.c
```

## `tune_laps.py`

Lets an optimiser choose the next run (Checkpoint 8). It proposes settings, you run a timed lap and type in the result, and it learns from every lap. It needs Python 3 and Optuna.

In PowerShell, from this folder:

```powershell
python -m pip install optuna
python tune_laps.py
python tune_laps.py --best
```

- Edit `SETTINGS` at the top of the file to the names and ranges of your own program.
- Tune a few settings at a time: top speed and slow-down first, then the steering.
- Compare laps only on the same battery charge, with clean tyres.
- The laps are saved in `laps.db` in this folder, so you can stop and go on later.
- Before you keep the result, run it on a layout the tuner never ran on. Keep it only if it finishes.
