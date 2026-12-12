/*
 * follower_skeleton.c
 * IET RoboDash 2026 workshop, "Winning Algorithms for Fast Line-Followers".
 *
 * A skeleton of the software-only methods of the workshop, in plain C:
 *   1. position from eight calibrated sensors (weighted average)
 *   2. PD steering (the listing on the slide "PD in C")
 *   3. speed from the line (slow down only where you must)
 *   4. battery compensation (the same command gives the same speed)
 *   5. a small state machine, so that a lost line never stops the robot
 *
 * It is a starting point, not a finished robot:
 *   - Fill in the four hardware functions at the top for your own board.
 *   - Every number marked TUNE is a neutral starting value. Find your own
 *     with the five drills (practice/practice-plan.md). No tuned settings
 *     are given here, on purpose: they belong to your robot.
 *   - Call control_step() at a fixed period from a timer interrupt (1 ms on
 *     the slides), and never from a loop with delays in it.
 *
 * It compiles as it is (gcc -Wall -c follower_skeleton.c), with the hardware
 * functions left for you to write.
 */
#include <stdint.h>
#include <stdlib.h>

/* ---- 1. hardware: write these four for your board -------------------- */
void     read_sensors(int v[8]);        /* 8 calibrated values, 0 (white) .. 1000 (black) */
void     set_motors(int left, int right);/* signed PWM, -PWM_MAX .. +PWM_MAX              */
int      battery_millivolts(void);      /* through a resistor divider and the ADC         */
int32_t  distance_mm(void);             /* from the encoders; return 0 if you have none   */

/* ---- 2. settings: TUNE every one of these on your robot --------------- */
#define PWM_MAX      1000
#define KP           64      /* TUNE: raise to the first wobble                  */
#define KD           0       /* TUNE: then add D until the wobble goes           */
#define V_MAX        400     /* TUNE: command on a straight (PWM units)          */
#define V_MIN        200     /* TUNE: command when the line is at the edge       */
#define K_SLOW       60      /* TUNE: how much speed comes off per 1000 of error */
#define V_NOMINAL_MV 7400    /* the battery voltage you tuned at                 */
#define HOLD_MM      40      /* crossing: hold straight (rulebook: 30 to 50 mm)  */
#define GAP_MM       130     /* lost in the centre: straight on, at most this    */

enum state { FOLLOW, CROSSING, LOST_GAP, LOST_EDGE, SEARCH };

static int        v[8];
static long       pos = 3500;           /* 0 .. 7000, 3500 = centred */
static int        last_err;
static enum state st = FOLLOW;
static int32_t    mark_mm;              /* where the present state began */
static int        last_side;            /* -1 left, +1 right */

static int clamp(int x, int lo, int hi) { return x < lo ? lo : x > hi ? hi : x; }

/* the same command gives the same wheel speed on a full or a tired battery */
static int battery_scale(int cmd)
{
    int mv = battery_millivolts();
    if (mv < 3000) return cmd;                    /* no reading: leave it alone */
    return (int)((long)cmd * V_NOMINAL_MV / mv);
}

static void drive(int left, int right)
{
    set_motors(clamp(battery_scale(left),  -PWM_MAX, PWM_MAX),
               clamp(battery_scale(right), -PWM_MAX, PWM_MAX));
}

/* ---- 3. called at a fixed period by a timer interrupt ----------------- */
void control_step(void)
{
    long sum = 0, wsum = 0;
    int  dark = 0;

    read_sensors(v);
    for (int i = 0; i < 8; i++) {
        wsum += (long)v[i] * i * 1000;
        sum  += v[i];
        if (v[i] > 500) dark++;
    }

    int seen = sum > 200;                         /* the line is under the bar */
    if (seen) {
        pos = wsum / sum;
        last_side = pos > 3500 ? +1 : -1;
    }

    switch (st) {
    case FOLLOW:
        if (dark >= 6) {                          /* most sensors dark: a crossing */
            st = CROSSING; mark_mm = distance_mm();
        } else if (!seen) {                       /* lost: where was it last? */
            st = (pos > 1500 && pos < 5500) ? LOST_GAP : LOST_EDGE;
            mark_mm = distance_mm();
        }
        break;
    case CROSSING:                                /* always straight on */
        if (distance_mm() - mark_mm > HOLD_MM && dark < 6) st = FOLLOW;
        break;
    case LOST_GAP:                                /* a gap: straight on, for a limited distance */
        if (seen) st = FOLLOW;
        else if (distance_mm() - mark_mm > GAP_MM) st = SEARCH;
        break;
    case LOST_EDGE:                               /* it left by an edge: turn to that side */
    case SEARCH:                                  /* never give up: a robot that stops has a DNF */
        if (seen) st = FOLLOW;
        break;
    }

    if (st == CROSSING || st == LOST_GAP) {       /* both wheels the same: hold the heading */
        drive(V_MIN, V_MIN);
        return;
    }
    if (st == LOST_EDGE || st == SEARCH) {        /* spin towards the side the line was last seen */
        drive(last_side * V_MIN, -last_side * V_MIN);
        return;
    }

    /* FOLLOW: PD steering, and speed from the line */
    int err   = (int)(pos - 3500);                /* + means the line is to the right */
    int deriv = err - last_err;                   /* change in one period */
    last_err  = err;

    int u    = (KP * err + KD * deriv) / 256;     /* steering */
    int base = clamp(V_MAX - (int)((long)K_SLOW * abs(err) / 1000), V_MIN, V_MAX);

    drive(base + u, base - u);
}
