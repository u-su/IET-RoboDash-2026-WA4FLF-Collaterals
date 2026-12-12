#!/usr/bin/env python3
"""tune_laps.py: let an optimiser choose the next run (workshop Checkpoint 8).

You sit beside the practice track with a laptop. The script proposes settings,
you put them in the robot and run a timed lap, and you type in what happened.
It learns from every lap (Bayesian optimisation, Optuna's TPE sampler) and
proposes the next settings. Everything is saved, so you can stop and go on later.

    pip install optuna
    python tune_laps.py                 propose settings and record laps
    python tune_laps.py --best          show the best laps so far
    python tune_laps.py --study monday  keep a separate set of laps

Score = lap time + PENALTY for a DNF + HANDLING for each time you touched the
robot. The penalty is large so that a fast DNF never beats a slow finish.

Edit SETTINGS below to the names and ranges of your own program. Tune a few at
a time (top speed and slow-down first, then the steering). Compare laps only on
the same battery charge and with clean tyres. Before you keep the result, run it
on a layout the tuner never ran on, and keep it only if it finishes.
"""
import argparse
import sys

try:
    import optuna
except ImportError:
    sys.exit("This script needs Optuna:  pip install optuna")

# name: (lowest, highest, step). Change these to your own settings and ranges.
SETTINGS = {
    "V_MAX":  (300, 700, 10),
    "V_MIN":  (150, 350, 10),
    "K_SLOW": (0, 200, 5),
    "KP":     (20, 200, 2),
    "KD":     (0, 600, 10),
}
PENALTY = 60.0     # seconds added for a DNF
HANDLING = 10.0    # seconds added for each time you touched the robot


def ask_lap():
    """What happened on the lap: (seconds or None for a DNF, handlings), or None to stop."""
    while True:
        t = input("  lap time in seconds, 'dnf', 'skip' or 'q' to stop: ").strip().lower()
        if t in ("q", "quit", ""):
            return None
        if t == "skip":
            return "skip"
        if t == "dnf":
            return (None, 0)
        try:
            secs = float(t)
        except ValueError:
            print("  type a number such as 12.4, or dnf, skip, q")
            continue
        if secs <= 0:
            print("  the time must be more than zero")
            continue
        h = input("  how many times did you touch the robot? [0]: ").strip() or "0"
        try:
            return (secs, max(0, int(h)))
        except ValueError:
            print("  type a whole number")


def main():
    ap = argparse.ArgumentParser(description="Bayesian tuning with timed laps on your own robot.")
    ap.add_argument("--study", default="robot", help="name of this set of laps (default: robot)")
    ap.add_argument("--best", action="store_true", help="show the best laps so far and stop")
    a = ap.parse_args()

    optuna.logging.set_verbosity(optuna.logging.WARNING)
    study = optuna.create_study(study_name=a.study, storage="sqlite:///laps.db",
                                direction="minimize", load_if_exists=True,
                                sampler=optuna.samplers.TPESampler(seed=1))
    done = [t for t in study.trials if t.state == optuna.trial.TrialState.COMPLETE]

    if a.best:
        if not done:
            print("No laps recorded yet.")
            return
        print(f"{len(done)} laps recorded in '{a.study}'. Best five (score in seconds):")
        for t in sorted(done, key=lambda t: t.value)[:5]:
            note = "DNF" if t.user_attrs.get("dnf") else f"{t.user_attrs.get('time')} s"
            print(f"  {t.value:7.2f}  {note:>9}  " + "  ".join(f"{k}={v}" for k, v in t.params.items()))
        return

    print(f"Study '{a.study}': {len(done)} laps so far. Same battery charge, clean tyres.")
    while True:
        trial = study.ask()
        params = {k: trial.suggest_int(k, lo, hi, step=st) for k, (lo, hi, st) in SETTINGS.items()}
        print(f"\nLap {len(done) + 1}. Put these in the robot:")
        print("  " + "   ".join(f"{k} = {v}" for k, v in params.items()))
        try:
            lap = ask_lap()
        except (EOFError, KeyboardInterrupt):
            lap = None
        if lap is None or lap == "skip":
            study.tell(trial, state=optuna.trial.TrialState.FAIL)   # not run: it does not count
            if lap is None:
                break
            continue
        secs, handled = lap
        score = PENALTY if secs is None else secs + HANDLING * handled
        trial.set_user_attr("dnf", secs is None)
        trial.set_user_attr("time", secs)
        trial.set_user_attr("handled", handled)
        study.tell(trial, score)
        done.append(trial)
        best = study.best_trial
        print(f"  score {score:.2f}. Best so far {best.value:.2f}: "
              + "  ".join(f"{k}={v}" for k, v in best.params.items()))
    print("\nSaved in laps.db. Run it again to go on; --best shows the best laps.")
    print("Now test the best settings on a layout the tuner never ran on.")


if __name__ == "__main__":
    main()
